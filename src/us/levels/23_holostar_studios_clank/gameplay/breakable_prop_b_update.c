#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L23_003BB150 (src/levels/23_holostar_studios_clank/L23_003B94C8.c) */
typedef int u128_t __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct { u8 pad0[0x20]; u8 a20[0x10]; u128_t pos; } PropCuboid;
typedef struct {
    s32 id;
    f32 x4;
    s32 x8;
    f32 xC;
    u8 pad10[0x10];
    u8 x20[0x10];
} BreakablePropVars;
typedef struct {
    u8 pad0[0x10];
    u128_t pos;
    u8 pad20[0xC];
    f32 scale;
    u8 pad30[4];
    u16 x34;
    u8 pad36[0x32];
    BreakablePropVars *vars;
    u8 pad6C[0x54];
    V4 m[3];
} BreakablePropMoby;
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern u16 **D_L23_001D6764_003B9678;
extern PropCuboid *scenery_matrices_holostar;
extern u8 *D_L23_001E0094_3B9940;
extern u8 *scenery_instances_holostar;
extern s16 scenery_class_ids_holostar[];
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_003BD360(void *);
extern u16 **D_L23_001D6764_003B9678;
extern PropCuboid *scenery_matrices_holostar;
extern u8 *D_L23_001E0094_3B9940;
extern s16 scenery_class_ids_holostar[];
#include "vu0.h"
extern void func_003886E8(void *, void *, f32);
extern void moby_set_state(void *, s32, s32);
extern u16 **D_L23_001D6764_003B9678;
extern u8 *scenery_instances_holostar;
extern s16 scenery_class_ids_holostar[];
extern u16 **D_L23_001D6764_003B9678;
extern u8 *scenery_instances_holostar;
extern s16 scenery_class_ids_holostar[];

/* localdecomp:start func_L23_003B9678 */
/* MATCH (file flags as is: L23_003B94C8.c) */
#include "vu0.h"
#include "structs/hero.h"
extern struct Hero hero_us;
extern u16 **D_L23_001D6764_003B9678;
__asm__(".extern D_L23_001D6764_003B9678, 16");
extern PropCuboid *scenery_matrices_holostar;
__asm__(".extern D_L23_001E009C, 16");
extern u8 *D_L23_001E0094_3B9940;
__asm__(".extern D_L23_001E0094_3B9940, 4");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0094, 16");
extern s16 scenery_class_ids_holostar[];
extern V4 breakable_prop_b_spray_offsets_us[2] __attribute__((section(".sdata")));
__asm__(".extern D_L23_001DE5A0, 4");
extern s32 damage_queue_get(void *, s32, s32);
extern void moby_set_state(void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void breakable_prop_b_draw_glows(u8 *m);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern void func_L01_0044ED60(void *m, s32 a, void *b, f32 x1, f32 x2, f32 x3, f32 x4, s32 e,
                          f32 x5, f32 x6, s32 f, s32 g, s32 c, s32 d, f32 x0, f32 one,
                          s32 h, s32 k);
extern void func_003888C8(void *, void *, void *);
extern void func_003886E8(void *, void *, f32);
extern void moby_particle_spray_us(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);
extern s32 func_0039FE80(s32, s32, void *);
extern void func_003BD360(void *);

void breakable_prop_b_update(BreakablePropMoby *self)
{
    BreakablePropVars *v = self->vars;
    u8 *t;
    u16 *p;
    u16 *p2;
    PropCuboid *m;
    u8 *e;
    f32 ang;
    V4 d;
    V4 r;
    V4 o;
    s32 i;

    if (*(u8 *)((u8 *)self + 0x20) == 1) {
        t = (u8 *)damage_queue_get(self, -1, 0);
        if (t != 0 && *(f32 *)(t + 0x2C) > 9.0f) {
            moby_set_state(self, 2, -1);
        }
        p = D_L23_001D6764_003B9678[v->id];
        while (p != 0 && ((s16)p[-1] >= 0 || p == D_L23_001D6764_003B9678[v->id])) {
            m = scenery_matrices_holostar + (*p & 0x7FFF);
            if (m == 0)
                break;
            if (scenery_class_ids_holostar[(D_L23_001E0094_3B9940 + ((*p & 0x7FFF) << 5))[0x1D]] == 0x1CF8 &&
                fabs_asm(((V4 *)&m->pos)->z - ((V4 *)&self->pos)->z) > 0.01f) {
                moby_set_state(self, 2, -1);
            }
            p++;
        }
        draw_callback2_add(breakable_prop_b_draw_glows, self);
    }
    if (*(u8 *)((u8 *)self + 0x20) == 2) {
        ang = func_00388A28(((V4 *)&self->pos)->x - hero_us.pos.x, ((V4 *)&self->pos)->y - hero_us.pos.y);
        d.x = func_00388960(ang) * 0.25f;
        d.y = func_00388978(ang) * 0.25f;
        d.z = 0.0f;
        d.w = 1.0f;
        func_L01_0044ED60(self, 0xFF, &d, 3.0f, 6.0f, 3.0f, 6.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 0, 0x23, 1.0f, 1.0f, 0, 3);
        p2 = D_L23_001D6764_003B9678[v->id];
        while (p2 != 0 && ((s16)p2[-1] >= 0 || p2 == D_L23_001D6764_003B9678[v->id])) {
            e = scenery_instances_holostar + ((*p2 & 0x7FFF) << 5);
            if (e == 0)
                break;
            if (scenery_class_ids_holostar[e[0x1D]] == 0x1CF8) {
                e[0x1E] |= 4;
                break;
            }
            p2++;
        }
        for (i = 0; i < 2; i++) {
            qzero(&r);
            func_003888C8(&o, &breakable_prop_b_spray_offsets_us[i], self->m);
            func_003886E8(&o, &o, v->x4);
            moby_particle_spray_us(self, &o, 5.0f, &r, 0x28, 0, 0, 0.3333333432674408f, 2.0f, 10.0f, 1.0f);
        }
        func_0039FE80(0, 0, self);
        func_003BD360(self);
    }
}
/* localdecomp:end func_L23_003B9678 */
