module test_srlc32e(
    input  logic D, CE, CLK,
    input  logic [4:0] A,
    output logic Q, Q31
);
    SRLC32E u_srl (
        .D(D), .CE(CE), .CLK(CLK), .A(A),
        .Q(Q), .Q31(Q31)
    );
endmodule

(* blackbox *)
module SRLC32E(
    input  logic D, CE, CLK,
    input  logic [4:0] A,
    output logic Q, Q31
);
endmodule
