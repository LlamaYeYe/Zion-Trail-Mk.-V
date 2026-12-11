# Zion Trail v1.0.0

### Info

**Author:** LlamaYeYe

**Website(s):**

- [Pip-Boy](https://www.Pip-Boy.com)
- [Pip-Boy 3000 Mk V Apps](https://github.com/CodyTolene/pip-boy-3000-mk-v-apps)

### Description

A Fallout flavored Oregon Trail, now playable on the Pip-Boy! Lead a party of
five (you, an Eyebot, Dogmeat, a BoS Outcast and Roxie, a sledgehammer fighter)
about 2,000 miles from the Capital Wasteland to Zion Canyon, the setting of
Honest Hearts. Buy supplies, set your pace and rations, go hunting, ford rivers,
shoot the Narrows on a raft, fight White Legs raiders, super mutants and the
creatures of the wasteland, and try to arrive with everyone alive. Your score
goes in the Hall of Zion.

### Controls

| Input                  | Action                                                                                   |
| ---------------------- | ---------------------------------------------------------------------------------------- |
| Left wheel (rotate)    | Moves the cursor up and down. In the Narrows it steers the raft between the three lanes. |
| Left wheel (press)     | Picks the highlighted item. On the trail it stops the car and opens the trail menu.      |
| Left wheel (hold 2 s)  | Leaves the game.                                                                         |
| Top wheel (rotate)     | Scrolls lists, turns pages and changes values (shop amounts).                            |
| Top-right torch button | Not used by the game: it stays the Pip-Boy's own flashlight button.                      |
| Power button           | Sleeps the Pip-Boy. The game lets go of the screen and controls first.                   |

The main menu has **Game Mechanics and Control Functions**, 20 pages that
explain everything in the game.

### Notes

- Pick a leader: Calloway the Trader (1,600 caps), Tilly Torque the Mechanic
  (800 caps, score x2) or Magpie the Scavenger (400 caps, score x3). Less money
  is harder and scores more.
- The trail has 18 stops across 6 legs, 5 river crossings and a fork at
  Springdale Gate: the Narrows raft run or the safe Rim Road.
- Weapons wear out and break in fights, and repair kits mend them. Eyebot never
  falls ill; only a fight can hurt it, and it heals only by resting or with
  scrap metal and electronics.
- Music and sound effects play, and the Volume Adjustment entry on the main menu
  sets each one.
- A trail cannot be saved: leaving ends the run. The top 10 scores are kept in
  the Hall of Zion, and after a run you can send your score to the online
  scoreboard with your phone (a QR code).
- To install, unzip the release zip onto the Pip-Boy's card: it holds the
  `APPINFO` and `USER` folders, which merge with the folders already there.
- This repo keeps every game file flat in the root, next to the `APPINFO`
  folder. On the card the launcher is `USER/ziontrail.js` and the rest of the
  game lives in `USER/ZION_TRAIL/`, with every file directly in that folder (the
  release zip is laid out that way). A screen that has to be read from the card
  says Loading... for a moment the first time you reach it. If the game cannot
  start, the screen says why. It writes no log files.

### Credits

All pictures are the author's own pixel art. The game borrows names, creatures
and setting from the Fallout series, which belongs to Bethesda Softworks. This
is an unofficial fan parody.

Music by Geoff Harvey from
[Pixabay](https://pixabay.com/users/geoffharvey-9096471/). The Stimpak, RadAway
and Eyebot repair sounds come from the Fallout 3 and New Vegas Pip-Boy sound
pack (Bethesda Softworks). "Western stand-off" is by
[ejah_music](https://pixabay.com/users/ejah_music-32986949/) and the Game Over
sound is by
[freesound_community](https://pixabay.com/users/freesound_community-46691455/),
both from Pixabay. The caps sound is from the Caravan holotape.
