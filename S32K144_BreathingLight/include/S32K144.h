/**
 * @file S32K144.h
 * @brief S32K144 外设寄存器定义（精简版，含本项目所需外设）
 */

#ifndef S32K144_H
#define S32K144_H

#include <stdint.h>

/* ======================================================================== */
/*                            基础类型定义                                    */
/* ======================================================================== */
typedef volatile uint32_t vuint32_t;
typedef volatile uint16_t vuint16_t;
typedef volatile uint8_t  vuint8_t;

/* ======================================================================== */
/*                            寄存器访问宏                                    */
/* ======================================================================== */
#define REG32(addr)   (*((vuint32_t *)(addr)))
#define BIT(n)        (1UL << (n))

/* ======================================================================== */
/*                            外设基地址                                      */
/* ======================================================================== */
#define SCG_BASE      0x40064000UL   /* 系统时钟发生器 */
#define PCC_BASE      0x40065000UL   /* 外设时钟控制器 */
#define PORTA_BASE    0x40049000UL   /* PORT A */
#define PORTB_BASE    0x4004A000UL   /* PORT B */
#define PORTD_BASE    0x4004C000UL   /* PORT D */
#define GPIOA_BASE    0x400FF000UL
#define GPIOB_BASE    0x400FF040UL
#define GPIOD_BASE    0x400FF0C0UL
#define FTM0_BASE     0x40038000UL   /* FlexTimer 0 */
#define LPTMR0_BASE   0x40040000UL   /* 低功耗定时器 0 */
#define SysTick_BASE  0xE000E010UL   /* SysTick */

/* ======================================================================== */
/*                            SCG 寄存器                                      */
/* ======================================================================== */
typedef struct {
    vuint32_t VERID;       /* 0x00 版本 ID */
    vuint32_t PARAM;       /* 0x04 参数 */
    vuint32_t RESERVED0[2];
    vuint32_t CSR;         /* 0x10 时钟状态 */
    vuint32_t RCCR;        /* 0x14 运行时钟控制 */
    vuint32_t VCCR;        /* 0x18 VLPR 时钟控制 */
    vuint32_t HCCR;        /* 0x1C HSRUN 时钟控制 */
    vuint32_t CLKOUTCNFG;  /* 0x20 时钟输出配置 */
    vuint32_t RESERVED1[55];
    vuint32_t SOSCCSR;     /* 0x100 SOSC 控制状态 */
    vuint32_t SOSCDIV;     /* 0x104 SOSC 分频 */
    vuint32_t SOSCCFG;     /* 0x108 SOSC 配置 */
    vuint32_t RESERVED2[61];
    vuint32_t SIRCCSR;     /* 0x200 SIRC 控制状态 */
    vuint32_t SIRCDIV;     /* 0x204 SIRC 分频 */
    vuint32_t SIRCCFG;     /* 0x208 SIRC 配置 */
    vuint32_t RESERVED3[61];
    vuint32_t FIRCCSR;     /* 0x300 FIRC 控制状态 */
    vuint32_t FIRCDIV;     /* 0x304 FIRC 分频 */
    vuint32_t FIRCCFG;     /* 0x308 FIRC 配置 */
    vuint32_t RESERVED4[189];
    vuint32_t SPLLCSR;     /* 0x600 SPLL 控制状态 */
    vuint32_t SPLLDIV;     /* 0x604 SPLL 分频 */
    vuint32_t SPLLCFG;     /* 0x608 SPLL 配置 */
} SCG_Type;

#define SCG   ((SCG_Type *)SCG_BASE)

/* SCG_SOSCCSR 位域 */
#define SCG_SOSCCSR_SOSCEN_MASK   BIT(0)
#define SCG_SOSCCSR_SOSCVLD_MASK  BIT(24)

/* SCG_FIRCCSR 位域 */
#define SCG_FIRCCSR_FIRCEN_MASK   BIT(0)
#define SCG_FIRCCSR_FIRCVLD_MASK  BIT(24)

/* SCG_SPLLCSR 位域 */
#define SCG_SPLLCSR_SPLLEN_MASK   BIT(0)
#define SCG_SPLLCSR_SPLLVLD_MASK  BIT(24)

/* RCCR SCS 字段（[27:24]）：1=SOSC, 2=SIRC, 3=FIRC, 6=SPLL */
#define SCG_RCCR_SCS_SPLL         (6UL << 24)
#define SCG_RCCR_DIVCORE_2        (1UL << 16)  /* /2 */
#define SCG_RCCR_DIVBUS_2         (1UL << 4)
#define SCG_RCCR_DIVSLOW_2        (1UL << 0)

/* ======================================================================== */
/*                            PCC 寄存器                                      */
/* ======================================================================== */
/* PCC 每个外设占 4 字节，偏移 = 外设索引 × 4 */
#define PCC_PORTA_INDEX   73
#define PCC_PORTB_INDEX   74
#define PCC_PORTD_INDEX   76
#define PCC_FTM0_INDEX    56
#define PCC_LPTMR0_INDEX  40

#define PCC_PCCn(index)   REG32(PCC_BASE + ((index) * 4))

#define PCC_CGC_MASK      BIT(30)   /* 时钟门控使能 */
#define PCC_PCS_FIRC      (3UL << 24)  /* 时钟源：FIRC(48MHz) */

/* ======================================================================== */
/*                            PORT 寄存器                                     */
/* ======================================================================== */
typedef struct {
    vuint32_t PCR[32];    /* 0x00 引脚控制寄存器 */
    vuint32_t GPCLR;      /* 0x80 全局引脚控制低 */
    vuint32_t GPCHR;      /* 0x84 全局引脚控制高 */
    vuint32_t RESERVED[6];
    vuint32_t ISFR;       /* 0xA0 中断状态标志 */
} PORT_Type;

