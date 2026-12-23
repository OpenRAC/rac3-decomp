#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "vu0.h"

/* NTSC-U counterpart of func_L07_003E40D0 (src/levels/shared/L07_003E40D0.c): 60 Hz spin step (0.11635529f) and particle count 0x14 */
/* localdecomp:start func_L07_003E22E0 */
typedef struct {
    f32 x, y, z, w;
    f32 f10;
    f32 f14;
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 pad1C[4];
    u8 pad20[16];
} __attribute__((aligned(16))) Ev_003E22E0;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    u8 pad0C[8];
    s32 w14;
    s32 w18;
    s32 w1C;
    u8 pad20[4];
    f32 f24;
    s32 w28;
    s32 w2C;
    s32 w30;
    f32 f34;
    s32 w38;
    u8 pad3C[4];
    vu0_v4 hist[4];
} GlowShotPvars;

typedef struct {
    f32 f00;
    f32 f04;
    f32 f08;
    s32 w0C;
    vu0_v4 v10;
} GlowShotLightSlot;

typedef struct {
    u8 pad00[0x18];
    u8 *p18;
    u8 pad1C[4];
    vu0_v4 v20;
} GlowShotCollResult;

typedef struct {
    u8 pad00[0x5C];
    u8 *p5C;
} GlowShotTextureLists;

