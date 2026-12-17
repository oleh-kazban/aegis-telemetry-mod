class AegisTelemetryConfig
{
	int intervalSec = 10;
	bool includeVehicles = true;
}

class AegisTerjeStatsData
{
	int painLevel;
	int mindLevel;
	int hematomas;
	int zVirusLevel;
	int sepsisLevel;
	int poisonLevel;
	int overdoseLevel;
	int influenzaLevel;
	int biohazardLevel;
	bool contusion;
	int radiationLevel;
	float radiationValue;
}

class AegisTelemetryPlayer
{
	string id;
	string name;
	float x;
	float y;
	float z;
	float heading;
	float health;
	float blood;
	float energy;
	float water;
	int bleedingSources;
	bool unconscious;
	bool alive;
	bool inVehicle;
	string vehicleType;
	string itemInHands;
	ref AegisTerjeStatsData terje;
}

class AegisTelemetryVehicle
{
	string id;
	string type;
	float x;
	float y;
	float z;
	float heading;
	float health;
	bool occupied;
}

class AegisTelemetrySnapshot
{
	string updatedAt;
	ref array<ref AegisTelemetryPlayer> players;
	ref array<ref AegisTelemetryVehicle> vehicles;

	void AegisTelemetrySnapshot()
	{
		players = new array<ref AegisTelemetryPlayer>();
		vehicles = new array<ref AegisTelemetryVehicle>();
	}
}

