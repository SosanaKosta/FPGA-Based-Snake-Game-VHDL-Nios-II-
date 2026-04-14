/*
 * system.h - SOPC Builder system and BSP software package information
 *
 * Machine generated for CPU 'nios2_gen2_0' in SOPC Builder design 'finalius'
 * SOPC Builder design path: ../../finalius.sopcinfo
 *
 * Generated: Wed Mar 25 21:57:37 CET 2026
 */

/*
 * DO NOT MODIFY THIS FILE
 *
 * Changing this file will have subtle consequences
 * which will almost certainly lead to a nonfunctioning
 * system. If you do modify this file, be aware that your
 * changes will be overwritten and lost when this file
 * is generated again.
 *
 * DO NOT MODIFY THIS FILE
 */

/*
 * License Agreement
 *
 * Copyright (c) 2008
 * Altera Corporation, San Jose, California, USA.
 * All rights reserved.
 *
 * Permission is hereby granted, free of charge, to any person obtaining a
 * copy of this software and associated documentation files (the "Software"),
 * to deal in the Software without restriction, including without limitation
 * the rights to use, copy, modify, merge, publish, distribute, sublicense,
 * and/or sell copies of the Software, and to permit persons to whom the
 * Software is furnished to do so, subject to the following conditions:
 *
 * The above copyright notice and this permission notice shall be included in
 * all copies or substantial portions of the Software.
 *
 * THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND, EXPRESS OR
 * IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY,
 * FITNESS FOR A PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE
 * AUTHORS OR COPYRIGHT HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER
 * LIABILITY, WHETHER IN AN ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING
 * FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER
 * DEALINGS IN THE SOFTWARE.
 *
 * This agreement shall be governed in all respects by the laws of the State
 * of California and by the laws of the United States of America.
 */

#ifndef __SYSTEM_H_
#define __SYSTEM_H_

/* Include definitions from linker script generator */
#include "linker.h"


/*
 * CPU configuration
 *
 */

#define ALT_CPU_ARCHITECTURE "altera_nios2_gen2"
#define ALT_CPU_BIG_ENDIAN 0
#define ALT_CPU_BREAK_ADDR 0x00010820
#define ALT_CPU_CPU_ARCH_NIOS2_R1
#define ALT_CPU_CPU_FREQ 50000000u
#define ALT_CPU_CPU_ID_SIZE 1
#define ALT_CPU_CPU_ID_VALUE 0x00000000
#define ALT_CPU_CPU_IMPLEMENTATION "tiny"
#define ALT_CPU_DATA_ADDR_WIDTH 0x11
#define ALT_CPU_DCACHE_LINE_SIZE 0
#define ALT_CPU_DCACHE_LINE_SIZE_LOG2 0
#define ALT_CPU_DCACHE_SIZE 0
#define ALT_CPU_EXCEPTION_ADDR 0x00008020
#define ALT_CPU_FLASH_ACCELERATOR_LINES 0
#define ALT_CPU_FLASH_ACCELERATOR_LINE_SIZE 0
#define ALT_CPU_FLUSHDA_SUPPORTED
#define ALT_CPU_FREQ 50000000
#define ALT_CPU_HARDWARE_DIVIDE_PRESENT 0
#define ALT_CPU_HARDWARE_MULTIPLY_PRESENT 0
#define ALT_CPU_HARDWARE_MULX_PRESENT 0
#define ALT_CPU_HAS_DEBUG_CORE 1
#define ALT_CPU_HAS_DEBUG_STUB
#define ALT_CPU_HAS_ILLEGAL_INSTRUCTION_EXCEPTION
#define ALT_CPU_HAS_JMPI_INSTRUCTION
#define ALT_CPU_ICACHE_LINE_SIZE 0
#define ALT_CPU_ICACHE_LINE_SIZE_LOG2 0
#define ALT_CPU_ICACHE_SIZE 0
#define ALT_CPU_INST_ADDR_WIDTH 0x11
#define ALT_CPU_NAME "nios2_gen2_0"
#define ALT_CPU_OCI_VERSION 1
#define ALT_CPU_RESET_ADDR 0x00008000


/*
 * CPU configuration (with legacy prefix - don't use these anymore)
 *
 */

