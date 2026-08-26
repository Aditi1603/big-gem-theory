module mixed_test(
    input  logic clk,
    input  logic [3:0] s, di,
    input  logic cin,
    input  logic srl_d, srl_ce,
    input  logic [4:0] srl_addr,
    input  logic signed [26:0] dsp_a, dsp_d,
    input  logic signed [17:0] dsp_b,
    input  logic signed [47:0] dsp_c,
    input  logic [1:0] dsp_op,
    output logic [3:0] carry_out,
    output logic srl_q, srl_q31,
    output logic signed [47:0] dsp_p,
    output logic mixed_bool_out
);
    logic [3:0] carry_o;

    // Ordinary boolean logic wrapping the macros — proves preservation
    // survives inside a realistic, non-trivial circuit.
    assign mixed_bool_out = (s[0] & di[1]) | (~cin & s[2]);

    CARRY4 u_carry (
        .S(s), .DI(di), .CI(cin), .CI_TOP(1'b0),
        .O(carry_out), .CO(carry_o)
    );

    SRLC32E u_srl (
        .D(srl_d), .CE(srl_ce), .CLK(clk), .A(srl_addr),
        .Q(srl_q), .Q31(srl_q31)
    );

    DSP48E2 u_dsp (
        .A(dsp_a), .B(dsp_b), .C(dsp_c), .D(dsp_d),
        .OPSTATE(dsp_op), .USE_PREADDER(1'b1),
        .P(dsp_p)
    );
endmodule

