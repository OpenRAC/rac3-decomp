#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/sound.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"

/* localdecomp:start func_L39_00563370 */
#include "vu0.h"

extern struct Moby *moby_spawn(s32, s32);
extern void mat3_from_euler_vu0(void *, void *);
extern void vec_set_length(void *, void *, f32);
extern void vec3_cross(void *, void *, void *);
extern void shield_charger_points(s32);
extern f32 shield_charger_points_get(void);
extern void moby_play_sound_mp(s32, s32, void *);
extern f32 shield_trail_radius;
__asm__(".extern D_L39_0024B518, 4");
extern f32 shield_arc_alpha_scale;
extern u8 shield_trail_offsets[];
extern vu0_v4 shield_trail_axis_0_mp __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D640, 16");
extern vu0_v4 shield_trail_axis_1_mp __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D650, 16");
extern vu0_v4 shield_trail_axis_2_mp __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D660, 16");
extern u8 shield_trail_axis_3_mp[] __attribute__((section(".sdata")));
extern s32 shield_trail_point_counts[] __attribute__((section(".sdata")));
extern s32 shield_sparkle_particles[] __attribute__((section(".sdata")));
extern s16 shield_arc_frames_left[] __attribute__((section(".sdata")));


/* Spawns the shield moby (class 0x1B37) for a player, clears the trail and lightning arc state,
   takes its axes from the moby's orientation and returns it. */
struct Moby *shield_spawn_mp(struct MpHero *player)
{
    struct Moby *moby;
    ShieldSpawnVarsMp *pvars;
    u8 *trail_points;
    vu0_v4 *r2;

