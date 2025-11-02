/*
 * @file view.c
 * @brief Functions to draw the game screens and manage the video memory.
 *
 * This file contains functions to draw the main menu, game over screen, game pause screen,
 * instructions screen, and the game itself. It also manages the video memory buffers.
 */
#include "view.h"

extern vbe_mode_info_t vbe_mode_info;

uint8_t *main_video_mem, *secondary_video_mem;
uint32_t video_mem_size;
/**
 * @brief Draws the main menu of our game.
 *
 * This function draws the title, start game, instructions, and exit game options.
 * First, it fills the screen with a background color, using the function "draw_rectangle".
 * then it loads and draws the XPM images of model/xpm for each menu item, using the functions "xpm_load" and "draw_xpm",
 * which are centered horizontally on the screen.
 *
 *
 */

void draw_main_menu() {
  // printf("[DEBUG] Drawing main menu...\n");

  xpm_image_t img;
  draw_rectangle(0, 0, vbe_mode_info.XResolution, vbe_mode_info.YResolution, 0xDBBB38, secondary_video_mem);

  uint8_t *title_map = xpm_load((xpm_map_t) title_xpm, XPM_8_8_8, &img);
  draw_xpm(title_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 100, secondary_video_mem);
  // printf("[DEBUG] Title drawn\n");

  uint8_t *start_game_map = xpm_load((xpm_map_t) start_game_xpm, XPM_8_8_8, &img);
  draw_xpm(start_game_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 330, secondary_video_mem);
  // printf("[DEBUG] Start Game drawn\n");

  uint8_t *instructions_map = xpm_load((xpm_map_t) instructions_xpm, XPM_8_8_8, &img);
  draw_xpm(instructions_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 400, secondary_video_mem);
  // printf("[DEBUG] Instructions drawn\n");

  uint8_t *exit_game_map = xpm_load((xpm_map_t) exit_game_xpm, XPM_8_8_8, &img);
  draw_xpm(exit_game_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 470, secondary_video_mem);
  // printf("[DEBUG] Exit Game drawn\n");
}

/**
 * @brief Draws the game over screen.
 *
 * This function draws the title, restart game, main menu, and exit game options.
 * First, it fills the screen with a background color, using the function "draw_rectangle".
 * then it loads and draws the XPM images of model/xpm for each menu item, using the functions "xpm_load" and "draw_xpm",
 * which are centered horizontally on the screen.
 *
 *
 */

void draw_game_over() {
  draw_rectangle(0, 0, vbe_mode_info.XResolution, vbe_mode_info.YResolution, 0xFF0000, secondary_video_mem);

  xpm_image_t img;
  uint8_t *game_over_title_map = xpm_load((xpm_map_t) game_over_title_xpm, XPM_8_8_8, &img);
  draw_xpm(game_over_title_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 100, secondary_video_mem);
  // printf("[DEBUG] Game Over Title drawn\n");

  uint8_t *restart_game_map = xpm_load((xpm_map_t) restart_game_xpm, XPM_8_8_8, &img);
  draw_xpm(restart_game_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 330, secondary_video_mem);
  // printf("[DEBUG] Restart Game drawn\n");

  uint8_t *main_menu_map = xpm_load((xpm_map_t) main_menu_xpm, XPM_8_8_8, &img);
  draw_xpm(main_menu_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 400, secondary_video_mem);
  // printf("[DEBUG] Main Menu drawn\n");

  uint8_t *exit_game_map = xpm_load((xpm_map_t) exit_game_go_xpm, XPM_8_8_8, &img);
  draw_xpm(exit_game_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 470, secondary_video_mem);
  // printf("[DEBUG] Exit Game drawn\n");
}

/**
 * @brief Draws the game pause screen.
 *
 * This function draws the title, continue game, restart game, and exit to main menu options.
 * First, it fills the screen with a background color, using the function "draw_rectangle".
 * then it loads and draws the XPM images of model/xpm for each menu item, using the functions "xpm_load" and "draw_xpm",
 * which are centered horizontally on the screen.
 *
 *
 */

void draw_game_pause() {
  draw_rectangle(0, 0, vbe_mode_info.XResolution, vbe_mode_info.YResolution, 0xFF0000, secondary_video_mem);

  xpm_image_t img;
  uint8_t *pause_game_map = xpm_load((xpm_map_t) pause_title_xpm, XPM_8_8_8, &img);
  draw_xpm(pause_game_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 100, secondary_video_mem);
  printf("[DEBUG] Game Over Title drawn\n");

  uint8_t *continue_game_map = xpm_load((xpm_map_t) continue_game_xpm, XPM_8_8_8, &img);
  draw_xpm(continue_game_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 330, secondary_video_mem);
  printf("[DEBUG] Restart Game drawn\n");

  uint8_t *restart_game_map = xpm_load((xpm_map_t) restart_game_xpm, XPM_8_8_8, &img);
  draw_xpm(restart_game_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 400, secondary_video_mem);
  printf("[DEBUG] Main Menu drawn\n");

  uint8_t *exit_game_map = xpm_load((xpm_map_t) exit_game_go_xpm, XPM_8_8_8, &img);
  draw_xpm(exit_game_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, 470, secondary_video_mem);
}

