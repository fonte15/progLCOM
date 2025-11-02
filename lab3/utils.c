#include <lcom/lcf.h>
#include <stdint.h>

int sys_inb_count = 0;

int(util_get_LSB)(uint16_t val, uint8_t *lsb) {
  if (lsb == NULL)
    return 1;
  *lsb = val & 0xFF; // preserva 8 bits menos significativos
  return 1;
}

int(util_get_MSB)(uint16_t val, uint8_t *msb) {
  if (msb == NULL)
    return 1;
  *msb = val >> 8; // preserva 8 bits mais significativos
  return 1;
}

int(util_sys_inb)(int port, uint8_t *value) {
  if (value == NULL)
    return 1;
  uint32_t val;
  int ret = sys_inb(port, &val);
  *value = 0xFF & val;
#ifdef LAB3
  sys_inb_count++;
#endif
  return ret;
}
