#include "arrow_counter.h"

#include <stdbool.h>

#include "hx711.h"
#include "stm32g4xx_hal.h"
#include "string.h"
#include "usart.h"

// static int last_steady_weight = 0;

// #define WEIGHT_RING_SIZE (10)
// #define WEIGHT_RING_CAPACITY (WEIGHT_RING_SIZE - 1)

// static float weight_ring_buffer[WEIGHT_RING_SIZE] = {0};
// static int weight_ring_head = 0, weight_ring_tail = 0;
// static float weight_ring_sum = 0;
// static bool not_steady_flag = false;

// static bool is_full()
// {
//     return (weight_ring_tail + 1) % WEIGHT_RING_SIZE == weight_ring_head;
// }

// static bool is_empty()
// {
//     return weight_ring_tail == weight_ring_head;
// }

// static void weight_ring_pop()
// {
//     if (!is_empty())
//     {
//         weight_ring_sum -= weight_ring_buffer[weight_ring_head];
//         weight_ring_head = (weight_ring_head + 1) % WEIGHT_RING_SIZE;
//     }
// }

// static void weight_ring_add(float weight)
// {
//     if (is_full())
//     {
//         weight_ring_pop();
//     }
//     weight_ring_buffer[weight_ring_tail] = weight;
//     weight_ring_sum += weight;
//     weight_ring_tail = (weight_ring_tail + 1) % WEIGHT_RING_SIZE;
// }

// static float weight_ring_average()
// {
//     if (is_empty())
//         return 0.f;
//     return weight_ring_sum / (WEIGHT_RING_CAPACITY);
// }

// static bool weight_ring_is_steady()
// {
//     static const float steady_threshold = 10.f;

//     if (!is_full())
//         return false;
//     float weight_max = -1000000.f;
//     float weight_min = 1000000.f;

//     for (int i = 0; i < WEIGHT_RING_CAPACITY; i++)
//     {
//         float weight = weight_ring_buffer[(weight_ring_head + i) % WEIGHT_RING_SIZE];
//         if (weight > weight_max)
//         {
//             weight_max = weight;
//         }
//         if (weight < weight_min)
//         {
//             weight_min = weight;
//         }
//     }

//     return (weight_max - weight_min) < steady_threshold;
// }

// void arrow_counter_reset(void)
// {
//     HX711_set_zero();
//     last_steady_weight = 0;
//     weight_ring_sum = 0;
//     weight_ring_head = 0;
//     weight_ring_tail = 0;
//     while (!is_full())
//     {
//         weight_ring_add(last_steady_weight);
//     }
// }

// static int change_cnt = 0;

// void arrow_counter_init(void)
// {
//     arrow_counter_reset();
// }

// static void on_arrow_count_change()
// {
//     HAL_UART_Transmit(&huart1, (uint8_t *)"HIT\n", strlen("HIT\n"), 50);
//     // change_cnt++;
// }

// void arrow_counter_detect(void)
// {
//     float current_weight = HX711_get_weight();
//     weight_ring_add(current_weight);
//     static bool menu_once_flag = false;
//     if (!weight_ring_is_steady())
//     {
//         not_steady_flag = true;
//         return;
//     }
//     float average_weight = weight_ring_average();
//     if (not_steady_flag)
//     {
//         not_steady_flag = false;
//         static const float arrow_add_threshold = 35.f;
//         if (average_weight > last_steady_weight + arrow_add_threshold)
//         {
//             on_arrow_count_change();
//         }
//     }
//     last_steady_weight = average_weight;
// }

#include "arrow_counter.h"

#include <stdbool.h>

#include "hx711.h"
#include "menu_nest/menu.h"
#include "menu_nest_tiny/item_auto_variable.h"
#include "menu_nest_tiny/item_cstr.h"
#include "menu_nest_tiny/item_page_entrance.h"
#include "menu_nest_tiny/item_static_variable.h"
#include "menu_nest_tiny/page_base.h"
#include "menu_nest_tiny/page_hibernate.h"

static int last_steady_weight = 0;

