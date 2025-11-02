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


#endif
