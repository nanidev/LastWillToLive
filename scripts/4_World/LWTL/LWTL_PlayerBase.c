class LWTL_PersistedBullets
{
	static const string DIR_PATH = "$profile:LastWillToLive\\Players";

	int GSW;
}

modded class PlayerBase
{
	static const float LWTL_BLOOD_FLOOR = 3500.0;

	bool m_LWTL_NearDeath;
	int m_LWTL_GSWCount;
	int m_LWTL_TeammateFlags;
	float m_LWTL_ExtractSeconds;

	protected float m_LWTL_EnterTime;
	protected ref array<float> m_LWTL_LodgeTimes;
	protected float m_LWTL_CooldownEnd;
	protected float m_LWTL_WakeGraceEnd;
	protected float m_LWTL_WakeTime;
	protected float m_LWTL_MoveBleedAccumulator;
	protected bool m_LWTL_Recovering;
	protected bool m_LWTL_Ticking;
	protected bool m_LWTL_ZombieScheduled;
	protected bool m_LWTL_Dead;
	protected bool m_LWTL_FirearmHit;
	protected bool m_LWTL_KillPending;
	protected string m_LWTL_KillReason;

	void PlayerBase()
	{
		RegisterNetSyncVariableBool("m_LWTL_NearDeath");
		RegisterNetSyncVariableInt("m_LWTL_GSWCount", 0, 20);
		RegisterNetSyncVariableInt("m_LWTL_TeammateFlags", 0, 7);
		RegisterNetSyncVariableFloat("m_LWTL_ExtractSeconds", 1, 120, 1);
	}

	override void EEInit()
	{
		super.EEInit();

		if (GetGame().IsServer())
			LWTL_SyncConfigValues();
	}

	override void EEDelete(EntityAI parent)
	{
		super.EEDelete(parent);
		LWTL_StopTick();
	}

	override void EEKilled(Object killer)
	{
		super.EEKilled(killer);

		if (GetGame().IsServer())
		{
			m_LWTL_Dead = true;
			LWTL_ClearState();
			LWTL_DeletePersistedGSW();
			if (!m_LWTL_ZombieScheduled)
			{
				m_LWTL_ZombieScheduled = true;
				LWTL_ZombieResurrection.Schedule(this);
			}
		}
	}

	// Runs before damage is applied. Vanilla sends the death animation as soon as health reaches 0 inside EEHitBy,
	// so a lethal hit must be stopped here or the player ends up stuck in the death command instead of unconscious.
	override bool EEOnDamageCalculated(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		if (GetGame().IsServer() && !m_LWTL_Dead && damageResult)
		{
			if (LWTL_InterceptHit(damageResult, damageType, source, component, dmgZone, ammo, modelPos))
				return false;
		}

		return super.EEOnDamageCalculated(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);
	}

	override void EEHitBy(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos, float speedCoef)
	{
		m_LWTL_FirearmHit = damageType == DamageType.FIRE_ARM;
		super.EEHitBy(damageResult, damageType, source, component, dmgZone, ammo, modelPos, speedCoef);
		m_LWTL_FirearmHit = false;

		if (!m_LWTL_KillPending)
			return;

		m_LWTL_KillPending = false;
		if (GetGame().IsServer() && !m_LWTL_Dead && IsAlive())
			LWTL_Kill(m_LWTL_KillReason);
	}

	// Returns true when the damage must not be applied because it was turned into (or absorbed by) the near-death state.
	protected bool LWTL_InterceptHit(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos)
	{
		LWTL_Config cfg = LWTL_Config.Get();
		if (cfg.EnableMod == 0 || !LWTL_IsEligibleHit(cfg, damageType, ammo))
			return false;

		if (m_LWTL_NearDeath)
		{
			if (LWTL_IsLethalHeadHit(cfg, damageResult, dmgZone))
			{
				LWTL_QueueKill("headshot while near-death");
				return false;
			}

			if (LWTL_GetNow() - m_LWTL_EnterTime >= cfg.SprayGracePeriodSeconds)
			{
				LWTL_QueueKill("hit after grace period");
				return false;
			}

			LWTL_AbsorbHit(cfg, damageType);
			LWTL_ProcessHitBleeding(damageResult, damageType, source, component, dmgZone, ammo, modelPos);
			return true;
		}

		if (damageResult.GetDamage("", "Health") < GetHealth("", "Health"))
		{
			LWTL_TryLodgeBullet(cfg, damageType, ammo);
			return false;
		}

		// Locked until health is fully restored, so a second hit during recovery is a normal death
		if (m_LWTL_Recovering)
			return false;

		if (LWTL_IsLethalHeadHit(cfg, damageResult, dmgZone))
			return false;

		LWTL_EnterNearDeath(cfg, damageType);
		LWTL_ProcessHitBleeding(damageResult, damageType, source, component, dmgZone, ammo, modelPos);
		return true;
	}

	protected void LWTL_TryLodgeBullet(LWTL_Config cfg, int damageType, string ammo)
	{
		if (damageType != DamageType.FIRE_ARM)
			return;

		if (Math.RandomFloat01() * 100 >= LWTL_GetLodgeChance(cfg, ammo))
			return;

		LWTL_AddGSW(cfg);
		LWTL_RecordLodgeTime();
		SetSynchDirty();
		Print("[LWTL] Bullet lodged on non-lethal hit, GSW " + m_LWTL_GSWCount.ToString());
	}

	// Each lodge still inside the window lowers the chance for the next roll. Missed rolls are not recorded.
	protected float LWTL_GetLodgeChance(LWTL_Config cfg, string ammo)
	{
		float chance = cfg.GetCaliberLodgeChance(ammo);
		// A caliber set to 0 never lodges, so the minimum floor does not apply
		if (chance <= 0)
			return 0;

		if (cfg.BulletLodgeRateFilterEnabled == 0)
			return chance;

		LWTL_PruneLodgeTimes(cfg);
		return Math.Max(cfg.BulletLodgeMinChancePercent, chance - cfg.BulletLodgeRateStepPercent * m_LWTL_LodgeTimes.Count());
	}

	protected void LWTL_RecordLodgeTime()
	{
		if (!m_LWTL_LodgeTimes)
			m_LWTL_LodgeTimes = new array<float>;

		m_LWTL_LodgeTimes.Insert(LWTL_GetNow());
	}

	protected void LWTL_PruneLodgeTimes(LWTL_Config cfg)
	{
		if (!m_LWTL_LodgeTimes)
			m_LWTL_LodgeTimes = new array<float>;

		float now = LWTL_GetNow();
		while (m_LWTL_LodgeTimes.Count() > 0 && now - m_LWTL_LodgeTimes.Get(0) > cfg.BulletLodgeRateWindowSeconds)
			m_LWTL_LodgeTimes.Remove(0);
	}

	protected bool LWTL_IsLethalHeadHit(LWTL_Config cfg, TotalDamageResult damageResult, string dmgZone)
	{
		if (cfg.InstantDeathOnHeadshot == 0)
			return false;

		if (dmgZone == "Brain")
			return true;

		return dmgZone == "Head" && damageResult.GetDamage("Head", "Health") >= GetHealth("Head", "Health");
	}

	// The suppressed hit never reaches vanilla EEHitBy, so its bleed roll is done here
	protected void LWTL_ProcessHitBleeding(TotalDamageResult damageResult, int damageType, EntityAI source, int component, string dmgZone, string ammo, vector modelPos)
	{
		BleedingSourcesManagerServer manager = GetBleedingManagerServer();
		if (!manager)
			return;

		m_LWTL_FirearmHit = damageType == DamageType.FIRE_ARM;
		manager.ProcessHit(damageResult.GetDamage(dmgZone, "Blood"), source, component, dmgZone, ammo, modelPos);
		m_LWTL_FirearmHit = false;
	}

	// The hit is allowed through so vanilla plays a proper death; EEHitBy forces the kill if the damage was too small
	protected void LWTL_QueueKill(string reason)
	{
		m_LWTL_KillPending = true;
		m_LWTL_KillReason = reason;
		Print("[LWTL] Lethal hit let through: " + reason);
	}

	override void OnConnect()
	{
		super.OnConnect();

		if (GetGame().IsServer())
			LWTL_LoadPersistedGSW();
	}

	override void OnDisconnect()
	{
		super.OnDisconnect();

		if (!GetGame().IsServer())
			return;

		if (m_LWTL_NearDeath && LWTL_Config.Get().KillOnCombatLog == 1)
			LWTL_Kill("disconnected while near-death");

		LWTL_SavePersistedGSW();
	}

	bool LWTL_IsNearDeath()
	{
		return m_LWTL_NearDeath;
	}

	bool LWTL_IsFirearmHitInProgress()
	{
		return m_LWTL_FirearmHit;
	}

	protected string LWTL_GetPersistPath(PlayerIdentity identity)
	{
		return LWTL_PersistedBullets.DIR_PATH + "\\" + identity.GetId() + ".json";
	}

	// Lodged bullets live in their own file, not the vanilla character save, so pre-mod characters still load cleanly.
	protected void LWTL_SavePersistedGSW()
	{
		if (!GetGame().IsServer())
			return;

		PlayerIdentity identity = GetIdentity();
		if (!identity)
			return;

		if (m_LWTL_GSWCount <= 0)
		{
			LWTL_DeletePersistedGSW();
			return;
		}

		if (!FileExist(LWTL_PersistedBullets.DIR_PATH))
			MakeDirectory(LWTL_PersistedBullets.DIR_PATH);

		LWTL_PersistedBullets data = new LWTL_PersistedBullets();
		data.GSW = m_LWTL_GSWCount;
		JsonFileLoader<LWTL_PersistedBullets>.JsonSaveFile(LWTL_GetPersistPath(identity), data);

		Print("[LWTL] Saved " + m_LWTL_GSWCount.ToString() + " lodged bullet(s)");
	}

	protected void LWTL_LoadPersistedGSW()
	{
		PlayerIdentity identity = GetIdentity();
		if (!identity)
			return;

		string path = LWTL_GetPersistPath(identity);
		if (!FileExist(path))
			return;

		LWTL_PersistedBullets data = new LWTL_PersistedBullets();
		JsonFileLoader<LWTL_PersistedBullets>.JsonLoadFile(path, data);

		m_LWTL_GSWCount = LWTL_Config.ClampInt(data.GSW, 0, LWTL_Config.Get().MaxGSWCapacity);
		if (m_LWTL_GSWCount > 0)
			LWTL_EnsureTick();

		SetSynchDirty();
		Print("[LWTL] Restored " + m_LWTL_GSWCount.ToString() + " lodged bullet(s) on login");
	}

	protected void LWTL_DeletePersistedGSW()
	{
		PlayerIdentity identity = GetIdentity();
		if (!identity)
			return;

		string path = LWTL_GetPersistPath(identity);
		if (FileExist(path))
			DeleteFile(path);
	}

	bool LWTL_AllowsTeammateAction(int flag)
	{
		return (m_LWTL_TeammateFlags & flag) != 0;
	}

	int LWTL_GetGSWCount()
	{
		return m_LWTL_GSWCount;
	}

	float LWTL_GetExtractSeconds()
	{
		return m_LWTL_ExtractSeconds;
	}


	void LWTL_RemoveGSW()
	{
		if (m_LWTL_GSWCount > 0)
			m_LWTL_GSWCount = m_LWTL_GSWCount - 1;

		LWTL_SavePersistedGSW();
		SetSynchDirty();
	}

	void LWTL_SyncConfigValues()
	{
		LWTL_Config cfg = LWTL_Config.Get();

		int flags = 0;
		if (cfg.AllowTeammateExtraction == 1)
			flags = flags | LWTL_TeammateFlag.EXTRACT;
		if (cfg.AllowTeammateBandage == 1)
			flags = flags | LWTL_TeammateFlag.BANDAGE;
		if (cfg.AllowTeammateRevive == 1)
			flags = flags | LWTL_TeammateFlag.REVIVE;

		m_LWTL_TeammateFlags = flags;
		m_LWTL_ExtractSeconds = cfg.ExtractionTimeSeconds;
		SetSynchDirty();
	}

	void LWTL_AddBleed(string selection)
	{
		BleedingSourcesManagerServer manager = GetBleedingManagerServer();
		if (manager)
			manager.AttemptAddBleedingSourceBySelection(selection);
	}

	void LWTL_OnTeammateRevive()
	{
		if (!GetGame().IsServer() || !m_LWTL_NearDeath)
			return;

		m_LWTL_CooldownEnd = m_LWTL_CooldownEnd - LWTL_Config.Get().TeammateReviveCooldownReductionSeconds;
		Print("[LWTL] Teammate revive reduced cooldown, remaining " + LWTL_GetRemainingCooldown().ToString() + "s");
	}

	protected float LWTL_GetNow()
	{
		return GetGame().GetTime() / 1000.0;
	}

	protected float LWTL_GetRemainingCooldown()
	{
		if (!m_LWTL_NearDeath)
			return 0;

		float remaining = m_LWTL_CooldownEnd - LWTL_GetNow();
		if (remaining < 0)
			return 0;

		return remaining;
	}

	protected bool LWTL_IsEligibleHit(LWTL_Config cfg, int damageType, string ammo)
	{
		if (cfg.DamageSourcePreset == 0)
			return damageType == DamageType.FIRE_ARM;

		if (cfg.DamageSourcePreset == 1)
			return damageType == DamageType.FIRE_ARM || damageType == DamageType.CLOSE_COMBAT || damageType == DamageType.STUN;

		if (cfg.DamageSourcePreset == 3)
			return true;

		if (damageType == DamageType.EXPLOSION)
			return false;

		if (ammo.IndexOf("FallDamage") == 0)
			return false;

		return true;
	}

	protected float LWTL_RollCooldown(LWTL_Config cfg)
	{
		if (cfg.EnableScaledCooldown == 0)
			return Math.RandomFloat(cfg.MinUnconCooldownSeconds, cfg.MaxUnconCooldownSeconds);

		int count = m_LWTL_GSWCount;
		if (count < 1)
			count = 1;

		float t = 0.0;
		if (cfg.MaxGSWCapacity > 1)
			t = (count - 1) / (cfg.MaxGSWCapacity - 1.0);

		t = Math.Clamp(t, 0.0, 1.0);
		return Math.Lerp(cfg.MinUnconCooldownSeconds, cfg.MaxUnconCooldownSeconds, t);
	}

	protected void LWTL_AddGSW(LWTL_Config cfg)
	{
		if (m_LWTL_GSWCount < cfg.MaxGSWCapacity)
			m_LWTL_GSWCount = m_LWTL_GSWCount + 1;

		LWTL_SavePersistedGSW();
		LWTL_EnsureTick();
	}

	protected void LWTL_EnterNearDeath(LWTL_Config cfg, int damageType)
	{
		m_LWTL_NearDeath = true;
		m_LWTL_EnterTime = LWTL_GetNow();
		m_LWTL_MoveBleedAccumulator = 0;

		if (damageType == DamageType.FIRE_ARM)
			LWTL_AddGSW(cfg);

		m_LWTL_CooldownEnd = m_LWTL_EnterTime + LWTL_RollCooldown(cfg);

		LWTL_RestoreZoneHealth();
		LWTL_ApplyNearDeathVitals(cfg);
		RequestUnconsciousness(true);
		SetSynchDirty();
		LWTL_EnsureTick();

		Print("[LWTL] Near-death entered, GSW " + m_LWTL_GSWCount.ToString() + ", cooldown " + LWTL_GetRemainingCooldown().ToString() + "s, blood " + GetHealth("GlobalHealth", "Blood").ToString());
	}

	protected void LWTL_AbsorbHit(LWTL_Config cfg, int damageType)
	{
		if (damageType == DamageType.FIRE_ARM)
		{
			LWTL_AddGSW(cfg);

			float extendedEnd = LWTL_GetNow() + LWTL_RollCooldown(cfg);
			if (extendedEnd > m_LWTL_CooldownEnd)
				m_LWTL_CooldownEnd = extendedEnd;
		}

		LWTL_RestoreZoneHealth();
		LWTL_ApplyNearDeathVitals(cfg);
		SetSynchDirty();

		Print("[LWTL] Grace-period hit absorbed, GSW " + m_LWTL_GSWCount.ToString());
	}

	protected void LWTL_ApplyNearDeathVitals(LWTL_Config cfg)
	{
		SetHealth("", "Health", cfg.NearDeathHealthValue);
		SetHealth("", "Shock", 10);
		LWTL_HoldBlood();
	}

	// Restores per-zone and global Health/Shock only. Blood is left alone so bleeding carries over.
	protected void LWTL_RestoreZoneHealth()
	{
		DamageZoneMap zonesMap = new DamageZoneMap();
		DamageSystem.GetDamageZoneMap(this, zonesMap);
		array<string> zones = zonesMap.GetKeyArray();

		SetHealth("", "Health", GetMaxHealth("", "Health"));
		SetHealth("", "Shock", GetMaxHealth("", "Shock"));

		foreach (string zone : zones)
		{
			SetHealth(zone, "Health", GetMaxHealth(zone, "Health"));
			SetHealth(zone, "Shock", GetMaxHealth(zone, "Shock"));
		}
	}

	protected void LWTL_HoldBlood()
	{
		if (GetHealth("GlobalHealth", "Blood") < LWTL_BLOOD_FLOOR)
			SetHealth("GlobalHealth", "Blood", LWTL_BLOOD_FLOOR);
	}

	// Keeps vanilla from waking the player early (shock refill) or killing them with shock before the cooldown ends
	protected void LWTL_HoldShock()
	{
		if (GetHealth("", "Shock") > 10)
			SetHealth("", "Shock", 10);
	}

	protected void LWTL_Wake()
	{
		m_LWTL_NearDeath = false;
		m_LWTL_CooldownEnd = 0;
		m_LWTL_WakeTime = LWTL_GetNow();
		m_LWTL_WakeGraceEnd = m_LWTL_WakeTime + LWTL_Config.Get().WakeGraceSeconds;
		m_LWTL_Recovering = true;
		SetHealth("", "Shock", GetMaxHealth("", "Shock"));
		RequestUnconsciousness(false);
		SetSynchDirty();
		LWTL_EnsureTick();

		Print("[LWTL] Woke up, GSW " + m_LWTL_GSWCount.ToString() + ", wake grace " + LWTL_Config.Get().WakeGraceSeconds.ToString() + "s, blood " + GetHealth("GlobalHealth", "Blood").ToString());
	}

	// A wake request can be ignored if it lands while the unconscious animation is still starting, so repeat it briefly
	protected void LWTL_EnsureAwake()
	{
		if (LWTL_GetNow() - m_LWTL_WakeTime > 6 || !IsUnconscious())
			return;

		SetHealth("", "Shock", GetMaxHealth("", "Shock"));
		RequestUnconsciousness(false);
	}

	// Server-side only. Pauses vanilla low-blood shock drain (which re-knocks the player out) after waking.
	bool LWTL_InWakeGrace()
	{
		return LWTL_GetNow() < m_LWTL_WakeGraceEnd;
	}

	void LWTL_Kill(string reason)
	{
		Print("[LWTL] Final death: " + reason);
		LWTL_ClearState();
		SetHealth("", "", 0.0);
	}

	protected void LWTL_ClearState()
	{
		m_LWTL_NearDeath = false;
		m_LWTL_Recovering = false;
		m_LWTL_GSWCount = 0;
		m_LWTL_CooldownEnd = 0;
		m_LWTL_MoveBleedAccumulator = 0;
		LWTL_StopTick();
		SetSynchDirty();
	}

	protected void LWTL_EnsureTick()
	{
		if (m_LWTL_Ticking)
			return;

		m_LWTL_Ticking = true;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(this.LWTL_Tick, 1000, true);
	}

	protected void LWTL_StopTick()
	{
		if (!m_LWTL_Ticking)
			return;

		m_LWTL_Ticking = false;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).Remove(this.LWTL_Tick);
	}

	protected void LWTL_Tick()
	{
		if (!IsAlive() || (!m_LWTL_NearDeath && !m_LWTL_Recovering && m_LWTL_GSWCount <= 0 && !LWTL_InWakeGrace()))
		{
			LWTL_StopTick();
			return;
		}

		if (m_LWTL_NearDeath)
		{
			if (LWTL_GetNow() >= m_LWTL_CooldownEnd)
			{
				LWTL_Wake();
			}
			else
			{
				LWTL_HoldBlood();
				LWTL_HoldShock();
			}

			return;
		}

		// Bleeding cannot kill or knock out the player during the wake grace, which gives time to bandage
		if (LWTL_InWakeGrace())
		{
			LWTL_HoldBlood();
			LWTL_EnsureAwake();
		}

		if (m_LWTL_Recovering && GetHealth("", "Health") >= GetMaxHealth("", "Health"))
		{
			m_LWTL_Recovering = false;
			Print("[LWTL] Fully recovered, last will can trigger again");
		}

		if (m_LWTL_GSWCount > 0)
			LWTL_MovementBleedTick(LWTL_Config.Get());
	}

	protected void LWTL_MovementBleedTick(LWTL_Config cfg)
	{
		m_LWTL_MoveBleedAccumulator = m_LWTL_MoveBleedAccumulator + 1.0;
		if (m_LWTL_MoveBleedAccumulator < cfg.MovementBleedCheckSeconds)
			return;

		m_LWTL_MoveBleedAccumulator = 0;

		float percent = LWTL_GetMovementBleedPercent(cfg);
		if (percent <= 0)
			return;

		float chance = percent * m_LWTL_GSWCount;
		if (chance > 100)
			chance = 100;

		if (Math.RandomFloat01() * 100.0 < chance)
		{
			string selection = "LeftFoot";
			if (Math.RandomFloat01() < 0.5)
				selection = "RightFoot";

			LWTL_AddBleed(selection);
			Print("[LWTL] Movement bleed from lodged bullets (" + selection + ")");
		}
	}

	//! Engine speed: 0 idle, 1 walk, 2 run, 3 sprint
	protected float LWTL_GetMovementSpeed()
	{
		HumanCommandMove hcm = GetCommand_Move();
		if (!hcm)
			return 0;

		return hcm.GetCurrentMovementSpeed();
	}

	protected float LWTL_GetMovementBleedPercent(LWTL_Config cfg)
	{
		float speed = LWTL_GetMovementSpeed();

		if (speed >= 2.5)
			return cfg.SprintBleedChancePercent;

		if (speed > 0.1)
			return cfg.WalkBleedChancePercent;

		return 0;
	}
}
