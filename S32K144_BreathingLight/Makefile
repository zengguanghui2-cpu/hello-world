# ===========================================================================
# Makefile — S32K144 呼吸灯项目
# 编译器：arm-none-eabi-gcc
# ===========================================================================

# 工具链前缀
CROSS_COMPILE = arm-none-eabi-
CC      = $(CROSS_COMPILE)gcc
OBJCOPY = $(CROSS_COMPILE)objcopy
SIZE    = $(CROSS_COMPILE)size

# 目标名称
TARGET  = breathing_light

# 目录
SRC_DIR     = src
STARTUP_DIR = startup
INC_DIR     = include
BUILD_DIR   = build

# 源文件
C_SRCS = $(wildcard $(SRC_DIR)/*.c) \
         $(wildcard $(STARTUP_DIR)/*.c)

# 目标文件（放在 build/ 下）
OBJS = $(patsubst %.c, $(BUILD_DIR)/%.o, $(notdir $(C_SRCS)))

# CPU 与 FPU 选项（S32K144：Cortex-M4F，带 FPU）
CPU_FLAGS  = -mcpu=cortex-m4 \
             -mthumb \
             -mfpu=fpv4-sp-d16 \
             -mfloat-abi=hard

# 编译选项
CFLAGS  = $(CPU_FLAGS) \
          -I$(INC_DIR) \
          -O2 \
          -Wall \
          -Wextra \
          -ffunction-sections \
          -fdata-sections \
          -std=c99

# 链接选项
LDFLAGS = $(CPU_FLAGS) \
          -T S32K144.ld \
          -Wl,--gc-sections \
          -Wl,-Map=$(BUILD_DIR)/$(TARGET).map \
          -nostartfiles \
          -lc \
          -lm

# ===========================================================================
# 构建规则
# ===========================================================================

.PHONY: all clean flash size

all: $(BUILD_DIR)/$(TARGET).elf $(BUILD_DIR)/$(TARGET).bin size

# 链接
$(BUILD_DIR)/$(TARGET).elf: $(OBJS)
	@mkdir -p $(BUILD_DIR)
	$(CC) $(LDFLAGS) $^ -o $@

# 生成 bin 文件
$(BUILD_DIR)/$(TARGET).bin: $(BUILD_DIR)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

# 编译 src/ 下的 .c 文件
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 编译 startup/ 下的 .c 文件
$(BUILD_DIR)/%.o: $(STARTUP_DIR)/%.c
	@mkdir -p $(BUILD_DIR)
	$(CC) $(CFLAGS) -c $< -o $@

# 显示各段大小
size: $(BUILD_DIR)/$(TARGET).elf
	$(SIZE) $<

# 烧录（使用 OpenOCD + J-Link / CMSIS-DAP）
# 根据实际调试器修改配置文件
flash: $(BUILD_DIR)/$(TARGET).bin
	openocd -f interface/jlink.cfg \
	        -f target/s32k144.cfg \
	        -c "program $(BUILD_DIR)/$(TARGET).elf verify reset exit"

# 清理
clean:
	rm -rf $(BUILD_DIR)
