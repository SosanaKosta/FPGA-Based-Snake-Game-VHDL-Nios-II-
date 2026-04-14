
module finalius (
	clk_clk,
	columns_export,
	direction_buttons_export,
	lcd_pins_export,
	reset_reset_n,
	reset_button_export,
	rest_pins_export,
	rows_export);	

	input		clk_clk;
	output	[11:0]	columns_export;
	input	[3:0]	direction_buttons_export;
	output	[3:0]	lcd_pins_export;
	input		reset_reset_n;
	input		reset_button_export;
	output	[2:0]	rest_pins_export;
	output	[7:0]	rows_export;
endmodule
