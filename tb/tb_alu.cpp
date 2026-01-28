#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Valu.h"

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
    
    Valu* dut = new Valu;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/alu.vcd");
    
    std::cout << "===== ALU Testbench =====" << std::endl;
    
    // ========== ADD (alu_op = 0000) ==========
    std::cout << "\n--- Testing ADD ---" << std::endl;
    
    dut->alu_op = 0b0000;
    
    dut->a = 5;
    dut->b = 3;
    dut->eval();
    trace->dump(sim_time++);
    check("5 + 3 = 8", 8, dut->out);
    
    dut->a = 0xFFFFFFFF;
    dut->b = 1;
    dut->eval();
    trace->dump(sim_time++);
    check("0xFFFFFFFF + 1 = 0 (overflow)", 0, dut->out);
    
    dut->a = 100;
    dut->b = 200;
    dut->eval();
    trace->dump(sim_time++);
    check("100 + 200 = 300", 300, dut->out);
    
    // ========== SUB (alu_op = 0001) ==========
    std::cout << "\n--- Testing SUB ---" << std::endl;
    
    dut->alu_op = 0b0001;
    
    dut->a = 10;
    dut->b = 3;
    dut->eval();
    trace->dump(sim_time++);
    check("10 - 3 = 7", 7, dut->out);
    
    dut->a = 0;
    dut->b = 1;
    dut->eval();
    trace->dump(sim_time++);
    check("0 - 1 = 0xFFFFFFFF", 0xFFFFFFFF, dut->out);
    
    dut->a = 500;
    dut->b = 500;
    dut->eval();
    trace->dump(sim_time++);
    check("500 - 500 = 0", 0, dut->out);
    
    // ========== AND (alu_op = 0010) ==========
    std::cout << "\n--- Testing AND ---" << std::endl;
    
    dut->alu_op = 0b0010;
    
    dut->a = 0xFF00FF00;
    dut->b = 0x0F0F0F0F;
    dut->eval();
    trace->dump(sim_time++);
    check("0xFF00FF00 & 0x0F0F0F0F = 0x0F000F00", 0x0F000F00, dut->out);
    
    dut->a = 0xFFFFFFFF;
    dut->b = 0x12345678;
    dut->eval();
    trace->dump(sim_time++);
    check("0xFFFFFFFF & 0x12345678 = 0x12345678", 0x12345678, dut->out);
    
    dut->a = 0xAAAAAAAA;
    dut->b = 0x55555555;
    dut->eval();
    trace->dump(sim_time++);
    check("0xAAAAAAAA & 0x55555555 = 0", 0, dut->out);
    
    // ========== OR (alu_op = 0011) ==========
    std::cout << "\n--- Testing OR ---" << std::endl;
    
    dut->alu_op = 0b0011;
    
    dut->a = 0xFF00FF00;
    dut->b = 0x00FF00FF;
    dut->eval();
    trace->dump(sim_time++);
    check("0xFF00FF00 | 0x00FF00FF = 0xFFFFFFFF", 0xFFFFFFFF, dut->out);
    
    dut->a = 0x00000000;
    dut->b = 0x12345678;
    dut->eval();
    trace->dump(sim_time++);
    check("0x00000000 | 0x12345678 = 0x12345678", 0x12345678, dut->out);
    
    dut->a = 0xAAAAAAAA;
    dut->b = 0x55555555;
    dut->eval();
    trace->dump(sim_time++);
    check("0xAAAAAAAA | 0x55555555 = 0xFFFFFFFF", 0xFFFFFFFF, dut->out);
    
    // ========== XOR (alu_op = 0100) ==========
    std::cout << "\n--- Testing XOR ---" << std::endl;
    
    dut->alu_op = 0b0100;
    
    dut->a = 0xFF00FF00;
    dut->b = 0x0F0F0F0F;
    dut->eval();
    trace->dump(sim_time++);
    check("0xFF00FF00 ^ 0x0F0F0F0F = 0xF00FF00F", 0xF00FF00F, dut->out);
    
    dut->a = 0xFFFFFFFF;
    dut->b = 0xFFFFFFFF;
    dut->eval();
    trace->dump(sim_time++);
    check("0xFFFFFFFF ^ 0xFFFFFFFF = 0", 0, dut->out);
    
    dut->a = 0xAAAAAAAA;
    dut->b = 0x55555555;
    dut->eval();
    trace->dump(sim_time++);
    check("0xAAAAAAAA ^ 0x55555555 = 0xFFFFFFFF", 0xFFFFFFFF, dut->out);
    
    // ========== Default (unknown alu_op) ==========
    std::cout << "\n--- Testing Default ---" << std::endl;
    
    dut->alu_op = 0b1111;
    dut->a = 0x12345678;
    dut->b = 0x9ABCDEF0;
    dut->eval();
    trace->dump(sim_time++);
    check("Unknown op returns 0", 0, dut->out);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
