module top_module(
    input clk,
    input [7:0] in,
    input reset,    // Synchronous reset
    output [23:0] out_bytes,
    output done); //

    reg[31:0] read_state;
    reg done_state;
    reg[23:0] data;

    // State transition logic (combinational)

    // State flip-flops (sequential)
    always @(posedge clk) begin
        if (reset) begin
            read_state <= 0;
            done_state <= 0;
        end else begin
            if (done_state) begin
                done_state <= 0;
            end
            if ((read_state == 0 || read_state == 3) && in[3] == 1) begin
                read_state <= 1;
            end else if (read_state == 1 || read_state == 2) begin
                read_state <= read_state + 1;
            end

            if (read_state == 2) begin
                done_state <= 1;
            end

            if ((read_state == 0 || read_state == 3) && in[3] == 1) begin
                data[23:16] <= in;
            end else if (read_state == 1) begin
                data[15:8] <= in;
            end else if (read_state == 2) begin
                data[7:0] <= in;
            end
        end
    end

    // Output logic
    always @(*) begin
        done = done_state;
        out_bytes = data;
    end
endmodule