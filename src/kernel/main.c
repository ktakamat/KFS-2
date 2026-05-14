#include "../include/kernel.h"
#include "../include/gdt.h"

void dump_stack(void) {
    uint32_t *esp;
    uint32_t *ebp;

    asm volatile("mov %%esp, %0" : "=r"(esp));
    asm volatile("mov %%ebp, %0" : "=r"(ebp));

    printk("\n--- Stack Dump ---\n");
    printk("ESP (Stack Pointer): %x\n", (uint32_t)esp);
    printk("EBP (Base Pointer) : %x\n", (uint32_t)ebp);
    printk("\nStack Content (top 5 elements):\n");

    for (int i = 0; i < 5; i++) {
        printk(" [%x]: %x\n", (uint32_t)(esp + i), *(esp + i));
    }
    printk("-------------------\n");
}

void kernel_main(void) {
    clear_screen();
    
    kset_color(0x0B);
    init_gdt();

    // mandatory
    uint8_t color = 0x0B;
    put_str(0, 0, "42", color);

    dump_stack();

    while (1) {
        asm volatile("hlt");
    }
    // Bonus for kfs-1
    //kset_color(0x0B);
    //kprint("42\n");

   //kset_color(0x0E); // 黄色
   //kprint("--- KFS_1 Bonus Demo ---\n");

    //kset_color(0x0F); // 白
    //kprint("Cursor is moving: OK\n");

   // kprint("Testing hex output: ");
   // kprint_hex(0xDEADBEEF);
   // kputchar('\n');

   // kprint("Testing scroll:\n");
   // for(int i = 0; i < 30; i++) {
       // kprint("Line ");
       // kprint_int(i);
       // kputchar('\n');
   // }
}
