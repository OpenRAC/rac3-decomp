#include "common.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/hero.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4;
typedef struct {
    V4 a;
    V4 b;
    V4 c;
    V4 pos;
} ShrubMatrix;
typedef struct {
    u8 pad0[0xC];
    f32 xC;
    u8 pad10[6];
    u8 x16;
    u8 pad17[3];
    u8 x1A;
} ShrubInstance;

/* localdecomp:start func_L23_003A5890 */
extern u16 **shrub_groups_holostar_us;
__asm__(".extern D_L23_001D676C, 16");
extern u8 *shrub_instances_holostar_us;
__asm__(".extern D_L23_001DFF88, 16");
extern u8 *shrub_matrices_holostar_us;
__asm__(".extern D_L23_001DFF90, 16");
extern u8 *holostar_boss_moby;
extern s32 frame_counter_holostar;
extern struct Hero hero_us;
extern void breakable_shrubs_draw(u8 *);
extern f32 dist2_xy(void *, void *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00388960(f32);
extern f32 func_00388978(f32);
extern f32 func_00389380(f32, f32);
extern f32 func_0037E250(f32, f32);
extern s32 func_0037E208(s32, s32);
extern s32 func_003894A0(s32, s32, f32);
extern s32 level_l01_sound_play(s32, s32, void *, s32);
extern s32 particle_spawn_three_phase(void *, void *, void *, s32, s32, s32, s32, s32, s32);
extern void draw_callback2_add(void (*)(u8 *), u8 *);
extern void explosion_at_point(u8 *, f32);
extern void breakable_shrubs_init(u8 *);
extern u8 *shrub_debris_spawn(u8 *, u8 *, vu0_q *);

void breakable_shrubs_update(u8 *self)
{
    s32 *v = *(s32 **)(self + 0x68);
    ShrubInstance *e;
    ShrubMatrix *m;
    f32 scale;
    s32 i;

    if (self[0x20] == 0) {
        breakable_shrubs_init(self);
    } else if (self[0x20] == 2) {
        return;
    }
    if (v[0] >= 0 && frame_counter_holostar % 3 == 1) {
        u16 *p =  shrub_groups_holostar_us[v[0]];
        while (p != 0 && ((s16)p[-1] >= 0 || p == shrub_groups_holostar_us[v[0]])) {
            e = (ShrubInstance *)(shrub_instances_holostar_us + ((*p & 0x7FFF) << 5));
            if (e == 0)
                break;
            if (!(e->x16 & 1)) {
                m = (ShrubMatrix *)(shrub_matrices_holostar_us + ((*p & 0x7FFF) << 6));
                if ((fabs_asm(m->pos.z - hero_us.pos.z) < 0.5f &&
                     dist2_xy(&m->pos, &hero_us.pos) < 4.0f) ||
                    (fabs_asm(m->pos.z - *(f32 *)(holostar_boss_moby + 0x18)) < 0.5f &&
                     dist2_xy(&m->pos, holostar_boss_moby + 0x10) < 4.0f)) {
                    f32 ang;

                    explosion_at_point((u8 *)&m->pos, e->xC * 0.75f);
                    scale = e->xC * 2.0f * func_0037E250(0.9f, 1.1f);
                    ang = func_0037E250(-3.1415927f, 3.1415927f);
                    m->a.x = func_00388960(ang) * scale;
                    m->a.y = func_00388978(ang) * scale;
                    m->a.z = 0.0f;
                    m->b.x = func_00388960(func_00389380(ang, 1.5707964f)) * scale;
                    m->b.y = func_00388978(func_00389380(ang, 1.5707964f)) * scale;
                    qzero(&m->c);
                    m->b.z = 0.0f;
                    m->c.z = scale;
                    m->pos.z += 0.2f / scale;
                    m->pos.w = 1.0f;
                    e->x16 |= 1;
                }
            }
            p++;
        }
    }
    if (v[1] >= 0 && frame_counter_holostar % 3 == 2) {
        u16 *p;
        s32 id;
        p =  shrub_groups_holostar_us[v[1]];
        while (p != 0 && ((s16)p[-1] >= 0 || p == shrub_groups_holostar_us[v[1]])) {
            id = *p & 0x7FFF;
            e = (ShrubInstance *)(shrub_instances_holostar_us + (id << 5));
            if (e == 0)
                break;
            if (!(e->x16 & 1)) {
                V4 vel;
                V4 c1;
                V4 c2;
                s32 hit = 0;

                m = (ShrubMatrix *)(shrub_matrices_holostar_us + (id << 6));
                if (fabs_asm(m->pos.z - hero_us.pos.z) < 0.5f &&
                    dist2_xy(&m->pos, &hero_us.pos) < 4.0f) {
                    f32 ang;

                    hit = 1;
                    ang = func_00388A28(m->pos.x - hero_us.pos.x, m->pos.y - hero_us.pos.y);
                    func_00389380(ang, func_0037E250(-0.5235988f, 0.5235988f));
                    vel.x = func_00388960(ang) * func_0037E250(0.06666667f, 0.13333334f);
                    vel.y = func_00388978(ang) * func_0037E250(0.06666667f, 0.13333334f);
                    vel.z = 0.0f;
                    vec_add_ba(&vel, &vel, &hero_us.vel);
                    vel.z = 0.06666667f;
                } else if (fabs_asm(m->pos.z - *(f32 *)(holostar_boss_moby + 0x18)) < 0.5f &&
                           dist2_xy(&m->pos, holostar_boss_moby + 0x10) < 4.0f) {
                    f32 ang;

                    hit = 1;
                    ang = func_00388A28(m->pos.x - *(f32 *)(holostar_boss_moby + 0x10),
                                        m->pos.y - *(f32 *)(holostar_boss_moby + 0x14));
                    func_00389380(ang, func_0037E250(-0.5235988f, 0.5235988f));
                    vel.x = func_00388960(ang) * func_0037E250(0.06666667f, 0.13333334f);
                    vel.y = func_00388978(ang) * func_0037E250(0.06666667f, 0.13333334f);
                    vel.z = 0.0f;
                    vec_add_ab(&vel, &vel, *(u8 **)(holostar_boss_moby + 0x68) + 0x110);
                    vel.z = 0.06666667f;
                }
                if (hit) {
                    e->x16 |= 1;
                    shrub_debris_spawn((u8 *)e, (u8 *)m, (vu0_q *)&vel);
                    level_l01_sound_play(0x10, 0, 0, 0);
                    qzero(&c1);
                    qzero(&c2);
                    for (i = 0; i < 12; i++) {
                        c1.x = func_0037E250(-0.083333336f, 0.16666667f);
                        c1.y = func_0037E250(-0.083333336f, 0.16666667f);
                        c1.z = func_0037E250(0.083333336f, 0.16666667f);
                        c2.w = c1.w = func_0037E250(0.1f, 0.4f);
                        c2.z = 0.0f;
                        particle_spawn_three_phase(&m->pos, &c1, &c2,
                                          func_003894A0(0x80004080, 0x80408080, func_0037E250(0.0f, 1.0f)),
                                          func_003894A0(0x4080, 0x408080, func_0037E250(0.0f, 1.0f)),
                                          func_0037E208(1, 10), func_0037E208(10, 20),
                                          func_0037E208(15, 30), 0x1003C);
                    }
                }
            }
            p++;
        }
    }
    draw_callback2_add(breakable_shrubs_draw, self);
}
/* localdecomp:end func_L23_003A5890 */
