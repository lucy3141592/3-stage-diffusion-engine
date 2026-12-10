// Archivo: motor_3etapas.v
// Autor: LuCy (Dominio Publico CC0 - Sin Garantias / Sin Soporte)
module motor_3etapas #(
    parameter WIDTH = 32,
    parameter S     = WIDTH / 32
)(
    input  wire             clk,
    input  wire             rst_n,
    input  wire             retro_loop,
    input  wire [WIDTH-1:0] data_in,
    output reg  [WIDTH-1:0] data_out
);
    localparam [WIDTH-1:0] K1 = {S{32'hed5ad4bb}};
    localparam [WIDTH-1:0] K2 = {S{32'hac4c1b51}};
    localparam [WIDTH-1:0] K3 = {S{32'h31848bab}};

    wire [WIDTH-1:0] entrada_mux = retro_loop ? data_out : data_in;
    wire [WIDTH-1:0] x0 = entrada_mux ^ (entrada_mux >> (17 * S));

    wire [WIDTH-1:0] m1 = x0 * K1;
    wire [WIDTH-1:0] x1 = m1 ^ (m1 >> (11 * S));

    wire [WIDTH-1:0] m2 = x1 * K2;
    wire [WIDTH-1:0] x2 = m2 ^ (m2 >> (15 * S));

    wire [WIDTH-1:0] m3 = x2 * K3;
    wire [WIDTH-1:0] x3 = m3 ^ (m3 >> (14 * S));

    always @(posedge clk or negedge rst_n) begin
        if (!rst_n)
            data_out <= {WIDTH{1'b0}};
        else
            data_out <= x3;
    end
endmodule
