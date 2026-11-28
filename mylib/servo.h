#ifndef SERVO_H
#define SERVO_H
#include "main.h"
typedef struct {
	TIM_HandleTypeDef *htim ;
	uint16_t channel ;
	uint8_t goc ;
} servo ;
void servo_write(servo *sv , uint8_t goc);
long map(long x, long in_min, long in_max, long out_min, long out_max) ;
void servo_init (servo *sv , TIM_HandleTypeDef *htim , uint16_t channel )  ;
#endif
