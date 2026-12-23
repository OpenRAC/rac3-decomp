#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/effects/explosion_effect_update.h"
#include "vu0.h"

typedef struct {
    u8 p0[0x10];
    f32 radius;
    s32 timer;
    f32 growth;
    s32 alpha;
    u8 p20[4];
    s32 flash_alpha;
    s32 slot;
} ExplosionVars;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x34 - 0x21];
    u16 h34;
    u8 p36[0x68 - 0x36];
    ExplosionVars *s;
    u8 p6C[0xAA - 0x6C];
    s16 hAA;
} ExplosionMoby;

typedef struct {
    u8 p0[0x30];
    s32 f30;
    u8 p34[4];
    s32 f38;
} ExplosionEmitterStatus;

typedef struct {
    u8 p0[0x7C];
    s32 f7C;
} ExplosionParticleSlot;

typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 f20;
} ExplosionDamageRecord;

typedef struct {
    u8 p0[0x25C0];
    ExplosionMoby *f25C0;
} H_311430;

typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
} ExplosionCameraShake;

extern s32 entity_slot_is_held(s32, s32);
extern void explosion_effect_data_forget(void);
extern void moby_remove(void *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern s32 align_up_16(s32);
extern void gravity_direction(void *, void *, s32);
extern void small_blast_spawn(void *, void *, f32, f32, s32);
extern void explosion_emitter_start(void *, s32, void *, void *, f32);
extern void explosion_debris_burst(void *, void *);
extern s32 sphere_frustum_classify(void *, f32);
extern s32 ball_damage(void *, s32, void *, void *, f32);
extern s32 timer_tick(void *);
extern void *moby_damage_record(void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void explosion_emitter_update(void *);
extern void draw_callback_add(void *, void *);
extern void explosion_effect_draw(void *);

extern ExplosionEmitterStatus *explosion_effect_data;
extern ExplosionEmitterStatus *explosion_effect_data_00311430;
extern ExplosionParticleSlot *explosion_particles;
extern s32 *explosion_dome_particles;
__asm__(".extern D_L01_001E1730, 4");
__asm__(".extern D_L01_001E1730_00311430, 16");
__asm__(".extern D_L01_001E1734_00311430, 16");
__asm__(".extern D_L01_001E1738, 16");
extern ExplosionCameraShake camera_transform;
extern ExplosionMoby *ball_touched_mobys[];
extern u8 hero[];
extern f32 explosion_texture_scroll_v;
extern f32 explosion_texture_scroll_u;
__asm__(".extern D_L01_001DC6A4, 4");
__asm__(".extern D_L01_001DC6A0, 4");

/* localdecomp:start func_L01_00311430 */
/* Update of a large explosion effect. It claims a shared effect slot, shakes the camera
   (probably), throws debris and particles, then grows a blast for 17 frames that damages what it
   touches, fades it over 33 more and waits for the particles to die before removing itself. */
void explosion_effect_update(ExplosionMoby *self) {
    ExplosionVars *pvars;
    u8 *v;
    u8 *q;
    u8 *ip;
    vu0_v4 blast_point;
    vu0_v4 up;
    vu0_v4 vec2;
    vu0_v4 push;
    ExplosionDamageRecord damage;
    s32 out;
    s32 *timer;
    s32 hit_count;
    s32 hits_left;
    u16 t;
    s32 i;
    char *slot_data;
    ExplosionMoby **hit;
    ExplosionParticleSlot *pp;

    pvars = self->s;
    if (self->b20 != 0) {
        if (entity_slot_is_held(self->hAA, pvars->slot) == 0) {
            explosion_effect_data_forget();
            moby_remove(self);
            return;
        }
    }
    v = (u8 *)self + 0x10;
    vec_copy_unless_flag(v, v);
    q = v;
    switch (self->b20) {
    case 0:
        self->b20 = 1;
        pvars->radius = 0.0f;
        pvars->timer = 0x11;
        pvars->growth = 0.8000001f;
        pvars->alpha = 0x7F;
        pvars->flash_alpha = 0x6F;
        pvars->slot = AcquireEntitySlot(self, 0, &out);
        slot_data = entity_slot_data(self->hAA, pvars->slot);
        explosion_effect_data = (ExplosionEmitterStatus *)slot_data;
        explosion_particles = (ExplosionParticleSlot *)align_up_16((s32)(slot_data + 0x50));
        explosion_dome_particles = (s32 *)align_up_16((s32)explosion_particles + 0xA000);
        v = (u8 *)&vec2;
        for (i = 0; i < 0x90; i++) {
            explosion_dome_particles[i] = 0;
        }
        pp = explosion_particles;
        for (i = 0x13F; i >= 0; i--) {
            pp[i].f7C = 0;
        }
        explosion_effect_data_00311430->f30 = 0;
        blast_point = self->pos;
        gravity_direction(q, &up, 1);
        vec_add_ba(&blast_point, &self->pos, &up);
        small_blast_spawn(self, &blast_point, 2.0f, 20.0f, -1);
        explosion_emitter_start(self, 0x11, q, pvars, 0.20000002f);
        explosion_debris_burst(self, q);
        vec2 = blast_point;
        vec2.w = 2.0f;
        if (sphere_frustum_classify(v, 100.0f) != -1) {
            camera_transform.f20 = 0.45f;
            camera_transform.f28 = 0x21;
            camera_transform.f2C = 0;
        }
        /* fall through */
    case 1:
        pvars->flash_alpha -= 5;
        if (pvars->flash_alpha < 0) {
            pvars->flash_alpha = 0;
        }
        timer = &pvars->timer;
        pvars->radius = pvars->radius + pvars->growth;
        hit_count = ball_damage(q, 0, self, 0, (1.0f - (f32)pvars->timer / 17.0f) * 8.0f + 0.001f);
        if (hit_count > 0) {
            hit = ball_touched_mobys;
            hits_left = hit_count;
            do {
                if ((moby_damage_record(*hit) != 0 || ((*hit)->h34 & 0x4000) != 0)
                    && *hit != ((H_311430 *)hero)->f25C0
                    && (*hit)->hAA != 0xA5A) {
                    vec_sub_ab(&push, &(*hit)->pos, &self->pos);
                    vec_set_length(&push, &push, 1.0f);
                    ip = (u8 *)&damage;
                    vec_set_length(ip, ip, 1.0f);
                    damage_info_fill(ip, self, 0x01030000, 1.0f, &push);
                    damage.v = push;
                    t = 3;
                    damage.b19 = t;
                    damage.f20 = 1;
                    damage.v.w = 5627.925f;
                    damage.b18 = 5;
                    t = (*hit)->hAA;
                    damage.h1A = t;
                    damage_queue(*hit, ip);
                }
                hit++;
                hits_left--;
            } while (hits_left != 0);
        }
        if (timer_tick(timer) != 0) {
            self->b20 = 2;
            pvars->timer = 0x21;
        }
        break;
    case 2:
        pvars->radius = pvars->radius + pvars->growth;
        {
            s32 cur = pvars->timer;
            f32 ratio = (f32)cur / 40.0f;
            if (cur == 0x14) {
                explosion_debris_burst(self, v);
            }
            if (timer_tick(&pvars->timer) != 0) {
                if (pvars->alpha != 0) {
                    pvars->alpha = pvars->alpha - 1;
                } else {
                    pvars->alpha = 0;
                    self->b20 = 6;
                }
            } else {
                pvars->alpha = (s32)(ratio * 127.0f);
            }
        }
        break;
    case 6:
        pvars->growth = pvars->growth - 0.020000001f;
        if (pvars->growth < 0.10000001f) {
            pvars->growth = 0.10000001f;
        }
        pvars->radius = pvars->radius + pvars->growth;
        if (explosion_effect_data_00311430->f38 == 0) {
            explosion_effect_data_forget();
            moby_remove(self);
            return;
        }
        break;
    }
    /* Scroll the explosion's texture offsets, kept above -8. */
    explosion_texture_scroll_v = explosion_texture_scroll_v - 0.04f;
    if (explosion_texture_scroll_u < -8.0f) {
        explosion_texture_scroll_u = explosion_texture_scroll_u + 8.0f;
    }
    if (explosion_texture_scroll_v < -8.0f) {
        explosion_texture_scroll_v = explosion_texture_scroll_v + 8.0f;
    }
    explosion_emitter_update(self);
    draw_callback_add((void *)explosion_effect_draw, self);
}
/* localdecomp:end func_L01_00311430 */
