/**
 * @file startup_S32K144.c
 * @brief S32K144 最小化启动代码（C 语言版）
 *
 * 负责：
 *   1. 定义复位向量和 ISR 向量表（最小集）
 *   2. 复位处理：初始化 .data 段（从 Flash 拷贝到 RAM）
 *                清零 .bss 段
 *   3. 跳转到 main()
 *
 * 注：完整项目应使用 NXP 官方 SDK 中的汇编启动文件（startup_S32K144.S）
 *     本文件仅供学习/裸机移植参考。
 */

#include <stdint.h>

/* 由链接脚本提供的段边界符号 */
extern uint32_t __data_start__;    /* RAM 中 .data 段起始 */
extern uint32_t __data_end__;      /* RAM 中 .data 段结束 */
extern uint32_t __data_load__;     /* Flash 中 .data 段加载地址 */
extern uint32_t __bss_start__;     /* .bss 段起始 */
extern uint32_t __bss_end__;       /* .bss 段结束 */
extern uint32_t __stack_end__;     /* 栈顶（由链接脚本定义） */

/* main 函数声明 */
extern int main(void);

/* 默认异常/中断处理（弱符号，用户可覆盖） */
void Default_Handler(void)
{
    /* 捕获意外中断，进入死循环便于调试 */
    while (1) {}
}

void NMI_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void HardFault_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void MemManage_Handler(void)   __attribute__((weak, alias("Default_Handler")));
void BusFault_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void UsageFault_Handler(void)  __attribute__((weak, alias("Default_Handler")));
void SVC_Handler(void)         __attribute__((weak, alias("Default_Handler")));
void DebugMon_Handler(void)    __attribute__((weak, alias("Default_Handler")));
void PendSV_Handler(void)      __attribute__((weak, alias("Default_Handler")));
void SysTick_Handler(void)     __attribute__((weak, alias("Default_Handler")));

/* 复位处理函数 */
void Reset_Handler(void)
{
    uint32_t *src, *dst;

    /* 1. 将 .data 段从 Flash 拷贝到 RAM */
    src = &__data_load__;
    dst = &__data_start__;
    while (dst < &__data_end__)
    {
        *dst++ = *src++;
    }

    /* 2. 清零 .bss 段 */
    dst = &__bss_start__;
    while (dst < &__bss_end__)
    {
        *dst++ = 0UL;
    }

    /* 3. 跳转到 main */
    main();

    /* main 不应返回，若返回则在此死循环 */
    while (1) {}
}

/* 向量表（放置在 .vectors 段，链接脚本需将其定位到 Flash 起始） */
typedef void (*ISR_Handler)(void);

__attribute__((section(".vectors"), used))
const ISR_Handler g_VectorTable[] = {
    (ISR_Handler)&__stack_end__,  /* 0x00: 初始栈指针 */
    Reset_Handler,                 /* 0x04: 复位向量   */
    NMI_Handler,                   /* 0x08: NMI        */
    HardFault_Handler,             /* 0x0C: HardFault  */
    MemManage_Handler,             /* 0x10: MemManage  */
    BusFault_Handler,              /* 0x14: BusFault   */
    UsageFault_Handler,            /* 0x18: UsageFault */
    0, 0, 0, 0,                    /* 0x1C~0x28: 保留  */
    SVC_Handler,                   /* 0x2C: SVCall     */
    DebugMon_Handler,              /* 0x30: DebugMon   */
    0,                             /* 0x34: 保留       */
    PendSV_Handler,                /* 0x38: PendSV     */
    SysTick_Handler,               /* 0x3C: SysTick    */
    /* 外设中断（IRQ0 ~ IRQn）此处省略，按需添加 */
};
