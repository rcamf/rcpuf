#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vregister.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

void tick(Vregister* dut, VerilatedVcdC* trace) {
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
    
    Vregister* dut = new Vregister;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/register.vcd");
    
    std::cout << "===== 32-bit Register Testbench =====" << std::endl;
    
    // Initialize
    dut->clk = 0;
    dut->rst_n = 1;
    dut->en = 0;
    dut->d = 0;
    dut->eval();
    
    // ========== Test 1: Reset ==========
    std::cout << "\n--- Testing Reset ---" << std::endl;
    
    dut->rst_n = 0;
    dut->d = 0xDEADBEEF;
    dut->en = 1;
    tick(dut, trace);
    check("Reset forces q to 0x00000000", 0x00000000, dut->q);
    
    // ========== Test 2: Load value after reset ==========
    std::cout << "\n--- Testing Load ---" << std::endl;
    
    dut->rst_n = 1;
    dut->en = 1;
    dut->d = 0xCAFEBABE;
    tick(dut, trace);
    check("Load 0xCAFEBABE", 0xCAFEBABE, dut->q);
    
    // ========== Test 3: Hold when disabled ==========
    std::cout << "\n--- Testing Hold ---" << std::endl;
    
    dut->en = 0;
    dut->d = 0x12345678;
    tick(dut, trace);
    check("Hold value when disabled", 0xCAFEBABE, dut->q);
    
    tick(dut, trace);
    check("Still holding after another cycle", 0xCAFEBABE, dut->q);
    
    // ========== Test 4: Load new value ==========
    std::cout << "\n--- Testing New Load ---" << std::endl;
    
    dut->en = 1;
    dut->d = 0x12345678;
    tick(dut, trace);
    check("Load 0x12345678", 0x12345678, dut->q);
    
    // ========== Test 5: All ones ==========
    std::cout << "\n--- Testing All Ones ---" << std::endl;
    
    dut->d = 0xFFFFFFFF;
    tick(dut, trace);
    check("Load 0xFFFFFFFF", 0xFFFFFFFF, dut->q);
    
    // ========== Test 6: All zeros ==========
    std::cout << "\n--- Testing All Zeros ---" << std::endl;
    
    dut->d = 0x00000000;
    tick(dut, trace);
    check("Load 0x00000000", 0x00000000, dut->q);
    
    // ========== Test 7: Alternating bits ==========
    std::cout << "\n--- Testing Bit Patterns ---" << std::endl;
    
    dut->d = 0xAAAAAAAA;
    tick(dut, trace);
    check("Load 0xAAAAAAAA (alternating 10)", 0xAAAAAAAA, dut->q);
    
    dut->d = 0x55555555;
    tick(dut, trace);
    check("Load 0x55555555 (alternating 01)", 0x55555555, dut->q);
    
    // ========== Test 8: Single bit patterns ==========
    std::cout << "\n--- Testing Single Bits ---" << std::endl;
    
    dut->d = 0x00000001;
    tick(dut, trace);
    check("Load 0x00000001 (bit 0)", 0x00000001, dut->q);
    
    dut->d = 0x80000000;
    tick(dut, trace);
    check("Load 0x80000000 (bit 31)", 0x80000000, dut->q);
    
    dut->d = 0x00010000;
    tick(dut, trace);
    check("Load 0x00010000 (bit 16)", 0x00010000, dut->q);
    
    // ========== Test 9: Reset from non-zero ==========
    std::cout << "\n--- Testing Reset from Non-Zero ---" << std::endl;
    
    dut->d = 0xBAADF00D;
    tick(dut, trace);
    check("Load 0xBAADF00D first", 0xBAADF00D, dut->q);
    
    dut->rst_n = 0;
    tick(dut, trace);
    check("Reset clears to 0x00000000", 0x00000000, dut->q);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
