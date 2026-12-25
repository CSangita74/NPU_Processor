// One processing element: multiply, accumulate, pass data to neighbours.
module pe #(parameter SKIP = 1) (
  input  wire               clk, rst,
  input  wire signed [7:0]  a_in, b_in,
  input  wire               va_in, vb_in,
  output reg  signed [7:0]  a_out, b_out,
  output reg                va_out, vb_out,
  output reg  signed [19:0] acc,
  output wire               did_mac, skipped
);
  wire valid = va_in & vb_in;
  wire zero  = (a_in == 8'sd0) | (b_in == 8'sd0);
  wire en    = valid & ~(SKIP[0] & zero);

  // Operand isolation: hold multiplier inputs at 0 when the result is not needed
  wire signed [7:0]  ma = en ? a_in : 8'sd0;
  wire signed [7:0]  mb = en ? b_in : 8'sd0;
  wire signed [15:0] p  = ma * mb;

  assign did_mac = en;
  assign skipped = valid & ~en;

  always @(posedge clk) begin
    if (rst) begin
      a_out <= 0; b_out <= 0; va_out <= 0; vb_out <= 0; acc <= 0;
    end else begin
      a_out <= a_in;  b_out <= b_in;
      va_out <= va_in; vb_out <= vb_in;
      if (en) acc <= acc + {{4{p[15]}}, p};
    end
  end
endmodule
