# Foundation USB audio contract

Foundation treats USB audio output as an inherited `fm1-base` platform
capability, not as a product-specific page or control.

Here, **USB audio out** means audio travelling from the FM-1 to a computer for
recording or monitoring. It does not mean routing the computer's audio into
Foundation.

## Contract

- A product's `app_render()` produces its normal stereo `lr` buffer.
- The FM-1 platform may make that rendered stereo signal available to the
  computer over USB audio.
- USB output must not change the product's local speaker/TRS behavior,
  master-level semantics, MIDI policy, or DSP signal.
- Foundation does not expose a USB-audio selector in its UI.
- USB audio input remains opt-in. Products that need computer audio input must
  explicitly enable the platform USB route and handle the incoming buffer.
- Foundation itself does not need USB input merely because USB output exists.

The pinned `fm1-base` audio path renders the application block and then passes
it through the platform USB mixer/recording path. Foundation therefore does
not need a second audio callback or a USB-specific output service.

## Validation

### Host

The native smoke suite records `foundation-usb-output.wav` while the Foundation
voice is active. CI verifies that the fixture is stereo, non-silent, and
generated without enabling USB input. The fixture is a routing check, not a
claim about acoustic loudness or a calibrated measurement.

### Hardware

With Foundation running on the FM-1:

1. Connect the FM-1 to a computer as a USB audio device.
2. Record the Foundation oscillator in Audacity, GarageBand, or another DAW.
3. Confirm that the recording contains the Foundation signal on both channels.
4. Confirm that local FM-1 output remains unchanged.
5. Confirm that disconnecting or stopping the computer recording does not alter
   Foundation's normal synth behavior.

The Foundation hardware record should include the FM-1 flash variant, host
software, sample-rate/channel configuration, and the tested build identity.

## Boundary with future work

Independent USB/SPEAKER/HEADPHONES muting or routing is not part of this
contract. That would require a small upstream `fm1-base` platform enhancement
to control the local DAC path independently while preserving USB capture.
