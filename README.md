<div align="center">

# Baofeng UV-25 Plus custom firmware

**Turns the Baofeng UV-25 Plus into a standalone go-bag radio: a clear screen, fast scanning, seven apps, a spectrum scope, and a GPS bearing back to base.**

![Radio](https://img.shields.io/badge/radio-Baofeng%20UV--25%20Plus-0a5c80)
![Version](https://img.shields.io/badge/version-1.2-00a8b5)
![Based on](https://img.shields.io/badge/based%20on-stock%20V0.23-555)
![Status](https://img.shields.io/badge/status-experimental-d9822b)

![Main screen, menu, spectrum scope and apps](docs/img/hero.png)

**[Download the flasher](https://github.com/dekiller82/baofeng-uv25-plus-custom-firmware/releases/latest/download/UV-25-Plus-flasher.html)**

[Install](#install) · [Manual](MANUAL.md) · [Changelog](CHANGELOG.md) · [All changes](#all-changes-from-stock) · [What was deleted](#what-was-deleted) · [Status](#status)

</div>

> [!WARNING]
> **Not everything has been tested on a real radio yet**, see [Status](#status). Flashing is at your own risk: back up your channels and keep the original firmware file ready. If the radio stays black after flashing, [this gets it back](FLASHING.md#the-radio-stays-black-or-doesnt-turn-on).

## What you get

| | Stock V0.23 | This firmware |
|---|---|---|
| **Channel display** | Name *or* frequency | Name, frequency and zone together |
| **Saved-channel scan** | About 5 channels/s | About 80/s on one band, about 8/s when a zone mixes bands (emulator) |
| **Noisy channel while scanning** | Keeps stopping there | One key skips it until power-off |
| **A and B** | Share one zone | Each can have its own zone |
| **Receive** | Narrower, depends on region | 18–999 MHz in every region ([limits](#limits)) |
| **Strong airband signals** | Can distort | Automatic gain control in software |
| **Battery** | Icon | Icon and voltage, always visible |
| **Signal** | Bar | Bar and dBm number |
| **Scan between two frequencies** | – | About 240 steps/s (calculated) |
| **Heard signals** | – | Log of about 1000, kept after power-off |
| **Flashing** | Windows program | Page in Chrome or Edge, on Windows, macOS and Linux |

### Apps

Hold the **red key** to open the list, then press the number. Red closes an app.

| | App | What it does |
|:---:|---|---|
| **1** | Signal finder | Beeps faster as the signal gets stronger, to walk to a transmitter |
| **2** | Sideband (USB) | Listen to upper sideband. Experimental |
| **3** | Range scan | Scans everything between two frequencies |
| **4** | Full watch | Listens to A, B and two priority channels in turn |
| **5** | Morse decoder | Turns Morse into text |
| **6** | Signal log | The signals the radio heard, with name and time |
| **7** | Nearby catcher | Finds the frequency of a radio transmitting close to you |

### Quick keys

| Hold | Tool | What it does |
|:---:|---|---|
| **0** | Undo skips | Brings back channels you skipped during a scan |
| **1** | Live meter | Signal strength all the time, also without a signal |
| **2** | Spectrum scope | Signals around your frequency, with a waterfall |
| **3** | Fast / normal scan | Slower scan for weak signals |
| **4** | Signal log | Same as app 6 |
| **5** | SOS light | Screen and LED flash SOS in Morse |
| **6** | Nearby catcher | Same as app 7 |
| **7** | Back to base | Distance and bearing to a saved GPS spot |
| **8** | Transmit power | As in stock |
| **9** | Dark mode | Screen and LED off, radio keeps working |

## Screenshots

| | | |
|:---:|:---:|:---:|
| ![Receiving](docs/img/main_rx.png)<br>**Receiving** | ![Airband in AM](docs/img/airband.png)<br>**Airband in AM** | ![Transmitting](docs/img/tx.png)<br>**Transmitting** |
| ![VFO](docs/img/vfo.png)<br>**VFO** | ![Menu](docs/img/menu.png)<br>**Menu** | ![Menu options](docs/img/menu_step.png)<br>**Menu options** |
| ![Apps](docs/img/apps.png)<br>**Apps** | ![Signal finder](docs/img/finder.png)<br>**Signal finder** | ![Sideband](docs/img/sideband.png)<br>**Sideband** |
| ![Range scan: choose](docs/img/range_menu.png)<br>**Range scan: choose** | ![Range scan: found](docs/img/range.png)<br>**Range scan: found** | ![Full watch](docs/img/watch.png)<br>**Full watch** |
| ![Morse decoder](docs/img/morse.png)<br>**Morse decoder** | ![Signal log](docs/img/signal_log.png)<br>**Signal log** | ![Nearby catcher](docs/img/catcher.png)<br>**Nearby catcher** |
| ![Spectrum scope](docs/img/scope.png)<br>**Spectrum scope** | ![Back to base](docs/img/base.png)<br>**Back to base** | ![SOS light](docs/img/sos.png)<br>**SOS light** |

*Made by running firmware 1.2 in an emulator with example channels and signals.*

## All changes from stock

Everything that is different from Baofeng's V0.23. What changed since 1.0 is in the [changelog](CHANGELOG.md). What was removed is listed [below](#what-was-deleted).

### Screen

- New main screen with smooth fonts and a card for A and B. The active one is large, the other one small and grey.
- New menu design with larger text, a clear highlight and checkboxes. The menu items are the same.
- Name, frequency, zone and channel number are visible at the same time. Stock shows the name *or* the frequency.
- Zones without a name show as `ZONE 1`, `ZONE 2` and so on.
- Colored labels for power, wide/narrow, AM, repeater offset, tone, and reverse or talkaround.
- Colored signal bar with a dBm number, and a separate bar for transmitting.
- Battery voltage always at the top, next to the icon.
- Black status bar with new icon positions.
- No logo at startup.
- The transmit frequency is always shown large.

### Scanning

- Fast scan of saved channels: about 80 channels/s on one band and about 8/s when a zone mixes bands, against about 5/s in stock. Measured in the emulator.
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

### Transmitting

| | Stock | Now |
|---|---|---|
| **Factory region** | 136–174, 220–260 and 400–480 MHz | The same |
| **Other regions** | Different per region, the strictest only 144–146 and 430–440 MHz | 136–174, 220–225 and 400–480 MHz |

- Still blocked, as in stock: aircraft (108–136 MHz) and 300–400 MHz.

### Apps and tools

- **Signal finder:** beeps and a graph against the strongest level so far, with automatic attenuation close to the transmitter. Has 121.5 and 406.03 MHz as presets.
- **Sideband:** upper sideband, tuning in steps of 10 to 5000 Hz.
- **Range scan:** seven presets or your own range, steps from 5 to 25 kHz, and a list of what it found.
- **Full watch:** A, B and two priority channels in turn. The priority channels go first.
- **Morse decoder:** follows the speed of the sender by itself.
- **Signal log:** the last 1000 or so signals with name, frequency and time. Survives power-off.
- **Nearby catcher:** finds the frequency of a strong transmitter close by, on VHF and UHF, and tunes to it. The stock frequency search is still there too.
- **Live meter** (hold **1**): signal strength all the time.
- **Spectrum scope** (hold **2**): 0.4 to 16 MHz wide, with a waterfall. In VFO, **0** tunes to the strongest signal.
- **SOS light** (hold **5**): screen and LED flash SOS in Morse. Nothing is transmitted.
- **Back to base** (hold **7**): saves a GPS spot, then shows distance and bearing. Survives power-off.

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
- **GPS quick messages and the SOS radio beacon.** They only worked if the other radio ran this firmware too, which is no help in an emergency.

## Limits

- **Transmit is blocked on aircraft frequencies (108–136 MHz) and 300–400 MHz.** That is on purpose. There is no switch for it.
- **Transmit range:** 136–174, 220–225 and 400–480 MHz in every region setting. The factory region goes to 260 instead of 225.
- **Receive outside about 108–620 MHz will be poor**, because the antenna and filters are not made for it. The radio chip probably receives nothing between 660 and 840 MHz.
- **No digital voice.** DMR, C2000 and similar cannot be decoded.
- **Sideband may only give noise.** It is not confirmed that the radio chip can do it.
- **Morse** needs a strong, clean signal.
- **Full watch and range scan ignore CTCSS and DCS tones**, so they stop on any signal.
- **Range scan skips very weak signals**, less than about 5 dB above the noise.
- **The dBm numbers are not calibrated.** Use them to compare signals.

## Install

You need a **Baofeng UV-25 Plus on firmware V0.23**, a programming cable, and Chrome or Edge on Windows, macOS or Linux.

1. **Back up your channels** with CHIRP or the Baofeng software, and charge the battery.
2. **Download [`UV-25-Plus-flasher.html`](https://github.com/dekiller82/baofeng-uv25-plus-custom-firmware/releases/latest/download/UV-25-Plus-flasher.html)** and open it in Chrome or Edge. The firmware is inside.
3. **Follow the steps on the page.** Version 1.2 has two parts and the page guides you through both.

For flash mode, hold the **two small buttons below PTT** while you switch the radio on. The bar above the speaker turns green and the screen stays black:

<p align="center"><img src="docs/img/flash_mode.jpg" alt="UV-25 Plus in flash mode" height="420"> <img src="docs/img/flasher.png" alt="The flasher" height="420"></p>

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
| New main screen and the app list in 1.2 | ✅ | ✅ |
| New menu design in 1.2 | Not confirmed | ✅ |
| Dark mode with sound (fixed after 1.0) | Not confirmed | ✅ |
| Signal finder, full watch, Morse decoder, signal log | Not confirmed | ✅ |
| Sideband | Not confirmed | Controls only |
| Back to base, nearby catcher, airband gain, 18–999 MHz | Not confirmed | ✅ |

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
| `src/apps/` | The apps, the main screen and menu (`scr.c`), and the installer (`inst.c`) |
| `src/stage1_name_screen.py` | Name, frequency and zone |
| `src/stage2_receive.py` | Receive and transmit ranges, squelch, AM |
| `src/stage3_ui.py` | Scan, zones, dark mode, and fitting in the C code. Gives part 2 |
| `src/stage4_apps.py`, `src/stage5_installer.py` | Build the apps and put them in the installer. Gives part 1 |
| `src/kdhx.py` | Reads and writes the `.kdhx` format |
| `flasher/` | Source and tests of the flasher |

## Good to know

- **The law:** you are responsible for what you transmit. Most of these frequencies need a licence, and modified firmware can void the radio's approval, for example for PMR446.
- **Channels for the Netherlands:** see [SHTF-Chirp-NL](https://github.com/dekiller82/SHTF-Chirp-NL).
- **Thanks** to [armel/uv-k1-k5v3-firmware-custom](https://github.com/armel/uv-k1-k5v3-firmware-custom) and [egzumer/uv-k5-firmware-custom](https://github.com/egzumer/uv-k5-firmware-custom) for ideas about fast scanning and the apps.
- **Fonts:** Liberation Sans, under the [SIL Open Font License](src/fonts/LICENSE.txt).
- This is a hobby project. It is not made or supported by Baofeng.
