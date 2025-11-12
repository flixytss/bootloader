#pragma once

#include <stdint.h>
#include "../../console.h"
#include "../../memory.h"

typedef          int   s32int;
typedef          short s16int;
typedef          char  s8int;

struct gdt_entry_struct
{
   u16 limit_low;           // The lower 16 bits of the limit.
   u16 base_low;            // The lower 16 bits of the base.
   u8  base_middle;         // The next 8 bits of the base.
   u8  access;              // Access flags, determine what ring this segment can be used in.
   u8  granularity;
   u8  base_high;           // The last 8 bits of the base.
} __attribute__((packed));
typedef struct gdt_entry_struct gdt_entry_t; 

struct gdt_ptr_struct
{
   u16 limit;               // The upper 16 bits of all selector limits.
   u32 base;                // The address of the first gdt_entry_t struct.
}
 __attribute__((packed));
typedef struct gdt_ptr_struct gdt_ptr_t;

struct idt_entry_struct
{
   u16 base_lo;
   u16 sel;
   u8  always0;
   u8  flags;
   u16 base_hi;
} __attribute__((packed));
typedef struct idt_entry_struct idt_entry_t;

struct idt_ptr_struct
{
   u16 limit;
   u32 base;
} __attribute__((packed));
typedef struct idt_ptr_struct idt_ptr_t;

extern void isr0 ();
extern void isr1 ();
extern void isr2 ();
extern void isr3 ();
extern void isr4 ();
extern void isr5 ();
extern void isr6 ();
extern void isr7 ();
extern void isr8 ();
extern void isr9 ();
extern void isr10 ();
extern void isr11 ();
extern void isr12 ();
extern void isr13 ();
extern void isr14 ();
extern void isr15 ();
extern void isr16 ();
extern void isr17 ();
extern void isr18 ();
extern void isr19 ();
extern void isr20 ();
extern void isr21 ();
extern void isr22 ();
extern void isr23 ();
extern void isr24 ();
extern void isr25 ();
extern void isr26 ();
extern void isr27 ();
extern void isr28 ();
extern void isr29 ();
extern void isr30 ();
extern void isr31(); 

extern void irq0();
extern void irq1();
extern void irq1_stub_keyboard();
extern void irq2();
extern void irq3();
extern void irq4();
extern void irq5();
extern void irq6();
extern void irq7();
extern void irq8();
extern void irq9();
extern void irq10();
extern void irq11();
extern void irq12();
extern void irq13();
extern void irq14();
extern void irq15();

static void init_descriptor_tables();

extern void gdt_flush(u32);

static void init_gdt();
static void gdt_set_gate(s32int,u32,u32,u8,u8);

static gdt_entry_t gdt_entries[5];
static gdt_ptr_t   gdt_ptr;
static idt_entry_t idt_entries[256];
static idt_ptr_t   idt_ptr;

static void init_gdt()
{
   gdt_ptr.limit = (sizeof(gdt_entry_t) * 5) - 1;
   gdt_ptr.base  = (u32)&gdt_entries;

   gdt_set_gate(0, 0, 0, 0, 0);                // Null segment
   gdt_set_gate(1, 0, 0xFFFFFFFF, 0x9A, 0xCF); // Code segment
   gdt_set_gate(2, 0, 0xFFFFFFFF, 0x92, 0xCF); // Data segment
   gdt_set_gate(3, 0, 0xFFFFFFFF, 0xFA, 0xCF); // User mode code segment
   gdt_set_gate(4, 0, 0xFFFFFFFF, 0xF2, 0xCF); // User mode data segment

   gdt_flush((u32)&gdt_ptr);
}

// Set the value of one GDT entry.
static void gdt_set_gate(s32int num, u32 base, u32 limit, u8 access, u8 gran)
{
   gdt_entries[num].base_low    = (base & 0xFFFF);
   gdt_entries[num].base_middle = (base >> 16) & 0xFF;
   gdt_entries[num].base_high   = (base >> 24) & 0xFF;

   gdt_entries[num].limit_low   = (limit & 0xFFFF);
   gdt_entries[num].granularity = (limit >> 16) & 0x0F;

   gdt_entries[num].granularity |= gran & 0xF0;
   gdt_entries[num].access      = access;
} 
extern void idt_flush(u32);

static void init_idt();
static void idt_set_gate(u8,u32,u16,u8);

static void init_descriptor_tables()
{
  init_gdt();
  init_idt();
}

static void sti()
{
   asm ("sti");
}
static void cli()
{
   asm ("cli");
}
static void halt()
{
   asm ("hlt");
}

