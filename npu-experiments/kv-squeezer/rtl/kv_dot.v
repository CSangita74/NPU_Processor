// Dot product of 16 query values with 16 KV-cache values (one group per cycle).

// Design A: baseline, cache stored as 8-bit
module kv_dot8 (
  input  wire                clk,
  input  wire [127:0]        q,      // 16 x signed 8-bit
  input  wire [127:0]        kv,     // 16 x signed 8-bit
  output reg  signed [19:0]  out
);
  integer i;
  reg signed [19:0] sum;
  always @* begin
    sum = 0;
    for (i = 0; i < 16; i = i + 1)
      sum = sum + $signed(q[8*i +: 8]) * $signed(kv[8*i +: 8]);
  end
  always @(posedge clk) out <= sum;
endmodule

// Design B: 4-bit cache, expand every value to 8-bit, then multiply
module kv_dot4_expand (
  input  wire                clk,
  input  wire [127:0]        q,
  input  wire [63:0]         m,      // 16 x signed 4-bit
  input  wire [2:0]          s,      // shared shift, 0..4
  output reg  signed [19:0]  out
);
  integer i;
  reg signed [7:0]  x;
  reg signed [19:0] sum;
  always @* begin
    sum = 0;
    for (i = 0; i < 16; i = i + 1) begin
      x   = $signed(m[4*i +: 4]);
      x   = x <<< s;
      sum = sum + $signed(q[8*i +: 8]) * x;
    end
  end
  always @(posedge clk) out <= sum;
endmodule

// Design C: PPA version. Multiply small (8x4), add, then shift ONCE.
module kv_dot4_shift (
  input  wire                clk,
  input  wire [127:0]        q,
  input  wire [63:0]         m,
  input  wire [2:0]          s,
  output reg  signed [19:0]  out
);
  integer i;
  reg signed [19:0] sum;
  always @* begin
    sum = 0;
    for (i = 0; i < 16; i = i + 1)
      sum = sum + $signed(q[8*i +: 8]) * $signed(m[4*i +: 4]);
  end
  always @(posedge clk) out <= sum <<< s;
endmodule

module kv_top (
  input  wire         clk,
  input  wire [127:0] q, kv,
  input  wire [63:0]  m,
  input  wire [2:0]   s,
  output wire [19:0]  out_a, out_b, out_c
);
  kv_dot8        a (.clk(clk), .q(q), .kv(kv), .out(out_a));
  kv_dot4_expand b (.clk(clk), .q(q), .m(m), .s(s), .out(out_b));
  kv_dot4_shift  c (.clk(clk), .q(q), .m(m), .s(s), .out(out_c));
endmodule
