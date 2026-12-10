#include "memory.h"
#include <stdio.h>
#include <stdint.h>
#include <stdlib.h>
#include "pico/stdlib.h"
#include "hardware/regs/addressmap.h"
#include "command.h"
#include "device.h"
#include "led.h"
extern int main(void);
extern char __flash_binary_start;
extern char __flash_binary_end;
extern char __boot2_start__;
extern char __boot2_end__;
extern char __etext;
extern char __data_start__;
extern char __data_end__;
extern char __bss_start__;
extern char __bss_end__;
extern char __HeapLimit;
extern char __StackBottom;
extern char __StackTop;
static uint32_t data_variable = 100;
static uint32_t bss_variable;
static void row(const char *name, uintptr_t start, uintptr_t end)
{
    printf("%-10s 0x%08x 0x%08x %8u\n", name, (unsigned)start, (unsigned)end, (unsigned)(end - start));
}
void mem_info(void)
{
    uintptr_t image_start = (uintptr_t)&__flash_binary_start, image_end = (uintptr_t)&__flash_binary_end;
    uintptr_t data_start = (uintptr_t)&__data_start__, data_end = (uintptr_t)&__data_end__;
    uintptr_t bss_start = (uintptr_t)&__bss_start__, bss_end = (uintptr_t)&__bss_end__;
    unsigned data = data_end - data_start, bss = bss_end - bss_start;
    unsigned boot2 = (uintptr_t)&__boot2_end__ - (uintptr_t)&__boot2_start__;
    unsigned text = (uintptr_t)&__etext - (uintptr_t)&__boot2_end__;
    unsigned heap = (uintptr_t)&__HeapLimit - bss_end;
    unsigned stack = (uintptr_t)&__StackTop - (uintptr_t)&__StackBottom;
    puts("area       start      end        size");
    row("flash", XIP_BASE, XIP_BASE + PICO_FLASH_SIZE_BYTES);
    row("sram", SRAM_BASE, SRAM_BASE + 264 * 1024);
    row("rom", ROM_BASE, ROM_BASE + 16 * 1024);
    row("image", image_start, image_end);
    row("free", image_end, XIP_BASE + PICO_FLASH_SIZE_BYTES);
    row("boot2", (uintptr_t)&__boot2_start__, (uintptr_t)&__boot2_end__);
    row("text", (uintptr_t)&__boot2_end__, (uintptr_t)&__etext);
    row("data flash", (uintptr_t)&__etext, (uintptr_t)&__etext + data);
    row("data ram", data_start, data_end);
    row("bss", bss_start, bss_end);
    row("heap", bss_end, (uintptr_t)&__HeapLimit);
    row("stack", (uintptr_t)&__StackBottom, (uintptr_t)&__StackTop);
    printf("total\n  flash image %u = boot2 %u + text %u + data %u\n", (unsigned)(image_end-image_start), boot2, text, data);
    printf("  flash free %u of %u\n", (unsigned)(XIP_BASE + PICO_FLASH_SIZE_BYTES-image_end), (unsigned)PICO_FLASH_SIZE_BYTES);
    printf("  ram used %u = data %u + bss %u\n", data+bss, data, bss);
    printf("  ram free %u for heap and %u for stack\n", heap, stack);
}
void fw_info(void)
{
    uint32_t stack_variable = 1946;
    uint32_t *heap_variable = malloc(sizeof(*heap_variable));
    if (heap_variable == NULL) { puts("error: malloc failed"); return; }
    *heap_variable = 1951;
    ++data_variable; ++bss_variable;
    puts("object          address     value");
    printf("main            0x%08x 0x%04x\n", (unsigned)(uintptr_t)main, *(const uint16_t *)((uintptr_t)main & ~1u));
    printf("fw_info         0x%08x 0x%04x\n", (unsigned)(uintptr_t)fw_info, *(const uint16_t *)((uintptr_t)fw_info & ~1u));
    printf("commands        0x%08x\n", (unsigned)(uintptr_t)commands);
    for (uint i = 0; i < command_count; ++i) printf("- %-13s 0x%08x\n", commands[i].name, (unsigned)(uintptr_t)commands[i].handler);
    printf("DEVICE_PROJECT  0x%08x %s\n", (unsigned)(uintptr_t)DEVICE_PROJECT, DEVICE_PROJECT);
    printf("DEVICE_BOARD    0x%08x %s\n", (unsigned)(uintptr_t)DEVICE_BOARD, DEVICE_BOARD);
    printf("data_variable   0x%08x %u\n", (unsigned)(uintptr_t)&data_variable, (unsigned)data_variable);
    printf("bss_variable    0x%08x %u\n", (unsigned)(uintptr_t)&bss_variable, (unsigned)bss_variable);
    printf("stack_variable  0x%08x %u\n", (unsigned)(uintptr_t)&stack_variable, (unsigned)stack_variable);
    printf("heap_variable   0x%08x %u\n", (unsigned)(uintptr_t)heap_variable, (unsigned)*heap_variable);
    free(heap_variable);
}
void boot_info(void)
{
    const uint32_t *vectors = (const uint32_t *)0x10000100;
    volatile uint32_t *gpio_in = (volatile uint32_t *)0xd0000004;
    uint32_t reset = vectors[1];
    printf("vector table   0x10000100\n  stack top    0x%08x\n  reset        0x%08x\n  reset (even) 0x%08x\n", (unsigned)vectors[0], (unsigned)reset, (unsigned)(reset & ~1u));
    printf("gpio in        0xd0000004\n  led bit      %u\n  gpio_get     %u\n", (unsigned)((*gpio_in >> led_pin()) & 1u), gpio_get(led_pin()));
}
