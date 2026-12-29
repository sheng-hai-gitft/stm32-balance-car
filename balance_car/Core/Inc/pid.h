/*
 * pid.h
 *
 *  Created on: 2026年12月3日
 *      Author: 19891
 */

#ifndef INC_PID_H_
#define INC_PID_H_

#include "stm32f1xx_hal.h"
#include <math.h>
#include <stdbool.h>

typedef struct{
	float kp;
	float ki;
	float kd;
	float sp;//设定值
	float err_1;
	float errz_1;
}PID_Typedef;

void PID_Init(PID_Typedef*PID,float kp,float ki,float kd);
void PID_Set(PID_Typedef*PID,float sp);
float PID_Computer(PID_Typedef*PID,float fb,float dt);
static inline bool Float_IsInvalid(float val);


#endif /* INC_PID_H_ */
