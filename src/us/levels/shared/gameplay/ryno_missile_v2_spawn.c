#include "common.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* localdecomp:start func_L01_003DAEA8 */
/* NTSC-U counterpart of func_L01_003DCAA0. The 60 Hz game stores the two random lifetimes directly. */
typedef struct {
    f32 pos[3];
    u8 *owner;
    vu0_q trail[4];
    vu0_q velocity;
    u8 *source;
    f32 zoff;
    f32 f68, f6C, f70;
    u16 s74;
    u8 b76, b77;
    f32 f78;
    u8 p7C[4];
    vu0_q basis;
    vu0_q dir;
    s32 mark;
    s32 handle;
    s32 life1, life2;
    u8 pB0[0x0C];
    s32 extra;
} RynoMissileV2SpawnVars;

typedef struct {
    u8 p0[0x6E0];
    vu0_v4 v6E0;
    vu0_v4 v6F0;
    u8 p700[0x16B0 - 0x700];
    s32 w16B0;
    u8 p16B4[0x25C0 - 0x16B4];
    u8 *cam;
    s32 state;
    u8 p25C8[0x2874 - 0x25C8];
    s16 h2874;
} Hero_003DAEA8;

#include "structs/weapon.h"

extern Hero_003DAEA8 D_001A4BE0_003DAEA8;
typedef struct {
    vu0_v4 pos;
    vu0_v4 v10;
    vu0_v4 right;
    vu0_v4 up;
    vu0_v4 forward;
} Camera_003DAEA8;
extern Camera_003DAEA8 D_L01_001E2A40_003DAEA8;
extern vu0_v4 coll_hit_point_us_l01;
extern s16 D_L01_001E01C0_003DAEA8[] __attribute__((section(".sdata")));
extern struct WeaponRow D_L01_002C5640_003DAEA8[];
extern u8 item_weapon_rows_us[];
extern f32 func_0037E250(f32, f32);
extern void func_003886E8(void *, void *, f32);
extern void func_00388830(void *, void *, f32);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void func_00388758(void *, void *, void *);

