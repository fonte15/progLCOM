// IMPORTANT: you must include the following line in all your C files
#include <lcom/lcf.h>

#include <lcom/lab5.h>

#include <stdint.h>
#include <stdio.h>

#include "gpu.h"
#include "i8042.h"
#include "keyboard.h"

extern vbe_mode_info_t vbe_mode_info;
extern uint8_t scancode;

// Any header files included below this line should have been created by you

int main(int argc, char *argv[]) {
  // sets the language of LCF messages (can be either EN-US or PT-PT)
  lcf_set_language("EN-US");

  // enables to log function invocations that are being "wrapped" by LCF
  // [comment this out if you don't want/need it]
  lcf_trace_calls("/home/lcom/labs/lab5/trace.txt");

  // enables to save the output of printf function calls on a file
  // [comment this out if you don't want/need it]
  lcf_log_output("/home/lcom/labs/lab5/output.txt");

  // handles control over to LCF
  // [LCF handles command line arguments and invokes the right function]
  if (lcf_start(argc, argv))
    return 1;

  // LCF clean up tasks
  // [must be the last statement before return]
  lcf_cleanup();

  return 0;
}

int(waiting_esc_key)() {
  int ipc_status, r;
  message msg;
  uint8_t irq_set;

  if (keyboard_subscribe_interrupts(&irq_set) != 0)
    return 1;

  while (scancode != ESC_SCANCODE) { /* You may want to use a different condition */
    /* Get a request message. */
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:                             /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set) { /* subscribed interrupt */
            kbc_ih();
            break;
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
    else { /* received a standard message, not a notification */
           /* no standard messages expected: do nothing */
    }
  }

  if (keyboard_unsubscribe_interrupts() != 0)
    return 1;

  return 0;
}

int(video_test_init)(uint16_t mode, uint8_t delay) {

  // Set graphic mode
  if (set_graphic_mode(mode) != 0) {
    printf("video_test_init(): Failed to set graphic mode\n");
    return 1;
  }

  sleep(delay);

  // Go back to text mode
  if (vg_exit() != 0) {
    printf("vg_exit(): Text mode setting failed!\n");
    return 1;
  }

  return 0;
}

int(video_test_rectangle)(uint16_t mode, uint16_t x, uint16_t y,
                          uint16_t width, uint16_t height, uint32_t color) {
  
  if (set_VRAM_frame_buffer(mode) != 0){
    printf("video_test_rectangle(): Failed to set VRAM frame buffer");
    return 1;
  }

  if (set_graphic_mode(mode) != 0) {
    printf("video_test_rectangle(): Failed to set graphic mode\n");
    return 1;
  }

  if(vg_draw_rectangle(x,y,width,height,color) != 0){
    return 1;
  }

  // Go back to text mode
  if(vg_exit() != 0){
    printf("vg_exit(): Text mode setting failed!\n");
    return 1;
  }

  if (set_video_mem(mode) != 0) {
    printf("video_test_init(): Failed to configure VRAM\n");
    return 1;
  }

  if (set_graphic_mode(mode) != 0) {
    printf("video_test_init(): Failed to set graphic mode\n");
    return 1;
  }

  uint32_t parsed_color;
  parse_color(color, &parsed_color);

  for (unsigned i = 0; i < height; i++)
    if (vg_draw_hline(x, y + i, width, color) != 0) {
      vg_exit();
      return 1;
    }

  if (waiting_esc_key() != 0)
    return 1;

  if (vg_exit() != 0) {
    printf("vg_exit(): Text mode setting failed!\n");
    return 1;
  }
  printf("Function exited successfully!\n");
  return 0;
}
int(exitESC)() {
  int ipc_status, r;
  message msg;
  uint8_t irq_set;

  if (keyboard_subscribe_interrupts(&irq_set) != 0)
    return 1;

  while (scancode != ESC_SCANCODE) { /* You may want to use a different condition */
    /* Get a request message. */
    if ((r = driver_receive(ANY, &msg, &ipc_status)) != 0) {
      printf("driver_receive failed with: %d", r);
      continue;
    }
    if (is_ipc_notify(ipc_status)) { /* received notification */
      switch (_ENDPOINT_P(msg.m_source)) {
        case HARDWARE:                             /* hardware interrupt notification */
          if (msg.m_notify.interrupts & irq_set) { /* subscribed interrupt */
            kbc_ih();
            
          }
          break;
        default:
          break; /* no other notifications expected: do nothing */
      }
    }
    else { /* received a standard message, not a notification */
           /* no standard messages expected: do nothing */
    }
  }

  if (keyboard_unsubscribe_interrupts() != 0)
    return 1;

  

  return 0;
}

