#!/usr/bin/env node
import { execFileSync } from 'node:child_process';
import fs from 'node:fs';
import path from 'node:path';
import { fileURLToPath } from 'node:url';

const __dirname = path.dirname(fileURLToPath(import.meta.url));
const srcModDir = path.join(__dirname, 'src', 'AegisTelemetry');
const outAddonsDir = path.join(__dirname, 'dist', '@AegisTelemetry', 'addons');

function readWindowsSteamPath() {
  if (process.platform !== 'win32') return null;
  try {
    const out = execFileSync(
      'reg',
      ['query', 'HKCU\\Software\\Valve\\Steam', '/v', 'SteamPath'],
      { encoding: 'utf8', stdio: ['ignore', 'pipe', 'ignore'] },
    );
    const match = /SteamPath\s+REG_SZ\s+(.+)/i.exec(out);
    return match ? match[1].trim() : null;
  } catch {
    return null;
  }
}

function findFileBankExe() {
  const explicit = process.env.DAYZ_TOOLS_PATH || process.argv[2];
  if (explicit) {
    const candidate = path.join(explicit, 'Bin', 'PboUtils', 'FileBank.exe');
    if (fs.existsSync(candidate)) return candidate;
    throw new Error(`FileBank.exe not found at ${candidate}`);
  }

  const libs = new Set();
  const steamPath = readWindowsSteamPath();
  for (const base of [steamPath, 'C:/Program Files (x86)/Steam', 'D:/SteamLibrary'].filter(Boolean)) {
    const vdf = path.join(base, 'config', 'libraryfolders.vdf');
    if (fs.existsSync(vdf)) {
      const content = fs.readFileSync(vdf, 'utf8');
      for (const m of content.matchAll(/"path"\s+"([^"]+)"/g)) {
        libs.add(m[1].replace(/\\\\/g, '/'));
      }
    }
    libs.add(base);
  }

  for (const lib of libs) {
    const candidate = path.join(lib, 'steamapps', 'common', 'DayZ Tools', 'Bin', 'PboUtils', 'FileBank.exe');
    if (fs.existsSync(candidate)) return candidate;
  }

  throw new Error('DayZ Tools FileBank.exe not found. Pass path: node build.mjs "<DayZ Tools path>"');
}

const fileBank = findFileBankExe();
fs.mkdirSync(outAddonsDir, { recursive: true });

console.log(`Packing @AegisTelemetry using ${fileBank}...`);
execFileSync(fileBank, ['-property', 'prefix=AegisTelemetry', '-dst', outAddonsDir, srcModDir], {
  stdio: 'inherit',
});

const pboPath = path.join(outAddonsDir, 'AegisTelemetry.pbo');
const sizeKb = (fs.statSync(pboPath).size / 1024).toFixed(1);
console.log(`\nDone! Built ${pboPath} (${sizeKb} KB)`);
console.log(`Copy "dist/@AegisTelemetry" to your DayZServer folder and add "-serverMod=@AegisTelemetry".`);
