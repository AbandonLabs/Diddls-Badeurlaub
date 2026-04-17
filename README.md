# Diddls Badeurlaub

An interactive underwater animation screensaver for XFCE4, based on the original
*Diddls Badeurlaub* screensaver released in 1999 by Independent Arts Software for Windows.

Special thanks to Thomas Goletz, creator and artist of the enchanting Diddl mouse!

---

## Features

14 animated scenes, each interactive:

| Scene           | Description                                |
|-----------------|--------------------------------------------|
| Fass            | Diddl floating in a barrel                 |
| Schwan          | Diddl riding a swan                        |
| Ruderboot       | Diddl in a rowboat — the boat sinks        |
| Delphinboot     | Diddl towed by a dolphin — the rope snaps  |
| Delphinschaukel | Diddl swinging on a dolphin                |
| Karibik         | Diddl sipping a tropical drink             |
| Diddlina        | Diddl and Diddlina in a love boat          |
| Palmenboot      | Diddl in a palm boat                       |
| Seenot          | Diddl in distress, attacked by biting fish |
| Luftblase       | Diddl in a giant bubble                    |
| Logo            | The Diddl logo                             |
| Fahrrad         | Diddl riding an underwater bicycle         |
| Fisch           | Diddl swimming together with a big fish    |
| U-Boot          | Diddl in a submarine                       |

Click on a scene to interact with it. Each scene also has ambient animations
(swimming fish, rising bubbles, algae, rocks) and background music.

Interaction only works if the screensaver binary is launched manually.
If run by xfce4-screensaver, the screensaver will exit on any interaction.

---

## Dependencies

- **SDL2** — window management and input
- **libGL / Mesa** — OpenGL rendering
- **libpng** — PNG texture loading
- **libopenal** — audio playback (OpenAL)
- **libxfconf-0** *(optional)* — XFCE settings integration

Install on Debian/Ubuntu:
```
sudo apt install libsdl2-dev libgl-dev libpng-dev libopenal-dev libxfconf-0-dev
```

---

## Build

```sh
# Build
make

# Install system-wide (adjust PREFIX as needed)
sudo make install PREFIX=/usr
```

The binary is installed to `$(libexecdir)/xfce4-screensaver/diddl`.
Media assets go to `$(datadir)/diddls-badeurlaub/media.tar`.

---

## Settings

Settings are managed via the XFCE screensaver preferences UI
(*xfce4-screensaver-preferences → Diddls Badeurlaub → Configure*).

The following options are available:

**Volume**
- Master volume
- Background music volume
- Bubbling sound volume
- Scene sound volume
- Click sound volume

**Density**
- Algae and rocks density
- Fish density
- Bubble density

**Scenes**
Individual scenes can be enabled or disabled.

Settings are stored in the `xfce4-screensaver` xfconf channel under
`/screensavers/diddls-badeurlaub/`. They can also be edited with `xfconf-query`
or `xfce4-settings-editor`.

---

## Background Music

The screensaver plays five background tracks in rotation (WAV format, original
recordings from the 1999 Windows release):

- TG16X — background track 1
- TG17X — background track 2
- TG19X — background track 3
- TG20X — background track 4
- TG21X — background track 5

---

## Keyboard Shortcuts

| Key   | Action |
|-------|-------------------|
| `→`   | Next scene        |
| `←`   | Previous scene    |
| `M`   | Toggle mute       |
| `F5`  | Toggle fullscreen |
| `Esc` | Quit              |

---

## Portability

The codebase is structured for future portability:

- `src/platform.h` — documents platform boundaries; contains `detect_embedded_mode()`
  for xscreensaver/XFCE window embedding detection
- GLX fallback context (for rendering into a foreign X11 window) is isolated in `src/main.cpp`
- Settings backend is isolated in `src/settings.cpp` behind `#ifdef HAVE_XFCONF`

To port to **xscreensaver** (non-XFCE): the `-window-id` / `XSCREENSAVER_WINDOW`
detection already works. Replace the xfconf settings backend if per-screensaver
configuration is desired.

To port to **Windows**: replace GLX with WGL, `setenv()` with `SetEnvironmentVariable()`,
and the xfconf settings backend with the Win32 registry or an `.ini` file.

---

## License

Original artwork and music copyright © Thomas Goletz / Independent Arts Software GmbH.
This Linux port is a fan recreation for personal use.
