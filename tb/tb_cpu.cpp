#include <stdlib.h>
#include <iostream>
#include <fstream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vcpu.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

// States
const int FETCH     = 0;
const int DECODE    = 1;
const int EXECUTE   = 2;
const int MEMORY    = 3;
const int WRITEBACK = 4;

const char* state_name(int s) {
    switch(s) {
        case FETCH:     return "FETCH";
        case DECODE:    return "DECODE";
        case EXECUTE:   return "EXECUTE";
        case MEMORY:    return "MEMORY";
        case WRITEBACK: return "WRITEBACK";
        default:        return "UNKNOWN";
    }
}

void tick(Vcpu* dut, VerilatedVcdC* trace) {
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
    
    // Create test program file
    // ADDI x1, x0, 5     -> x1 = 5
    // ADDI x2, x0, 10    -> x2 = 10
    // ADD  x3, x1, x2    -> x3 = 15
    std::ofstream program("program.hex");
    program << "00500093" << std::endl;  // ADDI x1, x0, 5
    program << "00A00113" << std::endl;  // ADDI x2, x0, 10
    program << "002081B3" << std::endl;  // ADD  x3, x1, x2
    program.close();
    
    Vcpu* dut = new Vcpu;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 10);
    trace->open("waves/cpu.vcd");
    
    std::cout << "===== Multi-Cycle CPU Testbench =====" << std::endl;
    
    // Initialize and reset
    dut->clk = 0;
    dut->rst_n = 0;
    dut->eval();
    trace->dump(sim_time++);
    
    // Hold reset
    tick(dut, trace);
    
    // Release reset
    dut->rst_n = 1;
    dut->eval();
    
    std::cout << "\n--- After Reset ---" << std::endl;
    std::cout << "  PC: 0x" << std::hex << dut->pc_out << std::dec << std::endl;
    check("PC starts at 0", 0x00, dut->pc_out);
    
    std::cout << "\n===== Instruction 1: ADDI x1, x0, 5 =====" << std::endl;
    
    // FETCH
    std::cout << "\n--- FETCH ---" << std::endl;
    std::cout << "  PC: 0x" << std::hex << dut->pc_out << std::dec << std::endl;
    tick(dut, trace);
    
    // DECODE
    std::cout << "\n--- DECODE ---" << std::endl;
    std::cout << "  PC: 0x" << std::hex << dut->pc_out << std::dec << std::endl;
    std::cout << "  Instruction: 0x" << std::hex << dut->instruction << std::dec << std::endl;
    tick(dut, trace);
    
    // EXECUTE
    std::cout << "\n--- EXECUTE ---" << std::endl;
    std::cout << "  ALU Result: " << dut->data << std::endl;
    tick(dut, trace);
    
    // WRITEBACK
    std::cout << "\n--- WRITEBACK ---" << std::endl;
    tick(dut, trace);
    
    // Check PC advanced
    std::cout << "  PC after instruction 1: 0x" << std::hex << dut->pc_out << std::dec << std::endl;
    check("PC advanced to 0x04", 0x04, dut->pc_out);
    
    std::cout << "\n===== Instruction 2: ADDI x2, x0, 10 =====" << std::endl;
    
    // FETCH
    std::cout << "\n--- FETCH ---" << std::endl;
    tick(dut, trace);
    
    // DECODE
    std::cout << "\n--- DECODE ---" << std::endl;
    std::cout << "  Instruction: 0x" << std::hex << dut->instruction << std::dec << std::endl;
    tick(dut, trace);
    
    // EXECUTE
    std::cout << "\n--- EXECUTE ---" << std::endl;
    std::cout << "  ALU Result: " << dut->data << std::endl;
    tick(dut, trace);
    
    // WRITEBACK
    std::cout << "\n--- WRITEBACK ---" << std::endl;
    tick(dut, trace);
    
    check("PC advanced to 0x08", 0x08, dut->pc_out);
    
    std::cout << "\n===== Instruction 3: ADD x3, x1, x2 =====" << std::endl;
    
    // FETCH
    std::cout << "\n--- FETCH ---" << std::endl;
    tick(dut, trace);
    
    // DECODE
    std::cout << "\n--- DECODE ---" << std::endl;
    std::cout << "  Instruction: 0x" << std::hex << dut->instruction << std::dec << std::endl;
    tick(dut, trace);
    
    // EXECUTE
    std::cout << "\n--- EXECUTE ---" << std::endl;
    std::cout << "  ALU Result (should be 15): " << dut->data << std::endl;
    tick(dut, trace);
    
    // WRITEBACK
    std::cout << "\n--- WRITEBACK ---" << std::endl;
    tick(dut, trace);
    
    check("PC advanced to 0x0C", 0x0C, dut->pc_out);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
