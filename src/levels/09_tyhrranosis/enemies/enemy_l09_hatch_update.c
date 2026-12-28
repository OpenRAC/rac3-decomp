#include "common.h"
#include "version.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_09.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_09.h"
#include "names/levels/shared.h"
#include "pvars/tyhrranosis.h"
#include "structs/moby.h"
#include "structs/tyhrranosis_records.h"
#include "structs/enemies_types.h"


/* localdecomp:start func_L09_003CD520 */
extern u16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L09_001E009C, 16");
extern u8 *D_L09_001E009C_sda;
extern s32 D_L09_001E00D8_sda;
extern u8 progress_flags[][16];
extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern HatchMemberMethods *class_vtable_get(s32, s32, s32);
extern s32 timer_tick(void *);
extern s32 point_in_cuboid(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern f32 cosine_ease(f32, f32, f32);


/* Update of a hinged hatch that swings open, activates the mobys of a group and swings shut
   again once none that are still active remain in its cuboids. A linked moby is told whether the
   first cuboid is occupied. */
void enemy_l09_hatch_update(struct Moby *moby) {
    struct EnemyHatchVars *pvars = moby->pvar;
    u8 first_clear;
    u8 all_clear;
    u16 *member;
    struct Moby *enemy;
    HatchMemberMethods *methods;
    s32 t;

    switch (moby->state) {
    case 0: {
        s32 t0;
        s32 level;
        struct EnemyL09HatchRecord *q;
        moby->draw_dist = 200;
        moby->update_dist = 200;
        t0 = pvars->unk_04;
        if (t0 != -1) {
            q = D_L09_001E009C_sda + (t0 << 8);
            q->unk_32 = 200;
            q->unk_30 = 200;
        }
        level = *(s32 *)LEVEL_ADDRESS(0x1D545C);
        pvars->unk_0C = 0.01f;
        if ((progress_flags[level][moby->mission] & 0x80) && pvars->unk_1C != 0) {
            moby_set_state(moby, 3, -1);
        } else {
            moby_set_state(moby, 1, -1);
        }
        break;
    }
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->rotation.x = -1.5707964f;
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            pvars->timer = 100;
            moby_play_sound(0, 0, moby);
        }
        if (timer_tick(&pvars->timer) != 0) {
            moby_set_state(moby, 3, -1);
        } else {
            moby->rotation.x = cosine_ease(0.0f, -1.5707964f, (f32)pvars->timer * pvars->unk_0C);
        }
        break;
    case 3:
        first_clear = 1;
        all_clear = 1;
        if (moby_state_entered(moby) != 0) {
            *(s32 *)&moby->rotation.x = 0;
            if (moby->class_byte == 1) {
                HatchMemberMethods *wake_methods;
                struct Moby *woken;
                for (member = moby_groups[pvars->moby_group_index];
                     (pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= D_L09_001E00D8_sda && member != 0 &&
                     ((s16)member[-1] >= 0 || member == moby_groups[pvars->moby_group_index]);
                     member++) {
                    woken = (struct Moby *)(moby_array + ((*member & 0x7FFF) << 8));
                    if (woken == 0) {
                        break;
                    }
                    wake_methods = class_vtable_get(woken->oclass, 5, 0xC);
                    if (wake_methods != 0) {
                        if (wake_methods->unk_08(woken) != 0) {
                            wake_methods->unk_00(woken);
                        }
                    }
                }
            }
        }
        if (moby->class_byte == 1) {
            for (member = moby_groups[pvars->moby_group_index];
                 (pvars->moby_group_index & 0xFF) != 0xFF && pvars->moby_group_index <= D_L09_001E00D8_sda && member != 0 &&
                 ((s16)member[-1] >= 0 || member == moby_groups[pvars->moby_group_index]);
                 member++) {
                enemy = moby_array + ((*member & 0x7FFF) << 8);
                if (enemy == 0) {
                    break;
                }
                methods = class_vtable_get(enemy->oclass, 5, 0xC);
                if (methods != 0) {
                    if (methods->unk_08(enemy) == 0) {
                        if (point_in_cuboid(&enemy->position, pvars->cuboid_index, 0) != 0) {
                            first_clear = 0;
                        }
                    }
                    if (first_clear == 0 ||
                        (enemy->oclass != 0x18AD && methods->unk_08(enemy) == 0 &&
                         point_in_cuboid(&enemy->position, pvars->cuboid_index2, 0) != 0)) {
                        all_clear = 0;
                    }
                }
            }
        } else {
            first_clear = 0;
            all_clear = 0;
        }
        {
            s32 t2;
            struct Moby *e2;
            t2 = pvars->unk_04;
            if (t2 != -1) {
                e2 = D_L09_001E009C_sda + (t2 << 8);
                if (e2->oclass == 0x1A77) {
                    ((EnemyL09HatchUpdateVars *)e2->pvar)->unk_0C = (u8)(first_clear ^ 1);
                }
            }
        }
        if (all_clear != 0) {
            moby_set_state(moby, 4, -1);
        }
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            s32 t3;
            struct Moby *e3;
            pvars->timer = 100;
            t3 = pvars->unk_04;
            if (t3 != -1) {
                e3 = moby_array + (t3 << 8);
                if (e3->oclass == 0x1A77) {
                    ((EnemyL09HatchUpdateVars *)e3->pvar)->unk_0C = 0;
                }
            }
        }
        if (timer_tick(&pvars->timer) != 0) {
            moby_set_state(moby, 1, -1);
        } else {
            moby->rotation.x = cosine_ease(-1.5707964f, 0.0f, (f32)pvars->timer * pvars->unk_0C);
        }
        break;
    }
}
/* localdecomp:end func_L09_003CD520 */
