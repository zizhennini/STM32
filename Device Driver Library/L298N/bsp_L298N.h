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
#ifndef _BSP_L298N_H
#define _BSP_L298N_H

#include "stm32f10x.h"
#include "board.h"

#define RCC_GPIO                RCC_APB2Periph_GPIOA
#define PORT_GPIO               GPIOA

#define GPIO_IN1                GPIO_Pin_6

#define GPIO_IN2                GPIO_Pin_7

#define RCC_IN_TIMER           RCC_APB1Periph_TIM3
#define BSP_IN_TIMER           TIM3   // 定时器



void L298N_Init(uint16_t pre,uint16_t per);
void AO_Control(uint8_t dir, uint32_t speed);
#endif  /* BSP_L298N_H */


