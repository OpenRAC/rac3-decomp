#include "common.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/levels/single/d_l02_001de9d8.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/variants/levels/02_florana/gameplay/florana_thrower_group_show.h"
#include "structs/moby.h"

/* localdecomp:start func_L02_0034FE10 */
typedef struct {
    /* 0x000 */ u8 unk_00[0x92C];
    /* 0x92C */ s32 moby_group;
    /* 0x930 */ s32 moby_group2;
} ThrowerGroupHidePvars;
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 moby_group_total_sda;
__asm__(".extern D_001DE9D8_sda, 4");
extern s32 moby_group_total;
__asm__(".extern D_L02_001DE9D8, 16");
void moby_sounds_stop(void *, s32);

/* Hides the class 0x16AD and 0x19DB members of the two moby groups named at pvars +0x92C and
   +0x930: draw and collision off, sounds stopped. */
void florana_thrower_groups_hide(struct Moby *moby) {
    ThrowerGroupHidePvars *pvars = moby->pvar;
    s16 *entry;
    if (pvars->moby_group == 0xFF) return;
    {
        entry = moby_groups[pvars->moby_group];
        while ((pvars->moby_group & 0xFF) != 0xFF && pvars->moby_group <= moby_group_total_sda && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[pvars->moby_group])) {
            struct Moby *member = (struct Moby *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) break;
            if (member->oclass == 0x16AD || member->oclass == 0x19DB) {
                member->collision = 0;
                member->mode_flags = (member->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(member, 1);
                member->mode_flags |= 2;
            }
            entry++;
        }
    }
    if (pvars->moby_group2 != 0xFF) {
        entry = moby_groups[pvars->moby_group2];
        while ((pvars->moby_group2 & 0xFF) != 0xFF && pvars->moby_group2 <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[pvars->moby_group2])) {
            struct Moby *member = (struct Moby *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->oclass == 0x16AD || member->oclass == 0x19DB) {
                member->collision = 0;
                member->mode_flags = (member->mode_flags | 0x41) & 0xEFFF;
                moby_sounds_stop(member, 1);
                member->mode_flags |= 2;
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L02_0034FE10 */

/* localdecomp:start func_L02_00350030 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x30];
    /* 0x44 */ u16 unk_44;
} ThrowerShownMemberClass;
__asm__(".extern D_L02_001DE99C, 16");
__asm__(".extern D_001DE9D8_sda, 4");

/*
 * Shows again the class 0x16AD and 0x19DB members of one of the two moby groups: the group at
 * pvars +0x92C when `which` is 1, otherwise the one. Restores their collision and draw flags from
 * their class.
 */
void florana_thrower_group_show(struct Moby *moby, s32 which) {
    ThrowerGroupHidePvars *pvars = moby->pvar;
    s16 *entry;
    if (which == 1) {
        if (pvars->moby_group == 0xFF) return;
        entry = moby_groups[pvars->moby_group];
        while ((pvars->moby_group & 0xFF) != 0xFF && pvars->moby_group <= moby_group_total_sda && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[pvars->moby_group])) {
            struct Moby *member = (struct Moby *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->oclass == 0x16AD || member->oclass == 0x19DB) {
                ThrowerShownMemberClass *member_class = member->pclass;
                member->mode_flags &= 0xFFBE;
                member->mode_flags |= member_class->unk_44 & 0x1000;
                member->collision = member_class->collision;
                member->mode_flags &= 0xFFFD;
            }
            entry++;
        }
    } else {
        if (pvars->moby_group2 == 0xFF) return;
        entry = moby_groups[pvars->moby_group2];
        while ((pvars->moby_group2 & 0xFF) != 0xFF && pvars->moby_group2 <= moby_group_total_sda && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[pvars->moby_group2])) {
            struct Moby *member = (struct Moby *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->oclass == 0x16AD || member->oclass == 0x19DB) {
                ThrowerShownMemberClass *member_class = member->pclass;
                member->mode_flags &= 0xFFBE;
                member->mode_flags |= member_class->unk_44 & 0x1000;
                member->collision = member_class->collision;
                member->mode_flags &= 0xFFFD;
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L02_00350030 */
