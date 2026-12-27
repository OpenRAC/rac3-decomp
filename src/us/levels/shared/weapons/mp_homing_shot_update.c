#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_gameplay.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"
#include "structs/enemy.h"


/* localdecomp:start func_L39_00560CF8 */
#include "vu0.h"


extern u8 mp_sound_state_us[];

extern struct CollResult coll_result_mp_us;
extern MpHomingShotPlayerGlobals D_L39_0024CF00_00560CF8 __attribute__((section(".sdata")));
__asm__(".extern D_L39_00242AB0, 16");
extern s32 zero_vector_mp_us;

extern s32 sound_slot_is_playing_mp(s32, s32);
extern s32 moby_play_sound_mp(s32, s32, void *);
extern struct DamageRecord *moby_damage_record_us(s32);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern f32 fast_asin_us(f32);
extern f32 angle_wrap_us(f32);
extern void math_lerp_vec4_us(void *, void *, void *, f32);
extern void vec3_cross_us(void *, void *, void *);
extern f32 vec_length_us(void *);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void player_moby_lists_coll_on(s32);
extern void player_moby_lists_coll_off(void);
extern s32 coll_line_us(void *, void *, s32, void *, void *);
extern void moby_sounds_stop_mp(void *, s32);
extern void moby_set_state(void *, s32, s32);
extern s32 timer_tick_short_us(void *);
extern void moby_point_position_us(void *, s32, void *);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_mp_us(f32, f32);
extern s32 rand_below_mp_us(s32);
extern void vec_random_direction_length(void *, f32, f32);
extern u8 *particle_spawn_flame(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void sound_stop_mp(s32);
extern void moby_remove_us(void *);
extern void projectile_explode_mp(struct Moby *a0, u8 *a1);


/* Casts a collision line from one point to another with the given team's mobys taken into
   account, and returns the result of coll_line. */
static __inline__ s32 collide_005617D8(s32 team, void *from, void *to, s32 flags, void *ignore, void *out) {
    s32 r;
    player_moby_lists_coll_on(team);
    r = coll_line_us(from, to, flags, ignore, out);
    player_moby_lists_coll_off();
    return r;
}

/* Update function of a homing projectile. It steers toward its target within a turn limit,
   explodes on a hit or when its life timer ends, and leaves a flame trail. State 1 stops its
   sound and removes it after a few frames. */
void mp_homing_shot_update_us(MpHomingShotMoby *self) {
    MpHomingShotVars *v = self->pvars;
    f32 np[4] __attribute__((aligned(16)));
    f32 dir[4] __attribute__((aligned(16)));
    f32 d[4] __attribute__((aligned(16)));
    f32 t[4] __attribute__((aligned(16)));
    f32 base[4] __attribute__((aligned(16)));
    f32 step[4] __attribute__((aligned(16)));
    f32 pt[4] __attribute__((aligned(16)));

    switch (self->state) {
    case 0: {
        struct Moby *p;
        struct CollResult *g;
        f32 *pos;
        s32 hit;

        self->counter++;
        if (sound_slot_is_playing_mp((s32)self, v->unk_30) == 0) {
            v->unk_30 = moby_play_sound_mp(0, 4, self);
        }
        p = v->target;
        if (p != 0) {
            struct DamageRecord *q = moby_damage_record_us((s32)p);
            if (p->state == 0xFE || (p->state == 0xFD || (q != 0 && q->health <= 0.0f))) {
                v->target = 0;
            } else if (self->counter >= 6) {
                f32 a;
                f32 s;
                t[0] = p->bsphere.x * 0.0009765625f;
                t[1] = p->bsphere.y * 0.0009765625f;
                t[2] = p->bsphere.z * 0.0009765625f;
                t[3] = 0.0f;
                vec_sub_ba(d, t, self->pos);
                vec_set_length_us(d, d, 1.0f);
                vec_set_length_us(dir, v, 1.0f);
                a = angle_wrap_us(fast_asin_us(vec3_dot_us(d, dir)) + 1.5707964f);
                s = 1.0f;
                if (v->unk_28 < a) {
                    s = v->unk_28 / a;
                }
                math_lerp_vec4_us(d, dir, d, s);
                {
                    f32 *r0 = self->m[0];
                    f32 *r1 = self->m[1];
                    f32 *r2 = self->m[2];
                    vec_set_length_us(d, d, 1.0f);
                    *(vu0_q *)r0 = *(vu0_q *)d;
                    vec3_cross_us(r1, r0, r2);
                    vec3_cross_us(r2, r1, r0);
                }
                self->m[0][3] = 0.0f;
                self->m[1][3] = 0.0f;
                self->m[2][3] = 0.0f;
                vec_set_length_us(v, d, vec_length_us(v));
            }
        }
        vec_add_ba(np, self->pos, v);
        if (v->timer < 12) {
            v->timer++;
        }
        if (v->unk_2C > 0.0f) {
            damage_info_fill(dir, self, 0x10001, 0.0f, &zero_vector_mp_us);
        } else {
            damage_info_fill(dir, self, 0x10001, (f32)v->damage, &zero_vector_mp_us);
        }
        {
            s32 team = -1;
            void *n = v->unk_14;
            pos = self->pos;
            if (D_L39_0024CF00_00560CF8.unk_1C != 0) team = ((MpHomingShotPlayerGlobalsUnk1C *)D_L39_0024CF00_00560CF8.unk_1C)->unk_2548;
            hit = collide_005617D8(team, pos, np, 0, n, dir);
        }
        if (hit != 0 && (g = &coll_result_mp_us)->moby != self->parent && (void *)g->moby != self) {
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 1, -1);
            ((void (*)(void *, void *, s32, s32))projectile_explode_mp)(self, (&g->pos), 10, 1);
            moby_play_sound_mp(1, 0, self);
        } else if (timer_tick_short_us(&v->timer2)) {
            self->collision = 0;
            self->mode_flags = (self->mode_flags | 0x41) & 0xEFFF;
            moby_sounds_stop_mp(self, 1);
            moby_set_state(self, 1, -1);
            ((void (*)(void *, void *, s32, s32))projectile_explode_mp)(self, pos, 10, 1);
            moby_play_sound_mp(1, 0, self);
        } else {
            s32 i;
            moby_point_position_us(self, 1, base);
            vec_scale_us(step, v, 0.2f);
            for (i = 0; i < 5; i++) {
                f32 f = rand_range_mp_us(0.1f, 0.3f) * v->unk_20;
                s32 c = rand_below_mp_us(0xFF);
                vec_random_direction_length(pt, 0.0f, 0.1f);
                vec_add_ba(pt, pt, base);
                particle_spawn_flame(pt, &zero_vector_mp_us, 15, v->color, c, 0x20, 0, f * 210000.0f, f * 0.2f * 210000.0f, 0.0f, 0);
                vec_add_ab(base, base, step);
            }
        }
        *(vu0_q *)self->pos = *(vu0_q *)np;
        break;
    }
    case 1: {
        s32 h = v->unk_30;
        if (h != -1) {
            MpHomingShotSoundSlot *e = (MpHomingShotSoundSlot *)(mp_sound_state_us + (h << 7));
            if (e->unk_DC == self && e->unk_D0 != 0) {
                sound_stop_mp(h);
            }
        }
        v->unk_30 = -1;
        if (--v->timer == -1) {
            moby_remove_us(self);
        }
        break;
    }
    }
}
/* localdecomp:end func_L39_00560CF8 */
