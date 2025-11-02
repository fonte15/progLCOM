#include "gpu.h"

vbe_mode_info_t vbe_mode_info;
uint8_t *video_mem;

int(set_graphic_mode)(uint16_t mode) {
  reg86_t reg86;
  memset(&reg86, 0, sizeof(reg86));
  reg86.ah = 0x4F;
  reg86.al = 0x02;
  reg86.intno = 0x10;
  reg86.bx = mode | BIT(14);
  if (sys_int86(&reg86) != 0) {
    printf("set_graphic_mode(): Graphic mode setting failed\n");
    return 1;
  }
  return 0;
}

int(set_VRAM_frame_buffer)() {
 
  struct minix_mem_range mr;
  unsigned int bytes_per_pixel = (vbe_mode_info.BitsPerPixel + 7) / 8; // minimum number of bytes needed
  unsigned int frame_buffer = vbe_mode_info.XResolution * vbe_mode_info.YResolution * bytes_per_pixel;
  int r;

  memset(&vbe_mode_info, 0, sizeof(vbe_mode_info));
  vbe_get_mode_info(mode, vbe_mode_info);
  /* Allow memory mapping */
  mr.mr_base = vbe_mode_info.PhysBasePtr
  mr.mr_limit = mr.mr_base + frame_buffer;

  if (0 != (r = sys_privctl(SELF, SYS_PRIV_ADD_MEM, &mr)))
    panic("sys_privctl (ADD_MEM) failed: %d\n", r);

  /* Map memory */

  video_mem = vm_map_phys(SELF, (void *) mr.mr_base, frame_buffer);

  if (video_mem == MAP_FAILED)
    panic("couldn't map video memory");

  return 0;
}

void parse_color(uint32_t color, uint32_t *parsed_color) {
  if (vbe_mode_info.BitsPerPixel == 32)
    *parsed_color = color;
  else
    *parsed_color = color & (BIT(vbe_mode_info.BitsPerPixel) - 1);
}

int(vg_draw_hline)(uint16_t x, uint16_t y, uint16_t len, uint32_t color) {
  for (int i = 0; i < len; i++)
    if (vg_paint_pixel(x + i, y, color) != 0)
      return 1;
  return 0;
}

int(vg_paint_pixel)(uint16_t x, uint16_t y, uint32_t color) {
  if (x >= vbe_mode_info.XResolution || y >= vbe_mode_info.YResolution)
    return 1;

  unsigned bytesPerPixel = (vbe_mode_info.BitsPerPixel + 7) / 8;

  unsigned int pixel_index = (vbe_mode_info.XResolution * y + x) * bytesPerPixel;

  if (memcpy(&video_mem[pixel_index], &color, bytesPerPixel) == NULL)
    return 1;

  return 0;
}

int (vg_draw_rectangle)(uint16_t x, uint16_t y, uint16_t width, uint16_t height, uint32_t color) {
  for(unsigned i = 0; i < height ; i++)
    if (vg_draw_hline(x, y+i, width, color) != 0) {
      vg_exit();
      return 1;
    }
  return 0;
}

int(vg_draw_xpm)(uint8_t *xpm_map, xpm_image_t img, uint16_t x, uint16_t y) {
  if (x + img.width > vbe_mode_info.XResolution || y + img.height > vbe_mode_info.YResolution)
    return 1; // image would overflow screen

  uint8_t bytes_per_pixel = (vbe_mode_info.BitsPerPixel + 7) / 8;

  for (uint16_t row = 0; row < img.height; row++) {
    for (uint16_t col = 0; col < img.width; col++) {
      uint32_t screen_index = ((y + row) * vbe_mode_info.XResolution + (x + col)) * bytes_per_pixel;
      uint32_t image_index = (row * img.width + col) * bytes_per_pixel;

      // Copy pixel from image to video memory
      memcpy((uint8_t *)video_mem + screen_index, (uint8_t *)xpm_map + image_index, bytes_per_pixel);
    }
  }

  return 0;
}
