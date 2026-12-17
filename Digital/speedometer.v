module speedometer_top #(parameter SYS_CLK_HZ = 100_000_000,
                         parameter SENSOR_HZ  = 250,
                         parameter SPEED_LIMIT = 60)
(
    input  wire clk,
    input  wire rst,
    output wire [6:0] seg,
    output wire [3:0] an,
    output wire speed_led,
    output wire [15:0] led        // ? NEW: LED warning output
);
    wire one_hz_clk;
    wire [15:0] pulse_count;
    wire [15:0] latched_count;
    wire [7:0] speed_bcd;
    wire sensor_pulse;
    wire clear_count;

    // original modules unchanged
    test_pulse_gen #(.SYS_CLK_HZ(SYS_CLK_HZ), .SENSOR_HZ(SENSOR_HZ)) simsrc (
        .clk(clk),
        .rst(rst),
        .sensor_pulse(sensor_pulse)
    );

    clock_divider #(SYS_CLK_HZ, 1) clkdiv (
        .clk(clk),
        .rst(rst),
        .out_clk(one_hz_clk)
    );

    assign clear_count = one_hz_clk;

    pulse_counter counter (
        .clk(clk),
        .rst(rst),
        .pulse_in(sensor_pulse),
        .clear(clear_count),
        .count(pulse_count)
    );

    latch latch1 (
        .clk(one_hz_clk),
        .rst(rst),
        .in_val(pulse_count),
        .out_val(latched_count)
    );

    speed_converter conv (
        .count(latched_count),
        .speed_bcd(speed_bcd)
    );

    // ??? Overspeed detection ???
    // same as before, gives speed_led
    speed_limit #(.LIMIT(SPEED_LIMIT)) limit (
        .clk(clk),
        .rst(rst),
        .speed_bcd(speed_bcd),
        .speed_led(speed_led)
    );

    // ? NEW: sweeping LED animation during overspeed
    wire [15:0] sweep_leds;

    led_sweep sweep (
        .clk(clk),
        .enable(speed_led),   // use overspeed flag here
        .leds(sweep_leds)
    );

    assign led = sweep_leds;  // drive LEDs on board

    // 7-seg display same as before
    seg_display disp (
        .clk(clk),
        .rst(rst),
        .bcd(speed_bcd),
        .seg(seg),
        .an(an)
    );
endmodule


module test_pulse_gen #(parameter SYS_CLK_HZ = 100000000,
                        parameter SENSOR_HZ  = 250)
(
    input  wire clk,
    input  wire rst,
    output reg  sensor_pulse
);
    localparam integer DIV_MAX = SYS_CLK_HZ / (2*SENSOR_HZ);
    integer div_cnt;
    always @(posedge clk or posedge rst) begin
        if (rst) begin
            div_cnt <= 0;
            sensor_pulse <= 0;
        end else begin
            if (div_cnt >= DIV_MAX-1) begin
                div_cnt <= 0;
                sensor_pulse <= ~sensor_pulse;
            end else div_cnt <= div_cnt + 1;
        end
    end
endmodule

module clock_divider #(parameter IN_HZ = 50000000,
                       parameter OUT_HZ = 1)
(
    input  wire clk,
    input  wire rst,
    output reg  out_clk
);
    localparam integer DIV_MAX = IN_HZ / (2*OUT_HZ);
    integer div_cnt;
    always @(posedge clk or posedge rst) begin
        if (rst) begin
            div_cnt <= 0;
            out_clk <= 0;
        end else begin
            if (div_cnt >= DIV_MAX-1) begin
                div_cnt <= 0;
                out_clk <= ~out_clk;
            end else div_cnt <= div_cnt + 1;
        end
    end
endmodule

