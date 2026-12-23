#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_005635D0 (src/levels/shared/L39_00563370.c) */
#include "vu0.h"
extern void func_00388830(void *, void *, f32);
extern f32 shield_charger_points_get(void);
extern void moby_play_sound_mp(s32, s32, void *);
extern f32 shield_trail_radius_mp_us;
extern s32 shield_sparkle_particles_mp_us[] __attribute__((section(".sdata")));
extern s16 shield_arc_frames_left_mp_us[] __attribute__((section(".sdata")));

/* localdecomp:start func_L39_00562AB0 */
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
typedef struct {
    u8 pad0[0xD0];
    u8 active;
    u8 padD1[0xB];
    u8 *owner;
} ShieldSoundSlotMp;
extern u8 mp_sound_state_us[];
extern void moby_play_sound_mp(s32, s32, void *);
extern void func_00388830(void *, void *, f32);
extern f32 shield_charger_points_get(void);
extern f32 shield_trail_radius_mp_us;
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
extern s32 shield_sparkle_particles_mp_us[] __attribute__((section(".sdata")));
extern s16 shield_arc_frames_left_mp_us[] __attribute__((section(".sdata")));
extern s32 D_L39_0024D7B0_00562AB0[] __attribute__((section(".sdata")));
extern s16 shield_arc_alphas_mp_us[] __attribute__((section(".sdata")));
extern s16 D_L39_0024D7F0_00562AB0[] __attribute__((section(".sdata")));
extern vu0_v4 view_camera_mp_us;
extern u8 particle_texture_table_mp_us[];
extern ShieldMobyViewMp *coll_query_moby_list_us[];
extern vu0_v4 shield_arc_points_mp_us[][10];

extern void shield_charger_tick(void);
extern s32 sound_slot_is_playing_mp(s32, s32);
extern void sound_stop_mp(s32);
extern s32 shield_still_active_mp(u8 *, f32);
extern void explosion_effect_data_forget(void);
extern void func_003BD360(void *);
extern s32 func_003894A0(s32, s32, f32);
extern s32 func_003883C8(void *);
extern s32 func_00388398(void *);
extern void func_003886E8(void *, void *, f32);
extern void func_003BDA38(s32, s32, u8 *);
extern s32 rand_int_mp_us(s32, s32);
extern f32 func_L39_005B25C8_00562AB0(void);
extern void func_0037E4B8(void *, f32, f32, f32);
extern u8 *particle_spawn_follow_sparkle(u8 *a0, s32 a1, s32 a2, s32 a3);
extern s32 timer_tick_seconds(void *);
extern s32 func_003CF790(void *, s32, void *, s32, f32);
extern u8 *func_0037E0B8(void *);
extern void damage_queue(void *, void *);
extern void shield_zap_sparkles_us(void *, s32);
extern void func_0037E2F0(void *, f32, f32);
extern f32 rand_range_mp_us(f32, f32);
extern void func_00389158(void *, void *, void *, f32);
extern void draw_callback2_add(void *, void *);
extern void shield_draw_mp(u8 *);

static __inline__ void vcopy_005635D0(vu0_v4 *d, vu0_v4 *v)
{
    *d = *v;
}

