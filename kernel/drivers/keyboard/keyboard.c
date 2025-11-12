#include "keyboard.h"
#include <stdbool.h>

static void keyboard_handle();
static char lower_to_upper(char c);
static bool islower(char c);
static bool isupper(char c);

void keyboard_callback(registers_t regs) {
    keyboard_handle();

    outb(0x20, 0x20);
}
static void keyboard_handle()
{
    lastscancode = inb(KEYBOARD_DATA_PORT);

    if(lastscancode & 0x80)
    {
        lastscancode &= 0x7F;
        keys_states[lastscancode] = 0;
    } else
    {
        keys_states[lastscancode] = 1;

        if(keys_states[LEFT_SHIFT])
        {
            capson = true;
        } else
        {
            capson = false;
        }
        if(keys_states[CAPS_LOCK])
        {
            capsLock = !capsLock;
        }
    }
}

// Lower and upper
static char lower_to_upper(char c)
{
    if(isupper(c))return c;
    return (char)c-32;
}
static char upper_to_lower(char c)
{
    if(islower(c))return c;
    return (char)c+32;
}
static bool islower(char c)
{
    if((c>=97)&&(c<=122))
        return true;
    return false;
}
static bool isupper(char c)
{
    if((c>=65)&&(c<=90))
        return true;
    return false;
}
// Lower and upper END

void init_keyboard()
{
    register_interrupt_handler(IRQ1, &keyboard_callback);
}