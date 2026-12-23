#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L35_003A5FD8 */
extern u8 hero_position[];
extern s32 point_in_shape_group(void *, s32);

/* Looks up which of the moby's four trigger areas contain the hero. Returns 1 if any does,
   giving their average rise speed and the lag margin and flag of the last one; any output may be
   null. */
s32 vidcomic_hazard_area_settings(u8 *moby, f32 *speed_out, f32 *margin_out, s32 *flag_out) {
    u8 *pvars;
    u8 *slot;
    s32 count = 0;
    s32 found = 0;
    s32 area;

    pvars = *(u8 **)(moby + 0x68);
    if (speed_out != 0) {
        *(s32 *)speed_out = 0;
    }
    slot = pvars;
    do {
        area = *(s32 *)slot;
        if (area != -1 && point_in_shape_group(hero_position, area) != 0) {
            found = 1;
            count++;
            if (speed_out != 0) {
                *speed_out = *(f32 *)(slot + 0x10);
            }
            if (margin_out != 0) {
                *margin_out = *(f32 *)(slot + 0x20);
            }
            if (flag_out != 0) {
                *flag_out = *(s32 *)(slot + 0x30);
            }
        }
        slot += 4;
    } while ((s32)slot < (s32)(pvars + 0x10));
    if (found != 0 && speed_out != 0) {
        *speed_out = *speed_out / (f32)count;
    }
    return found;
}
/* localdecomp:end func_L35_003A5FD8 */

/* localdecomp:start func_L35_003A60F0 */
extern u8 hero[];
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
    u8 *ratchet = hero;
    return *(s32 *)(ratchet + 0x25C4);
}

/* Rising state of the hazard: eases the rise speed toward the area's value, raises the surface,
   keeps it from lagging too far behind the camera (probably) and caps it at the maximum. Goes
   back to waiting if the hero leaves or the trigger is off. */
void vidcomic_hazard_rise(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    f32 target_speed;
    f32 margin;
    s32 flag;
    f32 speed;
    f32 min_height;
    f32 height;
    s32 ratchet_state;

    moby_state_entered(moby);
    if (vidcomic_hazard_area_settings(moby, &target_speed, &margin, &flag) != 0 && moby_is_triggered(moby) != 0) {
        approach_float(pvars + 0x58, target_speed, vidcomic_hazard_rise_speed_ease);
        speed = *(f32 *)(pvars + 0x58);
        height = *(f32 *)(pvars + 0x48) + speed;
        D_L35_001DD920 = speed + 2.0f;
        *(f32 *)(pvars + 0x48) = height;
        if ((*(u8 *)&flag ^ 1) & 1 || (ratchet_state = heroState_003A60F0(), ratchet_state != 0xA2 && ratchet_state != 0xA7 && ratchet_state != 0x9C)) {
            min_height = vidcomic_camera_position_l35[2] - margin;
            if (height < min_height) {
                *(f32 *)(pvars + 0x48) = min_height;
            }
        }
        if (*(f32 *)(pvars + 0x48) > *(f32 *)(pvars + 0x50)) {
            *(f32 *)(pvars + 0x48) = *(f32 *)(pvars + 0x50);
        }
    } else {
        moby_set_state(moby, 1, -1);
    }
    ratchet_state = heroState_003A60F0();
    if (ratchet_state != 0x74 && ratchet_state != 0x9F && ratchet_state != 0xA0) {
        D_L35_001E1E3C = *(f32 *)(pvars + 0x48) + D_L35_001DEAA0;
    }
}
/* localdecomp:end func_L35_003A60F0 */

/* localdecomp:start func_L35_003A6240 */
extern s32 vidcomic_hazard_area_settings(u8 *, f32 *, f32 *, s32 *);
extern s32 moby_is_triggered(void *);
extern void moby_set_state(void *, s32, s32);
__asm__(".extern D_L35_001DEAA0, 4");
extern f32 D_L35_001DEAA0;
__asm__(".extern D_L35_001E1E3C, 16");
extern f32 D_L35_001E1E3C;

/* Waiting state of the hazard: starts rising once the hero is in one of its areas and the moby
   has been triggered. */
void vidcomic_hazard_wait(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 height;

    if (vidcomic_hazard_area_settings(moby, 0, 0, 0) != 0) {
        if (moby_is_triggered(moby) != 0) {
            moby_set_state(moby, 2, -1);
        }
    }
    height = *(f32 *)(pvars + 0x48);
    D_L35_001E1E3C = height + D_L35_001DEAA0;
}
/* localdecomp:end func_L35_003A6240 */
