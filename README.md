# @AegisTelemetry (Server-Only DayZ Mod)

Lightweight, **100% server-side** DayZ mod (`-serverMod=@AegisTelemetry`) that writes live player positions, headings, vitals, optional **Terje Medicine / Radiation** stats, and active vehicle locations to `$profile:aegis-telemetry/players.json` for Aegis's Tactical Map (`/world/map`).

Players **never** have to subscribe to or download this mod.

## Build the `.pbo`

Requires **DayZ Tools** (Steam AppID `830640`) and **Node.js 20+**:

```powershell
cd aegis-telemetry-mod
node build.mjs
# Or pass DayZ Tools path explicitly:
# node build.mjs "D:\SteamLibrary\steamapps\common\DayZ Tools"
```

Output: `dist/@AegisTelemetry/addons/AegisTelemetry.pbo` (~4 KB).

## Install on Your DayZ Server

1. Copy `dist/@AegisTelemetry` into your DayZ Server directory (e.g. `D:\SteamLibrary\steamapps\common\DayZServer\@AegisTelemetry`).
2. Add `@AegisTelemetry` to your server's **`-serverMod=`** launch parameter (or add it as a **Server Mod** in Aegis → Mods).
3. Start the server. On first boot, it creates:
   - `profiles/aegis-telemetry/config.json` (`intervalSec`: default `10`, `includeVehicles`: default `true`)
   - `profiles/aegis-telemetry/players.json` (updated every `intervalSec` seconds)

## Terje Compatibility

Terje stats are guarded by `#ifdef TERJE_MEDICINE_MOD` and `#ifdef TERJE_RADIATION_MOD`:
- **With Terje installed:** automatically exports pain, mind, hematomas, Z-virus, sepsis, poison, overdose, influenza, biohazard, contusion, and radiation stats.
- **Without Terje (vanilla or other mods):** compiles cleanly with zero errors and omits `terje`.

## Related

- [Aegis Console](https://github.com/oleh-kazban/aegis-console) — Self-hosted web control panel for DayZ Dedicated Servers.

## License

This project is licensed under the [Aegis Non-Commercial License](LICENSE) — free for personal and non-commercial use; commercial use, resale, and paid hosting require prior written permission.
