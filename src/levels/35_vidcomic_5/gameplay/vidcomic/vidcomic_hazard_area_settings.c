#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/vidcomic_5_records.h"

/* localdecomp:start func_L35_003A5FD8 */
extern u8 hero_position[];
extern s32 point_in_shape_group(void *, s32);

/* Looks up which of the moby's four trigger areas contain the hero. Returns 1 if any does,
   giving their average rise speed and the lag margin and flag of the last one; any output may be
   null. */
s32 vidcomic_hazard_area_settings(struct Moby *moby, f32 *speed_out, f32 *margin_out, s32 *flag_out) {
    struct VidcomicHazardL35Vars *pvars;
    struct VidcomicHazardAreaSettingsSlot *slot;
    s32 count = 0;
    s32 found = 0;
    s32 area;

    pvars = moby->pvar;
    if (speed_out != 0) {
        *(s32 *)speed_out = 0;
    }
    slot = (struct VidcomicHazardAreaSettingsSlot *)pvars;
    do {
        area = *(s32 *)slot;
        if (area != -1 && point_in_shape_group(hero_position, area) != 0) {
            found = 1;
            count++;
            if (speed_out != 0) {
                *speed_out = slot->unk_10;
            }
            if (margin_out != 0) {
                *margin_out = slot->unk_20;
            }
            if (flag_out != 0) {
                *flag_out = slot->unk_30;
            }
        }
        slot = (struct VidcomicHazardAreaSettingsSlot *)(slot->unk_04);
    } while ((s32)slot < (s32)&pvars->unk_00[16]);
    if (found != 0 && speed_out != 0) {
        *speed_out = *speed_out / (f32)count;
    }
    return found;
}
/* localdecomp:end func_L35_003A5FD8 */

/* localdecomp:start func_L35_003A60F0 */
extern struct Hero hero;
extern s32 moby_is_triggered(void *);
extern void moby_state_entered(void *);
extern void approach_float(void *, f32, f32);
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L35_001DEAA0, 4");
extern f32 D_L35_001DEAA0;
__asm__(".extern D_L35_001E1E3C, 16");
extern f32 D_L35_001E1E3C;
extern f32 vidcomic_hazard_rise_speed_ease;
__asm__(".extern D_L35_001DD920, 16");
extern f32 D_L35_001DD920;
extern f32 vidcomic_camera_position_l35[];

static __inline__ s32 heroState_003A60F0(void) {
    struct Hero *ratchet = &hero;
    return ratchet->state;
}

/* Rising state of the hazard: eases the rise speed toward the area's value, raises the surface,
   keeps it from lagging too far behind the camera (probably) and caps it at the maximum. Goes
   back to waiting if the hero leaves or the trigger is off. */
void vidcomic_hazard_rise(struct Moby *moby) {
    struct VidcomicHazardVars *pvars = moby->pvar;
    f32 target_speed;
    f32 margin;
    s32 flag;
    f32 speed;
    f32 min_height;
    f32 height;
    s32 ratchet_state;

    moby_state_entered(moby);
    if (vidcomic_hazard_area_settings(moby, &target_speed, &margin, &flag) != 0 && moby_is_triggered(moby) != 0) {
        approach_float(&pvars->rise, target_speed, vidcomic_hazard_rise_speed_ease);
        speed = pvars->rise;
        height = pvars->height + speed;
        D_L35_001DD920 = speed + 2.0f;
        pvars->height = height;
        if ((*(u8 *)&flag ^ 1) & 1 || (ratchet_state = heroState_003A60F0(), ratchet_state != 0xA2 && ratchet_state != 0xA7 && ratchet_state != 0x9C)) {
            min_height = vidcomic_camera_position_l35[2] - margin;
            if (height < min_height) {
                pvars->height = min_height;
            }
        }
        if (pvars->height > pvars->max_height) {
            pvars->height = pvars->max_height;
        }
    } else {
        moby_set_state(moby, 1, -1);
    }
    ratchet_state = heroState_003A60F0();
    if (ratchet_state != 0x74 && ratchet_state != 0x9F && ratchet_state != 0xA0) {
        D_L35_001E1E3C = pvars->height + D_L35_001DEAA0;
    }
}
/* localdecomp:end func_L35_003A60F0 */

/* localdecomp:start func_L35_003A6240 */
extern s32 vidcomic_hazard_area_settings(struct Moby *, f32 *, f32 *, s32 *);
__asm__(".extern D_L35_001DEAA0, 4");
__asm__(".extern D_L35_001E1E3C, 16");

/* Waiting state of the hazard: starts rising once the hero is in one of its areas and the moby
   has been triggered. */
void vidcomic_hazard_wait(struct Moby *moby) {
    struct VidcomicHazardL35Vars *pvars = moby->pvar;
    f32 height;

    if (vidcomic_hazard_area_settings(moby, 0, 0, 0) != 0) {
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
    height = pvars->height;
    D_L35_001E1E3C = height + D_L35_001DEAA0;
}
/* localdecomp:end func_L35_003A6240 */
