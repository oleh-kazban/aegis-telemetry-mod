class CfgPatches
{
	class AegisTelemetry
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] = {"DZ_Data", "DZ_Scripts"};
	};
};

class CfgMods
{
	class AegisTelemetry
	{
		dir = "AegisTelemetry";
		name = "Aegis Telemetry";
		author = "Aegis";
		version = "0.1.0";
		type = "mod";
		dependencies[] = {"World", "Mission"};

		class defs
		{
			class worldScriptModule
			{
				value = "";
				files[] = {"AegisTelemetry/scripts/4_World"};
			};
			class missionScriptModule
			{
				value = "";
				files[] = {"AegisTelemetry/scripts/5_Mission"};
			};
		};
	};
};
