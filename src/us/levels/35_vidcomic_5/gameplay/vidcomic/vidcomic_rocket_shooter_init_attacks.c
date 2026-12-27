#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_35.h"
#include "names/us/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/moby.h"

extern s32 rand_int_us(s32, s32);
extern void moby_point_position_us(void *, s32, void *);
extern void vidcomic_rocket_shooter_pick_attack_us(struct Moby *);

/* localdecomp:start func_L35_003A2460 */
#include "vu0.h"


extern f32 vec_angle_xz(void *);
extern u8 *cuboid_table_vidcomic_l35_us;

typedef struct {
    s32 a;
    s32 b;
    f32 da;
    f32 db;
    u8 pad10[8];
    s32 timer_19_c;
    s32 unk_1C;
} VidcomicRocketAttackChoice;

/* Chooses the enemy's next attack (random or in turn), works out the angles from its point 2 to
   the attack's two target cuboids and sets the delay before it. */
void vidcomic_rocket_shooter_pick_attack_us(struct Moby *m) {
    struct VidcomicL35Vars *v;
    VidcomicRocketAttackChoice *e;
    vu0_v4 d;

    v = m->pvar;
    if (v->unk_184 != 0) {
        v->attack = rand_int_us(0, v->attack_count - 1);
    } else {
        v->attack = (v->attack + 1) % v->attack_count;
    }
    e = (VidcomicRocketAttackChoice *)&v->unk_FC[4] + v->attack;
    if (e->unk_1C != 2) {
        moby_point_position_us(m, 2, &d);
        vec_sub_ba(&d, cuboid_table_vidcomic_l35_us + e->a * 128 + 0x30, &d);
        e->da = vec_angle_xz(&d);
        moby_point_position_us(m, 2, &d);
        vec_sub_ba(&d, cuboid_table_vidcomic_l35_us + e->b * 128 + 0x30, &d);
        e->db = vec_angle_xz(&d);
    }
    v->timer_19C = e->timer_19_c;
}
/* localdecomp:end func_L35_003A2460 */
