#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_00241128.h"

/* localdecomp:start func_L39_00563370 */
#include "vu0.h"

extern u8 *moby_spawn(s32, s32);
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

typedef struct {
    f32 f0;
    s32 pad4[2];
    s32 fC;
    s32 f10;
    s32 f14;
    s16 a18[4];
    s32 a20[4];
    s32 pad30[4];
    u8 *f40;
} ShieldSpawnVarsMp;

/* Spawns the shield moby (class 0x1B37) for a player, clears the trail and lightning arc state,
   takes its axes from the moby's orientation and returns it. */
u8 *shield_spawn_mp(u8 *player)
{
    u8 *moby;
    ShieldSpawnVarsMp *pvars;
    u8 *trail_points;
    vu0_v4 *r2;

    moby = moby_spawn(0x1B37, 0x80);
    if (moby != 0) {
        pvars = *(ShieldSpawnVarsMp **)(moby + 0x68);
        pvars->f40 = player;
        moby[0x30] = 0xFF;
        moby[0x20] = 1;
        *(u16 *)(moby + 0x34) |= 0x41;
        mat3_from_euler_vu0(moby + 0xC0, moby + 0xF0);
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                shield_trail_point_counts[j] = 0;
            }
        }
        trail_points = shield_trail_offsets;
        vec_set_length(trail_points, moby + 0xC0, shield_trail_radius);
        r2 = (vu0_v4 *)(moby + 0xE0);
        shield_trail_axis_0_mp = *r2;
        vec_set_length(trail_points + 0x140, moby + 0xD0, shield_trail_radius);
        shield_trail_axis_1_mp = *(vu0_v4 *)(moby + 0xC0);
        vec_set_length(trail_points + 0x280, r2, shield_trail_radius);
        shield_trail_axis_2_mp = *(vu0_v4 *)(moby + 0xD0);
        vec_add_ba(trail_points + 0x3C0, moby + 0xC0, r2);
        vec_set_length(trail_points + 0x3C0, trail_points + 0x3C0, shield_trail_radius);
        vec3_cross(shield_trail_axis_3_mp, trail_points + 0x3C0, moby + 0xD0);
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
        pvars->f0 = shield_charger_points_get();
        *(vu0_v4 *)(moby + 0x10) = *(vu0_v4 *)(pvars->f40 + 0xA0);
        pvars->fC = -1;
        pvars->f10 = 0;
        pvars->f14 = 0x19;
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                pvars->a18[j] = 0;
            }
        }
        {
            s32 j;

            for (j = 3; j >= 0; j--) {
                pvars->a20[j] = 0;
            }
        }
        moby_play_sound_mp(1, 0, moby);
    }
    return moby;
}
/* localdecomp:end func_L39_00563370 */

