# Features - Audible Traffic Radios

## Enabled or expanded
Every feature is one of two kinds, and a new one is added here as one or the other.
- **Enabled:** the shipped game already has it (data, sounds, code) and it is held back or broken; the mod makes it
  work and adds nothing of its own.
- **Expanded:** new behaviour, built from the game's own pieces where it can be.

| Feature | Kind | What is the game's own |
| --- | --- | --- |
| Traffic-only stations play | Enabled | the stations, receivers and car radio voicing; one gate byte stops them |
| Other radios play while the player's car radio is on | Enabled | the stations; one rule silences them |
| Morro Rock on the six misspelt lists | Enabled | the lists; a typo in them |
| A level per car (0 to +9 dB, weighted to the middle) | Expanded | the mixer and its `veh_engage_moving_faster` control |
| Muffled from inside a car | Expanded | `veh_interior` and vanilla's traffic-noise values (-4 dB, low-pass 25) |
| Muffled by walls | Expanded | the world radio's own `game_occlusion` curves |
| Open-air cars, graded | Expanded | each car class's EQ (only its treble shelf moves) and the doors, windows and glass the game tracks |
| Your own car heard from outside follows the Car Radio slider | Expanded | the game's own slider curve for the car radio, applied to the car's outside voice |
| Open cars fill the street's echo | Expanded | the game's own area reverb, which each traffic radio already sends to; only the amount moves |
| Through fights and a wanted level | Expanded | combat and police music's own duck on the traffic radio bus, set to 0 |
| Growl FM, Impulse, Dark Star, Royal Blue on themed traffic lists | Expanded | the stations and the list mechanism; the theming follows vanilla's (Delamain, Villefort) |
| An even station pick | Expanded | the stations and the car's own list; the game's pick leans towards stations already playing |
| Windows down on some traffic cars | Expanded | the window state, pose and open-air sound; the game never opens them on traffic |
| Quest and world cars left out | Expanded | `IsCrowdVehicle`; the mod's own louder level made these heard |
| Settings: stations, windows, your own car | Expanded | nothing; Mod Settings page |
| HKGN on ordinary traffic cars (game 2.5 on) | Expanded | the station, which the game puts on no traffic list, and the list mechanism |

## Game builds
- [x] Game 2.5 and 2.51 in one DLL, each with its own address table in `plugin/src/Build.hpp`, picked by its byte checks. The addresses below are 2.31's; the tables hold the rest. 2.31 stays on 1.1.0.

## Implemented
- [x] A station that only traffic cars are tuned to plays (radio mode 1: one byte in the station's silent
  predicate, `0x2a7831`).
- [x] Other radios keep playing while the player's car radio is on (radio mode 2: the cold branch's `sete al`
  becomes `xor al, al; nop`, reached through the predicate's `jne` at `+0xab`).
- [x] A level per car: the NPC car radio mixer (398448775) at the top of a range (+9 dB), each radio voice lowered
  by its own share (0 to 9 dB) through `veh_engage_moving_faster` set per playing id
  (`SetRTPCValueByPlayingID`, `0x1acf6a0`), the parameter's smoothing bypassed.
  - [x] Weighted to the middle (mean of three hashes).
  - [x] Keyed on the car (`TrafficVehicleEmitter +0x138` entity id), so a restarted radio keeps its level; a kind 3
    emitter keeps the same id at `+0x108`, so a car keeps its level as it leaves traffic.
  - [x] Every new voice levelled on the next frame; about 1 µs per frame measured.
- [x] Muffled from inside a car: the mixer follows the game's `veh_interior` at vanilla's traffic-noise values
  (-4 dB, low-pass 25). Wwise's lock is tried, never waited on.