static void init_idt()
{
   idt_ptr.limit = sizeof(idt_entry_t) * 256 -1;
   idt_ptr.base  = (u32)&idt_entries;

   memset(&idt_entries, 0, sizeof(idt_entry_t)*256);

   idt_set_gate( 0, (u32)isr0 , 0x08, 0x8E);
   idt_set_gate( 1, (u32)isr1 , 0x08, 0x8E);
   idt_set_gate( 2, (u32)isr2 , 0x08, 0x8E);
   idt_set_gate( 3, (u32)isr3 , 0x08, 0x8E);
   idt_set_gate( 4, (u32)isr4 , 0x08, 0x8E);
   idt_set_gate( 5, (u32)isr5 , 0x08, 0x8E);
   idt_set_gate( 6, (u32)isr6 , 0x08, 0x8E);
   idt_set_gate( 7, (u32)isr7 , 0x08, 0x8E);
   idt_set_gate( 8, (u32)isr8 , 0x08, 0x8E);
   idt_set_gate( 9, (u32)isr9 , 0x08, 0x8E);
   idt_set_gate( 10, (u32)isr10 , 0x08, 0x8E);
   idt_set_gate( 11, (u32)isr11 , 0x08, 0x8E);
   idt_set_gate( 12, (u32)isr12 , 0x08, 0x8E);
   idt_set_gate( 13, (u32)isr13 , 0x08, 0x8E);
   idt_set_gate( 14, (u32)isr14 , 0x08, 0x8E);
   idt_set_gate( 15, (u32)isr15 , 0x08, 0x8E);
   idt_set_gate( 16, (u32)isr16 , 0x08, 0x8E);
   idt_set_gate( 17, (u32)isr17 , 0x08, 0x8E);
   idt_set_gate( 18, (u32)isr18 , 0x08, 0x8E);
   idt_set_gate( 19, (u32)isr19 , 0x08, 0x8E);
   idt_set_gate( 20, (u32)isr20 , 0x08, 0x8E);
   idt_set_gate( 21, (u32)isr21 , 0x08, 0x8E);
   idt_set_gate( 22, (u32)isr22 , 0x08, 0x8E);
   idt_set_gate( 23, (u32)isr23 , 0x08, 0x8E);
   idt_set_gate( 24, (u32)isr24 , 0x08, 0x8E);
   idt_set_gate( 25, (u32)isr25 , 0x08, 0x8E);
   idt_set_gate( 26, (u32)isr26 , 0x08, 0x8E);
   idt_set_gate( 27, (u32)isr27 , 0x08, 0x8E);
   idt_set_gate( 28, (u32)isr28 , 0x08, 0x8E);
   idt_set_gate( 29, (u32)isr29 , 0x08, 0x8E);
   idt_set_gate( 30, (u32)isr30 , 0x08, 0x8E);
   idt_set_gate(31, (u32)isr31, 0x08, 0x8E);

   idt_flush((u32)&idt_ptr);

   sti();

   outb(0x20, 0x11);
   outb(0xA0, 0x11);
   outb(0x21, 0x20);
   outb(0xA1, 0x28);
   outb(0x21, 0x04);
   outb(0xA1, 0x02);
   outb(0x21, 0x01);
   outb(0xA1, 0x01);
   outb(0x21, 0x0);
   outb(0xA1, 0x0);

   outb(0x20, 0x20);
}
static void irq_install()
{
   idt_set_gate(32, (u32)irq0, 0x08, 0x8E);
   idt_set_gate(33, (u32)irq1_stub_keyboard, 0x08, 0x8E);
   idt_set_gate(34, (u32)irq2, 0x08, 0x8E);
   idt_set_gate(35, (u32)irq3, 0x08, 0x8E);
   idt_set_gate(36, (u32)irq4, 0x08, 0x8E);
   idt_set_gate(37, (u32)irq5, 0x08, 0x8E);
   idt_set_gate(38, (u32)irq6, 0x08, 0x8E);
   idt_set_gate(39, (u32)irq7, 0x08, 0x8E);
   idt_set_gate(40, (u32)irq8, 0x08, 0x8E);
   idt_set_gate(41, (u32)irq9, 0x08, 0x8E);
   idt_set_gate(42, (u32)irq10, 0x08, 0x8E);
   idt_set_gate(43, (u32)irq11, 0x08, 0x8E);
   idt_set_gate(44, (u32)irq12, 0x08, 0x8E);
   idt_set_gate(45, (u32)irq13, 0x08, 0x8E);
   idt_set_gate(46, (u32)irq14, 0x08, 0x8E);
   idt_set_gate(47, (u32)irq15, 0x08, 0x8E);

   outb(0x20, 0x20);
}
static void pic_send_eoi(unsigned char irq) {
   if (irq >= 8)
      outb(0xA0, 0x20);
   outb(0x20, 0x20);
}
static void deactivate_irq(size_t irq)
{
   uint8_t mask = inb(0x21);
   outb(0x21, mask | (1 << irq));
}

static void idt_set_gate(u8 num, u32 base, u16 sel, u8 flags)
{
   idt_entries[num].base_lo = base & 0xFFFF;
   idt_entries[num].base_hi = (base >> 16) & 0xFFFF;

   idt_entries[num].sel     = sel;
   idt_entries[num].always0 = 0;
   // We must uncomment the OR below when we get to using user-mode.
   // It sets the interrupt gate's privilege level to 3.
   idt_entries[num].flags   = flags /* | 0x60 */;
} 