/**
 * @brief Draws the countdown numbers for the after pausing the game and before starting the game.
 *
 * This function draws the countdown numbers (3, 2, 1) and "GO" in the center of the screen.
 * First, it loads the XPM images of the numbers from model/xpm, using the function "xpm_load".
 * The main objective of this function is to give the player a visual indication of the countdown before the game resumes.
 *
 * @param number The countdown number to be drawn (3, 2 or 1).
 */

void draw_game_countdown(int number) {
  xpm_image_t img;
  uint8_t *xpm_map = NULL;

  switch (number) {
    case 3:
      xpm_map = xpm_load((xpm_map_t) Number3, XPM_8_8_8, &img);
      break;
    case 2:
      xpm_map = xpm_load((xpm_map_t) Number2, XPM_8_8_8, &img);
      break;
    case 1:
      xpm_map = xpm_load((xpm_map_t) Number1, XPM_8_8_8, &img);
      break;
    case 0:
      xpm_map = xpm_load((xpm_map_t) Number0, XPM_8_8_8, &img);
      break;
    default:
      printf("[WARNING] Invalid countdown number: %d\n", number);
      return;
  }

  draw_xpm(xpm_map, img, vbe_mode_info.XResolution / 2 - img.width / 2, vbe_mode_info.YResolution / 2 - img.height / 2, secondary_video_mem);
  printf("[DEBUG] Countdown: %d\n", number);
}

/**
 * @brief Draws the instructions screen.
 *
 * The main objective of this function is to provide the player with instructions on how to play the game.
 * It draws the instructions for the game, including how to move the snake, pause the game, and return to the main menu.
 */

void draw_instructions() {
  draw_rectangle(0, 0, vbe_mode_info.XResolution, vbe_mode_info.YResolution, 0xDBBB38, secondary_video_mem);

  xpm_image_t img;
  uint8_t *instructions = xpm_load((xpm_map_t) instructions_xpm, XPM_8_8_8, &img);
  draw_xpm(instructions, img, vbe_mode_info.XResolution / 2 - img.width / 2, 100, secondary_video_mem);
  printf("[DEBUG] Instructions drawn\n");

  uint8_t *arrow = xpm_load((xpm_map_t) arrow_xpm, XPM_8_8_8, &img);
  draw_xpm(arrow, img, vbe_mode_info.XResolution / 2 - img.width / 2, 300, secondary_video_mem);
  printf("[DEBUG] Arrow instruction drawn\n");

  uint8_t *pause_instruction = xpm_load((xpm_map_t) pause_instruction_xpm, XPM_8_8_8, &img);
  draw_xpm(pause_instruction, img, vbe_mode_info.XResolution / 2 - img.width / 2, 370, secondary_video_mem);
  printf("[DEBUG] Pause instruction drawn\n");

  uint8_t *back_instruction = xpm_load((xpm_map_t) back_instruction_xpm, XPM_8_8_8, &img);
  draw_xpm(back_instruction, img, 10, vbe_mode_info.YResolution - img.height - 10, secondary_video_mem);
  printf("[DEBUG] Back to main menu drawn\n");

  printf("[DEBUG] Instructions screen drawn\n");
}

/**
 * @brief Sets up the frame buffers for the game.
 *
 * The main objetive of this function is to allocate memory for the main and secondary video buffers,
 * and to set the video memory size based on the current VBE mode.
 *
 * @param mode The VBE mode to be set.
 * @return 0 on success or 1 on failure.
 */

int set_frame_buffers(uint16_t mode) {
  printf("[DEBUG] Setting up frame buffers...\n");

  if (set_video_mem(mode, &main_video_mem)) {
    printf("[ERROR] set_frame_buffers(): error setting video memory\n");
    return 1;
  }

  video_mem_size = vbe_mode_info.XResolution * vbe_mode_info.YResolution * ((vbe_mode_info.BitsPerPixel + 7) / 8);
  printf("[DEBUG] Video memory size: %u bytes\n", video_mem_size);

  secondary_video_mem = (uint8_t *) malloc(video_mem_size);
  if (secondary_video_mem == NULL) {
    printf("[ERROR] Failed to allocate secondary buffer\n");
    return 1;
  }

  printf("[DEBUG] Frame buffers initialized successfully\n");
  return 0;
}

