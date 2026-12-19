# Audible Traffic Radios

A mod for Cyberpunk 2077 2.5 and 2.51 that lets you hear the radios playing in traffic cars, through the
game's own car radio sound.

## What it changes

Some of this is the game's own and only held back; some is new.

**The game's own, made to work:**

- **Traffic radios play.** A station that only traffic cars are tuned to plays. Without this, a traffic car's
  radio is tuned but its station never plays.
- **Other radios keep playing while your car radio is on.** The game otherwise silences every station your own
  car radio is not tuned to: traffic, world radios and street music.
- **Morro Rock on every list that names it.** Six cars' station lists misspell Morro Rock, so those cars never
  play it.

**New:**

- **Each car has its own level.** Traffic radios play between +0 and +9 dB over the game's own car radio level,
  most near the middle and a few quiet or loud. A car keeps its level whenever its radio restarts.
- **Muffled from inside a car.** In first person in a car, traffic radios are muffled the way the game already
  muffles traffic noise (-4 dB and a low-pass filter). Third person, or broken glass, lets more through.
- **Muffled by walls.** Walls muffle traffic radios the way they muffle the game's other radios.
- **Traffic radios keep playing through fights and a wanted level.** The game silences them while combat or
  police music plays; your own radio still follows the game's rules (or RadioXL's switches).
- **Open cars sound open.** A car with a door open or torn off, a window down or broken, or no roof, sounds less
  muffled, a little louder and fills more of the street's echo the more of it is open. Each car class keeps its
  own sound.
- **Your own car follows your radio volume.** Your car heard from outside (summoned, or parked with its radio on)
  plays at a fixed level and follows the Car Radio volume slider, so at 0 it is silent outside too.
- **Every station is as likely as the next.** A traffic car picks evenly from its own station list. The game leans
  towards stations already playing nearby.
- **Windows down.** One traffic car in four drives with a front window down, with or without its radio on.
- **Quest cars are left out.** A car placed by a quest or the world plays no traffic radio until you take it.
- **More stations on traffic.** Growl FM, Impulse, Dark Star and Royal Blue Radio, which no traffic car plays in
  the base game, are on themed cars: Growl FM on most cars, Impulse on sports cars, Dark Star on gang and nomad
  cars, Royal Blue Radio on executive cars and limousines.

What you hear is the game's own car radio sound: each car class's own filtering, so it sounds like music from
inside a car with the windows up, and the game's own distance falloff, fading out by about 35 m. A phone call
does not lower them; the game's own dialogue rules may lower them briefly while someone nearby speaks. A car that leaves traffic (one you get out of, or one hit, fleeing or
abandoned) keeps its level and opens up with its doors and windows like any other.

No sound bank is shipped or replaced: the changes are made to the sound data the game has loaded. Every address is
verified before it is used, and on any other game build the plugin logs a line and changes nothing.

**How it works, for modders:** [docs/HOW-IT-WORKS.md](docs/HOW-IT-WORKS.md) - the game's radio gate, the mix,
and the Wwise techniques (editing loaded objects in memory, per-voice parameters, the audio lock).

## Settings

In the Mod Settings menu, under Audible Traffic Radios:

- **Traffic radio volume (dB)**: -12 to +6, 0 by default. Moves every traffic radio, and your own car heard from
  outside. Each car keeps its own level around it.
- **Difference between cars (dB)**: 0 to 12, 9 by default. How far apart the loudest and the quietest car are. At 0
  every car is equally loud.
- **Cars with their radio on (%)**: 0 to 100. 30, the default, is the game's own chance, which differs a little by car.
- **Cars with windows down (%)**: 0 to 100, 25 by default. 0 leaves every window up.
- **While your car radio is on**: off brings back the game's rule that only your own station plays.
- **In fights and with a wanted level**: off lets combat and police music silence traffic radios, as in the game.
- **Stations traffic cars can play**: a switch for each of the game's stations. RadioXL's stations have their own
  traffic setting in RadioXL.
- **Your car's radio is heard from outside**: off silences your own vehicles on the street.

## Install

Install the archive with a mod manager, or extract it into the game folder. Requires:

- [RED4ext](https://www.nexusmods.com/cyberpunk2077/mods/2380)
- [redscript](https://www.nexusmods.com/cyberpunk2077/mods/1511)
- [Mod Settings](https://www.nexusmods.com/cyberpunk2077/mods/4885)

One download serves game 2.5 and 2.51. On game 2.31, use version 1.1.0.

**To hear more than four stations at once, install
[Radioport Fixes](https://www.nexusmods.com/cyberpunk2077/mods/33838) 1.4.0 or later.** The game plays only the four
nearest stations, so on a busy street some traffic radios are silent. Radioport Fixes lifts that limit.

Use it or Immersive NPC Car Stereos, not both: both make traffic cars play music, so with both a car can play
two at once.

[Immersive Audio Distance](https://www.nexusmods.com/cyberpunk2077/mods/36809) is compatible and recommended. It
makes traffic car radios fade with distance the way sound does in the open, and each car keeps its own level on top
of that fade. On its own it does not make traffic radios heard.

## Build

```powershell
pwsh -File plugin\build.ps1                # the release DLL
pwsh -File plugin\build.ps1 -Variant tune  # the tuning build
```

One DLL serves 2.5 and 2.51, whose RED4ext.SDK type layouts are the same. It is compiled against the SDK commit
pinned in `plugin/builds.json`, which `build.ps1` exports from a RED4ext.SDK clone (`-SdkRepo`).
The addresses the plugin uses for each game build are in `plugin/src/Build.hpp`. The tuning build reads
`atr_tune.txt` beside the DLL and logs its own per-frame cost. It is for development only.

## License

Licensed under the [MIT License](LICENSE). Use, change and share this mod and its source,
including in your own mods. Keep the licence notice with any copy.

## Disclaimer

This mod was developed with the assistance of an LLM. All in-game testing and code validation was
performed by a human. No rogue AIs were permitted through the Blackwall.
