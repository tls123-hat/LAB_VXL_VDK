
#include "global.h"

SystemState system_state = INIT_SYSTEM;
TrafficAutoState traffic_state = AUTO_RED_GREEN;
SystemEvent current_event = EVENT_NONE;

// Thời gian mặc định (Đảm bảo: time_red = time_green + time_amber)
int time_red   = 5;
int time_amber = 2;
int time_green = 3;

int temp_value    = 1;
int road1_counter = 5;
int road2_counter = 3;

int led_buffer[4] = {0, 5, 0, 3};
int index_led     = 0;
