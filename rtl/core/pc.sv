module pc(
	input clk,
	input rst_n,
	input load,
  input en,
	input [31:0] addr,
	output logic [31:0] pc_out
	);
	always_ff @(posedge clk or negedge rst_n) begin : pc_logic
		if (!rst_n) begin
			pc_out <= 32'b0;
		end else if (en) begin
      if (load) begin
			  pc_out <= addr;
		  end else begin
			  pc_out <= pc_out + 4;
		  end
    end
	end
endmodule

