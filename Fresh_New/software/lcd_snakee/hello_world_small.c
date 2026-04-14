#include "system.h"
#include "altera_avalon_pio_regs.h"
#include <stdio.h>
#include <stdint.h>
#include "lcd.h"

#define MATRIX_W 12
#define MATRIX_H 8
#define MAX_SNAKE_LEN (MATRIX_W * MATRIX_H)

/* ===========================
   Button Configuration
   =========================== */

#define BUTTON_UP    0x07    /* Button 3 */
#define BUTTON_DOWN  0x0E    /* Button 0 */
#define BUTTON_LEFT  0x0B    /* Button 2 */
#define BUTTON_RIGHT 0x0D    /* Button 1 */
#define BUTTON_NONE  0x0F    /* No buttons pressed */

/* ===========================
   Game Data Structures
   =========================== */

typedef struct {
    uint8_t x, y;
} Point;

static Point snake[MAX_SNAKE_LEN];
static uint16_t snake_len = 3;
static Point food;
static uint8_t dir = 0;  // 0=right, 1=down, 2=left, 3=up
static uint8_t next_dir = 0;

/* ===========================
   Display Variables
   =========================== */

static uint16_t frame_buffer[MATRIX_H];
static uint8_t current_row = 0;
static uint32_t move_counter = 0;

/* ===========================
   Game Settings - ADJUSTED TO HALF SPEED
   =========================== */

#define INITIAL_SPEED 240    /* Higher = slower, Lower = faster (DOUBLE the previous) */
#define SPEED_INCREMENT 4    /* How much faster it gets per food (DOUBLE) */
#define MIN_SPEED 80         /* Fastest possible speed (DOUBLE) */

/* ===========================
   Simple Delay Function
   =========================== */

static void short_delay(uint32_t count) {
    volatile uint32_t i;
    for (i = 0; i < count; i++);
}

/* ===========================
   Display Functions
   =========================== */

static void set_pixel(uint8_t x, uint8_t y, uint8_t on) {
    if (x < MATRIX_W && y < MATRIX_H) {
        if (on) {
            frame_buffer[y] |= (1u << x);
        } else {
            frame_buffer[y] &= ~(1u << x);
        }
    }
}

static void clear_framebuffer(void) {
    for (int i = 0; i < MATRIX_H; i++) {
        frame_buffer[i] = 0;
    }
}

static void draw_game(void) {
    clear_framebuffer();

    /* Draw food */
        set_pixel(food.x, food.y, 1);

    /* Draw snake */
    for (uint16_t i = 0; i < snake_len; i++) {
        set_pixel(snake[i].x, snake[i].y, 1);
    }


}

static void multiplex_display(void) {
    /* 1. Turn off current row AND columns */
    IOWR_ALTERA_AVALON_PIO_DATA(ROW_8_BASE, 0);
    IOWR_ALTERA_AVALON_PIO_DATA(COL_12_BASE, 0);

    /* 2. CRITICAL: Blanking period - wait for everything to settle */
    /* This gives time for transistors/LEDs to fully turn off */
    for (volatile int i = 0; i < 5; i++);  // Very short delay

    /* 3. Set columns for next row */
    uint16_t cols = frame_buffer[current_row];
    IOWR_ALTERA_AVALON_PIO_DATA(COL_12_BASE, cols);

    /* 4. Another tiny delay before enabling row */
    for (volatile int i = 0; i < 2; i++);  // Even shorter delay

    /* 5. Enable this row */
    IOWR_ALTERA_AVALON_PIO_DATA(ROW_8_BASE, 1u << current_row);

    /* Move to next row */
    current_row++;
    if (current_row >= MATRIX_H) {
        current_row = 0;
    }
}

/* ===========================
   Game Logic
   =========================== */

static uint8_t check_collision(Point p) {
    /* Check self-collision - INCLUDING tail for debugging */
    for (uint16_t i = 1; i < snake_len; i++) {  // Changed to snake_len (not -1)
        if (snake[i].x == p.x && snake[i].y == p.y) {
            printf("COLLISION with segment %d at length %d\n", i, snake_len);
            return 1;
        }
    }
    return 0;
}

