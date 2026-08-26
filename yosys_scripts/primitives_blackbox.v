// Blackbox declarations for Takneek Zenith PS primitives.
// These stubs have no internal logic — Yosys treats instances as
// opaque, indivisible cells and will not flatten/techmap/abc them.
// Port lists match the PS's simplified control scheme, not real
// Xilinx OPMODE/INMODE (a deliberate simplification the PS itself permits).

(* blackbox *)
module CARRY4(
    input  [3:0] S, DI,
    input  CI, CI_TOP,
    output [3:0] O, CO
);
endmodule

(* blackbox *)
module SRLC32E(
    input  D, CE, CLK,
    input  [4:0] A,
    output Q, Q31
);
endmodule

(* blackbox *)
module DSP48E2(
    input  signed [26:0] A, D,
    input  signed [17:0] B,
    input  signed [47:0] C,
    input  [1:0] OPSTATE,
    input  USE_PREADDER,
    output signed [47:0] P
);
endmodule
