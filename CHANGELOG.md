# Changelog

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
