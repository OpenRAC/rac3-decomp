#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_0036D5A0 */
/* Annihilator update with NTSC-U lock-on and flash timing. */
typedef struct {
    u8 pad_0[0x80];
    vu0_v4 pos;                /* 0x80 */
    u8 pad_90[0x6F0 - 0x90];
    vu0_v4 aim;                /* 0x6F0 */
    u8 pad_700[0xBD8 - 0x700];
    u8 *last_lockon;           /* 0xBD8 */
    u8 pad_BDC[0x1210 - 0xBDC];
    s32 fire_button;           /* 0x1210 */
    u8 pad_1214[0x1220 - 0x1214];
    s32 i1220;                 /* 0x1220 */
    u8 pad_1224[0x1430 - 0x1224];
    u8 *lockon_target;         /* 0x1430 */
    u8 pad_1434[0x16B0 - 0x1434];
    s32 i16B0;                 /* 0x16B0 */
    u8 pad_16B4[0x16D4 - 0x16B4];
    s32 i16D4;                 /* 0x16D4 */
    s32 i16D8;                 /* 0x16D8 */
    u8 pad_16DC[0x25C0 - 0x16DC];
    u8 *moby;                  /* 0x25C0 */
    s32 state;                 /* 0x25C4 */
    u8 pad_25C8[0x25E9 - 0x25C8];
    u8 b25E9;                  /* 0x25E9 */
    u8 pad_25EA[0x25ED - 0x25EA];
    u8 no_firing;              /* 0x25ED */
    u8 pad_25EE[0x2874 - 0x25EE];
    s16 h2874;                 /* 0x2874 */
    u8 pad_2876[0x28BC - 0x2876];
    s32 aiming_fire_wait;      /* 0x28BC */
} AnnihilatorHero;
typedef struct {
    f32 timer;                 /* 0x00 */
    u8 pad_4[0xC - 4];
    f32 spin;                  /* 0x0C */
    u8 *target;                /* 0x10 */
    s32 lose_wait;             /* 0x14 */
    f32 radius;                /* 0x18 */
    s16 light;                 /* 0x1C */
    s16 flash;                 /* 0x1E */
    u8 *last;                  /* 0x20 */
    s32 lock_wait;             /* 0x24 */
    s32 aiming;                /* 0x28 */
    s32 rumble;                /* 0x2C */
} AnnihilatorVars;
typedef struct { u8 pad_0; u8 kind; u8 pad_2[0x50 - 2]; f32 rate; u8 pad_54[0xF0 - 0x54]; } AnnihilatorWeaponRow;
typedef struct { f32 r, g, b, pad; vu0_v4 pos; } LightSlot;
extern AnnihilatorHero D_001A4BE0_0036E578;
extern u8 *hero_pad_us;
extern u8 item_flags_us[];
extern u8 item_weapon_rows_us[];
typedef struct { u8 pad[0x18]; u8 *hit; u8 pad1C[4]; vu0_v4 pos; } CollisionResult;
extern CollisionResult coll_result_us;
extern s32 game_mode_current_us;
extern s32 D_L01_001E1DA4_0036D5A0;
extern u8 annihilator_rumble_pattern_us[];
extern AnnihilatorWeaponRow D_L01_002C5640_0036E578[];
extern u8 *ball_touched_mobys_us[];
extern LightSlot light_slots_us[];
extern vu0_v4 D_L01_001E2A40_0036E578;

