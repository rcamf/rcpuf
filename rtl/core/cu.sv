import cpu_defs::*;

module cu(
  input [6:0] opcode,
  input [2:0] funct3,
  input [6:0] funct7,
  input state_t state,
  input mem_ready,
  output logic [3:0] alu_op,
  output logic ps_write,
  output logic reg_write,
  output logic alu_src,
  output logic ir_write,
  output logic a_write,
  output logic b_write,
  output logic alu_out_write,
  output logic mdr_write,
  output logic pc_write,
  output logic pc_load,
  output logic mem_read,
  output logic mem_write
  );
  always_comb begin : cu_case
    ir_write = 0;
    alu_src = 0;
    a_write = 0;
    b_write = 0;
    alu_out_write = 0;
    mdr_write = 0;
    pc_write = 0;
    ps_write = 0;
    pc_load = 0;
    mem_read = 0;
    mem_write = 0;
    reg_write = 0;
    alu_src = 0;
    alu_op = 4'b0000;
    case (state)
      FETCH: begin
        pc_load = 0;
        ps_write = mem_ready;
        pc_write = mem_ready;
        ir_write = mem_ready;
      end
      DECODE: begin
        a_write = 1;
        b_write = 1;
             end
      EXECUTE: begin
        alu_out_write = 1;
        case (opcode)
          7'b0110011: begin
            alu_src = 0;
            case (funct3)
              3'b000: begin
                case (funct7)
                  7'b0000000: alu_op = 4'b0000;
                  7'b0100000: alu_op = 4'b0001;
                  default: reg_write = 0;
                endcase
              end
              3'b100: alu_op = 4'b0100;
              3'b110: alu_op = 4'b0011;
              3'b111: alu_op = 4'b0010;
              default: reg_write = 0;
            endcase
          end
          7'b0010011: begin
            alu_src = 1;
            alu_op = 4'b0000;
          end
          default: reg_write = 0;
        endcase
      end
      MEMORY: begin
      end
      WRITEBACK: begin
        reg_write = 1;
      end

      default: reg_write = 0;
    endcase
  end
endmodule

