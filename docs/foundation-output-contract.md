# Foundation output contract

`framework/output.h` provides an optional MAIN output trim for products that
need a conservative, user-facing level boundary before the FM-1 stereo output
buffer is written.

## Control law

- The control range is `-24…0 dB`.
- The safe boot default is `-24 dB`.
- Gain is represented as bounded Q12 fixed-point values.
- The service clamps values before calculating gain.
- The trim is intentionally volatile unless a product defines and documents a
  separate safety-reviewed persistence policy.

The service is attenuation, not a limiter. It does not detect clipping,
protect speakers independently, or select between local and USB output paths.

## Audio placement

Products apply MAIN after their voice, modulation, mixing, and FX stages and
before writing the signed stereo `lr` samples:

```text
voice → modulation → mix → FX → MAIN trim → lr output
```

Both lanes must use the same MAIN state so stereo balance remains unchanged.
The platform `master_q12` value remains an independent physical MASTER input.

Products may omit this service. If they adopt it, their conformance document
must identify the integration point and preserve the conservative boot
default. Foundation integrates the service on its MAIN OUTPUT page with K1.
