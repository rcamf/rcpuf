# RISC-V CPU Project Makefile

# Directories
RTL_DIR = rtl
TB_DIR = tb
WAVES_DIR = waves
OBJ_DIR = obj_dir

# Verilator flags
VFLAGS = --cc --trace --exe -Wno-fatal

# Default target
.PHONY: all clean

all: test_dff test_register test_decoder test_mux test_regfile test_pc test_idec test_alu test_icache test_sm test_cu test_pipeline_regs

# ===== D Flip-Flop =====
test_dff: $(RTL_DIR)/dff.sv $(TB_DIR)/tb_dff.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling DFF ==="
	verilator $(VFLAGS) $(RTL_DIR)/dff.sv $(TB_DIR)/tb_dff.cpp -o dff_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vdff.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/dff_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/dff.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/dff.vcd"

# ===== Clean =====
clean:
	rm -rf $(OBJ_DIR) $(WAVES_DIR)/*.vcd

# ===== 32-bit Register =====
test_register: $(RTL_DIR)/dff.sv $(RTL_DIR)/register.sv $(TB_DIR)/tb_register.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling Register ==="
	verilator $(VFLAGS) $(RTL_DIR)/register.sv $(RTL_DIR)/dff.sv $(TB_DIR)/tb_register.cpp -o register_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vregister.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/register_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/register.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/register.vcd"

# ===== Decoder =====
test_decoder: $(RTL_DIR)/decoder.sv $(TB_DIR)/tb_decoder.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling Decoder ==="
	verilator $(VFLAGS) $(RTL_DIR)/decoder.sv $(TB_DIR)/tb_decoder.cpp -o decoder_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vdecoder.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/decoder_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/decoder.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/decoder.vcd"

# ===== Mux =====
test_mux: $(RTL_DIR)/mux.sv $(TB_DIR)/tb_mux.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling Mux ==="
	verilator $(VFLAGS) $(RTL_DIR)/mux.sv $(TB_DIR)/tb_mux.cpp -o mux_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vmux.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/mux_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/mux.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/mux.vcd"

# ===== Register File =====
test_regfile: $(RTL_DIR)/regfile.sv $(RTL_DIR)/reg32.sv $(RTL_DIR)/dff.sv $(RTL_DIR)/decoder.sv $(RTL_DIR)/mux.sv $(TB_DIR)/tb_regfile.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling Register File ==="
	verilator $(VFLAGS) $(RTL_DIR)/regfile.sv $(RTL_DIR)/reg32.sv $(RTL_DIR)/dff.sv $(RTL_DIR)/decoder.sv $(RTL_DIR)/mux.sv $(TB_DIR)/tb_regfile.cpp -o regfile_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vregfile.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/regfile_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/regfile.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/regfile.vcd"

# ===== Program Counter =====
test_pc: $(RTL_DIR)/pc.sv $(TB_DIR)/tb_pc.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling PC ==="
	verilator $(VFLAGS) $(RTL_DIR)/pc.sv $(TB_DIR)/tb_pc.cpp -o pc_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vpc.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/pc_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/pc.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/pc.vcd"

# ===== Instruction Decoder =====
test_idec: $(RTL_DIR)/instruction_decoder.sv $(TB_DIR)/tb_instruction_decoder.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling Instruction Decoder ==="
	verilator $(VFLAGS) $(RTL_DIR)/instruction_decoder.sv $(TB_DIR)/tb_instruction_decoder.cpp -o idec_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vinstruction_decoder.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/idec_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/instruction_decoder.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/instruction_decoder.vcd"

# ===== ALU =====
test_alu: $(RTL_DIR)/alu/alu.sv $(RTL_DIR)/alu/add_instr.sv $(RTL_DIR)/alu/sub_instr.sv $(RTL_DIR)/alu/and_instr.sv $(RTL_DIR)/alu/or_instr.sv $(RTL_DIR)/alu/xor_instr.sv $(TB_DIR)/tb_alu.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling ALU ==="
	verilator $(VFLAGS) $(RTL_DIR)/alu/alu.sv $(RTL_DIR)/alu/add_instr.sv $(RTL_DIR)/alu/sub_instr.sv $(RTL_DIR)/alu/and_instr.sv $(RTL_DIR)/alu/or_instr.sv $(RTL_DIR)/alu/xor_instr.sv $(TB_DIR)/tb_alu.cpp -o alu_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Valu.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/alu_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/alu.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/alu.vcd"

# ===== Control Unit =====
test_cu: $(RTL_DIR)/core/cpu_defs.sv $(RTL_DIR)/core/cu.sv $(TB_DIR)/tb_cu.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling Control Unit ==="
	verilator $(VFLAGS) --top-module cu $(RTL_DIR)/core/cpu_defs.sv $(RTL_DIR)/core/cu.sv $(TB_DIR)/tb_cu.cpp -o cu_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vcu.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/cu_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/cu.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/cu.vcd"

# ===== Instruction Cache =====
test_icache: $(RTL_DIR)/memory/icache.sv $(TB_DIR)/tb_icache.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling Instruction Cache ==="
	verilator $(VFLAGS) $(RTL_DIR)/memory/icache.sv $(TB_DIR)/tb_icache.cpp -o icache_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vicache.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/icache_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/icache.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/icache.vcd"

# ===== CPU =====
test_cpu: $(TB_DIR)/tb_cpu.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling CPU ==="
	verilator $(VFLAGS) --top-module cpu \
		$(RTL_DIR)/core/cpu_defs.sv \
		$(RTL_DIR)/core/cpu.sv \
		$(RTL_DIR)/core/pc.sv \
		$(RTL_DIR)/core/cu.sv \
		$(RTL_DIR)/core/state_machine.sv \
		$(RTL_DIR)/core/pipeline_regs.sv \
		$(RTL_DIR)/core/instruction_decoder.sv \
		$(RTL_DIR)/core/regfile.sv \
		$(RTL_DIR)/memory/icache.sv \
		$(RTL_DIR)/alu/alu.sv \
		$(RTL_DIR)/alu/add_instr.sv \
		$(RTL_DIR)/alu/sub_instr.sv \
		$(RTL_DIR)/alu/and_instr.sv \
		$(RTL_DIR)/alu/or_instr.sv \
		$(RTL_DIR)/alu/xor_instr.sv \
		$(RTL_DIR)/primitives/dff.sv \
		$(RTL_DIR)/primitives/reg32.sv \
		$(RTL_DIR)/primitives/decoder.sv \
		$(RTL_DIR)/primitives/mux.sv \
		$(TB_DIR)/tb_cpu.cpp -o cpu_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vcpu.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/cpu_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/cpu.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/cpu.vcd"

# ===== State Machine =====
test_sm: $(RTL_DIR)/core/cpu_defs.sv $(RTL_DIR)/core/state_machine.sv $(TB_DIR)/tb_state_machine.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling State Machine ==="
	verilator $(VFLAGS) --top-module state_machine $(RTL_DIR)/core/cpu_defs.sv $(RTL_DIR)/core/state_machine.sv $(TB_DIR)/tb_state_machine.cpp -o sm_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vstate_machine.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/sm_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/state_machine.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/state_machine.vcd"

# ===== Pipeline Registers =====
test_pipeline_regs: $(RTL_DIR)/core/pipeline_regs.sv $(RTL_DIR)/primitives/reg32.sv $(RTL_DIR)/primitives/dff.sv $(TB_DIR)/tb_pipeline_regs.cpp
	@mkdir -p $(WAVES_DIR)
	@echo "=== Compiling Pipeline Registers ==="
	verilator $(VFLAGS) $(RTL_DIR)/core/pipeline_regs.sv $(RTL_DIR)/primitives/reg32.sv $(RTL_DIR)/primitives/dff.sv $(TB_DIR)/tb_pipeline_regs.cpp -o pipeline_regs_sim
	@echo "=== Building ==="
	make -C $(OBJ_DIR) -f Vpipeline_regs.mk
	@echo "=== Running Simulation ==="
	./$(OBJ_DIR)/pipeline_regs_sim
	@echo ""
	@echo "Waveform saved to $(WAVES_DIR)/pipeline_regs.vcd"
	@echo "View with: gtkwave $(WAVES_DIR)/pipeline_regs.vcd"
