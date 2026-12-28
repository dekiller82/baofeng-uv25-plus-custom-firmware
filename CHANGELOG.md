# Changelog

## 1.5

**Toolkit**
- One [web page](https://dekiller82.github.io/baofeng-uv25-plus-custom-firmware/) for firmware, apps, channels and the manual. It replaces the flasher and also works as a downloaded file.
- Channel editor: read, edit, back up and write 1000 channels. Paste from Excel, Google Sheets or any CSV, and open or save CHIRP files.

**Extra apps, loaded over the cable**
- Repeater book: the nearest of 348 repeaters in the Netherlands, Belgium, Luxembourg and Germany, with shift and tone.
- What's active: runs through known channels or nearby repeaters and lists who is on the air.
- Tone finder: shows the CTCSS or DCS tone of a signal.
- Survival guide: 70 topics with word search.
- Frequency book: distress, ship, walkie-talkie, CB, ham, aircraft and weather channels per region.
- Spots and route: save places, record your walk and follow it back.

**Better**
- P2000 receives more, because it keeps listening while the transmitter is on. On one radio with a strong signal: 297 of 297 frames, against 94 of 193 with 1.4.
- Saving a repeater or a found tone also saves the shift and tone.
- The shift and tone of a repeater are cleared when you tune to another frequency from an app.

## 1.4

**New**
- P2000: shows Dutch fire, ambulance and police pager messages as text, with filters for service and area.
- SOS beacon: sends SOS and your GPS position in Morse every 1, 3 or 10 minutes, and listens in between. Any FM radio can hear it.
- Back to base has a new screen, with an arrow, a large distance and which way to turn while you walk.

**Scanning and scope**
- Scanning a zone that mixes bands goes from about 8 to about 69 channels per second (emulator).
- The scope now measures against the noise floor, so noise no longer looks like a signal. Peaks drop slowly.
- In the scope, **7** hides what is already there, `*` saves the strongest signal and **0** also works in channel mode.

**Typing in VFO**
- `145*5` and **OK** is enough. A frequency can start with 0.
- Typing works while a signal comes in, and stops a VFO scan.
- 87.5–108 MHz opens the FM radio on that station.
- Frequencies below 100 MHz are saved correctly.

**Better**
- When a key is refused, the screen says why. `NO TX` shows where transmitting is blocked.
- Colours, scan speed and the live meter setting survive power-off.
- The FM radio opens after the current signal stops, instead of refusing.
- A wrong key no longer closes an app. **Red** does.
- The automatic key lock no longer starts inside an app.

## 1.3

**One menu for everything**
- **OK** now opens a menu with every function, including those that used to need a held key. Each item shows an explanation, its current state and its shortcut.
- The stock settings menu is under **6 Settings**. Before, OK opened it directly.
- All old shortcuts still work.

**New**
- Save a signal to a channel with `*`, from range scan, the signal log or the nearby catcher. You choose the bank, a free spot and a name. Spots in use can't be chosen.
- Sun compass: point the radio at the sun and it shows the way to your base.
- Night colours (red on black) and daylight colours (dark on white).

**Better**
- Smooth fonts on nearly all screens.
- **Red** stops a scan. Before, only `#` did.
- The nearby catcher shows what it found and lets you choose, instead of overwriting your VFO right away.
- The alarm asks for a second OK when you start it from the menu.

**Source**
- The font file was missing, so 1.2 could not be built from this repo. It is included now.

## 1.2

**New look**
- New main screen: smooth fonts, and a card for A and B. The active card is larger, with a cyan bar on the side.
- New menu: larger smooth text, clear highlight and checkboxes. The menu items are the same.
- Typing a channel or frequency uses the new style too.

**Apps**, new since 1.0. Hold the **red key** to open them:
- Signal finder, sideband (USB), range scan, full watch, Morse decoder and signal log. The nearby catcher is now an app too.
- The signal log keeps the last 1000 or so signals, also when the radio is off. It replaces *last heard* on hold **4**.

**Installing**
- New flasher that runs in Chrome or Edge on Windows, macOS and Linux.
- Installing takes two parts, see [FLASHING.md](FLASHING.md#two-parts).

**Fixed since 1.0**
- Dark mode muted the speaker and left the LED on. You now hear the radio, and the LED is off.
- The SOS light didn't flash the LED.

**Removed**
- The startup logo.

1.1 was a test version and was never released here.

## 1.0

First release. All changes from stock are in the [README](README.md#all-changes-from-stock).
