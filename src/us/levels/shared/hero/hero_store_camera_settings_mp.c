#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/globals_network.h"

/* localdecomp:start func_L39_0065F0B0 */

extern s32 net_camera_invert_y_us[];
extern s32 net_camera_invert_x_us[];
extern s32 net_camera_speeds_us[];
extern struct MpNetworkState mp_network_state_us;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4C];
    /* 0x4C */ s32 cutoff;
} HeroStoreCameraSettingsMpChild;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 *child;
} HeroStoreCameraSettingsObjectUnk2558;



/*
 * Copies three sets of 3 values for the selected index from the `net_camera_invert_y_us`, 5AB0 and
 * 5B10 tables into the child object.., and raises the child's value to the cutoff when it is more
 * than 0x4B0 below it.
 */
void hero_store_camera_settings_mp_us(struct HeroStoreCameraSettingsObject *object) {
    s32 selection = object->player_index;
    s32 *first = &net_camera_invert_y_us[selection];
    s32 *second = &net_camera_invert_x_us[selection];
    s32 *third = &net_camera_speeds_us[selection];
    u8 *child = ((HeroStoreCameraSettingsObjectUnk2558 *)object->net_data)->child;
    u8 *destination = child + 0x70;
    s32 index;
    s32 cutoff;
    for (index = 0; index < 3; index++) {
        *(s32 *)(destination - 0x18) = first[0];
        ((s32 *)destination)[-3] = second[0];
        *(s32 *)destination = third[0];
        first += 8;
        second += 8;
        third += 8;
        destination += 4;
    }
    cutoff = mp_network_state_us.time;
    if (((HeroStoreCameraSettingsMpChild *)child)->cutoff < cutoff - 0x4B0) {
        ((HeroStoreCameraSettingsMpChild *)child)->cutoff = cutoff;
    }
}
/* localdecomp:end func_L39_0065F0B0 */
