#ifndef GDT_H
#define GDT_H 

#include <stdint.h>

// 1つのセグメント(ルール)を表す8バイトの構造体
// サイズ、開始アドレス、アクセス権限、サイズの単位、開始アドレス
// 最後のはコンパイラが勝手に隙間を空けないようにするためのもの(これがないとズレをなく8bitずつ送れない)
struct gdt_entry_struct {
    uint16_t limit_low;
    uint16_t base_low;
    uint8_t base_middle;
    uint8_t access;
    uint8_t granularity;
    uint8_t base_high;
} __attribute__((packed));

typedef struct gdt_entry_struct gdt_entry_t;

// CPUに「GDTはここにありますよ」と教えるための構造体
struct gdt_ptr_struct {
    uint16_t limit;
    uint32_t base;
} __attribute__ ((packed));

typedef struct gdt_ptr_struct gdt_ptr_t;

void init_gdt();

#endif