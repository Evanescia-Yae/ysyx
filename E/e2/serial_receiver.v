module top_module(
    input clk,
    input in,
    input reset,    // Synchronous reset
    output [7:0] out_byte,
    output reg done
); 
    reg [31:0] state;
    // 0: idle  1: receiving data  2: pending for stop
    reg [31:0] data;
    reg [31:0] data_count;
    reg parity_reset;
    reg odd;

    parity(.clk(clk), .reset(parity_reset), .in(in), .odd(odd));

    always @(*) begin
        out_byte = data[7:0];
    end

    always @(posedge clk) begin
        if (reset) begin
            parity_reset <= 1;
            state <= 0;
            done <= 0;
        end else begin
            if (done == 1) begin
                done <= 0;
            end
            if (state == 0 && in == 0) begin
                state <= 1;
                parity_reset <= 0;
            end else if (state == 1 && data_count == 9) begin
                parity_reset <= 1;
                if (in == 1) begin
                    state <= 0;
                    if (odd == 1) begin
                        done <= 1;
                    end
                end else begin
                    state <= 2;
                end
            end else if (state == 2 && in == 1) begin
                state <= 0;
            end
        end
    end

    always @(posedge clk) begin
        if (reset) begin
            data <= 0
        end else begin
            if (state == 0 && in == 0) begin
                data_count <= 0;
            end else if (state == 1 && data_count == 0) begin
                data_count <= 0;
            end else if (state == 1) begin
                data[data_count] <= in;
                data_count <= data_count + 1;
            end
        end
    end
endmodule

module parity (
    input clk,
    input reset,
    input in,
    output reg odd);

    always @(posedge clk)
        if (reset) odd <= 0;
        else if (in) odd <= ~odd;
endmodule