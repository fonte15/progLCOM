#include "mouse.h"

int mouse_hook_id = 3;
uint8_t packet_byte = 0;
state_t st = INIT;
static int x_total = 0;
static int y_total = 0;

int(mouse_subscribe_interrupts)(uint8_t *bit_no) {
  *bit_no = BIT(mouse_hook_id);
  if (sys_irqsetpolicy(MOUSE_IRQ_LINE, IRQ_REENABLE | IRQ_EXCLUSIVE, &mouse_hook_id) != 0)
    return 1;
  return 0;
}

int(mouse_unsubscribe_interrupts)() {
  return sys_irqrmpolicy(&mouse_hook_id);
}

void(mouse_ih)() {
  uint8_t status;
  uint8_t packet_byte_prev;
  // Read the status register
  if (util_sys_inb(KBC_ST_REG, &status) != 0) {
    printf("[KBC_ST_REG ERROR] COULD NOT READ STATUS\n");
    return;
  }

  // Check if the output buffer is full
  if ((status & BIT(0)) == 0) {
    return; // No data available
  }
  // Read the data from the output buffer
  if (util_sys_inb(KBC_OUT_BUF, &packet_byte_prev) != 0) {
    printf("[ERROR] Failed to read byte from output buffer\n");
    return;
  }

  // Check for parity or timeout errors
  if (status & (BIT(7) | BIT(6))) {
    printf("[ERROR] KBC communication error\n");
    return;
  }

  // Check if the data is from the mouse
  if ((status & BIT(5)) == 0) {
    printf("[ERROR] Data byte is not from the mouse\n");
    return;
  }

  packet_byte = packet_byte_prev;
}

int mouse_disable_data_reporting() {
  // mouse config command
  uint8_t status, ack;
  if (util_sys_inb(KBC_ST_REG, &status) != 0) {
    printf("[KBC_ST_REG ERROR] COULD NOT READ STATUS\n");
    return 1;
  }
  if ((status & BIT(1)) != 0) {
    printf("[KBC_ST_REG ERROR] INPUT BUFFER FULL\n");
    return 1;
  }
  if ((status & BIT(7)) != 0) {
    printf("[KBC_ST_REG ERROR] PARITY ERROR\n");
    return 1;
  }
  if ((status & BIT(6)) != 0) {
    printf("[KBC_ST_REG ERROR] TIMEOUT ERROR\n");
    return 1;
  }
  if (sys_outb(KBC_CTRL_REG, MOUSE_CONFIG_CMD) != 0) {
    printf("[KBC_IN_BUF ERROR] COULD NOT WRITE DATA\n");
    return 1;
  }
  if (sys_outb(KBC_CTRL_REG, MOUSE_DIS_CMD) != 0) {
    printf("[KBC_IN_BUF ERROR] COULD NOT WRITE DATA\n");
    return 1;
  }
  if ((status & BIT(0)) != 0) {
    if (util_sys_inb(KBC_OUT_BUF, &ack) != 0) {
      printf("[KBC_OUT_BUF ERROR] COULD NOT READ DATA\n");
      return 1;
    }
    if (ack != 0xFA) {
      printf("[ACK RESPONSE ERROR] ACK MISMATCH\n");
      return 1;
    }
    return 0;
  }

  printf("mouse_disable_data_reporting() failed!\n");
  return 1;
}

void mouse_sync_packet_bytes(int *counter, uint8_t (*packet_data)[3]) {
  if (*counter == 0) {
    if (packet_byte & BIT(3)) {
      (*packet_data)[*counter] = packet_byte;
      (*counter)++;
    }
  }
  else if (*counter > 0 && *counter < 3) {
    (*packet_data)[*counter] = packet_byte;
    (*counter)++;
  }
}

void construct_packet(struct packet *packet, uint8_t packet_data[3]) {
  for (int i = 0; i < 3; i++) {
    packet->bytes[i] = packet_data[i];
  }

  packet->lb = packet_data[0] & MOUSE_LB;
  packet->mb = packet_data[0] & MOUSE_MB;
  packet->rb = packet_data[0] & MOUSE_RB;
  packet->x_ov = packet_data[0] & MOUSE_X_OVERFLOW;
  packet->y_ov = packet_data[0] & MOUSE_Y_OVERFLOW;
  packet->delta_x = (packet_data[0] & MOUSE_X_SIGNAL) ? (0xFF00 | packet_data[1]) : packet_data[1];
  packet->delta_y = (packet_data[0] & MOUSE_Y_SIGNAL) ? (0xFF00 | packet_data[2]) : packet_data[2];
}

int within_tolerance(int value, uint8_t tolerance) {
  return abs(value) <= (int) tolerance;
}

void state_machine(struct packet *packet, uint8_t tolerance, uint8_t x_len) {
  switch (st) {
    case INIT:
      if (packet->lb && !packet->rb && !packet->mb)
        st = UP;
      break;

    case UP:
      if (packet->lb && !packet->rb && !packet->mb) {
        if (packet->delta_x >= -tolerance && packet->delta_y >= -tolerance) {
          x_total += packet->delta_x;
          y_total += packet->delta_y;
        } else {
          st = INIT;
          x_total = y_total = 0;
        }
      } else if (!packet->lb && !packet->rb && !packet->mb) {
        if (x_total >= x_len && abs(y_total) > abs(x_total)) {
          st = VERTEX;
          x_total = y_total = 0;
        } else {
          st = INIT;
          x_total = y_total = 0;
        }
      } else {
        st = INIT;
        x_total = y_total = 0;
      }
      break;

    case VERTEX:
      if (!packet->lb && !packet->rb && !packet->mb) {
        if (!within_tolerance(packet->delta_x, tolerance) || !within_tolerance(packet->delta_y, tolerance))
          st = INIT;
      } else if (!packet->lb && packet->rb && !packet->mb) {
        st = DOWN;
      } else {
        st = INIT;
      }
      break;

    case DOWN:
      if (packet->rb && !packet->lb && !packet->mb) {
        if (packet->delta_x >= -tolerance && packet->delta_y <= tolerance) {
          x_total += packet->delta_x;
          y_total += packet->delta_y;
        } else {
          st = INIT;
          x_total = y_total = 0;
        }
      } else if (!packet->lb && !packet->rb && !packet->mb) {
        if (x_total >= x_len && abs(y_total) > abs(x_total)) {
          st = COMP;
          break;
        } else {
          st = INIT;
          x_total = y_total = 0;
        }
      } else {
        st = INIT;
        x_total = y_total = 0;
      }
      break;

    case COMP:
      break;
  }
  printf("x_total: %d\ny_total: %d\n", x_total, y_total);
}
