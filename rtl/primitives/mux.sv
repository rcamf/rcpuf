module mux(
	input [31:0] data [32],
	input [4:0] sel,
	output [31:0] out
	);
	assign out = data[sel];
endmodule
