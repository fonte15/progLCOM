#ifndef __KEYBOARD_H
#define __KEYBOARD_H

#include <lcom/lcf.h>

#include "controller/utils.h"
#include "i8042.h"

void (kbc_ih)();

int (keyboard_subscribe_interrupts)(uint8_t *bit_no);

int (keyboard_unsubscribe_interrupts)();

int (kbc_reenable_interrupts)();

int (write_command_KBC)(uint8_t port, uint8_t command);

int (read_command_KBC)(uint8_t port,uint8_t *command);

#endif
