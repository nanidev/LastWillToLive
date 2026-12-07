modded class BleedingSourcesManagerServer
{
	override void ProcessHit(float damage, EntityAI source, int component, string zone, string ammo, vector modelPos)
	{
		float suppression = LWTL_GetGunshotBleedSuppression();
		if (suppression > 0 && Math.RandomFloat01() < suppression)
			return;

		super.ProcessHit(damage, source, component, zone, ammo, modelPos);
	}

	// Skipping the whole roll with probability s leaves a new gunshot bleed at (1 - s) of its vanilla chance.
	protected float LWTL_GetGunshotBleedSuppression()
	{
		if (!m_Player || !m_Player.LWTL_IsFirearmHitInProgress())
			return 0;

		LWTL_Config cfg = LWTL_Config.Get();
		if (cfg.EnableMod == 0 || cfg.EnableBleedBalance == 0)
			return 0;

		float percent = GetBleedingSourcesCount() * cfg.BleedStackSuppressionPerSourcePercent;
		percent = Math.Min(percent, cfg.BleedStackSuppressionMaxPercent);
		return percent / 100.0;
	}
};

modded class BleedingSource
{
	override void OnUpdateServer(float deltatime, float blood_scale, bool no_blood_loss)
	{
		super.OnUpdateServer(deltatime, blood_scale * LWTL_GetBleedDrainScale(), no_blood_loss);
	}

	// Scales only the blood drain; the blood pool and regen stay vanilla.
	protected float LWTL_GetBleedDrainScale()
	{
		LWTL_Config cfg = LWTL_Config.Get();
		if (cfg.EnableMod == 0 || cfg.EnableBleedBalance == 0)
			return 1;

		if (cfg.EnableGradualBleedReduction == 0)
			return cfg.BleedDrainPercent / 100.0;

		// The first bleed drains at vanilla rate, so a single bleed feels unchanged
		BleedingSourcesManagerServer manager = m_Player.GetBleedingManagerServer();
		if (!manager)
			return 1;

		float reduction = (manager.GetBleedingSourcesCount() - 1) * cfg.GradualBleedStepPercent;
		float percent = Math.Clamp(100 - reduction, cfg.GradualBleedMinPercent, 100);
		return percent / 100.0;
	}
};
