#include <stdlib.h>
#include <iostream>
#include <verilated.h>
#include <verilated_vcd_c.h>
#include "Vpipeline_regs.h"

vluint64_t sim_time = 0;
int tests_passed = 0;
int tests_failed = 0;

void tick(Vpipeline_regs* dut, VerilatedVcdC* trace) {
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
    
    Vpipeline_regs* dut = new Vpipeline_regs;
    
    Verilated::traceEverOn(true);
    VerilatedVcdC* trace = new VerilatedVcdC;
    dut->trace(trace, 5);
    trace->open("waves/pipeline_regs.vcd");
    
    std::cout << "===== Pipeline Registers Testbench =====" << std::endl;
    
    // Initialize - all writes disabled
    dut->clk = 0;
    dut->rst_n = 1;
    dut->ir_write = 0;
    dut->a_write = 0;
    dut->b_write = 0;
    dut->alu_out_write = 0;
    dut->mdr_write = 0;
    dut->ps_write = 0;
    dut->ir_in = 0;
    dut->a_in = 0;
    dut->b_in = 0;
    dut->alu_out_in = 0;
    dut->mdr_in = 0;
    dut->ps_in = 0;
    dut->eval();
    
    // Reset
    std::cout << "\n--- Testing Reset ---" << std::endl;
    dut->rst_n = 0;
    tick(dut, trace);
    dut->rst_n = 1;
    
    check("IR after reset", 0, dut->ir_out);
    check("A after reset", 0, dut->a_out);
    check("B after reset", 0, dut->b_out);
    check("ALUOut after reset", 0, dut->alu_out_out);
    check("MDR after reset", 0, dut->mdr_out);
    check("PC_save after reset", 0, dut->ps_out);
    
    // ========== Test IR register ==========
    std::cout << "\n--- Testing IR Register ---" << std::endl;
    dut->ir_in = 0x00500093;  // ADDI x1, x0, 5
    dut->ir_write = 1;
    tick(dut, trace);
    dut->ir_write = 0;
    check("IR captures instruction", 0x00500093, dut->ir_out);
    
    // Test IR holds value when write disabled
    dut->ir_in = 0xDEADBEEF;
    tick(dut, trace);
    check("IR holds when disabled", 0x00500093, dut->ir_out);
    
    // ========== Test A register ==========
    std::cout << "\n--- Testing A Register ---" << std::endl;
    dut->a_in = 0x12345678;
    dut->a_write = 1;
    tick(dut, trace);
    dut->a_write = 0;
    check("A captures value", 0x12345678, dut->a_out);
    
    // ========== Test B register ==========
    std::cout << "\n--- Testing B Register ---" << std::endl;
    dut->b_in = 0x87654321;
    dut->b_write = 1;
    tick(dut, trace);
    dut->b_write = 0;
    check("B captures value", 0x87654321, dut->b_out);
    
    // ========== Test ALUOut register ==========
    std::cout << "\n--- Testing ALUOut Register ---" << std::endl;
    dut->alu_out_in = 0x99999999;
    dut->alu_out_write = 1;
    tick(dut, trace);
    dut->alu_out_write = 0;
    check("ALUOut captures value", 0x99999999, dut->alu_out_out);
    
    // ========== Test MDR register ==========
    std::cout << "\n--- Testing MDR Register ---" << std::endl;
    dut->mdr_in = 0xAAAABBBB;
    dut->mdr_write = 1;
    tick(dut, trace);
    dut->mdr_write = 0;
    check("MDR captures value", 0xAAAABBBB, dut->mdr_out);
    
    // ========== Test PC_save register ==========
    std::cout << "\n--- Testing PC_save Register ---" << std::endl;
    dut->ps_in = 0x00000100;
    dut->ps_write = 1;
    tick(dut, trace);
    dut->ps_write = 0;
    check("PC_save captures value", 0x00000100, dut->ps_out);
    
    // ========== Test multiple writes same cycle ==========
    std::cout << "\n--- Testing Multiple Writes ---" << std::endl;
    dut->a_in = 0x11111111;
    dut->b_in = 0x22222222;
    dut->a_write = 1;
    dut->b_write = 1;
    tick(dut, trace);
    dut->a_write = 0;
    dut->b_write = 0;
    check("A and B both capture", 0x11111111, dut->a_out);
    check("B captured too", 0x22222222, dut->b_out);
    
    // ========== Summary ==========
    std::cout << "\n===== Results =====" << std::endl;
    std::cout << "Passed: " << tests_passed << std::endl;
    std::cout << "Failed: " << tests_failed << std::endl;
    
    trace->close();
    delete trace;
    delete dut;
    
    return tests_failed > 0 ? 1 : 0;
}