modded class MissionServer
{
	protected static const string AEGIS_DIR = "$profile:aegis-telemetry";
	protected static const string AEGIS_CFG = "$profile:aegis-telemetry/config.json";
	protected static const string AEGIS_OUT = "$profile:aegis-telemetry/players.json";
	protected ref AegisTelemetryConfig m_AegisConfig;

	override void OnInit()
	{
		super.OnInit();
		AegisLoadTelemetryConfig();

		int intervalMs = Math.Clamp(m_AegisConfig.intervalSec, 3, 300) * 1000;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(AegisWriteTelemetry, intervalMs, true);
		Print("[AegisTelemetry] Started (interval=" + m_AegisConfig.intervalSec.ToString() + "s, vehicles=" + m_AegisConfig.includeVehicles.ToString() + ")");
	}

	protected void AegisLoadTelemetryConfig()
	{
		if (!FileExist(AEGIS_DIR))
			MakeDirectory(AEGIS_DIR);

		m_AegisConfig = new AegisTelemetryConfig();
		if (FileExist(AEGIS_CFG))
		{
			JsonFileLoader<AegisTelemetryConfig>.JsonLoadFile(AEGIS_CFG, m_AegisConfig);
		}
		else
		{
			JsonFileLoader<AegisTelemetryConfig>.JsonSaveFile(AEGIS_CFG, m_AegisConfig);
		}
	}

	protected string AegisIsoTimestamp()
	{
		int year, month, day, hour, minute, second;
		GetYearMonthDayUTC(year, month, day);
		GetHourMinuteSecondUTC(hour, minute, second);
		return string.Format("%1-%2-%3T%4:%5:%6Z",
			year.ToStringLen(4),
			month.ToStringLen(2),
			day.ToStringLen(2),
			hour.ToStringLen(2),
			minute.ToStringLen(2),
			second.ToStringLen(2));
	}

	protected void AegisWriteTelemetry()
	{
		ref AegisTelemetrySnapshot snapshot = new AegisTelemetrySnapshot();
		snapshot.updatedAt = AegisIsoTimestamp();

		array<Man> men = new array<Man>();
		GetGame().GetPlayers(men);

		for (int i = 0; i < men.Count(); i++)
		{
			PlayerBase player = PlayerBase.Cast(men.Get(i));
			if (!player || !player.GetIdentity())
				continue;

			ref AegisTelemetryPlayer entry = AegisBuildPlayerEntry(player);
			if (entry)
				snapshot.players.Insert(entry);
		}

		if (m_AegisConfig.includeVehicles)
		{
			AegisCollectVehicles(snapshot.vehicles);
		}

		JsonFileLoader<AegisTelemetrySnapshot>.JsonSaveFile(AEGIS_OUT, snapshot);
	}

	protected AegisTelemetryPlayer AegisBuildPlayerEntry(PlayerBase player)
	{
		PlayerIdentity identity = player.GetIdentity();
		if (!identity)
			return null;

		ref AegisTelemetryPlayer entry = new AegisTelemetryPlayer();
		string steamId = identity.GetPlainId();
		if (steamId != "")
			entry.id = steamId;
		else
			entry.id = identity.GetId();

		entry.name = identity.GetName();

		vector pos = player.GetPosition();
		vector ori = player.GetOrientation();
		entry.x = Math.Round(pos[0] * 10.0) / 10.0;
		entry.y = Math.Round(pos[1] * 10.0) / 10.0;
		entry.z = Math.Round(pos[2] * 10.0) / 10.0;
		float heading = ori[0];
		if (heading < 0)
			heading += 360.0;
		entry.heading = Math.Round(heading);

		entry.health = Math.Round(player.GetHealth("", "Health"));
		entry.blood = Math.Round(player.GetHealth("", "Blood"));
		if (player.GetStatEnergy())
			entry.energy = Math.Round(player.GetStatEnergy().Get());
		if (player.GetStatWater())
			entry.water = Math.Round(player.GetStatWater().Get());

		entry.bleedingSources = player.GetBleedingSourceCount();
		entry.unconscious = player.IsUnconscious();
		entry.alive = player.IsAlive();

		HumanCommandVehicle vehCmd = player.GetCommand_Vehicle();
		if (vehCmd && vehCmd.GetTransport())
		{
			entry.inVehicle = true;
			entry.vehicleType = vehCmd.GetTransport().GetType();
		}

		EntityAI inHands = player.GetHumanInventory().GetEntityInHands();
		if (inHands)
			entry.itemInHands = inHands.GetType();

		AegisPopulateTerjeStats(player, entry);
		return entry;
	}

	protected void AegisPopulateTerjeStats(PlayerBase player, AegisTelemetryPlayer entry)
	{
		#ifdef TERJE_MEDICINE_MOD
		if (player.GetTerjeStats())
		{
			if (!entry.terje)
				entry.terje = new AegisTerjeStatsData();
			entry.terje.painLevel = player.GetTerjeStats().GetPainLevel();
			entry.terje.mindLevel = player.GetTerjeStats().GetMindLevel();
			entry.terje.hematomas = player.GetTerjeStats().GetHematomasCount();
			entry.terje.zVirusLevel = player.GetTerjeStats().GetZVirusLevel();
			entry.terje.sepsisLevel = player.GetTerjeStats().GetSepsisLevel();
			entry.terje.poisonLevel = player.GetTerjeStats().GetPoisonLevel();
			entry.terje.overdoseLevel = player.GetTerjeStats().GetOverdoseLevel();
			entry.terje.influenzaLevel = player.GetTerjeStats().GetInfluenzaLevel();
			entry.terje.biohazardLevel = player.GetTerjeStats().GetBiohazardLevel();
			entry.terje.contusion = player.GetTerjeStats().GetContusion();
		}
		#endif

		#ifdef TERJE_RADIATION_MOD
		if (player.GetTerjeStats())
		{
			if (!entry.terje)
				entry.terje = new AegisTerjeStatsData();
			entry.terje.radiationLevel = player.GetTerjeStats().GetRadiationLevel();
			entry.terje.radiationValue = Math.Round(player.GetTerjeStats().GetRadiationValue() * 100.0) / 100.0;
		}
		#endif
	}

	protected void AegisCollectVehicles(array<ref AegisTelemetryVehicle> outVehicles)
	{
		array<CarScript> all = AegisVehicleRegistry.GetAll();
		for (int i = all.Count() - 1; i >= 0; i--)
		{
			CarScript t = all.Get(i);
			if (!t || t.IsDamageDestroyed())
				continue;

			vector pos = t.GetPosition();
			vector ori = t.GetOrientation();
			float heading = ori[0];
			if (heading < 0)
				heading += 360.0;

			ref AegisTelemetryVehicle v = new AegisTelemetryVehicle();
			int lowId, highId;
			t.GetNetworkID(lowId, highId);
			v.id = lowId.ToString() + "_" + highId.ToString();
			v.type = t.GetType();
			v.x = Math.Round(pos[0] * 10.0) / 10.0;
			v.y = Math.Round(pos[1] * 10.0) / 10.0;
			v.z = Math.Round(pos[2] * 10.0) / 10.0;
			v.heading = Math.Round(heading);
			v.health = Math.Round(t.GetHealth01("", "") * 100.0);

			bool occupied = false;
			int crewSize = t.CrewSize();
			for (int c = 0; c < crewSize; c++)
			{
				if (t.CrewMember(c))
				{
					occupied = true;
					break;
				}
			}
			v.occupied = occupied;
			outVehicles.Insert(v);
		}
	}
}
