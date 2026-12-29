#include "blanceCar.h"

/*
 *
 */

extern TIM_HandleTypeDef htim3;//A
extern TIM_HandleTypeDef htim4;///B

PID_Typedef mdA;
PID_Typedef mdB;
motor mdZ;


#define kp 0.7
#define ki 0.0
#define kd 0.6
#define kusi 1      //电机补偿





void start(){
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_1);
	HAL_TIM_PWM_Start(&htim2,TIM_CHANNEL_2);

	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_6, GPIO_PIN_SET);

	PID_Init(&mdA,kp,ki,kd);//PI控制
	PID_Init(&mdB,kp,ki,kd);//PI控制
	mdZ.bmqA_1 = 0;
	mdZ.bmqB_1 = 0;
}

void driveA(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_SET);

}

void retreatA(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_SET);
}
void breakA(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_2, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_3, GPIO_PIN_RESET);
}


void driveB(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_SET);

}

void retreatB(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_SET);
}
void breakB(void){
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_4, GPIO_PIN_RESET);
	HAL_GPIO_WritePin(GPIOA, GPIO_PIN_5, GPIO_PIN_RESET);
}



void speedA(float a){
	if(a<0)a=0; if(a>100)a=100;
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_1, (int)(8*a));
}

void speedB(float b){
	if(b<0)b=0; if(b>100)b=100;
	__HAL_TIM_SET_COMPARE(&htim2, TIM_CHANNEL_2, (int)(8*b));
}
/*
 * 1是前倾时向后仰
 */
int blance(float mw,float dt,float steer){
	if(dt<=0)return 0;
	float wA = GET_wA(&mdZ,dt);
	float wB = GET_wB(&mdZ,dt);
	//if(steer<=0){
	PID_Set(&mdA,mw-steer);
	PID_Set(&mdB,mw+steer);
	/*if(steer>0){
	PID_Set(&mdA,mw+steer);
	PID_Set(&mdB,mw);}*/

	float S_wA=PID_Computer(&mdA,wA,dt);
	float S_wB=PID_Computer(&mdB,wB,dt);
if(S_wA>100)S_wA=100;
if(S_wA<-100)S_wA=-100;
if(S_wB>100)S_wB=100;
if(S_wB<-100)S_wB=-100;

    if(mw<0){
    	retreatA();
    	retreatB();
    	speedA(-S_wA+kusi);
    	speedB(-S_wB+kusi);

    }
    if(mw>0){

       	driveA();
        driveB();
    	speedA(S_wA+kusi);
    	speedB(S_wB+kusi);

    }
}


float READ_SpeedA(motor*md,float dt){
	int bmqA = __HAL_TIM_GET_COUNTER(&htim3);
	int v = (md->bmqA_1 - bmqA)*5.8/dt;// 厘米 每 ms
	md->bmqA_1 = bmqA;
	return v;
}

float READ_SpeedB(motor*md,float dt){
	int bmqB = __HAL_TIM_GET_COUNTER(&htim4);
	float v = (md->bmqB_1 - bmqB)*5.8/dt;
	md->bmqB_1 = bmqB;
	return v;
}

float GET_wA(motor*md,float dt){
	int16_t bmqA = __HAL_TIM_GET_COUNTER(&htim3);
	float wA = 6.9 * (bmqA - md->bmqA_1_1) / dt;// 度 每 ms
	md->bmqA_1_1 = bmqA;
	return wA;
}
float GET_wB(motor*md,float dt){
	int16_t bmqB = __HAL_TIM_GET_COUNTER(&htim4);
	float wB = 6.9 * (bmqB - md->bmqB_1_1) / dt;// 度 每 ms
	md->bmqB_1_1 = bmqB;
	return wB;
}








