enum LWTL_TeammateFlag
{
	EXTRACT = 1,
	BANDAGE = 2,
	REVIVE = 4
};

class LWTL_Config
{
	static const string DIR_PATH = "$profile:LastWillToLive";
	static const string FILE_PATH = "$profile:LastWillToLive\\Config.json";

	static ref LWTL_Config s_Instance;

	int EnableMod = 1;

	// 0 = firearms only, 1 = firearms + melee + stun, 2 = everything except explosions and falls, 3 = everything
	int DamageSourcePreset = 2;
	int InstantDeathOnHeadshot = 1;
	float SprayGracePeriodSeconds = 1.5;
	int KillOnCombatLog = 1;

	int EnableScaledCooldown = 1;
	float MinUnconCooldownSeconds = 35;
	float MaxUnconCooldownSeconds = 110;
	int MaxGSWCapacity = 5;
	// Health restored when a fatal hit is reverted into near-death
	float NearDeathHealthValue = 10.0;
	// After waking, bleeding cannot drop blood below the near-death floor for this long so the player can bandage
	float WakeGraceSeconds = 90;

	int AllowTeammateExtraction = 1;
	int AllowTeammateBandage = 1;
	int AllowTeammateRevive = 1;
	// Subtracted from the remaining cooldown on each successful CPR/defib pulse
	float TeammateReviveCooldownReductionSeconds = 5;

	float ExtractionTimeSeconds = 8;
	float ExtractionBleedChancePercent = 60;
	ref array<string> AllowedExtractionTools;

	// Lodge chance for modded or otherwise unlisted calibers
	float LodgeChance_Unknown = 70;
	// Per-caliber lodge chances. Low-energy rounds usually stay in the body, high-velocity rifle rounds usually pass through.
	float LodgeChance_22 = 80;
	float LodgeChance_380 = 75;
	float LodgeChance_9x19 = 70;
	float LodgeChance_45ACP = 70;
	float LodgeChance_357 = 60;
	float LodgeChance_9x39 = 65;
	float LodgeChance_9x39AP = 40;
	float LodgeChance_12GaugePellets = 50;
	float LodgeChance_12GaugeSlug = 35;
	float LodgeChance_545x39 = 40;
	float LodgeChance_556x45 = 35;
	float LodgeChance_762x39 = 45;
	float LodgeChance_762x54 = 35;
	float LodgeChance_308Win = 30;
	// 1 = each bullet lodged inside the window lowers the lodge chance, so rapid fire cannot lodge reliably, 0 = flat chance
	int BulletLodgeRateFilterEnabled = 1;
	float BulletLodgeRateWindowSeconds = 3;
	// Points removed from the lodge chance for each earlier roll still inside the window
	float BulletLodgeRateStepPercent = 6;
	float BulletLodgeMinChancePercent = 5;
	float MovementBleedCheckSeconds = 10;
	float WalkBleedChancePercent = 5;
	float SprintBleedChancePercent = 10;

	// Each existing bleeding source reduces the chance a new gunshot wound creates another, capped at the max
	float BleedStackSuppressionPerSourcePercent = 20;
	float BleedStackSuppressionMaxPercent = 80;
	// 0 = vanilla bleeding (no drain scaling, no gunshot stacking suppression), 1 = bleed balance on
	int EnableBleedBalance = 1;
	// 1 = each bleed drains less as more bleeds stack (GradualBleed*), 0 = every bleed drains BleedDrainPercent of vanilla
	int EnableGradualBleedReduction = 1;
	// Flat mode only: percent of vanilla bleed blood loss applied to every bleed
	float BleedDrainPercent = 50;
	// Gradual mode: per-bleed drain drops by this many points for each bleed beyond the first
	float GradualBleedStepPercent = 10;
	// Gradual mode: floor for the per-bleed drain
	float GradualBleedMinPercent = 50;

