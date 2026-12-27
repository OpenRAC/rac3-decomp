#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_moby_records.h"

/* localdecomp:start func_L01_0034F5F0 */
typedef struct {
    /* 0x00 */ f32 f[4];
} F4_3500C8;
typedef struct {
    /* 0x00 */ f32 f[2];
} F2_3500C8;
typedef struct {
    /* 0x00 */ u8 unk_00[0x31];
    /* 0x31 */ u8 unk_31;
} M31;
typedef struct {
    /* 0x00 */ f32 unk_00;
    /* 0x04 */ s32 colour;
    /* 0x08 */ struct Moby *moby;
    /* 0x0C */ u8 unk_0C;
    /* 0x0D */ u8 unk_0D;
    /* 0x0E */ s8 unk_0E;
    /* 0x0F */ u8 unk_0F;
} MobyFadeEffectVars;
extern F4_3500C8 D_L01_001DD490;
extern F2_3500C8 D_L01_001DD4A0[];
extern F2_3500C8 D_L01_001DD4A8[];
extern F4_3500C8 D_L01_001DD4B0_0034F5F0;
extern s32 rand_below_us(s32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_set_length_us(void *, void *, f32);
extern void vec_random_direction_length(void *, f32, f32);
extern f32 rand_range_us(f32, f32);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 particle_spawn_drift(void *, void *, s32, s32, f32, s32, s32, s32, s32);
extern void moby_set_state(struct Moby *, s32, s32);
extern void moby_set_colour_packed(void *, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 approach_float_us(f32 *, f32, f32);
extern void moby_remove_us(struct Moby *);

/* At the start it gives that moby its class's collision and can burst 30 drifting particles
   around it; when the fade ends it removes itself, after hiding the moby if it faded out. */
void moby_fade_effect_update_us(struct Moby *a0) {
    F4_3500C8 A;
    F2_3500C8 B;
    F2_3500C8 C;
    F4_3500C8 Dd;
    vu0_v4 v40;
    vu0_v4 v50;
    MobyFadeEffectVars *s;
    f32 f20;
    f32 t;
    s32 c;
    s32 i;
    s32 idx;
    s32 o4;
    s32 o8;
    s32 j4;

    s = a0->pvar;
    switch (a0->state) {
    case 0:
        f20 = 0.1f;
        moby_play_sound_us(rand_below_us(2), 0, a0);
        s->moby->mode_flags &= ~0x41;
        s->moby->mode_flags |= ((struct MobyFadeEffectRecord *)s->moby->pclass)->unk_44 & 0x1000;
        s->moby->collision = ((struct MobyFadeEffectRecord *)s->moby->pclass)->collision;
        s->moby->mode_flags |= 0x100;
        vec_set_length_us((u8 *)s->moby + 0xC0, (u8 *)s->moby + 0xC0, f20);
        vec_set_length_us((u8 *)s->moby + 0xD0, (u8 *)s->moby + 0xD0, f20);
        A = D_L01_001DD490;
        B = D_L01_001DD4A0[0];
        C = D_L01_001DD4A8[0];
        Dd = D_L01_001DD4B0_0034F5F0;
        if (s->unk_0D != 0) {
            s->unk_00 = 1.0f;
        } else {
            *(s32 *)&s->unk_00 = 0;
        }
        if (s->unk_0C == 0) {
            for (i = 0; i < 30; i++) {
                idx = i & 1;
                o4 = idx * 4;
                o8 = idx * 8;
                vec_random_direction_length(&v40, 0.0f, *(f32 *)((u8 *)&C + o4) * (f32)s->unk_0E);
                vec_add_ab(&v40, &v40, &s->moby->position);
                t = rand_range_us(0.0f, (f32)s->unk_0E + (f32)s->unk_0E);
                v40.z = v40.z + t;
                j4 = (idx * 2 + 1) * 4;
                c = colour_lerp_us(*(s32 *)((u8 *)&A + o8), *(s32 *)((u8 *)&A + j4), rand_range_us(0.0f, 1.0f));
                f20 = *(f32 *)((u8 *)&B + o4);
                f20 = f20 * (f32)s->unk_0E;
                qzero(&v50);
                v50.z = rand_range_us(*(f32 *)((u8 *)&Dd + o8), *(f32 *)((u8 *)&Dd + j4)) * (f32)s->unk_0E * 0.016666668f;
                particle_spawn_drift(&v40, &v50, c, 0x3C, f20, rand_below_us(0xFF) & 0xFF, 0, s->unk_0F, 0);
            }
        }
        moby_set_state(a0, 1, -1);
        break;
    case 1:
        s->moby->opacity = (s32)(s->unk_00 * 127.0f);
        moby_set_colour_packed(s->moby, colour_lerp_us(0xF0FF2000, s->colour, s->unk_00));
        mat3_from_euler_vu0_us((u8 *)s->moby + 0xC0, (u8 *)s->moby + 0xF0);
        vec_set_length_us((u8 *)s->moby + 0xC0, (u8 *)s->moby + 0xC0, s->unk_00);
        vec_set_length_us((u8 *)s->moby + 0xD0, (u8 *)s->moby + 0xD0, s->unk_00);
        if (s->unk_0D == 0) {
            approach_float_us(&s->unk_00, 1.0f, 0.033333335f);
            if (s->unk_00 == 1.0f) {
                s->moby->mode_flags &= ~0x100;
                s->moby->mode_flags &= ~2;
                moby_set_colour_packed(s->moby, s->colour);
                moby_remove_us(a0);
            }
        } else {
            approach_float_us(&s->unk_00, 0.0f, 0.083333336f);
            if (s->unk_00 == 0.0f) {
                s->moby->mode_flags &= ~0x100;
                s->moby->mode_flags &= ~2;
                moby_set_colour_packed(s->moby, s->colour);
                s->moby->mode_flags |= 1;
                ((M31 *)s->moby)->unk_31 = 0;
                moby_remove_us(a0);
            }
        }
        break;
    }
}
/* localdecomp:end func_L01_0034F5F0 */
