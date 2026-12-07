# Last Will To Live

A DayZ mod that can turn lethal hits into a timed near-death state. A player is left down with a cooldown, bullets can stay lodged in the body, moving with them can cause bleeding, and teammates can help. When the cooldown ends, the player wakes up, even if nobody helps. Gameplay settings are controlled through a server-side `Config.json`.

- **Author:** nanidev
- **Game version:** DayZ 1.30 or newer
- **Type:** server + client mod (scripts, HUD imageset and config)
- **Licence:** MIT (see [LICENSE](LICENSE))
- **Support:** [ko-fi.com/nanidev](https://ko-fi.com/nanidev)

---

## Features

| Feature | What it does |
|---|---|
| **Near-death state** | Lethal damage from the configured sources puts the player into near-death. Health is held at `NearDeathHealthValue` and blood is kept above a floor, so bleeding cannot kill during the state. |
| **Damage sources** | `DamageSourcePreset` chooses what triggers near-death: firearms only, firearms plus melee and stun, everything except explosions and falls (default), or everything. |
| **Lethal headshots** | A headshot that would be lethal kills instantly by default (`InstantDeathOnHeadshot`). |
| **Spray grace** | Hits that land within `SprayGracePeriodSeconds` of the first one are absorbed. Later hits kill. |
| **Lodged bullets** | Non-lethal firearm hits can leave a bullet in the body. The chance depends on the ammo class (`LodgeChance_*`); unlisted classes use `LodgeChance_Unknown`. |
| **Rate filter** | Bullets lodged in quick succession lower the chance of the next one lodging (`BulletLodgeRate*`), so rapid fire cannot lodge reliably. |
| **Bullet HUD** | A bullet icon with a counter sits next to the vanilla status badges. It shows whenever the player has at least one lodged bullet. |
| **Cooldown** | Scales from `MinUnconCooldownSeconds` (one bullet) to `MaxUnconCooldownSeconds` (`MaxGSWCapacity` bullets). Turn `EnableScaledCooldown` off for a random value between the two. |
| **Movement bleeding** | Walking and sprinting with lodged bullets can start bleeding, each with its own chance, checked every `MovementBleedCheckSeconds`. Chances scale with the number of bullets. |
| **Teammate actions** | Teammates can extract bullets, bandage, and revive the player. Each action has its own toggle. A revive shortens the remaining cooldown by `TeammateReviveCooldownReductionSeconds`. |
| **Extraction** | Players can extract their own or a teammate's bullets using a tool from `AllowedExtractionTools`. Each extraction takes `ExtractionTimeSeconds` and can cause a bleed (`ExtractionBleedChancePercent`). |
| **Combat logging** | Logging out during near-death kills the player when `KillOnCombatLog` is on. |
| **Bleed balance** | Optional. Scales how fast bleeds drain blood and reduces stacking of gunshot bleeds (`EnableBleedBalance`). |
| **Zombie resurrection** | Optional. After a death, the body becomes a zombie wearing the same clothing after a random delay (`EnableZombieResurrection`). |

---

## For server owners

### Installation

1. Download the packed `@LastWillToLive` folder from [Releases](https://github.com/nanidev/LastWillToLive/releases), or build it yourself (see [Building](#building)). It must contain `mod.cpp`, `Addons\LastWillToLive.pbo`, its signature file and `Keys\LastWillToLive.bikey`.
2. Copy the folder into your server directory.
3. Add it to your launch parameters, for example `-mod=@LastWillToLive`. Clients need the same mod.
4. Copy `keys\LastWillToLive.bikey` into your server's `keys` folder. If you repack the mod, sign the PBO with your own key and ship your own `.bikey` instead. Private keys (`.biprivatekey`) are never included.

On Linux, preserve the packaged `Addons` folder name. The account running DayZ must have read and write access to the mod directories and read access to the files. DayZ can silently skip a mod when its directory is not writable. If an admin panel starts DayZ, check permissions for that panel's server account, not just the account that uploaded the files.

Restart the server. On the first mission start it creates:

```
<server profile>\LastWillToLive\Config.json
```

Lodged bullets are saved per player in `<server profile>\LastWillToLive\Players\`.

### Config.json

The file is created with defaults. Invalid values are corrected on load.

**Core**

| Option | Default | Meaning |
|---|---|---|
| `EnableMod` | `1` | Enables damage interception and bleed balance. Zombie resurrection has a separate toggle. |
| `DamageSourcePreset` | `2` | `0` firearms only, `1` firearms + melee + stun, `2` everything except explosions and falls, `3` everything. |
| `InstantDeathOnHeadshot` | `1` | Lethal headshots kill instantly. |
| `SprayGracePeriodSeconds` | `1.5` | Hits inside this window after the first one are absorbed. |
| `KillOnCombatLog` | `1` | Logging out during near-death kills the player. |
| `NearDeathHealthValue` | `10.0` | Health held during near-death. |
| `WakeGraceSeconds` | `90` | After waking, bleeding cannot drop blood below the near-death floor for this long, so the player can bandage. |

**Cooldown**

| Option | Default | Meaning |
|---|---|---|
| `EnableScaledCooldown` | `1` | `1` scales the cooldown with lodged bullets, `0` picks a random value between min and max. |
| `MinUnconCooldownSeconds` | `35` | Cooldown with one lodged bullet (or the minimum when random). |
| `MaxUnconCooldownSeconds` | `110` | Cooldown at `MaxGSWCapacity` bullets (or the maximum when random). |
| `MaxGSWCapacity` | `5` | Bullet count where the cooldown reaches its maximum. |

**Teammates**

| Option | Default | Meaning |
|---|---|---|
| `AllowTeammateExtraction` | `1` | Teammates can extract lodged bullets. |
| `AllowTeammateBandage` | `1` | Teammates can bandage the player. |
| `AllowTeammateRevive` | `1` | Teammates can revive the player. |
| `TeammateReviveCooldownReductionSeconds` | `5` | Time removed from the cooldown per revive pulse. |
| `ExtractionTimeSeconds` | `8` | Length of an extraction. |
| `ExtractionBleedChancePercent` | `60` | Chance an extraction causes a bleed. |
| `AllowedExtractionTools` | `HuntingKnife`, `KitchenKnife`, `Machete`, `Screwdriver`, `Lockpick` | Item classes accepted as extraction tools. |

**Lodge chances**

Each value is the percent chance that a non-lethal firearm hit leaves a bullet in the body. Values are server-tunable.

| Option | Default | Caliber |
|---|---|---|
| `LodgeChance_22` | `80` | .22 LR |
| `LodgeChance_380` | `75` | .380 ACP |
| `LodgeChance_9x19` | `70` | 9x19 Parabellum |
| `LodgeChance_45ACP` | `70` | .45 ACP |
| `LodgeChance_357` | `60` | .357 Magnum |
| `LodgeChance_9x39` | `65` | 9x39 |
| `LodgeChance_9x39AP` | `40` | 9x39 AP |
| `LodgeChance_12GaugePellets` | `50` | 12 gauge pellets |
| `LodgeChance_12GaugeSlug` | `35` | 12 gauge slug |
| `LodgeChance_545x39` | `40` | 5.45x39 |
| `LodgeChance_556x45` | `35` | 5.56x45 |
| `LodgeChance_762x39` | `45` | 7.62x39 |
| `LodgeChance_762x54` | `35` | 7.62x54R |
| `LodgeChance_308Win` | `30` | .308 Winchester |
| `LodgeChance_Unknown` | `70` | Any caliber not listed above, including modded ammo. |

Tracer rounds use the chance of their base caliber.

**Lodge rate filter**

| Option | Default | Meaning |
|---|---|---|
| `BulletLodgeRateFilterEnabled` | `1` | `1` lowers the chance for each recent lodge, `0` uses a flat chance. |
| `BulletLodgeRateWindowSeconds` | `3` | How far back recent lodges are counted. |
| `BulletLodgeRateStepPercent` | `6` | Points removed from the chance for each recent lodge. |
| `BulletLodgeMinChancePercent` | `5` | Floor for the chance. A caliber set to `0` never lodges. |

**Movement bleeding**

| Option | Default | Meaning |
|---|---|---|
| `MovementBleedCheckSeconds` | `10` | How often the walk and sprint bleed chance is rolled. |
| `WalkBleedChancePercent` | `5` | Chance per check while walking with lodged bullets. |
| `SprintBleedChancePercent` | `10` | Chance per check while sprinting with lodged bullets. |

**Bleed balance**

| Option | Default | Meaning |
|---|---|---|
| `EnableBleedBalance` | `1` | `0` keeps vanilla bleeding. `1` turns on the options below. |
| `BleedDrainPercent` | `50` | Flat mode: percent of vanilla blood loss for each bleed. |
| `EnableGradualBleedReduction` | `1` | `1` makes each bleed drain less as more bleeds stack. `0` uses the flat drain. |
| `GradualBleedStepPercent` | `10` | Gradual mode: drain drop for each bleed beyond the first. |
| `GradualBleedMinPercent` | `50` | Gradual mode: lowest drain per bleed. |
| `BleedStackSuppressionPerSourcePercent` | `20` | Each existing bleed lowers the chance a new gunshot wound adds another. |
| `BleedStackSuppressionMaxPercent` | `80` | Cap on that suppression. |

**Zombie resurrection**

| Option | Default | Meaning |
|---|---|---|
| `EnableZombieResurrection` | `1` | The body becomes a zombie after a death. |
| `MinZombieSpawnDelaySeconds` | `60` | Shortest delay before the zombie appears. |
| `MaxZombieSpawnDelaySeconds` | `300` | Longest delay before the zombie appears. |
| `ZombieMaleClassNames` / `ZombieFemaleClassNames` | Vanilla zombie classes | A male body becomes a random male entry, a female body a random female entry. |

### Compatibility

- The mod adds scripts, a HUD imageset and config. It does not change vanilla item or structure data.
- Lodged bullet persistence is separate from the vanilla save.

---

## Known limitations

- **Early release.** Please report bugs with your server `script_*.log` (search for `[LWTL]`).
- Lodge chances per caliber are hand-set starting values, not measured. Tune them on your server.
- Clients use built-in defaults for `AllowedExtractionTools`. Changing that list in the server config does not reach clients.

---

## Building

Requirements: Windows, [DayZ Tools](https://store.steampowered.com/app/830640/DayZ_Tools/) installed from Steam and the `P:` drive mounted from DayZ Tools.

1. Create a signing key once with `DSCreateKey.exe` (from DayZ Tools) and store it outside the repo as `%USERPROFILE%\.dayz-keys\LastWillToLive.biprivatekey`. Copy the matching `LastWillToLive.bikey` into the same folder.
2. Run the build:

```powershell
.\build.ps1
# or, with DayZ Tools somewhere else
.\build.ps1 -DayZToolsPath "D:\Steam\steamapps\common\DayZ Tools"
```

The packed mod is written to `build\@LastWillToLive` (ignored by git). If you sign with your own key, use your own `.bikey` in the server `keys` folder.

## Repository layout

```
config.cpp        CfgPatches and CfgMods
mod.cpp           Launcher metadata
scripts/          Enforce Script (3_Game, 4_World, 5_Mission)
textures/         HUD imageset and atlas for the bullet icon
keys/             Public signing key (.bikey) shipped with the mod
build.ps1         Packs and signs the mod with DayZ Tools
CHANGELOG.md      Release notes
```

## Support the mod

Last Will To Live is free and open source. If you enjoy it and want to say thanks, you can buy me a coffee on Ko-fi: **[ko-fi.com/nanidev](https://ko-fi.com/nanidev)**. It is never required, and every bug report and kind word helps just as much.

## Credits

Built on vanilla DayZ assets and scripts by Bohemia Interactive. DayZ is a trademark of Bohemia Interactive a.s.; this mod is not affiliated with or endorsed by them.
