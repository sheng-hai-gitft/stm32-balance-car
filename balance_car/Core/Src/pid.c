/*
 * pid.c
 *
 *  Created on: 2026年12月3日
 *      Author: 19891
 */
#include "PID.h"


void PID_Init(PID_Typedef*PID,float kp,float ki,float kd){
	PID->kp=kp;
	PID->ki=ki;
	PID->kd=kd;
	PID->sp=0;
	PID->err_1=0;
	PID->errz_1=0;
}

void PID_Set(PID_Typedef*PID,float sp){
	PID->sp=sp;
}

float PID_Computer(PID_Typedef*PID,float fb,float dt){
	float err=PID->sp-fb;

	float derr_dt=(err - PID->err_1)/dt;
	float errj_dt=PID->errz_1 + (err+PID->err_1)*dt*0.5;

	float cop=PID->kp*err;
	float coi=PID->ki * errj_dt*0.001;
	float cod = PID->kd * derr_dt;


	PID->err_1 = err;
	PID->errz_1 = errj_dt;
	if (Float_IsInvalid(PID->errz_1))
	{
	    // 非法值，丢弃、保留旧值、标记故障
		PID->errz_1 = 0;
		coi = 0;
	}

	return cop+coi+cod;
}
static inline bool Float_IsInvalid(float val)
{
    return isnan(val) || isinf(val);
}
