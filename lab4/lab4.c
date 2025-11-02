// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <stdint.h>
#include <stdio.h>

// Any header files included below this line should have been created by you

#include "mouse.h"
#include "timer.c"

extern int counter_timer;
extern uint8_t packet_byte;
extern state_t st;

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need/ it]
  lcf_trace_calls("/home/lcom/labs/lab4/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab4/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(mouse_test_packet)(uint32_t cnt) {
  if (cnt <= 0) {
    printf("Invalid number of packets\n");
    return 1;
  }

  int ipc_status;
  message msg;
  uint8_t irq_set;

  // subscribe interrupts
  if (mouse_subscribe_interrupts(&irq_set) != 0) {
    printf("\nError subscribing mouse interrupts\n");
    return 1;
  }

  if (mouse_enable_data_reporting() != 0) {
    printf("\nError enabling data reporting\n");
    return 1;
  }

  uint8_t mouse_data[3];
  int counter = 0;

  while (cnt) { /* You may want to use a different condition */
    /* Get a request message. */
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[error] driver_receive failed\n");
      continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:                             /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set) { /* subscribed interrupt */
            // call interrupt handler
            mouse_ih();
            mouse_sync_packet_bytes(&counter, &mouse_data);
            if (counter == 3) {
              struct packet mouse_data_packet;
              construct_packet(&mouse_data_packet, mouse_data);
              mouse_print_packet(&mouse_data_packet);
              counter = 0;
              --cnt;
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
  if (mouse_unsubscribe_interrupts() != 0)
    return 1;
  if (mouse_disable_data_reporting() != 0)
    return 1;

  return 0;
}

int(mouse_test_async)(uint8_t idle_time) {
  if (idle_time <= 0) {
    printf("[error] Invalid idle_time\n");
    return 1;
  }

  int ipc_status;
  message msg;
  uint8_t irq_set_mouse, irq_set_timer;

  // subscribe interrupts
  if (mouse_subscribe_interrupts(&irq_set_mouse) != 0) {
    printf("\nError subscribing mouse interrupts\n");
    return 1;
  }

  if (timer_subscribe_int(&irq_set_timer) != 0) {
    printf("\nError subscribing timer interrupts\n");
    return 1;
  }

  if (mouse_enable_data_reporting() != 0) {
    printf("\nError enabling data reporting\n");
    return 1;
  }

  uint8_t mouse_data[3];
  int counter = 0, seconds_passed = 0, timeout = 0;

  while (!timeout) { /* You may want to use a different condition */
    /* Get a request message. */
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[error] driver_receive failed\n");
      continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:                                   /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set_mouse) { /* subscribed interrupt */
            // call interrupt handler
            seconds_passed = 0;
            mouse_ih();
            mouse_sync_packet_bytes(&counter, &mouse_data);
            if (counter == 3) {
              struct packet mouse_data_packet;
              construct_packet(&mouse_data_packet, mouse_data);
              mouse_print_packet(&mouse_data_packet);
              counter = 0;
            }
          }
          else if (msg.m_notify.interrupts & irq_set_timer) {
            timer_int_handler();
            if (counter_timer % 60 == 0)
              ++seconds_passed;
            if (seconds_passed >= idle_time) {
              printf("[info] timeout triggered!\n");
              timeout = 1;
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
  if (mouse_unsubscribe_interrupts() != 0)
    return 1;
  if (mouse_disable_data_reporting() != 0)
    return 1;

  return 0;
}

int(mouse_test_gesture)(uint8_t x_len, uint8_t tolerance) {

  if (x_len <= 0 || tolerance <= 0) {
    printf("Invalid arguments\n");
    return 1;
  }
  // here essentialy do the same as mouse_test_packet
  int ipc_status;
  message msg;
  uint8_t irq_set;

  if (mouse_subscribe_interrupts(&irq_set) != 0) {
    printf("\nError subscribing mouse interrupts\n");
    return 1;
  }

  if (mouse_enable_data_reporting() != 0) {
    printf("\nError enabling data reporting\n");
    return 1;
  }

  uint8_t mouse_data[3];
  int counter = 0;
  while (st != COMP) { /* Keep receiving packets until drawing is finished */
    /* Get a request message. */
    if (driver_receive(ANY, &msg, &ipc_status) != 0) {
      printf("[error] driver_receive failed\n");
      continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:                             /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set) { /* subscribed interrupt */
            // call interrupt handler
            mouse_ih();
            mouse_sync_packet_bytes(&counter, &mouse_data);
            if (counter == 3) {
              struct packet mouse_data_packet;
              construct_packet(&mouse_data_packet, mouse_data);
              mouse_print_packet(&mouse_data_packet);
              counter = 0;
              state_machine(&mouse_data_packet, tolerance, x_len);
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

  if (mouse_unsubscribe_interrupts() != 0)
    return 1;
  if (mouse_disable_data_reporting() != 0)
    return 1;

  return 0;
}

int(mouse_test_remote)(uint16_t period, uint8_t cnt) {
  /* This year you need not implement this. */
  printf("%s(%u, %u): under construction\n", __func__, period, cnt);
  return 1;
}