	// Applies to every player death. The body becomes a zombie wearing the same clothing after a random delay.
	int EnableZombieResurrection = 1;
	float MinZombieSpawnDelaySeconds = 60;
	float MaxZombieSpawnDelaySeconds = 300;
	// A male body becomes a random entry from the male list, a female body from the female list
	ref array<string> ZombieMaleClassNames;
	ref array<string> ZombieFemaleClassNames;

	void LWTL_Config()
	{
		AllowedExtractionTools = new array<string>;
		AllowedExtractionTools.Insert("HuntingKnife");
		AllowedExtractionTools.Insert("KitchenKnife");
		AllowedExtractionTools.Insert("Machete");
		AllowedExtractionTools.Insert("Screwdriver");
		AllowedExtractionTools.Insert("Lockpick");

		InitZombieClassNames();
	}

	protected void InitZombieClassNames()
	{
		ZombieMaleClassNames = new array<string>;
		ZombieMaleClassNames.Insert("ZmbM_CitizenASkinny_Blue");
		ZombieMaleClassNames.Insert("ZmbM_CitizenASkinny_Brown");
		ZombieMaleClassNames.Insert("ZmbM_CitizenASkinny_Grey");
		ZombieMaleClassNames.Insert("ZmbM_CitizenASkinny_Red");
		ZombieMaleClassNames.Insert("ZmbM_CitizenBFat_Blue");
		ZombieMaleClassNames.Insert("ZmbM_CitizenBFat_Green");
		ZombieMaleClassNames.Insert("ZmbM_CitizenBFat_Red");
		ZombieMaleClassNames.Insert("ZmbM_ClerkFat_Brown");
		ZombieMaleClassNames.Insert("ZmbM_ClerkFat_Grey");
		ZombieMaleClassNames.Insert("ZmbM_ClerkFat_Khaki");
		ZombieMaleClassNames.Insert("ZmbM_ClerkFat_White");
		ZombieMaleClassNames.Insert("ZmbM_CommercialPilotOld_Blue");
		ZombieMaleClassNames.Insert("ZmbM_CommercialPilotOld_Brown");
		ZombieMaleClassNames.Insert("ZmbM_CommercialPilotOld_Grey");
		ZombieMaleClassNames.Insert("ZmbM_CommercialPilotOld_Olive");
		ZombieMaleClassNames.Insert("ZmbM_ConstrWorkerNormal_Beige");
		ZombieMaleClassNames.Insert("ZmbM_ConstrWorkerNormal_Black");
		ZombieMaleClassNames.Insert("ZmbM_ConstrWorkerNormal_Green");
		ZombieMaleClassNames.Insert("ZmbM_ConstrWorkerNormal_Grey");
		ZombieMaleClassNames.Insert("ZmbM_DoctorFat");
		ZombieMaleClassNames.Insert("ZmbM_DoctorFat_Winter");
		ZombieMaleClassNames.Insert("ZmbM_eastSoldier_Heavy_Navy");
		ZombieMaleClassNames.Insert("ZmbM_eastSoldier_normal_Navy");
		ZombieMaleClassNames.Insert("ZmbM_FarmerFat_Beige");
		ZombieMaleClassNames.Insert("ZmbM_FarmerFat_Blue");
		ZombieMaleClassNames.Insert("ZmbM_FarmerFat_Brown");
		ZombieMaleClassNames.Insert("ZmbM_FarmerFat_Green");
		ZombieMaleClassNames.Insert("ZmbM_FirefighterNormal");
		ZombieMaleClassNames.Insert("ZmbM_FishermanOld_Blue");
		ZombieMaleClassNames.Insert("ZmbM_FishermanOld_Green");
		ZombieMaleClassNames.Insert("ZmbM_FishermanOld_Grey");
		ZombieMaleClassNames.Insert("ZmbM_FishermanOld_Red");
		ZombieMaleClassNames.Insert("ZmbM_Gamedev_Black");
		ZombieMaleClassNames.Insert("ZmbM_Gamedev_Blue");
		ZombieMaleClassNames.Insert("ZmbM_Gamedev_Gray");
		ZombieMaleClassNames.Insert("ZmbM_HandymanNormal_Beige");
		ZombieMaleClassNames.Insert("ZmbM_HandymanNormal_Blue");
		ZombieMaleClassNames.Insert("ZmbM_HandymanNormal_Green");
		ZombieMaleClassNames.Insert("ZmbM_HandymanNormal_Grey");
		ZombieMaleClassNames.Insert("ZmbM_HandymanNormal_White");
		ZombieMaleClassNames.Insert("ZmbM_HeavyIndustryWorker");
		ZombieMaleClassNames.Insert("ZmbM_HermitSkinny_Beige");
		ZombieMaleClassNames.Insert("ZmbM_HermitSkinny_Black");
		ZombieMaleClassNames.Insert("ZmbM_HermitSkinny_Green");
		ZombieMaleClassNames.Insert("ZmbM_HermitSkinny_Red");
		ZombieMaleClassNames.Insert("ZmbM_HikerSkinny_Blue");
		ZombieMaleClassNames.Insert("ZmbM_HikerSkinny_Green");
		ZombieMaleClassNames.Insert("ZmbM_HikerSkinny_Yellow");
		ZombieMaleClassNames.Insert("ZmbM_HunterOld_Autumn");
		ZombieMaleClassNames.Insert("ZmbM_HunterOld_Spring");
		ZombieMaleClassNames.Insert("ZmbM_HunterOld_Summer");
		ZombieMaleClassNames.Insert("ZmbM_HunterOld_Winter");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_beige");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_black");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_blue");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_bluechecks");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_brown");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_greenchecks");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_grey");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_khaki");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_magenta");
		ZombieMaleClassNames.Insert("ZmbM_Jacket_stripes");
		ZombieMaleClassNames.Insert("ZmbM_JoggerSkinny_Blue");
		ZombieMaleClassNames.Insert("ZmbM_JoggerSkinny_Green");
		ZombieMaleClassNames.Insert("ZmbM_JoggerSkinny_Red");
		ZombieMaleClassNames.Insert("ZmbM_JournalistSkinny");
		ZombieMaleClassNames.Insert("ZmbM_MechanicSkinny_Blue");
		ZombieMaleClassNames.Insert("ZmbM_MechanicSkinny_Green");
		ZombieMaleClassNames.Insert("ZmbM_MechanicSkinny_Grey");
		ZombieMaleClassNames.Insert("ZmbM_MechanicSkinny_Red");
		ZombieMaleClassNames.Insert("ZmbM_MotobikerFat_Beige");
		ZombieMaleClassNames.Insert("ZmbM_MotobikerFat_Black");
		ZombieMaleClassNames.Insert("ZmbM_MotobikerFat_Blue");
		ZombieMaleClassNames.Insert("ZmbM_NBC_Grey");
		ZombieMaleClassNames.Insert("ZmbM_NBC_White");
		ZombieMaleClassNames.Insert("ZmbM_NBC_Yellow");
		ZombieMaleClassNames.Insert("ZmbM_OffshoreWorker_Green");
		ZombieMaleClassNames.Insert("ZmbM_OffshoreWorker_Orange");
		ZombieMaleClassNames.Insert("ZmbM_OffshoreWorker_Red");
		ZombieMaleClassNames.Insert("ZmbM_OffshoreWorker_Yellow");
		ZombieMaleClassNames.Insert("ZmbM_ParamedicNormal_Black");
		ZombieMaleClassNames.Insert("ZmbM_ParamedicNormal_Blue");
		ZombieMaleClassNames.Insert("ZmbM_ParamedicNormal_Green");
		ZombieMaleClassNames.Insert("ZmbM_ParamedicNormal_Red");
		ZombieMaleClassNames.Insert("ZmbM_PatientSkinny");
		ZombieMaleClassNames.Insert("ZmbM_PatientSkinny_Winter");
		ZombieMaleClassNames.Insert("ZmbM_PatrolNormal_Autumn");
		ZombieMaleClassNames.Insert("ZmbM_PatrolNormal_Flat");
		ZombieMaleClassNames.Insert("ZmbM_PatrolNormal_PautRev");
		ZombieMaleClassNames.Insert("ZmbM_PatrolNormal_Summer");
		ZombieMaleClassNames.Insert("ZmbM_PatrolNormal_Winter");
		ZombieMaleClassNames.Insert("ZmbM_PolicemanFat");
		ZombieMaleClassNames.Insert("ZmbM_PolicemanSpecForce");
		ZombieMaleClassNames.Insert("ZmbM_PolicemanSpecForce_Heavy");
		ZombieMaleClassNames.Insert("ZmbM_priestPopSkinny");
		ZombieMaleClassNames.Insert("ZmbM_PrisonerSkinny");
		ZombieMaleClassNames.Insert("ZmbM_SkaterYoung_Blue");
		ZombieMaleClassNames.Insert("ZmbM_SkaterYoung_Brown");
		ZombieMaleClassNames.Insert("ZmbM_SkaterYoung_Green");
		ZombieMaleClassNames.Insert("ZmbM_SkaterYoung_Grey");
		ZombieMaleClassNames.Insert("ZmbM_SoldierNormal");
		ZombieMaleClassNames.Insert("ZmbM_usSoldier_Heavy_Woodland");
		ZombieMaleClassNames.Insert("ZmbM_usSoldier_normal_Desert");
		ZombieMaleClassNames.Insert("ZmbM_usSoldier_normal_Woodland");
		ZombieMaleClassNames.Insert("ZmbM_usSoldier_Officer_Desert");
		ZombieMaleClassNames.Insert("ZmbM_VillagerOld_Blue");
		ZombieMaleClassNames.Insert("ZmbM_VillagerOld_Green");
		ZombieMaleClassNames.Insert("ZmbM_VillagerOld_White");

		ZombieFemaleClassNames = new array<string>;
		ZombieFemaleClassNames.Insert("ZmbF_ArmyOfficer");
		ZombieFemaleClassNames.Insert("ZmbF_BlueCollarFat_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_BlueCollarFat_Green");
		ZombieFemaleClassNames.Insert("ZmbF_BlueCollarFat_Red");
		ZombieFemaleClassNames.Insert("ZmbF_BlueCollarFat_White");
		ZombieFemaleClassNames.Insert("ZmbF_CitizenANormal_Beige");
		ZombieFemaleClassNames.Insert("ZmbF_CitizenANormal_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_CitizenANormal_Brown");
		ZombieFemaleClassNames.Insert("ZmbF_CitizenBSkinny");
		ZombieFemaleClassNames.Insert("ZmbF_Clerk_Normal_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_Clerk_Normal_Green");
		ZombieFemaleClassNames.Insert("ZmbF_Clerk_Normal_Red");
		ZombieFemaleClassNames.Insert("ZmbF_Clerk_Normal_White");
		ZombieFemaleClassNames.Insert("ZmbF_ClerkFat_Black");
		ZombieFemaleClassNames.Insert("ZmbF_ClerkFat_BluePattern");
		ZombieFemaleClassNames.Insert("ZmbF_ClerkFat_GreyPattern");
		ZombieFemaleClassNames.Insert("ZmbF_ClerkFat_White");
		ZombieFemaleClassNames.Insert("ZmbF_DoctorSkinny");
		ZombieFemaleClassNames.Insert("ZmbF_eastSoldier_Heavy_Navy");
		ZombieFemaleClassNames.Insert("ZmbF_eastSoldier_Normal_Navy");
		ZombieFemaleClassNames.Insert("ZmbF_HikerSkinny_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_HikerSkinny_Green");
		ZombieFemaleClassNames.Insert("ZmbF_HikerSkinny_Grey");
		ZombieFemaleClassNames.Insert("ZmbF_HikerSkinny_Red");
		ZombieFemaleClassNames.Insert("ZmbF_JoggerSkinny_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_JoggerSkinny_Brown");
		ZombieFemaleClassNames.Insert("ZmbF_JoggerSkinny_Green");
		ZombieFemaleClassNames.Insert("ZmbF_JoggerSkinny_Red");
		ZombieFemaleClassNames.Insert("ZmbF_JournalistNormal_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_JournalistNormal_Green");
		ZombieFemaleClassNames.Insert("ZmbF_JournalistNormal_Red");
		ZombieFemaleClassNames.Insert("ZmbF_JournalistNormal_White");
		ZombieFemaleClassNames.Insert("ZmbF_MechanicNormal_Beige");
		ZombieFemaleClassNames.Insert("ZmbF_MechanicNormal_Green");
		ZombieFemaleClassNames.Insert("ZmbF_MechanicNormal_Grey");
		ZombieFemaleClassNames.Insert("ZmbF_MechanicNormal_Orange");
		ZombieFemaleClassNames.Insert("ZmbF_MilkMaidOld_Beige");
		ZombieFemaleClassNames.Insert("ZmbF_MilkMaidOld_Black");
		ZombieFemaleClassNames.Insert("ZmbF_MilkMaidOld_Green");
		ZombieFemaleClassNames.Insert("ZmbF_MilkMaidOld_Grey");
		ZombieFemaleClassNames.Insert("ZmbF_NurseFat");
		ZombieFemaleClassNames.Insert("ZmbF_NurseFat_Winter");
		ZombieFemaleClassNames.Insert("ZmbF_ParamedicNormal_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_ParamedicNormal_Green");
		ZombieFemaleClassNames.Insert("ZmbF_ParamedicNormal_Red");
		ZombieFemaleClassNames.Insert("ZmbF_PatientOld");
		ZombieFemaleClassNames.Insert("ZmbF_PatientOld_Winter");
		ZombieFemaleClassNames.Insert("ZmbF_PoliceWomanNormal");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_beige");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_Black");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_brown");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_checks");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_green");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_grey");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_red");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_stripes");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_white");
		ZombieFemaleClassNames.Insert("ZmbF_ShortSkirt_yellow");
		ZombieFemaleClassNames.Insert("ZmbF_SkaterYoung_Brown");
		ZombieFemaleClassNames.Insert("ZmbF_SkaterYoung_Striped");
		ZombieFemaleClassNames.Insert("ZmbF_SkaterYoung_Violet");
		ZombieFemaleClassNames.Insert("ZmbF_SoldierNormal");
		ZombieFemaleClassNames.Insert("ZmbF_SurvivorNormal_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_SurvivorNormal_Orange");
		ZombieFemaleClassNames.Insert("ZmbF_SurvivorNormal_Red");
		ZombieFemaleClassNames.Insert("ZmbF_SurvivorNormal_White");
		ZombieFemaleClassNames.Insert("ZmbF_usSoldier_Heavy_Desert");
		ZombieFemaleClassNames.Insert("ZmbF_usSoldier_Heavy_Woodland");
		ZombieFemaleClassNames.Insert("ZmbF_usSoldier_normal_Desert");
		ZombieFemaleClassNames.Insert("ZmbF_usSoldier_normal_Woodland");
		ZombieFemaleClassNames.Insert("ZmbF_VillagerOld_Blue");
		ZombieFemaleClassNames.Insert("ZmbF_VillagerOld_Green");
		ZombieFemaleClassNames.Insert("ZmbF_VillagerOld_Red");
		ZombieFemaleClassNames.Insert("ZmbF_VillagerOld_White");
	}

	static LWTL_Config Get()
	{
		if (!s_Instance)
			Load();

		return s_Instance;
	}

	static void Load()
	{
		s_Instance = new LWTL_Config();

		if (!GetGame().IsServer())
			return;

		if (!FileExist(DIR_PATH))
			MakeDirectory(DIR_PATH);

		if (FileExist(FILE_PATH))
			JsonFileLoader<LWTL_Config>.JsonLoadFile(FILE_PATH, s_Instance);

		s_Instance.Validate();

		// Rewrite the file so keys added by newer versions appear with their defaults
		JsonFileLoader<LWTL_Config>.JsonSaveFile(FILE_PATH, s_Instance);
	}

	// Tracer rounds share the lodge chance of their base caliber
	float GetCaliberLodgeChance(string ammo)
	{
		string caliber = ammo;
		if (caliber.IndexOf("Tracer") > 0)
			caliber = caliber.Substring(0, caliber.IndexOf("Tracer"));

		if (caliber == "Bullet_22") return LodgeChance_22;
		if (caliber == "Bullet_380") return LodgeChance_380;
		if (caliber == "Bullet_9x19") return LodgeChance_9x19;
		if (caliber == "Bullet_45ACP") return LodgeChance_45ACP;
		if (caliber == "Bullet_357") return LodgeChance_357;
		if (caliber == "Bullet_9x39") return LodgeChance_9x39;
		if (caliber == "Bullet_9x39AP") return LodgeChance_9x39AP;
		if (caliber == "Bullet_12GaugePellets") return LodgeChance_12GaugePellets;
		if (caliber == "Bullet_12GaugeSlug") return LodgeChance_12GaugeSlug;
		if (caliber == "Bullet_545x39") return LodgeChance_545x39;
		if (caliber == "Bullet_556x45") return LodgeChance_556x45;
		if (caliber == "Bullet_762x39") return LodgeChance_762x39;
		if (caliber == "Bullet_762x54") return LodgeChance_762x54;
		if (caliber == "Bullet_308Win") return LodgeChance_308Win;

		return LodgeChance_Unknown;
	}

	static int ClampInt(int value, int min, int max)
	{
		if (value < min)
			return min;

		if (value > max)
			return max;

		return value;
	}

	void Validate()
	{
		EnableMod = ClampInt(EnableMod, 0, 1);
		DamageSourcePreset = ClampInt(DamageSourcePreset, 0, 3);
		InstantDeathOnHeadshot = ClampInt(InstantDeathOnHeadshot, 0, 1);
		SprayGracePeriodSeconds = Math.Clamp(SprayGracePeriodSeconds, 0, 10);
		KillOnCombatLog = ClampInt(KillOnCombatLog, 0, 1);

		EnableScaledCooldown = ClampInt(EnableScaledCooldown, 0, 1);
		MinUnconCooldownSeconds = Math.Clamp(MinUnconCooldownSeconds, 5, 3600);
		MaxUnconCooldownSeconds = Math.Clamp(MaxUnconCooldownSeconds, MinUnconCooldownSeconds, 3600);
		MaxGSWCapacity = ClampInt(MaxGSWCapacity, 1, 20);
		NearDeathHealthValue = Math.Clamp(NearDeathHealthValue, 1, 100);
		WakeGraceSeconds = Math.Clamp(WakeGraceSeconds, 0, 600);

		AllowTeammateExtraction = ClampInt(AllowTeammateExtraction, 0, 1);
		AllowTeammateBandage = ClampInt(AllowTeammateBandage, 0, 1);
		AllowTeammateRevive = ClampInt(AllowTeammateRevive, 0, 1);
		TeammateReviveCooldownReductionSeconds = Math.Clamp(TeammateReviveCooldownReductionSeconds, 0, 3600);

		ExtractionTimeSeconds = Math.Clamp(ExtractionTimeSeconds, 1, 120);
		ExtractionBleedChancePercent = Math.Clamp(ExtractionBleedChancePercent, 0, 100);

		LodgeChance_Unknown = Math.Clamp(LodgeChance_Unknown, 0, 100);
		BulletLodgeRateFilterEnabled = ClampInt(BulletLodgeRateFilterEnabled, 0, 1);
		BulletLodgeRateWindowSeconds = Math.Clamp(BulletLodgeRateWindowSeconds, 0.1, 60);
		BulletLodgeRateStepPercent = Math.Clamp(BulletLodgeRateStepPercent, 0, 100);
		BulletLodgeMinChancePercent = Math.Clamp(BulletLodgeMinChancePercent, 0, 100);
		LodgeChance_22 = Math.Clamp(LodgeChance_22, 0, 100);
		LodgeChance_380 = Math.Clamp(LodgeChance_380, 0, 100);
		LodgeChance_9x19 = Math.Clamp(LodgeChance_9x19, 0, 100);
		LodgeChance_45ACP = Math.Clamp(LodgeChance_45ACP, 0, 100);
		LodgeChance_357 = Math.Clamp(LodgeChance_357, 0, 100);
		LodgeChance_9x39 = Math.Clamp(LodgeChance_9x39, 0, 100);
		LodgeChance_9x39AP = Math.Clamp(LodgeChance_9x39AP, 0, 100);
		LodgeChance_12GaugePellets = Math.Clamp(LodgeChance_12GaugePellets, 0, 100);
		LodgeChance_12GaugeSlug = Math.Clamp(LodgeChance_12GaugeSlug, 0, 100);
		LodgeChance_545x39 = Math.Clamp(LodgeChance_545x39, 0, 100);
		LodgeChance_556x45 = Math.Clamp(LodgeChance_556x45, 0, 100);
		LodgeChance_762x39 = Math.Clamp(LodgeChance_762x39, 0, 100);
		LodgeChance_762x54 = Math.Clamp(LodgeChance_762x54, 0, 100);
		LodgeChance_308Win = Math.Clamp(LodgeChance_308Win, 0, 100);
		MovementBleedCheckSeconds = Math.Clamp(MovementBleedCheckSeconds, 1, 3600);
		WalkBleedChancePercent = Math.Clamp(WalkBleedChancePercent, 0, 100);
		SprintBleedChancePercent = Math.Clamp(SprintBleedChancePercent, 0, 100);
		BleedStackSuppressionPerSourcePercent = Math.Clamp(BleedStackSuppressionPerSourcePercent, 0, 100);
		BleedStackSuppressionMaxPercent = Math.Clamp(BleedStackSuppressionMaxPercent, 0, 100);
		EnableBleedBalance = ClampInt(EnableBleedBalance, 0, 1);
		EnableGradualBleedReduction = ClampInt(EnableGradualBleedReduction, 0, 1);
		BleedDrainPercent = Math.Clamp(BleedDrainPercent, 0, 100);
		GradualBleedStepPercent = Math.Clamp(GradualBleedStepPercent, 0, 100);
		GradualBleedMinPercent = Math.Clamp(GradualBleedMinPercent, 0, 100);

		EnableZombieResurrection = ClampInt(EnableZombieResurrection, 0, 1);
		MinZombieSpawnDelaySeconds = Math.Clamp(MinZombieSpawnDelaySeconds, 1, 86400);
		MaxZombieSpawnDelaySeconds = Math.Clamp(MaxZombieSpawnDelaySeconds, MinZombieSpawnDelaySeconds, 86400);

		if (ZombieMaleClassNames.Count() == 0)
			ZombieMaleClassNames.Insert("ZmbM_HermitSkinny_Beige");

		if (ZombieFemaleClassNames.Count() == 0)
			ZombieFemaleClassNames.Insert("ZmbF_CitizenANormal_Beige");
	}
}
