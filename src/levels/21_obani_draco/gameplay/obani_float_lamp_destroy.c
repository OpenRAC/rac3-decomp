#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"

/* types of `obani_float_lamp_destroy`, from upstream's L21_003A3BA0.c */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_3A25C0;

/* localdecomp:start func_L21_003A3DE8 */
extern u8 zero_vector_phoenix_attack;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);
extern s32 timer_tick(void *);
extern void obani_breakable_emit_sparks(u8 *);
extern void moby_remove(void *);
/* Breakable object: once damaged it throws debris and bolts and hides, then emits 15 timed
   particle bursts and removes itself. */
void obani_sparking_breakable_update(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        if (damage_queue_get(moby, -1, 0) != 0) {
            moby_play_sound(0, 0, moby);
            ((void (*)(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32))func_L01_00451FE0)(moby, 0x3F, &zero_vector_phoenix_attack, 0xFF, 0xB4, 0, 0, 0x23, 2.0f, 3.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
            func_L01_00451E78(moby, 1, 0.0f);
            *(s32 *)(pvars + 4) = 15;
            moby[0x31] = 0;
            *(u16 *)(moby + 0x34) |= 1;
            moby_set_state(moby, 1, -1);
        }
        break;
    case 1:
        if (timer_tick(pvars) != 0 && *(s32 *)(pvars + 4) > 0) {
            obani_breakable_emit_sparks(moby);
        }
        if (*(s32 *)(pvars + 4) == 0) {
            moby_remove(moby);
        }
        break;
    }
}
/* localdecomp:end func_L21_003A3DE8 */

/* localdecomp:start func_L21_003A3F30 */
/* PAL port of the NTSC-U match src/us/levels/func_L21_003A25C0.c */


extern u8 obani_zero_vector[8];
extern s32 moby_play_sound(s32, s32, void *);
extern void func_L01_00451FE0(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32);
extern void moby_point_position(void *, s32, void *);
extern void glint_pieces_spawn(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 explosion_spawn(f32 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                             s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00451E78(void *, s32, f32);
extern void moby_remove(void *);

/* Destroys the moby with a sound, debris, glint pieces, sparks, an explosion and dropped bolts,
   then removes it. */
void obani_float_lamp_destroy(u8 *moby) {
    V4_3A25C0 position;

    moby_play_sound(0, 0, moby);
    func_L01_00451FE0(moby, 0x3F, obani_zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 0, 3,
                      1.0f, 3.0f, 1.0f, 3.0f, -1.0f, -1.0f, 1.0f, 1.0f);
    moby_point_position(moby, 0, &position);
    glint_pieces_spawn(moby, &position, 0x14, 0, obani_zero_vector, 0x80808080, 0, 75, 1.0f, 3.0f, 0.4f, 0.7f);
    moby_particle_spray(moby, &position, 1.0f, obani_zero_vector, 0xF, 0, 1, 0.050000004f, 2.5f, 5.0f, 1.0f);
    explosion_spawn((f32 *)&position, 0, 0, 0, 0, 2, 5, 0, 0.7f, 0.0f, 0.0f, 0.0f,
                      0, 1, 0, 0, 0, 0, 0x1000000, 0, 0x8080, 0x8040, 0, 0, 0, 0, 0x7F60A0FF, 0x280000FF, 0, 0);
    func_L01_00451E78(moby, 1, 0.0f);
    moby_remove(moby);
}
/* localdecomp:end func_L21_003A3F30 */

/* localdecomp:start func_L21_003A4148 */
typedef int u128_t __attribute__((mode(TI)));

extern void joint_layer_hook(u8 *a0, s32 a1, u8 *a2);
extern s32 rand_below(s32 a0);
extern f32 rand_range(f32 a0, f32 a1);
extern void moby_set_state(u8 *a0, s32 a1, s32 a2);

/* Sets up a floating moby: stores a look-at point 1 unit below it, picks a random turning speed
   and moves it to state 1. */
void obani_float_lamp_init(u8 *moby, u8 *pvars) {
    f32 height;
    joint_layer_hook(moby, 0, pvars);
    *(u8 *)(moby + 0x62) = 0xFF;
    *(u128_t *)(pvars + 0x40) = *(u128_t *)(moby + 0x10);
    height = *(f32 *)(pvars + 0x48);
    *(f32 *)(pvars + 0x48) = height - 1.0f;
    *(f32 *)(pvars + 0x54) = rand_range(0.05f, 0.001f);
    *(f32 *)(pvars + 0x54) = (f32)(rand_below(2) + 1) * *(f32 *)(pvars + 0x54);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L21_003A4148 */