/**
 * @brief Highlights the selected menu option in the main menu screen.
 *
 * Basically, what this function does is to draw a rectangle below the selected menu option,
 * using the function "draw_rectangle", with a specific color and thickness.
 *
 * @param xpm_name The name of the selected option to be highlighted, which can be "start_game", "instructions" or "exit_game".
 */

void handle_main_menu_choice_xpm(const char *xpm_name) {
  const uint16_t line_thickness = 5;
  const uint32_t highlight_color = 0xFF0000;

  const uint16_t start_y = 330;
  const uint16_t instructions_y = 400;
  const uint16_t exit_y = 470;

  xpm_image_t img;

  // printf("[DEBUG] Handling menu choice: %s\n", xpm_name);
  draw_main_menu();

  if (strcmp(xpm_name, "start_game") == 0) {
    xpm_load((xpm_map_t) start_game_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   start_y + img.height + 5, img.width, line_thickness, highlight_color, secondary_video_mem);
    // printf("[DEBUG] Highlighted: Start Game\n");
  }
  else if (strcmp(xpm_name, "instructions") == 0) {
    xpm_load((xpm_map_t) instructions_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   instructions_y + img.height + 5, img.width, line_thickness, highlight_color, secondary_video_mem);
    // printf("[DEBUG] Highlighted: Instructions\n");
  }
  else if (strcmp(xpm_name, "exit_game") == 0) {
    xpm_load((xpm_map_t) exit_game_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   exit_y + img.height + 2, img.width, line_thickness, highlight_color, secondary_video_mem);
    // printf("[DEBUG] Highlighted: Exit Game\n");
  }
  else {
    printf("[WARNING] Unknown menu option: %s\n", xpm_name);
  }
}

/**
 * @brief Highlights the selected menu option in the game over screen.
 *
 * Basically, what this function does is to draw a rectangle below the selected menu option,
 * using the function "draw_rectangle", with a specific color and thickness.
 *
 * @param xpm_name The name of the selected option to be highlighted, which can be "restart_game", "main_menu" or "exit_game".
 */

void handle_game_over_choice_xpm(const char *xpm_name) {
  const uint16_t line_thickness = 5;
  const uint32_t highlight_color = 0xFFFFFF;

  const uint16_t restart_y = 330;
  const uint16_t main_menu_y = 400;
  const uint16_t exit_y = 470;

  xpm_image_t img;

  // printf("[DEBUG] Handling menu choice: %s\n", xpm_name);
  draw_game_over();

  if (strcmp(xpm_name, "restart_game") == 0) {
    xpm_load((xpm_map_t) restart_game_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   restart_y + img.height + 5, img.width, line_thickness, highlight_color, secondary_video_mem);
    // printf("[DEBUG] Highlighted: Restart Game\n");
  }
  else if (strcmp(xpm_name, "main_menu") == 0) {
    xpm_load((xpm_map_t) main_menu_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   main_menu_y + img.height + 5, img.width, line_thickness, highlight_color, secondary_video_mem);
    // printf("[DEBUG] Highlighted: Main Menu\n");
  }
  else if (strcmp(xpm_name, "exit_game") == 0) {
    xpm_load((xpm_map_t) exit_game_go_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   exit_y + img.height + 2, img.width, line_thickness, highlight_color, secondary_video_mem);
    // printf("[DEBUG] Highlighted: Exit Game\n");
  }
  else {
    // printf("[WARNING] Unknown menu option: %s\n", xpm_name);
  }
}

/**
 * @brief Highlights the selected menu option in the game pause screen.
 *
 * Basically, what this function does is to draw a rectangle below the selected menu option,
 * using the function "draw_rectangle", with a specific color and thickness.
 *
 * @param xpm_name The name of the selected option to be highlighted, which can be "continue_game", "restart_game" or "exit_game"(this time, to go back to the main menu).
 */

void handle_game_pause_choice_xpm(const char *xpm_name) {
  const uint16_t line_thickness = 5;
  const uint32_t highlight_color = 0xDBBB38;

  const uint16_t start_y = 330;
  const uint16_t instructions_y = 400;
  const uint16_t exit_y = 470;

  xpm_image_t img;

  printf("[DEBUG] Handling menu choice: %s\n", xpm_name);
  draw_game_pause();

  if (strcmp(xpm_name, "continue_game") == 0) {
    xpm_load((xpm_map_t) continue_game_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   start_y + img.height + 5, img.width, line_thickness, highlight_color, secondary_video_mem);
    printf("[DEBUG] Highlighted: Game Continue\n");
  }
  else if (strcmp(xpm_name, "restart_game") == 0) {
    xpm_load((xpm_map_t) restart_game_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   instructions_y + img.height + 5, img.width, line_thickness, highlight_color, secondary_video_mem);
    printf("[DEBUG] Highlighted: Restart Game\n");
  }
  else if (strcmp(xpm_name, "exit_game") == 0) {
    xpm_load((xpm_map_t) exit_game_xpm, XPM_8_8_8, &img);
    draw_rectangle(vbe_mode_info.XResolution / 2 - img.width / 2,
                   exit_y + img.height + 2, img.width, line_thickness, highlight_color, secondary_video_mem);
    printf("[DEBUG] Highlighted: Exit to Main Menu\n");
  }
  else {
    printf("[WARNING] Unknown menu option: %s\n", xpm_name);
  }
}