#define NIOS2_BIG_ENDIAN 0
#define NIOS2_BREAK_ADDR 0x00010820
#define NIOS2_CPU_ARCH_NIOS2_R1
#define NIOS2_CPU_FREQ 50000000u
#define NIOS2_CPU_ID_SIZE 1
#define NIOS2_CPU_ID_VALUE 0x00000000
#define NIOS2_CPU_IMPLEMENTATION "tiny"
#define NIOS2_DATA_ADDR_WIDTH 0x11
#define NIOS2_DCACHE_LINE_SIZE 0
#define NIOS2_DCACHE_LINE_SIZE_LOG2 0
#define NIOS2_DCACHE_SIZE 0
#define NIOS2_EXCEPTION_ADDR 0x00008020
#define NIOS2_FLASH_ACCELERATOR_LINES 0
#define NIOS2_FLASH_ACCELERATOR_LINE_SIZE 0
#define NIOS2_FLUSHDA_SUPPORTED
#define NIOS2_HARDWARE_DIVIDE_PRESENT 0
#define NIOS2_HARDWARE_MULTIPLY_PRESENT 0
#define NIOS2_HARDWARE_MULX_PRESENT 0
#define NIOS2_HAS_DEBUG_CORE 1
#define NIOS2_HAS_DEBUG_STUB
#define NIOS2_HAS_ILLEGAL_INSTRUCTION_EXCEPTION
#define NIOS2_HAS_JMPI_INSTRUCTION
#define NIOS2_ICACHE_LINE_SIZE 0
#define NIOS2_ICACHE_LINE_SIZE_LOG2 0
#define NIOS2_ICACHE_SIZE 0
#define NIOS2_INST_ADDR_WIDTH 0x11
#define NIOS2_OCI_VERSION 1
#define NIOS2_RESET_ADDR 0x00008000


/*
 * Define for each module class mastered by the CPU
 *
 */

#define __ALTERA_AVALON_JTAG_UART
#define __ALTERA_AVALON_ONCHIP_MEMORY2
#define __ALTERA_AVALON_PIO
#define __ALTERA_AVALON_SYSID_QSYS
#define __ALTERA_AVALON_TIMER
#define __ALTERA_NIOS2_GEN2


/*
 * LCD_Pins configuration
 *
 */

#define ALT_MODULE_CLASS_LCD_Pins altera_avalon_pio
#define LCD_PINS_BASE 0x11030
#define LCD_PINS_BIT_CLEARING_EDGE_REGISTER 0
#define LCD_PINS_BIT_MODIFYING_OUTPUT_REGISTER 0
#define LCD_PINS_CAPTURE 0
#define LCD_PINS_DATA_WIDTH 4
#define LCD_PINS_DO_TEST_BENCH_WIRING 0
#define LCD_PINS_DRIVEN_SIM_VALUE 0
#define LCD_PINS_EDGE_TYPE "NONE"
#define LCD_PINS_FREQ 50000000
#define LCD_PINS_HAS_IN 0
#define LCD_PINS_HAS_OUT 1
#define LCD_PINS_HAS_TRI 0
#define LCD_PINS_IRQ -1
#define LCD_PINS_IRQ_INTERRUPT_CONTROLLER_ID -1
#define LCD_PINS_IRQ_TYPE "NONE"
#define LCD_PINS_NAME "/dev/LCD_Pins"
#define LCD_PINS_RESET_VALUE 0
#define LCD_PINS_SPAN 16
#define LCD_PINS_TYPE "altera_avalon_pio"


/*
 * System configuration
 *
 */

