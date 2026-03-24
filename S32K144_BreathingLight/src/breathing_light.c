/**
 * @file breathing_light.c
 * @brief 呼吸灯效果实现
 *
 * 效果描述：
 *   - 上升阶段：PWM 占空比从 0 线性增加到 FTM_PWM_PERIOD（LED 逐渐变亮）
 *   - 下降阶段：PWM 占空比从 FTM_PWM_PERIOD 线性减小到 0（LED 逐渐变暗）
 *   - 每步延时 BREATH_STEP_DELAY_MS 毫秒
 *   - 完整周期 ≈ BREATH_PERIOD_MS 毫秒
 *
 * 注意：
 *   S32K144EVB 板载 LED 为共阳极（低电平亮）。
 *   FTM_PWM_SetDuty(0)  → 全低 → LED 全亮
 *   FTM_PWM_SetDuty(MAX)→ 全高 → LED 全灭
 *   若要"低占空比 = 更亮"，只需在此取反：duty = FTM_PWM_PERIOD - step_duty
 */

#include "breathing_light.h"
#include "ftm_pwm.h"
#include "systick.h"

/* 每步占空比增量 */
#define DUTY_STEP   (FTM_PWM_PERIOD / BREATH_STEPS)

void BreathingLight_Init(void)
{
    FTM_PWM_Init();
}

void BreathingLight_Step(void)
{
    uint32_t i;
    uint32_t duty;

    /* ------------------------------------------------------------------ */
    /* 上升阶段：LED 从暗到亮                                                */
    /* ------------------------------------------------------------------ */
    for (i = 0U; i <= BREATH_STEPS; i++)
    {
        duty = i * DUTY_STEP;

        /* 共阳极 LED：占空比越小越亮，取反映射 */
        FTM_PWM_SetDuty(FTM_PWM_PERIOD - duty);

        Delay_ms(BREATH_STEP_DELAY_MS);
    }

    /* ------------------------------------------------------------------ */
    /* 下降阶段：LED 从亮到暗                                                */
    /* ------------------------------------------------------------------ */
    for (i = BREATH_STEPS; i > 0U; i--)
    {
        duty = i * DUTY_STEP;

        /* 共阳极 LED：取反映射 */
        FTM_PWM_SetDuty(FTM_PWM_PERIOD - duty);

        Delay_ms(BREATH_STEP_DELAY_MS);
    }
}