extern u8 zero_vector_l07_us[8];
__asm__(".extern D_L07_001D66B0, 16");
extern GlowShotCollResult coll_line_result_us;
extern GlowShotLightSlot light_slots_l07_us[];
extern GlowShotTextureLists particle_texture_lists_l07_us;
extern void glow_shot_draw(u8 *);
extern void light_remove(s32);
extern void func_003BD360(void *);
extern void moby_list_coll_on(void);
extern s32 func_003CE740(void *, void *, s32, void *, s32);
extern void moby_list_coll_off(void);
extern void func_003886E8(void *, void *, f32);
extern void damage_info_fill(void *, void *, s32, f32, void *);
extern s32 func_003CF790(void *, s32, s32, void *, f32);
extern s32 light_add_floats(void *, f32, f32, f32, f32, f32);
extern void glow_shot_explode(void *, void *);
extern f32 func_003887A0(void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_003BDA38(void *, s32, void *);
extern s32 func_0037E1D8(s32);
extern f32 func_0037E250(f32, f32);
extern u8 *particle_spawn_ember_us(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, f32);
extern void func_L01_004026A0_003E22E0(void *, void *);

void glow_shot_update(u8 *obj) {
    vu0_v4 v0;
    vu0_v4 v10;
    Ev_003E22E0 ev;
    GlowShotPvars *p;
    u8 *o;
    u8 *e;
    GlowShotLightSlot *rec;
    s32 hit;
    vu0_v4 *hp;
    s32 r;
    s32 i;
    f32 f;
    f32 g;

    p = *(GlowShotPvars **)(obj + 0x68);
    switch (obj[0x20]) {
    case 0:
        *(vu0_q *)&v0 = *(vu0_q *)(obj + 0x10);
        p->f08 = p->f08 + p->f34;
        vec_add_ab(obj + 0x10, p, obj + 0x10);
        if (*(f32 *)(obj + 0x10) < 2.0f || *(f32 *)(obj + 0x10) > 1021.0f || *(f32 *)(obj + 0x14) < 2.0f || *(f32 *)(obj + 0x14) > 1021.0f || *(f32 *)(obj + 0x18) < 2.0f || *(f32 *)(obj + 0x18) > 1021.0f) {
            if (p->w18 != -1) {
                light_remove(p->w18);
            }
            p->w18 = -1;
            func_003BD360(obj);
            return;
        }
        p->w14 = p->w14 + 1;
        r = p->w38;
        moby_list_coll_on();
        hit = func_003CE740(&v0, obj + 0x10, r, obj, 0);
        if (hit != 0) {
            e = coll_line_result_us.p18;
            if (e != 0 && *(s16 *)(e + 0xAA) == 0x186D && e[0x20] != 2 && e[0x20] != 5) {
                e[0x20] = 4;
            }
        }
        moby_list_coll_off();
        if (hit != 0) {
            if (!(coll_line_result_us.p18 != 0 && ((s32)coll_line_result_us.p18 == p->w1C || *(s16 *)(coll_line_result_us.p18 + 0xAA) == 0x199B || *(s16 *)(coll_line_result_us.p18 + 0xAA) == 0x199C || *(s16 *)(coll_line_result_us.p18 + 0xAA) == 0x199A) && coll_line_result_us.p18 != 0)) {
                *(vu0_q *)(obj + 0x10) = *(vu0_q *)&coll_line_result_us.v20;
                obj[0x20] = 1;
                *(vu0_q *)&v10 = *(vu0_q *)p;
                func_003886E8(&v10, &v10, 2.0f);
                v10.w = 5627.925f;
                damage_info_fill(&ev, obj, p->w28, p->f24, &v10);
                ev.b18 = 0;
                ev.b19 = 1;
                ev.h1A = *(u16 *)(obj + 0xAA);
                if (coll_line_result_us.p18 != 0) {
                    if ((s32)coll_line_result_us.p18 != p->w1C) {
                        func_003CF790(&coll_line_result_us.v20, 0, p->w1C, &ev, *(f32 *)(obj + 0x2C) / *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 1.25f);
                    }
                } else {
                    func_003CF790(&coll_line_result_us.v20, 0, p->w1C, &ev, *(f32 *)(obj + 0x2C) / *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 1.25f);
                }
            }
        }
        if (p->w18 == -1) {
            p->w18 = light_add_floats(obj + 0x10, 5.0f, 0.0f, 0.45f, 0.2f, 1.0f);
        } else {
            rec = &light_slots_l07_us[p->w18];
            rec->v10 = *(vu0_v4 *)(obj + 0x10);
            rec->v10.z = rec->v10.z + 1.0f;
            rec->v10.w = 5.0f;
            rec->f00 = 0.45f;
            rec->f04 = 0.2f;
            rec->f08 = 1.0f;
            rec->w0C = 0;
        }
        if (p->w14 > p->w2C) {
            glow_shot_explode(obj, p);
        }
        break;
    case 1:
        glow_shot_explode(obj, p);
        break;
    }
    *(f32 *)(obj + 0xF4) = -func_00388A28(func_003887A0(p), p->f08);
    *(f32 *)(obj + 0xF8) = func_00388A28(p->f00, p->f04);
    *(f32 *)(obj + 0xF0) = func_00389380(*(f32 *)(obj + 0xF0), 0.11635529f);
    func_003BDA38(obj, 0, &v10);
    r = func_0037E1D8(0x28);
    f = *(f32 *)(obj + 0x2C) / *(f32 *)(*(u8 **)(obj + 0x24) + 0x24) * 0.6f * 210000.0f;
    g = func_0037E250(500.0f, 1500.0f);
    o = particle_spawn_ember_us(&v10, zero_vector_l07_us, 0x14, 0x60, 0x101010, r, f, g, 1.0f, 0.0f, 0.0f);
    if (o != 0) {
        o[2] = *particle_texture_lists_l07_us.p5C;
        o[3] = 0x44;
    }
    *(vu0_q *)&ev = *(vu0_q *)&v10;
    i = 3;
    hp = &p->hist[2];
    for (; i > 0; i--) {
        hp[1] = hp[0];
        hp--;
    }
    p->hist[0] = *(vu0_v4 *)&ev;
    p->w30 = p->w30 + 1;
    if (p->w30 >= 4) {
        func_L01_004026A0_003E22E0(glow_shot_draw, obj);
    }
}
/* localdecomp:end func_L07_003E22E0 */
