#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/* localdecomp:start func_L09_003D8358 */
extern void destructible_take_damage_us(u8 *);
extern s32 challenge_mode_active(void);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void mat3_from_euler_vu0_us(void *, void *);
extern f32 angle_add_us(f32, f32);
extern f32 fast_sin_us(f32);
extern void vec_set_length_us(void *, void *, f32);
extern void objectives_refresh_all_us(void);
extern void objective_count_add(void *);
extern s32 moby_play_sound_us(s32, s32, void *);
extern s32 moby_debris_throw(void *, s32, void *, s32, s32, f32, f32, f32, f32, s32, f32, f32, s32, s32, f32);
extern void moby_killed_us(void *, s32, s32);
extern void turret_trigger_destruction(void *, s32);
extern s32 func_L01_0032FE90_003D8358(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void moby_remove_us(void *);
extern void moby_colour_pulse(void *, void *, s32, s32, f32);
extern u8 *moby_array_base_tyhrranosis_us;
extern f32 destructible_challenge_health_scale_tyhrranosis_us __attribute__((section(".data")));
extern u8 story_flags_us[];
extern s32 D_L09_001D66B0_003D8358[2];


/* Update for a destructible object with health in its pvars (scaled up in challenge mode). While
   drawn it wobbles with a squash and stretch; when destroyed it awards a flag, notifies linked
   mobys, explodes and removes itself. */
void destructible_l09_update_us(struct Moby *a0) {
    struct DestructibleVars *q;
    struct Moby *o;
    destructible_take_damage_us(a0);
    a0->mode_flags &= ~0x100;
    q = a0->pvar;
    switch (a0->state) {
    case 0: {
        u16 v;
        a0->collision = a0->pclass->collision;
        q->health_8A = q->health_88;
        if (challenge_mode_active() != 0) {
            q->health_8A = q->health_8A * (s32)destructible_challenge_health_scale_tyhrranosis_us;
        }
        v = q->health_8A;
        q->damage.team = 1;
        q->damage.hit_sound = 0;
        q->damage.suckable = 0;
        q->damage.riftable = 0;
        q->damage.aim_height = 0.5f;
        q->damage.life_state = 3;
        q->damage.health = (f32)(s16)v;
        q->damage.look_distance = 0x14;
        q->damage.look_height = 0xE;
        q->damage.max_health = v;
        moby_set_state(a0, 1, -1);
        break;
    }
    case 1:
        if (moby_state_entered(a0) != 0) {
            break;
        }
        if (a0->in_view != 0) {
            f32 f;
            f32 s;
            a0->mode_flags |= 0x100;
            mat3_from_euler_vu0_us(&a0->matrix[0], &a0->rotation);
            f = angle_add_us(q->angle, q->angle2);
            q->angle = f;
            q->angle2 = (q->angle2 - (DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME)) * 0.980000019f + (DEG_TO_RAD(400.0f) * NTSC_FRAME_TIME);
            s = fast_sin_us(f) * 0.02f + 0.99f;
            vec_set_length_us(&a0->matrix[0], &a0->matrix[0], s);
            vec_set_length_us(&a0->matrix[1], &a0->matrix[1], s);
            vec_set_length_us(&a0->matrix[2], &a0->matrix[2], 1.0f / (s * s));
        }
        if (q->moby_index != -1) {
            o = moby_array_base_tyhrranosis_us + (q->moby_index << 8);
            if (o->oclass == 0x1A77) {
                ((DestructibleL09UpdateVars *)o->pvar)->unk_0C = 0;
            }
        }
        break;
    case 2: {
        s16 n = q->award_index;
        if (n < 2) {
            s32 i = n + 0x1A;
            if (story_flags_us[i] == 0) {
                story_flags_us[i] = 1;
                objectives_refresh_all_us();
            }
        }
        if (q->moby_index2 != -1) {
            struct Moby *m = moby_array_base_tyhrranosis_us + (q->moby_index2 << 8);
            if (m->oclass == 0xC2B) {
                objective_count_add(m);
            }
        }
        moby_play_sound_us(0, 0, a0);
        moby_debris_throw(a0, 0x1FFF, D_L09_001D66B0_003D8358, 2, 3, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        moby_killed_us(a0, 0, 3);
        if (q->moby_index != -1) {
            s16 id;
            o = moby_array_base_tyhrranosis_us + (q->moby_index << 8);
            id = o->oclass;
            if (id == 0x1A77) {
                ((DestructibleL09UpdateVars *)o->pvar)->unk_0C = 1;
            } else if (id == 0x1A19) {
                turret_trigger_destruction(o, q->award_index + 0x1A);
            }
        }
        func_L01_0032FE90_003D8358(&a0->position, 0, 0x19, 0x14, 0x14, 0x14, 0x14, 0, 1.25f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 0, 1, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
            0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        moby_remove_us(a0);
        return;
    }
    }
    if (a0->in_view != 0) {
        moby_colour_pulse(a0, q->phase, 0x8A909090, 0x8A303030, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    }
}
/* localdecomp:end func_L09_003D8358 */
