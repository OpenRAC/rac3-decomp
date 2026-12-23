#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "names/variants/levels/shared/gameplay/area_l04_switch_update.h"

/* localdecomp:start func_L04_003C89E0 */
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x32]; u8 b46; } AreaSwitchTargetClass;
typedef struct AreaSwitchTargetMoby {
    u8 p0[0x20]; u8 b20; u8 p21[3]; AreaSwitchTargetClass *w24; u8 p28[9]; u8 b31; u8 p32[2]; u16 h34;
    u8 p36[0x32]; struct AreaSwitchAttachedPvars *w68; u8 p6C[0x2C]; s32 w98; u8 p9C[0xE]; s16 hAA;
} AreaSwitchTargetMoby;
typedef struct AreaSwitchAttachedPvars {
    u8 p0[0x260]; AreaSwitchTargetMoby *w260; u8 p264[0x78]; AreaSwitchTargetMoby *w2DC; u8 p2E0[0x1C]; AreaSwitchTargetMoby *w2FC;
} AreaSwitchAttachedPvars;
typedef struct { u8 p0[0x7C]; s8 b7C; s8 b7D; u8 p7E; s8 b7F; } AreaSwitchActions;

extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C_003C89E0, 16");
extern s32 level_current;

/* Switches one moby (by index) on or off according to three signed settings at +0x7C: flag 0x2,
   visibility and collision. A negative setting does the opposite of a positive one, and passing
   0 for `on` inverts both. On levels 4 and 0xE, the separate moby attached to some enemy classes
   follows along. */
void area_switch_apply_moby(s32 moby_index, s32 settings_address, s32 on) {
    AreaSwitchActions *settings = (AreaSwitchActions *)settings_address;
    AreaSwitchTargetMoby *moby = (AreaSwitchTargetMoby *)(moby_array + (moby_index << 8));
    AreaSwitchAttachedPvars *pvars;

    if (moby == 0 || moby->b20 == 0xFE || moby->b20 == 0xFD) {
        return;
    }
    if (on != 0) {
        if (settings->b7C > 0) {
            moby->h34 &= ~2;
        } else if (settings->b7C < 0) {
            moby->h34 |= 2;
        }
        if (settings->b7D > 0 && (moby == 0 || moby->w24 == 0 || moby->w24->b46 != 0x12)) {
            moby->b31 = 1;
            moby->h34 &= ~1;
        } else if (settings->b7D < 0 && (moby == 0 || moby->w24 == 0 || moby->w24->b46 != 0x12)) {
            moby->b31 = 0;
            moby->h34 |= 1;
        }
        if (settings->b7F > 0 && moby->w24 != 0) {
            moby->w98 = moby->w24->w10;
        } else if (settings->b7F < 0 && moby->w24 != 0) {
            moby->w98 = 0;
        }
    } else {
        if (settings->b7C > 0 && (moby == 0 || moby->w24 == 0 || moby->w24->b46 != 0x12)) {
            moby->h34 |= 2;
        } else if (settings->b7C < 0 && (moby == 0 || moby->w24 == 0 || moby->w24->b46 != 0x12)) {
            moby->h34 &= ~2;
        }
        if (settings->b7D > 0 && (moby == 0 || moby->w24 == 0 || moby->w24->b46 != 0x12)) {
            moby->b31 = 0;
            moby->h34 |= 1;
        } else if (settings->b7D < 0 && (moby == 0 || moby->w24 == 0 || moby->w24->b46 != 0x12)) {
            moby->b31 = 1;
            moby->h34 &= ~1;
        }
        if (settings->b7F > 0) {
            moby->w98 = 0;
        } else if (settings->b7F < 0) {
            moby->w98 = moby->w24->w10;
        }
    }
    switch (level_current) {
    case 4:
        if (moby->hAA == 0x16E5) {
            if ((pvars = moby->w68) != 0 && pvars->w2FC != 0) {
                if (moby->b31 != 0) {
                    pvars->w2FC->h34 &= ~1;
                    pvars->w2FC->b31 = 1;
                } else {
                    pvars->w2FC->h34 |= 1;
                    pvars->w2FC->b31 = 0;
                }
                if (moby->w98 == 0) {
                    pvars->w2FC->w98 = 0;
                } else {
                    pvars->w2FC->w98 = pvars->w2FC->w24->w10;
                }
            }
        }
        break;
    case 0xE:
        if (moby->hAA == 0x1612) {
            if ((pvars = moby->w68) != 0 && pvars->w2DC != 0) {
                if (moby->b31 != 0) {
                    pvars->w2DC->h34 &= ~1;
                    pvars->w2DC->b31 = 1;
                } else {
                    pvars->w2DC->h34 |= 1;
                    pvars->w2DC->b31 = 0;
                }
                if (moby->w98 == 0) {
                    pvars->w2DC->w98 = 0;
                } else {
                    pvars->w2DC->w98 = pvars->w2DC->w24->w10;
                }
            }
        } else if (moby->hAA == 0x1699) {
            if ((pvars = moby->w68) != 0 && pvars->w260 != 0) {
                if (moby->b31 != 0) {
                    pvars->w260->h34 &= ~1;
                    pvars->w260->b31 = 1;
                } else {
                    pvars->w260->h34 |= 1;
                    pvars->w260->b31 = 0;
                }
                if (moby->w98 == 0) {
                    pvars->w260->w98 = 0;
                } else {
                    pvars->w260->w98 = pvars->w260->w24->w10;
                }
            }
        }
        break;
    }
}
/* localdecomp:end func_L04_003C89E0 */