/* localdecomp:start func_L39_005635D0 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x46];
    u8 kind;
} ShieldTargetClassMp;

typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 state;
    u8 pad21[3];
    ShieldTargetClassMp *info;
    u8 pad28[9];
    u8 b31;
    u8 pad32[0x36];
    void *vars;
    u8 pad6C[0x3E];
    s16 oclass;
    u8 padAC[0x34];
    u8 mE0[0x10];
} ShieldMobyViewMp;

typedef struct {
    u8 pad0[0xA0];
    vu0_v4 pos;
    u8 padB0[0x2474];
    ShieldMobyViewMp *moby;
} ShieldPlayerMp;

typedef struct {
    f32 t;
    s16 timer;
    s16 pad6;
    s32 color;
    s32 handle;
    f32 hitTimer;
    s32 t14;
    s16 t18[4];
    s32 i20[4];
    u8 pad30[0x10];
    ShieldPlayerMp *ship;
} ShieldVarsMp;

typedef struct {
    u8 pad0[4];
    ShieldMobyViewMp *owner;
    u8 pad8[8];
    f32 x;
    f32 y;
    f32 z;
} ShieldSparkleFollowMp;

typedef struct {
    u8 pad0[2];
    u8 b2;
    u8 pad3;
    s32 color;
    u8 pad8[4];
    f32 size;
    f32 x;
    f32 y;
    f32 z;
    f32 w;
    ShieldSparkleFollowMp sub;
} ShieldSparkleMp;

typedef struct {
    vu0_v4 dir;
    ShieldMobyViewMp *src;
    s32 flags;
    u8 b18;
    u8 b19;
    s16 oclass;
    s32 i1C;
    s32 i20;
} ShieldZapHitMp;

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
typedef struct {
    u8 pad0[0xD0];
    u8 active;
    u8 padD1[0xB];
    u8 *owner;
} ShieldSoundSlotMp;
extern u8 mp_sound_state[];
extern void moby_play_sound_mp(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 shield_charger_points_get(void);
extern f32 shield_trail_radius;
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
extern s32 shield_sparkle_particles[] __attribute__((section(".sdata")));
extern s16 shield_arc_frames_left[] __attribute__((section(".sdata")));
extern s32 shield_sparkle_timers[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas[] __attribute__((section(".sdata")));
extern s16 shield_arc_lifetimes[] __attribute__((section(".sdata")));
extern vu0_v4 view_camera_mp;
extern u8 particle_texture_table[];
extern ShieldMobyViewMp *coll_query_moby_list[];
extern vu0_v4 shield_arc_points[][10];

extern void shield_charger_tick(void);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern void sound_stop_mp(s32);
extern s32 shield_still_active_mp(u8 *, f32);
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
extern u8 *moby_damage_record(void *);
extern void damage_queue(void *, void *);
extern void shield_zap_sparkles(void *, s32);
extern void rand_direction(void *, f32, f32);
extern f32 rand_range_mp(f32, f32);
extern void vec_rotate_axis(void *, void *, void *, f32);
extern void draw_callback2_add(void *, void *);
extern void shield_draw_mp(u8 *);

/* Copies the vector at v to d. */
static __inline__ void vcopy_005635D0(vu0_v4 *dst, vu0_v4 *src)
{
    *dst = *src;
}

/* Update function of the player's shield. It follows the player, pulses its color, spawns
   sparkle particles and lightning arcs, damages nearby enemies, and removes itself when the
   shield runs out. */
