/**
 * @file main.c
 * @brief S32K144 呼吸灯主程序
 *
 * 硬件平台：NXP S32K144EVB-Q100
 * 编译器  ：ARM GCC / S32 Design Studio
 * 时钟    ：SPLL 48MHz（8MHz 外部晶振倍频）
 *
 * 功能描述：
 *   使用 FTM0_CH1（PTD1）输出 PWM 信号，驱动板载红色 LED 实现呼吸灯效果。
 *   - 呼吸周期：2 秒（可通过 BREATH_PERIOD_MS 调整）
 *   - PWM 频率：约 375 Hz
 *   - 渐变步数：100 步（可通过 BREATH_STEPS 调整）
 *
 * 引脚说明（S32K144EVB）：
 *   PTD0  → 红色 LED（GPIO 控制）
 *   PTD1  → 红色 LED（FTM0_CH1 PWM 控制）← 本例使用
 *   PTD15 → 绿色 LED
 *   PTD16 → 蓝色 LED
 *
 * 修改说明：
 *   如需更改呼吸周期，修改 breathing_light.h 中的 BREATH_PERIOD_MS
 *   如需更改 LED 颜色，修改 ftm_pwm.c 中的引脚和通道配置
 */

#include "clock_config.h"
#include "systick.h"
#include "breathing_light.h"

int main(void)
{
    /* 1. 系统时钟初始化：配置 SPLL 为 48MHz 核心时钟 */
    Clock_Init();

    /* 2. SysTick 初始化：配置 1ms 时基（轮询模式） */
    SysTick_Init();

    /* 3. 呼吸灯初始化：配置 FTM0 PWM 输出 */
    BreathingLight_Init();

    /* 4. 主循环：持续执行呼吸效果 */
    while (1)
    {
        BreathingLight_Step();
    }

    /* 不可到达 */
    return 0;
}
