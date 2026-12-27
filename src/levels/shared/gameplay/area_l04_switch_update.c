#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "names/variants/levels/shared/gameplay/area_l04_switch_update.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L04_003C89E0 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x10];
    /* 0x10 */ s32 collision;
    /* 0x14 */ u8 unk_14[0x32];
    /* 0x46 */ u8 unk_46;
} AreaSwitchTargetClass;
typedef struct AreaSwitchAttachedPvars {
    /* 0x000 */ u8 unk_00[0x260];
    /* 0x260 */ struct Moby *unk_260;
    /* 0x264 */ u8 unk_264[0x78];
    /* 0x2DC */ struct Moby *unk_2DC;
    /* 0x2E0 */ u8 unk_2E0[0x1C];
    /* 0x2FC */ struct Moby *unk_2FC;
} AreaSwitchAttachedPvars;
typedef struct {
    /* 0x00 */ u8 unk_00[0x7C];
    /* 0x7C */ s8 unk_7C;
    /* 0x7D */ s8 unk_7D;
    /* 0x7E */ u8 unk_7E;
    /* 0x7F */ s8 unk_7F;
} AreaSwitchActions;

extern u8 *moby_array;
__asm__(".extern D_L04_001DFD9C_003C89E0, 16");
extern s32 level_current;

/*
 * Switches one moby (by index) on or off according to three signed settings: flag 0x2, visibility
 * and collision. A negative setting does the opposite of a positive one, and passing 0 for `on`
 * inverts both. On levels 4 and 0xE, the separate moby attached to some enemy classes follows
 * along.
 */