static void spawn_food(void) {
    /* Try to place food randomly */
    static uint32_t seed = 12345;
    uint8_t attempts = 0;

    do {
        /* Simple pseudo-random */
        seed = (seed * 1103515245 + 12345) & 0x7FFFFFFF;
        food.x = (seed >> 16) % MATRIX_W;
        food.y = (seed >> 8) % MATRIX_H;
        attempts++;
    } while (check_collision(food) && attempts < 50);

    printf("Food at (%d,%d)\n", food.x, food.y);
}

static uint8_t game_over = 0;

static void init_game(void) {
    printf("\n=== SNAKE GAME (MEDIUM SPEED) ===\n");

    snake_len = 3;
    dir = 0;        // Start moving DOWN
    next_dir = 0;   // Next direction is also DOWN
    move_counter = 0;
    game_over = 0;

    uint8_t y = 4;      // Center row
    uint8_t head_x = 6; // Center column

    snake[0] = (Point){head_x, y};      // Head
    snake[1] = (Point){head_x - 1, y};  // Body
    snake[2] = (Point){head_x - 2, y};  // Tail

    spawn_food();

    printf("Snake: H(%d,%d) B(%d,%d) T(%d,%d)\n",
           snake[0].x, snake[0].y, snake[1].x, snake[1].y, snake[2].x, snake[2].y);

}

/* Move snake and return 1 if game over */
static uint8_t move_snake(void) {
    Point head = snake[0];
    Point new_head = head;

    /* Update direction */
    dir = next_dir;

    /* Calculate new head position with wraparound */
    switch (dir) {
        case 0:  // Down
            new_head.x = (head.x + 1) % MATRIX_W;
            break;
        case 1:  // Left
            new_head.y = (head.y + 1) % MATRIX_H;
            break;
        case 2:  // Up
            new_head.x = (head.x == 0) ? MATRIX_W - 1 : head.x - 1;
            break;
        case 3:  // Right
            new_head.y = (head.y == 0) ? MATRIX_H - 1 : head.y - 1;
            break;
    }

    /* Check collision */
    if (check_collision(new_head)) {
        return 1;  // Game over
    }

    /* Check if eating food */
    uint8_t eating = (new_head.x == food.x && new_head.y == food.y);

    /* Move snake body */
    if (eating && snake_len < MAX_SNAKE_LEN) {
        /* Grow snake */
        snake[snake_len] = snake[snake_len - 1];
        snake_len++;

        /* Shift body */
        for (int i = snake_len - 2; i > 0; i--) {
            snake[i] = snake[i - 1];
        }

        printf("Food eaten! Length: %u\n", snake_len);

        lcd_show_score(snake_len - 3);

        /* Spawn new food */
        spawn_food();
    } else {
        /* Normal move */
        for (int i = snake_len - 1; i > 0; i--) {
            snake[i] = snake[i - 1];
        }
    }

    /* Update head */
    snake[0] = new_head;

    return 0;  // Game continues
}

/* ===========================
   Button Handling
   =========================== */

static void handle_buttons(void) {
    static uint8_t last_button_state = BUTTON_NONE;
    uint8_t current_state = IORD_ALTERA_AVALON_PIO_DATA(DIRECTION_BUTTONS_BASE) & 0x0F;

    if (game_over) {
           return;
       }

    /* Only process when button state changes AND a button is pressed */
    if (current_state == last_button_state || current_state == BUTTON_NONE) {
        last_button_state = current_state;  // <-- KEY FIX!
        return;
    }

    /* Map button to direction */
    if (current_state == BUTTON_RIGHT) {
        /* Prevent 180-degree turn (UP <-> DOWN) */
        if (dir != 1) {
            next_dir = 3;
            printf("RIGHT\n");
        }
    }
    else if (current_state == BUTTON_LEFT) {
        /* Prevent 180-degree turn (DOWN <-> UP) */
        if (dir != 3) {
            next_dir = 1;
            printf("LEFT\n");
        }
    }
    else if (current_state == BUTTON_UP) {
        /* Prevent 180-degree turn (LEFT <-> RIGHT) */
        if (dir != 0) {
            next_dir = 2;
            printf("UP\n");
        }
    }
    else if (current_state == BUTTON_DOWN) {
        /* Prevent 180-degree turn (RIGHT <-> LEFT) */
        if (dir != 2) {
            next_dir = 0;
            printf("DOWN\n");
        }
    }

    last_button_state = current_state;
}

