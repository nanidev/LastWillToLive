class CfgPatches
{
	class LastWillToLive
	{
		units[] = {};
		weapons[] = {};
		requiredVersion = 0.1;
		requiredAddons[] =
		{
			"DZ_Data",
			"DZ_Scripts"
		};
	};
};

class CfgMods
{
	class LastWillToLive
	{
		dir = "LastWillToLive";
		picture = "";
		action = "https://github.com/nanidev/LastWillToLive";
		hideName = 1;
		hidePicture = 1;
		name = "Last Will To Live";
		credits = "";
		author = "nanidev";
		version = "0.1.0";
		extra = 0;
		type = "mod";
		dependencies[] = { "Game", "World", "Mission" };

		class defs
		{
			class gameScriptModule
			{
				value = "";
				files[] = { "LastWillToLive/scripts/3_Game" };
			};
			class worldScriptModule
			{
				value = "";
				files[] = { "LastWillToLive/scripts/4_World" };
			};
			class missionScriptModule
			{
				value = "";
				files[] = { "LastWillToLive/scripts/5_Mission" };
			};
			class imageSets
			{
				files[] = { "LastWillToLive/textures/hud/lwtl_hud.imageset" };
			};
		};
	};
};