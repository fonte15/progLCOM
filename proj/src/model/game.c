#include "game.h"

#define TILE_SIZE 50
#define SCREEN_WIDTH vbe_mode_info.XResolution
#define SCREEN_HEIGHT vbe_mode_info.YResolution

int calculate_current_score(int seconds_passed) {
  int preview_score = 100 - seconds_passed * 2;
  return (preview_score > 1) ? preview_score : 1;
}

void check_game_main_menu(MainMenuOption *selectedOption) {
  draw_main_menu();
  switch (*selectedOption) {
    case START_GAME:
      handle_main_menu_choice_xpm("start_game");
      break;
    case INSTRUCTIONS:
      handle_main_menu_choice_xpm("instructions");
      break;
    case EXIT:
      handle_main_menu_choice_xpm("exit_game");
      break;
    default:
      printf("Error: invalid selected option in main menu\n");
  }
}

void check_game_over(GameOverOption *selectedOption) {
  draw_game_over();
  switch (*selectedOption) {
    case RESTART_GAME:
      handle_game_over_choice_xpm("restart_game");
      break;
    case MAIN_MENU_SELECTED:
      handle_game_over_choice_xpm("main_menu");
      break;
    case EXIT_GAME:
      handle_game_over_choice_xpm("exit_game");
      break;
    default:
      printf("Error: invalid selected option in game over menu\n");
  }
}

void check_game_pause(GamePaused *selectedOption) {
  draw_game_pause();
  switch (*selectedOption) {
    case CONTINUE_GAME:
      handle_game_pause_choice_xpm("continue_game");
      break;
    case RESTART_GAME_FROM_PAUSE:
      handle_game_pause_choice_xpm("restart_game");
      break;
    case EXIT_TO_MAIN_MENU:
      handle_game_pause_choice_xpm("exit_game");
      break;
    default:
      printf("Error: invalid selected option in main menu\n");
  }
}

int countdown_counter = 0;

void check_game_countdown(Game *game) {
  int tick = countdown_counter / 30;
  draw_game(game);
  if (tick <= 3)
    draw_game_countdown(3 - tick);

  else {
    game->state = RUNNING;
    countdown_counter = 0;
    return;
  }

  countdown_counter++;
}

// FUNCTIONS FOR GAME RENDERING
int check_game_running(Game *currentGame, int counter) {
  if (!currentGame)
    return 1;

  if (counter % 10 == 0)
    move_snake(&currentGame->snake);

  if (check_collision(&currentGame->snake)) {
    currentGame->state = GAME_OVER;
    return 0;
  }

  if (has_eaten(&currentGame->snake, &currentGame->food)) {
    if (currentGame->snake.length < MAX_SNAKE_LENGTH) {
      currentGame->snake.body[currentGame->snake.length] =
        currentGame->snake.body[currentGame->snake.length - 1];

      currentGame->snake.length++;
    }
    else {
      printf("[WARNING] Snake reached maximum length\n");
    }

    spawn_food(&currentGame->food, &currentGame->snake);
  }

  draw_game(currentGame);
  return 0;
}

void init_game_running(Game *g) {
  if (g == NULL)
    return;

  g->state = RUNNING;
  g->score = 0;

  uint16_t start_x = (vbe_mode_info.XResolution / 2) / TILE_SIZE * TILE_SIZE;
  uint16_t start_y = (vbe_mode_info.YResolution / 2) / TILE_SIZE * TILE_SIZE;

  g->snake.length = 3;
  g->snake.dir = RIGHT;

  for (int i = 0; i < g->snake.length; i++) {
    g->snake.body[i].x = start_x - i * TILE_SIZE;
    g->snake.body[i].y = start_y;
  }

  srand(time(NULL));
  g->food.pos.x = (rand() % (vbe_mode_info.XResolution / TILE_SIZE)) * TILE_SIZE;
  g->food.pos.y = (rand() % (vbe_mode_info.YResolution / TILE_SIZE)) * TILE_SIZE;
  g->food.active = true;
}

bool check_collision(const Snake *snake) {
  Position head = snake->body[0];

  if (head.x + TILE_SIZE > SCREEN_WIDTH || head.y + TILE_SIZE > SCREEN_HEIGHT || head.x < 0 || head.y < 0)
    return true;

  for (int i = 1; i < snake->length; ++i)
    if (head.x == snake->body[i].x && head.y == snake->body[i].y)
      return true;

  return false;
}

