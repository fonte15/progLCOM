#include <lcom/lcf.h>
#include <lcom/timer.h>

#include <stdint.h>

#include "i8254.h"

int counter = 0;
int hook_id = 0;

int(timer_set_frequency)(uint8_t timer, uint32_t freq) {
  if (freq > TIMER_FREQ || freq < 19)
    return 1;
  uint32_t div = TIMER_FREQ / freq;
  uint8_t msb, lsb;
  util_get_LSB(div, &lsb);
  util_get_MSB(div, &msb);
  uint8_t cw;
  if (timer_get_conf(timer, &cw) != 0)
    return 1;
  uint8_t selectedTimer;
  cw = (cw & 0x0F) | TIMER_LSB_MSB;
  switch (timer) {
    case 0:
      cw |= TIMER_SEL0;
      selectedTimer = TIMER_0;
      break;
    case 1:
      cw |= TIMER_SEL1;
      selectedTimer = TIMER_1;
      break;
    case 2:
      cw |= TIMER_SEL2;
      selectedTimer = TIMER_2;
      break;
    default:
      return 1;
  }

  if (sys_outb(TIMER_CTRL, cw) != 0)
    return 1;
  if (sys_outb(selectedTimer, lsb) != 0)
    return 1;
  if (sys_outb(selectedTimer, msb) != 0)
    return 1;

  printf("Timer %d set to %d Hz\n", timer, freq);
  return 0;
}


int(timer_subscribe_int)(uint8_t *bit_no) {
  if(bit_no == NULL) return 1;
  *bit_no = BIT(hook_id);
  if(sys_irqsetpolicy(TIMER0_IRQ, IRQ_REENABLE, &hook_id) != 0) return 1;
  printf("Timer %d subscribed\n", hook_id);
  return 0;
}

int(timer_unsubscribe_int)() {
  if(sys_irqrmpolicy(&hook_id) != 0) return 1;
  printf("Timer %d unsubscribed\n", hook_id);
  return 0;
}

void(timer_int_handler)() {
  counter++;
}


// The timer_get_conf() function should read the configuration of a timer as described in Subsection 3.3.
// It needs not parse the value read from the status register.
// This function could have been designed as a C API to the Read-Back command, allowing to read the configuration of not only one timer,
// but also of several timers and also the counting values of those timers.
// However, we have decided not to do it because that functionality is seldom needed.

int(timer_get_conf)(uint8_t timer, uint8_t *st) {
  if (st == NULL)
    return 1;
  uint8_t rbc;
  rbc = TIMER_RB_CMD | TIMER_RB_STATUS_ | TIMER_RB_SEL(timer);
  if (sys_outb(TIMER_CTRL, rbc) != 0)
    return 1;
  if (util_sys_inb(TIMER_0 + timer, st))
    return 1;
  return 0;
}

// The timer_display_conf() function should parse the value passed in its second argument, conf,
// which is assumed to be the configuration of the timer specified in its first argument, timer, as returned by the read-back command.
// The third and last argument specifies which field of the i8254 status word must be displayed

int(timer_display_conf)(uint8_t timer, uint8_t st,
                        enum timer_status_field field) {

  union timer_status_field_val timer_status;
  switch (field) {
    case tsf_all:
      timer_status.byte = st;
      break;
    case tsf_initial:
      st = (st >> 4) & 0x03;
      if (st == 1)
        timer_status.in_mode = LSB_only;
      else if (st == 2)
        timer_status.in_mode = MSB_only;
      else if (st == 3)
        timer_status.in_mode = MSB_after_LSB;
      else
        timer_status.in_mode = INVAL_val;
      break;
    case tsf_mode:
      st = (st >> 1) & 0x07;
      if (st == 6)
        timer_status.count_mode = 2;
      else if (st == 7)
        timer_status.count_mode = 3;
      else
        timer_status.count_mode = st;
      break;
    case tsf_base:
      timer_status.bcd = st & TIMER_BCD;
      break;
    default:
      return 1;
  }

  if (timer_print_config(timer, field, timer_status) != 0)
    return 1;
  return 0;
}
