#include <lcom/lcf.h>

#include <lcom/lab3.h>

#include "i8042.h"
#include "keyboard.h"
#include "timer.c"
#include "utils.h"

#include <stdbool.h>
#include <stdint.h>

extern uint8_t scancode;
extern int sys_inb_count;
extern int counter;

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab3/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab3/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(kbd_test_scan)() {
  int ipc_status, r;
  message msg;
  uint8_t irq_set;

  if (keyboard_subscribe_interrupts(&irq_set) != 0)
    return 1;

  while (scancode != ESC_SCANCODE) { /* You may want to use a different condition */
    /* Get a request message. */
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:                             /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set) { /* subscribed interrupt */
            kbc_ih();
            kbd_print_scancode(!(scancode & BREAK_CODE), scancode == TWO_BYTES ? 2 : 1, &scancode);
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
    else { /* received a standard message, not a notification */
           /* no standard messages expected: do nothing */
    }
  }

  if (keyboard_unsubscribe_interrupts() != 0)
    return 1;

  if (kbd_print_no_sysinb(sys_inb_count) != 0)
    return 1;

  return 0;
}

int(kbd_test_poll)() {
  // Keep polling the status register (0x64) and if OBF is set and AUX is cleared read OB
  while (scancode != ESC_SCANCODE) { // Exit when

    if (read_command_KBC(KBC_OUT_BUF, &scancode) == 0) {
      kbd_print_scancode(!(scancode & BREAK_CODE), scancode == TWO_BYTES ? 2 : 1, &scancode);
    }
  }
  // Must enable interrupts by writing an appropriate KBC command byte
  if(kbc_reenable_interrupts() != 0) return 1;

  printf("\nkbc_reenable_interrupts() succeded!\n");

  // Print the number of sys_inb kernel calls
  if (kbd_print_no_sysinb(sys_inb_count) != 0)
    return 1;

  return 0;
}

int(kbd_test_timed_scan)(uint8_t n) {
  int ipc_status, r;
  message msg;
  uint8_t irq_set_keyboard, irq_set_timer;
  int seconds_passed = 0;
  int timeout = 0;

  if (keyboard_subscribe_interrupts(&irq_set_keyboard) != 0)
    return 1;
  if (timer_subscribe_int(&irq_set_timer) != 0)
    return 1;

  while (scancode != ESC_SCANCODE && !timeout) { /* You may want to use a different condition */
    /* Get a request message. */
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:                                      /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set_keyboard) { /* subscribed interrupt for keyboard*/
            seconds_passed = 0;
            kbc_ih();
            kbd_print_scancode(!(scancode & BREAK_CODE), scancode == TWO_BYTES ? 2 : 1, &scancode);
          }
          else if (msg.m_notify.interrupts & irq_set_timer) { /* subscribed interrupt for timer*/
            timer_int_handler();
            if (counter % 60 == 0)
              ++seconds_passed;
            if (seconds_passed == n) {
              printf("\ntimer_int_handler() timeout! \n");
              timeout = 1;
              break;
            }
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
    else { /* received a standard message, not a notification */
           /* no standard messages expected: do nothing */
    }
  }

  if (keyboard_unsubscribe_interrupts() != 0)
    return 1;
  if (timer_unsubscribe_int() != 0)
    return 1;

  //Print the number of sys_inb kernel calls
  if (kbd_print_no_sysinb(sys_inb_count) != 0)
    return 1;

  return 0;
}