#define WEIGHT_RING_SIZE (10)
#define WEIGHT_RING_CAPACITY (WEIGHT_RING_SIZE - 1)

static float weight_ring_buffer[WEIGHT_RING_SIZE] = {0};
static int weight_ring_head = 0, weight_ring_tail = 0;
static float weight_ring_sum = 0;
static bool not_steady_flag = false;

static bool is_full()
{
    return (weight_ring_tail + 1) % WEIGHT_RING_SIZE == weight_ring_head;
}

static bool is_empty()
{
    return weight_ring_tail == weight_ring_head;
}

static void weight_ring_pop()
{
    if (!is_empty())
    {
        weight_ring_sum -= weight_ring_buffer[weight_ring_head];
        weight_ring_head = (weight_ring_head + 1) % WEIGHT_RING_SIZE;
    }
}

static void weight_ring_add(float weight)
{
    if (is_full())
    {
        weight_ring_pop();
    }
    weight_ring_buffer[weight_ring_tail] = weight;
    weight_ring_sum += weight;
    weight_ring_tail = (weight_ring_tail + 1) % WEIGHT_RING_SIZE;
}

static float weight_ring_average()
{
    if (is_empty())
        return 0.f;
    return weight_ring_sum / (WEIGHT_RING_CAPACITY);
}

static bool weight_ring_is_steady()
{
    static const float steady_threshold = 10.f;

    if (!is_full())
        return false;
    float weight_max = -1000000.f;
    float weight_min = 1000000.f;

    for (int i = 0; i < WEIGHT_RING_CAPACITY; i++)
    {
        float weight = weight_ring_buffer[(weight_ring_head + i) % WEIGHT_RING_SIZE];
        if (weight > weight_max)
        {
            weight_max = weight;
        }
        if (weight < weight_min)
        {
            weight_min = weight;
        }
    }

    return (weight_max - weight_min) < steady_threshold;
}

void arrow_counter_reset(void)
{
    HX711_set_zero();
    last_steady_weight = 0;
    weight_ring_sum = 0;
    weight_ring_head = 0;
    weight_ring_tail = 0;
    while (!is_full())
    {
        weight_ring_add(last_steady_weight);
    }
}

static int change_cnt = 0;

void arrow_counter_init(void)
{
    arrow_counter_reset();

    MN_page_add_item(MN_get_main_page(), create_item_static_variable("arrowCnt", &change_cnt, TYPE_I32));
    MN_page_add_item(MN_get_main_page(), create_item_static_variable("notSteady", &not_steady_flag, TYPE_BOOL));
}

static void on_arrow_count_change()
{
    change_cnt++;
    HAL_UART_Transmit(&huart1, (uint8_t *)"HIT\n", strlen("HIT\n"), 50);
    // HAL_UART_Transmit(&huart1, (uint8_t *)"HIT\n", strlen("HIT\n"), 50);
    // HAL_UART_Transmit(&huart1, (uint8_t *)"HIT\n", strlen("HIT\n"), 50);
    // HAL_UART_Transmit(&huart1, (uint8_t *)"HIT\n", strlen("HIT\n"), 50);
    // HAL_UART_Transmit(&huart1, (uint8_t *)"HIT\n", strlen("HIT\n"), 50);
}

void arrow_counter_detect(void)
{
    float current_weight = HX711_get_weight();
    weight_ring_add(current_weight);
    static bool menu_once_flag = false;
    if (!menu_once_flag)
    {
        MN_page_add_item(MN_get_main_page(), create_item_auto_variable("weight", &current_weight, TYPE_F32));
        menu_once_flag = true;
    }
    else
    {
        refresh_item_auto_variable("mainPage", "weight", &current_weight, TYPE_F32);
    }
    if (!weight_ring_is_steady())
    {
        not_steady_flag = true;
        return;
    }
    float average_weight = weight_ring_average();
    if (not_steady_flag)
    {
        not_steady_flag = false;
        static const float arrow_add_threshold = 35.f;
        if (average_weight > last_steady_weight + arrow_add_threshold)
        {
            on_arrow_count_change();
        }
    }
    last_steady_weight = average_weight;
}
