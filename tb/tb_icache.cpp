#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vicache.h"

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
    
    // Create test program file
    std::ofstream program("program.hex");
    program << "00500093" << std::endl;  // ADDI x1, x0, 5
    program << "00A00113" << std::endl;  // ADDI x2, x0, 10
    program << "002081B3" << std::endl;  // ADD  x3, x1, x2
    program << "40110233" << std::endl;  // SUB  x4, x2, x1
    program << "0041F2B3" << std::endl;  // AND  x5, x3, x4
    program.close();
    
    Vicache* dut = new Vicache;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/icache.vcd");
    
    std::cout << "===== Instruction Cache Testbench =====" << std::endl;
    
    // ========== Test fetching instructions ==========
    std::cout << "\n--- Testing Instruction Fetch ---" << std::endl;
    
    // Fetch instruction 0 at address 0x00
    dut->addr = 0x00;
    dut->eval();
    trace->dump(sim_time++);
    check("Addr 0x00: ADDI x1, x0, 5", 0x00500093, dut->data);
    
    // Fetch instruction 1 at address 0x04
    dut->addr = 0x04;
    dut->eval();
    trace->dump(sim_time++);
    check("Addr 0x04: ADDI x2, x0, 10", 0x00A00113, dut->data);
    
    // Fetch instruction 2 at address 0x08
    dut->addr = 0x08;
    dut->eval();
    trace->dump(sim_time++);
    check("Addr 0x08: ADD x3, x1, x2", 0x002081B3, dut->data);
    
    // Fetch instruction 3 at address 0x0C
    dut->addr = 0x0C;
    dut->eval();
    trace->dump(sim_time++);
    check("Addr 0x0C: SUB x4, x2, x1", 0x40110233, dut->data);
    
    // Fetch instruction 4 at address 0x10
    dut->addr = 0x10;
    dut->eval();
    trace->dump(sim_time++);
    check("Addr 0x10: AND x5, x3, x4", 0x0041F2B3, dut->data);
    
    // ========== Test non-sequential access ==========
    std::cout << "\n--- Testing Non-Sequential Access ---" << std::endl;
    
    // Jump back to instruction 1
    dut->addr = 0x04;
    dut->eval();
    trace->dump(sim_time++);
    check("Jump to 0x04", 0x00A00113, dut->data);
    
    // Jump to instruction 3
    dut->addr = 0x0C;
    dut->eval();
    trace->dump(sim_time++);
    check("Jump to 0x0C", 0x40110233, dut->data);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
