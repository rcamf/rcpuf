#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vcu.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

// States - match enum values
const int FETCH     = 0;
const int DECODE    = 1;
const int EXECUTE   = 2;
const int MEMORY    = 3;
const int WRITEBACK = 4;

// Opcodes
const int OP_RTYPE  = 0b0110011;
const int OP_ITYPE  = 0b0010011;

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
    Verilated::commandArgs(argc, argv);
    
    Vcu* dut = new Vcu;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/cu.vcd");
    
    std::cout << "===== Multi-Cycle Control Unit Testbench =====" << std::endl;
    
    // Initialize
    dut->opcode = 0;
    dut->funct3 = 0;
    dut->funct7 = 0;
    
    // ========== Test FETCH state ==========
    std::cout << "\n--- Testing FETCH State ---" << std::endl;
    dut->state = FETCH;
    dut->eval();
    trace->dump(sim_time++);
    
    check("FETCH: ir_write = 1", 1, dut->ir_write);
    check("FETCH: ps_write = 1", 1, dut->ps_write);
    check("FETCH: pc_write = 1", 1, dut->pc_write);
    check("FETCH: pc_load = 0", 0, dut->pc_load);
    check("FETCH: a_write = 0", 0, dut->a_write);
    check("FETCH: b_write = 0", 0, dut->b_write);
    check("FETCH: reg_write = 0", 0, dut->reg_write);
    
    // ========== Test DECODE state ==========
    std::cout << "\n--- Testing DECODE State ---" << std::endl;
    dut->state = DECODE;
    dut->eval();
    trace->dump(sim_time++);
    
    check("DECODE: a_write = 1", 1, dut->a_write);
    check("DECODE: b_write = 1", 1, dut->b_write);
    check("DECODE: ir_write = 0", 0, dut->ir_write);
    check("DECODE: reg_write = 0", 0, dut->reg_write);
    
    // ========== Test EXECUTE state - R-type ADD ==========
    std::cout << "\n--- Testing EXECUTE State (R-type ADD) ---" << std::endl;
    dut->state = EXECUTE;
    dut->opcode = OP_RTYPE;
    dut->funct3 = 0b000;
    dut->funct7 = 0b0000000;
    dut->eval();
    trace->dump(sim_time++);
    
    check("EXECUTE ADD: alu_out_write = 1", 1, dut->alu_out_write);
    check("EXECUTE ADD: alu_src = 0", 0, dut->alu_src);
    check("EXECUTE ADD: alu_op = 0000", 0b0000, dut->alu_op);
    check("EXECUTE ADD: reg_write = 0", 0, dut->reg_write);
    
    // ========== Test EXECUTE state - R-type SUB ==========
    std::cout << "\n--- Testing EXECUTE State (R-type SUB) ---" << std::endl;
    dut->funct7 = 0b0100000;
    dut->eval();
    trace->dump(sim_time++);
    
    check("EXECUTE SUB: alu_op = 0001", 0b0001, dut->alu_op);
    
    // ========== Test EXECUTE state - R-type AND ==========
    std::cout << "\n--- Testing EXECUTE State (R-type AND) ---" << std::endl;
    dut->funct3 = 0b111;
    dut->funct7 = 0b0000000;
    dut->eval();
    trace->dump(sim_time++);
    
    check("EXECUTE AND: alu_op = 0010", 0b0010, dut->alu_op);
    
    // ========== Test EXECUTE state - R-type OR ==========
    std::cout << "\n--- Testing EXECUTE State (R-type OR) ---" << std::endl;
    dut->funct3 = 0b110;
    dut->eval();
    trace->dump(sim_time++);
    
    check("EXECUTE OR: alu_op = 0011", 0b0011, dut->alu_op);
    
    // ========== Test EXECUTE state - R-type XOR ==========
    std::cout << "\n--- Testing EXECUTE State (R-type XOR) ---" << std::endl;
    dut->funct3 = 0b100;
    dut->eval();
    trace->dump(sim_time++);
    
    check("EXECUTE XOR: alu_op = 0100", 0b0100, dut->alu_op);
    
    // ========== Test EXECUTE state - I-type ADDI ==========
    std::cout << "\n--- Testing EXECUTE State (I-type ADDI) ---" << std::endl;
    dut->opcode = OP_ITYPE;
    dut->funct3 = 0b000;
    dut->eval();
    trace->dump(sim_time++);
    
    check("EXECUTE ADDI: alu_out_write = 1", 1, dut->alu_out_write);
    check("EXECUTE ADDI: alu_src = 1", 1, dut->alu_src);
    check("EXECUTE ADDI: alu_op = 0000", 0b0000, dut->alu_op);
    
    // ========== Test MEMORY state ==========
    std::cout << "\n--- Testing MEMORY State ---" << std::endl;
    dut->state = MEMORY;
    dut->eval();
    trace->dump(sim_time++);
    
    check("MEMORY: reg_write = 0", 0, dut->reg_write);
    check("MEMORY: alu_out_write = 0", 0, dut->alu_out_write);
    
    // ========== Test WRITEBACK state ==========
    std::cout << "\n--- Testing WRITEBACK State ---" << std::endl;
    dut->state = WRITEBACK;
    dut->eval();
    trace->dump(sim_time++);
    
    check("WRITEBACK: reg_write = 1", 1, dut->reg_write);
    check("WRITEBACK: ir_write = 0", 0, dut->ir_write);
    check("WRITEBACK: pc_write = 0", 0, dut->pc_write);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
