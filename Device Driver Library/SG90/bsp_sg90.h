/*
 * 立创开发板软硬件资料与相关扩展板软硬件资料官网全部开源
 * 开发板官网：www.lckfb.com
 * 技术支持常驻论坛，任何技术问题欢迎随时交流学习
 * 立创论坛：https://oshwhub.com/forum
 * 关注bilibili账号：【立创开发板】，掌握我们的最新动态！
 * 不靠卖板赚钱，以培养中国工程师为己任
 * Change Logs:
 * Date           Author       Notes
 * 2024-04-03     LCKFB-LP    first version
 */
#ifndef _BSP_SG90_H
#define _BSP_SG90_H


#include "stm32f10x.h"
#include "board.h"

#define RCC_SIG          RCC_APB2Periph_GPIOA

#define PORT_SIG         GPIOA

#define GPIO_SIG         GPIO_Pin_6

#define RCC_SIG_TIMER    RCC_APB1Periph_TIM3
#define BSP_SIG_TIMER    TIM3  // 定时器



void SG90_Init(void);
void Set_Servo_Angle(unsigned int angle);
unsigned int Get_Servo_Angle(void);
void TIM3_PWM_Init_AllChannel(void);

#endif  

