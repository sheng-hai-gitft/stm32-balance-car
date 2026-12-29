#ifndef INC_BLANCECAR_H_
#define INC_BLANCECAR_H_

#include "stm32f1xx_hal.h"
#include "PID.h"

extern TIM_HandleTypeDef htim2;

typedef struct{
	float speedA;//-100 -- 100
	float speedB;//-100 -- 100

	int16_t bmqA_1;
	int16_t bmqB_1;

	int16_t bmqA_1_1;
	int16_t bmqB_1_1;
}motor;




void start();
void driveA(void);
void retreatA(void);
void driveB(void);
void retreatB(void);
void breakA(void);
void breakB(void);
void speedA(float a);
void speedB(float b);
int blance(float mw,float dt,float steer);
float READ_SpeedA(motor*md,float dt);
float READ_SpeedB(motor*md,float dt);
float GET_wA(motor*md,float dt);
float GET_wB(motor*md,float dt);

#endif
