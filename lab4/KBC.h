#ifndef __KBC_H
#define __KBC_H

#include <lcom/lcf.h>

#include "utils.c"
#include "i8042.h"

void (kbc_ih)();

int (kbc_reenable_interrupts)();

int (write_command_KBC)(uint8_t port, uint8_t command);

int (read_command_KBC)(uint8_t port,uint8_t *command);

#endif // __KBC_H
