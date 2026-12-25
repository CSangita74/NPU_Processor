# ZeroSkip: a tiny AI accelerator that skips useless work

![demo](docs/demo.gif)

Neural networks spend much of their time multiplying matrices. After pruning and
quantization many values are zero, and multiplying by zero adds nothing.
This 4x4 INT8 systolic array detects those cases and skips them.

Green = computing, grey = skipped, number = running sum.

## Results
| Check | Result |
|---|---|
| Verilator tests against a software reference | 10002 tests, 0 wrong results |
| Multiplications skipped with 50% zeros in both inputs | 75.2% |
| Yosys generic cell count, without and with skip | 10190 and 10459 (+2.6%) |

![sparsity](docs/sparsity.png)

## Run it
    sudo apt-get install verilator yosys
    pip install pillow matplotlib
    make gif      # simulate, test, draw animation and chart
    make synth    # compare area with and without skip

## Limits
- Skipped multiplications are **not** a measured power saving. That needs
  gate-level switching activity with a real cell library.
- Cell counts are generic Yosys gates, not Sky130 area. Timing is not analysed.
- Random test data, not a trained network.
- Zero skipping is a known technique. This is a small, visual implementation.

## Next steps
1. Run through OpenROAD on Sky130 for area, timing and power.
2. Feed in weights from a pruned, quantized network.
3. Let an ML optimizer tune the flow settings.
