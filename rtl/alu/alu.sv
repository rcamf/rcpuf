module alu(
	input [31:0] a,
	input [31:0] b,
	input [3:0] alu_op,
	output logic [31:0] out
	);
	wire [31:0] add_out;
	wire [31:0] sub_out;
	wire [31:0] and_out;
	wire [31:0] or_out;
	wire [31:0] xor_out;

	add_instr add(
		.a(a),
		.b(b),
		.out(add_out)
		);
	sub_instr sub(
		.a(a),
		.b(b),
		.out(sub_out)
		);
	and_instr _and(
		.a(a),
		.b(b),
		.out(and_out)
		);
	or_instr _or(
		.a(a),
		.b(b),
		.out(or_out)
		);
	xor_instr _xor(
		.a(a),
		.b(b),
		.out(xor_out)
		);
	
	always_comb begin : alu_case
		case (alu_op)
			4'b0000: out = add_out; // ADD
			4'b0001: out = sub_out; // SUB
			4'b0010: out = and_out; // AND
			4'b0011: out = or_out;  // OR
			4'b0100: out = xor_out; // XOR
			default: out = 32'b0;    // NOP
		endcase
	end
endmodule
