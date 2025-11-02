#ifndef _GPU_H
#define _GPU_H

#include <lcom/lcf.h>

#define VBE_DEFAULT_MODE 0x115

extern vbe_mode_info_t vbe_mode_info;

int (set_graphic_mode)(uint16_t mode);
int (set_video_mem)(uint16_t mode, uint8_t **video_mem);
void parse_color(uint32_t color, uint32_t *parsed_color);
int (draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color, uint8_t *video_mem);
int (draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color, uint8_t *video_mem);
int (paint_pixel)(uint16_t x, uint16_t y, uint32_t color, uint8_t *video_mem);
int(draw_xpm)(uint8_t *xpm_map, xpm_image_t img, uint16_t x, uint16_t y, uint8_t *video_mem);

#endif