- [x] Open-air traffic cars, graded: each car's openness (0 to 1) adds a weight per window down (0.25), door open
  (0.5), door torn off (0.75) and shattered pane (0.25, `Glass::IsShattered`, `0x273094`); 1 for no side windows
  (`hasSideWindows` false, or a `targa`/`cabrio` `player_audio_resource`). Doors and windows read through RTTI every
  250 ms; kind 3 cars are read by their `+0x108` id.
  - [x] Openness is `atr_open_air` (this plugin's own game parameter) on the car's Wwise game object, 250 ms glide.
  - [x] Only each receiver EQ's treble shelf fades, to 0 dB at 1 (the closed body); bass, mid and reverb bands keep
    CDPR's sound per car class. Curves attached to the effects at load (`CAkFxBase` `SetRTPC`, `0x1b50b20`):
    exclusive, absolute, unscaled, five points.
  - [x] The EQ output takes off the loudness the lift adds (6.9 / 5.9 / 2.4 / 1.0 dB by receiver) and adds 3 dB,
    so every open car type is 3 dB louder and the balance between types holds.
- [x] Muffled by walls: the world radio's two `game_occlusion` curves (volume 0 to -12 dB, low-pass 0 to 57)
  attached to the NPC mixer once at load (`SetRTPC` virtual, `0x1adda50`).
- [x] Through fights and a wanted level: the -96 dB duck that combat and police music put on the NPC radio bus is
  set to 0 on both ducking buses (`+0x110` list, entry target `+0x08`, volume `+0x0c`).
- [x] An even station pick (T140): `RadioSystem::GetRandomStation` hooked by hash; every station on the car's list equally likely, police and switched-off stations out.
- [x] Settings page through Mod Settings (redscript, `r6/scripts/AudibleTrafficRadios/`): a switch per vanilla station (T143), the share of traffic cars with a window down (T130, 25%), the player's own car heard from outside (T129), the volume (-12 to +6 dB on the mixer), the difference between cars (0 to 12 dB around +4.5), the share of cars with their radio on (30 = the game's own), other radios while the car radio is on, and through fights and a wanted level.
- [x] Windows down on a share of traffic cars (T130): the state set before `EvaluateWindowState`, so it is there from the car's creation; driver's window, and the front passenger's on two in five of them.
- [x] Cars outside traffic silenced (T162): not a crowd vehicle when created, not the player's, stolen or driven by the player.
- [x] Every address and byte is verified before use; on any other game build the plugin logs and does nothing.
- [x] Tuning build (`ATR_TUNE`): `atr_tune.txt` (`levels`, `muffle`, `open 1` for every car fully open,
  `weights <window> <door> <torn-off> <pane>`) applied live; every 10 s a `perf:`, `cars:` and `playing:` line
  (each car's level and openness); a `level:` line as each radio starts; an EQ view (a `SetParam` hook logging
  every gain, Q and output the Parametric EQs receive); `atr_live.txt` for the Radio Probe Overlay, which draws
  each car's receiver, level and openness on it.
- [x] `docs/HOW-IT-WORKS.md`: the technical write-up for modders.

## Verified in game (Testing)
- 2026-12-19: difference between cars: live voices all level at 0 on both games; on 2.5, spread wider at 12 and back to the same levels at 9.
- 2026-12-19: volume: the mixer reads -3, 9 and 15 dB at -12, 0 and +6 (2.5); -12 took the diegetic meter from -31 to -45 dB.
- 2026-12-19 (2.5): radio chance: at 0 no radio started after the change; back at 30 every sound set holds the game's value.
- 2026-12-19: other radios off while V's car radio is on: every radio in earshot silent (4.6 on 2.5, 1.6 on 2.51), playing again when switched on.
- 2026-12-19: wanted level with the fight setting off: traffic radios silent on the meter; on: -26 dB (2.5) and -19 dB (2.51) under the police music.
- 2026-12-19 (2.51): a setting saved through Mod Settings applies at once and is there after a restart.
- 2026-12-19 (2.51): even pick, same spot and setup with RadioXL stations, 10 minutes: 7.1 different stations a minute (5.4 before), top three 32% of 186 picks (36%), up to 8 stations within 35 m (6).
- 2026-12-19 (2.51): stations switched off are not picked, River's car goes silent, seven cars panicked out of traffic keep their radio, and the own-car switch silences the summoned 911.
- 2026-12-19: share of traffic cars with a window down at the 25% setting: 21 of 73 on 2.51, 31 of 133 on 2.5.
- 2026-12-19 (2.5): even pick, Kabuki, Radioport Fixes 1.4.0, 10 minutes: 7.7 different stations a minute (4.9 before), top three 32% of 193 picks (36%), up to 8 stations within 35 m (6).
- 2026-12-19 (2.5): only Ritual FM switched on: 54 of 54 picks after the change. All 14 station names resolve.
- 2026-12-19 (2.5): windows: 5 of 15 cars open at creation (90 to 146 m), none changed after; the glass drops at about 80 m in 0.3 s and does not move below 75 m (31 cars).
- 2026-12-19 (2.5): `Vehicle.sobchak_vehicle` with its radio on goes silent; a truck that left traffic in a panic keeps its radio.
- 2026-12-19 (2.5): own-car switch off: the summoned 911 is silenced as its radio starts. A normal exit turns the car and radio off together, and nothing comes back on (two tries); a jump out at speed leaves the car on for 11 s, by the game's own script.
- 2026-10-07: the player's own car (summoned, radio on, player outside) is recognised by `IsPlayerVehicle`, set to
  the top of the range, and follows the Car Radio slider on the voice: -9.0 dB at 50, -16.0 at 25, -96 at 0, back
  at 100 (ctx `+0x88`).
