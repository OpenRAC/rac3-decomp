#include "common.h"
#include "names/us/levels/level_08.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L08_003C73B8 (src/levels/shared/L08_003C73B8.c) */
/* localdecomp:start func_L08_003C50F0 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_003C73B8;
typedef struct { u8 pad0[0x10]; u8 *f10; } S_003C73B8;
__asm__(".extern D_L08_001DE8B8, 4");
__asm__(".extern D_L08_001DE8BC, 4");
__asm__(".extern D_L08_001DE8C0, 4");
__asm__(".extern D_L08_001DE8C4, 4");
__asm__(".extern D_L08_001DE8C8, 4");
__asm__(".extern D_L08_001DE8CC, 4");
__asm__(".extern D_L08_001DE8D0, 4");
__asm__(".extern D_L08_001DE8D4, 4");
__asm__(".extern D_L08_001DE8D8, 4");
__asm__(".extern D_L08_001DE8DC, 4");
__asm__(".extern D_L08_001DE8E0, 4");
extern s32 sprite_jet_sprites_per_frame_us;
extern s32 sprite_jet_sprite_life_ticks_us;
extern s32 sprite_jet_glare_life_ticks_us;
extern s32 sprite_jet_sprite_color_us;
extern s32 sprite_jet_sprite_end_color_us;
extern s32 sprite_jet_sprite_alt_color_us;
extern f32 sprite_jet_sprite_start_size_us;
extern f32 sprite_jet_sprite_end_size_us;
extern f32 sprite_jet_spread_us;
extern f32 sprite_jet_sprite_speed_us;
extern f32 sprite_jet_sprite_gravity_us;
extern S_003C73B8 D_L08_0021EB18_003C50F0;
extern void func_0037E2F0(void *, f32, f32);
extern f32 func_0037E250(f32, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_0037E1D8(s32);
extern s32 func_0037E208(s32, s32);
extern u8 *particle_spawn_spinning_sprite(void *, void *, s32, s32, s32, s32, f32, f32, f32, s32);
extern void particle_spawn_glare_us(void *, void *, s32, f32);

void sprite_jet_emit_us(u8 *m, V4_003C73B8 *a, V4_003C73B8 *b) {
    V4_003C73B8 pos;
    V4_003C73B8 vel;
    u8 *p;
    s32 i;
    s32 col;
    u8 alpha;
    f32 t;
    u8 *e;

    p = *(u8 **)(m + 0x68);
    pos = *a;
    if (*(s32 *)(p + 0x10) < 50) {
        alpha = (*(s32 *)(p + 0x10) * 127.0f) / 50.0f;
    } else {
        alpha = 127;
    }
    for (i = 0; i < sprite_jet_sprites_per_frame_us; i++) {
        t = sprite_jet_spread_us * *(f32 *)(p + 0x14);
        func_0037E2F0(&vel, t * 0.5f, t);
        vec_add_ab(&vel, &vel, b);
        func_00388830(&vel, &vel, func_0037E250(sprite_jet_sprite_speed_us * 0.5f, sprite_jet_sprite_speed_us) * 0.016666668f);
        if (func_0037E1D8(4) != 0) {
            col = sprite_jet_sprite_alt_color_us;
        } else {
            col = sprite_jet_sprite_color_us;
        }
        col |= alpha << 24;
        e = particle_spawn_spinning_sprite(&pos, &vel, sprite_jet_sprite_life_ticks_us, func_0037E208(-2, 2), col, sprite_jet_sprite_end_color_us,
                              sprite_jet_sprite_start_size_us * 210000.0f, sprite_jet_sprite_end_size_us * 210000.0f,
                              func_0037E250(sprite_jet_sprite_gravity_us * 0.3f, sprite_jet_sprite_gravity_us), 0);
        if (e != 0) {
            e[2] = *D_L08_0021EB18_003C50F0.f10;
            e[3] = func_0037E1D8(2) ? 0x48 : 0x44;
        }
    }
    if (func_0037E1D8(6) == 0) {
        particle_spawn_glare_us(&pos, &vel, func_0037E208(sprite_jet_glare_life_ticks_us - 5, sprite_jet_glare_life_ticks_us), func_0037E250(40.0f, 80.0f) * 0.00027777778f);
    }
}
/* localdecomp:end func_L08_003C50F0 */
