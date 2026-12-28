#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "vu0.h"
#include "structs/holostar_studios_clank_records.h"
#include "structs/sound.h"
#include "structs/globals_system.h"
#include "structs/gameplay_types.h"


/* localdecomp:start func_U_L23_003A6870 */
typedef struct {
    /* 0x00 */ u8 pad0[0x24];
    /* 0x24 */ f32 unk_24;
} Cls_3A8028;
typedef struct {
    /* 0x00 */ u8 pad0[0x2C];
    /* 0x2C */ f32 damage;
} Hit_3A8028;
typedef struct {
    u8 pad0[0x10];
    PathMeasureLengthsView pos;
    u8 state;
    u8 pad21[2];
    u8 opacity;
    Cls_3A8028 *cls;
    u8 pad28[4];
    f32 scale;
    u8 update_dist;
    u8 pad31[3];
    u16 mode_flags;
    u8 pad_36[0x32];
    void *pvar;
    u8 pad_6C[0x10];
    u16 bangles;
    u8 pad7E[0x18];
    u16 timer;
    u8 pad98[0x10];
    u8 hit;
    u8 padA9;
    s16 oclass;
    u8 padAC[0x14];
    PathMeasureLengthsView matrix;
    u8 padD0[0x28];
    f32 unk_F8;
} Moby_3A8028;
typedef struct {
    s32 id;
    s32 shrub_group;
    f32 ground_z;
    f32 health;
    u8 pad10[4];
    f32 fall_speed;
    s32 shake_timer;
    s32 sound_slot;
    s32 kind;
    u8 pad24[8];
    s32 dust_alpha;
    f32 rest_x;
    f32 rest_y;
    u8 pad38[0x18];
    u8 links[0x10];
} Vars_3A8028;

extern struct Hero hero_us;
extern u8 sound_slots_base_us[];
extern struct FallingSceneryKinds falling_scenery_kinds_us[];
extern u8 camera_transform_holostar_us[];
extern s32 frame_counter_holostar;
__asm__(".extern D_L23_001DECC0, 16");
extern s32 D_L23_001DECC0_3A6870;
__asm__(".extern D_L23_001DECC0_3A6870, 4");
extern s32 shake_duration_holostar_us;
__asm__(".extern D_L23_001DE170, 4");
extern s32 prop_hit_sound_ready_frame_holostar_us;
__asm__(".extern D_L23_001DE174, 4");
extern PathMeasureLengthsView falling_scenery_smoke_offsets_us[] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE180, 4");
extern s32 zero_vector_holostar_l23[2];
__asm__(".extern D_L23_001D66B0, 16");
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u16 **shrub_groups_holostar_us;
__asm__(".extern D_L23_001D676C, 16");
extern u8 *shrub_instances_holostar_us;
__asm__(".extern D_L23_001DFF88, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0094, 16");

