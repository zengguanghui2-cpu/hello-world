/**
 * @file ftm_pwm.h
 * @brief FTM（FlexTimer）PWM 驱动头文件
 *
 * 硬件资源：
 *   FTM0_CH1  →  PTD1（S32K144EVB 板载红色 LED）
 *
 * PWM 参数（可在此修改）：
 *   PWM 频率 = Core_Clock / Prescaler / (MOD + 1)
 *             = 48MHz / 128 / 1000 ≈ 375 Hz
 *   占空比分辨率：0 ~ 1000（对应 0% ~ 100%）
 */

#ifndef FTM_PWM_H
#define FTM_PWM_H

#include <stdint.h>

/* PWM 周期计数值（MOD + 1），决定频率与占空比分辨率 */
#define FTM_PWM_PERIOD      1000U

/**
 * @brief 初始化 FTM0 CH1 为 PWM 模式（边沿对齐，高有效）
 */
void FTM_PWM_Init(void);

/**
 * @brief 设置 PWM 占空比
 * @param duty  0 ~ FTM_PWM_PERIOD（0 对应 0%，FTM_PWM_PERIOD 对应 100%）
 */
void FTM_PWM_SetDuty(uint32_t duty);

#endif /* FTM_PWM_H */