void annihilator_update_us(u8 *self)
{
    extern void annihilator_muzzle_smoke(u8 *);
    extern void func_L01_0036D168(u8 *);
    extern void func_003886E8(void *, void *, f32);
    extern f32 func_00389380(f32, f32);
    extern void func_003BDA38(void *, s32, void *);
    extern s32 timer_tick_seconds(void *);
    extern void hero_change_state_us(s32, s32);
    extern void moby_anim_blend_flags(u8 *, s32, s32, s32, s32);
    extern u32 crosshair_colour_us(f32, f32);
    extern void reticle_marker_add(s32, void *, u32, void *, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32);
    extern u8 *gun_target(void *, void *, f32, f32, f32, f32, f32, s32);
    extern u8 *func_0037E0B8(void *);
    extern s32 func_00388398(void *);
    extern f32 func_003887C8(void *, void *);
    extern void target_mark_draw(void *, void *, s32);
    extern void func_003BE4F0(void *, s32, s32, s32);
    extern s32 ammo_use(s32, s32);
    extern s32 func_003CF790(void *, s32, void *, s32, f32);
    extern s32 func_003BF5E0(void *);
    extern s32 func_0039FE80(s32, s32, void *);
    extern void hero_fire_anim_us(s32);
    extern s32 rumble_start(void *, s32);
    extern s32 ammo_get(s32);
    extern void rumble_stop(s32, s32);
    extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
    extern void func_003883C8(void *);
    extern void light_remove(s32);
    extern void annihilator_fire(u8 *);
    AnnihilatorVars *v;
    u8 *target;
    u8 *info;
    u8 *c;
    s32 i;
    s32 n;
    s32 can_fire;
    f32 d;
    f32 cone;
    f32 cone2;
    f32 cr;
    f32 cg;
    f32 cb;
    vu0_v4 a;
    vu0_v4 b;
    vu0_v4 w;
    vu0_v4 pos;
    vu0_v4 off;
    vu0_v4 off2;

    v = *(AnnihilatorVars **)(self + 0x68);
    if (self[0x20] == 0) {
        self[0x20] = 1;
        v->light = -1;
        v->lock_wait = 5;
        v->rumble = -1;
        v->flash = 0;
        v->target = 0;
        v->last = 0;
        v->aiming = 0;
    }
    if ((D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->kind >= 2)
        item_flags_us[0x3F] |= 2;
    if ((D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->kind >= 3)
        item_flags_us[0x3F] |= 0x20;
    annihilator_muzzle_smoke(self);
    timer_tick_seconds(&v->timer);
    if (D_001A4BE0_0036E578.state == 1)
        hero_change_state_us(0x1D, 1);
    if (self[0x42] == self[0x43] && (self[0x60] & 2))
        moby_anim_blend_flags(self, 1, 0, 2, 0);
    if (D_001A4BE0_0036E578.lockon_target != 0)
        D_001A4BE0_0036E578.last_lockon = D_001A4BE0_0036E578.lockon_target;
    {
        u8 kind = (D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->kind;
        if (kind == 2)
            *(s16 *)(self + 0x7C) = 3;
        else if (kind == 1)
            *(s16 *)(self + 0x7C) = kind;
        else if (kind >= 3)
            *(s16 *)(self + 0x7C) = 7;
    }
    if ((D_001A4BE0_0036E578.state == 0x1D && (*(u16 *)(D_001A4BE0_0036E578.moby + 0x34) & 1)) ||
        D_001A4BE0_0036E578.i16B0 != 0) {
        if (v->aiming == 0) {
            v->target = 0;
            v->lock_wait = 5;
        }
        v->aiming = 1;
        reticle_marker_add(0, self, crosshair_colour_us(0.97f, 150.0f), 0, 0x44, -1, 4, 1.0f, 0.0f, 90.0f, 0.5f, 0.5f,
                          40.0f, 40.0f);
        cone = cone2 = 0.06981317f;
        if (D_001A4BE0_0036E578.h2874 != 0 && D_001A4BE0_0036E578.i16B0 != 2) {
            func_003886E8(&a, self + 0xD0, -1.0f);
        } else {
            vu0_v4 *p = &D_001A4BE0_0036E578.aim;
            a = *p;
        }
        func_003886E8(&b, D_001A4BE0_0036E578.moby + 0xE0, 0.75f);
        vec_add_ab(&b, &D_001A4BE0_0036E578.pos, &b);
    } else {
        D_001A4BE0_0036E578.i16D4 = 0;
        D_001A4BE0_0036E578.i16D8 = 0;
        v->aiming = 0;
        cone = 0.31415927f;
        cone2 = 0.29670596f;
        if (D_001A4BE0_0036E578.h2874 != 0 && D_001A4BE0_0036E578.i16B0 != 2) {
            func_003886E8(&a, self + 0xD0, -1.0f);
        } else {
            vu0_v4 *p = &D_001A4BE0_0036E578.aim;
            a = *p;
        }
        func_003886E8(&b, D_001A4BE0_0036E578.moby + 0xE0, 0.75f);
        vec_add_ab(&b, &D_001A4BE0_0036E578.pos, &b);
    }
    target = gun_target(&b, &a, cone, cone2, 30.0f, cone, cone, 1);
    if (v->target != 0) {
        info = func_0037E0B8(v->target);
        c = v->target;
        if (c == 0 || c[0x20] == 0xFE || c[0x20] == 0xFD || *(u8 **)(c + 0x24) == 0 ||
            (*(u8 **)(c + 0x24))[0x46] != 5 || (info != 0 && *(f32 *)info <= 0.0f) || c[0x31] == 0 ||
            D_001A4BE0_0036E578.h2874 != 0) {
            v->target = 0;
            v->lock_wait = 5;
        } else if (target != v->target) {
            if (func_00388398(&v->lose_wait) != 0) {
                v->target = 0;
                v->lock_wait = 5;
            }
        } else {
            v->lose_wait = 5;
            if (D_001A4BE0_0036E578.i16B0 == 0) {
                d = func_003887C8(&D_L01_001E2A40_0036E578, target + 0x10) / 150.0f;
                target_mark_draw(&w, target, 0);
                v->spin = func_00389380(v->spin, 0.034906585f);
                reticle_marker_add(0, self, 0xFF0FFF0F, &w, 0x26, -1, 4, fabs_asm(0.9f - d * 0.65f), -v->spin, 90.0f,
                                  0.5f, 0.5f, 40.0f, 40.0f);
            }
            D_001A4BE0_0036E578.last_lockon = target;
        }
    } else if (target == v->last) {
        if (func_00388398(&v->lock_wait) != 0) {
            v->target = target;
            v->lose_wait = 5;
            {
                u8 *ri = func_0037E0B8(target);
                if (ri == 0)
                    v->radius = 0.1f;
                else
                    v->radius = *(f32 *)(ri + 0x10);
            }
        }
    } else {
        v->lock_wait = 5;
    }
    v->last = target;
    target = v->target;
    can_fire = 1;
    if (D_001A4BE0_0036E578.state == 0x1D) {
        if (func_00388398(&D_001A4BE0_0036E578.aiming_fire_wait) == 0)
            can_fire = 0;
    } else {
        D_001A4BE0_0036E578.aiming_fire_wait = 40;
    }
    if (game_mode_current_us != 2 && v->timer == 0.0f && D_001A4BE0_0036E578.no_firing == 0 && self[0x42] < 2 &&
        D_001A4BE0_0036E578.i1220 >= 28 &&
        ((*(s32 *)(hero_pad_us + 0x1A0) & D_001A4BE0_0036E578.fire_button) ||
         ((*(s32 *)(hero_pad_us + 0x1A0) & 8) && D_001A4BE0_0036E578.state == 0x1D)) &&
        can_fire) {
        if (self[0x43] == 0)
            func_003BE4F0(self, 1, 0, 4);
        if (ammo_use(-1, 1)) {
            D_L01_001E1DA4_0036D5A0 = 1;
            if (target == 0) {
                func_003886E8(&pos, self + 0xD0, -1.0f);
                vec_add_ab(&pos, &pos, self + 0x10);
                func_003886E8(&off, self + 0xC0, 0.275f);
                vec_add_ab(&pos, &pos, &off);
                n = func_003CF790(&pos, 1, D_001A4BE0_0036E578.moby, 0, 1.0f);
                if (n != 0) {
                    for (i = 0; i < n; i++) {
                        u8 *m = ball_touched_mobys_us[i];
                        u8 *mi = func_0037E0B8(m);
                        u8 *t;
                        if (m[0x31] != 0 && *(s16 *)(m + 0x32) > 0 && m != 0 && m[0x20] != 0xFE &&
                            m[0x20] != 0xFD && *(s16 *)(m + 0xAA) != 0xC87 && *(s16 *)(m + 0xAA) != 0xECC &&
                            *(s16 *)(m + 0xAA) != 0x1D61 && *(s16 *)(m + 0xAA) != 0x1BAE && mi != 0 &&
                            (0.0f < *(f32 *)mi || func_003BF5E0(m) != 0)) {
                            t = *(u8 **)(m + 0x24);
                            if (t == 0 || t[0x46] != 5) {
                                target = coll_result_us.hit;
                                v->target = target;
                                break;
                            }
                        }
                    }
                }
            }
            v->flash = 15;
            func_L01_0036D168(self);
            func_0039FE80(0, 0, self);
            annihilator_fire(self);
            hero_fire_anim_us(-1);
            func_003BE4F0(self, 2, 0, 0);
            if ((D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->kind >= 4)
                *(f32 *)(self + 0x48) = 2.0f;
            v->rumble = rumble_start(annihilator_rumble_pattern_us, 0);
            v->timer = 1.0f / (D_L01_002C5640_0036E578 + item_weapon_rows_us[0x3F])->rate;
        } else if ((*(s32 *)(hero_pad_us + 0x1A4) & D_001A4BE0_0036E578.fire_button) || D_L01_001E1DA4_0036D5A0 == 1) {
            func_0039FE80(1, 0, self);
            D_L01_001E1DA4_0036D5A0 = 0;
        }
        if (!(((*(s32 *)(hero_pad_us + 0x1A0) & D_001A4BE0_0036E578.fire_button) ||
               ((*(s32 *)(hero_pad_us + 0x1A0) & 8) && D_001A4BE0_0036E578.state == 0x1D)) &&
              ammo_get(-1) && D_001A4BE0_0036E578.b25E9 != 0) &&
            v->rumble >= 0) {
            rumble_stop(v->rumble, 0);
            v->rumble = -1;
        }
    }
    if (self[0x42] != 2 && v->flash > 0) {
        n = v->flash;
        if (n > 12) {
            f32 t = (f32)(15 - n);
            cg = t * 0.8f * 0.33333334f;
            cr = t * 0.33333334f;
            cb = t * 0.5f * 0.33333334f;
        } else {
            f32 t = (f32)n;
            cg = t * 0.8f * 0.0833333358f;
            cr = t * 0.0833333358f;
            cb = t * 0.5f * 0.0833333358f;
        }
        if (D_001A4BE0_0036E578.h2874 != 0) {
            func_003886E8(&off, self + 0xD0, -1.0f);
            func_003BDA38(self, 0, &pos);
        } else {
            off = D_001A4BE0_0036E578.aim;
            func_003BDA38(self, 0, &pos);
        }
        vec_add_ab(&pos, &pos, &off);
        func_003886E8(&off2, D_001A4BE0_0036E578.moby + 0xE0, 0.3f);
        vec_add_ab(&pos, &pos, &off2);
        if (v->light == -1) {
            v->light = light_add_floats(&pos, 8.0f, 0.0f, cr, cg, cb);
        } else {
            LightSlot *l = &light_slots_us[v->light];
            l->pos = pos;
            l->pos.w = 8.0f;
            l->r = cr;
            l->g = cg;
            l->b = cb;
        }
        func_003883C8(&v->flash);
    } else if (v->light != -1) {
        light_remove(v->light);
        v->light = -1;
        v->flash = 0;
    }
    if (self[0x43] == 2) {
        if (v->light != -1)
            light_remove(v->light);
        v->light = -1;
        v->flash = 0;
    }
}
/* localdecomp:end func_L01_0036D5A0 */
