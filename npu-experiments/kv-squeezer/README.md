# KV-Squeezer: storing an AI model's memory in fewer bits

A small hardware experiment on one bottleneck of running language models on NPUs.

![animation](docs/kv_demo.gif)

## 1. The problem
A language model writes one token at a time. For each new token it reads back the
**KV cache**, its stored information about all earlier tokens. The cache grows with
the text, so the chip spends much of its time moving data.

```mermaid
flowchart LR
  M[("Memory: KV cache<br/>grows every token")] -- "slow, narrow path" --> N["NPU multipliers<br/>often waiting"]
  N -- "one new token" --> M
```

A study of four phones found NPU text generation limited by memory, and slower than
on the CPU ([Cai 2026](https://doi.org/10.48550/arXiv.2607.05475)).

## 2. The idea
Store each cache value in 4 bits, with **one shared shift for every 16 values**.

```mermaid
flowchart LR
  A["16 x 8-bit values<br/>128 bits"] --> B["find shared shift"] --> C["16 x 4-bit + 3-bit shift<br/>67 bits"]
  C --> D["multiply 8 x 4 bits"] --> E["add 16 results"] --> F["shift once"]
  Q["query values, 8-bit"] --> D
```

## 3. Step by step
**Step 1. Take 16 values.** Each uses 8 bits.

**Step 2. Choose the shift.** Pick the smallest shift (0 to 4) at which the values fit
in the 4-bit range, -8 to 7. A shift of 4 means "in steps of 16".

**Step 3. Store.** Divide each value by the step, round, and clip to the range.

**Step 4. Multiply and add.** The query values are multiplied with the small stored values.

**Step 5. Shift once.** The total is shifted back. This avoids 16 separate shifters.

### Worked example
![example](docs/kv_example.png)

One large value (90) forces a step of 16, so small values such as 5 become 0. This is
the weak point. In this example the dot product is still close (2448 against 2482,
1.4% error), but that is one hand-picked case; the random tests below are worse.

## 4. Results
![results](docs/kv_results.png)

| Design | Logic cells | Longest path | Bits per 16 values |
|---|---|---|---|
| 8-bit baseline | 11525 | 45 | 128 |
| 4-bit, expand then multiply | 12426 | 52 | 67 |
| 4-bit, shift once | 5657 | 49 | 67 |

- Against the baseline, shift-once uses 51% fewer cells and 48% fewer stored bits.
- Its longest logic path is longer (49 against 45), so it may be slower.
- Dot-product error: 11.72% on normal data, 15.87% with outliers.
- 40000 Verilator tests: the hardware matched the software reference every time.

## 5. Run it
```bash
sudo apt-get install verilator yosys
make sim      # test the hardware
make synth    # compare sizes
```

| Folder | Contents |
|---|---|
| rtl/ | Verilog for the three designs |
| tb/ | testbench and compression in software |
| docs/ | figures and animation |
| openroad/ | starter files, not yet run |

## 6. Limits
- Generic logic gates from Yosys, not Sky130 area. No timing or power analysis.
- Dot-product unit only: no memory, memory controller or compressor hardware.
- Random data, not a real model. The animation is drawn from the software rules.
- Not a new idea (see below).

## 7. Related work and sources
- [Liu 2024, KIVI](https://doi.org/10.48550/arXiv.2402.02750) stores the KV cache in
  2 bits with groups of 32, keeping recent tokens at full precision, and reports small
  accuracy loss on the models it tested.
- [Rouhani 2023, Microscaling formats](https://doi.org/10.48550/arXiv.2310.10537)
  describes narrow values with one shared scale per block of 32. Its 4-bit format
  lost much accuracy on many models when used without further training.
- [Cai 2026](https://doi.org/10.48550/arXiv.2607.05475) measures the mobile NPU bottleneck.

These papers were read through an automatic summary of their full text, so check exact
claims against the originals.

## Next steps
1. Reduce error with 4 or 8 bits chosen per group.
2. Test on the KV cache of a real small model.
3. Run Sky130 place and route.

*Built with AI assistance.*
