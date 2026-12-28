#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

typedef struct {
    /* 0x00 */ u8 unk_00[0x24];
    /* 0x24 */ f32 unk_24;
} PhoenixCollectibleB4GlowClass;

extern void vec_rotate_by_matrix_us(void *, void *, void *);
extern s32 rand_below_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern void particle_spawn_drift(void *, void *, s32, f32, s32, s32, s32, s32, s32);
extern void particle_spawn_still_us(void *, s32, s32, s32, s32, s32, s32, s32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L03_003C1548 */
extern vu0_v4 D_L03_001E24C0_003C1548;
extern u8 D_001DED90_sda[8];
__asm__(".extern D_001DED90_sda, 8");
extern f32 D_001DED54_sda;
__asm__(".extern D_001DED54_sda, 4");
extern f32 D_001DED58_sda_003C1548;
__asm__(".extern D_001DED58_sda_003C1548, 4");
extern f32 D_001DED5C_sda;
__asm__(".extern D_001DED5C_sda, 4");
extern f32 D_001DED60_sda;
__asm__(".extern D_001DED60_sda, 4");
extern s32 D_001DED64_sda;
__asm__(".extern D_001DED64_sda, 4");
extern s32 D_001DED68_sda;
__asm__(".extern D_001DED68_sda, 4");
extern s32 D_001DED6C_sda;
__asm__(".extern D_001DED6C_sda, 4");
extern f32 D_001DED70_sda;
__asm__(".extern D_001DED70_sda, 4");
extern f32 D_001DED74_sda;
__asm__(".extern D_001DED74_sda, 4");
extern s32 D_001DED78_sda;
__asm__(".extern D_001DED78_sda, 4");
extern s32 D_001DED7C_sda;
__asm__(".extern D_001DED7C_sda, 4");
extern f32 D_001DED80_sda;
__asm__(".extern D_001DED80_sda, 4");
extern f32 D_001DED84_sda;
__asm__(".extern D_001DED84_sda, 4");
extern s32 D_001DED88_sda;
__asm__(".extern D_001DED88_sda, 4");
extern s32 D_001DED8C_sda;
__asm__(".extern D_001DED8C_sda, 4");
extern s32 D_001DF540_sda;

/* Draws a looping effect at an offset from the moby: sometimes lays random-velocity particle
 * trails, then spawns four coloured, alpha-pulsing sprites along a line from a fixed point, scaled
 * by the moby's scale over its class's. */
void phoenix_collectible_b4_glow_draw_us(struct Moby *o) {
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 c;
    vu0_v4 d;
    vu0_v4 e;
    s32 i;
    s32 j;

    vec_rotate_by_matrix_us(&a, &D_001DED90_sda, o->matrix);
    vec_add_ab(&a, &a, &o->position);
    if (rand_below_us(4) == 0) {
        vec_random_direction_length(&b, D_001DED54_sda * NTSC_FRAME_TIME, D_001DED58_sda_003C1548 * NTSC_FRAME_TIME);
        particle_spawn_drift(&a, &b, D_001DED68_sda, D_001DED70_sda, D_001DED64_sda, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        for (j = 2; j >= 0; j--) {
            vec_random_direction_length(&c, D_001DED5C_sda * NTSC_FRAME_TIME, D_001DED60_sda * NTSC_FRAME_TIME);
            vec_add_ab(&b, &b, &c);
            particle_spawn_drift(&a, &b, D_001DED6C_sda, D_001DED74_sda, D_001DED64_sda, rand_below_us(0xFF) & 0xFF, 0, 0x40, 0);
        }
    }
    vec_sub_ba(&d, &D_L03_001E24C0_003C1548, &a);
    vec_set_length_us(&d, &d, -0.3f);
    vec_set_length_us(&e, &d, 0.1f);
    vec_add_ab(&d, &d, &a);
    for (i = 0; i < 4; i++) {
        s32 col;
        s32 al;
        col = colour_lerp_us(D_001DED78_sda, D_001DED7C_sda, fabs_asm(0.5f - (f32)(255 - ((D_001DF540_sda + i * 20) & 0xFF)) / 255.0f));
        al = *(u8 *)&D_001DF540_sda;
        if (i & 2) {
            al = al << 1;
        }
        if (i & 1) {
            al = 255 - al;
        }
        particle_spawn_still_us(&d, col, al & 0xFF, D_001DED8C_sda, D_001DED88_sda, 2, 0, 0, (D_001DED80_sda + (f32)i * D_001DED84_sda) * (o->scale / ((PhoenixCollectibleB4GlowClass *)o->pclass)->unk_24));
        vec_add_ab(&d, &d, &e);
    }
}
/* localdecomp:end func_L03_003C1548 */
