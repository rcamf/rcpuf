module icache(
  input [31:0] addr,
  input clk,
  input rst_n,
  output [31:0] data,
  output logic mem_ready
  );
  logic [31:0] cache [256];

  initial begin
    $readmemh("program.hex", cache);
  end

  logic [2:0] counter;
  logic [31:0] saved_addr;
  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
        counter <= 0;
        saved_addr <= 0;
    end else if (addr != saved_addr) begin
        // New address - start random delay
        counter <= $urandom_range(1, 4);
        saved_addr <= addr;
    end else if (counter > 0) begin
        counter <= counter - 1;
    end
  end

  assign mem_ready = (counter == 0) && (addr == saved_addr);
  assign data = cache[saved_addr[9:2]];
endmodule
