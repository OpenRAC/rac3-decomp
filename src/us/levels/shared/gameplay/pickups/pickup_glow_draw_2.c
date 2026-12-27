#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* localdecomp:start func_L39_00560A00 */
#include "vu0.h"
typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} P_00560A00;
typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ P_00560A00 *unk_24;
    /* 0x28 */ u8 pad28[4];
    /* 0x2C */ f32 unk_2C;
} O_00560A00;

extern s32 frame_count_mp_us;
extern f32 D_001DFCAC_sda;
__asm__(".extern D_001DFCAC_sda, 4");
extern f32 D_001DFCB0_sda;
__asm__(".extern D_001DFCB0_sda, 4");
extern s32 D_001DFCB4_sda;
__asm__(".extern D_001DFCB4_sda, 4");
extern s32 D_001DFCB8_sda;
__asm__(".extern D_001DFCB8_sda, 4");
extern void vec_scale_us(void *, void *, f32);
extern s32 colour_lerp_us(f32, s32, s32);
extern s32 particle_spawn_still_mp(void *, s32, s32, s32, s32, s32, s32, s32, f32);

/* Draws four glow sprites around a position scaled down by 1/1024, each with a colour lerped from a
 * rolling counter and a size from the moby's scale, via `particle_spawn_still_mp`. */
void pickup_glow_draw_us(O_00560A00 *o) {
    vu0_v4 v0;
    s32 i;
    s32 idx;
    s32 c;
    f32 f;

    vec_scale_us(&v0, o, 0.0009765625f);
    for (i = 0; i < 4; i++) {
        idx = colour_lerp_us(fabs_asm(0.5f - (f32)(0xFF - ((frame_count_mp_us + i * 0x14) & 0xFF)) / 255.0f), 0x200AD7EC, 0x5AE9F8);
        f = (D_001DFCAC_sda + (f32)i * D_001DFCB0_sda) * (o->unk_2C / o->unk_24->unk_24);
        c = *(u8 *)&frame_count_mp_us;
        if ((i & 2) != 0) {
            c = c * 2;
        }
        if ((i & 1) != 0) {
            c = 0xFF - c;
        }
        particle_spawn_still_mp(&v0, idx, (u8)c, D_001DFCB8_sda, D_001DFCB4_sda, 2, 0, 0, f);
    }
}
/* localdecomp:end func_L39_00560A00 */
