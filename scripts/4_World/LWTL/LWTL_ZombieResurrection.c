class LWTL_ZombieResurrection
{
	static void Schedule(PlayerBase body)
	{
		LWTL_Config cfg = LWTL_Config.Get();
		if (cfg.EnableZombieResurrection == 0)
			return;

		float delaySeconds = Math.RandomFloat(cfg.MinZombieSpawnDelaySeconds, cfg.MaxZombieSpawnDelaySeconds);
		int delayMs = delaySeconds * 1000;
		GetGame().GetCallQueue(CALL_CATEGORY_SYSTEM).CallLater(LWTL_ZombieResurrection.SpawnFromBody, delayMs, false, body);

		Print("[LWTL] Body will turn into a zombie in " + delaySeconds.ToString() + " s");
	}

	static void SpawnFromBody(Object obj)
	{
		PlayerBase body = PlayerBase.Cast(obj);
		if (!body)
		{
			Print("[LWTL] Zombie spawn skipped: body no longer exists");
			return;
		}

		LWTL_Config cfg = LWTL_Config.Get();
		vector pos = body.GetPosition();

		// Without ECE_EQUIP_ATTACHMENTS the zombie starts naked, so only the player's gear ends up on it
		string className = PickClassName(cfg, body.IsMale());
		EntityAI zombie = EntityAI.Cast(GetGame().CreateObjectEx(className, pos, ECE_PLACE_ON_SURFACE | ECE_INITAI));
		if (!zombie)
		{
			Print("[LWTL] Zombie spawn failed for class " + className + ", retrying with default");
			className = "ZmbM_HermitSkinny_Beige";
			zombie = EntityAI.Cast(GetGame().CreateObjectEx(className, pos, ECE_PLACE_ON_SURFACE | ECE_INITAI));
		}

		if (!zombie)
		{
			Print("[LWTL] Zombie spawn failed, body left as is");
			return;
		}

		Print("[LWTL] Spawning zombie class " + className);

		GameInventory bodyInventory = body.GetInventory();
		for (int i = bodyInventory.AttachmentCount() - 1; i >= 0; i--)
		{
			EntityAI item = bodyInventory.GetAttachmentFromIndex(i);
			if (item)
				TransferAttachment(body, zombie, item);
		}

		EntityAI inHands = body.GetEntityInHands();
		if (inHands)
			body.GetHumanInventory().DropEntity(InventoryMode.SERVER, body, inHands);

		GetGame().ObjectDelete(body);
		Print("[LWTL] Body turned into zombie at " + pos.ToString());
	}

	static string PickClassName(LWTL_Config cfg, bool isMale)
	{
		array<string> pool;
		if (isMale)
			pool = cfg.ZombieMaleClassNames;
		else
			pool = cfg.ZombieFemaleClassNames;

		return pool.Get(Math.RandomInt(0, pool.Count()));
	}

	// Copies a worn item onto the zombie in the same slot and moves its contents across. Anything the zombie cannot wear keeps its contents and drops as loot.
	static void TransferAttachment(PlayerBase body, EntityAI zombie, EntityAI item)
	{
		InventoryLocation loc = new InventoryLocation;
		EntityAI copy = null;
		if (item.GetInventory().GetCurrentInventoryLocation(loc))
			copy = zombie.GetInventory().CreateAttachmentEx(item.GetType(), loc.GetSlot());

		if (copy)
		{
			copy.SetHealth("", "", item.GetHealth("", ""));
			MiscGameplayFunctions.TransferInventory(item, copy, body);
			GetGame().ObjectDelete(item);
		}
		else
		{
			body.GetInventory().DropEntity(InventoryMode.SERVER, body, item);
		}
	}
}
