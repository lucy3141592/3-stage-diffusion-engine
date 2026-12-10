// Archivo: tb_motor_3etapas.v
// Ejecutar con Icarus Verilog: iverilog -o sim motor_3etapas.v tb_motor_3etapas.v && vvp sim
`timescale 1ns/1ps
module tb_motor_3etapas;
    reg clk = 0;
    reg rst_n = 0;
    reg retro_loop = 0;
    reg [31:0] data_in = 32'h00000001;
    wire [31:0] data_out;

    motor_3etapas #(.WIDTH(32)) dut (
        .clk(clk),
        .rst_n(rst_n),
        .retro_loop(retro_loop),
        .data_in(data_in),
        .data_out(data_out)
    );

    always #5 clk = ~clk;

    integer i;
    initial begin
        #12 rst_n = 1;
        #10 retro_loop = 1;
        for (i = 0; i < 15; i = i + 1) begin
            @(posedge clk);
        end
        #1;
        if (data_out === 32'haf4534d9)
            $display("[OK] VERILOG HARDWARE TEST VECTOR MATCH: 0x%08h", data_out);
        else begin
            $display("[FAIL] Expected 0xaf4534d9, got 0x%08h", data_out);
            $finish(1);
        end
        $finish;
    end
endmodule
