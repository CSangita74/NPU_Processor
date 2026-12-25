sim:
	mkdir -p docs
	verilator --cc --exe --build -Wno-fatal --top-module systolic4 rtl/systolic4.v rtl/pe.v tb/tb.cpp
	./obj_dir/Vsystolic4
gif: sim
	python3 scripts/animate.py
	python3 scripts/plot.py
synth:
	for s in 0 1; do echo "SKIP=$$s"; yosys -q -p "read_verilog rtl/pe.v rtl/systolic4.v; chparam -set SKIP $$s systolic4; synth -flatten -top systolic4; tee -o /dev/stdout stat"; done
.PHONY: sim gif synth
