PYSIMPATH_PATH = ../../pysimcoder
MODEL_NAME = pmsm_target

TARGET  = $(PATH_TO_BIN)arm-none-eabi-
CC      = $(TARGET)gcc
OBJCOPY = $(TARGET)objcopy
AS      = $(TARGET)gcc -x assembler-with-cpp -c
SIZE    = $(TARGET)size
OBJDUMP = $(TARGET)objdump
PROJECT_NAME = pmsm
PROJECT_SRC = .
vpath %.c $(PROJECT_SRC)
#===============================================================================
SRCS = Src/main.c
#===============================================================================
SRCS += Device/startup_stm32f446xx.s
SRCS += Src/system_stm32f4xx.c
SRCS += Src/stm32F446_nucleo_ihm07m1_enib.c
SRCS += Src/stm32f4xx_hal_msp.c
SRCS += Src/stm32f4xx_it.c
SRCS += Src/SystemClock.c
SRCS += Src/quadEncoder.c
SRCS += Src/pwmTimer.c
SRCS += Src/tickTimer.c
SRCS += Src/pulseGenerator.c
#SRCS += Src/sendtoPC.c
SRCS += Src/drv/drv_uart.c
SRCS += Src/drv/drv_adc.c
SRCS += Src/drv/drv_can.c
SRCS += Src/motorControl.c
#===============================================================================
SRCS += Drivers/BSP/STM32F4xx-Nucleo/stm32f4xx_nucleo.c
#===============================================================================
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc_ex.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_gpio.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_dac.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_dac_ex.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_cortex.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_pcd.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_pcd_ex.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_uart.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_usart.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_dma.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_tim.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_tim_ex.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_adc.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_adc_ex.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_can.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_pwr.c
SRCS += Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_pwr_ex.c
#===============================================================================
SRCS += Drivers/CMSIS/DSP_Lib/Source/FastMathFunctions/arm_sin_q31.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/FastMathFunctions/arm_cos_q31.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/FastMathFunctions/arm_sin_q15.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/FastMathFunctions/arm_cos_q15.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/FastMathFunctions/arm_sin_f32.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/FastMathFunctions/arm_cos_f32.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/CommonTables/arm_common_tables.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/ControllerFunctions/arm_pid_init_q31.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/BasicMathFunctions/arm_sub_q31.c
SRCS += Drivers/CMSIS/DSP_Lib/Source/BasicMathFunctions/arm_add_q31.c
#===============================================================================

##########################################################################
SRCS += $(PYSIMPATH_PATH)/$(MODEL_NAME)_gen/$(MODEL_NAME).c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/duty1_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/duty2_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/duty3_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/Ia_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/Ib_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/Id_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/Iq_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/pulse_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/speed_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/theta_elec_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/pot_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/shift_right_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/shift_left_function.c

SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/pid_INT16_function.c

SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB_PMSM/clarke_INT16_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB_PMSM/cos_INT16_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB_PMSM/park_transf_INT16_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB_PMSM/park_transf_inv_INT16_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB_PMSM/sin_INT16_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB_PMSM/space_vector_INT16_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB_PMSM/clarke_inv_INT16_function.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB_PMSM/ramp_function.c

SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/matop.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/linear.c
SRCS += $(PYSIMPATH_PATH)/CodeGen/ENIB/input.c




#===============================================================================
#							FREERTOS
#===============================================================================
FREE_RTOS_SRC = FreeRTOS/Source
SRCS += $(FREE_RTOS_SRC)/croutine.c $(FREE_RTOS_SRC)/list.c $(FREE_RTOS_SRC)/queue.c $(FREE_RTOS_SRC)/tasks.c 
SRCS += $(FREE_RTOS_SRC)/portable/GCC/ARM_CM4F/port.c
SRCS += $(FREE_RTOS_SRC)/portable/MemMang/heap_1.c
INC_DIRS = $(FREE_RTOS_SRC)/include/
INC_DIRS += $(FREE_RTOS_SRC)/portable/GCC/ARM_CM4F/
#===============================================================================
EXT_OBJ = $(EXT_SRCS:.c=.o)
#===============================================================================
INC_DIRS += Inc/
INC_DIRS += Src/drv/
#INC_DIRS += X2C/
INC_DIRS += Drivers/STM32F4xx_HAL_Driver/Inc/
INC_DIRS += Drivers/CMSIS/Device/ST/STM32F4xx/Include/
INC_DIRS += Drivers/CMSIS/Include/
INC_DIRS += Drivers/BSP/STM32F4xx-Nucleo/
INC_DIRS += Drivers/BSP/X-NUCLEO-IHM07M1/
INC_DIRS += Drivers/BSP/Components/Common/
INC_DIRS += Drivers/BSP/Components/l6230/
INC_DIRS += Middlewares/ST/MC_6Step_Lib/Inc/ 
#INC_DIRS +=/local/sdk_elec/gcc-arm-none-eabi-5_2-2015q4/arm-none-eabi/include/

INC_DIRS += $(PYSIMPATH_PATH)/CodeGen/Common/include/
INC_DIRS += $(PYSIMPATH_PATH)/CodeGen/LinuxRT/include/


INCLUDE = $(addprefix -I,$(INC_DIRS))

#LIBSPEC = -L /home/kerhoas/X2C/Library/Math/Controller/lib/STM32F4_Math.lib
#LIBSPEC += -L /home/kerhoas/X2C/Library/Math/Controller/lib/STM32F4_General.lib

DEFS = -DSTM32F446xE

CFLAGS  = -ggdb -O1 -fcommon  -D__STM32__  #-D__FPU_PRESENT -D__FPU_USED
CFLAGS += -mlittle-endian -mthumb -mcpu=cortex-m4 -mthumb-interwork -Wl,--gc-sections -mfpu=fpv5-sp-d16 -mfloat-abi=hard -fsingle-precision-constant
WFLAGS += -Wall -Wextra -Warray-bounds -Wno-unused-parameter -Wno-unused-variable
LFLAGS = -TDevice/gcc.ld  $(LIBSPEC) -mfloat-abi=hard -lc -lgcc -lgcov -lm -Wl,-Map=$@.map 

.PHONY: all
all: $(PROJECT_NAME)

.PHONY: $(PROJECT_NAME)
$(PROJECT_NAME): $(PROJECT_NAME).elf

$(PROJECT_NAME).elf: $(SRCS) $(EXT_OBJ)
	$(CC) $(INCLUDE) $(DEFS) $(CFLAGS) $(WFLAGS) $(LFLAGS) $^ -o $@
	$(OBJCOPY) -O ihex $(PROJECT_NAME).elf   $(PROJECT_NAME).hex
	$(OBJCOPY) -O binary $(PROJECT_NAME).elf $(PROJECT_NAME).bin

%.o: %.c
	$(CC) -c -o $@ $(INCLUDE) $(DEFS) $(CFLAGS) $^

clean:
	rm -f *.o $(PROJECT_NAME).elf $(PROJECT_NAME).hex $(PROJECT_NAME).bin $(PROJECT_NAME).map

	
	
