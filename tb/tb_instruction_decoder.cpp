#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vinstruction_decoder.h"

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
    
    Vinstruction_decoder* dut = new Vinstruction_decoder;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/instruction_decoder.vcd");
    
    std::cout << "===== Instruction Decoder Testbench =====" << std::endl;
    
    // ========== Test ADD x1, x2, x3 ==========
    // R-type: funct7=0000000, rs2=00011, rs1=00010, funct3=000, rd=00001, opcode=0110011
    std::cout << "\n--- Testing ADD x1, x2, x3 ---" << std::endl;
    dut->instruction = 0b00000000001100010000000010110011;
    dut->eval();
    trace->dump(sim_time++);
    
    check("opcode = 0110011", 0b0110011, dut->opcode);
    check("rd = 1", 1, dut->rd);
    check("funct3 = 000", 0b000, dut->funct3);
    check("rs1 = 2", 2, dut->rs1);
    check("rs2 = 3", 3, dut->rs2);
    check("funct7 = 0000000", 0b0000000, dut->funct7);
    
    // ========== Test SUB x5, x6, x7 ==========
    // R-type: funct7=0100000, rs2=00111, rs1=00110, funct3=000, rd=00101, opcode=0110011
    std::cout << "\n--- Testing SUB x5, x6, x7 ---" << std::endl;
    dut->instruction = 0b01000000011100110000001010110011;
    dut->eval();
    trace->dump(sim_time++);
    
    check("opcode = 0110011", 0b0110011, dut->opcode);
    check("rd = 5", 5, dut->rd);
    check("funct3 = 000", 0b000, dut->funct3);
    check("rs1 = 6", 6, dut->rs1);
    check("rs2 = 7", 7, dut->rs2);
    check("funct7 = 0100000", 0b0100000, dut->funct7);
    
    // ========== Test ADDI x10, x11, 100 ==========
    // I-type: imm=000001100100, rs1=01011, funct3=000, rd=01010, opcode=0010011
    std::cout << "\n--- Testing ADDI x10, x11, 100 ---" << std::endl;
    dut->instruction = 0b00000110010001011000010100010011;
    dut->eval();
    trace->dump(sim_time++);
    
    check("opcode = 0010011", 0b0010011, dut->opcode);
    check("rd = 10", 10, dut->rd);
    check("funct3 = 000", 0b000, dut->funct3);
    check("rs1 = 11", 11, dut->rs1);
    check("imm = 100 (positive)", 100, dut->imm);
    
    // ========== Test ADDI x1, x0, -1 ==========
    // I-type: imm=111111111111, rs1=00000, funct3=000, rd=00001, opcode=0010011
    std::cout << "\n--- Testing ADDI x1, x0, -1 ---" << std::endl;
    dut->instruction = 0b11111111111100000000000010010011;
    dut->eval();
    trace->dump(sim_time++);
    
    check("opcode = 0010011", 0b0010011, dut->opcode);
    check("rd = 1", 1, dut->rd);
    check("rs1 = 0", 0, dut->rs1);
    check("imm = -1 (sign extended)", 0xFFFFFFFF, dut->imm);
    
    // ========== Test ADDI x2, x0, -5 ==========
    // I-type: imm=111111111011 (-5), rs1=00000, funct3=000, rd=00010, opcode=0010011
    std::cout << "\n--- Testing ADDI x2, x0, -5 ---" << std::endl;
    dut->instruction = 0b11111111101100000000000100010011;
    dut->eval();
    trace->dump(sim_time++);
    
    check("opcode = 0010011", 0b0010011, dut->opcode);
    check("rd = 2", 2, dut->rd);
    check("imm = -5 (sign extended)", 0xFFFFFFFB, dut->imm);
    
    // ========== Test AND x8, x9, x10 ==========
    // R-type: funct7=0000000, rs2=01010, rs1=01001, funct3=111, rd=01000, opcode=0110011
    std::cout << "\n--- Testing AND x8, x9, x10 ---" << std::endl;
    dut->instruction = 0b00000000101001001111010000110011;
    dut->eval();
    trace->dump(sim_time++);
    
    check("opcode = 0110011", 0b0110011, dut->opcode);
    check("rd = 8", 8, dut->rd);
    check("funct3 = 111 (AND)", 0b111, dut->funct3);
    check("rs1 = 9", 9, dut->rs1);
    check("rs2 = 10", 10, dut->rs2);
    
    // ========== Test OR x12, x13, x14 ==========
    // R-type: funct7=0000000, rs2=01110, rs1=01101, funct3=110, rd=01100, opcode=0110011
    std::cout << "\n--- Testing OR x12, x13, x14 ---" << std::endl;
    dut->instruction = 0b00000000111001101110011000110011;
    dut->eval();
    trace->dump(sim_time++);
    
    check("opcode = 0110011", 0b0110011, dut->opcode);
    check("rd = 12", 12, dut->rd);
    check("funct3 = 110 (OR)", 0b110, dut->funct3);
    check("rs1 = 13", 13, dut->rs1);
    check("rs2 = 14", 14, dut->rs2);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
