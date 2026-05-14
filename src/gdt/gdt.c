#include "../include/gdt.h"

// GDTの実体（ポインタ）課題指定のアドレス0x800を指す
gdt_entry_t *gdt_entries = (gdt_entry_t *)0x000000800;
gdt_ptr_t gdt_ptr;

// アセンビリ(boot.S)で定義する予定の関数を宣言
extern void gdt_flush(uint32_t);

// 1つのGDTエントリーを組み立てる補助関数
void gdt_set_gate(int32_t num, uint32_t base, uint32_t limit, uint8_t access, uint8_t gran) {
    gdt_entries[num].base_low = (base & 0xFFFF);
    gdt_entries[num].base_middle = (base >> 16) & 0xFF;
    gdt_entries[num].base_high = (base >> 24) & 0xFF;

    gdt_entries[num].limit_low = (limit & 0xFFFF);
    gdt_entries[num].granularity = ((limit >> 16) & 0x0F);

    gdt_entries[num].granularity |= (gran & 0xF0);
    gdt_entries[num].access = access;
}

void init_gdt() {

    // GDT全体のサイズと場所を指定
    gdt_ptr.limit = (sizeof(gdt_entry_t) * 7) - 1;
    gdt_ptr.base = (uint32_t)gdt_entries;

    // 0番目：Null segment (CPUの決まりで必ず空になる)
    gdt_set_gate(0, 0, 0, 0, 0);

    // 1番目：kernel code (開始:0, サイズ:4GB, 特権:0, 実行/書込)
    gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF);

    // 2番目：kernel Data (開始:0, サイズ:4GB, 特権:0, 実行/書込)
    gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF);

    // 3番目：kernel stack (2番目と同じ権限でok)
    gdt_set_gate(3, 0, 0xFFFFFFFF, 0x92, 0xCF);

    // 4番目：User code (開始:0, サイズ:4GB, 特権:3, 実行/書込)
    gdt_set_gate(4, 0, 0xFFFFFFFF, 0xFA, 0xCF);

    // 5番目：User Data (開始:0, サイズ:4GB, 特権:3, 実行/書込)
    gdt_set_gate(5, 0, 0xFFFFFFFF, 0xF2, 0xCF);

    // 6番目：User Stack　(5番目と同じ権限でOK)
    gdt_set_gate(6, 0, 0xFFFFFFFF, 0xF2, 0xCF);

    // アセンブリの関数を呼び出して、CPUにGDTを登録
    gdt_flush((uint32_t)&gdt_ptr);
}


