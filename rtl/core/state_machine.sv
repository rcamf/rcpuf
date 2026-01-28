import cpu_defs::*;

module state_machine(
    input clk,
    input rst_n,
	input mem_ready,
    input [6:0] opcode,
    output state_t state
);
    // State definitions
    state_t next_state;

    // State register
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= FETCH;
        end else begin
            state <= next_state;
        end
    end

    // Next state logic
    always_comb begin
        case (state)
			FETCH: begin 
			next_state = mem_ready ? DECODE : FETCH;
			end
            DECODE: next_state = EXECUTE;
            EXECUTE: begin
                case (opcode)
                    7'b0000011: next_state = MEMORY;    // LOAD
                    7'b0100011: next_state = MEMORY;    // STORE
                    7'b1100011: next_state = FETCH;     // BRANCH (no writeback)
                    default:    next_state = WRITEBACK; // R-type, I-type
                endcase
            end
            MEMORY: begin
				if (!mem_ready) begin
					next_state = MEMORY; // Wait for MEMORY to be ready
				end else begin
					case (opcode)
						7'b0000011: next_state = WRITEBACK; // LOAD needs writeback
						7'b0100011: next_state = FETCH;     // STORE done
						default:    next_state = FETCH;
					endcase
				end
            end
            WRITEBACK: next_state = FETCH;
            default: next_state = FETCH;
        endcase
    end
endmodule
