#include "common.h"
#include "names/levels/level_02.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l02_001de99c.h"
#include "names/levels/single/d_l02_001de9d8.h"
#include "names/levels/single/d_l02_0021b460.h"
#include "names/variants/levels/02_florana/gameplay/florana_thrower_group_show.h"

/* localdecomp:start func_L02_0034FE10 */
typedef struct { u8 p0[0x34]; u16 h34; u8 p36[0x62]; s32 f98; u8 p9C[0xE]; s16 hAA; } ThrowerHiddenMember;
typedef struct { u8 p0[0x92C]; s32 f92C; s32 f930; } ThrowerGroupHidePvars;
typedef struct { u8 p0[0x68]; ThrowerGroupHidePvars *f68; } ThrowerGroupHideMoby;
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
void florana_thrower_groups_hide(ThrowerGroupHideMoby *moby) {
    ThrowerGroupHidePvars *pvars = moby->f68;
    s16 *entry;
    if (pvars->f92C == 0xFF) return;
    {
        entry = moby_groups[pvars->f92C];
        while ((pvars->f92C & 0xFF) != 0xFF && pvars->f92C <= moby_group_total_sda && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[pvars->f92C])) {
            ThrowerHiddenMember *member = (ThrowerHiddenMember *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) break;
            if (member->hAA == 0x16AD || member->hAA == 0x19DB) {
                member->f98 = 0;
                member->h34 = (member->h34 | 0x41) & 0xEFFF;
                moby_sounds_stop(member, 1);
                member->h34 |= 2;
            }
            entry++;
        }
    }
    if (pvars->f930 != 0xFF) {
        entry = moby_groups[pvars->f930];
        while ((pvars->f930 & 0xFF) != 0xFF && pvars->f930 <= moby_group_total && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[pvars->f930])) {
            ThrowerHiddenMember *member = (ThrowerHiddenMember *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->hAA == 0x16AD || member->hAA == 0x19DB) {
                member->f98 = 0;
                member->h34 = (member->h34 | 0x41) & 0xEFFF;
                moby_sounds_stop(member, 1);
                member->h34 |= 2;
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L02_0034FE10 */

/* localdecomp:start func_L02_00350030 */
typedef struct { u8 p0[0x10]; s32 f10; u8 p14[0x30]; u16 h44; } ThrowerShownMemberClass;
typedef struct { u8 p0[0x24]; ThrowerShownMemberClass *f24; u8 p28[0xC]; u16 h34; u8 p36[0x62]; s32 f98; u8 p9C[0xE]; s16 hAA; } ThrowerShownMember;
typedef struct { u8 p0[0x92C]; s32 f92C; s32 f930; } ThrowerGroupShowPvars;
typedef struct { u8 p0[0x68]; ThrowerGroupShowPvars *f68; } ThrowerGroupShowMoby;
extern s16 *moby_groups[];
extern u8 *moby_array;
__asm__(".extern D_L02_001DE99C, 16");
extern s32 moby_group_total_sda;
__asm__(".extern D_001DE9D8_sda, 4");

/* Shows again the class 0x16AD and 0x19DB members of one of the two moby groups: the group at
   pvars +0x92C when `which` is 1, otherwise the one at +0x930. Restores their collision and draw
   flags from their class. */
void florana_thrower_group_show(ThrowerGroupShowMoby *moby, s32 which) {
    ThrowerGroupShowPvars *pvars = moby->f68;
    s16 *entry;
    if (which == 1) {
        if (pvars->f92C == 0xFF) return;
        entry = moby_groups[pvars->f92C];
        while ((pvars->f92C & 0xFF) != 0xFF && pvars->f92C <= moby_group_total_sda && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[pvars->f92C])) {
            ThrowerShownMember *member = (ThrowerShownMember *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->hAA == 0x16AD || member->hAA == 0x19DB) {
                ThrowerShownMemberClass *member_class = member->f24;
                member->h34 &= 0xFFBE;
                member->h34 |= member_class->h44 & 0x1000;
                member->f98 = member_class->f10;
                member->h34 &= 0xFFFD;
            }
            entry++;
        }
    } else {
        if (pvars->f930 == 0xFF) return;
        entry = moby_groups[pvars->f930];
        while ((pvars->f930 & 0xFF) != 0xFF && pvars->f930 <= moby_group_total_sda && entry != 0 && (entry[-1] >= 0 || entry == moby_groups[pvars->f930])) {
            ThrowerShownMember *member = (ThrowerShownMember *)(moby_array + ((*(u16 *)entry & 0x7FFF) << 8));
            if (member == 0) return;
            if (member->hAA == 0x16AD || member->hAA == 0x19DB) {
                ThrowerShownMemberClass *member_class = member->f24;
                member->h34 &= 0xFFBE;
                member->h34 |= member_class->h44 & 0x1000;
                member->f98 = member_class->f10;
                member->h34 &= 0xFFFD;
            }
            entry++;
        }
    }
}
/* localdecomp:end func_L02_00350030 */
