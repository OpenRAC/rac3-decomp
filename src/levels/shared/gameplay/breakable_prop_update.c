#include "common.h"

/* localdecomp:start func_L41_00435AA0 */
typedef int u128_00435AA0 __attribute__((mode(TI)));
typedef union V_00435AA0 {
    u128_00435AA0 q;
    f32 f[4];
} V_00435AA0;

extern u8 D_001DC5F8_sda;
extern f32 D_001DC5FC_sda;
__asm__(".extern D_L41_00242930, 16");
extern u8 D_L41_00242930;
extern s32 func_L01_004561B8(u8 *);
extern u8 *func_L01_00447490(u8 *, s32, s32);
extern s32 func_L39_005BE900(void *, s32, f32);
extern void func_L39_005F33E0(s32, s32, void *);
/* parameter order as func_L01_00452310 (L01_00451A68.c) declares it */
extern void func_L01_00451FE0(void *, s32, void *, f32, f32, f32, f32, s32, f32, f32,
                              s32, s32, s32, s32, f32, f32, s32, s32);
extern void *func_L01_00452460(void *, s32, s32);
extern void func_003C2880(void *);

/* breakable_prop_update: update of a small breakable prop: on its first frame sets the draw distance from D_001DC5F8; a hit of at least 5 damage, when it is on screen, plays a sound and throws pieces (crate_debris_spawn), then spawns class 0x1E43 at its place (moby_spawn_at_moby) and removes the prop; other hits are cleared.
 * @param moby the prop */
void func_L41_00435AA0(u8 *moby) {
    u8 *hit;
    V_00435AA0 centre;

    if (func_L01_004561B8(moby)) {
        moby[0x30] = D_001DC5F8_sda;
    }
    hit = func_L01_00447490(moby, -1, 0);
    if (hit != 0 && 5.0f <= *(f32 *)(hit + 0x2C)) {
        centre.q = *(u128_00435AA0 *)(moby + 0x10);
        centre.f[3] = D_001DC5FC_sda;
        if (func_L39_005BE900(&centre, 0, (f32)D_001DC5F8_sda) >= 0) {
            func_L39_005F33E0(0, 0, moby);
            func_L01_00451FE0(moby, 0x3FFF, &D_L41_00242930, 2.0f, 4.0f, 2.0f, 4.0f, 255, 22.0f, -1.0f,
                              180, 0, 0, 35, 1.0f, 1.0f, 0, 3);
        }
        func_L01_00452460(moby, 0x1E43, 0);
        func_003C2880(moby);
    } else {
        moby[0xA8] = 0xFF;
    }
}
/* localdecomp:end func_L41_00435AA0 */
