/**
 * @file proj.c
 * @brief Main file for the Snake game project.
 *
 * This file contains the main function, game initialization, and state handling logic.
 * It sets up the video mode, subscribes to keyboard and timer interrupts, and manages
 * the game state transitions.
 */
#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdbool.h>
#include <stdint.h>

// PROJECT INCLUDE PATHS
#include "controller/keyboard/keyboard.h"
#include "controller/timer/i8254.h"
#include "controller/video/gpu.h"
#include "model/game.h"
#include "view/view.h"

// EXTERN GLOBAL VARIABLES
extern int counter;

/**
 * @brief Entry point for the game project.
 */
int main(int argc, char *argv[]) {
  lcf_set_language("EN-US");
  lcf_trace_calls("/home/lcom/labs/proj/src/debug/trace.txt");
  lcf_log_output("/home/lcom/labs/proj/src/debug/output.txt");
  if (lcf_start(argc, argv))
    return 1;
  lcf_cleanup();

  return 0;
}

/**
 * @brief Initializes the video mode, frame buffers, and subscribes timer/keyboard interrupts.
 * 
 * @param irq_set_keyboard Pointer to store the keyboard IRQ bitmask.
 * @param irq_set_timer Pointer to store the timer IRQ bitmask.
 * @return 0 on success, non-zero on failure.
 */
int constructor(uint8_t *irq_set_keyboard, uint8_t *irq_set_timer) {

  // VIDEO MODE FOR GAME
  uint16_t mode = 0x115;

  // GPU SETUP
  if (set_frame_buffers(mode) != 0) {
    printf("Error setting frame buffers\n");
    return 1;
  }
  if (set_graphic_mode(mode) != 0) {
    printf("Error setting graphic mode\n");
    return 1;
  }

  // SUBSCRIBE INTERRUPTS FOR TIMER AND KBD
  if (keyboard_subscribe_interrupts(irq_set_keyboard) != 0) {
    printf("Error subscribing keyboard interrupts\n");
    return 1;
  }
  if (timer_subscribe_int(irq_set_timer) != 0) {
    printf("Error subscribing timer interrupts\n");
    return 1;
  }
  
  printf("keyboard_subscribe_interrupts(): %d\n", *irq_set_keyboard);
  printf("timer_subscribe_int(): %d\n\n", *irq_set_timer);

  return 0;
}

/**
 * @brief Cleans up resources, unsubscribes interrupts and exits video mode.
 * 
 * @return 0 on success, non-zero on failure.
 */
int destructor() {
  if (vg_exit() != 0) {
    printf("Error exiting graphic mode\n");
    return 1;
  }

  if (timer_unsubscribe_int() != 0) {
    printf("Error unsubscribing timer interrupts\n");
    return 1;
  }
  if (keyboard_unsubscribe_interrupts() != 0) {
    printf("Error unsubscribing keyboard interrupts\n");
    return 1;
  }

  free_memory();
  return 0;
}

/**
 * @brief Handles logic depending on the current game state.
 * 
 * @param currentGame Pointer to the current game instance.
 * @param selectedOptionMainMenu Currently selected menu option.
 * @param selectedOptionGameOver Currently selected game over option.
 * @param selectedOptionPaused Currently selected pause option.
 * @return 0 on success, non-zero on failure.
 */
int handle_game_state(Game *currentGame, MainMenuOption *selectedOptionMainMenu, GameOverOption *selectedOptionGameOver, GamePaused *selectedOptionPaused) {
  // INPUT SANITIZER
  if (currentGame == NULL) {
    printf("handle_game_state: Error: currentGame is NULL\n");
    return 1;
  }

  // GAME STATE HANDLING
  switch (currentGame->state) {
    case MAIN_MENU:
      if (update_game_state_main_menu(selectedOptionMainMenu, currentGame) != 0) {
        printf("handle_game_state: Error handling main menu state\n");
        return 1;
      }
      break;
    case RUNNING:
      if (update_game_state_running(&currentGame->snake.dir, currentGame) != 0) {
        printf("handle_game_state: Error handling running state\n");
        return 1;
      }
      break;
    case PAUSED:
      if( update_game_state_paused(selectedOptionPaused, currentGame) != 0) {
        printf("handle_game_state: Error handling paused state\n");
        return 1;
      }
      break;
    case TIMEOUT:
      check_game_countdown(currentGame);
      break;
    case INSTRUCTIONS_SCREEN:
      if(update_game_state_instructions(currentGame) != 0) {
        printf("handle_game_state: Error handling instructions screen state\n");
        return 1;
      }
      break;
    case GAME_OVER:
      if (update_game_state_game_over(selectedOptionGameOver, currentGame) != 0) {
        printf("handle_game_state_game_over: Error handling game over state\n");
        return 1;
      }
      break;
    case SHUTDOWN:
      break;
    default:
      printf("handle_game_state: Error: invalid game state\n");
      printf("handle_game_state: Game state: %d\n", currentGame->state);
      return 1;
  }
  return 0;
}

