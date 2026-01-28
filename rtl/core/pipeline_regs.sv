module pipeline_regs(
    input clk,
    input rst_n,
    input ir_write,
    input [31:0] ir_in,
    output [31:0] ir_out,
    input a_write,
    input [31:0] a_in,
    output [31:0] a_out,
    input b_write,
    input [31:0] b_in,
    output [31:0] b_out,
    input alu_out_write,
    input [31:0] alu_out_in,
    output [31:0] alu_out_out,
    input mdr_write,
    input [31:0] mdr_in,
    output [31:0] mdr_out,
	input ps_write,
	input [31:0] ps_in,
	output [31:0] ps_out
	);

    reg32 ir_reg (
        .clk(clk),
        .rst_n(rst_n),
        .en(ir_write),
        .d(ir_in),
        .q(ir_out)
    );

	reg32 pc_save (
		.clk(clk),
		.rst_n(rst_n),
		.en(ps_write),
		.d(ps_in),
		.q(ps_out)
		);

    reg32 a_reg (
        .clk(clk),
        .rst_n(rst_n),
        .en(a_write),
        .d(a_in),
        .q(a_out)
    );

    reg32 b_reg (
        .clk(clk),
        .rst_n(rst_n),
        .en(b_write),
        .d(b_in),
        .q(b_out)
    );

    reg32 alu_out_reg (
        .clk(clk),
        .rst_n(rst_n),
        .en(alu_out_write),
        .d(alu_out_in),
        .q(alu_out_out)
    );

    reg32 mdr_reg (
        .clk(clk),
        .rst_n(rst_n),
        .en(mdr_write),
        .d(mdr_in),
        .q(mdr_out)
    );
endmodule
