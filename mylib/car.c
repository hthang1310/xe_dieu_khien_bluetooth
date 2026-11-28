#include "car.h"

// --- KHAI BÁO BI?N N?I B? ---
static Motor_TypeDef motor_left;
static Motor_TypeDef motor_right;

// --- CÁC HÀM N?I B? (PRIVATE) ---
static void pwm_set_duty(TIM_HandleTypeDef *tim, uint32_t chanel, uint8_t duty)
{
    uint16_t ccr = (uint16_t)duty * (tim->Instance->ARR) / 100;
    switch(chanel)
    {
        case TIM_CHANNEL_1: tim->Instance->CCR1 = ccr; break;
        case TIM_CHANNEL_2: tim->Instance->CCR2 = ccr; break;
        case TIM_CHANNEL_3: tim->Instance->CCR3 = ccr; break;
        case TIM_CHANNEL_4: tim->Instance->CCR4 = ccr; break;
    }
}

 void motor_control(Motor_TypeDef *motor, MotorState state, uint8_t speed)
{
    pwm_set_duty(motor->tim, motor->tim_chanel, speed);
    switch(state)
    {
        case MOTOR_STOP:
            HAL_GPIO_WritePin(motor->IN1_port, motor->IN1_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(motor->IN2_port, motor->IN2_pin, GPIO_PIN_RESET);
            break;
        case MOTOR_CW:
            HAL_GPIO_WritePin(motor->IN1_port, motor->IN1_pin, GPIO_PIN_SET);
            HAL_GPIO_WritePin(motor->IN2_port, motor->IN2_pin, GPIO_PIN_RESET);
            break;
        case MOTOR_CCW:
            HAL_GPIO_WritePin(motor->IN1_port, motor->IN1_pin, GPIO_PIN_RESET);
            HAL_GPIO_WritePin(motor->IN2_port, motor->IN2_pin, GPIO_PIN_SET);
            break;
    }
}

static void motor_init(Motor_TypeDef *motor,
                GPIO_TypeDef *in1_port, uint16_t in1_pin,
                GPIO_TypeDef *in2_port, uint16_t in2_pin,
                TIM_HandleTypeDef *tim, uint32_t tim_chanel)
{
    motor->IN1_port = in1_port;
    motor->IN1_pin  = in1_pin;
    motor->IN2_port = in2_port;
    motor->IN2_pin  = in2_pin;
    motor->tim      = tim;
    motor->tim_chanel = tim_chanel;
    HAL_TIM_PWM_Start(motor->tim, motor->tim_chanel);
}

// --- CÁC HÀM CÔNG KHAI (PUBLIC) ---
void car_init(TIM_HandleTypeDef *htim)
{
    motor_init(&motor_left, GPIOB, GPIO_PIN_0, GPIOB, GPIO_PIN_1, htim, TIM_CHANNEL_1);
    motor_init(&motor_right, GPIOB, GPIO_PIN_10, GPIOB, GPIO_PIN_11, htim, TIM_CHANNEL_2);
    car_control(CAR_STOP_STATE, 0);
}

void car_control(CarState car_state, uint8_t speed)
{
    switch (car_state)
    {
        case CAR_STOP_STATE:    motor_control(&motor_left, MOTOR_STOP, 0); motor_control(&motor_right, MOTOR_STOP, 0); break;
        case CAR_FORWARD_STATE: motor_control(&motor_left, MOTOR_CW, speed); motor_control(&motor_right, MOTOR_CCW, speed); break;
        case CAR_BACKWARD_STATE:motor_control(&motor_left, MOTOR_CCW, speed); motor_control(&motor_right, MOTOR_CW, speed); break;
        case CAR_LEFT_STATE:    motor_control(&motor_left, MOTOR_CW, speed); motor_control(&motor_right, MOTOR_CW, speed); break;
        case CAR_RIGHT_STATE:   motor_control(&motor_left, MOTOR_CCW, speed); motor_control(&motor_right, MOTOR_CCW, speed); break;
        default:                motor_control(&motor_left, MOTOR_STOP, 0); motor_control(&motor_right, MOTOR_STOP, 0); break;
    }
}