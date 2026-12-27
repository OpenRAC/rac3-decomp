#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

extern u8 *moby_array_us;

/* localdecomp:start func_L03_0032E978 */
#include "vu0.h"
__asm__(".extern D_L03_001DFA1C, 16");
extern void draw_callback2_add(void *, void *);
extern void challenge_draw_opening_fx(void *);
extern void challenge_opening_sparks_us(void *);
extern void approach_eased_us(f32 *, void *, f32, f32, f32, f32);
extern f32 fast_sin_us(f32);
extern f32 fast_cos_us(f32);
extern f32 angle_add_us(f32, f32);
extern s32 class_sound_play(s32, s32, u8 *, s32);
extern void sound_stop_us(s32);

/* Animates the arena sections towards the open mask: four sliding door pairs and a ring of four
   pieces, with their sounds. When sections have just opened it first plays the opening effect.
   Returns 1 while anything is still moving. */
s32 challenge_animate_sections_us(void *arg) {
    struct Moby *a = arg;
    ArenaSectionPvars *s = a->pvar;
    s32 ret = 0;
    int i;
    vu0_v4 v0;
    vu0_v4 v1;
    vu0_v4 v2;
    if (s->unk_F7 != 0 && s->unk_F8 < 2.0f) {
        s->unk_F8 = s->unk_F8 + 0.03f;
        ret = 1;
        draw_callback2_add(challenge_draw_opening_fx, a);
        challenge_opening_sparks_us(a);
        if (s->unk_F8 < 1.0f) return 1;
    }
    for (i = 0; i < 5; i++) {
        f32 tgt = 0.0f;
        if ((s->unk_F6 >> i) & 1) tgt = 1.0f;
        if (__builtin_fabsf(tgt - s->unk_80[i]) > 1e-05f) {
            if (i == 4) {
                f32 ang;
                f32 r, z;
                int j;
                approach_eased_us(&s->unk_80[4], &s->unk_94[4], tgt, 0.005f, 0.005f, 0.005f);
                ang = 0.7853982f;
                r = s->unk_80[4] * 10.5f;
                z = s->unk_80[4] * -0.1f;
                for (j = 0; j < 4; j++) {
                    u8 *m = moby_array_us + (s->ids[j] << 8);
                    *(vu0_q *)&v1 = 0;
                    v1.x = r * fast_sin_us(ang);
                    v1.y = r * fast_cos_us(ang);
                    v1.z = z;
                    v0 = v1;
                    vec_add_ab(m + 0x10, &a->position, &v0);
                    ang = angle_add_us(ang, 1.5707964f);
                    if (s->snd50[j] == -1) s->snd50[j] = class_sound_play(0, 4, m, 0x1936);
                }
            } else {
                f32 k;
                u8 *e0, *e1;
                approach_eased_us(&s->unk_80[i], &s->unk_94[i], tgt, 0.01f, 0.01f, 0.01f);
                e0 = moby_array_us + (s->pair[i][0] << 8);
                e1 = moby_array_us + (s->pair[i][1] << 8);
                k = s->unk_80[i] * 1.7f;
                *(vu0_q *)&v0 = 0;
                *(vu0_q *)&v1 = 0;
                {
                    f32 *p = &(&v0.x)[i % 2];
                    f32 r = *p + ((i < 2) ? 16.65f : -16.65f);
                    *p = r;
                }
                {
                    int j = 1 - i % 2;
                    f32 *q = &(&v1.x)[j];
                    f32 t = *q;
                    if ((u32)(i - 1) >= 2) t -= k; else t += k;
                    *q = t;
                }
                vec_add_ba(&v2, &a->position, &v0);
                v2.z += -0.3f;
                vec_sub_ba(e0 + 0x10, &v2, &v1);
                vec_add_ab(e1 + 0x10, &v2, &v1);
                if (s->snd30[i][0] == -1) s->snd30[i][0] = class_sound_play(1, 4, e1, 0x1936);
                if (s->snd30[i][1] == -1) s->snd30[i][1] = class_sound_play(1, 4, e0, 0x1936);
            }
            ret = 1;
        } else if (i == 4) {
            if (s->snd50[0] != -1) {
                int j;
                for (j = 0; j < 4; j++) {
                    sound_stop_us(s->snd50[j]);
                    s->snd50[j] = -1;
                }
            }
        } else if (s->snd30[i][0] != -1) {
            int j;
            for (j = 0; j < 2; j++) {
                sound_stop_us(s->snd30[i][j]);
                s->snd30[i][j] = -1;
            }
        }
    }
    return ret;
}
/* localdecomp:end func_L03_0032E978 */
