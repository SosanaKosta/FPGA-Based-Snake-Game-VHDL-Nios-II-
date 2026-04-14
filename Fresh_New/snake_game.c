/*
 * Simple Snake Game for FPGA with LED Matrix (12x8)
 * 
 * Game Rules:
 * - Snake moves in 4 directions using buttons
 * - Eating food increases snake length
 * - Colliding with walls = Game Over
 * - Colliding with own body = Game Over
 * - Press RESET button to restart game
 */

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// LED Matrix dimensions (12 columns x 8 rows)
#define WIDTH 12
#define HEIGHT 8

// Directions
#define UP 1
#define DOWN 2
#define LEFT 3
#define RIGHT 4

// Snake structure
typedef struct {
    int x;
    int y;
} Position;

// Game variables
Position snake[96];        // Array to store snake body positions (max 12x8 = 96)
int length = 1;            // Current snake length
int direction = RIGHT;     // Current direction
Position food;             // Food position
int score = 0;             // Score counter
bool gameOver = false;

// LED Matrix buffer (12x8 = 96 LEDs)
// 0 = OFF, 1 = Snake Body, 2 = Snake Head, 3 = Food
unsigned char ledMatrix[HEIGHT][WIDTH];

// ============================================================
// HARDWARE INTERFACE FUNCTIONS
// ============================================================
// These functions need to be implemented based on your FPGA hardware

// Button reading functions (return 1 if pressed, 0 if not pressed)
// TODO: Replace with your FPGA button reading code
int readButtonUp(void) {
    // Read from GPIO/input pins
    // Example: return (GPIO_IN & BUTTON_UP_MASK) != 0;
    return 0;
}

int readButtonDown(void) {
    // Read from GPIO/input pins
    // Example: return (GPIO_IN & BUTTON_DOWN_MASK) != 0;
    return 0;
}

int readButtonLeft(void) {
    // Read from GPIO/input pins
    // Example: return (GPIO_IN & BUTTON_LEFT_MASK) != 0;
    return 0;
}

int readButtonRight(void) {
    // Read from GPIO/input pins
    // Example: return (GPIO_IN & BUTTON_RIGHT_MASK) != 0;
    return 0;
}

int readButtonReset(void) {
    // Read from GPIO/input pins
    // Example: return (GPIO_IN & BUTTON_RESET_MASK) != 0;
    return 0;
}

// Function to send LED matrix data to hardware
// TODO: Implement based on your LED matrix driver
void sendToLEDMatrix(void) {
    // Send ledMatrix[HEIGHT][WIDTH] to your LED matrix hardware
    // Example: for each LED, set brightness/color based on ledMatrix value
    // - 0 = OFF (LED off)
    // - 1 = Snake Body (e.g., dim LED)
    // - 2 = Snake Head (e.g., bright LED)
    // - 3 = Food (e.g., different color/brightness)
}

// Delay function (adjust for your FPGA clock)
// TODO: Replace with your FPGA delay/timer code
void delay_ms(int milliseconds) {
    // Implement delay based on your FPGA clock frequency
    // Example: wait for N clock cycles
}

// ============================================================
// GAME LOGIC FUNCTIONS
// ============================================================

// Initialize the game
void initGame(void) {
    // Reset game variables
    length = 1;
    direction = RIGHT;
    score = 0;
    gameOver = false;
    
    // Set initial snake position (middle of board)
    snake[0].x = WIDTH / 2;
    snake[0].y = HEIGHT / 2;
    
    // Generate initial food position
    food.x = rand() % WIDTH;
    food.y = rand() % HEIGHT;
    
    // Make sure food doesn't spawn on snake
    while (food.x == snake[0].x && food.y == snake[0].y) {
        food.x = rand() % WIDTH;
        food.y = rand() % HEIGHT;
    }
}

// Update LED matrix buffer with current game state
void updateLEDMatrix(void) {
    // Clear all LEDs
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            ledMatrix[i][j] = 0; // OFF
        }
    }
    
    // Draw snake body segments
    for (int k = 1; k < length; k++) {
        if (snake[k].x >= 0 && snake[k].x < WIDTH && 
            snake[k].y >= 0 && snake[k].y < HEIGHT) {
            ledMatrix[snake[k].y][snake[k].x] = 1; // Body
        }
    }
    
    // Draw snake head
    if (snake[0].x >= 0 && snake[0].x < WIDTH && 
        snake[0].y >= 0 && snake[0].y < HEIGHT) {
        ledMatrix[snake[0].y][snake[0].x] = 2; // Head
    }
    
    // Draw food
    if (food.x >= 0 && food.x < WIDTH && 
        food.y >= 0 && food.y < HEIGHT) {
        ledMatrix[food.y][food.x] = 3; // Food
    }
}