/* ===========================
   Main Function - MEDIUM SPEED
   =========================== */

int main(void) {
    printf("=== SNAKE GAME (PERFECT SPEED) ===\n");
    printf("Speed: Start=%d, Min=%d\n", INITIAL_SPEED, MIN_SPEED);
    printf("===============================\n");

    /* Clear display */
    IOWR_ALTERA_AVALON_PIO_DATA(ROW_8_BASE, 0);
    IOWR_ALTERA_AVALON_PIO_DATA(COL_12_BASE, 0);

    /* Initialize LCD */
    lcd_init();
    lcd_clear();

    lcd_set_cursor(0,0);
    lcd_print("Snake Game");

    lcd_show_score(0);

    /* Initialize game */
    init_game();

    printf("\nCONTROLS:\n");
    printf("Button 3 (0x07): UP\n");
    printf("Button 0 (0x0E): DOWN\n");
    printf("Button 2 (0x0B): LEFT\n");
    printf("Button 1 (0x0D): RIGHT\n");
    printf("Reset Button: Press to restart\n");
    printf("\nGame starting...\n");

    /* Game variables */
    uint32_t current_speed = INITIAL_SPEED;
    uint32_t reset_counter = 0;
    uint32_t speed_counter = 0;

    while (1) {
        /* 1. Handle direction buttons */
        handle_buttons();

        /* 2. Move snake at current speed - ONLY IF GAME IS NOT OVER */
        if (!game_over) {
            move_counter++;
            if (move_counter >= current_speed) {
                if (move_snake()) {
                    /* Game over - SET THE FLAG */
                    game_over = 1;
                    printf("GAME OVER! Final length: %u\n", snake_len);
                    lcd_show_game_over(snake_len - 3);

                    /* Blink animation */
                    for (int blink = 0; blink < 6; blink++) {
                        if (blink % 2 == 0) {
                            draw_game();
                        } else {
                            clear_framebuffer();
                        }

                        for (uint8_t i = 0; i < MATRIX_H; i++) {
                            multiplex_display();
                            short_delay(60);
                        }
                        short_delay(100000);
                    }

                    /* DON'T call init_game() here - wait for reset button */
                    /* init_game();  REMOVE THIS LINE */
                    /* current_speed = INITIAL_SPEED;  REMOVE THIS LINE */
                }
                move_counter = 0;

                /* Gradually increase speed over time */
                if (!game_over) {
                    speed_counter++;
                    if (speed_counter >= 50 && current_speed > MIN_SPEED) {
                        current_speed--;
                        speed_counter = 0;
                    }
                }
            }
        }

        /* 3. Check reset button (active-low: 0 = pressed) */
        uint8_t reset_pressed = IORD_ALTERA_AVALON_PIO_DATA(RESET_BUTTON_BASE) & 0x01;

        if (reset_pressed == 0) {  // Active-low: 0 means pressed
            reset_counter++;
            if (reset_counter > 50) {  // Reset after holding
                printf("\n--- GAME RESET ---\n");
                init_game();  /* This sets game_over = 0 */
                /* -------- LCD RESET SCREEN -------- */
                lcd_clear();
                lcd_set_cursor(0,0);
                lcd_print("Snake Game");
                lcd_show_score(0);
                /* ---------------------------------- */
                current_speed = INITIAL_SPEED;
                speed_counter = 0;
                reset_counter = 0;
                next_dir = dir;
                (void)IORD_ALTERA_AVALON_PIO_DATA(DIRECTION_BUTTONS_BASE);
            }
        } else {
            reset_counter = 0;
        }

        /* 4. Draw game */
        draw_game();

        /* 5. Multiplex display with good brightness */
        for (uint8_t i = 0; i < MATRIX_H; i++) {
            multiplex_display();
            short_delay(80);  // Good brightness
        }

        /* 6. Loop delay - balanced for good responsiveness */
        short_delay(100);
    }

    return 0;
}
