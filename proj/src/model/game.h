#ifndef GAME_H
#define GAME_H

#include <stdint.h>
#include <stdbool.h>
#include <lcom/timer.h>
#include <time.h>

// PROJECT INCLUDE PATHS
#include "model/game_types.h"
#include "controller/video/gpu.h"
#include "controller/keyboard/keyboard.h"
#include "controller/keyboard/i8042.h"
#include "view/view.h"

// EXTERN GLOBAL VARIABLES
extern uint8_t scancode;
extern vbe_mode_info_t vbe_mode_info;

// FUNCTIONS FOR GAME RENDERING
int check_game_running(Game *currentGame, int counter);
// int check_game_paused(Game *currentGame);
void check_game_over(GameOverOption *selectedOption);
void check_game_pause(GamePaused *selectedOption);
void check_game_main_menu(MainMenuOption *selectedOption);
void check_game_countdown(Game *game);

// FUNCTIONS FOR GAME STATE UPDATES
int update_game_state_running(Direction *direction, Game *currentGame);
int update_game_state_main_menu(MainMenuOption *selectedOption, Game *currentGame);
int update_game_state_paused(GamePaused *selectedOption, Game *currentGame);
int update_game_state_game_over(GameOverOption *selectedOption, Game *currentGame);
int update_game_state_instructions(Game *game);

void move_snake(Snake *snake);
void spawn_food(Food *food, const Snake *snake);
bool check_collision(const Snake *snake);
bool has_eaten(Snake *snake, Food *food);
int calculate_current_score();



#endif
