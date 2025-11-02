#ifndef __MOUSE_H
#define __MOUSE_H

#include <lcom/lcf.h>
#include "i8042.h"

typedef enum { INIT, UP, VERTEX, DOWN, COMP} state_t; // state machine states
typedef enum { LDOWN, RDOWN, MOVE} event_t; // events that the state machine receives

int (mouse_subscribe_interrupts)(uint8_t *bit_no);
int (mouse_unsubscribe_interrupts)();
void (mouse_ih)();
int (mouse_disable_data_reporting)();
void construct_packet (struct packet *packet, uint8_t packet_data[3]);
void mouse_sync_packet_bytes (int *counter, uint8_t (*packet_data)[3]);

int within_tolerance(int value, uint8_t tolerance);
void state_machine(struct packet *packet, uint8_t tolerance, uint8_t x_len);

#endif // __MOUSE_H
