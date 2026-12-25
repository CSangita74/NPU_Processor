#!/bin/sh
for top in kv_dot8 kv_dot4_expand kv_dot4_shift; do
  echo "== $top"
  yosys -p "read_verilog rtl/kv_dot.v; synth -flatten -noabc -top $top; abc -fast -g AND,OR,XOR; opt_clean; stat; ltp -noff" \
    | grep -E "Number of cells|Longest topological" | tail -2
done