/**
 * @brief Main game loop that handles interrupts and state transitions.
 * 
 * @param argc Argument count.
 * @param argv Argument vector.
 * @return 0 on success, non-zero on failure.
 */
int(proj_main_loop)(int argc, char *argv[]) {

  int ipc_status, seconds_passed = 0;
  message msg;
  uint8_t irq_set_keyboard, irq_set_timer;

  // GAME CONFIGp
  Game currentGame;
  MainMenuOption selectedOptionMainMenu = START_GAME;
  GameOverOption selectedOptionGameOver = RESTART_GAME;
  GamePaused selectedOptionPaused = CONTINUE_GAME;
  currentGame.score = 0;
  currentGame.state = MAIN_MENU;  

  // GAME / INTERRUPTION HANDLING
  if (constructor(&irq_set_keyboard, &irq_set_timer) != 0)
    return destructor();

  while (currentGame.state != SHUTDOWN) {

    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("Error");
      continue;
    }

    if (is_ipc_notify(ipc_status)) {
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:
          if (msg.m_notify.interrupts & irq_set_timer) {
            // printf("\n[DEBUG] TIMER INTERRUPT\n");
            // ALTERNATIVAS:
            //      1º - DESTA MANEIRA, OU SEJA, CHAMAR SWAP BUFFERS SEM LIMPAR SECONDARY_VIDEO_MEM E APENAS RENDERIZAR APENAS QUANDO NECESSÁRIO
            //           (MAIS ORIMIZADO, MAS MENOS ORGANIZAÇAO DE CODIGO E MAIS FUNCTION CALLS)
            //      2º - LIMPAR SECONDARY_VIDEO_MEM EM SWAP BUFFERS E DESENHAR OUTRA VEZ O FRAME A CADA TIMER INTERRUPT
            //           (MENOS OTIMIZADO, MAIS ORGANIZAÇAO DE CODIGO E SIMPLES)

            timer_int_handler(); 

            if (counter % 2 == 0) {
              switch (currentGame.state) {
                case MAIN_MENU:
                  check_game_main_menu(&selectedOptionMainMenu);
                  break;
                case RUNNING:
                  check_game_running(&currentGame, counter);
                  break;
                case PAUSED:
                  check_game_pause(&selectedOptionPaused);
                  break;
                case TIMEOUT:
                  check_game_countdown(&currentGame);
                  break;
                case INSTRUCTIONS_SCREEN:
                  update_game_state_instructions(&currentGame);
                  break;  
                case GAME_OVER:
                  check_game_over(&selectedOptionGameOver);
                  break;
                case SHUTDOWN:
                  break;
                default:
                  printf("Error: invalid game state\n");
                  return 1;
              }

              swap_buffers(); 
            }

            if (counter % 60 == 0) {
              seconds_passed++;
            }
          }
          if (msg.m_notify.interrupts & irq_set_keyboard) {
            kbc_ih();
            if (handle_game_state(&currentGame, &selectedOptionMainMenu, &selectedOptionGameOver, &selectedOptionPaused) != 0) {
              printf("kbc_ih(): Error handling game state\n");
              return 1;
            }
          }
      }
    }
  }

  printf("Exiting game...\n");
  printf("Game state: %d\n", currentGame.state);

  // SHUTDOWN HANDLING
  if (destructor() != 0) {
    printf("Error during destructor\n");
    return 1;
  }

  return 0;
}
