#include "common.h"

typedef struct { u8 before[0xB8]; s32 count; u8 *table; } CallbackGlobals;
typedef struct { u8 active; u8 pad[0x5F]; } Slot;

/* localdecomp:start func_L39_005F3828 */
extern u8 D_001FE020[];
extern Slot D_L39_002B8DA0[12];
extern void func_L39_005F3B18(Slot *p);

/* Runs the callback of every entry in the sound state's callback table, then updates the active
   line emitters (12 of them). */
void func_L39_005F3828(void) {
    s32 index;
    for (index = 0; index < ((CallbackGlobals *)D_001FE020)->count; index++) {
        u8 *entry = (u8 *)(index * 0x90 + (s32)((CallbackGlobals *)D_001FE020)->table);
        void (*callback)(u8 *) = *(void (**)(u8 *))(entry + 4);
        if (callback) callback(entry);
    }
    for (index = 0; index < 12; index++) {
        if (D_L39_002B8DA0[index].active) func_L39_005F3B18(&D_L39_002B8DA0[index]);
    }
}
/* localdecomp:end func_L39_005F3828 */

/* localdecomp:start func_L39_005F38D0 */
typedef struct {
    unsigned char prefix_00[0x40];
    unsigned char selector_40;
    unsigned char axis_41;
    unsigned char mode_42;
    unsigned char dirty_43;
    unsigned char pad_44[0xB0 - 0x44];
    unsigned int value_B0;
    int value_B4;
} S_5F38D0;

/* from rac2-decomp's func_L00_0035F8D0 */
/* Records the requested reverb type, depth, delay and feedback in the sound state, marking what
   changed so the next sound update applies it. */
void func_L39_005F38D0(int value_b0, int reverb_type, int depth, int delay, int feedback)
{
    S_5F38D0 *state = (S_5F38D0 *)D_001FE020;
    state->value_B0 = value_b0;
    if (state->selector_40 != reverb_type) {
        state->selector_40 = reverb_type;
        state->dirty_43 |= 1;
    }
    if (state->value_B4 != depth) {
        state->value_B4 = depth;
        state->dirty_43 |= 4;
    }
    if (state->axis_41 != delay || state->mode_42 != feedback) {
        state->mode_42 = feedback;
        state->axis_41 = delay;
        state->dirty_43 |= 2;
    }
}
/* localdecomp:end func_L39_005F38D0 */

/* localdecomp:start func_L39_005F3948 */
#include "vu0.h"

extern u8 D_001FE020[];
extern u8 D_001FE070[];
extern s32 D_001D870C_sda;
extern void func_00194670(void);
extern s32 func_00193590(void);
extern void func_00193DF0(void);
extern s32 func_00139E08(s32);
extern void func_003A5620(void);

/* Stops all sounds, waits up to 180 pumps for the driver, then clears the listener history and
   every sound slot. */
void func_L39_005F3948(void) {
    s32 i;
    u8 *slot;

    func_00194670();
    func_00193590();
    func_00193DF0();
    D_001D870C_sda = 0xB4;
    while (func_00193590() != 0) {
        func_00139E08(0);
        if (D_001D870C_sda == 0) {
            break;
        }
        D_001D870C_sda--;
    }
    for (i = 3; i >= 0; i--) {
        qzero(D_001FE070 + i * 0x10);
    }
    slot = D_001FE020;
    *(s32 *)(slot + 0x48) = 0;
    for (i = 0x33; i >= 0; i--) {
        *(s32 *)(slot + 0xC0) = 0;
        slot[0xD0] = 0;
        slot += 0x80;
    }
    func_003A5620();
}
/* localdecomp:end func_L39_005F3948 */
