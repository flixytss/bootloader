#define KEYBOARD_DATA_PORT      0x60
#define KEYBOARD_STATUS_PORT    0x64

#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wunused-variable"

// KEYS Scancodes
#define KEY_Q 0x10
#define KEY_W 0x11
#define KEY_E 0x12
#define KEY_R 0x13
#define KEY_T 0x14
#define KEY_Y 0x15
#define KEY_U 0x16
#define KEY_I 0x17
#define KEY_O 0x18
#define KEY_P 0x19
#define KEY_A 0x1E
#define KEY_S 0x1F
#define KEY_D 0x20
#define KEY_F 0x21
#define KEY_G 0x22
#define KEY_H 0x23
#define KEY_J 0x24
#define KEY_K 0x25
#define KEY_L 0x26
#define KEY_Z 0x2C
#define KEY_X 0x2D
#define KEY_V 0x2F
#define KEY_B 0x30
#define KEY_N 0x31
#define KEY_M 0x32

// Spanish keyboards
#define KEY_NY 0x27 // FIX

// Others
#define CTRL        0x1D
#define ENTER       0x0D
#define BACKSPACE   0x08
#define ESC         0x1B
#define LEFT_SHIFT  0x2A
#define RIGHT_SHIFT 0x36
#define TAB         0xF
#define CAPS_LOCK   0x3A
#define SUPER_KEY   0x5B
#define ALT         0x38
#define NUM_LOCK    0x45
#define SLASH       0x35
#define ASTERISK    0x37
#define MINUS       0x4A
#define PLUS        0x4E
#define DOT         0x53

#define HOME        0x47
#define END         0x4F
#define PAGE_DOWN   0x51
#define PAGE_UP     0x49
#define INSERT      0x52
#define DELETE      0x53

#define PAUSE_BREAK 0x45
#define SCROLL_LOCK 0x4F

#define ARROW_UP    0x48
#define ARROW_DOWN  0x50
#define ARROW_LEFT  0x4B
#define ARROW_RIGHT 0x4D

#define SERIUS_ACCENT 0x29

// Numbers
#define KEY_ONE     0x2
#define KEY_TWO     0x3
#define KEY_THREE   0x4
#define KEY_FOUR    0x5
#define KEY_FIVE    0x6D
#define KEY_SIX     0x71
#define KEY_SEVEN   0x81
#define KEY_EIGHT   0x93
#define KEY_NINE    0xA4
#define KEY_ZERO    0xB5

// Numpad numbers
#define KEY_NUMPAD_ONE      0x4F
#define KEY_NUMPAD_TWO      0x50
#define KEY_NUMPAD_THREE    0x51
#define KEY_NUMPAD_FOUR     0x4B
#define KEY_NUMPAD_FIVE     0x4C
#define KEY_NUMPAD_SIX      0x4D
#define KEY_NUMPAD_SEVEN    0x47
#define KEY_NUMPAD_EIGHT    0x48
#define KEY_NUMPAD_NINE     0x49
#define KEY_NUMPAD_ZERO     0x52

// F* keys
#define F1  0x3B
#define F2  0x3C
#define F3  0x3D
#define F4  0x3E
#define F5  0x3F
#define F6  0x40
#define F7  0x41
#define F8  0x42
#define F9  0x43
#define F10 0x44
#define F11 0x57
#define F12 0x58

#define MAX_LEN 64

#include <stddef.h>

#include "../../console.h"
#include "../../init/vital/irq.h"

extern void init_keyboard();

static const char scancode_to_ascii_lower[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=', '\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n', 0,
    'a','s','d','f','g','h','j','k','l',';','\'','`', 0,'\\','z',
    'x','c','v','b','n','m',',','.','/', 0, '*', 0, ' ', 0
};
static u8 lastscancode = 0;

static bool keys_states[128] = {0};

/*Keyboard Vars*/
static bool capson = false;
static bool capsLock = false;

#pragma GCC diagnostic pop