bool has_eaten(Snake *snake, Food *food) {
  if (!food->active)
    return false;
  Position head = snake->body[0];
  return head.x == food->pos.x && head.y == food->pos.y;
}

void spawn_food(Food *food, const Snake *snake) {
  uint16_t max_cols = (SCREEN_WIDTH / TILE_SIZE) - 2;
  uint16_t max_rows = (SCREEN_HEIGHT / TILE_SIZE) - 2;

  bool valid = false;
  while (!valid) {
    uint16_t col = (rand() % max_cols) + 1;
    uint16_t row = (rand() % max_rows) + 1;

    Position pos = {col * TILE_SIZE, row * TILE_SIZE};
    valid = true;

    // Verifica se a posição colide com o corpo da cobra
    for (int i = 0; i < snake->length; i++) {
      if (snake->body[i].x == pos.x && snake->body[i].y == pos.y) {
        valid = false;
        break;
      }
    }

    if (valid) {
      food->pos = pos;
      food->active = true;
    }
  }
}

void move_snake(Snake *snake) {
  if (snake->length > MAX_SNAKE_LENGTH) {
    printf("[ERROR] move_snake: Snake length exceeds max: %d\n", snake->length);
    snake->length = MAX_SNAKE_LENGTH; // defensiva
  }

  for (int i = snake->length - 1; i > 0; --i) {
    printf("[DEBUG] Moving snake segment %d from (%d, %d) to (%d, %d)\n", i, snake->body[i].x, snake->body[i].y, snake->body[i - 1].x, snake->body[i - 1].y);
    snake->body[i] = snake->body[i - 1];
  }

  Position *head = &snake->body[0];

  switch (snake->dir) {
    case UP: head->y -= TILE_SIZE; break;
    case DOWN: head->y += TILE_SIZE; break;
    case LEFT: head->x -= TILE_SIZE; break;
    case RIGHT: head->x += TILE_SIZE; break;
  }
}

int update_game_state_running(Direction *direction, Game *currentGame) {
  if (direction == NULL)
    return 1;

  switch (scancode) {
    case UP_ARROW_MAKE:
      if (*direction != DOWN)
        *direction = UP;
      break;

    case DOWN_ARROW_MAKE:
      if (*direction != UP)
        *direction = DOWN;
      break;

    case LEFT_ARROW_MAKE:
      if (*direction != RIGHT)
        *direction = LEFT;
      break;

    case RIGHT_ARROW_MAKE:
      if (*direction != LEFT)
        *direction = RIGHT;
      break;

    case P_MAKE:
      currentGame->state = PAUSED;
      return 0;

    default:
      break;
  }

  return 0;
}

int update_game_state_main_menu(MainMenuOption *selectedOption, Game *currentGame) {
  if (selectedOption == NULL || currentGame == NULL) {
    printf("Error: selectedOption is NULL\n");
    return 1;
  }

  switch (scancode) {
    case UP_ARROW_MAKE:
      switch (*selectedOption) {
        case START_GAME:
          *selectedOption = EXIT;
          return 0;
        case INSTRUCTIONS:
          *selectedOption = START_GAME;
          return 0;
        case EXIT:
          *selectedOption = INSTRUCTIONS;
          return 0;
        default:
          printf("Error UP_ARROW: invalid selected option\n");
          return 1;
      }
      break;
    case DOWN_ARROW_MAKE:
      switch (*selectedOption) {
        case START_GAME:
          *selectedOption = INSTRUCTIONS;
          return 0;
        case INSTRUCTIONS:
          *selectedOption = EXIT;
          return 0;
        case EXIT:
          *selectedOption = START_GAME;
          return 0;
        default:
          printf("Error DOWN_ARROW: invalid selected option\n");
          return 1;
      }
      break;
    case ENTER_MAKE:
      switch (*selectedOption) {
        case START_GAME:
          *selectedOption = START_GAME;
          currentGame->state = RUNNING;
          init_game_running(currentGame);
          return 0;
        case INSTRUCTIONS:
          currentGame->state = INSTRUCTIONS_SCREEN;
          return 0;
        case EXIT:
          currentGame->state = SHUTDOWN;
          return 0;
        default:
          printf("Error ENTER_MAKE: invalid selected option\n");
          return 1;
      }
      break;
    default:
      break;
  }
  return 0;
}

