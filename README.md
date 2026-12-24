<div align="center">

# Baofeng UV-25 Plus custom firmware

**Turns the Baofeng UV-25 Plus into a standalone go-bag radio: a clear screen, fast scanning, a spectrum scope, and a GPS arrow back to base.**

![Radio](https://img.shields.io/badge/radio-Baofeng%20UV--25%20Plus-0a5c80)
![Version](https://img.shields.io/badge/version-1.0-00a8b5)
![Based on](https://img.shields.io/badge/based%20on-stock%20V0.23-555)
![Status](https://img.shields.io/badge/status-experimental-d9822b)

![Main screen, spectrum scope, last heard and back to base](docs/img/hero.png)

[Install](#install) · [Manual](MANUAL.md) · [All changes](#all-changes-from-stock) · [What was deleted](#what-was-deleted) · [Status](#status)

</div>

> [!WARNING]
> **Some features have only been tested in an emulator:** back to base, nearby catcher, airband gain control and the wider receive range. See [Status](#status). Flashing is at your own risk: keep the original firmware file ready and back up your channels first.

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

### New tools

| Hold | Tool | What it does |
|:---:|---|---|
| **1** | Live meter | Signal strength all the time, also without a signal |
| **2** | Spectrum scope | Signals around your frequency, with a waterfall |
| **3** | Fast / normal scan | Slower scan for weak signals |
| **4** | Last heard | The last 7 channels with a signal, and how long ago |
| **5** | SOS light | Screen and LED flash SOS in Morse |
| **6** | Nearby catcher | Finds the frequency of a radio transmitting close to you |
| **7** | Back to base | Distance and bearing to a saved GPS spot |
| **9** | Dark mode | Screen and LED off, radio keeps working |

Hold **0** to bring back channels you skipped during a scan. Hold **8** still switches transmit power, as in stock.

## Screenshots

| | | |
|:---:|:---:|:---:|
| ![Receiving](docs/img/main_rx.png)<br>**Receiving** | ![Airband](docs/img/airband.png)<br>**Airband in AM** | ![Transmitting](docs/img/tx.png)<br>**Transmitting** |
| ![Scope](docs/img/scope.png)<br>**Spectrum scope** | ![Last heard](docs/img/last_heard.png)<br>**Last heard** | ![Back to base](docs/img/base.png)<br>**Back to base** |
| ![Nearby catcher](docs/img/catcher.png)<br>**Nearby catcher** | ![SOS light](docs/img/sos.png)<br>**SOS light** | ![VFO](docs/img/vfo.png)<br>**VFO** |

*Made by running the firmware in an emulator with example channels and signals. The fonts on the radio look slightly different.*

## All changes from stock

Everything that is different from Baofeng's V0.23. What was removed is listed [below](#what-was-deleted).

### Screen

- New main screen: the active channel is large, the other one small and grey.
- Name, frequency, zone and channel number are visible at the same time. Stock shows the name *or* the frequency.
- Zones without a name show as `ZONE 1`, `ZONE 2` and so on.
- Colored labels for power, wide/narrow, AM, repeater offset, tone, and reverse or talkaround.
- Colored signal bar with a dBm number, and a separate bar for transmitting.
- Battery voltage always at the top, next to the icon.
- Darker status bar with new icon positions.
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

### New tools

- **Live meter** (hold **1**): signal strength all the time.
- **Spectrum scope** (hold **2**): 0.4 to 16 MHz wide, with a waterfall. In VFO, **0** tunes to the strongest signal.
- **Last heard** (hold **4**): the last 7 channels with a signal, with the time since.
- **SOS light** (hold **5**): screen and LED flash SOS in Morse. Nothing is transmitted.
- **Nearby catcher** (hold **6**): finds the frequency of a strong transmitter close by, on VHF and UHF, and tunes to it. The stock frequency search is still there too.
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
- **The stock main screen**, replaced by the new one.

**Gone from earlier versions of this firmware**

- **GPS quick messages and the SOS radio beacon.** They only worked if the other radio ran this firmware too, which is no help in an emergency.

## Limits

- **Transmit is blocked on aircraft frequencies (108–136 MHz) and 300–400 MHz.** That is on purpose. There is no switch for it.
- **Transmit range:** 136–174, 220–225 and 400–480 MHz in every region setting. The factory region goes to 260 instead of 225.
- **Receive outside about 108–620 MHz will be poor**, because the antenna and filters are not made for it. The radio chip probably receives nothing between 660 and 840 MHz.
- **No digital voice.** DMR, C2000 and similar cannot be decoded.
- **The dBm numbers are not calibrated.** Use them to compare signals.

## Install

You need a **Baofeng UV-25 Plus on firmware V0.23**, a programming cable and a Windows PC.

1. **Back up your channels** with CHIRP or the Baofeng software.
2. **Download the firmware:** `UV25Pro_V0.23_SHTF_1.0.kdhx` from [release 1.0](https://github.com/dekiller82/baofeng-uv25-plus-custom-firmware/releases/tag/1.0).
3. **Get Baofeng's [update package](https://baofeng.s3.amazonaws.com/Baofeng_UV-25_Plus_Firware_Update_Guide_20250526.zip).** It contains the flash tool and the original V0.23 firmware. Keep that original: it is your way back.
4. **Flash it** with *Baofeng Bootloader Pro*. The steps are in the [manual](MANUAL.md#flashing).

<details>
<summary>Make the file yourself, and checksums</summary>

You can also make the same file from Baofeng's original. Download [`patcher.html`](patcher.html), open it in your browser and drop `UV25Pro_NRF_401+_V0.23_250522.kdhx` on it. Or use the command line:

```
python tools/patch.py UV25Pro_NRF_401+_V0.23_250522.kdhx
```

| File | SHA-256 |
|---|---|
| Original V0.23 | `ff199d6b56ac4833d01925de20f897fa5f58f558c510088adf5f1e293f0e95a5` |
| Custom 1.0 | `36ad6a6987fd512d8ec12ebcf9cbb5fe6bf7795a030451ac85dd9f6cf278cbbd` |

</details>

## Status

| Part | Real radio | Emulator |
|---|:---:|:---:|
| Flashing modified firmware | ✅ | – |
| Name, frequency and zone on one screen (first version) | ✅ | ✅ |
| Fast scan | ✅ | ✅ |
| New main screen, scope, last heard, SOS light, live meter | ✅ | ✅ |
| Back to base, nearby catcher, airband gain, 18–999 MHz | Not tested | ✅ |
| Separate zones for A and B, dark mode, battery savings | ✅ | ✅ |

Tried it on your radio? Open an issue and say what works and what doesn't.

## Build from source

The new features are written in C and Thumb assembly, and placed into free holes in the stock firmware.

```
pip install -r src/requirements.txt
python src/build.py UV25Pro_NRF_401+_V0.23_250522.kdhx
```

You also need `arm-none-eabi-gcc`. If it is not on your PATH, set `ARM_GCC` to its prefix, for example `C:/gcc-arm/bin/arm-none-eabi-`. Another compiler version can give a different file, or one that no longer fits.

| File | What it does |
|---|---|
| `src/ui.c` | Screens and tools |
| `src/stage1_name_screen.py` | Name, frequency and zone |
| `src/stage2_receive.py` | Receive and transmit ranges, squelch, AM |
| `src/stage3_ui.py` | Scan, zones, dark mode, and fitting in the C code |
| `src/kdhx.py` | Reads and writes the `.kdhx` format |

## Good to know

- **The law:** you are responsible for what you transmit. Most of these frequencies need a licence, and modified firmware can void the radio's approval, for example for PMR446.
- **Channels for the Netherlands:** see [SHTF-Chirp-NL](https://github.com/dekiller82/SHTF-Chirp-NL).
- **Thanks** to [armel/uv-k1-k5v3-firmware-custom](https://github.com/armel/uv-k1-k5v3-firmware-custom) for ideas about fast scanning.
- This is a hobby project. It is not made or supported by Baofeng.