void shield_update_mp(u8 *arg0)
{
    ShieldMobyViewMp *self = (ShieldMobyViewMp *)arg0;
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
    u8 *g;

    v = self->vars;
    if (D_L39_002412A8 != 0) {
        return;
    }
    vcopy_005635D0(&self->pos, &v->ship->pos);
    shield_charger_tick();
    if (D_L39_002412A8 == 0) {
        if (sound_slot_is_playing_mp((s32)self, v->handle) == 0) {
            v->handle = ((s32 (*)(s32, s32, void *))moby_play_sound_mp)(3, 4, self);
        }
    } else if (sound_slot_is_playing_mp((s32)self, v->handle) != 0) {
        h = v->handle;
        if (h != -1 && ((ShieldSoundSlotMp *)(mp_sound_state_us + (h << 7)))->owner == (u8 *)self && ((ShieldSoundSlotMp *)(mp_sound_state_us + (h << 7)))->active != 0) {
            sound_stop_mp(h);
        }
        v->handle = -1;
    }
    t = shield_charger_points_get();
    if (shield_still_active_mp(arg0, t) == 0 || shield_bolts_fired_mp_us == 40) {
        h = v->handle;
        if (h != -1 && ((ShieldSoundSlotMp *)(mp_sound_state_us + (h << 7)))->owner == (u8 *)self && ((ShieldSoundSlotMp *)(mp_sound_state_us + (h << 7)))->active != 0) {
            sound_stop_mp(h);
        }
        v->handle = -1;
        shield_bolts_fired_mp_us = 0;
        explosion_effect_data_forget();
        moby_play_sound_mp(2, 0, self);
        func_003BD360(self);
        return;
    }
    if (t != v->t) {
        v->timer = shield_flash_frames_mp_us;
        v->t = t;
    }
    f = (f32)v->timer / (f32)(shield_flash_frames_mp_us);
    if (self->oclass == 0x1B37) {
        v->color = func_003894A0(shield_color_mp_us, shield_flash_color_mp_us, f);
    } else {
        v->color = func_003894A0(shield_alt_color_mp_us, shield_alt_flash_color_mp_us, f);
    }
    func_003883C8(&v->timer);
    func_003886E8(&off, v->ship->moby->mE0, 0.75f);
    vec_add_ba(&self->pos, &v->ship->pos, &off);
    func_003BDA38((s32)v->ship->moby, 10, (u8 *)&base);

    g = particle_texture_table_mp_us;
    for (i = 0; i < 8; i++) {
        if (((ShieldSparkleMp **)shield_sparkle_particles_mp_us)[i] == 0) {
            s32 n2 = rand_int_mp_us(shield_sparkle_life_min_mp_us, shield_sparkle_life_max_mp_us);

            func_0037E4B8(&pos, shield_trail_radius_mp_us, func_L39_005B25C8_00562AB0(), func_L39_005B25C8_00562AB0());
            vec_add_ab(&pos, &pos, &base);
            p = ((ShieldSparkleMp **)shield_sparkle_particles_mp_us)[i] = (ShieldSparkleMp *)particle_spawn_follow_sparkle((u8 *)&pos, n2, 2, 1);
            if (p != 0) {
                ShieldSparkleFollowMp *q = &p->sub;

                q->x = p->x - self->pos.x;
                q->y = p->y - self->pos.y;
                q->z = p->z - self->pos.z;
                q->owner = self;
                p->color = shield_sparkle_alpha_bits_mp_us | v->color;
                p->size = shield_sparkle_size_mp_us * 210000.0f;
                p->b2 = (*(u8 **)(g + 0xF8))[1];
                D_L39_0024D7B0_00562AB0[i] = n2;
            }
            p = (ShieldSparkleMp *)particle_spawn_follow_sparkle((u8 *)&pos, n2, 2, 1);
            if (p != 0) {
                ShieldSparkleFollowMp *q = &p->sub;

                q->x = p->x - self->pos.x;
                q->y = p->y - self->pos.y;
                q->z = p->z - self->pos.z;
                q->owner = self;
                p->color = 0x307F7F7F;
                p->size = shield_sparkle_size_mp_us * 210000.0f * 0.3f;
                p->b2 = (*(u8 **)(g + 0xF8))[1];
            }
        } else if (func_00388398(&D_L39_0024D7B0_00562AB0[i]) != 0) {
            ((ShieldSparkleMp **)shield_sparkle_particles_mp_us)[i] = 0;
        }
    }

    func_00388398(&v->t14);
    for (j = 0; j < 4; j++) {
        if (func_003883C8(&v->t18[j]) != 0) {
            v->i20[j] = 0;
        }
    }

    if (timer_tick_seconds(&v->hitTimer) != 0) {
        s32 count = func_003CF790(&self->pos, 1, v->ship->moby, 0, shield_shell_scale_mp_us * 0.3f);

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
                ShieldMobyViewMp *m = coll_query_moby_list_us[k];
                f32 *bs;

                if (m->b31 == 0 || m == 0 || m->state == 0xFE || m->state == 0xFD) {
                    continue;
                }
                if (m->info == 0 || m->info->kind != 5) {
                    continue;
                }
                bs = (f32 *)func_0037E0B8(m);
                if (bs != 0) {
                    if (bs[0] <= 0.0f) {
                        continue;
                    }
                    func_003886E8(&a, self->mE0, bs[4]);
                    vec_add_ab(&pos, &m->pos, &a);
                } else {
                    vcopy_005635D0(&pos, &m->pos);
                }
                vec_sub_ab(&hit.dir, &pos, &self->pos);
                func_00388830(&hit, &hit, 1.0f);
                damage_queue(m, &hit);
                func_003886E8(&a, &hit, shield_shell_scale_mp_us * 0.3f);
                vec_add_ba(&tip, &self->pos, &a);
                shield_zap_sparkles_us(&tip, v->color);
                v->hitTimer = 0.5f;
            }
        }
    }

    vcopy_005635D0(&pos, &base);
    for (b = 0; b < 5; b++) {
        if (func_003883C8(&shield_arc_frames_left_mp_us[b]) != 0) {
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
            func_0037E2F0(&dir, shield_arc_step_length_mp_us, shield_arc_step_length_mp_us);
            vcopy_005635D0(&shield_arc_points_mp_us[b][0], &pos);
            shield_arc_points_mp_us[b][0].w = 0.04f;
            for (n = 1; n < 10; n++) {
                vec_sub_ab(&a, &shield_arc_points_mp_us[b][n - 1], &view_camera_mp_us);
                func_00389158(&dir, &dir, &a, rand_range_mp_us(0.08726646f, 1.3089969f) * sign);
                sign = -sign;
                vec_add_ab(&shield_arc_points_mp_us[b][n], &shield_arc_points_mp_us[b][n - 1], &dir);
                shield_arc_points_mp_us[b][n].w = 0.04f;
            }
        }
    }
    draw_callback2_add(shield_draw_mp, arg0);
}
/* localdecomp:end func_L39_00562AB0 */
