# Zion Trail

An *Oregon Trail*-style survival game for the Pip-Boy 3000 Mk V, set in the Fallout world. Unofficial fan project.

> **v1.0.0.** This is the Pip-Boy 3000 Mk V version of the 3000a game. It has been run on the author's Pip-Boy 3000 Mk V, but the latest changes (the colours matched to the Pip-Boy's own palette, no blank screen while a scene loads) are **not confirmed on the device yet**, so the first run may need a round of fixes. It needs about 10 KB of free Storage on the first start (see Notes). If it crashes, or the colours look wrong, please open an issue and attach `MEM.LOG`, `ZNAT.LOG`, the Pip-Boy's console log and, if you can, a photo of the screen.

## Info

|                               |                                                                                                                    |
| ----------------------------- | ------------------------------------------------------------------------------------------------------------------ |
| **Name**                      | Zion Trail                                                                                                         |
| **Version**                   | v1.0.0                                                                                                             |
| **Author**                    | LlamaYeYe                                                                                                          |
| **Device**                    | Pip-Boy 3000 Mk V (the Fallout TV series Pip-Boy)                                                                  |
| **Pip-Boy 3000a version**     | [Zion-Trail-3000a](https://github.com/LlamaYeYe/Zion-Trail-3000a)                                                  |
| **Website(s)**                | [Pip-Boy](https://www.Pip-Boy.com)                                                                                 |

## Description

Inspired by the classic 1990 DOS game *The Oregon Trail*. Lead your party 2,000 miles from the Capital Wasteland to Zion, the canyon from the *Honest Hearts* DLC, and try to get everyone there alive.

- Pick a leader (Trader, Mechanic or Scavenger) and travel with four companions: an Eyebot, a BoS Outcast, Dogmeat and Roxie.
- Keep the party fed, watered and healthy. Dirty water is cheap but irradiated, purified water costs more and is safe. Use Stimpaks and RadAway on your travellers, and fix the Eyebot with Scrap Metal + Electronics.
- Hunt for food, fight creatures such as giant mantises, yao guai, cazadores and Rad Scorpions, and survive White Legs raids.
- Trade with townsfolk, take quests from strangers who flag you down on the trail, and repair your weapons along the way.

## Controls

| Input                   | Action                                                                                                                                                      |
| ----------------------- | ----------------------------------------------------------------------------------------------------------------------------------------------------------- |
| Left wheel (turn)       | Moves the cursor up and down. In the Narrows it steers the raft between the three lanes.                                                                    |
| Left wheel (press)      | Picks the highlighted item. On the trail it stops the cart and opens the trail menu. While the text of a page is still typing out, it shows the rest first. |
| Right wheel (turn)      | Scrolls lists, turns pages and changes values (shop amounts).                                                                                               |
| Hold left wheel (2 s)   | Leave the game; the power button does the same. The game lets go of the screen and controls first.                                                          |

The main menu has **Game Mechanics and Control Functions**, 16 short pages that explain the controls and how the game works.

## Notes

- **Install:** download the release zip and unzip it onto the SD card. It is already laid out for the card: it holds the `APPINFO` and `USER` folders, which merge with the folders already there. Zion Trail then shows in the Apps list. If an older Zion Trail is on the card, delete its `USER/ZION_TRAIL` folder first so no old file is left. After a restart of the Pip-Boy, start Zion Trail first: the Pip-Boy has less free memory after every app it has run.
- **Pip-Boy 3000a:** the 3000a version has its own repository, linked above.
- **Bugs and feedback:** please open an issue on GitHub.
- The leader sets your caps and your score: Calloway the Trader (1,200 caps), Tilly Torque the Mechanic (800 caps, score x2) or Magpie the Scavenger (500 caps, score x3). Less money is harder and scores more.
- The trail has 22 stops across 6 legs, 5 river crossings and a fork at Springdale Gate: the Narrows raft run or the safe Rim Road. Twice the road splits in two and one way is a death trap: scout ahead, listen to a roadside radio, or turn back in time.
- Along the road there are places to stop and search: a gas station, a diner, a chapel, a vault door, a radio station, a barn, a pile of wrecked cars, an abandoned caravan, a crashed vertibird and a row of graves. A game has only a few of them (3 to 6, never the same kind twice), at random miles at least 100 miles apart, drawn again for every new game; the cart halts at each one and you choose whether to search it for a day or go on. The Pitt is no place to shop or sleep: you can search the steel mill or press on, and the first shop after Allegheny Ridge is the Midwest Waystation.
- Things are spread out: after something happens, or after a place by the road, the next day or two are quiet, and after a stop the next day too.
- Food, water and ammo cost more than they did; a stranger with a job is rare (one every few hundred miles at most), and out in the last two legs a deathclaw may come out on the road.
- Repair kits are never a sure find: the first one turns up about six times in ten, the next less often, and when none turns up it is a spare part. Any of the five can be the one who takes a hit (Eyebot too, from a blast, a rockfall or a mauling, not from a bite).
- Weapons wear out and break in fights, and repair kits mend them. Eyebot never falls ill; only a fight can hurt it, and it heals only by resting or with scrap metal and electronics.
- Music and sound effects play, and the Volume Adjustment entry on the main menu sets each one.
- A trail cannot be saved: leaving ends the run. The top 10 scores are kept in the Hall of Zion, and after a run you can send your score to the online scoreboard with your phone (a QR code).
- This repo is laid out like the SD card: the `APPINFO` folder and the `USER` folder, which holds the launcher `ziontrail.js` and `ZION_TRAIL/` with every game file directly in it (the release zip is laid out the same way). The picture is 400 x 300, centred on the 480 x 320 screen. A screen that has to be read from the card says Loading... at the top for a moment the first time you reach it.
- The game needs about 3,800 free blocks of memory to start. With less, it says so on the screen and you can leave or try anyway. If a file is missing or damaged, the screen says so. It writes two small log files on the SD card: `ZNAT.LOG` (at every start, see Colour screen) and `MEM.LOG` (one line each time a screen loads; it is there to find memory problems in this version, and you can delete it at any time). On the first start it also copies three small files (about 9 KB in all: `zionnat`, `zionhyb` and `zionhd`) into the Pip-Boy's own Storage, so that code can run from flash instead of memory. It does this only when Storage has room, it never touches the Pip-Boy's own files and it never runs a Storage clean-up. If there is no room, `ZNAT.LOG` says so. Those three files stay in Storage until Storage is cleared.

## Colour screen

The game draws its pictures in full colour, from the author's own colour art: every scene has its own colours, and so do the characters, animals and supply icons. The Pip-Boy's normal screen has four shades of one colour (your theme colour), so the game sends its picture to the LCD itself with a small piece of compiled C code, `ZNAT.BIN` (its source, `ZNAT.c`, is in this repo). It writes the LCD directly, never touches the LCD timing register, and the only things it puts in flash are the three small Storage files described in Notes. The text, frames and menus use your Pip-Boy's own colour: the game reads the palette the Pip-Boy is using (`g.theme`), so a green, amber or blue Pip-Boy looks right, and the four levels are the same ones the Pip-Boy's own screen uses (the odd lines a little darker, like the Pip-Boy's scan lines). If the game cannot read it, it uses the Pip-Boy's own green. to change those four colours, put four colours of 6 hex digits, one a line, in a file `ZUI.TXT` next to `ZNAT.BIN` (the first one is the background).

- **Loading a scene:** while a big new picture is read from the card, the game draws it from the top down. On the 3000a the screen goes blank for that moment, but a switched-off display shows white on the Mk V, so the Mk V version has no blank screen: the display stays on and the scene draws in.
- **ZNAT.LOG:** at every start the game writes `ZNAT.LOG` next to `ZNAT.BIN`. It says `C screen 4: on`, or `off` and the reason (not enough memory, `ZNAT.BIN` missing and so on). When it is off, the game uses the Pip-Boy's own screen and still plays.
- **If the Pip-Boy froze or restarted** while the game was starting, `ZNAT.TRY` stays on the card and the game keeps the Pip-Boy's own screen until you delete `ZNAT.TRY`.
- **To turn the colour off for good,** delete `ZNAT.BIN`.
- **Memory:** the colour screen needs about 850 free blocks of memory at the start of the game. If it cannot start, the note under the menu rows says why (for example `memory 800 of 853`); a restart of the Pip-Boy, then this game first, usually fixes it.
- **Tested on:** the author's Pip-Boy 3000 Mk V (earlier builds of this version) and a PC stand-in (every picture drawn and compared with its stored data, the colour table checked field by field, many random plays, the colour levels checked against several Pip-Boy themes, low memory and full Storage). The latest changes are not confirmed on the device yet. The 3000a version has run on a real Pip-Boy 3000a (`ZNAT.LOG` said `C screen 4: on` and the colours showed).

## Sound Effects

The Stimpak, RadAway, weapon repair and caps sound effects were generated with AI, created from scratch for this project to fit the Fallout / Pip-Boy feel. They contain no audio taken from the Fallout games or the Pip-Boy firmware. Files ending in `-AI-SFX` are AI-generated.

| File                      | Used for                                  |
| ------------------------- | ----------------------------------------- |
| `STIMPAK-AI-SFX.wav`      | Using a Stimpak                           |
| `RADAWAY-AI-SFX.wav`      | Using RadAway                             |
| `REPAIRWEAPON-AI-SFX.wav` | Repairing a weapon, and fixing the Eyebot |
| `BOTTLE_CAPS-AI-SFX.wav`  | Receiving caps                            |

### Other audio

These are not AI-generated:

- **Music:** "Lazy Morning Coffee" (menus), "Prairie Dogs" (trail) and "Hot Pursuit" (fights) by Geoff Harvey, from [Pixabay](https://pixabay.com/users/geoffharvey-9096471/).
- **`MYSTERIOUS_STRANGER.wav`:** "Western stand-off", a sound effect by [ejah_music](https://pixabay.com/users/ejah_music-32986949/), from Pixabay.
- **`GAME_OVER.wav`:** a sound effect by [freesound_community](https://pixabay.com/users/freesound_community-46691455/), from Pixabay.
- **`WIN.wav`:** the Reached Zion fanfare, made for this game.

## License

The `-AI-SFX` sound effects are dedicated to the public domain under [CC0 1.0](https://creativecommons.org/publicdomain/zero/1.0/). Use them however you like, no credit needed.

The music and the Pixabay sound effects listed under Other audio are not covered by CC0. They stay with their authors.

<!-- Add the license for the game code here. -->

## Credits

- All pictures are the author's own pixel art. Music and sounds are credited above.
- The way the native code is loaded and called follows [PipStream](https://github.com/AidansLab/PipStreamApp) by Aidan Lee-Calamera ([@AidansLab](https://github.com/AidansLab)). Writing the picture straight to the LCD is his method too (PipStream, PIPDEC.c; Atomic GB and GBC use it as well).

## Disclaimer

Zion Trail is an unofficial, non-commercial fan project. Fallout, Pip-Boy, Stimpak, RadAway and related names are trademarks of Bethesda Softworks and ZeniMax Media. The Pip-Boy 3000 Mk V hardware (the Fallout TV series Pip-Boy) is made by The Wand Company. This project is not affiliated with, endorsed by or sponsored by Bethesda, ZeniMax, The Wand Company or the owners of *The Oregon Trail*.
