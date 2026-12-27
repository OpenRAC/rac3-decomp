#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"
#include "structs/enemy.h"
/* localdecomp:start func_L01_0037BB28 */
#include "vu0.h"
typedef struct {
    f32 unk_00, unk_04, unk_08, unk_0C;
    f32 e0, e4, e8, eC;
    vu0_q unk_20;
    vu0_q unk_30;
    u8 unk_40[0x10];
    f32 unk_50, unk_54, unk_58, unk_5C, unk_60, unk_64, unk_68, unk_6C, unk_70, unk_74, unk_78, unk_7C, unk_80, unk_84, unk_88, unk_8C, unk_90, unk_94;
    u8 timer[8];
    u8 *owner;
    u8 *target;
    u8 unk_A8[8];
} S_Slot;
typedef struct {
    u8 unk_00[0x50];
    s32 cnt;
    u8 unk_54[0x3C];
    S_Slot slots[12];
} S_Obj;

extern struct Hero hero_us;
extern s32 ball_touched_mobys_us[];
extern void moby_point_position_us(void *, s32, void *);
extern s32 ball_damage_us(void *, s32, f32, void *, void *);
extern void holo_link_add(void *, s32, s32);
extern f32 angle_add_us(f32, f32);
extern f32 fast_cos_us(f32);
extern f32 fast_sin_us(f32);
extern void gravity_up(void *, void *);
extern void vec_scale_us(void *, void *, f32);
extern struct DamageRecord *moby_damage_record_us(u8 *);
extern s32 timer_tick_us(void *);

/* Updates the Holo Shield's links: links each moby that its 6 u ball_damage touches for 3000
   frames, sways each link's two curve offsets, moves its ends to the shield and to the target
   (raised along gravity's up), and drops a link whose time has run out. */
void holo_links_update_us(struct Moby *a) {
    S_Obj *s5 = a->pvar;
    vu0_q q0;
    vu0_q tmp;
    S_Slot *p;
    struct DamageRecord *v;
    s32 n;
    s32 i;
    s32 k;
    struct Hero *h;
    moby_point_position_us(a, 0, &q0);
    n = ball_damage_us(&a->position, 1, 6.0f, a, 0);
    for (i = 0; i < n; i++) {
        holo_link_add(a, ball_touched_mobys_us[i], 3000);
    }
    for (k = 0; k < 12; k++) {
        if (s5->slots[k].owner != a) {
            continue;
        }
        if (s5->slots[k].target == 0) {
            continue;
        }
        p = &s5->slots[k];
        p->unk_50 = angle_add_us(p->unk_50, p->unk_5C);
        p->unk_54 = angle_add_us(p->unk_54, p->unk_60);
        p->unk_58 = angle_add_us(p->unk_58, p->unk_64);
        p->unk_74 = angle_add_us(p->unk_74, p->unk_80);
        p->unk_78 = angle_add_us(p->unk_78, p->unk_84);
        p->unk_7C = angle_add_us(p->unk_7C, p->unk_88);
        p->unk_00 = fast_cos_us(p->unk_50) * p->unk_68;
        p->unk_04 = fast_sin_us(p->unk_54) * p->unk_6C;
        p->unk_08 = -fast_sin_us(p->unk_58) * p->unk_70;
        p->e0 = fast_cos_us(p->unk_74) * p->unk_8C;
        p->e4 = fast_sin_us(p->unk_78) * p->unk_90;
        p->e8 = -fast_sin_us(p->unk_7C) * p->unk_94;
        p->unk_20 = q0;
        h = &hero_us;
        if (s5->slots[k].target == (u8 *)h->body_moby) {
            gravity_up(&a->position, &tmp);
            vec_scale_us(&tmp, &tmp, 0.8f);
            vec_add_ba(&p->unk_30, &h->pos, &tmp);
        } else {
            v = moby_damage_record_us(s5->slots[k].target);
            if (v != 0) {
                gravity_up(&a->position, &tmp);
                vec_scale_us(&tmp, &tmp, v->aim_height);
                vec_add_ba(&p->unk_30, s5->slots[k].target + 0x10, &tmp);
            }
        }
        if (timer_tick_us(p->timer) != 0) {
            p->owner = 0;
            p->target = 0;
            s5->cnt--;
        }
    }
}
/* localdecomp:end func_L01_0037BB28 */
