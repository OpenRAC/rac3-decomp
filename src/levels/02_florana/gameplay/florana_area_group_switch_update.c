#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_02.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/variants/levels/02_florana/gameplay/florana_area_group_switch_update.h"

/* localdecomp:start func_L02_0032EF80 */
typedef struct FloranaAreaSwitchVars {
    s32 f0;
    s32 f4;
    u8 pad8[2];
    u8 fA;
    u8 pad_b[4];
    u8 fF;
} FloranaAreaSwitchVars;
typedef struct FloranaSwitchMemberMoby {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x13];
    u16 f34;
    u8 pad36[0x32];
    FloranaAreaSwitchVars *f68;
    u8 pad6C[0x3E];
    s16 fAA;
} FloranaSwitchMemberMoby;
typedef struct FloranaAreaSwitchMoby {
    u8 pad0[0x21];
    u8 f21;
    u8 pad22[0x46];
    FloranaAreaSwitchVars *f68;
} FloranaAreaSwitchMoby;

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
void florana_area_group_switch_update(FloranaAreaSwitchMoby *moby) {
    FloranaAreaSwitchVars *pvars;
    area_group_switch_init(moby);
    pvars = moby->f68;
    if (pvars->f0 != -1 && point_in_shape_group(hero_position, pvars->f0) != 0) {
        s16 *member_id;
        FloranaSwitchMemberMoby *member;
        member_id = moby_groups[moby->f21];
        while (moby->f21 != 0xFF && moby->f21 <= moby_group_total && member_id != 0 && (member_id[-1] >= 0 || member_id == moby_groups[moby->f21])) {
            member = (FloranaSwitchMemberMoby *)(moby_array + ((*member_id & 0x7FFF) << 8));
            if (member == 0) break;
            if ((FloranaAreaSwitchMoby *)member != moby) {
                member->f34 &= ~2;
                if (member->fAA == 0x18BD) member->f68->fF = 1;
                if (member->fAA == 0x18C2) member->f68->fA = 1;
            }
            member_id++;
        }
        if (pvars->f4 == -1) pvars->f4 = light_add(10.0f, 0.0f, &zero_vector, 0x7F608060);
    } else {
        s16 *member_id;
        FloranaSwitchMemberMoby *member;
        member_id = moby_groups[moby->f21];
        while (moby->f21 != 0xFF && moby->f21 <= moby_group_total && member_id != 0 && (member_id[-1] >= 0 || member_id == moby_groups[moby->f21])) {
            member = (FloranaSwitchMemberMoby *)(moby_array + ((*member_id & 0x7FFF) << 8));
            if (member == 0) break;
            if ((FloranaAreaSwitchMoby *)member != moby) {
                if (member->f20 != 1) {
                    if (member->fAA == 0x18BD) member->f68->fF = 0;
                    if (member->fAA == 0x18C2) member->f68->fA = 0;
                } else {
                    member->f34 |= 2;
                }
            }
            member_id++;
        }
        member = (FloranaSwitchMemberMoby *)pvars->f4;
        if ((s32)member != -1) { light_remove(); pvars->f4 = -1; }
    }
}
/* localdecomp:end func_L02_0032EF80 */

/* localdecomp:start func_L02_0032F1C8 */
typedef struct {
    s32 f0;
    s32 f4;
} S_B_0032F1C8;

typedef struct {
    u8 pad0[0x20];
    u8 f20;
    u8 pad21[0x0F];
    u8 f30;
    u8 pad31[0x37];
    S_B_0032F1C8 *f68;
} S_A_0032F1C8;

/* First-frame setup of the area switch: marks its light slot empty, sets the byte at +0x30 to
   0xFF and moves it to state 1. */
void area_group_switch_init(void *arg0) {
    S_A_0032F1C8 *moby = arg0;
    if (moby->f20 == 0) {
        moby->f68->f4 = -1;
        moby->f30 = 0xFF;
        moby->f20 = 1;
    }
}
/* localdecomp:end func_L02_0032F1C8 */
