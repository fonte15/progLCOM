#ifndef _GPU_H
#define _GPU_H

#include <lcom/lcf.h>

vbe_mode_info_t vbe_mode_info;
static void *video_mem; /* frame-buffer VM address (static global variable*/

int (set_graphic_mode)(uint16_t mode);
int(set_VRAM_frame_buffer)();
int(vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color);
int(vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color);
int(vg_draw_pixel)(uint16_t x, uint16_t y, uint32_t color);

#endif
