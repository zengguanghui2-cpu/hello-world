/**
 * @file clock_config.c
 * @brief 系统时钟初始化
 *
 * 配置路径：
 *   1. 使能 SOSC（8MHz 外部晶振），等待稳定
 *   2. 使能 FIRC（48MHz 内部快速 RC），等待稳定
 *   3. 配置 SPLL：SOSC(8MHz) / PREDIV(1) × MULT(24) = 192MHz → /4 = 48MHz
 *      注：SPLL VCO = SOSC / (PREDIV+1) × (MULT+16)
 *          SPLL输出 = VCO / 2
 *          → 8MHz / 1 × 12 / 2 = 48MHz  （PREDIV=0, MULT=28→28+16=44? 重算）
 *
 *   S32K144 SPLL 公式：
 *     VCO  = f_sosc / (PREDIV + 1) × (MULT + 16)
 *     SPLL = VCO / 2
 *   取 PREDIV=0（/1），MULT=12（×28）：
 *     VCO  = 8MHz × 28 = 224MHz  → 超出范围（VCO 上限 160MHz）
 *   取 PREDIV=0，MULT=8（×24）：
 *     VCO  = 8MHz × 24 = 192MHz  → 仍超出
 *   取 PREDIV=1（/2），MULT=8（×24）：
 *     VCO  = 4MHz × 24 = 96MHz   → 在 96~192MHz 范围内 ✓
 *     SPLL = 96MHz / 2 = 48MHz   ✓
 *
 *   4. 切换运行时钟源为 SPLL，Core /1 = 48MHz，Bus /2 = 24MHz
 */

#include "S32K144.h"
#include "clock_config.h"

void Clock_Init(void)
{
    /* ------------------------------------------------------------------ */
    /* 1. 使能 SOSC（8MHz 外部晶振）                                        */
    /* ------------------------------------------------------------------ */
    /* 配置：高增益，范围 4~8MHz，内部振荡器 */
    SCG->SOSCCFG  = (0UL << 4) |  /* RANGE: 2=高频（4~8MHz） → 写2 */
                    (2UL << 4);    /* RANGE[1:0] = 10b */
    SCG->SOSCDIV  = (1UL << 8) |  /* SOSCDIV2 = /1 */
                    (1UL << 0);    /* SOSCDIV1 = /1 */
    /* 使能 SOSC */
    SCG->SOSCCSR  = SCG_SOSCCSR_SOSCEN_MASK;
    /* 等待 SOSC 有效 */
    while (!(SCG->SOSCCSR & SCG_SOSCCSR_SOSCVLD_MASK)) {}

    /* ------------------------------------------------------------------ */
    /* 2. 使能 FIRC（48MHz 内部快速 RC，备用）                               */
    /* ------------------------------------------------------------------ */
    SCG->FIRCDIV  = (1UL << 8) | (1UL << 0);
    SCG->FIRCCSR  = SCG_FIRCCSR_FIRCEN_MASK;
    while (!(SCG->FIRCCSR & SCG_FIRCCSR_FIRCVLD_MASK)) {}

    /* ------------------------------------------------------------------ */
    /* 3. 配置并使能 SPLL                                                   */
    /*    PREDIV = 1（/2），MULT = 8（×24），SPLL = 8/2×24/2 = 48MHz        */
    /* ------------------------------------------------------------------ */
    /* 先关闭 SPLL */
    SCG->SPLLCSR  = 0UL;

    SCG->SPLLDIV  = (1UL << 8) |  /* SPLLDIV2 = /1 */
                    (1UL << 0);    /* SPLLDIV1 = /1 */

    /* PREDIV[2:0] @ [10:8]，MULT[4:0] @ [20:16] */
    SCG->SPLLCFG  = (1UL << 8) |   /* PREDIV = 1 → 除以 (1+1)=2 */
                    (8UL << 16);    /* MULT   = 8 → 乘以 (8+16)=24 */

    /* 使能 SPLL */
    SCG->SPLLCSR  = SCG_SPLLCSR_SPLLEN_MASK;
    /* 等待 SPLL 锁定 */
    while (!(SCG->SPLLCSR & SCG_SPLLCSR_SPLLVLD_MASK)) {}

    /* ------------------------------------------------------------------ */
    /* 4. 切换系统时钟源为 SPLL，Core /1 = 48MHz，Bus /2 = 24MHz           */
    /* ------------------------------------------------------------------ */
    SCG->RCCR = SCG_RCCR_SCS_SPLL   |  /* SCS = 6（SPLL） */
                (0UL << 16)          |  /* DIVCORE = 0 → /1 = 48MHz */
                (1UL << 4)           |  /* DIVBUS  = 1 → /2 = 24MHz */
                (1UL << 0);             /* DIVSLOW = 1 → /2 = 24MHz */

    /* 等待时钟切换完成（CSR[SCS] 变为 6） */
    while (((SCG->CSR >> 24) & 0x0FUL) != 6UL) {}
}
