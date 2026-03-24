/**
 * @file systick.c
 * @brief SysTick 毫秒延时实现（轮询模式，无需中断）
 *
 * SysTick 重载值 = Core_Clock / 1000 - 1
 *               = 48000000 / 1000 - 1 = 47999
 * 每次 SysTick 计数到 0（COUNTFLAG 置位）= 1ms
 */

#include "S32K144.h"
#include "systick.h"
#include "clock_config.h"

void SysTick_Init(void)
{
    /* 停止 SysTick */
    SysTick->CTRL = 0UL;

    /* 设置重载值：产生 1ms 时基 */
    SysTick->LOAD = (CORE_CLOCK_HZ / 1000UL) - 1UL;

    /* 清零当前计数值 */
    SysTick->VAL  = 0UL;

    /* 使用处理器时钟（不使能中断，轮询 COUNTFLAG） */
    SysTick->CTRL = SysTick_CTRL_ENABLE_MASK |
                    SysTick_CTRL_CLKSOURCE_MASK;
}

void Delay_ms(uint32_t ms)
{
    uint32_t i;
    for (i = 0U; i < ms; i++)
    {
        /* 等待 COUNTFLAG 置位（计满 1ms） */
        while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_MASK)) {}
    }
}
