/**
 * @file game_types.h
 * @brief Data structures and enumerations used in the Snake game.
 */

#ifndef GAME_TYPES_H
#define GAME_TYPES_H

#include <stdint.h>
#include <stdbool.h>

/// Maximum length of the snake
#define MAX_SNAKE_LENGTH 30

/**
 * @brief Possible movement directions for the snake
 */
typedef enum {
    UP,     ///< Move up
    DOWN,   ///< Move down
    LEFT,   ///< Move left
    RIGHT   ///< Move right
} Direction;

/**
 * @brief Game state options
 */
typedef enum {
    MAIN_MENU,            ///< Main menu screen
    RUNNING,              ///< Game is running
    PAUSED,               ///< Game is paused
    TIMEOUT,              ///< Timeout before resuming the game
    INSTRUCTIONS_SCREEN,  ///< Instructions screen
    GAME_OVER,            ///< Game over screen
    SHUTDOWN              ///< Exit game
} GameState;

/**
 * @brief Coordinate position on the screen
 */
typedef struct {
    uint16_t x, y;
} Position;

/**
 * @brief Snake data
 */
typedef struct {
    Position body[MAX_SNAKE_LENGTH]; ///< Snake body segments
    uint16_t length;                 ///< Current length of the snake
    Direction dir;                   ///< Current direction
} Snake;

/**
 * @brief Food data
 */
typedef struct {
    Position pos; ///< Position of the food
    bool active;  ///< Whether the food is active on the screen
} Food;

/**
 * @brief Complete game state structure
 */
typedef struct {
    Snake snake;        ///< Snake object
    Food food;          ///< Food object
    GameState state;    ///< Current game state
    uint32_t score;     ///< Player's score
} Game;

/**
 * @brief Options available in the main menu
 */
typedef enum {
    START_GAME,    ///< Start the game
    INSTRUCTIONS,  ///< Show instructions
    EXIT           ///< Exit the game
} MainMenuOption;

/**
 * @brief Options available in the game over menu
 */
typedef enum {
    RESTART_GAME,       ///< Restart the game
    MAIN_MENU_SELECTED, ///< Return to main menu
    EXIT_GAME           ///< Exit the game
} GameOverOption;

/**
 * @brief Options available in the pause menu
 */
typedef enum {
    CONTINUE_GAME,          ///< Continue the current game
    RESTART_GAME_FROM_PAUSE,///< Restart the game from pause
    EXIT_TO_MAIN_MENU       ///< Return to main menu from pause
} GamePaused;

#endif // GAME_TYPES_H
