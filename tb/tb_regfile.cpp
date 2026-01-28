#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vregfile.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

void tick(Vregfile* dut, VerilatedVcdC* trace) {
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
    
    Vregfile* dut = new Vregfile;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/regfile.vcd");
    
    std::cout << "===== Register File Testbench =====" << std::endl;
    
    // Initialize
    dut->clk = 0;
    dut->rst_n = 1;
    dut->en = 0;
    dut->data = 0;
    dut->rd = 0;
    dut->rs1 = 0;
    dut->rs2 = 0;
    dut->eval();
    
    // ========== Reset ==========
    std::cout << "\n--- Testing Reset ---" << std::endl;
    dut->rst_n = 0;
    tick(dut, trace);
    dut->rst_n = 1;
    tick(dut, trace);
    
    dut->rs1 = 0;
    dut->rs2 = 1;
    dut->eval();
    check("x0 reads zero after reset", 0x00000000, dut->out1);
    check("x1 reads zero after reset", 0x00000000, dut->out2);
    
    // ========== Write and Read ==========
    std::cout << "\n--- Testing Write and Read ---" << std::endl;
    
    // Write to x1
    dut->en = 1;
    dut->rd = 1;
    dut->data = 0xDEADBEEF;
    tick(dut, trace);
    
    dut->en = 0;
    dut->rs1 = 1;
    dut->eval();
    check("Read x1 after write", 0xDEADBEEF, dut->out1);
    
    // Write to x2
    dut->en = 1;
    dut->rd = 2;
    dut->data = 0xCAFEBABE;
    tick(dut, trace);
    
    dut->en = 0;
    dut->rs1 = 1;
    dut->rs2 = 2;
    dut->eval();
    check("x1 unchanged", 0xDEADBEEF, dut->out1);
    check("Read x2 after write", 0xCAFEBABE, dut->out2);
    
    // ========== x0 Always Zero ==========
    std::cout << "\n--- Testing x0 Hardwired Zero ---" << std::endl;
    
    // Try to write to x0
    dut->en = 1;
    dut->rd = 0;
    dut->data = 0xFFFFFFFF;
    tick(dut, trace);
    
    dut->en = 0;
    dut->rs1 = 0;
    dut->eval();
    check("x0 still zero after write attempt", 0x00000000, dut->out1);
    
    // ========== Simultaneous Read ==========
    std::cout << "\n--- Testing Simultaneous Read ---" << std::endl;
    
    // Write distinct values to x3 and x4
    dut->en = 1;
    dut->rd = 3;
    dut->data = 0x11111111;
    tick(dut, trace);
    
    dut->rd = 4;
    dut->data = 0x22222222;
    tick(dut, trace);
    
    dut->en = 0;
    dut->rs1 = 3;
    dut->rs2 = 4;
    dut->eval();
    check("Read x3 on port 1", 0x11111111, dut->out1);
    check("Read x4 on port 2", 0x22222222, dut->out2);
    
    // Read same register on both ports
    dut->rs1 = 3;
    dut->rs2 = 3;
    dut->eval();
    check("Read x3 on both ports (port 1)", 0x11111111, dut->out1);
    check("Read x3 on both ports (port 2)", 0x11111111, dut->out2);
    
    // ========== Write Multiple Registers ==========
    std::cout << "\n--- Testing Multiple Registers ---" << std::endl;
    
    // Write to x10, x20, x31
    dut->en = 1;
    
    dut->rd = 10;
    dut->data = 0xAAAAAAAA;
    tick(dut, trace);
    
    dut->rd = 20;
    dut->data = 0xBBBBBBBB;
    tick(dut, trace);
    
    dut->rd = 31;
    dut->data = 0xCCCCCCCC;
    tick(dut, trace);
    
    dut->en = 0;
    
    dut->rs1 = 10;
    dut->rs2 = 20;
    dut->eval();
    check("Read x10", 0xAAAAAAAA, dut->out1);
    check("Read x20", 0xBBBBBBBB, dut->out2);
    
    dut->rs1 = 31;
    dut->eval();
    check("Read x31", 0xCCCCCCCC, dut->out1);
    
    // ========== Enable Gating ==========
    std::cout << "\n--- Testing Enable Gating ---" << std::endl;
    
    // Try to write with en=0
    dut->en = 0;
    dut->rd = 10;
    dut->data = 0x00000000;
    tick(dut, trace);
    
    dut->rs1 = 10;
    dut->eval();
    check("x10 unchanged when en=0", 0xAAAAAAAA, dut->out1);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
