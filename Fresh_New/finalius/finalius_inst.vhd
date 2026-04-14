	component finalius is
		port (
			clk_clk                  : in  std_logic                     := 'X';             -- clk
			columns_export           : out std_logic_vector(11 downto 0);                    -- export
			direction_buttons_export : in  std_logic_vector(3 downto 0)  := (others => 'X'); -- export
			lcd_pins_export          : out std_logic_vector(3 downto 0);                     -- export
			reset_reset_n            : in  std_logic                     := 'X';             -- reset_n
			reset_button_export      : in  std_logic                     := 'X';             -- export
			rest_pins_export         : out std_logic_vector(2 downto 0);                     -- export
			rows_export              : out std_logic_vector(7 downto 0)                      -- export
		);
	end component finalius;

	u0 : component finalius
		port map (
			clk_clk                  => CONNECTED_TO_clk_clk,                  --               clk.clk
			columns_export           => CONNECTED_TO_columns_export,           --           columns.export
			direction_buttons_export => CONNECTED_TO_direction_buttons_export, -- direction_buttons.export
			lcd_pins_export          => CONNECTED_TO_lcd_pins_export,          --          lcd_pins.export
			reset_reset_n            => CONNECTED_TO_reset_reset_n,            --             reset.reset_n
			reset_button_export      => CONNECTED_TO_reset_button_export,      --      reset_button.export
			rest_pins_export         => CONNECTED_TO_rest_pins_export,         --         rest_pins.export
			rows_export              => CONNECTED_TO_rows_export               --              rows.export
		);

