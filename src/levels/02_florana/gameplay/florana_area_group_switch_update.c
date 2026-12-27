#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/variants/levels/02_florana/gameplay/florana_area_group_switch_update.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_0032EF80 */
typedef struct FloranaAreaSwitchVars {
    s32 zone;
    s32 unk_04;
    u8 pad8[2];
    u8 unk_0A;
    u8 pad_b[4];
    u8 unk_0F;
} FloranaAreaSwitchVars;

extern u8 hero_position[];
extern s32 point_in_shape_group(void *a, s32 b);
extern s32 light_add(f32 c, f32 d, void *a, s32 b);
extern void light_remove(void);
extern void area_group_switch_init(void *p);
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C, 16");
extern u32 zero_vector;
__asm__(".extern D_L02_001D66B0, 16");
extern s32 moby_group_total;
__asm__(".extern D_001DE9D8_sda, 4");

/* While the hero is inside the switch's shape group, clears mode bit 2 on the other mobys of its
   group, sets a flag on those of classes 0x18BD and 0x18C2 and keeps a light on; on leaving,
   restores them and removes the light. */
void florana_area_group_switch_update(struct Moby *moby) {
    FloranaAreaSwitchVars *pvars;
    area_group_switch_init(moby);
    pvars = *(struct FloranaAreaSwitchVars **)&moby->pvar;
    if (pvars->zone != -1 && point_in_shape_group(hero_position, pvars->zone) != 0) {
        s16 *member_id;
        struct Moby *member;
        member_id = moby_groups[moby->group];
        while (moby->group != 0xFF && moby->group <= moby_group_total && member_id != 0 && (member_id[-1] >= 0 || member_id == moby_groups[moby->group])) {
            member = (struct Moby *)(moby_array + ((*member_id & 0x7FFF) << 8));
            if (member == 0) break;
            if ((struct Moby *)member != moby) {
                member->mode_flags &= ~2;
                if (member->oclass == 0x18BD) ((struct FloranaAreaSwitchVars *)member->pvar)->unk_0F = 1;
                if (member->oclass == 0x18C2) ((struct FloranaAreaSwitchVars *)member->pvar)->unk_0A = 1;
            }
            member_id++;
        }
        if (pvars->unk_04 == -1) pvars->unk_04 = light_add(10.0f, 0.0f, &zero_vector, 0x7F608060);
    } else {
        s16 *member_id;
        struct Moby *member;
        member_id = moby_groups[moby->group];
        while (moby->group != 0xFF && moby->group <= moby_group_total && member_id != 0 && (member_id[-1] >= 0 || member_id == moby_groups[moby->group])) {
            member = (struct Moby *)(moby_array + ((*member_id & 0x7FFF) << 8));
            if (member == 0) break;
            if ((struct Moby *)member != moby) {
                if (member->state != 1) {
                    if (member->oclass == 0x18BD) ((struct FloranaAreaSwitchVars *)member->pvar)->unk_0F = 0;
                    if (member->oclass == 0x18C2) ((struct FloranaAreaSwitchVars *)member->pvar)->unk_0A = 0;
                } else {
                    member->mode_flags |= 2;
                }
            }
            member_id++;
        }
        member = (struct Moby *)pvars->unk_04;
        if ((s32)member != -1) { light_remove(); pvars->unk_04 = -1; }
    }
}
/* localdecomp:end func_L02_0032EF80 */

/* localdecomp:start func_L02_0032F1C8 */
typedef struct {
    s32 unk_00;
    s32 unk_04;
} S_B;

typedef struct {
    u8 pad0[0x20];
    u8 unk_20;
    u8 pad21[0x0F];
    u8 unk_30;
    u8 pad31[0x37];
    S_B *unk_68;
} S_A;

/*
 * First-frame setup of the area switch: marks its light slot empty, sets the byte to 0xFF and
 * moves it to state 1.
 */
void area_group_switch_init(void *arg0) {
    S_A *moby = arg0;
    if (moby->unk_20 == 0) {
        moby->unk_68->unk_04 = -1;
        moby->unk_30 = 0xFF;
        moby->unk_20 = 1;
    }
}
/* localdecomp:end func_L02_0032F1C8 */
