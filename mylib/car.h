#ifndef INC_CAR_H_
#define INC_CAR_H_

#include "main.h"

typedef struct {
    GPIO_TypeDef* IN1_port;
    uint16_t      IN1_pin;
    GPIO_TypeDef* IN2_port;
    uint16_t      IN2_pin;
    TIM_HandleTypeDef* tim;
    uint32_t           tim_chanel;
} Motor_TypeDef;

typedef enum {
    MOTOR_STOP,
    MOTOR_CW,
    MOTOR_CCW
} MotorState;

typedef enum {
    CAR_STOP_STATE,
    CAR_FORWARD_STATE,
    CAR_BACKWARD_STATE,
    CAR_LEFT_STATE,
    CAR_RIGHT_STATE
} CarState;

// --- KHAI BÁO CÁC HÀM CÔNG KHAI ---
void car_init(TIM_HandleTypeDef *htim);
void car_control(CarState car_state, uint8_t speed);
void motor_control(Motor_TypeDef *motor, MotorState state, uint8_t speed);
#endif 