    moby = moby_spawn(0x1B37, 0x80);
    if (moby != 0) {
        pvars = moby->pvar;
        pvars->player = player;
        moby->update_dist = 0xFF;
        moby->state = 1;
        moby->mode_flags |= 0x41;
        mat3_from_euler_vu0(moby->matrix, &moby->rotation);
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                shield_trail_point_counts[j] = 0;
            }
        }
        trail_points = shield_trail_offsets;
        vec_set_length(trail_points, moby->matrix, shield_trail_radius);
        r2 = &moby->matrix[2];
        shield_trail_axis_0_mp = *r2;
        vec_set_length(trail_points + 0x140, &moby->matrix[1], shield_trail_radius);
        shield_trail_axis_1_mp = moby->matrix[0];
        vec_set_length(trail_points + 0x280, r2, shield_trail_radius);
        shield_trail_axis_2_mp = moby->matrix[1];
        vec_add_ba(trail_points + 0x3C0, moby->matrix, r2);
        vec_set_length(trail_points + 0x3C0, trail_points + 0x3C0, shield_trail_radius);
        vec3_cross(shield_trail_axis_3_mp, trail_points + 0x3C0, &moby->matrix[1]);
        {
            s32 j;

            for (j = 7; j >= 0; j--) {
                shield_sparkle_particles[j] = 0;
            }
        }
        {
            s32 j;

            for (j = 4; j >= 0; j--) {
                shield_arc_frames_left[j] = 0;
            }
        }
        shield_arc_alpha_scale = 1.0f;
        shield_charger_points(0);
        pvars->unk_00 = shield_charger_points_get();
        moby->position = ((struct MpHero *)pvars->player)->position;
        pvars->unk_0C = -1;
        pvars->unk_10 = 0;
        pvars->unk_14 = 0x19;
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                pvars->unk_18[j] = 0;
            }
        }
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                pvars->unk_20[j] = 0;
            }
        }
        moby_play_sound_mp(1, 0, moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00563370 */

/* localdecomp:start func_L39_005635D0 */
#include "vu0.h"


extern s32 mp_current_mode;
__asm__(".extern D_L39_00241128, 16");
extern f32 shield_shell_scale;
extern s32 shield_bolts_fired;
extern s32 shield_flash_frames;
extern s32 shield_color_mp;
extern s32 shield_flash_color_mp;
extern s32 shield_alt_color_mp;
extern s32 shield_alt_flash_color_mp;
extern s32 shield_sparkle_life_min;
extern s32 shield_sparkle_life_max;
extern f32 shield_sparkle_size;
extern s32 shield_sparkle_alpha_bits;
extern f32 shield_arc_step_length;
extern u8 mp_sound_state[];
__asm__(".extern D_L39_0024B504, 4");
__asm__(".extern D_L39_0024B514, 4");
__asm__(".extern D_L39_0024B518, 4");
__asm__(".extern D_L39_0024B548, 4");
__asm__(".extern D_L39_0024B4E8, 4");
__asm__(".extern D_L39_0024B4EC, 4");
__asm__(".extern D_L39_0024B4F0, 4");
__asm__(".extern D_L39_0024B4F4, 4");
__asm__(".extern D_L39_0024B530, 4");
__asm__(".extern D_L39_0024B534, 4");
__asm__(".extern D_L39_0024B538, 4");
__asm__(".extern D_L39_0024B53C, 4");
__asm__(".extern D_L39_0024B540, 4");
extern s32 shield_sparkle_timers[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas[] __attribute__((section(".sdata")));
extern s16 shield_arc_lifetimes[] __attribute__((section(".sdata")));
extern vu0_v4 view_camera_mp;
extern u8 particle_texture_table[];
extern struct Moby *coll_query_moby_list[];
extern vu0_v4 shield_arc_points[][10];

extern void shield_charger_tick(void);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern void sound_stop_mp(s32);
extern s32 shield_still_active_mp(struct Moby *, f32);
extern void explosion_effect_data_forget(void);
extern void moby_remove(void *);
extern s32 colour_lerp(s32, s32, f32);
extern s32 timer_tick_short(void *);
extern s32 timer_tick(void *);
extern void vec_scale(void *, void *, f32);
extern void moby_point_position(s32, s32, u8 *);
extern s32 rand_int_mp(s32, s32);
extern f32 rand_angle_mp(void);
extern void dir_from_angles(void *, f32, f32, f32);
extern u8 *particle_spawn_follow_sparkle(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 timer_tick_seconds(void *);
extern s32 ball_damage(void *, s32, void *, s32, f32);
extern struct DamageRecord *moby_damage_record(void *);
extern void damage_queue(void *, void *);
extern void shield_zap_sparkles(void *, s32);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void draw_callback2_add(void *, void *);
extern void shield_draw_mp(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0xF8];
    /* 0xF8 */ u8 *unk_F8;
} ShieldSpawnMpData;


/* Copies the vector at v to d. */
static __inline__ void vcopy_005635D0(vu0_v4 *dst, vu0_v4 *src)
{
    *dst = *src;
}

/* Update function of the player's shield. It follows the player, pulses its color, spawns
   sparkle particles and lightning arcs, damages nearby enemies, and removes itself when the
   shield runs out. */
void shield_update_mp(struct Moby *moby)
{
    struct Moby *self = moby;
    ShieldVarsMp *pvars;
    s32 h;
    f32 shield_points;
    s32 i;
    s32 j;
    s32 k;
    s32 b;
    ShieldSparkleMp *p;
    vu0_v4 offset;
    vu0_v4 base;
    vu0_v4 pos;
    f32 pulse;
    ShieldSpawnMpData *g;

    pvars = self->pvar;
    if (mp_current_mode != 0) {
        return;
    }
    vcopy_005635D0(&self->position, &pvars->ship->position);
    shield_charger_tick();
    if (mp_current_mode == 0) {
        if (sound_slot_is_playing_mp((s32)self, pvars->handle) == 0) {
            pvars->handle = ((s32 (*)(s32, s32, void *))moby_play_sound_mp)(3, 4, self);
        }
    } else if (sound_slot_is_playing_mp(self, pvars->handle) != 0) {
        h = pvars->handle;
        if (h != -1 && ((struct SoundSlot *)(mp_sound_state + (h << 7)))->owner == self && ((struct SoundSlot *)(mp_sound_state + (h << 7)))->state != 0) {
            sound_stop_mp(h);
        }
        pvars->handle = -1;
    }
    shield_points = shield_charger_points_get();
    if (shield_still_active_mp(moby, shield_points) == 0 || shield_bolts_fired == 40) {
        h = pvars->handle;
        if (h != -1 && ((struct SoundSlot *)(mp_sound_state + (h << 7)))->owner == self && ((struct SoundSlot *)(mp_sound_state + (h << 7)))->state != 0) {
            sound_stop_mp(h);
        }
        pvars->handle = -1;
        shield_bolts_fired = 0;
        explosion_effect_data_forget();
        moby_play_sound_mp(2, 0, self);
        moby_remove(self);
        return;
    }
    if (shield_points != pvars->shield_points) {
        pvars->timer = (shield_flash_frames * 5 + 2) / 6;
        pvars->shield_points = shield_points;
    }
    pulse = (f32)pvars->timer / (f32)((shield_flash_frames * 5 + 2) / 6);
    if (self->oclass == 0x1B37) {
        pvars->color = colour_lerp(shield_color_mp, shield_flash_color_mp, pulse);
    } else {
        pvars->color = colour_lerp(shield_alt_color_mp, shield_alt_flash_color_mp, pulse);
    }
    timer_tick_short(&pvars->timer);
    vec_scale(&offset, (&pvars->ship->body_moby->matrix[2]), 0.75f);
    vec_add_ba(&self->position, &pvars->ship->position, &offset);
    moby_point_position(pvars->ship->body_moby, 10, (u8 *)&base);

    g = particle_texture_table;
    for (i = 0; i < 8; i++) {
        if (((ShieldSparkleMp **)shield_sparkle_particles)[i] == 0) {
            s32 n2 = (rand_int_mp(shield_sparkle_life_min, shield_sparkle_life_max) * 5 + 2) / 6;

            dir_from_angles(&pos, shield_trail_radius, rand_angle_mp(), rand_angle_mp());
            vec_add_ab(&pos, &pos, &base);
            p = ((ShieldSparkleMp **)shield_sparkle_particles)[i] = (ShieldSparkleMp *)particle_spawn_follow_sparkle((u8 *)&pos, n2, 2, 1);
            if (p != 0) {
                ShieldSparkleFollowMp *q = &p->sub;

                q->x = p->x - self->position.x;
                q->y = p->y - self->position.y;
                q->z = p->z - self->position.z;
                q->owner = self;
                p->color = shield_sparkle_alpha_bits | pvars->color;
                p->size = shield_sparkle_size * 210000.0f;
                p->unk_02 = (g->unk_F8)[1];
                shield_sparkle_timers[i] = n2;
            }
            p = (ShieldSparkleMp *)particle_spawn_follow_sparkle((u8 *)&pos, n2, 2, 1);
            if (p != 0) {
                ShieldSparkleFollowMp *q = &p->sub;

                q->x = p->x - self->position.x;
                q->y = p->y - self->position.y;
                q->z = p->z - self->position.z;
                q->owner = self;
                p->color = 0x307F7F7F;
                p->size = shield_sparkle_size * 210000.0f * 0.3f;
                p->unk_02 = (g->unk_F8)[1];
            }
        } else if (timer_tick(&shield_sparkle_timers[i]) != 0) {
            ((ShieldSparkleMp **)shield_sparkle_particles)[i] = 0;
        }
    }

    timer_tick(&pvars->unk_14);
    for (j = 0; j < 4; j++) {
        if (timer_tick_short(&pvars->unk_18[j]) != 0) {
            pvars->unk_20[j] = 0;
        }
    }

    if (timer_tick_seconds(&pvars->hitTimer) != 0) {
        s32 count = ball_damage(&self->position, 1, pvars->ship->body_moby, 0, shield_shell_scale * 0.3f);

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
                struct Moby *m = coll_query_moby_list[k];
                struct DamageRecord *bs;

                if (m->in_view == 0 || m == 0 || m->state == 0xFE || m->state == 0xFD) {
                    continue;
                }
                if (m->pclass == 0 || ((ShieldTargetClassMp *)m->pclass)->kind != 5) {
                    continue;
                }
                bs = moby_damage_record(m);
                if (bs != 0) {
                    if (bs->health <= 0.0f) {
                        continue;
                    }
                    vec_scale(&a, (&self->matrix[2]), bs->aim_height);
                    vec_add_ab(&pos, &m->position, &a);
                } else {
                    vcopy_005635D0(&pos, &m->position);
                }
                vec_sub_ab(&hit.dir, &pos, &self->position);
                vec_set_length(&hit, &hit, 1.0f);
                damage_queue(m, &hit);
                vec_scale(&a, &hit, shield_shell_scale * 0.3f);
                vec_add_ba(&tip, &self->position, &a);
                shield_zap_sparkles(&tip, pvars->color);
                pvars->hitTimer = 0.5f;
            }
        }
    }

    vcopy_005635D0(&pos, &base);
    for (b = 0; b < 5; b++) {
        if (timer_tick_short(&shield_arc_frames_left[b]) != 0) {
            shield_arc_frames_left[b] = 0;
        }
        if (shield_arc_frames_left[b] == 0) {
            vu0_v4 dir;
            vu0_v4 a;
            f32 sign;
            s32 n;

            s32 life = (rand_int_mp(3, 0x2D) * 5 + 2) / 6;

            sign = 1.0f;
            shield_arc_frames_left[b] = life;
            shield_arc_lifetimes[b] = life;
            shield_arc_alphas[b] = 0x40;
            rand_direction(&dir, shield_arc_step_length, shield_arc_step_length);
            vcopy_005635D0(&shield_arc_points[b][0], &pos);
            shield_arc_points[b][0].w = 0.04f;
            for (n = 1; n < 10; n++) {
                vec_sub_ab(&a, &shield_arc_points[b][n - 1], &view_camera_mp);
                vec_rotate_axis(&dir, &dir, &a, rand_range_mp(0.08726646f, 1.3089969f) * sign);
                sign = -sign;
                vec_add_ab(&shield_arc_points[b][n], &shield_arc_points[b][n - 1], &dir);
                shield_arc_points[b][n].w = 0.04f;
            }
        }
    }
    draw_callback2_add(shield_draw_mp, moby);
}
/* localdecomp:end func_L39_005635D0 */
