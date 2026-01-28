#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vpc.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

void tick(Vpc* dut, VerilatedVcdC* trace) {
    dut->clk = 0;
    dut->eval();
    trace->dump(sim_time);
    sim_time++;
    
    dut->clk = 1;
    dut->eval();
    trace->dump(sim_time);
    sim_time++;
}

void check(const char* test_name, uint32_t expected, uint32_t actual) {
    if (expected == actual) {
        std::cout << "[PASS] " << test_name << std::endl;
        tests_passed++;
    } else {
        std::cout << "[FAIL] " << test_name 
                  << " - expected: 0x" << std::hex << expected 
                  << ", got: 0x" << actual << std::dec << std::endl;
        tests_failed++;
    }
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    
    Vpc* dut = new Vpc;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/pc.vcd");
    
    std::cout << "===== Program Counter Testbench =====" << std::endl;
    
    // Initialize
    dut->clk = 0;
    dut->rst_n = 1;
    dut->load = 0;
    dut->en = 0;
    dut->addr = 0;
    dut->eval();
    
    // ========== Reset ==========
    std::cout << "\n--- Testing Reset ---" << std::endl;
    dut->rst_n = 0;
    tick(dut, trace);
    check("PC is 0 after reset", 0x00000000, dut->pc_out);
    
    dut->rst_n = 1;
    
    // ========== Hold when disabled ==========
    std::cout << "\n--- Testing Hold (en=0) ---" << std::endl;
    dut->en = 0;
    tick(dut, trace);
    check("PC holds at 0 when disabled", 0x00000000, dut->pc_out);
    tick(dut, trace);
    check("PC still holds at 0", 0x00000000, dut->pc_out);
    
    // ========== Increment when enabled ==========
    std::cout << "\n--- Testing Increment (en=1, load=0) ---" << std::endl;
    dut->en = 1;
    dut->load = 0;
    
    tick(dut, trace);
    check("PC increments to 4", 0x00000004, dut->pc_out);
    
    tick(dut, trace);
    check("PC increments to 8", 0x00000008, dut->pc_out);
    
    tick(dut, trace);
    check("PC increments to 12", 0x0000000C, dut->pc_out);
    
    tick(dut, trace);
    check("PC increments to 16", 0x00000010, dut->pc_out);
    
    // ========== Hold again ==========
    std::cout << "\n--- Testing Hold Again ---" << std::endl;
    dut->en = 0;
    tick(dut, trace);
    check("PC holds at 16 when disabled", 0x00000010, dut->pc_out);
    
    // ========== Load ==========
    std::cout << "\n--- Testing Load (en=1, load=1) ---" << std::endl;
    dut->en = 1;
    dut->load = 1;
    dut->addr = 0x00001000;
    tick(dut, trace);
    check("PC loads 0x1000", 0x00001000, dut->pc_out);
    
    dut->load = 0;
    tick(dut, trace);
    check("PC increments to 0x1004", 0x00001004, dut->pc_out);
    
    // ========== Jump backward ==========
    std::cout << "\n--- Testing Backward Jump ---" << std::endl;
    dut->load = 1;
    dut->addr = 0x00000100;
    tick(dut, trace);
    check("PC loads 0x100", 0x00000100, dut->pc_out);
    
    dut->load = 0;
    tick(dut, trace);
    check("PC increments to 0x104", 0x00000104, dut->pc_out);
    
    // ========== Load disabled ==========
    std::cout << "\n--- Testing Load Disabled (en=0, load=1) ---" << std::endl;
    dut->en = 0;
    dut->load = 1;
    dut->addr = 0xDEADBEEF;
    tick(dut, trace);
    check("PC holds when en=0 even with load=1", 0x00000104, dut->pc_out);
    
    // ========== Reset from non-zero ==========
    std::cout << "\n--- Testing Reset from Non-Zero ---" << std::endl;
    dut->rst_n = 0;
    tick(dut, trace);
    check("PC resets to 0", 0x00000000, dut->pc_out);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