#define ALT_DEVICE_FAMILY "Cyclone V"
#define ALT_ENHANCED_INTERRUPT_API_PRESENT
#define ALT_IRQ_BASE NULL
#define ALT_LOG_PORT "/dev/null"
#define ALT_LOG_PORT_BASE 0x0
#define ALT_LOG_PORT_DEV null
#define ALT_LOG_PORT_TYPE ""
#define ALT_NUM_EXTERNAL_INTERRUPT_CONTROLLERS 0
#define ALT_NUM_INTERNAL_INTERRUPT_CONTROLLERS 1
#define ALT_NUM_INTERRUPT_CONTROLLERS 1
#define ALT_STDERR "/dev/jtag_uart_0"
#define ALT_STDERR_BASE 0x11088
#define ALT_STDERR_DEV jtag_uart_0
#define ALT_STDERR_IS_JTAG_UART
#define ALT_STDERR_PRESENT
#define ALT_STDERR_TYPE "altera_avalon_jtag_uart"
#define ALT_STDIN "/dev/jtag_uart_0"
#define ALT_STDIN_BASE 0x11088
#define ALT_STDIN_DEV jtag_uart_0
#define ALT_STDIN_IS_JTAG_UART
#define ALT_STDIN_PRESENT
#define ALT_STDIN_TYPE "altera_avalon_jtag_uart"
#define ALT_STDOUT "/dev/jtag_uart_0"
#define ALT_STDOUT_BASE 0x11088
#define ALT_STDOUT_DEV jtag_uart_0
#define ALT_STDOUT_IS_JTAG_UART
#define ALT_STDOUT_PRESENT
#define ALT_STDOUT_TYPE "altera_avalon_jtag_uart"
#define ALT_SYSTEM_NAME "finalius"


/*
 * col_12 configuration
 *
 */

#define ALT_MODULE_CLASS_col_12 altera_avalon_pio
#define COL_12_BASE 0x11060
#define COL_12_BIT_CLEARING_EDGE_REGISTER 0
#define COL_12_BIT_MODIFYING_OUTPUT_REGISTER 0
#define COL_12_CAPTURE 0
#define COL_12_DATA_WIDTH 12
#define COL_12_DO_TEST_BENCH_WIRING 0
#define COL_12_DRIVEN_SIM_VALUE 0
#define COL_12_EDGE_TYPE "NONE"
#define COL_12_FREQ 50000000
#define COL_12_HAS_IN 0
#define COL_12_HAS_OUT 1
#define COL_12_HAS_TRI 0
#define COL_12_IRQ -1
#define COL_12_IRQ_INTERRUPT_CONTROLLER_ID -1
#define COL_12_IRQ_TYPE "NONE"
#define COL_12_NAME "/dev/col_12"
#define COL_12_RESET_VALUE 0
#define COL_12_SPAN 16
#define COL_12_TYPE "altera_avalon_pio"


/*
 * direction_buttons configuration
 *
 */

#define ALT_MODULE_CLASS_direction_buttons altera_avalon_pio
#define DIRECTION_BUTTONS_BASE 0x11070
#define DIRECTION_BUTTONS_BIT_CLEARING_EDGE_REGISTER 0
#define DIRECTION_BUTTONS_BIT_MODIFYING_OUTPUT_REGISTER 0
#define DIRECTION_BUTTONS_CAPTURE 0
#define DIRECTION_BUTTONS_DATA_WIDTH 4
#define DIRECTION_BUTTONS_DO_TEST_BENCH_WIRING 0
#define DIRECTION_BUTTONS_DRIVEN_SIM_VALUE 0
#define DIRECTION_BUTTONS_EDGE_TYPE "NONE"
#define DIRECTION_BUTTONS_FREQ 50000000
#define DIRECTION_BUTTONS_HAS_IN 1
#define DIRECTION_BUTTONS_HAS_OUT 0
#define DIRECTION_BUTTONS_HAS_TRI 0
#define DIRECTION_BUTTONS_IRQ -1
#define DIRECTION_BUTTONS_IRQ_INTERRUPT_CONTROLLER_ID -1
#define DIRECTION_BUTTONS_IRQ_TYPE "NONE"
#define DIRECTION_BUTTONS_NAME "/dev/direction_buttons"
#define DIRECTION_BUTTONS_RESET_VALUE 0
#define DIRECTION_BUTTONS_SPAN 16
#define DIRECTION_BUTTONS_TYPE "altera_avalon_pio"


/*
 * hal configuration
 *
 */

#define ALT_INCLUDE_INSTRUCTION_RELATED_EXCEPTION_API
#define ALT_MAX_FD 4
#define ALT_SYS_CLK none
#define ALT_TIMESTAMP_CLK none


/*
 * jtag_uart_0 configuration
 *
 */

