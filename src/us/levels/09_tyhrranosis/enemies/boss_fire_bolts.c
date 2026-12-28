#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/tyhrranosis_records.h"

#include "vu0.h"
#include "structs/moby.h"
extern s32 timer_tick_short_us(void *);

/* localdecomp:start func_L09_003BD098 */
extern u8 *moby_array_base_tyhrranosis_us;
__asm__(".extern D_L09_001E011C, 16");
extern void moby_point_position_us(void *, s32, void *);
extern f32 fast_atan2_us(f32, f32);
extern f32 angle_add_us(f32, f32);
extern f32 vec_distance_xy_us(void *, void *);
extern void dir_from_angles_us(void *, f32, f32, f32);
extern s32 moby_play_sound_us(s32, s32, void *);
extern void bolt_shot_spawn_us(u8 *, f32 *, f32 *, f32, u8);
extern struct Hero hero_us;

/* When the cooldown has expired, fires a bolt from one of the weapon's barrels, or both spread 25
   degrees apart, towards the aim point or along the barrel, pitched towards the hero. */
void boss_fire_bolts_us(struct Moby *a0, s32 a1, f32 *a2) {
    struct BossFireBoltsVars *p = a0->pvar;
    u8 *e = moby_array_base_tyhrranosis_us + (p->moby_index << 8);
    f32 v0[4];
    f32 v1[4];
    f32 m[4];
    f32 ang;
    s32 i;
    s32 has;
    if (timer_tick_short_us(&p->timer) == 0)
        return;
    i = 0;
    has = a2 != 0;
    for (; i < (a1 ? 2 : 1); i++) {
        moby_point_position_us(e, i == 0 ? 9 : 0xD, v0);
        moby_point_position_us(e, i == 0 ? 0xA : 0xE, v1);
        if (a2 == 0) {
            if (a1 != 0) {
                ang = angle_add_us(fast_atan2_us(v1[0] - v0[0], v1[1] - v0[1]),
                                    i == 0 ? -DEG_TO_RAD(25.0f) : DEG_TO_RAD(25.0f));
            } else {
                ang = fast_atan2_us(v1[0] - v0[0], v1[1] - v0[1]);
            }
        } else {
            ang = fast_atan2_us(a2[0] - v0[0], a2[1] - v0[1]);
        }
        dir_from_angles_us(m, 1.0f, ang,
                      fast_atan2_us(vec_distance_xy_us(v1, &hero_us.body_center.x), hero_us.body_center.z - v1[2]));
        if (p->unk_D5A == -1)
            p->unk_D5A = moby_play_sound_us(0, 4, e);
        bolt_shot_spawn_us(a0, v1, m, p->damage_record.damage3, has);
    }
    p->timer = 3;
}
/* localdecomp:end func_L09_003BD098 */
