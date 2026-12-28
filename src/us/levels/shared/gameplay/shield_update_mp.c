#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/enemy.h"

#include "vu0.h"
#include "structs/mp_hero.h"
#include "structs/sound.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
extern void vec_set_length_us(void *, void *, f32);
extern f32 shield_charger_points_get(void);
extern void moby_play_sound_mp(s32, s32, void *);
extern f32 shield_trail_radius_mp_us;
extern s32 shield_sparkle_particles_mp_us[] __attribute__((section(".sdata")));
extern s16 shield_arc_frames_left_mp_us[] __attribute__((section(".sdata")));

/* localdecomp:start func_L39_00562AB0 */
#include "vu0.h"


extern s32 D_L39_002412A8;
__asm__(".extern D_L39_002412A8, 16");
extern f32 shield_shell_scale_mp_us;
extern s32 shield_bolts_fired_mp_us;
extern s32 shield_flash_frames_mp_us;
extern s32 shield_color_mp_us;
extern s32 shield_flash_color_mp_us;
extern s32 shield_alt_color_mp_us;
extern s32 shield_alt_flash_color_mp_us;
extern s32 shield_sparkle_life_min_mp_us;
extern s32 shield_sparkle_life_max_mp_us;
extern f32 shield_sparkle_size_mp_us;
extern s32 shield_sparkle_alpha_bits_mp_us;
extern f32 shield_arc_step_length_mp_us;
extern u8 mp_sound_state_us[];
__asm__(".extern D_L39_0024B614, 4");
__asm__(".extern D_L39_0024B624, 4");
__asm__(".extern D_L39_0024B628, 4");
__asm__(".extern D_L39_0024B658, 4");
__asm__(".extern D_L39_0024B5F8, 4");
__asm__(".extern D_L39_0024B5FC, 4");
__asm__(".extern D_L39_0024B600, 4");
__asm__(".extern D_L39_0024B604, 4");
__asm__(".extern D_L39_0024B640, 4");
__asm__(".extern D_L39_0024B644, 4");
__asm__(".extern D_L39_0024B648, 4");
__asm__(".extern D_L39_0024B64C, 4");
__asm__(".extern D_L39_0024B650, 4");
extern s32 D_L39_0024D7B0_00562AB0[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas_mp_us[] __attribute__((section(".sdata")));
extern s16 D_L39_0024D7F0_00562AB0[] __attribute__((section(".sdata")));
extern vu0_v4 view_camera_mp_us;
extern u8 particle_texture_table_mp_us[];
extern struct Moby *coll_query_moby_list_us[];
extern vu0_v4 shield_arc_points_mp_us[][10];

extern void shield_charger_tick(void);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern void sound_stop_mp(s32);
extern s32 shield_still_active_mp(u8 *, f32);
extern void explosion_effect_data_forget(void);
extern void moby_remove_us(void *);
extern s32 colour_lerp_us(s32, s32, f32);
extern s32 timer_tick_short_us(void *);
extern s32 timer_tick_us(void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_point_position_us(s32, s32, u8 *);
extern s32 rand_int_mp_us(s32, s32);
extern f32 func_L39_005B25C8_00562AB0(void);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern u8 *particle_spawn_follow_sparkle(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 timer_tick_seconds(void *);
extern s32 ball_damage_us(void *, s32, void *, s32, f32);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void damage_queue(void *, void *);
extern void shield_zap_sparkles_us(void *, s32);
extern void rand_direction_us(void *, f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void vec_rotate_axis_us(void *, void *, void *, f32);
extern void draw_callback2_add(void *, void *);
extern void shield_draw_mp(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ u8 *unk_F8;
} ShieldUpdateMpData;


/* Copies the vector at v to d. */
static __inline__ void vcopy_005635D0(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}

/* Update function of the player's shield. It follows the player, pulses its color, spawns sparkle
   particles and lightning arcs, damages nearby enemies, and removes itself when the shield runs
   out. */
void shield_update_mp_us(u8 *moby)
{
    struct Moby *self = (struct Moby *)moby;
    ShieldVarsMp *v;
    s32 h;
    f32 t;
    s32 i;
    s32 j;
    s32 k;
    s32 b;
    ShieldSparkleMp *p;
    vu0_v4 off;
    vu0_v4 base;
    vu0_v4 pos;
    f32 f;
    ShieldUpdateMpData *g;

    v = self->pvar;
    if (D_L39_002412A8 != 0) {
        return;
    }
    vcopy_005635D0(&self->position, &v->ship->position);
    shield_charger_tick();
    if (D_L39_002412A8 == 0) {
        if (sound_slot_is_playing_mp((s32)self, v->handle) == 0) {
            v->handle = ((s32 (*)(s32, s32, void *))moby_play_sound_mp)(3, 4, self);
        }
    } else if (sound_slot_is_playing_mp(self, v->handle) != 0) {
        h = v->handle;
        if (h != -1 && ((struct SoundSlot *)(mp_sound_state_us + (h << 7)))->owner == self && ((struct SoundSlot *)(mp_sound_state_us + (h << 7)))->state != 0) {
            sound_stop_mp(h);
        }
        v->handle = -1;
    }
    t = shield_charger_points_get();
    if (shield_still_active_mp(moby, t) == 0 || shield_bolts_fired_mp_us == 40) {
        h = v->handle;
        if (h != -1 && ((struct SoundSlot *)(mp_sound_state_us + (h << 7)))->owner == self && ((struct SoundSlot *)(mp_sound_state_us + (h << 7)))->state != 0) {
            sound_stop_mp(h);
        }
        v->handle = -1;
        shield_bolts_fired_mp_us = 0;
        explosion_effect_data_forget();
        moby_play_sound_mp(2, 0, self);
        moby_remove_us(self);
        return;
    }
    if (t != v->shield_points) {
        v->timer = shield_flash_frames_mp_us;
        v->shield_points = t;
    }
    f = (f32)v->timer / (f32)(shield_flash_frames_mp_us);
    if (self->oclass == 0x1B37) {
        v->color = colour_lerp_us(shield_color_mp_us, shield_flash_color_mp_us, f);
    } else {
        v->color = colour_lerp_us(shield_alt_color_mp_us, shield_alt_flash_color_mp_us, f);
    }
    timer_tick_short_us(&v->timer);
    vec_scale_us(&off, (&v->ship->body_moby->matrix[2]), 0.75f);
    vec_add_ba(&self->position, &v->ship->position, &off);
    moby_point_position_us(v->ship->body_moby, 10, (u8 *)&base);

    g = particle_texture_table_mp_us;
    for (i = 0; i < 8; i++) {
        if (((ShieldSparkleMp **)shield_sparkle_particles_mp_us)[i] == 0) {
            s32 n2 = rand_int_mp_us(shield_sparkle_life_min_mp_us, shield_sparkle_life_max_mp_us);

            dir_from_angles_us(&pos, shield_trail_radius_mp_us, func_L39_005B25C8_00562AB0(), func_L39_005B25C8_00562AB0());
            vec_add_ab(&pos, &pos, &base);
            p = ((ShieldSparkleMp **)shield_sparkle_particles_mp_us)[i] = (ShieldSparkleMp *)particle_spawn_follow_sparkle((u8 *)&pos, n2, 2, 1);
            if (p != 0) {
                ShieldSparkleFollowMp *q = &p->sub;

                q->x = p->x - self->position.x;
                q->y = p->y - self->position.y;
                q->z = p->z - self->position.z;
                q->owner = self;
                p->color = shield_sparkle_alpha_bits_mp_us | v->color;
                p->size = shield_sparkle_size_mp_us * 210000.0f;
                p->unk_02 = (g->unk_F8)[1];
                D_L39_0024D7B0_00562AB0[i] = n2;
            }
            p = (ShieldSparkleMp *)particle_spawn_follow_sparkle((u8 *)&pos, n2, 2, 1);
            if (p != 0) {
                ShieldSparkleFollowMp *q = &p->sub;

                q->x = p->x - self->position.x;
                q->y = p->y - self->position.y;
                q->z = p->z - self->position.z;
                q->owner = self;
                p->color = 0x307F7F7F;
                p->size = shield_sparkle_size_mp_us * 210000.0f * 0.3f;
                p->unk_02 = (g->unk_F8)[1];
            }
        } else if (timer_tick_us(&D_L39_0024D7B0_00562AB0[i]) != 0) {
            ((ShieldSparkleMp **)shield_sparkle_particles_mp_us)[i] = 0;
        }
    }

    timer_tick_us(&v->timer2);
    for (j = 0; j < 4; j++) {
        if (timer_tick_short_us(&v->unk_18[j]) != 0) {
            v->unk_20[j] = 0;
        }
    }

    if (timer_tick_seconds(&v->hitTimer) != 0) {
        s32 count = ball_damage_us(&self->position, 1, v->ship->body_moby, 0, shield_shell_scale_mp_us * 0.3f);

        if (count != 0) {
            ShieldZapHitMp hit;
            vu0_v4 a;
            vu0_v4 tip;

            hit.flags = 0x10000;
            hit.unk_20 = 1;
            hit.dir.w = 5627.9248f;
            hit.unk_18 = 3;
            hit.unk_19 = 2;
            hit.oclass = self->oclass;
            hit.src = self;
            hit.unk_1C = 0;
            for (k = 0; k < count; k++) {
                struct Moby *m = coll_query_moby_list_us[k];
                struct DamageRecord *bs;

                if (m->in_view == 0 || m == 0 || m->state == 0xFE || m->state == 0xFD) {
                    continue;
                }
                if ((ShieldTargetClassMp *)m->pclass == 0 || ((ShieldTargetClassMp *)m->pclass)->kind != 5) {
                    continue;
                }
                bs = moby_damage_record_us(m);
                if (bs != 0) {
                    if (bs->health <= 0.0f) {
                        continue;
                    }
                    vec_scale_us(&a, ((u8 *)&self->matrix[2]), bs->aim_height);
                    vec_add_ab(&pos, &m->position, &a);
                } else {
                    vcopy_005635D0(&pos, &m->position);
                }
                vec_sub_ab(&hit.dir, &pos, &self->position);
                vec_set_length_us(&hit, &hit, 1.0f);
                damage_queue(m, &hit);
                vec_scale_us(&a, &hit, shield_shell_scale_mp_us * 0.3f);
                vec_add_ba(&tip, &self->position, &a);
                shield_zap_sparkles_us(&tip, v->color);
                v->hitTimer = 0.5f;
            }
        }
    }

    vcopy_005635D0(&pos, &base);
    for (b = 0; b < 5; b++) {
        if (timer_tick_short_us(&shield_arc_frames_left_mp_us[b]) != 0) {
            shield_arc_frames_left_mp_us[b] = 0;
        }
        if (shield_arc_frames_left_mp_us[b] == 0) {
            vu0_v4 dir;
            vu0_v4 a;
            f32 sign;
            s32 n;

            s32 life = rand_int_mp_us(3, 0x2D);

            sign = 1.0f;
            shield_arc_frames_left_mp_us[b] = life;
            D_L39_0024D7F0_00562AB0[b] = life;
            shield_arc_alphas_mp_us[b] = 0x40;
            rand_direction_us(&dir, shield_arc_step_length_mp_us, shield_arc_step_length_mp_us);
            vcopy_005635D0(&shield_arc_points_mp_us[b][0], &pos);
            shield_arc_points_mp_us[b][0].w = 0.04f;
            for (n = 1; n < 10; n++) {
                vec_sub_ab(&a, &shield_arc_points_mp_us[b][n - 1], &view_camera_mp_us);
                vec_rotate_axis_us(&dir, &dir, &a, rand_range_mp_us(DEG_TO_RAD(5.0f), DEG_TO_RAD(75.0f)) * sign);
                sign = -sign;
                vec_add_ab(&shield_arc_points_mp_us[b][n], &shield_arc_points_mp_us[b][n - 1], &dir);
                shield_arc_points_mp_us[b][n].w = 0.04f;
            }
        }
    }
    draw_callback2_add(shield_draw_mp, moby);
}
/* localdecomp:end func_L39_00562AB0 */