#define ALT_MODULE_CLASS_jtag_uart_0 altera_avalon_jtag_uart
#define JTAG_UART_0_BASE 0x11088
#define JTAG_UART_0_IRQ 16
#define JTAG_UART_0_IRQ_INTERRUPT_CONTROLLER_ID 0
#define JTAG_UART_0_NAME "/dev/jtag_uart_0"
#define JTAG_UART_0_READ_DEPTH 64
#define JTAG_UART_0_READ_THRESHOLD 8
#define JTAG_UART_0_SPAN 8
#define JTAG_UART_0_TYPE "altera_avalon_jtag_uart"
#define JTAG_UART_0_WRITE_DEPTH 64
#define JTAG_UART_0_WRITE_THRESHOLD 8


/*
 * onchip_memory2_0 configuration
 *
 */

#define ALT_MODULE_CLASS_onchip_memory2_0 altera_avalon_onchip_memory2
#define ONCHIP_MEMORY2_0_ALLOW_IN_SYSTEM_MEMORY_CONTENT_EDITOR 0
#define ONCHIP_MEMORY2_0_ALLOW_MRAM_SIM_CONTENTS_ONLY_FILE 0
#define ONCHIP_MEMORY2_0_BASE 0x8000
#define ONCHIP_MEMORY2_0_CONTENTS_INFO ""
#define ONCHIP_MEMORY2_0_DUAL_PORT 0
#define ONCHIP_MEMORY2_0_GUI_RAM_BLOCK_TYPE "AUTO"
#define ONCHIP_MEMORY2_0_INIT_CONTENTS_FILE "finalius_onchip_memory2_0"
#define ONCHIP_MEMORY2_0_INIT_MEM_CONTENT 1
#define ONCHIP_MEMORY2_0_INSTANCE_ID "NONE"
#define ONCHIP_MEMORY2_0_IRQ -1
#define ONCHIP_MEMORY2_0_IRQ_INTERRUPT_CONTROLLER_ID -1
#define ONCHIP_MEMORY2_0_NAME "/dev/onchip_memory2_0"
#define ONCHIP_MEMORY2_0_NON_DEFAULT_INIT_FILE_ENABLED 0
#define ONCHIP_MEMORY2_0_RAM_BLOCK_TYPE "AUTO"
#define ONCHIP_MEMORY2_0_READ_DURING_WRITE_MODE "DONT_CARE"
#define ONCHIP_MEMORY2_0_SINGLE_CLOCK_OP 0
#define ONCHIP_MEMORY2_0_SIZE_MULTIPLE 1
#define ONCHIP_MEMORY2_0_SIZE_VALUE 24000
#define ONCHIP_MEMORY2_0_SPAN 24000
#define ONCHIP_MEMORY2_0_TYPE "altera_avalon_onchip_memory2"
#define ONCHIP_MEMORY2_0_WRITABLE 1


/*
 * reset_button configuration
 *
 */

#define ALT_MODULE_CLASS_reset_button altera_avalon_pio
#define RESET_BUTTON_BASE 0x11040
#define RESET_BUTTON_BIT_CLEARING_EDGE_REGISTER 0
#define RESET_BUTTON_BIT_MODIFYING_OUTPUT_REGISTER 0
#define RESET_BUTTON_CAPTURE 0
#define RESET_BUTTON_DATA_WIDTH 1
#define RESET_BUTTON_DO_TEST_BENCH_WIRING 0
#define RESET_BUTTON_DRIVEN_SIM_VALUE 0
#define RESET_BUTTON_EDGE_TYPE "NONE"
#define RESET_BUTTON_FREQ 50000000
#define RESET_BUTTON_HAS_IN 1
#define RESET_BUTTON_HAS_OUT 0
#define RESET_BUTTON_HAS_TRI 0
#define RESET_BUTTON_IRQ -1
#define RESET_BUTTON_IRQ_INTERRUPT_CONTROLLER_ID -1
#define RESET_BUTTON_IRQ_TYPE "NONE"
#define RESET_BUTTON_NAME "/dev/reset_button"
#define RESET_BUTTON_RESET_VALUE 0
#define RESET_BUTTON_SPAN 16
#define RESET_BUTTON_TYPE "altera_avalon_pio"


/*
 * rest_pins configuration
 *
 */

