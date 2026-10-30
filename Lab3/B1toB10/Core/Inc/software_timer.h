#ifndef INC_SOFTWARE_TIMER_H_
#define INC_SOFTWARE_TIMER_H_

#define TIMER_CYCLE     10
#define NO_OF_TIMERS    4

extern int timer_flag[NO_OF_TIMERS];

void setTimer(int index, int duration_ms);
void timerRun(void);
int isTimerExpired(int index);
#endif
