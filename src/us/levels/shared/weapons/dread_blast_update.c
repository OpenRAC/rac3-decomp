#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/weapon.h"
#include "structs/weapons_types.h"
#include "structs/effects_types.h"

/* localdecomp:start func_L01_00390EE0 */


typedef struct {
    u8 unk_00[0x7C];
    s32 unk_7C;
} Pt_392328;


extern void vec_copy_unless_flag(void *, void *);
extern s32 AcquireEntitySlot(void *, s32, void *);
extern char *entity_slot_data(s32, s32);
extern void gravity_direction_us(void *, void *, s32);
extern void small_blast_spawn_us(void *, void *, f32, f32, s32);
extern void debris_burst_spawn_us(void *, void *);
extern s32 ball_damage_us(void *, s32, void *, void *, f32);
extern s32 timer_tick_us(void *);
extern void *moby_damage_record_us(void *);
extern void vec_set_length_us(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern void weapon_acid_mod_us(void *, s32, s32);
extern struct WeaponRow weapon_table_l01_us[];
extern u8 item_weapon_rows_us[];
extern void damage_queue(void *, void *);
extern void draw_callback_add(void *, void *);
extern void dread_flame_emitter_update(s32);
extern s32 entity_slot_is_held(s32, s32);
extern void dread_blast_reset_all(void);
extern void moby_remove_us(u8 *);
extern s32 sphere_in_view(QuadwordVector *, s32, f32);
extern void dread_blast_draw(u8 *);
extern void dread_flame_emitter_start(u8 *, s32, QuadwordVector *, QuadwordVector *, f32);

extern u8 *D_L01_001E2098;
extern DreadBlastUpdateView *D_L01_001E2098_001E2018;
extern Pt_392328 *D_L01_001E209C;
extern s32 *D_L01_001E20A0;
__asm__(".extern D_L01_001E2098, 4");
__asm__(".extern D_L01_001E2098_001E2018, 16");
__asm__(".extern D_L01_001E209C, 16");
__asm__(".extern D_L01_001E20A0, 16");
extern struct CameraTransform camera_transform_us;
extern struct Moby *ball_touched_mobys_us[];
extern struct Hero hero_us;
extern f32 D_L01_001DE03C;
extern f32 D_L01_001DE038;
__asm__(".extern D_L01_001DE03C, 4");
__asm__(".extern D_L01_001DE038, 4");

/* Update of the Dread blast. */
void dread_blast_update_us(struct Moby *self) {
    ExplosionEffectUpdateExplosionVars *s;
    u8 *v;
    u8 *q;
    u8 *ip;
    vu0_v4 vec;
    vu0_v4 d10;
    vu0_v4 vec2;
    vu0_v4 d30;
    DreadBlastHitRecord info;
    s32 out;
    s32 *p;
    s32 n;
    s32 cnt;
    u16 t;
    s32 i;
    char *r;
    struct Moby **tbl;
    Pt_392328 *pp;

    s = self->pvar;
    if (self->state != 0) {
        if (entity_slot_is_held(self->oclass, s->slot) == 0) {
            dread_blast_reset_all();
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
        s->unk_18 = 0.666666687f;
        s->unk_1C = 0x7F;
        s->flash_alpha = 0x6F;
        s->slot = AcquireEntitySlot(self, 0, &out);
        r = entity_slot_data(self->oclass, s->slot);
        D_L01_001E2098 = r;
        D_L01_001E209C = (Pt_392328 *)dread_buffer_align16((s32)(r + 0x50));
        D_L01_001E20A0 = (s32 *)dread_buffer_align16((s32)D_L01_001E209C + 0x9600);
        v = (u8 *)&vec2;
        for (i = 0; i < 0x90; i++) {
            D_L01_001E20A0[i] = 0;
        }
        pp = D_L01_001E209C;
        for (i = 299; i >= 0; i--) {
            pp[i].unk_7C = 0;
        }
        D_L01_001E2098_001E2018->unk_30 = 0;
        vec = self->position;
        gravity_direction_us(q, &d10, 1);
        vec_add_ba(&vec, &self->position, &d10);
        small_blast_spawn_us(self, &vec, 2.0f, 20.0f, -1);
        dread_flame_emitter_start(self, 0x14, q, s, 0.166666672f);
        debris_burst_spawn_us(self, q);
        vec2 = vec;
        vec2.w = 2.0f;
        if (sphere_in_view((QuadwordVector *)v, 0, 100.0f) != -1) {
            camera_transform_us.shake = 0.45f;
            camera_transform_us.timer = 0x28;
            camera_transform_us.timer_2C = 0;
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
            tbl = ball_touched_mobys_us;
            cnt = n;
            do {
                if ((moby_damage_record_us(*tbl) != 0 || ((*tbl)->mode_flags & 0x4000) != 0)
                    && *tbl != (struct Moby *)hero_us.body_moby
                    && (*tbl)->oclass != 0xA5A) {
                    vec_sub_ab(&d30, &(*tbl)->position, &self->position);
                    vec_set_length_us(&d30, &d30, 1.0f);
                    ip = (u8 *)&info;
                    vec_set_length_us(ip, ip, 2.0f);
                    damage_info_fill(ip, self, 0x01030000, ((struct WeaponRow *)((s32)weapon_table_l01_us + item_weapon_rows_us[0x57] * 240))->damage, &d30);
                    info.push = d30;
                    info.unk_20 = 1;
                    t = 3;
                    info.unk_19 = t;
                    info.push.w = 5627.925f;
                    info.unk_18 = 5;
                    t = (*tbl)->oclass;
                    info.unk_1A = t;
                    damage_queue(*tbl, ip);
                    weapon_acid_mod_us(*tbl, 0x57, self->parent);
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
                debris_burst_spawn_us(self, v);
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
        s->unk_18 = s->unk_18 - 0.0166666675f;
        if (s->unk_18 < 0.0833333358f) {
            s->unk_18 = 0.0833333358f;
        }
        s->radius = s->radius + s->unk_18;
        if (D_L01_001E2098_001E2018->unk_38 == 0) {
            dread_blast_reset_all();
            moby_remove_us(self);
            return;
        }
        break;
    }
    D_L01_001DE03C = D_L01_001DE03C - 0.04f;
    if (D_L01_001DE038 < -8.0f) {
        D_L01_001DE038 = D_L01_001DE038 + 8.0f;
    }
    if (D_L01_001DE03C < -8.0f) {
        D_L01_001DE03C = D_L01_001DE03C + 8.0f;
    }
    dread_flame_emitter_update((s32)self);
    draw_callback_add((void *)dread_blast_draw, self);
}
/* localdecomp:end func_L01_00390EE0 */
