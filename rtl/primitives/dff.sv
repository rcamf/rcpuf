module dff(
	input d,
	input clk,
	input rst_n,
	input en,
	output logic q
	);
	always_ff @(posedge clk or negedge rst_n) begin 
		if (!rst_n) begin
			q <= 0;
		end 
		else if (en) begin
			q <= d;
		end
	end
endmodule