#define PORTA   ((PORT_Type *)PORTA_BASE)
#define PORTB   ((PORT_Type *)PORTB_BASE)
#define PORTD   ((PORT_Type *)PORTD_BASE)

/* PCR MUX 字段 [10:8] */
#define PORT_PCR_MUX_GPIO    (1UL << 8)
#define PORT_PCR_MUX_ALT2    (2UL << 8)  /* FTM 复用 */

/* ======================================================================== */
/*                            GPIO 寄存器                                     */
/* ======================================================================== */
typedef struct {
    vuint32_t PDOR;  /* 0x00 数据输出 */
    vuint32_t PSOR;  /* 0x04 置位输出 */
    vuint32_t PCOR;  /* 0x08 清零输出 */
    vuint32_t PTOR;  /* 0x0C 翻转输出 */
    vuint32_t PDIR;  /* 0x10 数据输入 */
    vuint32_t PDDR;  /* 0x14 数据方向 */
} GPIO_Type;

#define GPIOA   ((GPIO_Type *)GPIOA_BASE)
#define GPIOB   ((GPIO_Type *)GPIOB_BASE)
#define GPIOD   ((GPIO_Type *)GPIOD_BASE)

/* ======================================================================== */
/*                            FTM 寄存器                                      */
/* ======================================================================== */
typedef struct {
    vuint32_t SC;          /* 0x00 状态与控制 */
    vuint32_t CNT;         /* 0x04 计数器 */
    vuint32_t MOD;         /* 0x08 模值（周期） */
    struct {
        vuint32_t CnSC;    /* 通道状态与控制 */
        vuint32_t CnV;     /* 通道值（比较值） */
    } CONTROLS[8];         /* 0x0C ~ 0x48，8 个通道 */
    vuint32_t CNTIN;       /* 0x4C 计数器初值 */
    vuint32_t STATUS;      /* 0x50 捕获/比较状态 */
    vuint32_t MODE;        /* 0x54 特性模式选择 */
    vuint32_t SYNC;        /* 0x58 同步 */
    vuint32_t OUTINIT;     /* 0x5C 输出初始化 */
    vuint32_t OUTMASK;     /* 0x60 输出屏蔽 */
    vuint32_t COMBINE;     /* 0x64 功能合并 */
    vuint32_t DEADTIME;    /* 0x68 死区时间 */
    vuint32_t EXTTRIG;     /* 0x6C 外部触发 */
    vuint32_t POL;         /* 0x70 通道极性 */
    vuint32_t FMS;         /* 0x74 故障模式状态 */
    vuint32_t FILTER;      /* 0x78 输入捕获滤波 */
    vuint32_t FLTCTRL;     /* 0x7C 故障控制 */
    vuint32_t QDCTRL;      /* 0x80 正交解码控制 */
    vuint32_t CONF;        /* 0x84 配置 */
    vuint32_t FLTPOL;      /* 0x88 故障输入极性 */
    vuint32_t SYNCONF;     /* 0x8C 同步配置 */
    vuint32_t INVCTRL;     /* 0x90 反相控制 */
    vuint32_t SWOCTRL;     /* 0x94 软件输出控制 */
    vuint32_t PWMLOAD;     /* 0x98 PWM 加载 */
    vuint32_t HCR;         /* 0x9C 半周期寄存器 */
} FTM_Type;

#define FTM0   ((FTM_Type *)FTM0_BASE)

/* FTM_SC 位域 */
#define FTM_SC_CLKS_SYSTEM    (1UL << 3)   /* 系统时钟 */
#define FTM_SC_PS_128         (7UL << 0)   /* 预分频 /128 */
#define FTM_SC_PS_64          (6UL << 0)   /* 预分频 /64  */
#define FTM_SC_PS_32          (5UL << 0)   /* 预分频 /32  */
#define FTM_SC_PS_8           (3UL << 0)   /* 预分频 /8   */
#define FTM_SC_PS_1           (0UL << 0)   /* 预分频 /1   */
#define FTM_SC_TOIE_MASK      BIT(6)       /* 溢出中断使能 */
#define FTM_SC_TOF_MASK       BIT(7)       /* 溢出标志 */

/* FTM_MODE 位域 */
#define FTM_MODE_FTMEN_MASK   BIT(0)   /* FTM 使能（解锁写保护） */
#define FTM_MODE_WPDIS_MASK   BIT(2)   /* 写保护禁止 */

/* FTM_CnSC 位域 */
#define FTM_CnSC_MSB_MASK     BIT(5)   /* 通道模式选择 B */
#define FTM_CnSC_MSA_MASK     BIT(4)   /* 通道模式选择 A */
#define FTM_CnSC_ELSB_MASK    BIT(3)   /* 边沿/电平选择 B */
#define FTM_CnSC_ELSA_MASK    BIT(2)   /* 边沿/电平选择 A */

/* ======================================================================== */
/*                            SysTick 寄存器                                  */
/* ======================================================================== */
typedef struct {
    vuint32_t CTRL;   /* 控制与状态 */
    vuint32_t LOAD;   /* 重载值 */
    vuint32_t VAL;    /* 当前值 */
    vuint32_t CALIB;  /* 校准值 */
} SysTick_Type;

#define SysTick   ((SysTick_Type *)SysTick_BASE)

#define SysTick_CTRL_ENABLE_MASK    BIT(0)
#define SysTick_CTRL_TICKINT_MASK   BIT(1)
#define SysTick_CTRL_CLKSOURCE_MASK BIT(2)  /* 1=处理器时钟 */
#define SysTick_CTRL_COUNTFLAG_MASK BIT(16)

#endif /* S32K144_H */
