# Manual

For firmware 1.5 on the Baofeng UV-25 Plus. Back to the [README](README.md).

- [Flashing](#flashing)
- [First check](#first-check)
- [The menu](#the-menu)
- [Shortcuts](#shortcuts)
- [Main screen](#main-screen)
- [Typing a frequency](#typing-a-frequency)
- [Scanning](#scanning)
- [Spectrum scope](#spectrum-scope)
- [Apps](#apps): [signal finder](#1-signal-finder), [sideband](#2-sideband-usb), [range scan](#3-range-scan), [full watch](#4-full-watch), [Morse decoder](#5-morse-decoder), [signal log](#6-signal-log), [nearby catcher](#7-nearby-catcher), [sun compass](#8-sun-compass), [colours](#9-colours)
- [Extra apps](#extra-apps): [repeater book](#repeater-book), [tone finder](#tone-finder), [what's active](#whats-active), [frequency book](#frequency-book), [survival guide](#survival-guide), [spots and route](#spots-and-route)
- [P2000](#p2000)
- [Save a signal to a channel](#save-a-signal-to-a-channel)
- [Back to base](#back-to-base)
- [SOS beacon](#sos-beacon)
- [SOS light](#sos-light)
- [Dark mode](#dark-mode)
- [Zones for A and B](#zones-for-a-and-b)
- [Airband and AM](#airband-and-am)
- [Channels in the toolkit](#channels-in-the-toolkit)
- [Problems](#problems)

## Flashing

Installing, updating, going back to stock and fixing a radio that stays black are all in **[FLASHING.md](FLASHING.md)**.

## First check

Check these before you rely on the radio:

1. Sound and all buttons, with the programming cable **unplugged**.
2. Talking both ways with a second radio, on channels you really use.
3. The menu: press **OK**. You should see six tiles. If you get the old settings menu instead, flash both parts again.
4. Scanning: let the second radio transmit, first close by, then from far away.

## The menu

![Menu](docs/img/menu.png)

Press **OK** on the main screen. Choose with the numbers, or with up / down and **OK**. **Red** goes back.

![Scan and find](docs/img/menu_scan.png)

The bottom of the screen explains the item you are on and shows its shortcut. Yellow text on the right is the current state.

| Menu | Items |
|---|---|
| **1 Scan & find** | [Scan channels](#scanning), scan speed, undo skips, [range scan](#3-range-scan), [spectrum scope](#spectrum-scope), [nearby catcher](#7-nearby-catcher), [full watch](#4-full-watch), [signal log](#6-signal-log), frequency search, [P2000](#p2000), [what's active](#whats-active) |
| **2 Radio** | [VFO / channels](#typing-a-frequency), switch A / B, transmit power, reverse, monitor, FM radio, [sideband](#2-sideband-usb), [Morse](#5-morse-decoder), DTMF dial, [frequency book](#frequency-book), [repeater book](#repeater-book), [tone finder](#tone-finder) |
| **3 Position** | [Back to base](#back-to-base), [spots and route](#spots-and-route), [sun compass](#8-sun-compass), my position, [signal finder](#1-signal-finder) |
| **4 Emergency** | [SOS beacon](#sos-beacon), [SOS light](#sos-light), signal finder, [survival guide](#survival-guide), alarm |
| **5 Screen** | [Colours](#9-colours), [dark mode](#dark-mode), signal meter, lock keys, [extra apps](#extra-apps) |
| **6 Settings** | The stock settings menu, including [zones](#zones-for-a-and-b) |

- **Groups 1 and 2** have more than ten items. Scroll down for the ones without a number.
- **Alarm** asks for a second **OK**, so you can't start it by accident. **Red** stops it. The menu shows whether it only makes sound or also transmits. You choose that in **Settings**.
- **Monitor** stays on until you press a key.
- **Lock keys:** hold **\*** to unlock.
- **FM radio** opens as soon as the current signal stops.
- **Reverse** only works on channels with a repeater offset.

## Shortcuts

You don't need these, everything is in the menu. **Hold** the key on the main screen:

| Key | Function |
|:---:|---|
| **0** | Undo skips |
| **1** | Signal meter on/off |
| **2** | Spectrum scope |
| **3** | Fast or normal scan |
| **4** | Signal log |
| **5** | SOS light |
| **6** | Nearby catcher |
| **7** | Back to base |
| **8** | Transmit power |
| **9** | Dark mode on/off |
| **#** | Scan channels |
| **\*** | Lock or unlock the keys |
| **OK** | VFO or channels |
| **Red** | [Apps](#apps) as tiles |

Inside a tool, **red** closes it. Any other key without a function only beeps, except for the [SOS light](#sos-light).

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

**When a key doesn't work,** the screen says why:

| Message | Meaning |
|---|---|
| `Locked: hold * to open` | The keys are locked |
| `NO TX`, `Can't transmit here` | [Transmitting is blocked](README.md#limits) on this frequency |
| `Channel is busy` | Someone is transmitting, and the channel is set to wait |
| `Battery too low to send` | Charge the battery |
| `No repeater shift set` | Reverse needs a repeater channel |
| `Not in this zone` | That channel number isn't in the current zone |

Colours, scan speed and the live meter setting are remembered when the radio is off.

**Finding a transmitter:** turn on the live meter, hold the radio against your chest and turn around slowly. The signal is weakest when your body is between you and the transmitter.

## Typing a frequency

Hold **OK** to switch to VFO, then type the frequency in MHz.

| You type | You get |
|---|---|
| `145*5` **OK** | 145.50000 |
| `446*00625` | 446.00625 |
| `088*9` **OK** or `88*9` **OK** | 88.9 MHz on the FM radio |

- **\*** is the point. **OK** finishes and fills the rest with zeros.
- **87.5–108 MHz opens the FM radio**, because the normal receiver can't play broadcast stations properly.
- You can keep typing while a signal comes in.
- Typing a number during a VFO scan stops the scan.

## Scanning

Press **OK**, then **1** and **1**, or hold **#**. **Red** stops the scan.

- **It stops on noise:** press any number key. The scan moves on and ignores that channel until you turn the radio off. The channel itself isn't deleted.
- **Undo skips:** in the menu under **Scan & find**, or hold **0** on the main screen.
- **It misses weak signals:** hold **3** for normal scan. Hold **3** again for fast scan.
- **Mixed bands:** a zone can mix VHF, UHF and airband and still scan fast, at about 69 channels per second against 89 on one band (emulator).

While scanning, the number and name don't show every channel. The radio does check all of them.

## Spectrum scope

![Spectrum scope](docs/img/scope.png)

Hold **2**. The top half shows the signals now, with peaks that drop slowly. The bottom half shows the past. There is no sound while the scope is open.

The line at the top gives the strongest signal. `N` is the noise floor: dark blue is noise, and only signals above it get a colour.

| Key | Function |
|:---:|---|
| **1** – **6** | Width, from 0.4 to 16 MHz |
| **Up / down** | Move along the band |
| **7** | Hide what is there now, so only new signals stand out. Press again to show it |
| **0** | Tune to the strongest signal and close. Broadcast stations open in the FM radio |
| **\*** | [Save the strongest signal to a channel](#save-a-signal-to-a-channel) |
| **Red** | Close |

The scope looks at one frequency at a time. A short transmission can fall between two sweeps, so use a small width to catch those.

## Apps

![Apps](docs/img/apps.png)

These nine are built in and are all in the [menu](#the-menu). You can also hold the **red key** on the main screen and press a number. **Red** closes an app. The radio doesn't scan or listen to your channels while an app is open, except in full watch.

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
| **\*** | [Save it to a channel](#save-a-signal-to-a-channel) |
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
| **\***, then **1** – **7** | [Save it to a channel](#save-a-signal-to-a-channel) |
| **0** twice | Clear the whole log |

The time comes from GPS. Without GPS you see `+12m`: 12 minutes after the radio was switched on. A grey `-1` means one power-on ago.

### 7. Nearby catcher

![Nearby catcher](docs/img/catcher.png)

Also opens with hold **6**. Hold the radio close to one that is transmitting. It switches between VHF and UHF by itself. When it finds the frequency, it beeps and shows it.

| Key | Function |
|:---:|---|
| **0** | Put the frequency in the VFO and close |
| **\*** | [Save it to a channel](#save-a-signal-to-a-channel) |
| **5** | Search again |

- It works from about 50 to 300 MHz and from 300 to 660 MHz, on strong signals close by.
- It doesn't find the CTCSS or DCS tone. The stock search does, and is in the menu under **Scan & find** as **Frequency search**.

### 8. Sun compass

![Sun compass](docs/img/sun.png)

The radio has no compass, but it can calculate where the sun is. GPS must be on and have a fix.

1. Save your base first, see [Back to base](#back-to-base).
2. Open the sun compass and **point the top of the radio at the sun**. Don't look into the sun.
3. The green line shows the way to your base, for example `Turn 16 right`.

Without a saved base, the line points north. If the GPS gives no date, the radio asks for it once: type day and month, for example `0906` for 9 June. It doesn't work when the sun is down.

### 9. Colours

| Night | Daylight |
|:---:|:---:|
| ![Night colours](docs/img/main_night.png) | ![Daylight colours](docs/img/main_day.png) |

**1** is normal, **2** is red on black for the dark, **3** is dark on white for bright sun. The radio remembers your choice.

## Extra apps

You load these with the [toolkit](https://dekiller82.github.io/baofeng-uv25-plus-custom-firmware/): choose **Apps**, tick what you want and follow the steps. The radio is switched on normally, not in flash mode.

- **They only work on version 1.5 of this firmware.** After flashing another version, load them again.
- Loading replaces the whole set. Channels, settings, spots and routes stay.
- They have their own place in the menu, and **Screen**, **Extra apps** lists the ones you loaded.
- `Not loaded` means the app isn't on the radio. `The data is damaged` means loading was interrupted. Load the apps again.

In every list, **OK** tunes the radio and **\*** saves a channel.

### Repeater book

![Repeater book](docs/img/repeaters.png)

In the menu under **Radio**. A repeater listens on one frequency and sends what it hears out again on another, from a high place. To use one you need its frequency, the shift and usually a tone. This app sets all three.

| Key | Function |
|:---:|---|
| **OK** | Tune to it, with shift and tone |
| **\*** | Save it as a channel, with shift and tone |
| **5** | Nearest first, or A to Z |
| **#** | What is near the selected place |
| **4 / 6** | Jump through the list |

- Nearest first needs GPS.
- `Tone not listed` means the list has no tone. Use the [tone finder](#tone-finder).
- **Transmit is already on** when you save a repeater. The last screen shows it in red, and **1** turns it off.
- You need a ham licence to transmit on these repeaters.

### Tone finder

![Tone finder](docs/img/tone.png)

In the menu under **Radio**. Many radios send an inaudible tone, CTCSS or DCS, and stay silent for anyone without it. Go to the channel, open the app and wait until someone talks. The tone shows after it was measured the same three times in a row.

**OK** uses that tone when you transmit, **5** starts again. On a repeater, **#** listens to the input. That is where you hear the tone people send to open it, but you have to be close to them.

Some DCS codes have two names for the same signal, such as 023 inverted and 047 normal. The app shows one of them.

### What's active

| ![Choose a group](docs/img/active_pick.png) | ![What was heard](docs/img/active.png) |
|:---:|:---:|
| **Choose a group** | **What was heard** |

In the menu under **Scan & find**. The radio runs through a group of the frequency book, or the repeaters near you, and lists what it hears and how often. You don't have to save channels first. It needs the frequency book.

**0** skips a channel, **5** turns the sound off for a faster round. It stays on a signal for up to 5 seconds. An empty list only means nobody was transmitting while it listened.

### Frequency book

![Frequency book](docs/img/book.png)

**OK**, **2**, **0**. Known channels per region: distress, ships, walkie-talkies, CB, ham, aircraft, weather radio and the space station. The colour tells you what is allowed: green needs no licence but does need an approved radio, yellow needs a licence, red is for emergencies only and grey is listen only.

### Survival guide

| ![Topics](docs/img/guide_list.png) | ![A page](docs/img/guide.png) | ![Search](docs/img/guide_search.png) |
|:---:|:---:|:---:|
| **Topics** | **A page** | **Search** |

**OK**, **4**, **4**. 70 topics on first aid, water, shelter, fire, finding your way, signals and dangers. **0** searches for a word.

**It is a memory aid.** It doesn't replace a first aid course, and no doctor has reviewed it. If you can reach emergency services, call them first.

### Spots and route

![Spots and route](docs/img/spots.png)

**OK**, **3**, **2**. Save places by name, see the direction and distance to them, record your walk and follow it back. Needs GPS and works worldwide. **OK** opens this menu. Spots and routes stay after power-off.

## P2000

![P2000 messages](docs/img/p2000.png)

P2000 is the Dutch pager network for fire, ambulance and police. The radio turns its messages into text. In the menu under **Scan & find**, or press **OK**, **1**, **0**.

The coloured line shows the time, the service and the area. The time is in minutes and seconds, because the network doesn't send the hour. `+2` means two more pagers got the same message.

| Key | Function |
|:---:|---|
| **1** | Service: all, fire, ambulance, police or rescue |
| **2** | Area: all, or one of 15. The first is Amsterdam |
| **5** | Beep for new messages on/off |
| **Up / down** | Scroll |
| **0** | Clear the messages |
| **9** | [Reception page](#p2000-reception) |
| **Red** | Close |

- **Your own area:** press **2** until your area is at the bottom. Without a filter you get messages from the whole country. The filters and the beep are remembered.
- **Changing a filter** also removes the messages that don't match.
- The last 8 messages are kept until you close the screen.
- The radio doesn't scan or listen to your channels while P2000 is open.
- **It can be quiet for a while.** The network only transmits when there is something to send. The time in the top right is the last thing received.
- **`[...]`** is a part that couldn't be read. Try a window, a higher spot or a longer antenna.

### P2000 reception

![P2000 reception](docs/img/p2000_info.png)

Press **9** to see how well it works. Compare **Frames received** with **Frames on air**: the closer together, the better the spot. The count on air is an estimate from the length of each transmission.

## Save a signal to a channel

Press **\*** in the scope, range scan, the signal log or the nearby catcher.

| | |
|:---:|:---:|
| ![Choose a bank](docs/img/save_bank.png)<br>**1. Choose a bank** | ![Choose a spot](docs/img/save_spot.png)<br>**2. Choose a spot** |
| ![Type a name](docs/img/save_name.png)<br>**3. Type a name** | ![Check and save](docs/img/save_check.png)<br>**4. Check and save** |

1. **Bank:** you see how many spots are free. A full bank can't be chosen.
2. **Spot:** the first empty one is filled in. Use up / down for the next empty one, or type three digits. **A spot that is in use can't be chosen, so you never overwrite a channel.**
3. **Name:** up to 12 characters, typed like on an old phone. **\*** switches between capitals and small letters, **#** deletes. Leave it empty to use the frequency as the name.
4. **Check:** **1** allows transmitting on this channel, **2** switches between wide and narrow. **OK** saves.

Transmit is off unless you turn it on, except for a repeater from the [repeater book](#repeater-book). It can't be turned on for frequencies where it is [blocked](README.md#limits). A tone is only saved from the repeater book and the tone finder. Otherwise set it yourself if the channel needs one.

## Back to base

![Back to base](docs/img/base.png)

Shows the distance and direction to a saved spot. GPS must be on and have a fix.

In the menu under **Position**, or hold **7**.

1. At your base, open it and press **0**. A beep means the spot is saved.
2. Later, open it again. You see the distance, the bearing and an arrow.
3. **Start walking.** The screen then says which way to turn, for example `Turn 138 left`.

- **`Up = walking way`:** the arrow points from the way you are walking.
- **`Up = north`:** you are standing still. The radio has no compass and can't know which way you face. Walk at least 2 km/h, or use the [sun compass](#8-sun-compass).
- The spot stays saved when the radio is off. Programming the radio with CHIRP or the Baofeng software may erase it.
- Saving again replaces the old spot. After about 200 saves the storage is full.

| Message | What to do |
|---|---|
| `GPS is off` | Turn GPS on in the menu under **Settings** |
| `No GPS fix` | Go outside and wait |
| `No base yet` | Press **0** to save this spot |

## SOS beacon

![SOS beacon](docs/img/beacon.png)

Calls for help by itself: it sends SOS and your GPS position as Morse tones on the channel you are on. Anyone listening on that frequency can hear it, with any FM radio. **This transmits. Only use it in a real emergency.**

1. Go to a channel where people may be listening. If GPS is on, wait for a fix.
2. Open it in the menu under **Emergency**.
3. **Hold OK** to start.

| Key | Function |
|:---:|---|
| **1** / **2** / **3** | Repeat every 1, 3 or 10 minutes |
| **OK** | Send now |
| **PTT** | Talk |
| **Red** | Stop |

- Between transmissions the radio listens. `Heard a signal!` means someone transmitted on your channel.
- Without a GPS fix it sends the last known position. If there is none, it only sends SOS.
- It doesn't work on channels where transmitting is blocked, or when the battery is too low.
- A longer interval saves battery.
- **It doesn't alert emergency services.** If a phone works, call 112.

## SOS light

In the menu under **Emergency**, or hold **5**. The screen turns white, and the backlight and LED flash SOS in Morse. This is light only: **nothing is transmitted**. Any key stops it.

## Dark mode

In the menu under **Screen**, or hold **9**. The screen and LED go dark, but the radio keeps working and you still hear it. Hold **9** again to go back.

## Zones for A and B

A and B can each use their own zone. Make B active, choose its zone in the menu under **Settings**, **BANK**, and A keeps its own.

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

## Channels in the toolkit

![Channels](docs/img/toolkit_channels.png)

Open the [toolkit](https://dekiller82.github.io/baofeng-uv25-plus-custom-firmware/), choose **Channels** and read the radio. It is switched on normally. Nothing changes on the radio until you press **Write to radio**.

- **Paste from anywhere:** copy rows or columns in Excel, Google Sheets or another CSV, click the cell where they should start and press Ctrl+V. **Paste or import a table** lets you choose what each column means.
- **Transmit** takes `Off`, `Same`, a shift such as `-0.6`, or a frequency.
- **Tone sent** opens a repeater. **Tone needed** keeps your speaker silent until that tone comes in, so leave it empty when in doubt.
- **Writing** first downloads a backup. Then it writes only what changed and reads it back to check.
- **CHIRP still works.** The toolkit opens and saves CHIRP CSV files. Writing with CHIRP erases your Back to base position, so set it again afterwards. The toolkit keeps it.
- Radio settings are not in the toolkit. Change them on the radio.

This is new in 1.5 and only tested in an emulator so far, so keep your backup.

## Problems

| Problem | Try this |
|---|---|
| No sound | Unplug the programming cable |
| Screen is black but the radio works | Hold **9**: dark mode is on |
| A channel is never scanned | Hold **0**, and check that scanning is on for that channel |
| An extra app says `Not loaded` | [Load it](#extra-apps) with the toolkit |
| Patcher says the file is wrong | Use the original V0.23 file, not an older or already patched one |
| P2000 shows no messages | Set both filters to all and wait a few minutes. Then check the [reception page](#p2000-reception) |
| The keys do nothing | Hold **\*** to unlock them, and unplug the programming cable |
| OK opens the old settings menu, or the screen looks like version 1.0 | The apps and screens aren't installed. Flash part 1 and part 2 again |
| Radio stays black after flashing | [Take the battery out and flash again](FLASHING.md#the-radio-stays-black-or-doesnt-turn-on) |
