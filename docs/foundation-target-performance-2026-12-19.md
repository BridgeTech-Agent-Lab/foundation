# Foundation FM-1 target-performance measurement

Date: 2026-12-19

This record captures the first on-device runtime measurement of the Foundation
diagnostic build. The diagnostic package was built from the pinned `fm1-base`
revision with `target_measurement = true`, which enables and starts the
platform debug statistics at boot.

## Provenance

- Product: FM1 Foundation
- `fm1-base` revision: `4860f8cd8ae671a8f69cccf279fbc1c2dc475680`
- Workflow: `foundation-native-probe`
- Diagnostic workflow run: https://github.com/BridgeTech-Agent-Lab/fm1-firmware/actions/runs/50541282558
- Package SHA-256: `772641dc1c240b1483d5d229f097431f64b257a381825226baed3151b6a1d473`
- Foundation DEV ID: `g2d03a1a2`
- Package identity: `FM-1_726600`
- FM-1 model: FM-1; exact hardware revision not recorded
- Flash JEDEC ID: not recorded
- Measurement duration: 15 minutes

## Raw platform record

```text
stat 3/3 seq 3 up 0:15 [periodic,on] boots 1 crashes 0 late 0 maxus 529 gap 2033 lock 0 pass 28904 prog 0 cpu2 00 bt 00 wifi 0 | stk main 20428 irq 7584 ever main 20428 irq 7584 c1 -1 | 00000000000000
```

## Interpretation

- `late 0`: no audio DMA-half deadline misses were recorded.
- `maxus 529`: the longest measured audio render was 529 microseconds.
- The Foundation callback deadline is approximately 5,333 microseconds, so
  the observed peak was well below the deadline.
- `crashes 0` and `lock 0`: no crash or excessive interrupt lockout occurred.
- Main-stack headroom was 20,428 bytes; interrupt-stack headroom was 7,584
  bytes.
- `gap 2033` is the longest recorded TIMER5 gap, and `pass 28904` is the
  longest main-loop pass. Neither produced an audio deadline miss in this run.

## Status

The runtime result is healthy for this tested 15-minute session. The workflow
URL, package identity, and DEV ID are now recorded. The package SHA-256 and
flash JEDEC ID still need to be attached from the downloaded artifact and the
tested physical FM-1 respectively.
