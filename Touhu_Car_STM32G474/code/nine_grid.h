#ifndef NINE_GRID_H
#define NINE_GRID_H

#include <stdbool.h>
#include <stdint.h>

extern uint16_t nine_grid_num;

void nine_grid_init(void);
void nine_grid_move_ws(int target_diff);
void nine_grid_move_ad(int target_diff);
bool nine_grid_detection(void);
bool nine_grid_is_moving(void);
void nine_grid_move_to(int target_ad, int target_ws);
void nine_grid_move_next();

#endif  // NINE_GRID_H