// Get LED state at position (x, y)
// Returns: 0 = OFF, 1 = Snake Body, 2 = Snake Head, 3 = Food
unsigned char getLEDState(int x, int y) {
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT) {
        return ledMatrix[y][x];
    }
    return 0;
}

// Handle button inputs
void handleInput(void) {
    // Check reset button (highest priority)
    if (readButtonReset()) {
        initGame();
        return;
    }
    
    // Check direction buttons (prevent reversing direction)
    if (readButtonUp() && direction != DOWN) {
        direction = UP;
    }
    else if (readButtonDown() && direction != UP) {
        direction = DOWN;
    }
    else if (readButtonLeft() && direction != RIGHT) {
        direction = LEFT;
    }
    else if (readButtonRight() && direction != LEFT) {
        direction = RIGHT;
    }
}

// Move snake one step in current direction
void moveSnake(void) {
    // Save previous positions for body movement
    int prevX = snake[0].x;
    int prevY = snake[0].y;
    int tempX, tempY;
    
    // Move head based on direction
    switch (direction) {
        case UP:
            snake[0].y--;
            break;
        case DOWN:
            snake[0].y++;
            break;
        case LEFT:
            snake[0].x--;
            break;
        case RIGHT:
            snake[0].x++;
            break;
    }
    
    // Move body segments (each segment follows the one in front)
    for (int i = 1; i < length; i++) {
        tempX = snake[i].x;
        tempY = snake[i].y;
        snake[i].x = prevX;
        snake[i].y = prevY;
        prevX = tempX;
        prevY = tempY;
    }
}

// Check for collisions and food eating
void checkCollision(void) {
    // Check wall collision - if snake hits wall, game over
    if (snake[0].x < 0 || snake[0].x >= WIDTH || 
        snake[0].y < 0 || snake[0].y >= HEIGHT) {
        gameOver = true;
        return;
    }
    
    // Check self collision - if head hits body, game over
    for (int i = 1; i < length; i++) {
        if (snake[0].x == snake[i].x && snake[0].y == snake[i].y) {
            gameOver = true;
            return;
        }
    }
    
    // Check if snake ate food
    if (snake[0].x == food.x && snake[0].y == food.y) {
        // Increase snake length
        snake[length].x = snake[length - 1].x;
        snake[length].y = snake[length - 1].y;
        length++;
        score++;
        
        // Generate new food position (make sure it's not on snake)
        bool foodOnSnake;
        do {
            food.x = rand() % WIDTH;
            food.y = rand() % HEIGHT;
            foodOnSnake = false;
            
            // Check if food position overlaps with any snake segment
            for (int i = 0; i < length; i++) {
                if (food.x == snake[i].x && food.y == snake[i].y) {
                    foodOnSnake = true;
                    break;
                }
            }
        } while (foodOnSnake);
    }
}

// Main game loop
int main(void) {
    // Initialize random seed
    srand(time(NULL));
    
    // Initialize game
    initGame();
    
    // Main loop (runs continuously)
    while (1) {
        // Handle reset button at any time
        if (readButtonReset()) {
            initGame();
            delay_ms(200); // Debounce delay
        }
        
        // Game loop - runs while game is active
        while (!gameOver) {
            // Update LED matrix buffer
            updateLEDMatrix();
            
            // Send data to LED matrix hardware
            sendToLEDMatrix();
            
            // Handle button inputs
            handleInput();
            
            // Move snake
            moveSnake();
            
            // Check collisions and food
            checkCollision();
            
            // Game speed delay (adjust for desired game speed)
            delay_ms(200);
        }
        
        // Game Over - show final state
        updateLEDMatrix();
        sendToLEDMatrix();
        
        // Wait for reset button to restart
        while (!readButtonReset()) {
            delay_ms(100);
        }
    }
    
    return 0;
}