int update_game_state_game_over(GameOverOption *selectedOption, Game *currentGame) {
  if (selectedOption == NULL || currentGame == NULL) {
    printf("Error: selectedOption is NULL\n");
    return 1;
  }

  switch (scancode) {
    case UP_ARROW_MAKE:
      switch (*selectedOption) {
        case RESTART_GAME:
          *selectedOption = EXIT_GAME;
          return 0;
        case MAIN_MENU_SELECTED:
          *selectedOption = RESTART_GAME;
          return 0;
        case EXIT_GAME:
          *selectedOption = MAIN_MENU_SELECTED;
          return 0;
        default:
          printf("Error UP_ARROW: invalid selected option\n");
          return 1;
      }
      break;
    case DOWN_ARROW_MAKE:
      switch (*selectedOption) {
        case RESTART_GAME:
          *selectedOption = MAIN_MENU_SELECTED;
          return 0;
        case MAIN_MENU_SELECTED:
          *selectedOption = EXIT_GAME;
          return 0;
        case EXIT_GAME:
          *selectedOption = RESTART_GAME;
          return 0;
        default:
          printf("Error DOWN_ARROW: invalid selected option\n");
          return 1;
      }
      break;
    case ENTER_MAKE:
      switch (*selectedOption) {
        case RESTART_GAME:
          *selectedOption = RESTART_GAME;
          currentGame->state = RUNNING;
          init_game_running(currentGame);
          return 0;
        case MAIN_MENU_SELECTED:
          *selectedOption = RESTART_GAME;
          currentGame->state = MAIN_MENU;
          return 0;
        case EXIT_GAME:
          currentGame->state = SHUTDOWN;
          return 0;
        default:
          printf("Error ENTER_MAKE: invalid selected option\n");
          return 1;
      }
      break;
    default:
      break;
  }
  return 0;
}

int update_game_state_paused(GamePaused *selectedOption, Game *currentGame) {
  if (selectedOption == NULL || currentGame == NULL) {
    printf("Error: selectedOption is NULL\n");
    return 1;
  }

  switch (scancode) {
    case UP_ARROW_MAKE:
      switch (*selectedOption) {
        case CONTINUE_GAME:
          *selectedOption = EXIT_TO_MAIN_MENU;
          return 0;
        case RESTART_GAME_FROM_PAUSE:
          *selectedOption = CONTINUE_GAME;
          return 0;
        case EXIT_TO_MAIN_MENU:
          *selectedOption = RESTART_GAME_FROM_PAUSE;
          return 0;
        default:
          printf("Error UP_ARROW: invalid selected option\n");
          return 1;
      }
      break;
    case DOWN_ARROW_MAKE:
      switch (*selectedOption) {
        case CONTINUE_GAME:
          *selectedOption = RESTART_GAME_FROM_PAUSE;
          return 0;
        case RESTART_GAME_FROM_PAUSE:
          *selectedOption = EXIT_TO_MAIN_MENU;
          return 0;
        case EXIT_TO_MAIN_MENU:
          *selectedOption = CONTINUE_GAME;
          return 0;
        default:
          printf("Error DOWN_ARROW: invalid selected option\n");
          return 1;
      }
      break;
    case ENTER_MAKE:
      switch (*selectedOption) {
        case CONTINUE_GAME:
          currentGame->state = TIMEOUT;
          countdown_counter = 0;
          return 0;
        case RESTART_GAME_FROM_PAUSE:
          currentGame->state = RUNNING;
          init_game_running(currentGame);
          return 0;
        case EXIT_TO_MAIN_MENU:
          currentGame->state = MAIN_MENU;
          return 0;
        default:
          printf("Error ENTER_MAKE: invalid selected option\n");
          return 1;
      }
      break;

    case P_MAKE:
      currentGame->state = RUNNING;
      return 0;

    default:
      break;
  }
  return 0;
}

int update_game_state_instructions(Game *game) {
  draw_instructions();
  if (scancode == ESC_SCANCODE) {
    game->state = MAIN_MENU;
    return 0;
  }
  return 0;
}
