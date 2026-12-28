# Flashing the UV-25 Plus

You need the radio with a **charged battery**, a programming cable, and a computer with **Chrome or Edge** (Windows, macOS or Linux). Nothing has to be installed.

**Back up your channels first**, with CHIRP, the Baofeng software or **Channels** in the toolkit.

1. Open the [toolkit](https://dekiller82.github.io/baofeng-uv25-plus-custom-firmware/) in Chrome or Edge, choose **Firmware** and then **Version 1.5**. To do this without internet, [download it](https://github.com/dekiller82/baofeng-uv25-plus-custom-firmware/releases/latest/download/UV-25-Plus-flasher.html) first. The firmware is inside the page.
2. Plug the **USB end** of the cable into the computer. Leave the radio end loose. Click **Choose cable** and pick it from the list.
3. Put the radio in [flash mode](#flash-mode).
4. Plug the cable into the radio. Push it in all the way.
5. Click **Start flashing** and don't touch anything until it is done.
6. Version 1.5 has [two parts](#two-parts). The page guides you through both.
7. **Unplug the cable from the radio**, then switch the radio off and on. With the cable in, the buttons and the speaker don't work.
8. Plug the cable back in with the radio on normally, and [load the extra apps](#extra-apps).

![The toolkit while flashing](docs/img/flasher.png)

## Flash mode

<img src="docs/img/flash_mode.jpg" alt="UV-25 Plus in flash mode: green bar on, screen black" width="230" align="right">

1. Switch the radio **off**.
2. Hold the **two small buttons below PTT**. Not PTT itself, and not the button above it.
3. Switch the radio **on** while you hold them, then let go.

The radio is ready when the **bar above the speaker is green** and the **screen is black**. A black screen is normal here.

If the radio starts normally, switch it off and try again.

<br clear="right">

## Two parts

The radio has two memory chips, and flash mode can only write to one of them. So 1.5 is installed in two steps. **Always flash both**, also when you update. They belong together:

| Part | What it does |
|---|---|
| **1. Installer** | Temporary firmware. It copies the apps and screens to the second chip |
| **2. Firmware** | The real 1.5 |

After part 1 the radio restarts by itself. Wait until the screen says **DONE** with `0` to `9` and `A` to `E` in green. Unplug the cable, go back to flash mode and flash part 2.

![Installer finished](docs/img/installer.png)

| The installer says | What to do |
|---|---|
| `DONE` | Flash part 2 |
| `RUN IT AGAIN` | Switch the radio off and on. Only the failed parts are written again |
| `IN USE, NOTHING WRITTEN` or `UNKNOWN CHIP` | Your radio is different from the one this was made for. Use version 1.0 and open an issue with a photo |
| It stops at line 1 | This radio can't run the apps. Take the battery out and use version 1.0 |

**Updating from 1.2, 1.3 or 1.4** works the same way. Your channels, signal log and priority channels stay.

## Extra apps

After both parts, the toolkit asks which [extra apps](MANUAL.md#extra-apps) you want. This step does **not** use flash mode: switch the radio on normally, wait for the main screen and plug the cable in. Loading takes about a minute, and the radio restarts by itself.

The apps only work on version 1.5. You can change the set later under **Apps**.

## The radio stays black or doesn't turn on

Flash mode is separate from the firmware, so you can almost always get back in.

1. Unplug the cable and switch the radio off.
2. **Take the battery out for 30 seconds.** Without this, a crashed radio can stay stuck.
3. Put the battery back and start [flash mode](#flash-mode).
4. Flash **Version 1.0** or the original firmware.

## Other problems

| Problem | Try this |
|---|---|
| Flashing stopped halfway | The radio won't start normally, but flash mode still works. Start again at step 3 |
| The radio isn't found | Check that the bar is green and push the plug in further |
| The cable isn't in the list | Close CHIRP and Baofeng Bootloader Pro, and try another USB port |
| Linux doesn't allow the port | `sudo usermod -aG dialout $USER`, then log out and in |
| The page says the browser can't do this | Use Chrome or Edge. Firefox, Safari and phones don't work |

## Back to the original firmware

In the toolkit, choose **Firmware**, open **Older versions and other files**, choose **Another file** and open `UV25Pro_NRF_401+_V0.23_250522.kdhx` from [Baofeng's update package](https://baofeng.s3.amazonaws.com/Baofeng_UV-25_Plus_Firware_Update_Guide_20250526.zip). Keep a copy next to the toolkit, for when there is no internet.

Baofeng's own guide ends with a reset in menu 27. That can erase your channels, so only do it if the radio behaves strangely.

## With Baofeng's own tool

Baofeng Bootloader Pro (Windows) also works. Put the radio in flash mode, connect the cable, and use **Manual update** with the `.kdhx` files from the [release](https://github.com/dekiller82/baofeng-uv25-plus-custom-firmware/releases/latest). Flash `STEP1` first, wait for `DONE`, then flash `STEP2`.