// GAME DRAWING FUNCTIONS
/**
 * @brief Draws the game screen.
 *
 * The main objective of this function is to draw the game screen, including the walls, snake, and apple.
 * It first fills the screen with a background color, using the function "draw_rectangle".
 * Then, it calls the functions "draw_walls", "draw_snake" and "draw_apple" to draw the respective elements.
 *
 * @param currentGame Pointer to the current game structure.
 */

void draw_game(const Game *currentGame) {
  draw_rectangle(0, 0, vbe_mode_info.XResolution, vbe_mode_info.YResolution, 0xDBBB38, secondary_video_mem);
  draw_snake(&currentGame->snake);
  draw_apple(currentGame->food.pos.x, currentGame->food.pos.y);
}

/**
 * @brief Draws the apple at the specified position.
 *
 * The main objective of this function is to draw the apple on the game screen, using the XPM image of the apple.
 * It first loads the XPM image of the apple using the function "xpm_load", and then draws it on the screen using the function "draw_xpm".
 *
 * @param x The x-coordinate where the apple will be drawn.
 * @param y The y-coordinate where the apple will be drawn.
 */

void draw_apple(uint16_t x, uint16_t y) {
  // printf("[DEBUG] Drawing apple at (%d, %d)...\n", x, y);

  xpm_image_t img;
  uint8_t *apple_map = xpm_load((xpm_map_t) apple_xpm, XPM_8_8_8, &img);
  if (draw_xpm(apple_map, img, x, y, secondary_video_mem) != 0) {
    printf("[ERROR] Failed to draw apple at (%d, %d)\n", x, y);
    return;
  }

  printf("[DEBUG] Apple drawn at (%d, %d)\n", x, y);
}

/**
 * @brief Draws the snake on the game screen.
 *
 * The main objective of this function is to draw the snake on the game screen, using the XPM image of the snake body.
 * It iterates through each segment of the snake's body and draws it at its respective position using the function "draw_xpm".
 *
 * @param snake Pointer to the snake structure containing its body segments and length.
 */

void draw_snake(const Snake *snake) {

  xpm_image_t head_img, body_img;
  uint8_t *head_map, *body_map;

  switch (snake->dir) {

    case UP:
      head_map = xpm_load((xpm_map_t) snake_head_up_xpm, XPM_8_8_8, &head_img);
      break;

    case DOWN:
      head_map = xpm_load((xpm_map_t) snake_head_down_xpm, XPM_8_8_8, &head_img);
      break;

    case LEFT:
      head_map = xpm_load((xpm_map_t) snake_head_left_xpm, XPM_8_8_8, &head_img);
      break;

    case RIGHT:
      head_map = xpm_load((xpm_map_t) snake_head_right_xpm, XPM_8_8_8, &head_img);
      break;
  }

  body_map = xpm_load((xpm_map_t) snake_body_xpm, XPM_8_8_8, &body_img);

  for (int i = 0; i < snake->length; i++) {
    const Position *pos = &snake->body[i];

    if (i == 0)
      draw_xpm(head_map, head_img, pos->x, pos->y, secondary_video_mem);

    else
      draw_xpm(body_map, body_img, pos->x, pos->y, secondary_video_mem);
  }
}

// MEMORY MANAGEMENT FUNCTIONS

/**
 * @brief Frees the allocated memory for the secondary video buffer.
 *
 * The main objective of this function is to free the memory allocated for the secondary video buffer,
 * which is used for double buffering in the game.
 *
 */

void free_memory() {
  free(secondary_video_mem);
  printf("[DEBUG] Freed secondary_video_mem\n");
}

/**
 * @brief Swaps the main and secondary video buffers.
 *
 * The main objective of this function is to copy the contents of the secondary video buffer to the main video buffer,
 * effectively swapping the buffers for double buffering in the game.
 *
 */

void swap_buffers() {
  memcpy(main_video_mem, secondary_video_mem, video_mem_size);
  // printf("[DEBUG] Buffers swapped\n");
}
