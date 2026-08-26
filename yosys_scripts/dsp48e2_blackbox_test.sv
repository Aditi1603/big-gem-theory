module test_dsp48e2(
    input  logic signed [26:0] A, D,
    input  logic signed [17:0] B,
    input  logic signed [47:0] C,
    input  logic [1:0] opstate,
    input  logic use_preadder,
    output logic signed [47:0] P
);
    DSP48E2 u_dsp (
        .A(A), .B(B), .C(C), .D(D),
        .OPSTATE(opstate), .USE_PREADDER(use_preadder),
        .P(P)
    );
endmodule

(* blackbox *)
module DSP48E2(
    input  logic signed [26:0] A, D,
    input  logic signed [17:0] B,
    input  logic signed [47:0] C,
    input  logic [1:0] OPSTATE,
    input  logic USE_PREADDER,
    output logic signed [47:0] P
);
endmodule
