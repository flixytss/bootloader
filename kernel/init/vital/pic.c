#include "gdt_idt.h"
#include "pic.h"

volatile u32 CountDown;

unsigned read_pit_count(void)
{
    unsigned count = 0;

    cli();

    outb(0x42, 0b0000000);

    count = inb(0x40);
    count |= inb(0x40)<<8;

    return count;
}
void set_pit_count(unsigned count)
{
    cli();

    outb(0x40, count&0xFF);
    outb(0x40, (count&0xFF00)>>8);
    return;
}
void pic_remap(u8 offset1, u8 offset2) {
    unsigned char a1, a2;

    a1 = inb(0x21);
    a2 = inb(0xA1);

    outb(0x20, 0x11);
    outb(0xA0, 0x11);
    outb(0x21, offset1);
    outb(0xA1, offset2);
    outb(0x21, 0x04);
    outb(0xA1, 0x02);
    outb(0x21, 0x01);
    outb(0xA1, 0x01);

    outb(0x21, a1);
    outb(0xA1, a2);
}

void sleep(u32 millis)
{
    CountDown = millis;
    while (CountDown > 0) {
        halt();
    }
}