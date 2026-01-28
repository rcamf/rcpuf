#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vdecoder.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

void eval(Vdecoder* dut, VerilatedVcdC* trace) {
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
    
    Vdecoder* dut = new Vdecoder;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/decoder.vcd");
    
    std::cout << "===== 5-to-32 Decoder Testbench =====" << std::endl;
    
    // Test all 32 input values
    std::cout << "\n--- Testing All Inputs ---" << std::endl;
    
    for (int i = 0; i < 32; i++) {
        dut->in = i;
        eval(dut, trace);
        
        uint32_t expected = 1 << i;  // one-hot: bit i set
        
        char test_name[64];
        snprintf(test_name, sizeof(test_name), "Input %2d -> bit %2d high", i, i);
        check(test_name, expected, dut->out);
    }
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
