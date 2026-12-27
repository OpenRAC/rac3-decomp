#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"

#include "vu0.h"
#include "structs/moby.h"
#include "structs/effects_types.h"
typedef struct {
    u8 unk_00[0x7C];
    s32 unk_7C;
} ExplosionParticleSlot;
typedef struct {
    u8 unk_00[0x20];
    f32 unk_20;
    u8 unk_24[4];
    s32 unk_28;
    s32 unk_2C;
} ExplosionCameraShake;
extern s32 entity_slot_is_held(s32, s32);
extern void explosion_effect_data_forget(void);
extern void moby_remove_us(void *);
extern void vec_copy_unless_flag(void *, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern s32 align_up_16(s32);
extern void gravity_direction_us(void *, void *, s32);
extern void small_blast_spawn_us(void *, void *, f32, f32, s32);
extern void explosion_emitter_start(void *, s32, void *, void *, f32);
extern void explosion_debris_burst_us(void *, void *);
extern s32 sphere_frustum_classify_us(void *, f32);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern s32 timer_tick_us(void *);
extern void *moby_damage_record_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void damage_queue(void *, void *);
extern void explosion_emitter_update(void *);
extern void func_L01_004026A0_00311140(void *, void *);
extern void explosion_effect_draw(void *);
extern ExplosionEmitterStatus *D_L01_001E17B0_00311140_b;
extern ExplosionEmitterStatus *D_L01_001E17B0_00311140;
extern ExplosionParticleSlot *D_L01_001E17B4_00311140;
extern s32 *D_L01_001E17B8_00311140;
__asm__(".extern D_L01_001E17B0_00311140_b, 4");
__asm__(".extern D_L01_001E17B0_00311140, 16");
__asm__(".extern D_L01_001E17B4_00311140, 16");
__asm__(".extern D_L01_001E17B8_00311140, 16");
extern ExplosionCameraShake D_L01_001E2AC0_00311140;
extern struct Moby *D_L01_001EEB00_00311140[];
extern struct Hero hero_us;
extern f32 explosion_texture_scroll_v_us;
extern f32 explosion_texture_scroll_u_us;
__asm__(".extern D_L01_001DC6E4, 4");
__asm__(".extern D_L01_001DC6E0, 4");

/* localdecomp:start func_L01_00311140 */
void explosion_effect_update_us(struct Moby *self) {
    ExplosionEffectUpdateExplosionVars *s;
    u8 *v;
    u8 *q;
    u8 *ip;
    vu0_v4 vec;
    vu0_v4 d10;
    vu0_v4 vec2;
    vu0_v4 d30;
    ExplosionDamageRecord info;
    s32 out;
    s32 *p;
    s32 n;
    s32 cnt;
    u16 t;
    s32 i;
    char *r;
    struct Moby **tbl;
    ExplosionParticleSlot *pp;

    s = self->pvar;
    if (self->state != 0) {
        if (entity_slot_is_held(self->oclass, s->slot) == 0) {
            explosion_effect_data_forget();
            moby_remove_us(self);
            return;
        }
    }
    v = &self->position;
    vec_copy_unless_flag(v, v);
    q = v;
    switch (self->state) {
    case 0:
        self->state = 1;
        s->radius = 0.0f;
        s->timer = 0x14;
        s->unk_18 = 0.6666667f;
        s->unk_1C = 0x7F;
        s->flash_alpha = 0x6F;
        s->slot = AcquireEntitySlot(self, 0, &out);
        r = entity_slot_data(self->oclass, s->slot);
        D_L01_001E17B0_00311140_b = (ExplosionEmitterStatus *)r;
        D_L01_001E17B4_00311140 = (ExplosionParticleSlot *)align_up_16((s32)(r + 0x50));
        D_L01_001E17B8_00311140 = (s32 *)align_up_16((s32)D_L01_001E17B4_00311140 + 0xA000);
        v = (u8 *)&vec2;
        for (i = 0; i < 0x90; i++) {
            D_L01_001E17B8_00311140[i] = 0;
        }
        pp = D_L01_001E17B4_00311140;
        for (i = 0x13F; i >= 0; i--) {
            pp[i].unk_7C = 0;
        }
        D_L01_001E17B0_00311140->unk_30 = 0;
        vec = self->position;
        gravity_direction_us(q, &d10, 1);
        vec_add_ba(&vec, &self->position, &d10);
        small_blast_spawn_us(self, &vec, 2.0f, 20.0f, -1);
        explosion_emitter_start(self, 0x14, q, s, 0.16666667f);
        explosion_debris_burst_us(self, q);
        vec2 = vec;
        vec2.w = 2.0f;
        if (sphere_frustum_classify_us(v, 100.0f) != -1) {
            D_L01_001E2AC0_00311140.unk_20 = 0.45f;
            D_L01_001E2AC0_00311140.unk_28 = 0x28;
            D_L01_001E2AC0_00311140.unk_2C = 0;
        }
        /* fall through */
    case 1:
        s->flash_alpha -= 5;
        if (s->flash_alpha < 0) {
            s->flash_alpha = 0;
        }
        p = &s->timer;
        s->radius = s->radius + s->unk_18;
        n = ball_damage_us(q, 0, self, 0, (1.0f - (f32)s->timer / 20.0f) * 8.0f + 0.001f);
        if (n > 0) {
            tbl = D_L01_001EEB00_00311140;
            cnt = n;
            do {
                if ((moby_damage_record_us(*tbl) != 0 || ((*tbl)->mode_flags & 0x4000) != 0)
                    && *tbl != hero_us.body_moby
                    && (*tbl)->oclass != 0xA5A) {
                    vec_sub_ab(&d30, &(*tbl)->position, &self->position);
                    vec_set_length_us(&d30, &d30, 1.0f);
                    ip = (u8 *)&info;
                    vec_set_length_us(ip, ip, 1.0f);
                    damage_info_fill(ip, self, 0x01030000, 1.0f, &d30);
                    info.push = d30;
                    t = 3;
                    info.unk_19 = t;
                    info.unk_20 = 1;
                    info.push.w = 5627.925f;
                    info.unk_18 = 5;
                    t = (*tbl)->oclass;
                    info.unk_1A = t;
                    damage_queue(*tbl, ip);
                }
                tbl++;
                cnt--;
            } while (cnt != 0);
        }
        if (timer_tick_us(p) != 0) {
            self->state = 2;
            s->timer = 0x28;
        }
        break;
    case 2:
        s->radius = s->radius + s->unk_18;
        {
            s32 cur = s->timer;
            f32 ratio = (f32)cur / 40.0f;
            if (cur == 0x14) {
                explosion_debris_burst_us(self, v);
            }
            if (timer_tick_us(&s->timer) != 0) {
                if (s->unk_1C != 0) {
                    s->unk_1C = s->unk_1C - 1;
                } else {
                    s->unk_1C = 0;
                    self->state = 6;
                }
            } else {
                s->unk_1C = (s32)(ratio * 127.0f);
            }
        }
        break;
    case 6:
        s->unk_18 = s->unk_18 - 0.016666668f;
        if (s->unk_18 < 0.083333336f) {
            s->unk_18 = 0.083333336f;
        }
        s->radius = s->radius + s->unk_18;
        if (D_L01_001E17B0_00311140->unk_38 == 0) {
            explosion_effect_data_forget();
            moby_remove_us(self);
            return;
        }
        break;
    }
    explosion_texture_scroll_v_us = explosion_texture_scroll_v_us - 0.04f;
    if (explosion_texture_scroll_u_us < -8.0f) {
        explosion_texture_scroll_u_us = explosion_texture_scroll_u_us + 8.0f;
    }
    if (explosion_texture_scroll_v_us < -8.0f) {
        explosion_texture_scroll_v_us = explosion_texture_scroll_v_us + 8.0f;
    }
    explosion_emitter_update(self);
    func_L01_004026A0_00311140(explosion_effect_draw, self);
}
/* localdecomp:end func_L01_00311140 */
