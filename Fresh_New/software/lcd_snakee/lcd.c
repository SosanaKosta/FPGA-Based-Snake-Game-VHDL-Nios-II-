#include "lcd.h"
#include "system.h"
#include "altera_avalon_pio_regs.h"
#include <stdio.h>

/* Bit mapping inside LCD_PINS */
#define LCD_RS   (1<<0)
#define LCD_CS   (1<<1)
#define LCD_CLK  (1<<2)
#define LCD_SI   (1<<3)

static uint8_t lcd_state = LCD_CS;

/* small delay */
static void lcd_delay(void)
{
    for(volatile int i=0;i<50;i++);
}

static void lcd_write(uint8_t value)
{
    lcd_state = value;
    IOWR_ALTERA_AVALON_PIO_DATA(LCD_PINS_BASE, lcd_state);
}

static void lcd_clock(void)
{
    lcd_write(lcd_state | LCD_CLK);
    lcd_delay();
    lcd_write(lcd_state & ~LCD_CLK);
}

static void lcd_send_byte(uint8_t data)
{
    for(int i=0;i<8;i++)
    {
        if(data & 0x80)
            lcd_write(lcd_state | LCD_SI);
        else
            lcd_write(lcd_state & ~LCD_SI);

        lcd_clock();

        data <<=1;
    }
}

static void lcd_cmd(uint8_t cmd)
{
    lcd_write(lcd_state & ~LCD_RS);
    lcd_write(lcd_state & ~LCD_CS);

    lcd_send_byte(cmd);

    lcd_write(lcd_state | LCD_CS);
}

static void lcd_data(uint8_t data)
{
    lcd_write(lcd_state | LCD_RS);
    lcd_write(lcd_state & ~LCD_CS);

    lcd_send_byte(data);

    lcd_write(lcd_state | LCD_CS);
}

/* LCD initialization sequence for DOGM163 */
void lcd_init(void)
{
    for(volatile int i=0;i<200000;i++);

    lcd_cmd(0x39);
    lcd_cmd(0x14);
    lcd_cmd(0x55);
    lcd_cmd(0x6D);
    lcd_cmd(0x78);
    lcd_cmd(0x38);
    lcd_cmd(0x0C);
    lcd_cmd(0x01);
}

void lcd_clear(void)
{
    lcd_cmd(0x01);
}

/* cursor positioning */
void lcd_set_cursor(uint8_t col, uint8_t row)
{
    uint8_t addr;

    if(row == 0)
        addr = 0x00 + col;
    else if(row == 1)
        addr = 0x10 + col;
    else
        addr = 0x20 + col;

    lcd_cmd(0x80 | addr);
}

void lcd_print(const char *text)
{
    while(*text)
    {
        lcd_data(*text++);
    }
}

/* show score */
void lcd_show_score(int score)
{
    char buffer[16];

    sprintf(buffer,"Score:%d",score);

    lcd_set_cursor(0,1);
    lcd_print("                ");   /* clear line */

    lcd_set_cursor(0,1);
    lcd_print(buffer);
}

/* show game over */
void lcd_show_game_over(int score)
{
    lcd_clear();

    lcd_set_cursor(0,0);
    lcd_print("GAME OVER");

    char buffer[16];
    sprintf(buffer,"Score:%d",score);

    lcd_set_cursor(0,1);
    lcd_print(buffer);
}
