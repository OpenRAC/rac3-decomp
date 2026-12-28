#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_09.h"
#include "names/us/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L09_003CBA70 */
extern s32 level_current_us __attribute__((section(".sdata")));
__asm__(".extern D_001D545C, 16");
extern u16 *moby_groups_tyhrranosis_us[];
extern u8 *moby_array_base_tyhrranosis_us;
__asm__(".extern D_L09_001E011C, 16");
extern u8 *D_L09_001E011C_2;
extern s32 moby_group_last_index_tyhrranosis_us;
extern u8 progress_flags_us[][16];
extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern HatchMemberMethods *class_vtable_get(s32, s32, s32);
extern s32 timer_tick_us(void *);
extern s32 point_in_cuboid_us(void *, s32, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern f32 cosine_ease_us(f32, f32, f32);


/* Update of a hinged hatch that swings open, activates the mobys of a group and swings shut again
   once none that are still active remain in its cuboids. A linked moby is told whether the first
   cuboid is occupied. */
void enemy_l09_hatch_update_us(struct Moby *a0) {
    struct EnemyHatchVars *s = a0->pvar;
    u8 ok1;
    u8 ok2;
    u16 *p;
    struct Moby *e;
    HatchMemberMethods *v;
    s32 t;

    switch (a0->state) {
    case 0: {
        s32 t0;
        s32 lv;
        struct EnemyL09HatchRecord *q;
        a0->draw_dist = 200;
        a0->update_dist = 200;
        t0 = s->unk_04;
        if (t0 != -1) {
            q = D_L09_001E011C_2 + (t0 << 8);
            q->unk_32 = 200;
            q->unk_30 = 200;
        }
        lv = level_current_us;
        s->unk_0C = 0.008333333767950535f;
        if ((progress_flags_us[lv][a0->mission] & 0x80) && s->unk_1C != 0) {
            moby_set_state(a0, 3, -1);
        } else {
            moby_set_state(a0, 1, -1);
        }
        break;
    }
    case 1:
        if (moby_state_entered(a0) != 0) {
            a0->rotation.x = -DEG_TO_RAD(90.0f);
        }
        break;
    case 2:
        if (moby_state_entered(a0) != 0) {
            s->timer = 120;
            moby_play_sound_us(0, 0, a0);
        }
        if (timer_tick_us(&s->timer) != 0) {
            moby_set_state(a0, 3, -1);
        } else {
            a0->rotation.x = cosine_ease_us(0.0f, -DEG_TO_RAD(90.0f), (f32)s->timer * s->unk_0C);
        }
        break;
    case 3:
        ok1 = 1;
        ok2 = 1;
        if (moby_state_entered(a0) != 0) {
            *(s32 *)&a0->rotation.x = 0;
            if (a0->class_byte == 1) {
                HatchMemberMethods *v1;
                struct Moby *e1;
                for (p = moby_groups_tyhrranosis_us[s->moby_group_index];
                     (s->moby_group_index & 0xFF) != 0xFF && s->moby_group_index <= moby_group_last_index_tyhrranosis_us && p != 0 &&
                     ((s16)p[-1] >= 0 || p == moby_groups_tyhrranosis_us[s->moby_group_index]);
                     p++) {
                    e1 = (struct Moby *)(moby_array_base_tyhrranosis_us + ((*p & 0x7FFF) << 8));
                    if (e1 == 0) {
                        break;
                    }
                    v1 = class_vtable_get(e1->oclass, 5, 0xC);
                    if (v1 != 0) {
                        if (v1->unk_08(e1) != 0) {
                            v1->unk_00(e1);
                        }
                    }
                }
            }
        }
        if (a0->class_byte == 1) {
            for (p = moby_groups_tyhrranosis_us[s->moby_group_index];
                 (s->moby_group_index & 0xFF) != 0xFF && s->moby_group_index <= moby_group_last_index_tyhrranosis_us && p != 0 &&
                 ((s16)p[-1] >= 0 || p == moby_groups_tyhrranosis_us[s->moby_group_index]);
                 p++) {
                e = (struct Moby *)(moby_array_base_tyhrranosis_us + ((*p & 0x7FFF) << 8));
                if (e == 0) {
                    break;
                }
                v = class_vtable_get(e->oclass, 5, 0xC);
                if (v != 0) {
                    if (v->unk_08(e) == 0) {
                        if (point_in_cuboid_us(&e->position, s->cuboid_index, 0) != 0) {
                            ok1 = 0;
                        }
                    }
                    if (ok1 == 0 ||
                        (e->oclass != 0x18AD && v->unk_08(e) == 0 &&
                         point_in_cuboid_us(&e->position, s->cuboid_index2, 0) != 0)) {
                        ok2 = 0;
                    }
                }
            }
        } else {
            ok1 = 0;
            ok2 = 0;
        }
        {
            s32 t2;
            struct Moby *e2;
            t2 = s->unk_04;
            if (t2 != -1) {
                e2 = D_L09_001E011C_2 + (t2 << 8);
                if (e2->oclass == 0x1A77) {
                    ((EnemyL09HatchUpdateVars *)e2->pvar)->unk_0C = (u8)(ok1 ^ 1);
                }
            }
        }
        if (ok2 != 0) {
            moby_set_state(a0, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(a0) != 0) {
            s32 t3;
            struct Moby *e3;
            s->timer = 120;
            t3 = s->unk_04;
            if (t3 != -1) {
                e3 = moby_array_base_tyhrranosis_us + (t3 << 8);
                if (e3->oclass == 0x1A77) {
                    ((EnemyL09HatchUpdateVars *)e3->pvar)->unk_0C = 0;
                }
            }
        }
        if (timer_tick_us(&s->timer) != 0) {
            moby_set_state(a0, 1, -1);
        } else {
            a0->rotation.x = cosine_ease_us(-DEG_TO_RAD(90.0f), 0.0f, (f32)s->timer * s->unk_0C);
        }
        break;
    }
}
/* localdecomp:end func_L09_003CBA70 */