- 2026-10-07: an open car's area reverb send reads -16.0 dB closed and -5.0 dB open on the voice (send view,
  `CAkBehavioralCtx::GetAuxSendsValues` ctx `+0xb0`); wall occlusion reads exactly -12.0 dB and low-pass 57 on the
  voice (ctx `+0x88`, `+0x90`) inside an apartment.
- 2026-10-07: a car leaving traffic keeps its level (two cars, +3.3 dB before and after) and its emitter's
  `+0x108` matched its traffic `+0x138` (four cars); kind 3 cars read as vehicles and opened (0.25, 0.50).
- 2026-10-07: both duck lines logged at load; traffic radios heard through a wanted level and a fight by ear.
- 2026-10-05: traffic car radios heard at the game's own car radio voicing, on vanilla and RadioXL stations; the
  mixer object keeps one address through save loads and the main menu.
- 2026-10-06: per-car levels land (`/t3`, per playing id); 14 of 14 restarted cars came back at the same level;
  no glide after the bypass; hijacking hands over to the player's receiver within 0.3 s; a car leaving traffic
  (kind 3) keeps playing after a 0.1 s cut; police music silences traffic radios (metered); other radios play in
  the player's car; levels 0 to 12 chosen by ear, then the ceiling lowered to +9 by ear (some cars too loud).
- 2026-10-06: the try-the-lock muffling's `perf:` line averages 1.8 to 2.7 µs with radios playing (worst 13 to
  184 µs); with open-air cars and occlusion, 3.5 to 5 µs.
- 2026-10-06: walls muffle traffic radios (the Japantown apartment: `game_occlusion` 1.00 on every traffic radio,
  no longer heard indoors; 0.00 to 0.90 on the street).
- 2026-10-06: open-air cars: every car found as a vehicle (93 of 93 reads); a Thorton Galena switched clear when
  its driver's window and door were opened from the live bridge and back when closed, three door rounds in a row.
- 2026-10-06: a Mizutani Shion went open on a shattered pane and stayed open; a Chevalier Emperor went open when
  its front-left door was torn off (both from the live bridge, heard by the user).
- 2026-10-06: the graded fade, read through the EQ view and heard on sports (Quadra Turbo), truck (Kaukaz Zeya) and
  low-end (Thorton Galena) cars: the treble shelf steps evenly (-20 to 0, -24 to 0), the other bands hold, one
  shattered pane and a torn-off door step the same way.
- 2026-10-06: in-car muffling lands exactly (first person: mixer +9 to +5 dB, low-pass 0 to 25, back in third
  person, about 1 s each way), heard by the user. Scan cost with open-air cars: 1.6 to 6 µs average (levels and
  muffling about 3, reading the cars up to 1.4, open-air up to 0.8); the tuning build's overlay file write had
  added 10 to 25 µs and now runs outside the timed scan.

## Pending checks

## Planned
- [x] A preview build for the author of Immersive NPC Car Stereos: GitHub pre-release `v0.1.0-preview`
  (2026-10-06), the release DLL verified in game first.
- [x] Second preview: GitHub pre-release `v0.1.0-preview.2` (2026-10-07), the release DLL verified in game (all ten
  load lines) and the uploaded zip's DLL hash-matched to it.
- [x] Open-air cars by ear in normal play: a long quest chain and a lot of driving, nothing off (user, 2026-10-07).
- [-] A versioned API for Immersive NPC Car Stereos: not needed (2026-10-07). The two mods play different audio
  and call nothing of each other's; revisit only if that author wants their mod to drive this one.
- [x] More station variety on traffic cars: the stations no shipped list carries go onto themed lists, and the
  six misspelt Morro Rock entries are corrected.
- [x] Why only three or four stations are heard on traffic at once (2026-11-02, Kabuki, game 2.5): about 6 cars near
  the player have engine sound and 30% of them start a radio (the game's own chance, kept), and the traffic picker
  (`RadioSystem::GetRandomStation(ArraySpan)`) sends 60% of picks to a station already playing and, once 4 stations
  are active, only to those. The last 7 starts in the run all landed on the 2 active stations. Backlog T140.
