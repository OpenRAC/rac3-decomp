#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_0067EC30 (src/levels/39_multiplayer_menu/L39_0067CE08.c) */
/* localdecomp:start func_L39_0067C110 */
typedef struct MpKeyboardEventBuffer {
    u8 pad0[2];
    u16 count;
    u8 pad4[0xAC];
} MpKeyboardEventBuffer;

extern int mp_network_state_us[];
typedef struct S_0067EC30_D { int a; u8 pad[0x14]; } S_0067EC30_D;
__asm__(".extern D_L39_0024D258_0067C110, 16");
extern int D_L39_0024D258_0067C110;
extern int D_001E19C8_sda;
extern void *func_0011D534(void *, s32, s32);
extern int func_00191788(int, void *);
extern void func_00190FE0(int, int *);
extern int func_00191100(int, MpKeyboardEventBuffer *);
extern void func_00191348(int, MpKeyboardEventBuffer *, int *);
extern void func_00191968(int, void *);
extern int func_001918A8(int);

/* Polls a memory-card style device through `mp_network_state_us`[4]: opens or queries it with the
 * func_0019xxxx calls and returns the result global D_001E19C8 (or the value in D_L39_0024D258
 * after closing it on error). */
int mp_card_poll(void) {
    u8 buf[0x20];
    u8 info[0x10];
    MpKeyboardEventBuffer st;
    int n;

    func_0011D534(&D_L39_0024D258_0067C110, 0, 0x18);
    if (mp_network_state_us[4] == -1) {
        if (func_00191788(0, info) == 0) {
            func_00190FE0(0, &mp_network_state_us[4]);
        }
    } else if (func_00191100(mp_network_state_us[4], &st) == 0) {
        if (st.count != 0) {
            func_00191348(mp_network_state_us[4], &st, &D_L39_0024D258_0067C110);
            for (n = 0; n < st.count; n++) {
            }
            func_00191968(mp_network_state_us[4], buf);
        }
    } else {
        func_001918A8(mp_network_state_us[4]);
        mp_network_state_us[4] = -1;
        return D_L39_0024D258_0067C110;
    }
    return D_001E19C8_sda;
}
/* localdecomp:end func_L39_0067C110 */
