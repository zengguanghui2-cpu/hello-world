/**
 * @file breathing_light.h
 * @brief 呼吸灯控制头文件
 *
 * 呼吸效果：
 *   - 亮度从 0% 线性渐增到 100%（呼气）
 *   - 亮度从 100% 线性渐减到 0%（吸气）
 *   - 单次完整呼吸周期约 BREATH_PERIOD_MS 毫秒
 *
 * 可配置参数：
 *   BREATH_PERIOD_MS   — 完整呼吸周期（ms）
 *   BREATH_STEPS       — 渐变步数（越大越平滑）
 */

#ifndef BREATHING_LIGHT_H
#define BREATHING_LIGHT_H

#include <stdint.h>

/* 单次完整呼吸周期（上升 + 下降）时间（ms） */
#define BREATH_PERIOD_MS   2000U

/* 渐变步数（每半个周期的步数） */
#define BREATH_STEPS       100U

/* 每步延时 = 半周期 / 步数 */
#define BREATH_STEP_DELAY_MS  (BREATH_PERIOD_MS / 2U / BREATH_STEPS)

/**
 * @brief 初始化呼吸灯（内部调用 FTM_PWM_Init）
 */
void BreathingLight_Init(void);

/**
 * @brief 执行一次完整的呼吸循环（阻塞约 BREATH_PERIOD_MS ms）
 *        在 main 的 while(1) 中循环调用即可
 */
void BreathingLight_Step(void);

#endif /* BREATHING_LIGHT_H */
