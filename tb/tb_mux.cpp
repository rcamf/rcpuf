#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vmux.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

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
    
    Vmux* dut = new Vmux;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/mux.vcd");
    
    std::cout << "===== 32-to-1 Mux Testbench =====" << std::endl;
    
    // Load unique values into each input
    std::cout << "\n--- Loading test data ---" << std::endl;
    for (int i = 0; i < 32; i++) {
        dut->data[i] = 0xA0000000 | (i << 16) | (i * 0x111);
    }
    
    // Test selecting each input
    std::cout << "\n--- Testing Selection ---" << std::endl;
    for (int i = 0; i < 32; i++) {
        dut->sel = i;
        dut->eval();
        trace->dump(sim_time);
        sim_time++;
        
        uint32_t expected = 0xA0000000 | (i << 16) | (i * 0x111);
        
        char test_name[64];
        snprintf(test_name, sizeof(test_name), "Select input %2d", i);
        check(test_name, expected, dut->out);
    }
    
    // Test with different data patterns
    std::cout << "\n--- Testing Data Patterns ---" << std::endl;
    
    // All zeros in slot 5
    dut->data[5] = 0x00000000;
    dut->sel = 5;
    dut->eval();
    trace->dump(sim_time++);
    check("Select zeros", 0x00000000, dut->out);
    
    // All ones in slot 10
    dut->data[10] = 0xFFFFFFFF;
    dut->sel = 10;
    dut->eval();
    trace->dump(sim_time++);
    check("Select ones", 0xFFFFFFFF, dut->out);
    
    // Alternating in slot 15
    dut->data[15] = 0xAAAAAAAA;
    dut->sel = 15;
    dut->eval();
    trace->dump(sim_time++);
    check("Select alternating", 0xAAAAAAAA, dut->out);
    
    // Summary
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
