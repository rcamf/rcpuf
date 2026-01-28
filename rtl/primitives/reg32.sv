module reg32(
	input [31:0] d,
	input clk,
	input rst_n,
	input en,
	output [31:0] q
	);
	genvar i;
	generate
		for (i = 0; i < 32; i = i + 1) begin : gen_bits
			dff dff_inst (
				.clk(clk),
				.rst_n(rst_n),
				.en(en),
				.d(d[i]),
				.q(q[i])
				);
		end
	endgenerate
endmodule