module pulse_counter(
    input  wire clk,
    input  wire rst,
    input  wire pulse_in,
    input  wire clear,
    output reg [15:0] count
);
    reg pulse_d;
    always @(posedge clk or posedge rst) begin
        if (rst || clear) begin
            count <= 0;
            pulse_d <= 0;
        end else begin
            pulse_d <= pulse_in;
            if (pulse_in && !pulse_d)
                count <= count + 1;
        end
    end
endmodule

module latch(
    input  wire clk,
    input  wire rst,
    input  wire [15:0] in_val,
    output reg  [15:0] out_val
);
    always @(posedge clk or posedge rst) begin
        if (rst)
            out_val <= 0;
        else
            out_val <= in_val;
    end
endmodule

module speed_converter(
    input  wire [15:0] count,
    output reg  [7:0] speed_bcd
);
    integer speed;
    always @(*) begin
        speed = count*22.63*0.15;
        if (speed > 99) speed = 99;
        speed_bcd = (speed / 10) * 16 + (speed % 10);
    end
endmodule

module seg_display(
    input  wire clk,
    input  wire rst,
    input  wire [7:0] bcd,
    output reg  [6:0] seg,
    output reg  [3:0] an
);
    reg [15:0] refresh_cnt;
    reg [1:0]  sel;
    reg [3:0]  digit;
    always @(posedge clk or posedge rst) begin
        if (rst) begin
            refresh_cnt <= 0;
            sel <= 0;
        end else begin
            if (refresh_cnt == 50000) begin
                refresh_cnt <= 0;
                sel <= sel + 1;
            end else
                refresh_cnt <= refresh_cnt + 1;
        end
    end
    always @(*) begin
        case(sel)
            2'b00: begin an=4'b1110; digit=bcd[3:0]; end
            2'b01: begin an=4'b1101; digit=bcd[7:4]; end
            default: begin an=4'b1111; digit=4'hF; end
        endcase
    end
    always @(*) begin
        case(digit)
            4'd0: seg=7'b1000000;
            4'd1: seg=7'b1111001;
            4'd2: seg=7'b0100100;
            4'd3: seg=7'b0110000;
            4'd4: seg=7'b0011001;
            4'd5: seg=7'b0010010;
            4'd6: seg=7'b0000010;
            4'd7: seg=7'b1111000;
            4'd8: seg=7'b0000000;
            4'd9: seg=7'b0010000;
            default: seg=7'b1111111;
        endcase
    end
endmodule

module speed_limit #(parameter LIMIT = 60) (
    input  wire clk,
    input  wire rst,
    input  wire [7:0] speed_bcd,
    output reg  speed_led
);
    wire [7:0] speed_int;
    assign speed_int = (speed_bcd[7:4]*10) + speed_bcd[3:0];
    always @(posedge clk or posedge rst) begin
        if (rst)
            speed_led <= 0;
        else if (speed_int > LIMIT)
            speed_led <= 1;
        else
            speed_led <= 0;
    end
endmodule
module led_sweep(
    input  wire clk,
    input  wire enable,         // overspeed signal
    output reg [15:0] leds
);

    reg [23:0] div_cnt = 0;
    reg direction = 0;           // 0 = left?right, 1 = right?left

    localparam DIV_MAX = 3_000_00;  // sweep speed (~300 Hz toggle)

    always @(posedge clk) begin
        if (!enable) begin
            leds <= 16'b0;
            div_cnt <= 0;
            direction <= 0;
        end else begin
            if (div_cnt >= DIV_MAX) begin
                div_cnt <= 0;

                // first LED when starting
                if (leds == 16'b0)
                    leds <= 16'b0000_0000_0000_0001;
                else begin
                    // shift depending on direction
                    if (!direction)
                        leds <= leds << 1;
                    else
                        leds <= leds >> 1;
                end

                // reverse direction at ends
                if (leds == 16'b1000_0000_0000_0000)
                    direction <= 1;
                else if (leds == 16'b0000_0000_0000_0001)
                    direction <= 0;

            end else begin
                div_cnt <= div_cnt + 1;
            end
        end
    end
endmodule