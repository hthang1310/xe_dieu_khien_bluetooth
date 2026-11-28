#include "servo.h"
long map(long x, long in_min, long in_max, long out_min, long out_max) {
  return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}
void servo_write(servo *sv , uint8_t goc){
	// goc: 0->180 ;
// arr : 500-2500 ;
uint16_t CRR = map(goc , 0 , 180 , 500 , 2500 );
	switch (sv->channel ) {
		case TIM_CHANNEL_1 :{
	sv->htim->Instance->CCR1 = CRR;
			break ;
	}
		case TIM_CHANNEL_2 :{
	sv->htim->Instance->CCR2 = CRR;
			break ;
	}
		case TIM_CHANNEL_3 :{
	sv->htim->Instance->CCR3 = CRR;
			break ;
	}
		case TIM_CHANNEL_4 :{
	sv->htim->Instance->CCR4 = CRR;
			break ;
	}
}
}
void servo_init (servo *sv , TIM_HandleTypeDef *htim , uint16_t channel ) 
{
	sv->htim = htim ;
	sv->channel = channel ;
	HAL_TIM_PWM_Start(htim,channel);
}