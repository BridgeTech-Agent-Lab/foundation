# Foundation FM-1 target-performance measurement

Date: 2026-12-23

This record captures the post-LFO Foundation diagnostic run. The diagnostic
package was built with `target_measurement = true`, enabling the pinned
`fm1-base` debug statistics.

## Provenance

- Product: FM1 Foundation
- `fm1-base` revision: `4860f8cd8ae671a8f69cccf279fbc1c2dc475680`
- Workflow: `foundation-native-build`
- Diagnostic workflow run: https://github.com/BridgeTech-Agent-Lab/foundation/actions/runs/51352164288
- Package SHA-256: `ad5c0942195fa21bbb7b2f5245098801da568d0f3c6f9c4b58ab88ec370405c5`
- Foundation DEV ID: `g17bd14ec`
- Package identity: `FM-1_831400`
- FM-1 model: FM-1; exact hardware revision not recorded
- Flash JEDEC ID: `0x856014` (the validated Foundation hardware unit)
- Measurement duration: 5 minutes after a clean power cycle

## Raw platform records

The first record followed installation and reported eight starts since
power-on. It had no crash or audio deadline errors. A clean power-cycle run
then produced the acceptance record below:

```text
stat 2/2 seq 2 up 0:05 [periodic,on] boots 1 crashes 0 late 0 maxus 421 gap 155 lock 0 pass 28604 prog 0 cpu2 00 bt 00 wifi 0 | stk main 20116 irq 7588 ever main 20116 irq 7588 c1 -1 | 00000000000000
```

## Interpretation

- `late 0`: no audio DMA-half deadline misses.
- `maxus 421`: longest measured audio render was 421 microseconds.
- The 256-frame, 48 kHz audio deadline is approximately 5,333 microseconds;
  the static callback budget is 4,000 microseconds.
- `gap 155` and `lock 0`: no concerning timer gap or interrupt lockout was
  recorded.
- `crashes 0`: no crash occurred.
- Main-stack headroom was 20,116 bytes; interrupt-stack headroom was 7,588
  bytes.
- `cpu2 00`, `bt 00`, and `wifi 0`: no second-core, Bluetooth, or Wi-Fi work
  was active in this Foundation configuration.
- `pass 28604` is the longest main-loop pass, not an audio-callback overrun.

## Status

The Foundation runtime measurement passes for this tested FM-1 unit and
five-minute scenario. The earlier `boots 8` value was not reproduced after a
clean power cycle; the acceptance record reports `boots 1`.
