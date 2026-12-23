# Foundation screen mirror

Foundation development builds enable the FM-1's existing `fm1-base` screen
and panel mirror. It is intended for development and candidate validation: it
lets us capture the exact 240x240 device display as a PNG and, when needed,
exercise the panel from a computer. It does not change the audio path or the
normal user interface when no mirror client is connected.

The Foundation workflow and the native-product starter write `mirror = true`
into the generated `fm1.toml` for development and candidate builds, and enable
the immediate-mode redraw hook. If a mirror frame cannot fit in
the USB transfer ring, the platform asks the app to invalidate and redraw its
screen; Foundation implements that with `app_redraw()` and the shared display
state. This keeps the captured image recoverable without maintaining a second
full-screen framebuffer.

## Capture an exact screen PNG

The capture helper belongs to the pinned `fm1-base` checkout. From a local
workspace:

```sh
git clone --filter=blob:none https://github.com/charlesvestal/fm1-base.git /tmp/fm1-base
git -C /tmp/fm1-base checkout 4860f8cd8ae671a8f69cccf279fbc1c2dc475680
python3 -m pip install mido python-rtmidi
python3 /tmp/fm1-base/tools/fm1_mirror.py foundation-screen.png
```

If more than one MIDI interface is present, list the ports and select the FM-1
port explicitly:

```sh
python3 /tmp/fm1-base/tools/fm1_mirror.py foundation-screen.png --port "FM-1"
```

The FM-1 must be connected by USB and running a Foundation build with mirror
support. The helper requests a refresh, waits for the screen update to finish,
saves the PNG, and disables mirroring. Use the resulting image when reporting
a layout or rendering defect; it is more reliable than a camera photograph.

The helper can also display a scaled live mirror during development:

```sh
python3 /tmp/fm1-base/tools/fm1_mirror.py --scale 3
```

## Safety and scope

Mirroring is off until a host requests it and automatically expires if the
host stops sending keep-alives. Remote panel input is accepted only while the
mirror session is active, so do not use the remote-input feature while a
musical performance or firmware update is in progress. Mirror traffic is
handled in the main loop; the audio callback remains unchanged.

This capability is currently a development and candidate-build aid. Whether
to expose it in a public product release is a separate product decision.

The mirror implementation, protocol, and helper are provided by the pinned
[fm1-base snapshot](https://github.com/charlesvestal/fm1-base/tree/4860f8cd8ae671a8f69cccf279fbc1c2dc475680).
