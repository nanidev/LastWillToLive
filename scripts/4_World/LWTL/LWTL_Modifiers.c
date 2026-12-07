modded class ShockMdfr
{
	override float GetRefillSpeed(PlayerBase player)
	{
		if (player && player.LWTL_IsNearDeath())
			return 0;

		return super.GetRefillSpeed(player);
	}
}

modded class ShockDamageMdfr
{
	override bool ActivateCondition(PlayerBase player)
	{
		if (player && GetGame().IsServer() && player.LWTL_InWakeGrace())
			return false;

		return super.ActivateCondition(player);
	}
}