void shield_update_mp(u8 *moby)
{
    ShieldMobyViewMp *self = (ShieldMobyViewMp *)moby;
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
    u8 *g;

    pvars = self->vars;
    if (mp_current_mode != 0) {
        return;
    }
    vcopy_005635D0(&self->pos, &pvars->ship->pos);
    shield_charger_tick();
    if (mp_current_mode == 0) {
        if (sound_slot_is_playing_mp((s32)self, pvars->handle) == 0) {
            pvars->handle = ((s32 (*)(s32, s32, void *))moby_play_sound_mp)(3, 4, self);
        }
    } else if (sound_slot_is_playing_mp((s32)self, pvars->handle) != 0) {
        h = pvars->handle;
        if (h != -1 && ((ShieldSoundSlotMp *)(mp_sound_state + (h << 7)))->owner == (u8 *)self && ((ShieldSoundSlotMp *)(mp_sound_state + (h << 7)))->active != 0) {
            sound_stop_mp(h);
        }
        pvars->handle = -1;
    }
    shield_points = shield_charger_points_get();
    if (shield_still_active_mp(moby, shield_points) == 0 || shield_bolts_fired == 40) {
        h = pvars->handle;
        if (h != -1 && ((ShieldSoundSlotMp *)(mp_sound_state + (h << 7)))->owner == (u8 *)self && ((ShieldSoundSlotMp *)(mp_sound_state + (h << 7)))->active != 0) {
            sound_stop_mp(h);
        }
        pvars->handle = -1;
        shield_bolts_fired = 0;
        explosion_effect_data_forget();
        moby_play_sound_mp(2, 0, self);
        moby_remove(self);
        return;
    }
    if (shield_points != pvars->t) {
        pvars->timer = (shield_flash_frames * 5 + 2) / 6;
        pvars->t = shield_points;
    }
    pulse = (f32)pvars->timer / (f32)((shield_flash_frames * 5 + 2) / 6);
    if (self->oclass == 0x1B37) {
        pvars->color = colour_lerp(shield_color_mp, shield_flash_color_mp, pulse);
    } else {
        pvars->color = colour_lerp(shield_alt_color_mp, shield_alt_flash_color_mp, pulse);
    }
    timer_tick_short(&pvars->timer);
    vec_scale(&offset, pvars->ship->moby->mE0, 0.75f);
    vec_add_ba(&self->pos, &pvars->ship->pos, &offset);
    moby_point_position((s32)pvars->ship->moby, 10, (u8 *)&base);

    g = particle_texture_table;
    for (i = 0; i < 8; i++) {
        if (((ShieldSparkleMp **)shield_sparkle_particles)[i] == 0) {
            s32 n2 = (rand_int_mp(shield_sparkle_life_min, shield_sparkle_life_max) * 5 + 2) / 6;

            dir_from_angles(&pos, shield_trail_radius, rand_angle_mp(), rand_angle_mp());
            vec_add_ab(&pos, &pos, &base);
            p = ((ShieldSparkleMp **)shield_sparkle_particles)[i] = (ShieldSparkleMp *)particle_spawn_follow_sparkle((u8 *)&pos, n2, 2, 1);
            if (p != 0) {
                ShieldSparkleFollowMp *q = &p->sub;

                q->x = p->x - self->pos.x;
                q->y = p->y - self->pos.y;
                q->z = p->z - self->pos.z;
                q->owner = self;
                p->color = shield_sparkle_alpha_bits | pvars->color;
                p->size = shield_sparkle_size * 210000.0f;
                p->b2 = (*(u8 **)(g + 0xF8))[1];
                shield_sparkle_timers[i] = n2;
            }
            p = (ShieldSparkleMp *)particle_spawn_follow_sparkle((u8 *)&pos, n2, 2, 1);
            if (p != 0) {
                ShieldSparkleFollowMp *q = &p->sub;

                q->x = p->x - self->pos.x;
                q->y = p->y - self->pos.y;
                q->z = p->z - self->pos.z;
                q->owner = self;
                p->color = 0x307F7F7F;
                p->size = shield_sparkle_size * 210000.0f * 0.3f;
                p->b2 = (*(u8 **)(g + 0xF8))[1];
            }
        } else if (timer_tick(&shield_sparkle_timers[i]) != 0) {
            ((ShieldSparkleMp **)shield_sparkle_particles)[i] = 0;
        }
    }

    timer_tick(&pvars->t14);
    for (j = 0; j < 4; j++) {
        if (timer_tick_short(&pvars->t18[j]) != 0) {
            pvars->i20[j] = 0;
        }
    }

    if (timer_tick_seconds(&pvars->hitTimer) != 0) {
        s32 count = ball_damage(&self->pos, 1, pvars->ship->moby, 0, shield_shell_scale * 0.3f);

        if (count != 0) {
            ShieldZapHitMp hit;
            vu0_v4 a;
            vu0_v4 tip;

            hit.flags = 0x10000;
            hit.i20 = 1;
            hit.dir.w = 5627.9248f;
            hit.b18 = 3;
            hit.b19 = 2;
            hit.oclass = self->oclass;
            hit.src = self;
            hit.i1C = 0;
            for (k = 0; k < count; k++) {
                ShieldMobyViewMp *m = coll_query_moby_list[k];
                f32 *bs;

                if (m->b31 == 0 || m == 0 || m->state == 0xFE || m->state == 0xFD) {
                    continue;
                }
                if (m->info == 0 || m->info->kind != 5) {
                    continue;
                }
                bs = (f32 *)moby_damage_record(m);
                if (bs != 0) {
                    if (bs[0] <= 0.0f) {
                        continue;
                    }
                    vec_scale(&a, self->mE0, bs[4]);
                    vec_add_ab(&pos, &m->pos, &a);
                } else {
                    vcopy_005635D0(&pos, &m->pos);
                }
                vec_sub_ab(&hit.dir, &pos, &self->pos);
                vec_set_length(&hit, &hit, 1.0f);
                damage_queue(m, &hit);
                vec_scale(&a, &hit, shield_shell_scale * 0.3f);
                vec_add_ba(&tip, &self->pos, &a);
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
