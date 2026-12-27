#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_003D71C8 */
void enemy_hatch_update_us(s32 self) {
    extern void enemy_hatch_init(s32);
    extern s32 enemy_hatch_members_cleared(u8 *);
    extern void moby_set_state(s32, s32, s32);
    extern void enemy_hatch_move_doors(s32);
    extern void enemy_hatch_move_platform(s32);
    struct EnemyHatchVars2 *v;
    enemy_hatch_init(self);
    v = ((struct Moby *)self)->pvar;
    switch (((struct Moby *)self)->state) {
    case 1: break;
    case 2:
        if (v->unk_2C != 0.0f) {
            v->unk_2C -= 0.0149999997f;
            if (v->unk_2C <= 0.0f) v->unk_2C = 0.0f;
        }
        if (enemy_hatch_members_cleared((u8 *)self)) moby_set_state(self, 7, -1);
        enemy_hatch_move_doors(self);
        break;
    case 3:
        if (enemy_hatch_members_cleared((u8 *)self)) moby_set_state(self, 6, -1);
        break;
    case 4:
        v->unk_2C += 0.0149999997f;
        if (v->unk_2C > 1.0f) {
            v->unk_2C = 1.0f;
            if (v->unk_3C) moby_set_state(self, 5, -1);
            else moby_set_state(self, 3, -1);
        }
        enemy_hatch_move_doors(self);
        break;
    case 5:
        v->unk_28 += 0.00999999978f;
        if (v->unk_28 > 1.0f) {
            v->unk_28 = 1.0f;
            moby_set_state(self, 2, -1);
        }
        enemy_hatch_move_platform(self);
        break;
    case 6:
        v->unk_2C -= 0.0149999997f;
        if (v->unk_2C <= 0.0f) {
            v->unk_2C = 0.0f;
            moby_set_state(self, 1, -1);
        }
        enemy_hatch_move_doors(self);
        break;
    case 7:
        if (v->unk_2C != 0.0f) {
            v->unk_2C -= 0.0149999997f;
            if (v->unk_2C <= 0.0f) v->unk_2C = 0.0f;
            enemy_hatch_move_doors(self);
        }
        v->unk_28 += 0.00999999978f;
        if (v->unk_28 >= 2.0f && v->unk_2C <= 0.0f) {
            v->unk_28 = 0.0f;
            moby_set_state(self, 1, -1);
        }
        enemy_hatch_move_platform(self);
        break;
    }
}
/* localdecomp:end func_L07_003D71C8 */
