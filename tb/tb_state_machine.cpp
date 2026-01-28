#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vstate_machine.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

// State definitions (match the enum)
const int FETCH     = 0;
const int DECODE    = 1;
const int EXECUTE   = 2;
const int MEMORY    = 3;
const int WRITEBACK = 4;

// Opcodes
const int OP_RTYPE  = 0b0110011;
const int OP_ITYPE  = 0b0010011;
const int OP_LOAD   = 0b0000011;
const int OP_STORE  = 0b0100011;
const int OP_BRANCH = 0b1100011;

const char* state_name(int state) {
    switch(state) {
        case FETCH:     return "FETCH";
        case DECODE:    return "DECODE";
        case EXECUTE:   return "EXECUTE";
        case MEMORY:    return "MEMORY";
        case WRITEBACK: return "WRITEBACK";
        default:        return "UNKNOWN";
    }
}

void tick(Vstate_machine* dut, VerilatedVcdC* trace) {
    dut->clk = 0;
    dut->eval();
    trace->dump(sim_time);
    sim_time++;
    
    dut->clk = 1;
    dut->eval();
    trace->dump(sim_time);
    sim_time++;
}

void check(const char* test_name, int expected, int actual) {
    if (expected == actual) {
        std::cout << "[PASS] " << test_name << std::endl;
        tests_passed++;
    } else {
        std::cout << "[FAIL] " << test_name 
                  << " - expected: " << state_name(expected)
                  << ", got: " << state_name(actual) << std::endl;
        tests_failed++;
    }
}

int main(int argc, char** argv) {
    Verilated::commandArgs(argc, argv);
    
    Vstate_machine* dut = new Vstate_machine;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/state_machine.vcd");
    
    std::cout << "===== State Machine Testbench =====" << std::endl;
    
    // Initialize
    dut->clk = 0;
    dut->rst_n = 0;
    dut->opcode = 0;
    dut->eval();
    
    // Reset
    std::cout << "\n--- Testing Reset ---" << std::endl;
    tick(dut, trace);
    dut->rst_n = 1;
    dut->eval();
    check("Reset to FETCH", FETCH, dut->state);
    
    // ========== Test R-type instruction (ADD) ==========
    std::cout << "\n--- Testing R-type (ADD): FETCH->DECODE->EXECUTE->WRITEBACK->FETCH ---" << std::endl;
    dut->opcode = OP_RTYPE;
    
    tick(dut, trace);
    check("R-type: FETCH -> DECODE", DECODE, dut->state);
    
    tick(dut, trace);
    check("R-type: DECODE -> EXECUTE", EXECUTE, dut->state);
    
    tick(dut, trace);
    check("R-type: EXECUTE -> WRITEBACK", WRITEBACK, dut->state);
    
    tick(dut, trace);
    check("R-type: WRITEBACK -> FETCH", FETCH, dut->state);
    
    // ========== Test I-type instruction (ADDI) ==========
    std::cout << "\n--- Testing I-type (ADDI): FETCH->DECODE->EXECUTE->WRITEBACK->FETCH ---" << std::endl;
    dut->opcode = OP_ITYPE;
    
    tick(dut, trace);
    check("I-type: FETCH -> DECODE", DECODE, dut->state);
    
    tick(dut, trace);
    check("I-type: DECODE -> EXECUTE", EXECUTE, dut->state);
    
    tick(dut, trace);
    check("I-type: EXECUTE -> WRITEBACK", WRITEBACK, dut->state);
    
    tick(dut, trace);
    check("I-type: WRITEBACK -> FETCH", FETCH, dut->state);
    
    // ========== Test LOAD instruction ==========
    std::cout << "\n--- Testing LOAD: FETCH->DECODE->EXECUTE->MEMORY->WRITEBACK->FETCH ---" << std::endl;
    dut->opcode = OP_LOAD;
    
    tick(dut, trace);
    check("LOAD: FETCH -> DECODE", DECODE, dut->state);
    
    tick(dut, trace);
    check("LOAD: DECODE -> EXECUTE", EXECUTE, dut->state);
    
    tick(dut, trace);
    check("LOAD: EXECUTE -> MEMORY", MEMORY, dut->state);
    
    tick(dut, trace);
    check("LOAD: MEMORY -> WRITEBACK", WRITEBACK, dut->state);
    
    tick(dut, trace);
    check("LOAD: WRITEBACK -> FETCH", FETCH, dut->state);
    
    // ========== Test STORE instruction ==========
    std::cout << "\n--- Testing STORE: FETCH->DECODE->EXECUTE->MEMORY->FETCH ---" << std::endl;
    dut->opcode = OP_STORE;
    
    tick(dut, trace);
    check("STORE: FETCH -> DECODE", DECODE, dut->state);
    
    tick(dut, trace);
    check("STORE: DECODE -> EXECUTE", EXECUTE, dut->state);
    
    tick(dut, trace);
    check("STORE: EXECUTE -> MEMORY", MEMORY, dut->state);
    
    tick(dut, trace);
    check("STORE: MEMORY -> FETCH", FETCH, dut->state);
    
    // ========== Test BRANCH instruction ==========
    std::cout << "\n--- Testing BRANCH: FETCH->DECODE->EXECUTE->FETCH ---" << std::endl;
    dut->opcode = OP_BRANCH;
    
    tick(dut, trace);
    check("BRANCH: FETCH -> DECODE", DECODE, dut->state);
    
    tick(dut, trace);
    check("BRANCH: DECODE -> EXECUTE", EXECUTE, dut->state);
    
    tick(dut, trace);
    check("BRANCH: EXECUTE -> FETCH", FETCH, dut->state);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
