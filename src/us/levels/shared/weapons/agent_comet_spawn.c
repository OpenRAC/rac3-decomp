#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_weapons_records.h"
#include "vu0.h"
#include "structs/weapons_types.h"
#include "structs/moby.h"
/* localdecomp:start func_U_L01_00395480 */
extern s32 D_L01_001DE0F0_00395480;
__asm__(".extern D_L01_001DE0F0_00395480, 4");
extern f32 acid_arc_point_count;
__asm__(".extern D_L01_001DE0F4, 4");
extern f32 D_L01_001DE0F8;
__asm__(".extern D_L01_001DE0F8, 4");
extern s32 D_L01_001E20B0_00395480;
__asm__(".extern D_L01_001E20B0_00395480, 4");
extern s32 D_L01_001E20B4;
__asm__(".extern D_L01_001E20B4, 4");
extern s32 D_L01_001E20B8;
__asm__(".extern D_L01_001E20B8, 4");
extern struct Hero hero_us;
extern struct Moby *moby_spawn_us(s32 class_id, s32 flags);
extern f32 rand_angle_us(void);
extern f32 rand_range_us(f32 a, f32 b);
extern f32 vec_length_us(vu0_v4 *v);
extern void aim_at_target(void *target, void *from, f32 s, vu0_v4 *v);
extern void vec_set_length_us(void *dst, void *src, f32 s);
extern s32 comet_buffer_align16(s32 n);
extern s32 projectile_curve_acquire(void *moby, void *a1, f32 a2, f32 a3, f32 a4);

typedef struct {
    /* 0x00 */ u8 pad_00[0x8];
    /* 0x08 */ s32 unk_08;
} AgentCometSpawnData;


/* from rac2-decomp's func_L00_003DBF50 */
/* The agents' comet (class 0x1893), scale 0.025. */
WeaponUpgradeFxDrawView *agent_comet_spawn_us(WeaponUpgradeFxDrawView *owner, s32 a1, vu0_q *pos, vu0_v4 *dir, s32 a4, s32 a5) {
    struct Moby *m;
    struct ClassU_l01_00395480Record *pv;
    vu0_v4 v;
    f32 len;
    s32 s, a, b;

    m = moby_spawn_us(0x1893, 0x80);
    if (m != 0) {
        m->state = 0;
        pv = m->pvar;
        m->update_dist = 0xFF;
        m->draw_dist = 0xFF;
        pv->angle = rand_angle_us();
        pv->unk_58 = rand_range_us(DEG_TO_RAD(1280.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(36.0f));
        pv->oclass = ((struct Moby *)owner)->oclass;
        pv->unk_6C = 0;
        pv->unk_74 = a5;
        *(vu0_q *)&m->position = *pos;
        m->opacity = 0x50;
        m->mode_flags |= 0x100;
        m->scale = 0.0250000003725f;
        m->glow_color = 0x7F4080FF;
        pv->unk_70 = a4;
        pv->unk_60 = a1;
        {
            AgentCometSpawnData *ps = owner->pvar;

            if (D_L01_001DE0F0_00395480 == 0) {
                s = ps->unk_08;
                D_L01_001E20B0_00395480 = s;
                a = comet_buffer_align16(s + 0x100);
                D_L01_001E20B4 = a;
                b = comet_buffer_align16(a + 0x4B00);
                D_L01_001E20B8 = b;
                comet_buffer_align16(b + 0xA0);
                D_L01_001DE0F0_00395480 = 1;
            }
        }
        if (hero_us.aimed_target != 0) {
            len = vec_length_us(dir);
            if (len == 0.0f) {
                len = 1.0f;
            }
            aim_at_target(hero_us.aimed_target, pos, len, dir);
            pv->unk_00 = *dir;
        } else {
            pv->unk_00 = *dir;
        }
        v = *dir;
        v.x += rand_range_us(-0.150000005960f, 0.150000005960f);
        v.y += rand_range_us(-0.150000005960f, 0.150000005960f);
        vec_set_length_us(&v, &v, rand_range_us(D_L01_001DE0F8 * NTSC_FRAME_TIME, acid_arc_point_count * NTSC_FRAME_TIME) * 0.5f);
        pv->unk_5C = 0x60;
        pv->unk_50 = 0x2A8;
        pv->unk_68 = ((s32 (*)(void *, f32, f32, f32, s32))projectile_curve_acquire)(m, 1.0f, 1.0f, 1.0f, 0);
    }
    return m;
}
/* localdecomp:end func_U_L01_00395480 */
