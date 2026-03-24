/**
 * @file systick.h
 * @brief SysTick 延时驱动头文件
 */

#ifndef SYSTICK_H
#define SYSTICK_H

#include <stdint.h>

/**
 * @brief 初始化 SysTick，配置为 1ms 中断（轮询方式）
 */
void SysTick_Init(void);

/**
 * @brief 阻塞延时指定毫秒数
 * @param ms  延时时间（毫秒）
 */
void Delay_ms(uint32_t ms);

#endif /* SYSTICK_H */
