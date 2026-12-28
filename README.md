<div align="center">

# Baofeng UV-25 Plus custom firmware

**Turns the Baofeng UV-25 Plus into a standalone go-bag radio: one menu for everything, fast scanning, a spectrum scope, a repeater book, a survival guide, an SOS beacon, and a way back to base.**

Install it, load apps and edit your channels from one web page.

![Radio](https://img.shields.io/badge/radio-Baofeng%20UV--25%20Plus-0a5c80)
![Version](https://img.shields.io/badge/version-1.5-00a8b5)
![Based on](https://img.shields.io/badge/based%20on-stock%20V0.23-555)
![Status](https://img.shields.io/badge/status-experimental-d9822b)

![Main screen, menu, What's active, repeater book, survival guide, scope, P2000 and back to base](docs/img/hero.png)

### [Open the toolkit](https://dekiller82.github.io/baofeng-uv25-plus-custom-firmware/)

Chrome or Edge on Windows, macOS or Linux. [Download it](https://github.com/dekiller82/baofeng-uv25-plus-custom-firmware/releases/latest/download/UV-25-Plus-flasher.html) to use it without internet.

[Toolkit](#the-toolkit) · [Extra apps](#extra-apps) · [Install](#install) · [Manual](MANUAL.md) · [Changelog](CHANGELOG.md) · [All changes](#all-changes-from-stock) · [What was deleted](#what-was-deleted) · [Status](#status)

</div>

> [!WARNING]
> **Not everything has been tested on a real radio yet**, see [Status](#status). Flashing is at your own risk: back up your channels and keep the original firmware file ready. If the radio stays black after flashing, [this gets it back](FLASHING.md#the-radio-stays-black-or-doesnt-turn-on).

## What you get

| | Stock V0.23 | This firmware |
|---|---|---|
| **Channel display** | Name *or* frequency | Name, frequency and zone together |
| **Saved-channel scan** | About 5 channels/s | About 89/s on one band, about 69/s when a zone mixes bands (emulator) |
| **Noisy channel while scanning** | Keeps stopping there | One key skips it until power-off |
| **A and B** | Share one zone | Each can have its own zone |
| **Receive** | Narrower, depends on region | 18–999 MHz in every region ([limits](#limits)) |
| **Strong airband signals** | Can distort | Automatic gain control in software |
| **Battery** | Icon | Icon and voltage, always visible |
| **Signal** | Bar | Bar and dBm number |
| **Finding functions** | Spread over menus and key combinations | One menu that explains every item |
| **Save a found signal** | Through the menu, or with a PC | Press `*`, then choose a bank, a free spot and a name |
| **Screen colours** | One set | Normal, red for the night, dark on white for sunlight |
| **Scan between two frequencies** | – | About 240 steps/s (calculated) |
| **Heard signals** | – | Log of about 1000, kept after power-off |
| **Call for help** | Alarm | SOS and your GPS position in Morse, which any FM radio can hear |
| **P2000 pager messages (NL)** | – | Fire, ambulance and police messages as text, filtered by service and area |
| **Repeaters** | – | The nearest of 348 in NL, BE, LU and DE, with shift and tone set for you |
| **Who is on the air here** | – | Runs through hundreds of known channels and lists what it hears |
| **Tone someone uses** | Search, on the current channel | App that measures it, then uses or saves it |
| **First aid and survival** | – | 70 topics with word search |
| **Typing a frequency** | All digits | `145*5` and **OK** |
| **A key that is refused** | Beep | The screen says why |
| **Flashing, apps and channels** | Windows programs | One page in Chrome or Edge, on Windows, macOS and Linux |

### The toolkit

**[dekiller82.github.io/baofeng-uv25-plus-custom-firmware](https://dekiller82.github.io/baofeng-uv25-plus-custom-firmware/)**

![The toolkit](docs/img/toolkit.png)

| | What you can do |
|---|---|
| **Firmware** | Install 1.5 step by step, go back to an older version, or flash your own file |
| **Apps** | Choose which extra apps go on the radio |
| **Channels** | Read, edit, back up and write 1000 channels. Paste rows or columns from Excel, Google Sheets or any CSV. Opens and saves CHIRP files |
| **Manual** | How everything works |

| ![Channels](docs/img/toolkit_channels.png)<br>**Channels** | ![Paste or import a table](docs/img/toolkit_import.png)<br>**Paste from any CSV** |
|:---:|:---:|

You can try everything without a radio. It all runs in your browser, nothing is uploaded.

### One menu for everything

Press **OK** (the green key). Every item shows what it does, whether it is on, and its shortcut if it has one.

| | Menu | What's in it |
|:---:|---|---|
| **1** | Scan & find | Scan channels, scan speed, undo skips, range scan, spectrum scope, nearby catcher, full watch, signal log, frequency search, P2000, what's active |
| **2** | Radio | VFO / channels, switch A / B, transmit power, reverse, monitor, FM radio, sideband, Morse, DTMF dial, frequency book, repeater book, tone finder |
| **3** | Position | Back to base, spots and route, sun compass, my position, signal finder |
| **4** | Emergency | SOS beacon, SOS light, signal finder, survival guide, alarm |
| **5** | Screen | Colours, dark mode, signal meter, lock keys, extra apps |
| **6** | Settings | The stock settings menu, including zones |

### Extra apps

New in 1.5. You load these with the [toolkit](https://dekiller82.github.io/baofeng-uv25-plus-custom-firmware/), with the radio switched on normally. Choose the ones you want. **They only work on version 1.5 of this firmware.**

| | | |
|:---:|:---:|:---:|
| ![Repeater book](docs/img/repeaters.png)<br>**Repeater book** | ![What's active](docs/img/active.png)<br>**What's active** | ![Tone finder](docs/img/tone.png)<br>**Tone finder** |
| ![Survival guide](docs/img/guide.png)<br>**Survival guide** | ![Frequency book](docs/img/book.png)<br>**Frequency book** | ![Spots and route](docs/img/spots.png)<br>**Spots and route** |

| App | What it does |
|---|---|
| **Repeater book** | The nearest repeaters in the Netherlands, Belgium, Luxembourg and Germany. Sets frequency, shift and tone |
| **What's active** | Runs through a group of known channels, or the repeaters near you, and lists who is on the air |
| **Tone finder** | Shows which CTCSS or DCS tone someone uses, so you can answer |
| **Survival guide** | First aid, water, shelter, fire, finding your way, signals and dangers |
| **Frequency book** | Distress, ship, walkie-talkie, CB, ham, aircraft and weather channels per region |
| **Spots and route** | Save places by name, record your walk and follow it back |

> [!NOTE]
> The survival guide is a memory aid. No doctor has reviewed it, and it doesn't replace a first aid course.

### Built-in apps

They are all in the menu. Holding the **red key** shows these nine as tiles. P2000 and the SOS beacon are only in the menu.

| | App | What it does |
|:---:|---|---|
| **1** | Signal finder | Beeps faster as the signal gets stronger, to walk to a transmitter |
| **2** | Sideband (USB) | Listen to upper sideband. Experimental |
| **3** | Range scan | Scans everything between two frequencies |
| **4** | Full watch | Listens to A, B and two priority channels in turn |
| **5** | Morse decoder | Turns Morse into text |
| **6** | Signal log | The signals the radio heard, with name and time |
| **7** | Nearby catcher | Finds the frequency of a radio transmitting close to you |
| **8** | Sun compass | Uses the sun to point you to your base |
| **9** | Colours | Normal, night or daylight |
| | P2000 | Shows Dutch fire, ambulance and police pager messages |
| | SOS beacon | Sends SOS and your position in Morse on the channel you are on |

### Shortcuts

You don't need these, but they are faster. Hold the key on the main screen.

| Hold | Function | Hold | Function |
|:---:|---|:---:|---|
| **0** | Undo skips | **6** | Nearby catcher |
| **1** | Signal meter all the time | **7** | Back to base |
| **2** | Spectrum scope | **8** | Transmit power |
| **3** | Fast / normal scan | **9** | Dark mode |
| **4** | Signal log | **#** | Scan channels |
| **5** | SOS light | **\*** | Lock / unlock keys |

## Screenshots

| | | |
|:---:|:---:|:---:|
| ![Receiving](docs/img/main_rx.png)<br>**Receiving** | ![Transmitting](docs/img/tx.png)<br>**Transmitting** | ![Airband in AM](docs/img/airband.png)<br>**Airband in AM** |
| ![Menu](docs/img/menu.png)<br>**Menu** | ![Scan & find](docs/img/menu_scan.png)<br>**Scan & find** | ![Radio](docs/img/menu_radio.png)<br>**Radio** |
| ![Position](docs/img/menu_position.png)<br>**Position** | ![Emergency](docs/img/menu_emergency.png)<br>**Emergency** | ![Screen](docs/img/menu_screen.png)<br>**Screen** |
| ![P2000 messages](docs/img/p2000.png)<br>**P2000 messages** | ![SOS beacon](docs/img/beacon.png)<br>**SOS beacon** | ![Back to base](docs/img/base.png)<br>**Back to base** |
| ![Spectrum scope](docs/img/scope.png)<br>**Spectrum scope** | ![Range scan](docs/img/range.png)<br>**Range scan** | ![Signal finder](docs/img/finder.png)<br>**Signal finder** |
| ![Save: choose a bank](docs/img/save_bank.png)<br>**Save: choose a bank** | ![Save: type a name](docs/img/save_name.png)<br>**Save: type a name** | ![Save: check](docs/img/save_check.png)<br>**Save: check** |
| ![Night colours](docs/img/main_night.png)<br>**Night colours** | ![Daylight colours](docs/img/main_day.png)<br>**Daylight colours** | ![Choose colours](docs/img/colours.png)<br>**Choose colours** |
| ![Sun compass](docs/img/sun.png)<br>**Sun compass** | ![Signal log](docs/img/signal_log.png)<br>**Signal log** | ![Full watch](docs/img/watch.png)<br>**Full watch** |
| ![Morse decoder](docs/img/morse.png)<br>**Morse decoder** | ![Sideband](docs/img/sideband.png)<br>**Sideband** | ![Nearby catcher](docs/img/catcher.png)<br>**Nearby catcher** |
| ![Settings](docs/img/settings.png)<br>**Settings** | ![SOS light](docs/img/sos.png)<br>**SOS light** | ![P2000 reception](docs/img/p2000_info.png)<br>**P2000 reception** |

*Made by running the firmware in an emulator with example channels and signals.*

## All changes from stock

Everything that is different from Baofeng's V0.23. What changed since 1.0 is in the [changelog](CHANGELOG.md). What was removed is listed [below](#what-was-deleted).

### Screen

- New main screen with smooth fonts and a card for A and B. The active one is large, the other one small and grey.
- One main menu for all functions and settings, with an explanation of each item and its current state.
- New design for the stock settings menu, with larger text, a clear highlight and checkboxes. The items are the same.
- Smooth fonts on nearly all screens.
- Night colours (red on black) and daylight colours (dark on white). Your choice is remembered.
- Name, frequency, zone and channel number are visible at the same time. Stock shows the name *or* the frequency.
- Zones without a name show as `ZONE 1`, `ZONE 2` and so on.
- Colored labels for power, wide/narrow, AM, repeater offset, tone, and reverse or talkaround.
- Colored signal bar with a dBm number, and a separate bar for transmitting.
- Battery voltage always at the top, next to the icon.
- Black status bar with new icon positions.
- No logo at startup.
- The transmit frequency is always shown large.
- When a key is refused, the screen says why, for example `Can't transmit here`, `Channel is busy` or `Locked: hold * to open`.
- `NO TX` shows where transmitting is blocked, before you press PTT.
- Colours, scan speed and the live meter setting survive power-off.

### Scanning

- Fast scan of saved channels: about 89 channels/s on one band and about 69/s when a zone mixes bands, against about 5/s in stock. Measured in the emulator.
- **Red** stops a scan. In stock only `#` does.
- Hold **3** to switch between fast and normal scan.
- When the scan stops on noise, a number key skips that channel until power-off. Every zone has its own skip list, and the last remaining channel can't be skipped.
- Hold **0** to bring skipped channels back.
- Channel number and name keep updating during a fast scan.

### Receiving

| | Stock | Now |
|---|---|---|
| **Range** | 108–174 and 400–480 or 520 MHz. Some regions add 220–260 and 350–390 | 18–999 MHz in every region |
| **AM outside the airband** | No | 225–400 MHz and below 30 MHz, when bandwidth is Wide |

- Squelch adjusted so it also works outside the stock bands.
- Automatic gain control for strong AM signals, in about 5 dB steps.
- The arrow keys in VFO step through the wider ranges.
- Quick typing in VFO: `*` is the point and **OK** fills in the rest, so `145*5` is 145.500. A frequency can start with 0.
- Typing a frequency also works while a signal comes in.
- Typing 87.5–108 MHz in VFO opens the FM radio on that station.

### Transmitting

| | Stock | Now |
|---|---|---|
| **Factory region** | 136–174, 220–260 and 400–480 MHz | The same |
| **Other regions** | Different per region, the strictest only 144–146 and 430–440 MHz | 136–174, 220–225 and 400–480 MHz |

- Still blocked, as in stock: aircraft (108–136 MHz) and 300–400 MHz.

### Apps and tools

- **P2000:** decodes the Dutch emergency pager network on 169.65 MHz to text, with filters for service and area.
- **SOS beacon:** sends SOS and your GPS position in Morse every 1, 3 or 10 minutes, and listens in between.
- **Signal finder:** beeps and a graph against the strongest level so far, with automatic attenuation close to the transmitter. Has 121.5 and 406.03 MHz as presets.
- **Sideband:** upper sideband, tuning in steps of 10 to 5000 Hz.
- **Range scan:** seven presets or your own range, steps from 5 to 25 kHz, and a list of what it found.
- **Full watch:** A, B and two priority channels in turn. The priority channels go first.
- **Morse decoder:** follows the speed of the sender by itself.
- **Signal log:** the last 1000 or so signals with name, frequency and time. Survives power-off.
- **Nearby catcher:** finds the frequency of a strong transmitter close by, on VHF and UHF, and can put it in the VFO or save it. The stock frequency search is still there too.
- **Save to channel:** press `*` in range scan, the signal log or the nearby catcher. Only empty spots can be used, so nothing is overwritten.
- **Sun compass:** shows which way to walk to your base when you point the radio at the sun.
- **Live meter** (hold **1**): signal strength all the time.
- **Spectrum scope** (hold **2**): 0.4 to 16 MHz wide, with a waterfall, measured against the noise floor. It can hide signals that are always there, tune to the strongest one and save it to a channel.
- **SOS light** (hold **5**): screen and LED flash SOS in Morse. Nothing is transmitted.
- **Back to base** (hold **7**): saves a GPS spot, then shows an arrow, the distance and which way to turn while you walk. Survives power-off.

- **Extra apps:** repeater book, tone finder, what's active, frequency book, survival guide, and spots and route. Loaded over the cable, see [above](#extra-apps).

### Zones

- A and B can each use their own zone. In stock they share one.
- The zone you chose for B is remembered after power-off.

### Battery and light

- The processor sleeps when it has nothing to do. In stock it runs nonstop.
- Dark mode (hold **9**): screen and LED off while the radio keeps working, with longer pauses between checks to save power.

## What was deleted

The firmware memory is full, so some things had to go.

**Gone from the stock firmware**

- **Chinese menus.** The radio is English only.
- **US weather radio (NOAA) screen**, which hold 0 used to open.
- **Voltage screen at startup.** The voltage is now always at the top.
- **The stock main screen and menu design**, replaced by the new ones.
- **The startup logo.**

**Gone from earlier versions of this firmware**

- **The last heard list**, replaced by the signal log.
- **GPS quick messages and the old SOS beacon.** They only worked if the other radio ran this firmware too. The beacon since 1.4 is Morse that you can hear on any FM radio.

## Limits

- **Transmit is blocked on aircraft frequencies (108–136 MHz) and 300–400 MHz.** That is on purpose. There is no switch for it.
- **Transmit range:** 136–174, 220–225 and 400–480 MHz in every region setting. The factory region goes to 260 instead of 225.
- **Receive outside about 108–620 MHz will be poor**, because the antenna and filters are not made for it. The radio chip probably receives nothing between 660 and 840 MHz.
- **Repeater list:** 64 Dutch, 43 Belgian, 4 Luxembourg and 237 German repeaters. Repeaters change, and the German list has gaps.
- **No digital voice.** DMR, C2000 and similar cannot be decoded.
- **P2000 only works in the Netherlands**, and only while its screen is open. In a weak spot you miss messages or parts of them. Don't rely on it for warnings.
- **The SOS beacon needs someone to listen** on your channel who recognises Morse. It doesn't alert emergency services.
- **Sideband may only give noise.** It is not confirmed that the radio chip can do it.
- **Morse** needs a strong, clean signal.
- **Full watch and range scan ignore CTCSS and DCS tones**, so they stop on any signal.
- **Range scan skips very weak signals**, less than about 5 dB above the noise.
- **The dBm numbers are not calibrated.** Use them to compare signals.

## Install

You need a **Baofeng UV-25 Plus on firmware V0.23**, a programming cable, and Chrome or Edge on Windows, macOS or Linux.

1. **Back up your channels** with CHIRP, the Baofeng software or the toolkit, and charge the battery.
2. **Open the [toolkit](https://dekiller82.github.io/baofeng-uv25-plus-custom-firmware/)** in Chrome or Edge and choose **Firmware**. For use without internet, [download it](https://github.com/dekiller82/baofeng-uv25-plus-custom-firmware/releases/latest/download/UV-25-Plus-flasher.html) as one file.
3. **Follow the steps on the page.** Version 1.5 has two parts and you always need both, also when you update.
4. **Load the extra apps** at the end, with the radio switched on normally.

For flash mode, hold the **two small buttons below PTT** while you switch the radio on. The bar above the speaker turns green and the screen stays black:

<p align="center"><img src="docs/img/flash_mode.jpg" alt="UV-25 Plus in flash mode" height="420"> <img src="docs/img/flasher.png" alt="The toolkit while flashing" height="420"></p>

Everything else, including problems and going back to stock, is in **[FLASHING.md](FLASHING.md)**.

<details>
<summary>Make the files yourself, and checksums</summary>

You can also make the same files from Baofeng's original, which is in their [update package](https://baofeng.s3.amazonaws.com/Baofeng_UV-25_Plus_Firware_Update_Guide_20250526.zip). Download [`patcher.html`](patcher.html), open it in your browser and drop `UV25Pro_NRF_401+_V0.23_250522.kdhx` on it. Or use the command line:

```
python tools/patch.py UV25Pro_NRF_401+_V0.23_250522.kdhx
```

| File | SHA-256 |
|---|---|
| Original V0.23 | `ff199d6b56ac4833d01925de20f897fa5f58f558c510088adf5f1e293f0e95a5` |
| 1.5 part 1, installer | `4a9277a57bf148a18900d4dd245ed774232f9bdd8cd58984792b86b974753a43` |
| 1.5 part 2, firmware | `50beef47b17bfdb9eb649e614aa0aa400491a4866d32f29bca350306d1899578` |
| 1.4 part 1, installer | `fd5f286c5912af3d20bb6e99c14b064ccef2927092502488530927d40e8a658e` |
| 1.4 part 2, firmware | `2009ece33fa7e5668a5b6038e0dbad202bcf692195950ede8529f460b18d0bb2` |
| 1.3 part 1, installer | `fd121274aabc8fe8401b38350f516b702b725e650d32bc85c47b4811afbc33c5` |
| 1.3 part 2, firmware | `3f0c62296c6649ff300e95a2d669ea93127616271c5728d74fd754d65b8ef1f1` |
| 1.2 part 1, installer | `1ba57804b5857aaf88278e6424697ed76a88ae20ae8fc7777c09e9598598d47c` |
| 1.2 part 2, firmware | `aa1c47de129fe0f87acfddecf75ebbdbb95c12aab964001ea430089f3d41553c` |
| 1.0 | `36ad6a6987fd512d8ec12ebcf9cbb5fe6bf7795a030451ac85dd9f6cf278cbbd` |

</details>

## Status

| Part | Real radio | Emulator |
|---|:---:|:---:|
| Flasher and flash mode | ✅ | ✅ |
| Two-part install | ✅ | ✅ |
| Fast scan, scope, SOS light, live meter, separate zones | ✅ | ✅ |
| Range scan runs and finds its channels | Partly | ✅ |
| Main screen, settings menu design and app list | ✅ | ✅ |
| 1.3: main menu, new look, saving to a channel, sun compass | ✅ First try | ✅ |
| 1.3: colours page | ✅ | ✅ |
| 1.4: new scope, typing in VFO | ✅ Test build | ✅ |
| 1.4: P2000 receives messages | ✅ Test build, some still missing or incomplete | ✅ |
| 1.4: SOS beacon, new back to base screen, mixed-band scan speed | Not confirmed | ✅ |
| 1.5: firmware installs and runs | ✅ | ✅ |
| 1.5: better P2000 reception | ✅ 297 of 297 frames with a strong signal, 94 of 193 on 1.4 | ✅ |
| 1.5: loading apps over the cable | ✅ Test build | ✅ |
| 1.5: the six extra apps | Not confirmed | ✅ |
| 1.5: reading and writing channels with the toolkit | Not confirmed | ✅ |
| Dark mode with sound (fixed after 1.0) | Not confirmed | ✅ |
| Signal finder, full watch, Morse decoder, signal log | Not confirmed | ✅ |
| Sideband | Not confirmed | Controls only |
| Nearby catcher, airband gain, 18–999 MHz | Not confirmed | ✅ |

*First try* means the test build of 1.3 ran on a real UV-25 Plus without problems, but not every function was checked in detail. *Test build* means a build shortly before that release was used on a real radio. The P2000 numbers are one measurement each, not a side-by-side test. The final 1.4 files were only tested in the emulator.

Tried it on your radio? Open an issue and say what works and what doesn't.

## Build from source

The new features are written in C and Thumb assembly, and placed into free holes in the stock firmware. The apps, screens and fonts go on the second flash chip and are loaded into RAM when needed.

```
pip install -r src/requirements.txt
python src/build.py UV25Pro_NRF_401+_V0.23_250522.kdhx
```

You also need `arm-none-eabi-gcc`. If it is not on your PATH, set `ARM_GCC` to its prefix, for example `C:/gcc-arm/bin/arm-none-eabi-`. Another compiler version can give a different file, or one that no longer fits.

| File | What it does |
|---|---|
| `src/ui.c` | Tools, status bar and the loader for apps |
| `src/apps/` | The apps, the main menu (`m13_menu.c`), saving (`m14_save.c`), the sun compass (`m15_sun.c`), P2000 (`x_p2000.h`), the SOS beacon (`x_beacon.h`), the scope (`x_scope.h`), the main screen and settings (`scr.c`), and the installer (`inst.c`) |
| `src/menu_text.py` | Names and explanations in the main menu |
| `src/stage1_name_screen.py` | Name, frequency and zone |
| `src/stage2_receive.py` | Receive and transmit ranges, squelch, AM |
| `src/stage3_ui.py` | Scan, zones, dark mode, and fitting in the C code. Gives part 2 |
| `src/stage4_apps.py`, `src/stage5_installer.py`, `src/packer.py` | Build the apps, compress them and put them in the installer. Gives part 1 |
| `src/kdhx.py` | Reads and writes the `.kdhx` format |
| `src/extra/`, `src/extra_data.py`, `src/extra_apps.py` | The extra apps with the survival guide, frequency book and repeater list |
| `toolkit/` | Source and tests of the toolkit. `python toolkit/build.py <original .kdhx>` makes `docs/index.html`, which is the web page |

## Good to know

- **The law:** you are responsible for what you transmit. Most of these frequencies need a licence, and modified firmware can void the radio's approval, for example for PMR446.
- **Channels for the Netherlands:** see [SHTF-Chirp-NL](https://github.com/dekiller82/SHTF-Chirp-NL).
- **Thanks** to [armel/uv-k1-k5v3-firmware-custom](https://github.com/armel/uv-k1-k5v3-firmware-custom) and [egzumer/uv-k5-firmware-custom](https://github.com/egzumer/uv-k5-firmware-custom) for ideas about fast scanning and the apps.
- **Repeaters:** Dutch list from [elinek.nl](https://www.elinek.nl), 14 February 2026. Belgium, Luxembourg and Germany from the [DARC](https://www.darc.de) repeater list, December 2026. Some Dutch locations from [Wikipedia](https://nl.wikipedia.org) (CC BY-SA).
- **Survival guide:** written for this radio, using the Resuscitation Council UK 2025 guidelines, NHS advice and public emergency guidance.
- **Fonts:** Liberation Sans, under the [SIL Open Font License](src/fonts/LICENSE.txt).
- This is a hobby project. It is not made or supported by Baofeng.
