#ifndef ARROW_GIVER_H
#define ARROW_GIVER_H

#include "main.h"

typedef enum arrow_giver_state { UNINIT = 0, INITING, IDLE, PUSH, PUSH_COMPLETE, PULL, TURN } arrow_giver_state_t;
///////////
extern volatile int arrow_giver_recv_cnt;
void arrow_giver_check_receive(char ch);
int arrow_giver_check_push();
int arrow_giver_check_turn();
////////////
void arrow_giver_push();
void arrow_giver_pull();
void arrow_giver_turn_clockwise();
void arrow_giver_turn_counterclockwise();
void arrow_giver_init();
void arrow_giver_update_tick();
arrow_giver_state_t arrow_giver_get_state();

#endif  // ARROW_GIVER_H

