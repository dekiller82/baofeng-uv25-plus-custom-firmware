# Manual

For firmware 1.2 on the Baofeng UV-25 Plus. Back to the [README](README.md).

- [Flashing](#flashing)
- [First check](#first-check)
- [Key overview](#key-overview)
- [Main screen](#main-screen)
- [Scanning](#scanning)
- [Spectrum scope](#spectrum-scope)
- [Apps](#apps): [signal finder](#1-signal-finder), [sideband](#2-sideband-usb), [range scan](#3-range-scan), [full watch](#4-full-watch), [Morse decoder](#5-morse-decoder), [signal log](#6-signal-log), [nearby catcher](#7-nearby-catcher)
- [Back to base](#back-to-base)
- [SOS light](#sos-light)
- [Dark mode](#dark-mode)
- [Zones for A and B](#zones-for-a-and-b)
- [Airband and AM](#airband-and-am)
- [Problems](#problems)

## Flashing

Installing, updating, going back to stock and fixing a radio that stays black are all in **[FLASHING.md](FLASHING.md)**.

## First check

Check these before you rely on the radio:

1. Sound and all buttons, with the programming cable **unplugged**.
2. Talking both ways with a second radio, on channels you really use.
3. The apps: hold the **red key**. You should see a list of seven. If nothing happens, flash both parts again.
4. Scanning: let the second radio transmit, first close by, then from far away.

## Key overview

**Hold** a number on the main screen:

| Key | Function |
|:---:|---|
| **0** | Bring back skipped channels |
| **1** | Live signal meter on/off |
| **2** | Spectrum scope |
| **3** | Fast or normal scan |
| **4** | [Signal log](#6-signal-log) |
| **5** | SOS light |
| **6** | [Nearby catcher](#7-nearby-catcher) |
| **7** | Back to base |
| **8** | Transmit power (stock function) |
| **9** | Dark mode on/off |
| **Red** | [Apps](#apps) |

Any key that has no function inside a tool closes that tool.

## Main screen

![Main screen while receiving](docs/img/main_rx.png)

A and B each have a card. The active one is larger, with a cyan bar on the side. From left to right, the top line of a card shows:

| Label | Meaning |
|---|---|
| `A` `CH 001` / `A` `VFO` | Slot and channel number, or VFO |
| `H` `M` `L` | High, medium or low transmit power |
| `W` `N` | Wide or narrow |
| `AM` | Receiving in AM |
| `+` `-` | Repeater offset |
| `CT` `DC` | CTCSS or DCS tone |
| `R` `T` | Reverse or talkaround |
| Right side | Zone name |

While you transmit, the bar is orange and says `TX`.

The number beside the bar is the signal strength in dBm: `-085` is stronger than `-110`. It isn't calibrated. With the **live meter** (hold **1**) it also runs when nobody is transmitting.

**Finding a transmitter:** turn on the live meter, hold the radio against your chest and turn around slowly. The signal is weakest when your body is between you and the transmitter.

## Scanning

Start a scan of your saved channels as usual.

- **It stops on noise:** press any number key. The scan moves on and ignores that channel until you turn the radio off. The channel itself isn't deleted.
- **Undo skips:** hold **0** on the main screen.
- **It misses weak signals:** hold **3** for normal scan. Hold **3** again for fast scan.
- **Faster scanning:** put channels from the same band together in one zone. Changing band takes the radio much longer than changing channel.

While scanning, the number and name don't show every channel. The radio does check all of them.

## Spectrum scope

![Spectrum scope](docs/img/scope.png)

Hold **2**. The top half shows the signals now, the bottom half shows the past. The line at the top gives the strongest signal. There is no sound while the scope is open.

| Key | Function |
|:---:|---|
| **1** – **6** | Width, from 0.4 to 16 MHz |
| **Up / down** | Move along the band |
| **0** | Tune to the strongest signal and close (VFO only) |
| **PTT** or another key | Close |

## Apps

![Apps](docs/img/apps.png)

Hold the **red key** on the main screen, then press the number of the app. **Red** closes it again. The radio doesn't scan or listen to your channels while an app is open, except in full watch.

Several apps can put a frequency in the VFO. That **overwrites the frequency you had there**.

### 1. Signal finder

![Signal finder](docs/img/finder.png)

For walking to a transmitter. It beeps faster and higher as the signal gets closer to the strongest level so far, and lowers the sensitivity by itself when you are near.

| Key | Function |
|:---:|---|
| **0** | Forget the peak and start again |
| **1** / **2** | Go to 121.5 or 406.03 MHz (emergency beacons) |
| **3** | Back to your own channel |
| **5** | Beeps on/off |

Hold the radio against your chest and turn around slowly. The signal is weakest when your body is between you and the transmitter.

### 2. Sideband (USB)

![Sideband](docs/img/sideband.png)

Listens to upper sideband, for example on CB. **Experimental:** it may only give noise, because it isn't confirmed that the radio chip can do this.

| Key | Function |
|:---:|---|
| **Up / down** | Tune |
| **1** – **5** | Step: 10, 50, 100, 1000 or 5000 Hz |
| **7** | Narrow or wide |
| **0** | Put the frequency in the VFO and close |

### 3. Range scan

![Range scan](docs/img/range.png)

Scans everything between two frequencies, also what isn't in your channel list. Press **1** – **7** for a preset, or **0** to type your own range: three digits from, three digits to, in MHz.

| Preset | Range | Step |
|---|---|---|
| **1** Airband | 118–137 MHz | 8.33 kHz |
| **2** 2 m ham | 144–146 MHz | 12.5 kHz |
| **3** Marine | 156–162.025 MHz | 25 kHz |
| **4** 70 cm ham | 430–440 MHz | 12.5 kHz |
| **5** PMR446 | 446.00625–446.19375 MHz | 12.5 kHz |
| **6** CB | 26.965–27.405 MHz | 10 kHz |
| **7** VHF all | 136–174 MHz | 12.5 kHz |

While scanning:

| Key | Function |
|:---:|---|
| **Up / down** | Leave this signal and go on |
| **9** | Ignore this signal until you close the app |
| **5** | Next step size, from 5 to 25 kHz |
| **0** | Put the frequency in the VFO and close |
| **#** | Choose another range |

`SWEEP` counts the rounds. PMR446 takes about 0.1 second per round, 70 cm about 3.5 and the airband about 10 (calculated). A short transmission in a large range can be missed, so use a small range or a larger step.

### 4. Full watch

![Full watch](docs/img/watch.png)

Listens to A, B and two priority channels in turn. When P1 or P2 becomes active, it takes over from A and B.

| Key | Function |
|:---:|---|
| **1** / **2** | Save channel A as P1 or P2. They stay saved after power-off |
| **0** | Put the active frequency in the VFO and close |

It ignores CTCSS and DCS tones, so it opens on any signal.

### 5. Morse decoder

![Morse decoder](docs/img/morse.png)

Shows Morse as text and adapts to the speed. It needs a strong, clean signal that switches on and off, such as a beacon.

| Key | Function |
|:---:|---|
| **0** | Clear the text |
| **5** | Sound on/off |

### 6. Signal log

![Signal log](docs/img/signal_log.png)

Also opens with hold **4**. Keeps the last 1000 or so signals from normal listening and scanning, newest first, also when the radio is off. The same station is logged once per five minutes.

| Key | Function |
|:---:|---|
| **Up / down** | Page |
| **1** – **7** | Put that frequency in the VFO and close |
| **0** twice | Clear the whole log |

The time comes from GPS. Without GPS you see `+12m`: 12 minutes after the radio was switched on. A grey `-1` means one power-on ago.

### 7. Nearby catcher

![Nearby catcher](docs/img/catcher.png)

Also opens with hold **6**. Hold the radio close to one that is transmitting. It switches between VHF and UHF by itself. When it finds the frequency, it beeps, goes to VFO and tunes to it.

- It works from about 50 to 300 MHz and from 300 to 660 MHz, on strong signals close by.
- It **overwrites the frequency you had in VFO**.
- It doesn't find the CTCSS or DCS tone. The stock frequency search does, and is still there: hold the top side key (or the other one, this isn't checked on a real radio).

## Back to base

![Back to base](docs/img/base.png)

Shows the distance and direction to a saved spot. GPS must be on and have a fix.

1. At your base, hold **7** and press **0**. A beep means the spot is saved.
2. Later, hold **7** again. The bottom left shows the distance, the bottom right the bearing in degrees.

- **North is always up.** The radio has no idea which way you are facing, so use a compass, the sun, or walk a bit and see if the distance drops.
- The spot stays saved when the radio is off. Programming the radio with CHIRP or the Baofeng software may erase it.
- Saving again replaces the old spot. After about 200 saves the storage is full.

| Message | What to do |
|---|---|
| `GPS IS OFF` | Turn GPS on in the menu |
| `NO GPS FIX` | Go outside and wait |
| `NO BASE YET` | Press **0** to save this spot |

## SOS light

Hold **5**. The screen turns white, and the backlight and LED flash SOS in Morse. This is light only: **nothing is transmitted**. Any key stops it.

## Dark mode

Hold **9**. The screen and LED go dark, but the radio keeps working and you still hear it. Hold **9** again to go back.

## Zones for A and B

A and B can each use their own zone. Make B active, choose its zone, and A keeps its own.

## Airband and AM

![Airband in AM](docs/img/airband.png)

The radio chooses AM by itself:

| Frequency | Mode |
|---|---|
| 108–136 MHz | Always AM |
| Below 30 MHz | AM when bandwidth is **Wide** |
| 225–400 MHz | AM when bandwidth is **Wide** |
| Everything else | FM |

On strong AM signals the radio turns its gain down, so the sound shouldn't distort, and back up when the signal fades. You can't transmit on aircraft frequencies.

## Problems

| Problem | Try this |
|---|---|
| No sound | Unplug the programming cable |
| Screen is black but the radio works | Hold **9**: dark mode is on |
| A channel is never scanned | Hold **0**, and check that scanning is on for that channel |
| Patcher says the file is wrong | Use the original V0.23 file, not an older or already patched one |
| Hold red does nothing, or the screen looks like version 1.0 | The apps and screens aren't installed. Flash part 1 and part 2 again |
| Radio stays black after flashing | [Take the battery out and flash again](FLASHING.md#the-radio-stays-black-or-doesnt-turn-on) |
