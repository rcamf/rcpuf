#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vdff.h"

// Simulation time tracking
vluint64_t sim_time = 0;

// Test counters
int tests_passed = 0;
int tests_failed = 0;

// Clock the module: low then high
void tick(Vdff* dut, VerilatedVcdC* trace) {
    // Clock falling edge
    dut->clk = 0;
    dut->eval();
    trace->dump(sim_time);
    sim_time++;
    
    // Clock rising edge
    dut->clk = 1;
    dut->eval();
    trace->dump(sim_time);
    sim_time++;
}

// Check expected value and report
void check(const char* test_name, int expected, int actual) {
    if (expected == actual) {
        std::cout << "[PASS] " << test_name << std::endl;
        tests_passed++;
    } else {
        std::cout << "[FAIL] " << test_name 
                  << " - expected: " << expected 
                  << ", got: " << actual << std::endl;
        tests_failed++;
    }
}

int main(int argc, char** argv) {
    // Initialize Verilator
    Verilated::commandArgs(argc, argv);
    
    // Create instance of our module
    Vdff* dut = new Vdff;
    
    // Set up waveform tracing
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/dff.vcd");
    
    std::cout << "===== D Flip-Flop Testbench =====" << std::endl;
    
    // Initialize signals
    dut->clk = 0;
    dut->rst_n = 1;
    dut->en = 0;
    dut->d = 0;
    dut->eval();
    
    // ========== Test 1: Reset ==========
    std::cout << "\n--- Testing Reset ---" << std::endl;
    
    // Assert reset (active low)
    dut->rst_n = 0;
    dut->d = 1;  // Data is 1, but reset should force q to 0
    dut->en = 1;
    tick(dut, trace);
    check("Reset forces q to 0", 0, dut->q);
    
    // ========== Test 2: Come out of reset ==========
    std::cout << "\n--- Testing Enable ---" << std::endl;
    
    // Release reset, enable is high, d is 1
    dut->rst_n = 1;
    dut->en = 1;
    dut->d = 1;
    tick(dut, trace);
    check("Capture d=1 when enabled", 1, dut->q);
    
    // ========== Test 3: Enable blocks update ==========
    std::cout << "\n--- Testing Enable Blocking ---" << std::endl;
    
    // Disable, change d to 0, q should stay 1
    dut->en = 0;
    dut->d = 0;
    tick(dut, trace);
    check("Hold value when disabled (q stays 1)", 1, dut->q);
    
    // Another clock cycle, still disabled
    tick(dut, trace);
    check("Still holds after another cycle", 1, dut->q);
    
    // ========== Test 4: Re-enable and capture ==========
    std::cout << "\n--- Testing Re-enable ---" << std::endl;
    
    // Re-enable, d is still 0, should capture
    dut->en = 1;
    tick(dut, trace);
    check("Capture d=0 when re-enabled", 0, dut->q);
    
    // ========== Test 5: Multiple transitions ==========
    std::cout << "\n--- Testing Multiple Transitions ---" << std::endl;
    
    dut->d = 1;
    tick(dut, trace);
    check("Transition 0->1", 1, dut->q);
    
    dut->d = 0;
    tick(dut, trace);
    check("Transition 1->0", 0, dut->q);
    
    dut->d = 1;
    tick(dut, trace);
    check("Transition 0->1 again", 1, dut->q);
    
    // ========== Test 6: Reset overrides everything ==========
    std::cout << "\n--- Testing Reset Override ---" << std::endl;
    
    // q is currently 1, assert reset
    dut->rst_n = 0;
    tick(dut, trace);
    check("Reset overrides (q forced to 0)", 0, dut->q);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    // Clean up
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