u8 *ryno_missile_v2_spawn(u8 *owner, u8 *origin, u8 *source, u8 *dir, u8 *vel, s32 extra, f32 zoff) {
    extern u8 *func_003BCFB0(s32, s32);
    extern s32 func_0037E208(s32, s32);
    extern f32 func_0037E2A8(void);
    extern f32 rand_range_signed(f32, f32);
    extern void target_mark_draw(void *, void *, s32);
    extern void func_003C26C8(u8 *);
    extern void func_L01_00448BD8(u8 *, void *, s32);
    extern s32 projectile_curve_acquire(u8 *, s32, f32, f32, f32);
    extern void moby_sounds_stop(u8 *, s32);
    vu0_v4 target_pos;
    vu0_v4 start;
    vu0_v4 up_offset;
    vu0_v4 right_offset;
    vu0_v4 trace_end;
    vu0_v4 direction_to_end;
    u8 *m;
    RynoMissileV2SpawnVars *v;
    s32 i;
    f32 *src;
    u8 *right;
    u8 *up;
    u8 *forward;

    m = func_003BCFB0(0x1DCE, 0xC0);
    if (m != 0) {
        v = *(RynoMissileV2SpawnVars **)(m + 0x68);
        *(vu0_q *)(m + 0x10) = *(vu0_q *)origin;
        m[0x30] = 0xFF;
        *(u16 *)(m + 0x32) = 0xFF;
        m[0x31] = 1;
        *(u16 *)(m + 0x34) |= 0x100;
        m[0x20] = 0;
        v->mark = -1;
        v->life1 = func_0037E208(0, 30);
        v->life2 = func_0037E208(10, 60);
        v->extra = extra;
        if (source != 0) {
            target_mark_draw(&target_pos, source, 0);
            v->source = source;
        } else {
            qzero(&target_pos);
        }
        v->velocity = *(vu0_q *)vel;
        if (D_001A4BE0_003DAEA8.state == 0x1D) {
            right = m + 0xC0;
            up = m + 0xD0;
            forward = m + 0xE0;
            *(vu0_q *)right = *(vu0_q *)&D_L01_001E2A40_003DAEA8.right;
            *(vu0_q *)up = *(vu0_q *)&D_L01_001E2A40_003DAEA8.up;
            *(vu0_q *)forward = *(vu0_q *)&D_L01_001E2A40_003DAEA8.forward;
            *(vu0_q *)(m + 0x10) = *(vu0_q *)&D_L01_001E2A40_003DAEA8.pos;
            func_003886E8((vu0_q *)&start, (vu0_q *)&D_L01_001E2A40_003DAEA8.forward, -0.2f);
            vec_add_ba(m + 0x10, m + 0x10, &start);
            func_003886E8((vu0_q *)&up_offset, (vu0_q *)&D_L01_001E2A40_003DAEA8.up, -0.25f);
            vec_add_ba(m + 0x10, m + 0x10, &up_offset);
            func_003886E8((vu0_q *)&right_offset, (vu0_q *)&D_L01_001E2A40_003DAEA8.right, 0.0f);
            vec_add_ab(m + 0x10, m + 0x10, &right_offset);
            if (source) {
                vec_sub_ab(right, &target_pos, m + 0x10);
                func_00388830(right, right, 1.0f);
                func_00388758(up, right, D_001A4BE0_003DAEA8.cam + 0xE0);
                func_00388830(up, up, 1.0f);
                func_00388758(forward, up, right);
            } else {
                func_003886E8((vu0_q *)&trace_end, (vu0_q *)&D_L01_001E2A40_003DAEA8.right, 30.0f);
                vec_add_ab(&trace_end, &D_L01_001E2A40_003DAEA8.pos, &trace_end);
                if (func_003CE740(&D_L01_001E2A40_003DAEA8.pos, &trace_end, 0, D_001A4BE0_003DAEA8.cam, 0)) {
                    trace_end = coll_hit_point_us_l01;
                }
                vec_sub_ab(&direction_to_end, &trace_end, m + 0x10);
                func_00388830(right, &direction_to_end, 1.0f);
                func_00388758(up, right, D_001A4BE0_003DAEA8.cam + 0xE0);
                func_00388830(up, up, 1.0f);
                func_00388758(forward, up, right);
            }
        } else if (D_001A4BE0_003DAEA8.h2874 == 1) {
            func_00388830(m + 0xC0, owner + 0xD0, -1.0f);
            func_003886E8(m + 0xD0, owner + 0xC0, -1.0f);
            *(vu0_q *)(m + 0xE0) = *(vu0_q *)(owner + 0xE0);
        } else if (D_001A4BE0_003DAEA8.w16B0 == 1 && source == 0) {
            *(vu0_q *)(m + 0xC0) = *(vu0_q *)&D_L01_001E2A40_003DAEA8.right;
            *(vu0_q *)(m + 0xD0) = *(vu0_q *)&D_L01_001E2A40_003DAEA8.up;
            *(vu0_q *)(m + 0xE0) = *(vu0_q *)&D_L01_001E2A40_003DAEA8.forward;
        } else if (source != 0) {
            u8 *x = m + 0xC0;
            u8 *y = m + 0xD0;
            vec_sub_ab(x, &target_pos, m + 0x10);
            func_00388830(x, x, 1.0f);
            func_00388758(y, x, D_001A4BE0_003DAEA8.cam + 0xE0);
            func_00388830(y, y, 1.0f);
            func_00388758(m + 0xE0, y, x);
        } else {
            *(vu0_v4 *)(m + 0xC0) = D_001A4BE0_003DAEA8.v6F0;
            func_00388758(m + 0xD0, m + 0xC0, &D_001A4BE0_003DAEA8.v6E0);
            func_00388830(m + 0xD0, m + 0xD0, 1.0f);
            func_00388758(m + 0xE0, m + 0xD0, m + 0xC0);
        }
        *(f32 *)(m + 0xCC) = *(f32 *)(m + 0xDC) = *(f32 *)(m + 0xEC) = 0.0f;

        v->owner = owner;
        v->f6C = func_0037E250(4.0f, 10.0f);
        v->s74 = 300;
        if (D_L01_002C5640_003DAEA8[item_weapon_rows_us[0x97]].level >= 4) {
            v->s74 = 120;
            v->f6C = func_0037E250(50.0f, 70.0f);
        }
        v->f70 = rand_range_signed(6.0f, 10.0f);
        v->f68 = D_L01_002C5640_003DAEA8[item_weapon_rows_us[0x97]].shot_speed * 0.016666668f * 0.8f;
        v->f78 = func_0037E2A8();
        v->b77 = 1;
        v->b76 = 1;
        v->basis = *(vu0_q *)(m + 0xC0);
        v->dir = *(vu0_q *)dir;
        for (i = 0; i < 4; i++) {
            v->trail[i] = *(vu0_q *)(m + 0x10);
        }
        if (source != 0) {
            src = (f32 *)(source + 0x10);
            v->pos[0] = src[0];
            v->pos[1] = src[1];
            v->pos[2] = src[2] + zoff;
            v->zoff = zoff;
        }
        *(vu0_q *)&start = *(vu0_q *)(owner + 0x10);
        start.z = *(f32 *)(origin + 8);
        if (func_003CE740(&start, origin, 0, D_001A4BE0_003DAEA8.cam, 0) != 0) {
            m[0xBC] = 1;
            *(vu0_v4 *)(m + 0x10) = coll_hit_point_us_l01;
        }
        func_003C26C8(m);
        func_L01_00448BD8(m, D_L01_001E01C0_003DAEA8, 0x1F);
        v->handle = projectile_curve_acquire(m, 0, 1.0f, 1.0f, 1.0f);
        *(f32 *)(m + 0x2C) = *(f32 *)(m + 0x2C) * 2.5f;
        *(s32 *)(m + 0x98) = 0;
        *(u16 *)(m + 0x34) = (*(u16 *)(m + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(m, 1);
    }
    return m;
}
/* localdecomp:end func_L01_003DAEA8 */
