#include "common.h"

typedef struct { char pad[0xF0]; void (*fn)(void *); } VT;
typedef struct { char pad[0x60]; VT *vt; } Obj;

/* localdecomp:start func_L39_0068B768 */
/*
 * State step of the PROFILES screen: from the signed-in state it looks at the account state
 * (D_001A43E0[2] is 2): if a flag is set or the pending result is 0x12 it shows the message 10
 * and moves the state machine to 1; if the result is 1 it starts the load, asks for the screen
 * change with func_L39_005BF798(0x12 ...), sets the start state D_L39_00241440 to 1, calls the
 * screen's vtable method +0xF0 (close) and frees the frame, and moves to state 2. Otherwise it
 * moves to state 3.
 */
extern s32 D_001A43E0[];
extern s32 D_001D4CE8_sda;
extern s32 D_001DC3F4_sda;
__asm__(".extern D_L39_00241440, 16");
extern s32 D_L39_00241440;
extern s32 func_L01_00517918(s32);
extern void func_L39_005BF798(s32, s32, s32, s32, s32);
extern void func_L39_00689A70(void);

typedef void (*Fn_0068B768)(void *);
typedef struct {
    u8 pad0[0x60];
    Fn_0068B768 *vt;
} Obj_0068B768;

void func_L39_0068B768(Obj_0068B768 *menu) {
    s32 card_state = D_001A43E0[2];
    s32 result;

    if (card_state == 2) {
        if (D_001A43E0[4] != 0 || (result = D_001D4CE8_sda) == 0x12) {
            /* Releases GUI slot 10. */
            func_L01_00517918(10);
            D_001DC3F4_sda = 1;
            return;
        }
        if (result == 1) {
            func_L39_005BF798(0x12, 1, 3, 0, 0);
            D_L39_00241440 = result;
            menu->vt[60](menu);
            func_L39_00689A70();
            D_001DC3F4_sda = card_state;
            return;
        }
    }
    D_001DC3F4_sda = 3;
}
/* localdecomp:end func_L39_0068B768 */

/* localdecomp:start func_L39_0068B828 */
/*
 * State step of the PROFILES screen: when the account state is 2 it starts the next load
 * (func_L39_005BF798(0x12 ...)), sets the start state to 2, closes the screen (vtable +0xF0)
 * and frees the frame. It always moves the state machine to 2.
 */
__asm__(".extern D_L39_00241440, 16");
void func_L39_0068B828(Obj_0068B768 *menu) {
    if (D_001A43E0[2] == 2) {
        func_L39_005BF798(0x12, 1, 3, 0, 0);
        D_L39_00241440 = 2;
        menu->vt[60](menu);
        func_L39_00689A70();
    }
    D_001DC3F4_sda = 2;
}
/* localdecomp:end func_L39_0068B828 */

/* localdecomp:start func_L39_0068B8A0 */
/*
 * State step of the PROFILES screen: moves the state machine (D_001DC3F4_sda) to 3.
 */
extern s32 D_001DC3F4_sda;

void func_L39_0068B8A0(void) {
    D_001DC3F4_sda = 3;
}
/* localdecomp:end func_L39_0068B8A0 */
