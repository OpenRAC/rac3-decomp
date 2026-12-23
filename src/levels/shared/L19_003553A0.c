#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L19_003553A0 */
typedef struct {
    s32 target_a;
    s32 target_b;
    s32 watch_a;
    s32 watch_b;
    s32 hits_left;
    s32 start_hidden;
    s32 pad18;
    u8 *breaker;
    u8 pad20[4];
    f32 fade;
} V_003553A0;

extern u8 *D_L19_001DF71C_003553A0;
__asm__(".extern D_L19_001DD6C4, 4");
extern f32 D_L19_001DD6C4;
__asm__(".extern D_L19_001DD6C0, 4");
extern f32 D_L19_001DD6C0;
__asm__(".extern D_L19_001DD6BC, 4");
extern f32 D_L19_001DD6BC;
__asm__(".extern D_L19_001DD6B8, 4");
extern s32 D_L19_001DD6B8;
extern u8 D_L19_001E2100[];
extern void func_L01_004450F0_003553A0(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern f32 func_003C4138(f32 *, f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern u8 *func_L19_0045E1A8(u8 *, u8 *, s32, s32, u8, s16, u8, f32);
extern void func_L01_00404A10_003553A0(void *, void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern void func_L19_003557B0(u8 *);

/* Update of a counted-hit object. While it is in use it shows a marker above itself for the hits
   still needed and draws its ring effect; once the moby that broke it is gone it flags up to two
   mobys as triggered, fades out over time and moves to state 4. */
void func_L19_003553A0(u8 *moby) {
    V_003553A0 *pvars = *(V_003553A0 **)(moby + 0x68);
    s32 id;
    u8 *watched;
    u8 breaker_state;
    u8 *camera;
    f32 marker_pos[4] __attribute__((aligned(16)));

    switch (moby[0x20]) {
    case 0:
        if (pvars->start_hidden != 0) {
            *(s32 *)(moby + 0x98) = 0;
            *(u16 *)(moby + 0x34) |= 0x41;
        }
        /* With nothing to watch it skips straight to state 2; case 0 also falls through to the
           check below. */
        pvars->fade = 1.0f;
        if (pvars->watch_a == -1 && pvars->watch_b == -1) {
            func_L01_004450F0_003553A0(moby, 2, -1);
        } else {
            func_L01_004450F0_003553A0(moby, 1, -1);
        }
    /* States 0xFE and 0xFD mean a moby slot is dead; wait in state 1 until both watched mobys
       are. */
    case 1:
        id = pvars->watch_a;
        if (id == -1 || (watched = (u8 *)((id << 8) + (s32)D_L19_001DF71C_003553A0), watched[0x20] == 0xFE) || watched[0x20] == 0xFD) {
            id = pvars->watch_b;
            if (id == -1 || (watched = (u8 *)((id << 8) + (s32)D_L19_001DF71C_003553A0), watched[0x20] == 0xFE) || watched[0x20] == 0xFD) {
                func_L01_004450F0_003553A0(moby, 2, -1);
            }
        }
        break;
    case 3:
        if (pvars->breaker == 0 || ((breaker_state = pvars->breaker[0x20]) != 0xFE && breaker_state != 0xFD)) {
            break;
        }
        if (pvars->target_a != -1) {
            func_L01_00456230(D_L19_001DF71C_003553A0 + (pvars->target_a << 8), 1);
        }
        if (pvars->target_b != -1) {
            func_L01_00456230(D_L19_001DF71C_003553A0 + (pvars->target_b << 8), 1);
        }
        func_003C4138(&pvars->fade, 0.0f, 0.019867551f);
        if (pvars->fade <= 0.0f) {
            func_L01_004450F0_003553A0(moby, 4, -1);
        }
        break;
    }
    if (moby[0x31] != 0 && pvars->fade > 0.0f) {
        if (pvars->hits_left != 0) {
            camera = D_L19_001E2100;
            marker_pos[0] = func_0038D098(func_0038DAB8(1.5707964f, *(f32 *)(camera + 0x18))) * D_L19_001DD6C4;
            marker_pos[1] = func_0038D0B0(func_0038DAB8(1.5707964f, *(f32 *)(camera + 0x18))) * D_L19_001DD6C4;
            marker_pos[2] = 0.0f;
            vec_add_ba(marker_pos, marker_pos, moby + 0x10);
            marker_pos[2] += D_L19_001DD6C0;
            func_L19_0045E1A8((u8 *)marker_pos, moby, pvars->hits_left + 2, D_L19_001DD6B8, 0x20, 2, 0xFF, D_L19_001DD6BC);
        }
        if (pvars->fade > 0.0f) {
            func_L01_00404A10_003553A0(func_L19_003557B0, moby);
        }
    }
    if (moby[0x31] != 0) {
        func_L01_00451DB8(moby, (u8 *)pvars + 0x20, 0x80909090, 0x80404040, 0.073303834f);
    }
}
/* localdecomp:end func_L19_003553A0 */
