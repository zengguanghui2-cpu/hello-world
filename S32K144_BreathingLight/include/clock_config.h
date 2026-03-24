/**
 * @file clock_config.h
 * @brief 系统时钟配置头文件
 *
 * 时钟方案：
 *   SOSC（8MHz 外部晶振）→ SPLL × 6 = 48MHz
 *   Core Clock  = 48MHz
 *   Bus  Clock  = 24MHz
 *   Slow Clock  = 24MHz
 */

#ifndef CLOCK_CONFIG_H
#define CLOCK_CONFIG_H

#include <stdint.h>

#define CORE_CLOCK_HZ   48000000UL
#define BUS_CLOCK_HZ    24000000UL
#define SOSC_FREQ_HZ    8000000UL

/**
 * @brief 初始化系统时钟为 48MHz（SPLL）
 */
void Clock_Init(void);

#endif /* CLOCK_CONFIG_H */
