#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#define KBC_IRQ_LINE 1

#define KBC_ST_REG 0x64
#define KBC_CMD_REG 0x64
#define KBC_OUT_BUF 0x60
#define KBC_IN_BUF 0x60
#define KBC_CTRL_REG 0x64
#define KBC_READ_CMD 0x20

#define ESC_SCANCODE 0x81
#define BREAK_CODE BIT(7)
#define TWO_BYTES 0xE0

#define DELAY_US 20000

// MOUSE COMMANDS

#define MOUSE_IRQ_LINE 12
#define MOUSE_CONFIG_CMD 0xD4
#define MOUSE_DIS_CMD 0xF5
#define MOUSE_LB            BIT(0)
#define MOUSE_RB            BIT(1)
#define MOUSE_MB            BIT(2)
#define FIRST_BYTE          BIT(3)
#define MOUSE_X_SIGNAL      BIT(4)
#define MOUSE_Y_SIGNAL      BIT(5)
#define MOUSE_X_OVERFLOW    BIT(6)
#define MOUSE_Y_OVERFLOW    BIT(7)


#endif
