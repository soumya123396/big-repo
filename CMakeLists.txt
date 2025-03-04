cmake_minimum_required(VERSION 3.16)

# Project setup
project(stm32_project C ASM CXX)  # Added CXX for C++ tests
#set(CMAKE_EXPORT_COMPILE_COMMANDS ON)
# Define an option to enable or disable the 'tests' directory
#option(ENABLE_TESTS "Enable building tests" OFF)

# If tests are enabled, we'll build for host system
# Otherwise, proceed with STM32 cross-compilation
if(NOT ENABLE_TESTS)
    # Avoid linking standard library system calls
    set(CMAKE_TRY_COMPILE_TARGET_TYPE STATIC_LIBRARY)

    # Set cross-compilation environment
    set(CMAKE_SYSTEM_NAME Generic)
    set(CMAKE_SYSTEM_PROCESSOR ARM)
  # set(CMAKE_SYSTEM_PROCESSOR x86_64)


    # Define the toolchain with explicit paths
    set(TOOLCHAIN arm-none-eabi)
    set(TOOLCHAIN_PATH "/usr/bin")

    set(CMAKE_C_COMPILER ${TOOLCHAIN_PATH}/${TOOLCHAIN}-gcc)
    set(CMAKE_ASM_COMPILER ${TOOLCHAIN_PATH}/${TOOLCHAIN}-gcc)
    set(CMAKE_CXX_COMPILER ${TOOLCHAIN_PATH}/${TOOLCHAIN}-g++)
    set(CMAKE_AR ${TOOLCHAIN_PATH}/${TOOLCHAIN}-ar)
    set(CMAKE_OBJCOPY ${TOOLCHAIN_PATH}/${TOOLCHAIN}-objcopy)
    set(CMAKE_OBJDUMP ${TOOLCHAIN_PATH}/${TOOLCHAIN}-objdump)
    set(CMAKE_SIZE ${TOOLCHAIN_PATH}/${TOOLCHAIN}-size)

    # MCU-specific flags
    set(CPU_PARAMETERS
        -mcpu=cortex-m3
        -mthumb
       # -mfpu=none
        -mfloat-abi=soft
    )

    # Compiler options
    add_compile_options(
        -DSTM32F429xx 
     
        
        ${CPU_PARAMETERS}
        -Wall
        -Wextra
        -Wpedantic
        -Wno-unused-parameter
        -O2
        -g3
        -Og  # Optimization level for debugging
        -g3  # Maximum debug info
        -ffunction-sections
        -fdata-sections
        -fno-common
        -fno-builtin
        -Wno-unused-but-set-variable
        -Wno-sign-compare
        -gdwarf-2
        -gdwarf-4
    )

    # Linker options
    add_link_options(
        
        ${CPU_PARAMETERS}
        
        -Wl,--gc-sections
        -specs=nano.specs
        -specs=nosys.specs
        -T${CMAKE_SOURCE_DIR}/STM32F429ZI_FLASH.ld
        -Wl,--start-group
        -lc
        -lm
        -Wl,--end-group
    )

