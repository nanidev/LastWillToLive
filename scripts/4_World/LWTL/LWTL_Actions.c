class LWTL_ActionExtractBulletCB : ActionContinuousBaseCB
{
	override void CreateActionComponent()
	{
		float seconds = 8;
		if (m_ActionData.m_Player)
			seconds = m_ActionData.m_Player.LWTL_GetExtractSeconds();

		m_ActionData.m_ActionComponent = new CAContinuousTime(seconds);
	}
};

class LWTL_ActionExtractBulletBase : ActionContinuousBase
{
	void LWTL_ActionExtractBulletBase()
	{
		m_CallbackClass = LWTL_ActionExtractBulletCB;
		m_FullBody = true;
		m_StanceMask = DayZPlayerConstants.STANCEMASK_ERECT | DayZPlayerConstants.STANCEMASK_CROUCH;
		m_SpecialtyWeight = UASoftSkillsWeight.PRECISE_HIGH;
		m_Text = "Extract Lodged Bullet";
	}

	protected PlayerBase LWTL_GetPatient(ActionData action_data)
	{
		return null;
	}

	protected bool LWTL_IsAllowedTool(ItemBase item)
	{
		LWTL_Config cfg = LWTL_Config.Get();
		for (int i = 0; i < cfg.AllowedExtractionTools.Count(); i++)
		{
			if (item.IsKindOf(cfg.AllowedExtractionTools.Get(i)))
				return true;
		}

		return false;
	}

	protected bool LWTL_CanExtract(PlayerBase patient, ItemBase item)
	{
		if (!patient || !item)
			return false;

		if (patient.LWTL_GetGSWCount() <= 0)
			return false;

		return LWTL_IsAllowedTool(item);
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		PlayerBase patient = LWTL_GetPatient(action_data);
		if (!patient)
			return;

		LWTL_Config cfg = LWTL_Config.Get();
		patient.LWTL_RemoveGSW();

		Print("[LWTL] Bullet extracted, remaining GSW " + patient.LWTL_GetGSWCount().ToString());

		if (Math.RandomFloat01() * 100.0 < cfg.ExtractionBleedChancePercent)
			patient.LWTL_AddBleed("Spine2");
	}
};

class LWTL_ActionExtractBullet : LWTL_ActionExtractBulletBase
{
	void LWTL_ActionExtractBullet()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_BANDAGETARGET;
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTMan(UAMaxDistances.DEFAULT);
	}

	override typename GetInputType()
	{
		return ContinuousInteractActionInput;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		PlayerBase patient = PlayerBase.Cast(target.GetObject());
		if (!patient)
			return false;

		if (!patient.LWTL_AllowsTeammateAction(LWTL_TeammateFlag.EXTRACT))
			return false;

		return LWTL_CanExtract(patient, item);
	}

	override PlayerBase LWTL_GetPatient(ActionData action_data)
	{
		if (!action_data.m_Target)
			return null;

		return PlayerBase.Cast(action_data.m_Target.GetObject());
	}
};

class LWTL_ActionExtractBulletSelf : LWTL_ActionExtractBulletBase
{
	void LWTL_ActionExtractBulletSelf()
	{
		m_CommandUID = DayZPlayerConstants.CMD_ACTIONFB_BANDAGE;
	}

	override void CreateConditionComponents()
	{
		m_ConditionItem = new CCINonRuined();
		m_ConditionTarget = new CCTSelf();
	}

	override bool HasTarget()
	{
		return false;
	}

	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		if (!player || player.LWTL_IsNearDeath())
			return false;

		return LWTL_CanExtract(player, item);
	}

	override PlayerBase LWTL_GetPatient(ActionData action_data)
	{
		return action_data.m_Player;
	}
};

modded class ActionConstructor
{
	override void RegisterActions(TTypenameArray actions)
	{
		super.RegisterActions(actions);

		actions.Insert(LWTL_ActionExtractBullet);
		actions.Insert(LWTL_ActionExtractBulletSelf);
	}
};

modded class ItemBase
{
	override void SetActions()
	{
		super.SetActions();
		AddAction(LWTL_ActionExtractBullet);
		AddAction(LWTL_ActionExtractBulletSelf);
	}
};

modded class ActionBandageTarget
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		PlayerBase otherPlayer = PlayerBase.Cast(target.GetObject());
		if (otherPlayer && otherPlayer.LWTL_IsNearDeath() && !otherPlayer.LWTL_AllowsTeammateAction(LWTL_TeammateFlag.BANDAGE))
			return false;

		return super.ActionCondition(player, target, item);
	}
};

modded class ActionCPR
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		PlayerBase otherPlayer = PlayerBase.Cast(target.GetObject());
		if (otherPlayer && otherPlayer.LWTL_IsNearDeath() && !otherPlayer.LWTL_AllowsTeammateAction(LWTL_TeammateFlag.REVIVE))
			return false;

		return super.ActionCondition(player, target, item);
	}

	// Replaces vanilla finish handler (which does not call super) so near-death targets get no shock refill.
	override void OnFinishProgressServer(ActionData action_data)
	{
		PlayerBase other_player = PlayerBase.Cast(action_data.m_Target.GetObject());
		if (!other_player)
			return;

		if (!other_player.LWTL_IsNearDeath())
			other_player.GiveShock(5);

		other_player.LWTL_OnTeammateRevive();
	}
};

modded class ActionDefibrilateTarget
{
	override bool ActionCondition(PlayerBase player, ActionTarget target, ItemBase item)
	{
		PlayerBase otherPlayer = PlayerBase.Cast(target.GetObject());
		if (otherPlayer && otherPlayer.LWTL_IsNearDeath() && !otherPlayer.LWTL_AllowsTeammateAction(LWTL_TeammateFlag.REVIVE))
			return false;

		return super.ActionCondition(player, target, item);
	}

	override void OnFinishProgressServer(ActionData action_data)
	{
		super.OnFinishProgressServer(action_data);

		PlayerBase target_player = PlayerBase.Cast(action_data.m_Target.GetObject());
		if (target_player)
			target_player.LWTL_OnTeammateRevive();
	}
};
