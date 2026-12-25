# NPU experiments

Two small hardware projects about making AI chips do less unnecessary work.
Both are simulation and early synthesis only, built with AI assistance.

## 1. [KV-Squeezer](kv-squeezer/): store the model's memory in fewer bits
![KV-Squeezer](kv-squeezer/docs/kv_demo.gif)

48% fewer stored bits and 51% fewer logic cells in the dot-product unit than the
8-bit version, at the cost of 12-16% error on random data.

## 2. [ZeroSkip](zeroskip-npu/): skip multiplications by zero
![ZeroSkip](zeroskip-npu/docs/demo.gif)

75% of multiplications skipped when half of the input values are zero, for 2.6%
more logic cells. Power was not measured.

## Requirements
Ubuntu or WSL:

    sudo apt-get install build-essential verilator yosys python3-pip
    pip install pillow matplotlib

Then run `make sim` and `make synth` inside either folder.