extern void func_U_003A7F48(Moby_3A8028 *);
extern void func_U_003A8490(u8 *);
extern u8 *func_U_0044FD88(void *, void *, s32, s32, float, float, s32, float);
extern f32 func_U_004235B0(f32, f32);
extern s32 func_U_00423538(s32);
extern s32 func_U_00423568(s32, s32);
extern f32 func_U_00423668(void);
extern f32 func_U_00423608(f32, f32);
extern s32 func_U_00441630(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void func_U_003EEFC8(void *, void *, f32);
extern void func_U_003EED68(void *, void *, f32);
extern void func_U_003EEDF8(void *, void *, void *);
extern void func_U_003EF1A8(void *, void *, void *);
extern s32 func_U_003EFEF8(s32, s32, f32);
extern f32 func_U_003EF2B8(f32);
extern f32 func_U_003EF2A0(f32);
extern f32 func_U_003EF368(f32, f32);
extern s32 func_U_003EE938(void *);
extern s32 func_U_00427B60(s32, s32, f32);
extern s32 func_U_00488B48(s32, s32, void *);
extern s32 func_U_00436868(u8 *);
extern void func_U_00432478(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void func_U_0042F510(void *, void *);
extern void func_U_00424BF8(u8 *, s32, s32);
extern void func_U_003E5670(void (*)(u8 *), u8 *);
extern void func_U_004887D0(s32);
extern s32 func_U_00426F80(void *, s32, s32);
extern void func_U_00419828(void *, s32, void *);
extern void func_U_004197E0(void *, s32 *, s32 *);
extern u8 *func_U_003D8A68(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern s32 func_U_0032FF28(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern s32 random_next_us(void);

/* Update of a breakable hanging prop that takes the place of a tie. Hits shake it and shed pieces
   and particles; at no health it drops, trailing debris, and once on the ground it settles with
   dust, marking its shrub group and tie group. */
void hanging_prop_update_us(Moby_3A8028 *self)
{
    Vars_3A8028 *v = self->pvar;
    Hit_3A8028 *h;
    PathMeasureLengthsView a, b, c, d, e, g, f, m, k;
    s32 i, n, r, j, k5, i2b, i3b;
    s32 i1, i2;
    f32 s, sc, sz, ang, t, t2, t3, lim;
    u16 *p;
    u8 *q;

    if (v->id < 0)
        return;
    switch (self->state) {
    case 0:
        func_U_003A7F48(self);
        break;
    case 1:
        func_U_003EE938(&v->shake_timer);
        if (falling_scenery_kinds_us[v->kind].oclass == 0x1D20 &&
            (frame_counter_holostar & 3) == (((s32)self >> 8) & 3)) {
            for (i = 0; i < 3; i++) {
                func_U_003EED68(&a, &falling_scenery_smoke_offsets_us[i], self->scale / self->cls->unk_24);
                func_U_003EF1A8(&a, &a, &self->matrix);
                vec_add_ab(&a, &a, &self->pos);
                b.x = func_U_00423608(0.0f, 0.0050000004f);
                b.y = func_U_00423608(0.0f, 0.0050000004f);
                b.z = 0.06666667f;
                b.w = 0.8f;
                c = b;
                c.w = 1.6f;
                func_U_00441630(&a, &b, &c, 0x80000000, 0x60202020, 1, 60, 30, -1);
            }
        }
        h = (Hit_3A8028 *)func_U_00426F80(self, -1, 0);
        if (h != 0) {
            if (D_L23_001DECC0_3A6870 >= prop_hit_sound_ready_frame_holostar_us && v->shake_timer <= 0 && 3.0f < h->damage) {
                func_U_00488B48(1, 0x10, self);
                v->health -= h->damage;
                v->shake_timer = shake_duration_holostar_us;
                prop_hit_sound_ready_frame_holostar_us = frame_counter_holostar + v->shake_timer;
                self->mode_flags &= ~0x10;
                if (hero_us.pos.z - v->ground_z < 0.5f) {
                    f32 ra, rs, rt;

                    ra = func_U_003EF368(hero_us.hand_history[14][1].x - self->pos.x, hero_us.hand_history[14][1].y - self->pos.y);
                    rs = self->scale * 0.5f / self->cls->unk_24;
                    rt = rs * rs;
                    rt = sqrt_asm(rt + rt);
                    a.x = self->pos.x + rt * func_U_003EF2A0(ra);
                    a.y = self->pos.y + rt * func_U_003EF2B8(ra);
                    a.z = hero_us.hand_history[14][1].z < self->pos.z + rs * 20.0f ? hero_us.hand_history[14][1].z : self->pos.z + rs * 20.0f;
                    vec_sub_ab(&b, &hero_us.hand_history[14][1], &a);
                    func_U_003EEFC8(&b, &b, 1.0f);
                    *(vu0_q *)&c = 0;
                    c.z = 1.0f;
                    c.w = 1.0f;
                    g = b;
                    func_U_003EEDF8(&d, &c, &g);
                    func_U_003EEDF8(&e, &g, &d);
                    qzero(&c);
                    vec_sub_ab(&f, &a, &self->pos);
                    func_U_00432478(self, &a, 1.0f, 10, 1, zero_vector_holostar_l23, 3.0f, 1.75f, 2.25f, 0x50604040, 0, 0xB4);
                    for (j = 7; j >= 0; j--) {
                        f32 an = func_U_004235B0(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
                        f32 zf;

                        m.x = func_U_004235B0(0.083333336f, 0.16666667f) * func_U_003EF2A0(an);
                        m.y = func_U_004235B0(0.083333336f, 0.16666667f) * func_U_003EF2B8(an);
                        m.z = func_U_004235B0(NTSC_FRAME_TIME, 0.033333335f);
                        func_U_003EF1A8(&m, &m, &d);
                        func_U_003EED68(&k, &m, 0.25f);
                        k.z = -0.083333336f;
                        func_U_00441630(&a, &m, &k, func_U_003EFEF8(0x80202020, 0x80707070, func_U_004235B0(0.0f, 1.0f)), 0x40707070, 5, (func_U_00423538(0x1E) + 0x1E), 5, -1);
                        sz = func_U_004235B0(0.05f, 0.2f);
                        zf = v->ground_z - 1.0f;
                        func_U_0044FD88(&a, &m, 0, 0x80606060, sz, zf, func_U_00423568(1, 2), 0.0027777778f);
                    }
                }
            }
            self->hit = 0xFF;
        }
        if (v->shake_timer > 0) {
            f32 an = func_U_004235B0(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
            f32 ss;
            f32 tt = (f32)(v->shake_timer - 1) / (f32)shake_duration_holostar_us;
            tt = tt * 0.20000002f;
            a.x = v->rest_x - self->pos.x + tt * func_U_003EF2A0(an);
            a.y = v->rest_y - self->pos.y + tt * func_U_003EF2B8(an);
            a.z = 0.0f;
            a.w = 1.0f;
            vec_add_ab(&self->pos, &self->pos, &a);
            func_U_0042F510(self, v->links);
            ss = self->scale * 0.5f / self->cls->unk_24;
            for (k5 = 5; k5 >= 0; k5--) {
                a = self->pos;
                a.z = func_U_004235B0(v->ground_z, self->pos.z);
                if (func_U_00423538(2) != 0) {
                    a.x += (f32)(func_U_00423568(0, 1) * 2 - 1) * (ss + 0.20000002f);
                    a.y += func_U_004235B0(-ss, ss);
                } else {
                    a.y += (f32)(func_U_00423568(0, 1) * 2 - 1) * (ss + 0.20000002f);
                    a.x += func_U_004235B0(-ss, ss);
                }
                vec_sub_ab(&b, &a, &self->pos);
                b.z = 0.0f;
                func_U_003EEFC8(&b, &b, func_U_004235B0(0.0f, NTSC_FRAME_TIME));
                qzero(&c);
                b.w = 0.6f;
                c.z = -0.13333334f;
                c.w = 0.75f;
                func_U_00441630(&a, &b, &c, func_U_003EFEF8(0x60202020, 0x60707070, func_U_004235B0(0.0f, 1.0f)), 0x30707070, 5, (func_U_00423538(0x1E) + 0x1E), 5, -1);
            }
        }
        if (v->health <= 0.0f)
            func_U_00424BF8((u8 *)self, 2, -1);
        break;
    case 2:
        if (func_U_00436868((u8 *)self) != 0) {
            u8 *st;

            v->sound_slot = func_U_00488B48(0, 0x14, self);
            v->fall_speed = 0;
            st = camera_transform_holostar_us;
            self->update_dist = 0xFF;
            ((struct HangingPropRecord *)st)->unk_20 = 0.1f;
            ((struct HangingPropRecord *)st)->unk_28 = 300;
            ((struct HangingPropRecord *)st)->unk_2C = 0;
        }
        ang = func_U_004235B0(-DEG_TO_RAD(180.0f), DEG_TO_RAD(180.0f));
        v->fall_speed += 0.0016666667f;
        a.x = v->rest_x - self->pos.x + func_U_003EF2A0(ang) * 0.20000002f;
        a.y = v->rest_y - self->pos.y + func_U_003EF2B8(ang) * 0.20000002f;
        a.z = -v->fall_speed;
        a.w = 1.0f;
        vec_add_ab(&self->pos, &self->pos, &a);
        func_U_0042F510(self, v->links);
        s = self->scale * 0.5f / self->cls->unk_24;
        if ((frame_counter_holostar & 7) == (((s32)self >> 8) & 7)) {
            f32 z;

            func_U_004197E0(self, &i1, &i2);
            r = func_U_00423568(0, i2 - 1);
            func_U_00419828(self, r, &b);
            c = self->pos;
            z = func_U_004235B0(v->ground_z, self->pos.z);
            qzero(&d);
            c.z = z - (b.z - self->pos.z);
            b.z = z;
            vec_sub_ab(&e, &b, &self->pos);
            e.z = -v->fall_speed * 0.5f;
            func_U_003EEFC8(&e, &e, func_U_004235B0(NTSC_FRAME_TIME, 0.13333334f));
            e.w = 1.0f;
            lim = func_U_004235B0(-10.0f, 10.0f);
            if (falling_scenery_kinds_us[v->kind].unk_10 != 0 && func_U_00423538(2) != 0) {
                func_U_003D8A68(self, 2, self->oclass, r, &c, &d, &e, 0xFF, lim, 10.0f, 0xB4, 0, 0x80);
            } else {
                g = c;
                if (func_U_00423538(2) != 0) {
                    g.x += (f32)(func_U_00423568(0, 1) * 2 - 1) * s;
                    g.y += func_U_004235B0(-s, s);
                } else {
                    g.y += (f32)(func_U_00423568(0, 1) * 2 - 1) * s;
                    g.x += func_U_004235B0(-s, s);
                }
                func_U_00432478(self, &g, 1.0f, 2, 1, zero_vector_holostar_l23, 3.0f, 1.75f, 3.25f, 0x50604040, 0, 0xB4);
            }
            if (func_U_00423538(2) != 0) {
                func_U_0032FF28((u8 *)&b, 0, 10, 10, 0, 10, 10, 1, func_U_004235B0(0.2f, 0.5f), 0.0f, 0.0f, 0.0f,
                                  0, 0, 0, 0, 0, 0, 0, 0, 0x80F7F7, 0xF0F7, 0x70000000, 0x700020FF,
                                  0x8FAF, 0x70303280, 0x7F103030, 0x280000FF, 0x3064FF, 0);
            }
        }
        for (i2b = 0; i2b < 3; i2b++) {
            b = self->pos;
            b.z = func_U_004235B0(v->ground_z, self->pos.z);
            if (func_U_00423538(2) != 0) {
                b.x += (f32)(func_U_00423568(0, 1) * 2 - 1) * s;
                b.y += func_U_004235B0(-s, s);
            } else {
                b.y += (f32)(func_U_00423568(0, 1) * 2 - 1) * s;
                b.x += func_U_004235B0(-s, s);
            }
            vec_sub_ab(&c, &b, &self->pos);
            c.z = func_U_004235B0(-v->fall_speed, s);
            func_U_003EEFC8(&c, &c, func_U_004235B0(NTSC_FRAME_TIME, 0.13333334f));
            qzero(&d);
            c.w = 0.4f;
            d.w = 3.0f;
            vec_sub_ab(&e, &b, &self->pos);
            vec_add_ab(&e, &e, &a);
            e.z = func_U_004235B0(-v->fall_speed, 0.0f);
            func_U_003EEFC8(&e, &e, func_U_004235B0(0.0f, 0.13333334f));
            e.w = func_U_004235B0(0.05f, 0.2f);
            func_U_00441630(&b, &c, &d, 0x75000000, 0x60404040, 5, 10, 10, -1);
            if (frame_counter_holostar & 1) {
                f32 zf = v->ground_z - 1.0f;

                func_U_0044FD88(&b, &e, 0, 0x80606060, e.w, zf, func_U_00423568(1, 2), 0.0027777778f);
            } else {
                f32 zf;

                b.z = v->ground_z;
                e.z = func_U_004235B0(0.0f, 0.13333334f);
                zf = v->ground_z - 1.0f;
                func_U_0044FD88(&b, &e, 0, 0x80606060, e.w, zf, func_U_00423568(1, 2), 0.0027777778f);
            }
            b.z = v->ground_z + func_U_004235B0(0.0f, (self->pos.z - v->ground_z) * 0.5f);
            c.z = 0.0f;
            func_U_00441630(&b, &c, &d, func_U_003EFEF8(0x80202020, 0x80707070, func_U_004235B0(0.0f, 1.0f)), 0x40707070, 5, (func_U_00423538(0x1E) + 0x1E), 5, -1);
        }
        if (self->pos.z < v->ground_z)
            func_U_00424BF8((u8 *)self, 3, -1);
        t2 = (f32)self->timer / 60.0f;
        t2 = 1.0f < t2 ? 1.0f : t2;
        v->dust_alpha = func_U_00427B60(0, 0x70, t2);
        func_U_003E5670(func_U_003A8490, (u8 *)self);
        break;
    case 3:
        if (func_U_00436868((u8 *)self) != 0) {
            u8 *st = camera_transform_holostar_us;

            ((struct HangingPropRecord *)st)->unk_28 = 60;
            ((struct HangingPropRecord *)st)->unk_20 = 0.25f;
            self->opacity = 0;
            self->mode_flags = (self->mode_flags & 0xFEFF) | 0x2800;
            self->unk_F8 = func_U_00423668();
            self->bangles = 0;
            self->mode_flags &= 0xFFBE;
            self->pos.z = v->ground_z + self->scale / self->cls->unk_24 * 0.094f;
            self->scale *= falling_scenery_kinds_us[v->kind].unk_0C;
            if (v->sound_slot != -1) {
                q = sound_slots_base_us + (v->sound_slot << 7);
                if (((struct SoundSlot *)q)->owner == self && q[0xD0] != 0)
                    func_U_004887D0(v->sound_slot);
            }
            v->sound_slot = -1;
            if (v->shrub_group >= 0) {
                p = shrub_groups_holostar_us[v->shrub_group];
                while (p != 0 && ((s16)p[-1] >= 0 || p == shrub_groups_holostar_us[v->shrub_group])) {
                    u8 *ent = shrub_instances_holostar_us + ((*p & 0x7FFF) << 5);

                    if (ent == 0)
                        break;
                    ent[0x16] |= 1;
                    p++;
                }
            }
            p = scenery_groups_holostar[v->id];
            while (p != 0 && ((s16)p[-1] >= 0 || p == scenery_groups_holostar[v->id])) {
                u8 *ent = scenery_instances_holostar + ((*p & 0x7FFF) << 5);

                if (ent == 0)
                    break;
                ent[0x1E] |= 4;
                p++;
            }
        }
        t = (f32)self->timer / 60.0f;
        t = 1.0f < t ? 1.0f : t;
        n = func_U_00427B60(0, 0x80, t);
        self->opacity = n;
        sc = self->scale * 0.5f / self->cls->unk_24;
        if ((s8)n >= 0) {
            for (i3b = 0; i3b < 3; i3b++) {
                a = self->pos;
                a.x += func_U_004235B0(-sc, sc) * 0.8f;
                a.y += func_U_004235B0(-sc, sc) * 0.8f;
                a.z = v->ground_z;
                vec_sub_ab(&b, &a, &self->pos);
                b.z = func_U_004235B0(1.0f, 4.0f * sc);
                func_U_003EEFC8(&b, &b, func_U_004235B0(NTSC_FRAME_TIME, 0.13333334f) * 2.0f);
                qzero(&c);
                b.w = 0.5f;
                c.w = func_U_004235B0(1.5f, 3.0f);
                func_U_00441630(&a, &b, &c, func_U_003EFEF8(0x80202020, 0x80707070, (f32)(random_next_us() * random_next_us())), 0x40606060, 1, (func_U_00423538(0x14) + 0x1E), (func_U_00423538(0xA) + 0x1E), -1);
            }
        }
        a = self->pos;
        a.x += func_U_004235B0(-sc, sc) * 0.5f;
        a.y += func_U_004235B0(-sc, sc) * 0.5f;
        a.z = v->ground_z;
        vec_sub_ab(&b, &self->pos, &a);
        func_U_003EED68(&b, &b, 1.0f / 60.0f);
        b.z = func_U_004235B0(NTSC_FRAME_TIME, 0.13333334f);
        qzero(&c);
        b.w = 0.5f;
        c.z = b.z;
        c.w = func_U_004235B0(1.5f, 3.0f);
        func_U_00441630(&a, &b, &c, func_U_003EFEF8(0x80202020, 0x80707070, (f32)(random_next_us() * random_next_us())), 0x40606060, 1, (func_U_00423538(0x14) + 0x1E), (func_U_00423538(0xA) + 0x1E), -1);
        if (self->timer >= 0xC9)
            self->mode_flags = (self->mode_flags & 0xD7FF) | 2;
        t3 = (f32)self->timer / 120.0f;
        t3 = 1.0f < t3 ? 1.0f : t3;
        v->dust_alpha = func_U_00427B60(0x70, 0, t3);
        func_U_003E5670(func_U_003A8490, (u8 *)self);
        break;
    }
    self->timer++;
}
/* localdecomp:end func_U_L23_003A6870 */
