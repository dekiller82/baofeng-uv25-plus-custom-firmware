# Manual

For firmware 1.0 on the Baofeng UV-25 Plus. Back to the [README](README.md).

- [Flashing](#flashing)
- [Going back to stock](#going-back-to-stock)
- [First check](#first-check)
- [Key overview](#key-overview)
- [Main screen](#main-screen)
- [Scanning](#scanning)
- [Spectrum scope](#spectrum-scope)
- [Last heard](#last-heard)
- [Nearby catcher](#nearby-catcher)
- [Back to base](#back-to-base)
- [SOS light](#sos-light)
- [Dark mode](#dark-mode)
- [Zones for A and B](#zones-for-a-and-b)
- [Airband and AM](#airband-and-am)
- [Problems](#problems)

## Flashing

Download the firmware first, see [Install](README.md#install). Back up your channels and start with a full battery.

1. Turn the radio **off** and unplug the programming cable.
2. Open **Baofeng Bootloader Pro** on the PC. It is in Baofeng's update package.
3. Select `UV25Pro_V0.23_SHTF_1.0.kdhx`.
4. Hold the **two buttons below PTT** (SK2 and SK3) and turn the radio **on**. The light turns green.
5. Connect the programming cable and choose its COM port.
6. Click **Manual update** and wait until it is done. Don't unplug anything.
7. **Unplug the programming cable** and restart the radio.

> [!NOTE]
> Baofeng's own guide ends with a reset through menu 27. A reset can erase your channels and settings, so only do it if the radio behaves strangely, and only with a backup.

## Going back to stock

Follow the same steps with Baofeng's original `UV25Pro_NRF_401+_V0.23_250522.kdhx`. The two buttons start a separate flash mode that this firmware doesn't touch, so this should also work when the custom firmware doesn't start.

## First check

Check these before you rely on the radio:

1. Sound and all buttons, with the programming cable **unplugged**.
2. Talking both ways with a second radio, on channels you really use.
3. Scanning: let the second radio transmit, first close by, then from far away.

## Key overview

**Hold** a number on the main screen:

| Key | Function |
|:---:|---|
| **0** | Bring back skipped channels |
| **1** | Live signal meter on/off |
| **2** | Spectrum scope |
| **3** | Fast or normal scan |
| **4** | Last heard |
| **5** | SOS light |
| **6** | Nearby catcher |
| **7** | Back to base |
| **8** | Transmit power (stock function) |
| **9** | Dark mode on/off |

Any key that has no function inside a tool closes that tool.

## Main screen

![Main screen while receiving](docs/img/main_rx.png)

The active channel is large, the other one is small and grey. From left to right, the line above it shows:

| Label | Meaning |
|---|---|
| `A 001` / `A VFO` | Slot and channel number, or VFO |
| `H` `M` `L` | High, medium or low transmit power |
| `W` `N` | Wide or narrow |
| `AM` | Receiving in AM |
| `+` `-` | Repeater offset |
| `CT` `DC` | CTCSS or DCS tone |
| `R` `T` | Reverse or talkaround |
| Right side | Zone name |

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

## Last heard

![Last heard](docs/img/last_heard.png)

Hold **4**. Shows the last 7 channels that had a signal, newest first, and how many minutes ago. The list is cleared when you turn the radio off.

## Nearby catcher

![Nearby catcher](docs/img/catcher.png)

Hold **6** and hold the radio close to one that is transmitting. It switches between VHF and UHF by itself. When it finds the frequency, it beeps, goes to VFO and tunes to it.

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

Hold **9**. The screen and LED go dark, but the radio keeps working. Hold **9** again to go back.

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
| Radio doesn't start after flashing | [Go back to stock](#going-back-to-stock) |
