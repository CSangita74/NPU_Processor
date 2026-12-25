sim:
	mkdir -p docs
	verilator --cc --exe --build -Wno-fatal --top-module kv_top rtl/kv_dot.v tb/tb.cpp
	./obj_dir/Vkv_top
synth:
	sh scripts/synth.sh
.PHONY: sim synth
