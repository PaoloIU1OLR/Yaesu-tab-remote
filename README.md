# YaesuTab - Yaesu CAT remote for M5Stack Tab5

![YaesuTab](docs/cover.png)

**YaesuTab** turns an M5Stack **Tab5** into a full touch control panel for **Yaesu** HF radios.
Connect the radio's USB port to the Tab5 **USB-A** port with one cable: from the Tab5 screen you
control **everything** - frequency, bands, modes, levels, filters, DSP, meters, quick memories and
**the whole radio menu** with readable names and values. The same Tab5 also serves a web page, so
you can control the radio from a smartphone, tablet or PC over WiFi too.

The radio model and the CAT baud rate are **detected automatically**: nothing to set on the radio.
Italian / English. Tab5 version of [YaesuAdv](https://github.com/PaoloIU1OLR/YaesuAdv) (Cardputer ADV).

by **IU1OLR** - YouTube [@iu1olr](https://youtube.com/@iu1olr)

> ### ⚠️ BETA - testers wanted
> YaesuTab v1.0 is a **beta** and has **not yet been tested on a real radio**: I don't know anyone
> who owns both a Tab5 and a Yaesu radio. The CAT part is the same code as YaesuAdv (FT-891 tested
> on a real radio); the other models were written from Yaesu's CAT manuals.
> If you own a Tab5 and one of the supported radios, please try it and send a report (working or
> not!) to **iu1oscarlimaradio@gmail.com** or open a [GitHub issue](https://github.com/PaoloIU1OLR/Yaesu-tab-remote/issues).
> Please include: radio model, what works and what does not, and a photo of the Tab5
> **SETUP > INFO** page (it lists the USB devices seen and their speed).

> Not affiliated with Yaesu Musen Co., Ltd. "Yaesu" and the model names are used only to describe compatibility.

## Supported radios

| Radio | CAT ID | Menu items | USB on Tab5 |
|---|---|---|---|
| FT-891 | 0650 | 155 | direct (no hub) - expected to work |
| FT-991 / FT-991A | 0570 / 0670 | 150 | internal hub - **to be tested** |
| FTDX10 | 0761 | 193 | internal hub - **to be tested** |
| FTDX101D / FTDX101MP | 0681 / 0682 | 176 | internal hub - **to be tested** |
| FT-710 | 0800 | 198 | internal hub - **to be tested** |

**Known limitation (radios with internal USB hub):** the Tab5 USB-A port is the ESP32-P4
High-Speed USB host. With the current ESP-IDF (5.5) a Full-Speed device (the radio's Silicon Labs
CAT chip) behind a **High-Speed** hub is not supported. The FT-991/A, FTDX10, FTDX101 and FT-710
have an internal hub (for the USB sound card): if that hub is High-Speed the radio will not be seen.
Check **SETUP > INFO**: if `10C4:xxxx` (Silicon Labs) appears in the USB device list, the radio is
handled. Please report the result either way!

**Radio settings:** none. YaesuTab tries 4800 / 9600 / 19200 / 38400 / 115200 baud until the radio
answers, and keeps RTS high, so the radio's CAT RTS setting can be either ON or OFF.

## Features

**Tab5 touch screen** - three pages, landscape or portrait (auto-rotation with the motion sensor, or fixed):
- **RADIO**: large frequency (tap = type it, drag = tune), step, VFO-B, S-meter in RX and
  PO / SWR / ALC in TX, band and mode buttons for the connected model (FT-991/A also AIR, 2 m,
  70 cm and C4FM), power, ATT, IPO/AMP, AGC, NB, DNR, Narrow, A↔B, A→B, Lock and the
  **6 quick memories** (the same as the web page)
- **LEVELS**: sliders for power, AF volume, RF gain, squelch, mic gain, width, IF shift, NB level,
  DNR level, notch, contour, CW speed and pitch (drag the bar or use − / +); switches NB, DNR, DNF,
  notch, contour, APF, narrow, VOX, tuner; AGC
- **RADIO MENU**: the **whole radio menu (EX)** of the connected model, by group, with
  descriptions; tap an item to change it (list of choices, or value with ±step and keypad).
  Reset / maintenance items are hidden, CAT RATE is read only
- **SETUP**: WIFI (QR codes to join the network and open the page), SETTINGS (network name and
  password with on-screen keyboard, CAT baud automatic or fixed, USB port, language, rotation),
  INFO (radio, CAT status, USB devices and speed, contacts)

**Tab5 Keyboard** (optional, M5Unit-KEYBOARD library): TAB / F1-F3 change page, ESC closes,
ENTER opens / confirms, arrows tune (RADIO), select and adjust (LEVELS), browse the menu and
change values (RADIO MENU), digits type frequency and values; M setup, L language, R rotate,
A auto-rotation.

**Web page** (same as YaesuAdv, no internet needed): frequency, VFO, bands, modes, quick memories
(programming), meters, levels, RX/DSP, CW, VOX, tuner, full radio menu, **profiles** (save / load
the whole menu as `.json`, compatible with YaesuAdv), CAT console, WiFi setup (`yaesutab.local`),
IT/EN button.

**Safety**: the firmware never puts the radio in transmit through CAT (TX1/TX2 blocked),
keeps DTR low, refuses changes to the CAT RATE menu item and blocks reset / maintenance items.

## Install

Files in [`bin/`](bin), in the [Releases](https://github.com/PaoloIU1OLR/Yaesu-tab-remote/releases)
and on the [IU1OLR web flasher](https://paoloiu1olr.github.io/iu1olr-firmware/) (install from the browser or download for M5Launcher):

| File | Use |
|---|---|
| `YaesuTab_v1.0.bin` | app only - install with **M5Launcher** from the SD card |
| `YaesuTab_v1.0_merged.bin` | full image - write at address **0x0** (web flasher / esptool) |

## Hardware

- M5Stack Tab5 (the USB-A port is powered by the firmware)
- One of the radios above
- USB cable from the Tab5 **USB-A** port to the radio's USB port
- Optional: M5Stack Tab5 Keyboard

## First use

1. Connect the radio to the Tab5 USB-A port and switch both on.
2. Use the Tab5 screen directly, or for the web page: connect to the WiFi network **YaesuTab**
   (password **yaesutab73**) - or scan the QR code in **SETUP > WIFI** - and open **http://192.168.4.1**.
3. Optional: in the web page open "WiFi" and enter your home network; the Tab5 restarts and is
   reachable at **http://yaesutab.local** or at the IP shown in SETUP > WIFI.

## Build

Arduino IDE 2.x, board **M5Tab5** (M5Stack ESP32 core 3.3.x), libraries M5Unified / M5GFX
(optional M5Unit-KEYBOARD).

| Option | Value |
|---|---|
| Flash size | 16 MB |
| PSRAM | Enabled |
| Partition scheme | Huge APP |
| USB Mode | Hardware CDC |

Sources in [`src/YaesuTab_v1.0`](src/YaesuTab_v1.0): `YaesuTab_v1.0.ino` (startup, WiFi, web server),
`cat.h` (USB host with hub, CAT, model and baud detection), `ui.h` (startup screen, top bar, RADIO page,
setup), `pages.h` (LEVELS and RADIO MENU pages), `kbd.h` (Tab5 Keyboard), `web.h` (web page),
`menus.h` / `menus_c.h` (menu tables per model, **generated** by `tools/gen_menus.py --c`),
`splash_image.h` (startup image, **generated** by `tools/make_splash.py`).

## License

Non-commercial use only: [PolyForm Noncommercial License 1.0.0](https://polyformproject.org/licenses/noncommercial/1.0.0/)
with additional conditions - see [LICENSE](LICENSE).
If you want to use, modify or redistribute substantial parts of this code, please contact me first
(GitHub [@PaoloIU1OLR](https://github.com/PaoloIU1OLR) or iu1oscarlimaradio@gmail.com) and share your changes with me.

If you like the project, a donation is welcome: [paypal.me/PaoloRendano](https://paypal.me/PaoloRendano)

73 de IU1OLR
