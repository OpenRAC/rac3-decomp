#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_0035C9C8 */
extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 camera_volume_add(s32, s32);
extern void camera_volume_remove(s32, s32);
extern void camera_volume_fill(u8 *);
extern void moby_set_state(u8 *, s32, s32);

/* Update for a camera-volume trigger: while the hero is inside the cuboid named in its pvars it
   adds a camera volume and fills it, and removes the volume once the hero leaves. */
void camera_volume_trigger_update_thran(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);

    switch (obj[0x20]) {
    case 0:
        *(s32 *)(pvars + 0x28) = 0;
        obj[0x31] = 0;
        *(s32 *)(obj + 0x98) = 0;
        obj[0x30] = 0xFF;
        *(u16 *)(obj + 0x34) |= 1;
        moby_set_state(obj, 1, -1);
        break;
    case 1:
        if (point_in_cuboid(hero_position, *(s32 *)pvars, 0) != 0) {
            if (*(s32 *)(pvars + 0x28) == 0) {
                s32 volume = camera_volume_add(0, 5);

                *(s32 *)(pvars + 0x28) = 1;
                *(s32 *)(pvars + 0x2C) = volume;
                camera_volume_fill(obj);
                break;
            }
        } else if (*(s32 *)(pvars + 0x28) == 0) {
            break;
        }
        if (point_in_cuboid(hero_position, *(s32 *)pvars, 0) == 0) {
            camera_volume_remove(0, *(s32 *)(pvars + 0x2C));
            *(s32 *)(pvars + 0x28) = 0;
        }
        break;
    }
}
/* localdecomp:end func_L19_0035C9C8 */
