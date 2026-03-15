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
#include "bsp_L298N.h"
#include "board.h"


/******************************************************************
 * 函 数 名 称：L298N_Init
 * 函 数 说 明：PWM配置
 * 函 数 形 参： pre定时器时钟预分频值    per周期
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：TIM3 为72MHz
******************************************************************/
void L298N_Init(uint16_t pre,uint16_t per)
{                             
    GPIO_InitTypeDef                 GPIO_InitStructure;
    TIM_TimeBaseInitTypeDef          TIM_TimeBaseStructure;
    TIM_OCInitTypeDef                TIM_OCInitStructure;
    
    RCC_APB1PeriphClockCmd(RCC_IN_TIMER,ENABLE);//使能定时器3时钟
    RCC_APB2PeriphClockCmd(RCC_GPIO,ENABLE);      //使能GPIO外设
	   

	//设置该引脚为复用输出功能
	GPIO_InitStructure.GPIO_Pin = GPIO_IN1|GPIO_IN2;
	GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;  //复用推挽输出
	GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
	GPIO_Init(PORT_GPIO, &GPIO_InitStructure);//初始化GPIO
	
	//初始化TIM
	TIM_TimeBaseStructure.TIM_Period = per - 1; //设置在下一个更新事件装入活动的自动重装载寄存器周期的值
	TIM_TimeBaseStructure.TIM_Prescaler =pre - 1; //设置用来作为TIMx时钟频率除数的预分频值 
	TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1; // 时钟分频
	TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;  //TIM向上计数模式
	TIM_TimeBaseInit(BSP_IN_TIMER, &TIM_TimeBaseStructure); //根据TIM_TimeBaseInitStruct中指定的参数初始化TIMx的时间基数单位
	
	//初始化TIM Channel PWM模式         
	TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1; //选择定时器模式:TIM脉冲宽度调制模式2
	 TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable; //比较输出使能
	TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_High; //输出极性
	
	TIM_OC1Init(BSP_IN_TIMER, &TIM_OCInitStructure);  //根据T指定的参数初始化外设TIM
	TIM_OC2Init(BSP_IN_TIMER, &TIM_OCInitStructure);  //根据T指定的参数初始化外设TIM

	TIM_OC1PreloadConfig(BSP_IN_TIMER, TIM_OCPreload_Enable);  //CCR1上的预装载寄存器
	TIM_OC2PreloadConfig(BSP_IN_TIMER, TIM_OCPreload_Enable);  //CCR2上的预装载寄存器

	TIM_Cmd(BSP_IN_TIMER, ENABLE);  //使能TIM3

}

/******************************************************************
 * 函 数 名 称：AO_Control
 * 函 数 说 明：A端口电机控制
 * 函 数 形 参：dir旋转方向 1正转0反转   speed旋转速度，范围（0 ~ per-1）
 * 函 数 返 回：无
 * 作       者：LC
 * 备       注：无
******************************************************************/
void AO_Control(uint8_t dir, uint32_t speed)
{
    if( dir == 1 )
    {
		//AO1输出
		TIM_SetCompare1(BSP_IN_TIMER, 0 );        
		//AO2输出
		TIM_SetCompare2(BSP_IN_TIMER, speed );                
    }
    else
    {
		//AO1输出
		TIM_SetCompare1(BSP_IN_TIMER, speed );        
		//AO2输出
		TIM_SetCompare2(BSP_IN_TIMER, 0 );        
    }        
}


