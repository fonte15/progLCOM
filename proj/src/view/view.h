#ifndef _LCOM_VIEW_H_
#define _LCOM_VIEW_H_

#include "controller/video/gpu.h"

#include "model/game_types.h"
#include "model/xpm/apple.xpm"
#include "model/xpm/exit_game.xpm"
#include "model/xpm/exit_game_go.xpm"
#include "model/xpm/game_over_title.xpm"
#include "model/xpm/instructions.xpm"
#include "model/xpm/main_menu.xpm"
#include "model/xpm/restart_game.xpm"
#include "model/xpm/start_game.xpm"
#include "model/xpm/title.xpm"
#include "model/xpm/pause_title.xpm"
#include "model/xpm/continue.xpm"
#include "model/xpm/snake_head.xpm"
#include "model/xpm/snake_body.xpm"
#include "model/xpm/snake.xpm"
#include "model/xpm/numbers/number0.xpm"
#include "model/xpm/numbers/number1.xpm"
#include "model/xpm/numbers/number2.xpm"
#include "model/xpm/numbers/number3.xpm"
#include "model/xpm/head_up.xpm"
#include "model/xpm/head_down.xpm"
#include "model/xpm/head_left.xpm"
#include "model/xpm/head_right.xpm"
#include "model/xpm/arrow.xpm"
#include "model/xpm/pause_instruction.xpm"
#include "model/xpm/back_instruction.xpm"

#define TILE_SIZE 50


void draw_main_menu();
void draw_game(const Game *game);
void draw_game_over();
void draw_game_pause();
void draw_instructions();
void draw_game_countdown(int number);

void draw_apple(uint16_t x, uint16_t y);
void draw_snake(const Snake *snake);
void draw_walls();

void handle_main_menu_choice_xpm(const char *xpm_name);
void handle_game_over_choice_xpm(const char *xpm_name);
void handle_game_pause_choice_xpm(const char *xpm_name);

void swap_buffers();
int set_frame_buffers(uint16_t mode);
void free_memory();

#endif
