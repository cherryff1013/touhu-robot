#include <nine_grid.h>
#include <stdbool.h>
#include <stdint.h>

#include "encoder.h"
#include "menu_nest/menu.h"
#include "menu_nest_tiny/item_auto_variable.h"
#include "menu_nest_tiny/item_cstr.h"
#include "menu_nest_tiny/item_page_entrance.h"
#include "menu_nest_tiny/item_static_variable.h"
#include "menu_nest_tiny/page_base.h"
#include "menu_nest_tiny/page_hibernate.h"
#include "motor.h"
#include "pid.h"
#include "main.h"

static char state = '0';
uint16_t nine_grid_num = 0;

static void move_w() {
    state = 'w';
    speed_left_top = 50;
    speed_right_top = 50;
    speed_left_bottom = 50;
    speed_right_bottom = 50;
    motor_pid();
}

static void move_s() {
    state = 's';
    speed_left_top = -50;
    speed_right_top = -50;
    speed_left_bottom = -50;
    speed_right_bottom = -50;
    motor_pid();
}

static void move_a() {
    state = 'a';
    speed_left_top = -50;
    speed_right_top = 50;
    speed_left_bottom = 50;
    speed_right_bottom = -50;
    motor_pid();
}

static void move_d() {
    state = 'd';
    speed_left_top = 50;
    speed_right_top = -50;
    speed_left_bottom = -50;
    speed_right_bottom = 50;
    motor_pid();
}

static void move_stop_2() {
    state = '0';
    speed_left_top = 0;
    speed_right_top = 0;
    speed_left_bottom = 0;
    speed_right_bottom = 0;
    PID_Init();
    motor_pid();
}

static volatile uint32_t tick = 0;
static int record_total = 0;
static int target_total = 0;

static int total_ws = 0;
static int total_ad = 0;

void nine_grid_init(void) {
    record_total = 0;
    target_total = 0;

    total_ws = 0;
    total_ad = 0;

    MN_item* tmp = create_item_static_variable("state", &state, TYPE_I8);

    // MN_page_add_item(MN_get_main_page(), item_weight);
    MN_page_add_item(MN_get_main_page(), tmp);
}


void nine_grid_move_ws(int target_diff) {
    total_ws += target_diff;
    record_total = encoder_total_left_top;
    target_total = encoder_total_left_top + target_diff;
    if (target_diff > 0) {
        move_w();
    } else if (target_diff < 0) {
        move_s();
    } else {
        move_stop_2();
    }
}

void nine_grid_move_ad(int target_diff) {
    total_ad += target_diff;
    record_total = encoder_total_left_top;
    target_total = encoder_total_left_top + target_diff;
    if (target_diff > 0) {
        move_d();
    } else if (target_diff < 0) {
        move_a();
    } else {
        move_stop_2();
    }
}

bool nine_grid_detection(void) {
    switch (state) {
        case '0':
            move_stop_2();
            break;
        case 'w':
            if (encoder_total_left_top > target_total) {
                move_stop_2();
            } else {
                move_w();
            }
            break;
        case 's':
            if (encoder_total_left_top < target_total) {
                move_stop_2();
            } else {
                move_s();
            }
            break;
        case 'd':
            if (encoder_total_left_top > target_total) {
                move_stop_2();
            } else {
                move_d();
            }
            break;
        case 'a':
            if (encoder_total_left_top < target_total) {
                move_stop_2();
            } else {
                move_a();
            }
            break;
        default:
            break;
    }
    return state == '0';
}

bool nine_grid_is_moving() {
    return state != '0';
}



void nine_grid_move_to(int target_ad, int target_ws) {
    nine_grid_move_ad(target_ad - total_ad);
    while(nine_grid_is_moving()) HAL_Delay(100);

    nine_grid_move_ws(target_ws - total_ws);
    while (nine_grid_is_moving()) HAL_Delay(100);
}

static int points[][2] = {
    {4500,-1500},
    {-3000,-1000},
    {3000,1500},
    {-6000,0},
    {3000,-2000},
    {0,0}
};

void nine_grid_move_next() {
    static int nine_grid_num = 0;
    static int size = sizeof(points) / sizeof(points[0]);
    nine_grid_move_to(points[nine_grid_num % size][0], points[nine_grid_num % size][1]);
    nine_grid_num++;
    if (nine_grid_num >= size) {
        nine_grid_num = 0;
    }
}

