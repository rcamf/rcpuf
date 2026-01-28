import cpu_defs::*;

module cpu(
  input clk,
  input rst_n,
  output [31:0] pc_out,
  output [31:0] instruction,
  output [31:0] data
  );
  wire [31:0] pc_val;
  wire [6:0] opcode;
  wire [4:0] rd;
  wire [2:0] funct3;
  wire [4:0] rs1;
  wire [4:0] rs2;
  wire [6:0] funct7;
  wire [31:0] imm;
  wire [31:0] instruction_val;
  wire [3:0] alu_op;
  wire alu_src;
  wire reg_write;
  wire mem_ready;
  wire [31:0] reg_out1;
  wire [31:0] a_out;
  wire [31:0] reg_out2;
  wire [31:0] b_out;
  wire [31:0] alu_result;
  wire [31:0] alu_out;
  wire [31:0] ir_out;
  state_t state;
  wire ir_write;
  wire a_write;
  wire b_write;
  wire alu_out_write;
  wire mdr_write;
  wire ps_write;
  wire mem_read;
  wire mem_write;
  wire pc_write;
  wire pc_load;

  assign data = alu_result;
  assign pc_out = pc_val;
  assign instruction = instruction_val;

  pc pc(
    .clk(clk),
    .rst_n(rst_n),
    .en(pc_write),
    .load(pc_load),
    .addr(32'b0),
    .pc_out(pc_val)
    );



  icache icache(
    .addr(pc_val),
    .clk(clk),
    .rst_n(rst_n),
    .mem_ready(mem_ready),
    .data(instruction_val)
    );

  state_machine state_machine(
      .clk(clk),
      .rst_n(rst_n),
      .mem_ready(mem_ready),
      .opcode(opcode),
      .state(state)
    );

  pipeline_regs pipeline_regs(
    .clk(clk),
    .rst_n(rst_n),
    .ir_write(ir_write),
    .ir_in(instruction_val),
    .ir_out(ir_out),
    .a_write(a_write),
    .a_in(reg_out1),
    .a_out(a_out),
    .b_write(b_write),
    .b_in(reg_out2),
    .b_out(b_out),
    .alu_out_write(alu_out_write),
    .alu_out_in(alu_result),
    .alu_out_out(alu_out),
    .mdr_write(mdr_write),
    .mdr_in(32'b0),
    .mdr_out(),
    .ps_write(ps_write),
    .ps_in(pc_val),
    .ps_out()
    );

  instruction_decoder instruction_decoder(
    .instruction(ir_out),
    .opcode(opcode),
    .rd(rd),
    .funct3(funct3),
    .rs1(rs1),
    .rs2(rs2),
    .funct7(funct7),
    .imm(imm)
    );

  cu cu(
    .opcode(opcode),
    .funct3(funct3),
    .funct7(funct7),
    .alu_op(alu_op),
    .mem_ready(mem_ready),
    .reg_write(reg_write),
    .alu_src(alu_src),
    .state(state),
    .ir_write(ir_write),
    .a_write(a_write),
    .b_write(b_write),
    .alu_out_write(alu_out_write),
    .mdr_write(mdr_write),
    .pc_write(pc_write),
    .pc_load(pc_load),
    .mem_read(mem_read),
    .mem_write(mem_write),
    .ps_write(ps_write)
    );

  regfile regfile(
    .data(alu_out),
    .rs1(rs1),
    .rs2(rs2),
    .rd(rd),
    .clk(clk),
    .en(reg_write),
    .rst_n(rst_n),
    .out1(reg_out1),
    .out2(reg_out2)
    );

  alu alu(
    .a(a_out),
    .b(alu_src ? imm : b_out),
    .alu_op(alu_op),
    .out(alu_result)
    );
endmodule