# Include directories for firmware  only add the directories not files.
include_directories(
    ${CMAKE_SOURCE_DIR}/Core/Inc
    ${CMAKE_SOURCE_DIR}/Drivers/STM32F4xx_HAL_Driver/Inc
    ${CMAKE_SOURCE_DIR}/Drivers/CMSIS/Device/ST/STM32F4xx/Include
    #file(GLOB_RECURSE CMSIS_HEADERS "${CMAKE_SOURCE_DIR}/Drivers/CMSIS/Include/*.h")
   # list(FILTER CMSIS_HEADERS EXCLUDE REGEX ".*cmsis_armclang.h$")
    ${CMAKE_SOURCE_DIR}/Drivers/CMSIS/Include
    ${CMAKE_CURRENT_SOURCE_DIR}/Drivers/STM32F4xx_HAL_Driver/Inc/Legacy
)


    # Include directories for firmware
   #include_directories(
        # Inc/cmsis_armcc.h                 
        #  ../Core/Inc/gpio.h
        #  ../Core/Inc/fmc.h
        #  ../Core/Inc/usart.h
        #  ../Core/Inc/stm32f4xx_it.h
        #  ../Core/Inc/stm32_assert.h
        #  ../Core/Inc/stm32f4xx_hal_conf.h
        #  ../Core/Inc/main.h  
        #  ../Drivers/STM32F4xx_HAL_Driver/Inc/stm32f4xx_hal.h
        # Inc/cmsis_armclang.h
        # Inc/cmsis_compiler.h
        # Inc/cmsis_gcc.h
        # Inc/cmsis_iccarm.h
         #Inc/cmsis_version.h
        # Inc/core_cm3.h
        # Inc/default.h
        # Inc/GB_adc.h
        # Inc/gb_gpio.h
        # Inc/gb_rcc.h
         #Inc/gb_t_delay.h
        # Inc/GB_uart.h
         #Inc/mpu_armv7.h
       #  Inc/stm32f1xx.h
      #  Inc/stm32f103xb.h
     #   Inc/system_stm32f1xx.h
        
    #)

    # Add main executable
    add_executable(${PROJECT_NAME}_camera
        ../Core/Src/gpio.c
        ../Core/Src/fmc.c
        ../Core/Src/usart.c
        ../Core/Src/stm32f4xx_it.c
        ../Core/Src/stm32f4xx_hal_msp.c
        ../Core/Src/main.c
        ../Core/Src/syscalls.c
        
        ../Core/Src/app_file.c    
        ../Core/Src/button_handler.c     
        ../Core/Src/button_handling_support.c            
        ../Core/Src/print_on_screen_support.c
        ../Core/Src/camera_menu_support.c                   
        ../Core/Src/serial_receive_support.c
       # ../Core/Src/cpu_stack_usage.c            
        ../Core/Src/display.c                                
        ../Core/Src/display_tft_support.c                     
        ../Core/Src/eeprom.c                              
        ../Core/Src/system_stm32f4xx.c                         
          #../Core/Src/tim.c               
         ../Core/Src/ili9327.c               
        ../Core/Src/UTFT.c
       # ../Core/Src/iwdg.c
        ../MDK-ARM/startup_stm32f429xx.s 
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_gpio.c
       
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_cortex.c
       
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_rcc_ex.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_dma.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_dma_ex.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_sram.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_fmc.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_gpio.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_exti.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_usart.c    
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_utils.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_ll_rcc.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_flash.c
        ../Drivers/STM32F4xx_HAL_Driver/Src/stm32f4xx_hal_flash_ex.c
                   
        
    )

    target_compile_definitions(${PROJECT_NAME}_camera PRIVATE     ##added
    STM32F429xx
   -D__GNUC__  #(GCC LIBRARY)
    -DUSE_FULL_LL_DRIVER  # Enables LL drivers
    __ARMCC_VERSION=0

    # EXTI4_IRQn=10
    # EXTI9_5_IRQn=23
    # EXTI15_10_IRQn=40
)

    # Generate HEX and BIN files after build
    add_custom_command(TARGET ${PROJECT_NAME}_camera POST_BUILD
        COMMAND ${CMAKE_OBJCOPY} -O ihex ${PROJECT_NAME}_camera ${PROJECT_NAME}_camera.hex
        COMMAND ${CMAKE_OBJCOPY} -O binary ${PROJECT_NAME}_camera ${PROJECT_NAME}_camera.bin
    )

    # Print size after build
    add_custom_command(TARGET ${PROJECT_NAME}_camera POST_BUILD
        COMMAND ${CMAKE_SIZE} ${PROJECT_NAME}_camera
    )

else()
    # Add test directory
    add_subdirectory(tests)
endif()