#define ALT_MODULE_CLASS_rest_pins altera_avalon_pio
#define REST_PINS_BASE 0x11020
#define REST_PINS_BIT_CLEARING_EDGE_REGISTER 0
#define REST_PINS_BIT_MODIFYING_OUTPUT_REGISTER 0
#define REST_PINS_CAPTURE 0
#define REST_PINS_DATA_WIDTH 3
#define REST_PINS_DO_TEST_BENCH_WIRING 0
#define REST_PINS_DRIVEN_SIM_VALUE 0
#define REST_PINS_EDGE_TYPE "NONE"
#define REST_PINS_FREQ 50000000
#define REST_PINS_HAS_IN 0
#define REST_PINS_HAS_OUT 1
#define REST_PINS_HAS_TRI 0
#define REST_PINS_IRQ -1
#define REST_PINS_IRQ_INTERRUPT_CONTROLLER_ID -1
#define REST_PINS_IRQ_TYPE "NONE"
#define REST_PINS_NAME "/dev/rest_pins"
#define REST_PINS_RESET_VALUE 0
#define REST_PINS_SPAN 16
#define REST_PINS_TYPE "altera_avalon_pio"


/*
 * row_8 configuration
 *
 */

#define ALT_MODULE_CLASS_row_8 altera_avalon_pio
#define ROW_8_BASE 0x11050
#define ROW_8_BIT_CLEARING_EDGE_REGISTER 0
#define ROW_8_BIT_MODIFYING_OUTPUT_REGISTER 0
#define ROW_8_CAPTURE 0
#define ROW_8_DATA_WIDTH 8
#define ROW_8_DO_TEST_BENCH_WIRING 0
#define ROW_8_DRIVEN_SIM_VALUE 0
#define ROW_8_EDGE_TYPE "NONE"
#define ROW_8_FREQ 50000000
#define ROW_8_HAS_IN 0
#define ROW_8_HAS_OUT 1
#define ROW_8_HAS_TRI 0
#define ROW_8_IRQ -1
#define ROW_8_IRQ_INTERRUPT_CONTROLLER_ID -1
#define ROW_8_IRQ_TYPE "NONE"
#define ROW_8_NAME "/dev/row_8"
#define ROW_8_RESET_VALUE 0
#define ROW_8_SPAN 16
#define ROW_8_TYPE "altera_avalon_pio"


/*
 * sysid_qsys_0 configuration
 *
 */

#define ALT_MODULE_CLASS_sysid_qsys_0 altera_avalon_sysid_qsys
#define SYSID_QSYS_0_BASE 0x11080
#define SYSID_QSYS_0_ID 0
#define SYSID_QSYS_0_IRQ -1
#define SYSID_QSYS_0_IRQ_INTERRUPT_CONTROLLER_ID -1
#define SYSID_QSYS_0_NAME "/dev/sysid_qsys_0"
#define SYSID_QSYS_0_SPAN 8
#define SYSID_QSYS_0_TIMESTAMP 1774472028
#define SYSID_QSYS_0_TYPE "altera_avalon_sysid_qsys"


/*
 * timer_0 configuration
 *
 */

#define ALT_MODULE_CLASS_timer_0 altera_avalon_timer
#define TIMER_0_ALWAYS_RUN 0
#define TIMER_0_BASE 0x11000
#define TIMER_0_COUNTER_SIZE 32
#define TIMER_0_FIXED_PERIOD 0
#define TIMER_0_FREQ 50000000
#define TIMER_0_IRQ 1
#define TIMER_0_IRQ_INTERRUPT_CONTROLLER_ID 0
#define TIMER_0_LOAD_VALUE 49999
#define TIMER_0_MULT 0.001
#define TIMER_0_NAME "/dev/timer_0"
#define TIMER_0_PERIOD 1
#define TIMER_0_PERIOD_UNITS "ms"
#define TIMER_0_RESET_OUTPUT 0
#define TIMER_0_SNAPSHOT 1
#define TIMER_0_SPAN 32
#define TIMER_0_TICKS_PER_SEC 1000
#define TIMER_0_TIMEOUT_PULSE_OUTPUT 0
#define TIMER_0_TYPE "altera_avalon_timer"

#endif /* __SYSTEM_H_ */
