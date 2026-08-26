module test_carry4(
    input  logic [3:0] S, DI,
    input  logic CIN, CYINIT,
    output logic [3:0] O, CO
);
    CARRY4 u_carry4 (
        .S(S), .DI(DI), .CI(CIN), .CI_TOP(CYINIT),
        .O(O), .CO(CO)
    );
endmodule

(* blackbox *)
module CARRY4(
    input  logic [3:0] S, DI,
    input  logic CI, CI_TOP,
    output logic [3:0] O, CO
);
endmodule
