#ifndef _LCOM_I8042_H_
#define _LCOM_I8042_H_

#define KBC_IRQ_LINE 1

#define KBC_ST_REG 0x64
#define KBC_CMD_REG 0x64
#define KBC_OUT_BUF 0x60
#define KBC_READ_CMD 0x20

#define ESC_SCANCODE 0x81
#define BREAK_CODE BIT(7)
#define TWO_BYTES 0xE0

#define DELAY_US 20000

// LAST BYTES OF SCANCODES OF ARROWS

#define UP_ARROW_MAKE 0x48
#define RIGHT_ARROW_MAKE 0x4D
#define LEFT_ARROW_MAKE 0x4B
#define DOWN_ARROW_MAKE 0x50
#define ENTER_MAKE 0x1C
#define P_MAKE 0x19
#define I_MAKE 0x17
#define ESC_MAKE 0x01


#endif
