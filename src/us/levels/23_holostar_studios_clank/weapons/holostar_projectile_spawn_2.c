#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "pvars/holostar_studios_clank.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/hero.h"


extern struct Hero hero_us;
extern s32 frame_counter_holostar;
__asm__(".extern D_L23_001DECC0, 16");
extern void *func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_00404808(void *, void *);
extern f32 vec3_scale_in_place_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void func_L03_0043FC00(void *, s32, u8 *, s32, s32, f32, f32, f32, f32, u8, f32, f32, s32, s32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void moby_remove_us(void *);

/* localdecomp:start func_L23_003AF5B8 */
extern u16 **scenery_groups_holostar;
__asm__(".extern D_L23_001D6764, 16");
extern u8 *scenery_matrices_holostar;
__asm__(".extern D_L23_001E009C, 16");
extern u8 *scenery_instances_holostar;
__asm__(".extern D_L23_001E0094, 16");
extern u8 *D_L23_001E0094_003AF5B8;
__asm__(".extern D_L23_001E0094_003AF5B8, 4");
extern s16 scenery_class_ids_holostar[];
extern f32 D_L23_001DE2E0_003AF5B8;
__asm__(".extern D_L23_001DE2E0_003AF5B8, 4");
extern void func_L02_003E2E38(void *, void *, f32, void *, s32, s32, s32, f32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ f32 unk_38;
} HolostarProjectileSpawn2Data;

void breakable_scenery_glow_draw(void *arg0);

/*
 * Stands in for a group of scenery that can break: takes damage for it, looks for its pieces near
 * the hero, and breaks them when its health is used up.
 */
void breakable_scenery_proxy_update(struct Moby *self)
{
    struct BreakableSceneryVars *v = self->pvar;
    struct Moby *hit;
    u16 *p;
    u16 *q;
    HolostarProjectileSpawn2Data *m;
    u8 *e;
    f32 ang;
    vu0_v4 dir;
    f32 z;
    vu0_v4 b;
    vu0_v4 a;

    if (self->state == 1) {
        hit = func_L01_00447490(self, -1, 0);
        if (hit != 0) {
            v->unk_08 -= hit->scale;
            if (v->unk_08 <= 0.0f)
                func_L01_004450F0(self, 2, -1);
        }
        if ((frame_counter_holostar & 7) == (((s32)self >> 8) & 7)) {
            p = scenery_groups_holostar[v->group];
            while (p != 0 && ((s16)p[-1] >= 0 || p == scenery_groups_holostar[v->group])) {
                m = scenery_matrices_holostar + ((*p & 0x7FFF) << 6);
                if (m == 0)
                    break;
                if (scenery_class_ids_holostar[(D_L23_001E0094_003AF5B8 + ((*p & 0x7FFF) << 5))[0x1D]] == 0x1CCC &&
                    __builtin_fabsf(m->unk_38 - self->position.z) > 0.01f)
                    func_L01_004450F0(self, 2, -1);
                p++;
            }
        }
        func_L01_00404808(breakable_scenery_glow_draw, self);
    }
    if (self->state == 2) {
        ang = vec3_scale_in_place_us(self->position.x - hero_us.pos.x, self->position.y - hero_us.pos.y);
        dir.x = fast_cos_us(ang) * 0.25f;
        dir.y = fast_sin_us(ang) * 0.25f;
        dir.z = 0.0f;
        dir.w = 1.0f;
        z = dir.z;
        func_L03_0043FC00(self, 0xFF, (u8 *)&dir, 3, 3, z, 5.0f, z, 1.0f, 0xFF, -1.0f, -1.0f, 0xB4, 0, 1.0f);
        q = scenery_groups_holostar[v->group];
        while (q != 0 && ((s16)q[-1] >= 0 || q == scenery_groups_holostar[v->group])) {
            e = scenery_instances_holostar + ((*q & 0x7FFF) << 5);
            if (e == 0)
                break;
            if (scenery_class_ids_holostar[e[0x1D]] == 0x1CCC) {
                e[0x1E] |= 4;
                break;
            }
            q++;
        }
        qzero(&a);
        qzero(&b);
        a.z = D_L23_001DE2E0_003AF5B8;
        func_L02_003E2E38(self, &a, 5.0f, &b, 0x28, 0, 0, 0.33333334f, 2.0f, 10.0f, 1.0f);
        moby_play_sound_us(0, 0, self);
        moby_remove_us(self);
    }
}
/* localdecomp:end func_L23_003AF5B8 */
