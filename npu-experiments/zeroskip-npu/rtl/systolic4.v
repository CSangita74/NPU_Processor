// 4x4 systolic array: computes C = A x B for signed 8-bit matrices.
module systolic4 #(parameter SKIP = 1) (
  input  wire         clk, rst,
  input  wire [31:0]  a_left,   // one value per row
  input  wire [31:0]  b_top,    // one value per column
  input  wire [3:0]   va_left, vb_top,
  output wire [319:0] c_flat,   // 16 results, 20 bits each
  output wire [15:0]  mac_map, skip_map
);
  wire signed [7:0] a [0:3][0:4];
  wire signed [7:0] b [0:4][0:3];
  wire va [0:3][0:4];
  wire vb [0:4][0:3];

  genvar i, j;
  generate
    for (i = 0; i < 4; i = i + 1) begin : edges
      assign a[i][0]  = a_left[8*i +: 8];
      assign va[i][0] = va_left[i];
      assign b[0][i]  = b_top[8*i +: 8];
      assign vb[0][i] = vb_top[i];
    end
    for (i = 0; i < 4; i = i + 1) begin : row
      for (j = 0; j < 4; j = j + 1) begin : col
        pe #(.SKIP(SKIP)) u (
          .clk(clk), .rst(rst),
          .a_in(a[i][j]), .b_in(b[i][j]), .va_in(va[i][j]), .vb_in(vb[i][j]),
          .a_out(a[i][j+1]), .b_out(b[i+1][j]),
          .va_out(va[i][j+1]), .vb_out(vb[i+1][j]),
          .acc(c_flat[20*(4*i+j) +: 20]),
          .did_mac(mac_map[4*i+j]), .skipped(skip_map[4*i+j]));
      end
    end
  endgenerate
endmodule