/* localdecomp:start func_L04_003C8DA0 */
extern s16 *moby_group_table[];
extern void area_switch_apply_moby(s32, s32, s32);

/* Applies the on/off switch to every member of a moby group. */
void area_switch_apply_group(s32 a0, s32 settings, s32 group, s32 on) {
    s16 *member = moby_group_table[group];
    if (member != 0) {
        do {
            area_switch_apply_moby(*member & 0x7fff, settings, on);
        } while (*member++ >= 0);
    }
}
/* localdecomp:end func_L04_003C8DA0 */

/* localdecomp:start func_L04_003C8E10 */
extern s32 point_in_shape_group(void *, s32);
typedef int q_t __attribute__((mode(TI)));
extern q_t camera_position;
extern q_t hero_position;
extern void area_switch_apply_moby(s32, s32, s32);
extern void area_switch_apply_group(s32, s32, s32, s32);

/* Update for an area switch: turns on while the tested point (hero position, or a second point
   when +0x7E is set) is inside any of four shape groups, or as forced by the substate, and on a
   change applies that to up to 13 moby groups and 14 mobys. */
void area_l04_switch_update(u8 *moby) {
    u8 *pvars;
    q_t point;
    s32 inside;
    s32 i;
    s32 j;
    s32 k;
    s32 *moby_index;

    pvars = *(u8 **)(moby + 0x68);
    moby[0x30] = 0xFF;
    inside = 0;
    if (*(s8 *)(pvars + 0x7E) != 0) {
        point = camera_position;
    } else {
        point = hero_position;
    }
    if (moby[0x95] == 0) {
        for (i = 0; i < 4; i++) {
            if (((s32 *)pvars)[i] == -1) continue;
            if (point_in_shape_group(&point, ((s32 *)pvars)[i]) != 0) {
                break;
            }
        }
        if (i < 4) goto found;
    } else {
        if (moby[0x95] == 1) {
found:
            inside = 1;
        } else {
            inside = 0;
        }
    }
    if (inside != 0) {
        if (moby[0xBC] == 0) goto set;
    } else {
        if (moby[0xBC] != 0) goto set;
    }
    if (moby[0x20] != 0) return;
set:
    if (inside != 0) moby[0xBC] = 1; else moby[0xBC] = 0;
    moby[0x20] = moby[0xBC] + 1;
    for (j = 0; j < 13; j++) {
        if (((s32 *)(pvars + 0x10))[j] != -1) area_switch_apply_group((s32)moby, (s32)pvars, ((s32 *)(pvars + 0x10))[j], inside);
    }
    moby_index = (s32 *)(pvars + 0x44);
    for (k = 0; k < 14; k++, moby_index++) {
        if (*moby_index != -1) area_switch_apply_moby(*moby_index, (s32)pvars, inside);
    }
}
/* localdecomp:end func_L04_003C8E10 */
