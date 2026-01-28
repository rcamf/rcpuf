module decoder(
	input [4:0] in,
	output [31:0] out
	);
	genvar i;
	for (i = 0; i < 32; i = i + 1) begin : gen_decoder
		assign out[i] = i == in;
	end
endmodule
