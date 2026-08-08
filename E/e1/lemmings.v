module top_module(
    input clk,
    input areset,    // Freshly brainwashed Lemmings walk left.
    input bump_left,
    input bump_right,
    input ground,
    input dig,
    output walk_left,
    output walk_right,
    output aaah,
    output digging ); 
	reg fall_status = 0;
    reg dig_status = 0;
    reg direction = 0;
    reg[31:0] fall_counter = 0;
    reg splatter = 0;
    always @(*) begin
        if (splatter) begin
            aaah = 0;
            digging = 0;
            walk_left = 0;
            walk_right = 0;
        end else if (fall_status) begin
            aaah = 1;
            digging = 0;
            walk_left = 0;
            walk_right = 0;
        end else begin
            if (dig_status) begin
                aaah = 0;
                digging = 1;
                walk_left = 0;
                walk_right = 0;
            end else begin
                aaah = 0;
                digging = 0;
                walk_left = ~direction;
                walk_right = direction;
            end
        end
    end
    always @(posedge clk, posedge areset) begin
        if (areset) begin
            splatter <= 0;
            fall_counter <= 0;
            fall_status <= 0;
            dig_status <= 0;
            direction <= 0;
        end else if (!splatter) begin
            if (!fall_status && !ground) begin
                fall_status <= 1;
                dig_status <= 0;
            end else if (fall_status && ground) begin
                if (fall_counter >= 20) begin
                    splatter = 1;
                end else begin
                    fall_status <= 0;
                    fall_counter <= 0;
                end
            end else if (fall_status)
                fall_counter <= fall_counter + 1;
            else if (!dig_status && dig)
                dig_status <= 1;
            else if (!dig_status && ((walk_left && bump_left) || (walk_right && bump_right)))
                direction = ~direction;
        end
    end
endmodule

