#include "keyboard.h"

int keyboard_hook_id = 1;
uint8_t scancode = 0;

int(keyboard_subscribe_interrupts)(uint8_t *bit_no) {
  if (bit_no == NULL)
    return 1;
  *bit_no = BIT(keyboard_hook_id);
  if (sys_irqsetpolicy(KBC_IRQ_LINE, IRQ_REENABLE | IRQ_EXCLUSIVE, &keyboard_hook_id) != 0)
    return 1;
  printf("Keyboard %d subscribed\n", keyboard_hook_id);
  return 0;
}

int(keyboard_unsubscribe_interrupts)() {
  if (sys_irqrmpolicy(&keyboard_hook_id) != 0)
    return 1;
  printf("Keyboard %d unsubscribed\n", keyboard_hook_id);
  return 0;
}

void(kbc_ih)() {

  // 1º - lê o estado do kbc
  uint8_t status, scancode_preview;
  if (util_sys_inb(KBC_ST_REG, &status) != 0)
    return;

  // 2º - analisa estado
  if ((status & BIT(0)) == 0) // output vazio
    return;

  if (util_sys_inb(KBC_OUT_BUF, &scancode_preview) != 0) { // lê o scancode
    printf("[ERROR] Failed to read scancode\n");
  }
  
  if (status & (BIT(7) | BIT(6))) { // erro de paridade ou timeout
    printf("[ERROR] KBC communication error\n");
    return;
  }
  
  scancode = scancode_preview;

}

int(kbc_reenable_interrupts)() {

  uint8_t command;

  // Use KBC command 0x20, which must be written to 0x64
  if (write_command_KBC(KBC_CMD_REG, KBC_READ_CMD) != 0) {
    return 1;
  }
  // Use KBC command 0x60, which must be written to 0x64
  if (read_command_KBC(KBC_OUT_BUF, &command) != 0) {
    return 1;
  }
  // enable interrupt on OBF, from keyboard
  command = command | (BIT(0));

  // now we write the new configuration to the controller
  if (write_command_KBC(KBC_CMD_REG, KBC_OUT_BUF) != 0) {
    return 1;
  }
  if (write_command_KBC(KBC_OUT_BUF, command) != 0) {
    return 1;
  }

  return 0;
}

int(write_command_KBC)(uint8_t port, uint8_t command) {
  uint8_t kb_status;
  int attemps = 3;
  while (attemps) {

    if (util_sys_inb(KBC_CMD_REG, &kb_status) != 0) {
      printf("Status not available\n");
      return 1;
    }

    // check if input buffer is full
    if ((kb_status & BIT(1)) == 0) {
      if (sys_outb(port, command) != 0) {
        return 1;
      }
      return 0;
    }

    attemps--;
    tickdelay(micros_to_ticks(DELAY_US));
  }

  return 1;
}

int(read_command_KBC)(uint8_t port, uint8_t *command) {
  int attemps = 5;
  while (attemps) {
    uint8_t status;
    if (util_sys_inb(KBC_ST_REG, &status) != 0)
      return 1;

    // 2º - analisa estado
    if ((status & BIT(0))) // output cheio
      util_sys_inb(port, command);

    if ((status & BIT(0)) != 0) {
      if (status & (BIT(7) | BIT(6))) { // erro de paridade ou timeout
        printf("[ERROR] KBC communication error\n");
        return 1;
      }

      if (util_sys_inb(KBC_OUT_BUF, &scancode) != 0) { // lê o scancode
        printf("[ERROR] Failed to read scancode\n");
        return 1;
      }
      return 0;
    }

    tickdelay(micros_to_ticks(DELAY_US));
    attemps--;
  }
  return 1;
}
