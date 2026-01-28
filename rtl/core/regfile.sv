module regfile(
	input [31:0] data,
	input [4:0] rs1,
	input [4:0] rs2,
	input [4:0] rd,
	input clk,
	input en,
	input rst_n,
	output [31:0] out1,
	output [31:0] out2
	);
	wire [31:0] decoder_out;
	wire [31:0] mux_input [32];

	decoder decoder(
		.in(rd),
		.out(decoder_out)
		);
	
	reg32 x0(
		.d(data),
		.clk(clk),
		.rst_n(rst_n),
		.en(0),
		.q(mux_input[0])
		);
	
	genvar i;
	generate
		for (i = 1; i < 32; i = i + 1) begin : gen_regs
			reg32 reg_inst(
				.d(data),
				.clk(clk),
				.rst_n(rst_n),
				.en(en & decoder_out[i]),
				.q(mux_input[i])
				);
		end
	endgenerate

	mux mux1(
		.data(mux_input),
		.sel(rs1),
		.out(out1)
	);
	mux mux2(
		.data(mux_input),
		.sel(rs2),
		.out(out2));
endmodule