void area_switch_apply_moby(s32 moby_index, s32 settings_address, s32 on) {
    AreaSwitchActions *settings = (AreaSwitchActions *)settings_address;
    struct Moby *moby = (struct Moby *)(moby_array + (moby_index << 8));
    AreaSwitchAttachedPvars *pvars;

    if (moby == 0 || moby->state == 0xFE || moby->state == 0xFD) {
        return;
    }
    if (on != 0) {
        if (settings->unk_7C > 0) {
            moby->mode_flags &= ~2;
        } else if (settings->unk_7C < 0) {
            moby->mode_flags |= 2;
        }
        if (settings->unk_7D > 0 && (moby == 0 || moby->pclass == 0 || ((AreaSwitchTargetClass *)moby->pclass)->unk_46 != 0x12)) {
            moby->in_view = 1;
            moby->mode_flags &= ~1;
        } else if (settings->unk_7D < 0 && (moby == 0 || moby->pclass == 0 || ((AreaSwitchTargetClass *)moby->pclass)->unk_46 != 0x12)) {
            moby->in_view = 0;
            moby->mode_flags |= 1;
        }
        if (settings->unk_7F > 0 && moby->pclass != 0) {
            moby->collision = ((AreaSwitchTargetClass *)moby->pclass)->collision;
        } else if (settings->unk_7F < 0 && moby->pclass != 0) {
            moby->collision = 0;
        }
    } else {
        if (settings->unk_7C > 0 && (moby == 0 || moby->pclass == 0 || ((AreaSwitchTargetClass *)moby->pclass)->unk_46 != 0x12)) {
            moby->mode_flags |= 2;
        } else if (settings->unk_7C < 0 && (moby == 0 || moby->pclass == 0 || ((AreaSwitchTargetClass *)moby->pclass)->unk_46 != 0x12)) {
            moby->mode_flags &= ~2;
        }
        if (settings->unk_7D > 0 && (moby == 0 || moby->pclass == 0 || ((AreaSwitchTargetClass *)moby->pclass)->unk_46 != 0x12)) {
            moby->in_view = 0;
            moby->mode_flags |= 1;
        } else if (settings->unk_7D < 0 && (moby == 0 || moby->pclass == 0 || ((AreaSwitchTargetClass *)moby->pclass)->unk_46 != 0x12)) {
            moby->in_view = 1;
            moby->mode_flags &= ~1;
        }
        if (settings->unk_7F > 0) {
            moby->collision = 0;
        } else if (settings->unk_7F < 0) {
            moby->collision = ((AreaSwitchTargetClass *)moby->pclass)->collision;
        }
    }
    switch (level_current) {
    case 4:
        if (moby->oclass == 0x16E5) {
            if ((pvars = moby->pvar) != 0 && pvars->unk_2FC != 0) {
                if (moby->in_view != 0) {
                    pvars->unk_2FC->mode_flags &= ~1;
                    pvars->unk_2FC->in_view = 1;
                } else {
                    pvars->unk_2FC->mode_flags |= 1;
                    pvars->unk_2FC->in_view = 0;
                }
                if (moby->collision == 0) {
                    pvars->unk_2FC->collision = 0;
                } else {
                    pvars->unk_2FC->collision = ((AreaSwitchTargetClass *)pvars->unk_2FC->pclass)->collision;
                }
            }
        }
        break;
    case 0xE:
        if (moby->oclass == 0x1612) {
            if ((pvars = moby->pvar) != 0 && pvars->unk_2DC != 0) {
                if (moby->in_view != 0) {
                    pvars->unk_2DC->mode_flags &= ~1;
                    pvars->unk_2DC->in_view = 1;
                } else {
                    pvars->unk_2DC->mode_flags |= 1;
                    pvars->unk_2DC->in_view = 0;
                }
                if (moby->collision == 0) {
                    pvars->unk_2DC->collision = 0;
                } else {
                    pvars->unk_2DC->collision = ((AreaSwitchTargetClass *)pvars->unk_2DC->pclass)->collision;
                }
            }
        } else if (moby->oclass == 0x1699) {
            if ((pvars = moby->pvar) != 0 && pvars->unk_260 != 0) {
                if (moby->in_view != 0) {
                    pvars->unk_260->mode_flags &= ~1;
                    pvars->unk_260->in_view = 1;
                } else {
                    pvars->unk_260->mode_flags |= 1;
                    pvars->unk_260->in_view = 0;
                }
                if (moby->collision == 0) {
                    pvars->unk_260->collision = 0;
                } else {
                    pvars->unk_260->collision = ((AreaSwitchTargetClass *)pvars->unk_260->pclass)->collision;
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
extern vu0_q camera_position;
extern vu0_q hero_position;
extern void area_switch_apply_group(s32, s32, s32, s32);

/* Update for an area switch: turns on while the tested point (hero position, or a second point
   when +0x7E is set) is inside any of four shape groups, or as forced by the substate, and on a
   change applies that to up to 13 moby groups and 14 mobys. */
void area_l04_switch_update(struct Moby *moby) {
    struct AreaSwitchVars *pvars;
    vu0_q point;
    s32 inside;
    s32 i;
    s32 j;
    s32 k;
    s32 *moby_index;

    pvars = moby->pvar;
    moby->update_dist = 0xFF;
    inside = 0;
    if (pvars->unk_7E != 0) {
        point = camera_position;
    } else {
        point = hero_position;
    }
    if (moby->behavior == 0) {
        for (i = 0; i < 4; i++) {
            if (((s32 *)pvars)[i] == -1) continue;
            if (point_in_shape_group(&point, ((s32 *)pvars)[i]) != 0) {
                break;
            }
        }
        if (i < 4) goto found;
    } else {
        if (moby->behavior == 1) {
found:
            inside = 1;
        } else {
            inside = 0;
        }
    }
    if (inside != 0) {
        if (moby->class_byte == 0) goto set;
    } else {
        if (moby->class_byte != 0) goto set;
    }
    if (moby->state != 0) return;
set:
    if (inside != 0) moby->class_byte = 1; else moby->class_byte = 0;
    moby->state = moby->class_byte + 1;
    for (j = 0; j < 13; j++) {
        if (((s32 *)&pvars->unk_00[16])[j] != -1) area_switch_apply_group((s32)moby, (s32)pvars, ((s32 *)&pvars->unk_00[16])[j], inside);
    }
    moby_index = (s32 *)&pvars->unk_00[68];
    for (k = 0; k < 14; k++, moby_index++) {
        if (*moby_index != -1) area_switch_apply_moby(*moby_index, (s32)pvars, inside);
    }
}
/* localdecomp:end func_L04_003C8E10 */