int(video_test_pattern)(uint16_t mode, uint8_t no_rectangles, uint32_t first, uint8_t step) {
  
  if (set_video_mem(mode) != 0){
    printf("video_test_rectangle(): Failed to set VRAM frame buffer");
    return 1;
  }

  if (set_graphic_mode(mode) != 0) {
    printf("video_test_rectangle(): Failed to set graphic mode\n");
    return 1;
  }

  for(int row = 0; row < no_rectangles; row++){
    
    for(int col = 0; col < no_rectangles; col++){

      uint32_t color = 0;

      uint32_t red = 0;
      uint32_t green = 0;
      uint32_t blue = 0;

      uint32_t red_mask = (1 << vbe_mode_info.RedMaskSize) - 1;
      uint32_t green_mask = (1 << vbe_mode_info.GreenMaskSize) - 1;
      uint32_t blue_mask = (1 << vbe_mode_info.BlueMaskSize) - 1;

      uint32_t red_shift = first >> vbe_mode_info.RedFieldPosition;
      uint32_t green_shift = first >> vbe_mode_info.GreenFieldPosition;
      uint32_t blue_shift = first >> vbe_mode_info.BlueFieldPosition;
        
      if(vbe_mode_info.MemoryModel == 0x04){ //indexed color
        color = (first + (row * no_rectangles + col) * step) % (1 << vbe_mode_info.BitsPerPixel);
      } 

      else if(vbe_mode_info.MemoryModel == 0x06){ //direct color
        red = (red_mask & (red_shift + col * step)) % (1 << vbe_mode_info.RedMaskSize);
        green = (green_mask & (green_shift + col * step)) % (1 << vbe_mode_info.GreenMaskSize);
        blue = (blue_mask & (blue_shift + col * step)) % (1 << vbe_mode_info.BlueMaskSize);
        
        color = (red << vbe_mode_info.RedFieldPosition) | (green << vbe_mode_info.GreenFieldPosition) | (blue << vbe_mode_info.BlueFieldPosition);
      }
      
      if(vg_draw_rectangle(col * (vbe_mode_info.XResolution / no_rectangles), row * (vbe_mode_info.YResolution / no_rectangles), vbe_mode_info.XResolution / no_rectangles, vbe_mode_info.YResolution / no_rectangles, color) != 0){
        vg_exit();
        return 1;
      }
        
    }
  }

  if(exitESC() != 0){
    printf("exitESC(): Failed to exit\n");
    return 1;
  }

  if(vg_exit() != 0){
    printf("vg_exit(): Text mode setting failed!\n");
    return 1;
  }
  return 1;
}

int(video_test_xpm)(xpm_map_t xpm, uint16_t x, uint16_t y) {
  /* To be completed */
  printf("%s(%8p, %u, %u): under construction\n", __func__, xpm, x, y);

  return 1;
}

int(video_test_move)(xpm_map_t xpm, uint16_t xi, uint16_t yi, uint16_t xf, uint16_t yf,
                     int16_t speed, uint8_t fr_rate) {
  /* To be completed */
  printf("%s(%8p, %u, %u, %u, %u, %d, %u): under construction\n",
         __func__, xpm, xi, yi, xf, yf, speed, fr_rate);

  return 1;
}

int(video_test_controller)() {
  /* This year you do not need to implement this */
  printf("%s(): under construction\n", __func__);

  return 1;
}
