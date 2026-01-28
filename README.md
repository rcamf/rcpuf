# RISC-V CPU Project

A structural implementation of a RISC-V CPU built from the ground up for learning purposes.

## Project Structure

```
riscv_cpu/
├── rtl/           # SystemVerilog source files
│   └── dff.sv     # D Flip-Flop (basic building block)
├── tb/            # C++ testbenches
│   └── tb_dff.cpp # D Flip-Flop testbench
├── waves/         # Generated waveform files (.vcd)
└── Makefile       # Build automation
```

## Prerequisites

Install Verilator and GTKWave:

**Ubuntu/Debian:**
```bash
sudo apt-get install verilator gtkwave
```

**macOS (Homebrew):**
```bash
brew install verilator
brew install --cask gtkwave
```

**Arch Linux:**
```bash
sudo pacman -S verilator gtkwave
```

## Building and Running

### Run D Flip-Flop Test
```bash
make test_dff
```

This will:
1. Compile the SystemVerilog with Verilator
2. Build the C++ simulation executable
3. Run the test
4. Generate waveform at `waves/dff.vcd`

### View Waveforms
```bash
gtkwave waves/dff.vcd
```

### Clean Build Artifacts
```bash
make clean
```

## Module Hierarchy (Planned)

1. **dff.sv** - D Flip-Flop (done)
2. **register.sv** - 32-bit register (32 DFFs)
3. **decoder.sv** - 5-to-32 decoder
4. **mux.sv** - 32-to-1 multiplexer
5. **register_file.sv** - Complete register file

## Learning Path

Each module is built structurally, instantiating lower-level components:
- Register instantiates 32 DFFs
- Register file instantiates 32 Registers + Decoder + Muxes
