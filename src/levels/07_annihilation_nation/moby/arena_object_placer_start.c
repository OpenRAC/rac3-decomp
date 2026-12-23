#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/moby/arena_object_placer_start.h"

/* localdecomp:start func_L07_003B90F0 */
void moby_set_state(void *, s32, s32);
void moby_sounds_stop(void *, s32);

/* Update of a simple prop: state 0 sets up its visibility and collision and enters state 1;
   state 2 stops its sounds, hides it and removes its collision. */
void hideable_prop_update(u8 *moby) {
    u8 *moby_class;
    s32 mode_flags;

    switch (*(u8 *)(moby + 0x20)) {
    case 0:
        *(u8 *)(moby + 0x30) = 0xFF;
        mode_flags = *(u16 *)(moby + 0x34);
        moby_class = *(u8 **)(moby + 0x24);
        mode_flags = mode_flags & 0xFFBE;
        *(u16 *)(moby + 0x34) = mode_flags;
        mode_flags = mode_flags | (*(u16 *)(moby_class + 0x44) & 0x1000);
        *(u16 *)(moby + 0x34) = mode_flags;
        mode_flags = mode_flags | 2;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(u16 *)(moby + 0x34) = mode_flags;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        break;
    case 2:
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        *(s32 *)(moby + 0x98) = 0;
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 2;
        break;
    }
}
/* localdecomp:end func_L07_003B90F0 */

/* localdecomp:start func_L07_003B91C8 */
/* localdecomp:start func_L07_003B91C8 */
typedef struct { u8 kind[8], extra[8]; s16 a[8], b[8], c[8], d[8]; s32 params[8]; s32 index1, index3, index2, slot; u8 *target; } ArenaPlacerVars;
extern s16 *annihilation_group_members[];

extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 annihilation_last_group_id;
extern s32 triggered_hazard_activate(u8 *, u8 *, s32, u8, s32);
extern s32 collapsing_platform_place(u8 *, u8 *, u8, s32, u8, s32);
extern s32 fire_hazard_activate(u8 *, u8 *, s16, s16, s16, s16, s32, u8, s32);

/* Starts a placer moby for a challenge: by the kind set for that challenge, moves the first free
   member of one of its three groups to the placer's position, remembers it and enters state 2. */
void arena_object_placer_start(u8 *moby, s32 challenge, s32 controller) {
    ArenaPlacerVars *vars;
    s16 *entry;
    u8 *target;
    s32 placed;
    s16 *first_entry;
    u8 *first_target;
    *(u16 *)(moby + 0x34) &= 0xFFFD;
    vars = *(ArenaPlacerVars **)(moby + 0x68);
    vars->slot = challenge;
    switch (vars->kind[challenge]) {
    case 0: break;
found1:
    vars->target = first_target;
    goto done;
found:
    vars->target = target;
    goto done;
    case 1:
        first_entry = annihilation_group_members[vars->index1];
        while ((vars->index1 & 255) != 255 &&
               vars->index1 <= annihilation_last_group_id && first_entry != 0 &&
               (first_entry[-1] >= 0 || first_entry == annihilation_group_members[vars->index1])) {
            first_target = annihilation_moby_base + ((*first_entry & 0x7FFF) << 8);
            if (first_target == 0) break;
            placed = triggered_hazard_activate(first_target, moby + 0x10, controller, moby[0x21], vars->params[challenge]);
            if (placed) {
                goto found1;
            }
            first_entry++;
        }
        break;
    case 2:
        entry = annihilation_group_members[vars->index2];
        while ((vars->index2 & 255) != 255 &&
               vars->index2 <= annihilation_last_group_id && entry != 0 &&
               (entry[-1] >= 0 || entry == annihilation_group_members[vars->index2])) {
            target = annihilation_moby_base + ((*entry & 0x7FFF) << 8);
            if (target == 0) break;
            placed = collapsing_platform_place(target, moby + 0x10, vars->extra[challenge], controller, moby[0x21], vars->params[challenge]);
            if (placed) {
                goto found;
            }
            entry++;
        }
        break;
    case 3:
        entry = annihilation_group_members[vars->index3];
        while ((vars->index3 & 255) != 255 &&
               vars->index3 <= annihilation_last_group_id && entry != 0 &&
               (entry[-1] >= 0 || entry == annihilation_group_members[vars->index3])) {
            target = annihilation_moby_base + ((*entry & 0x7FFF) << 8);
            if (target == 0) break;
            placed = fire_hazard_activate(target, moby + 0x10, vars->d[challenge], vars->a[challenge], vars->b[challenge], vars->c[challenge], controller, moby[0x21], vars->params[challenge]);
            if (placed) {
                goto found;
            }
            entry++;
        }
        break;
    }
done:
    moby_set_state(moby, 2, -1);
}
/* localdecomp:end func_L07_003B91C8 */
/* localdecomp:end func_L07_003B91C8 */

/* localdecomp:start func_L07_003B94E0 */
void triggered_hazard_deactivate(s32);
void collapsing_platform_return(s32);
void fire_hazard_deactivate(s32);
void moby_set_state(void *, s32, s32);

/* Resets a placer moby: returns the object it moved for the current challenge to where it was
   and goes back to state 0. */
void arena_object_placer_reset(void *moby) {
    void *vars;
    u8 kind;

    *(u16 *)((u8 *)moby + 0x34) = (u16)(*(u16 *)((u8 *)moby + 0x34) & 0xFFFD);
    vars = *(void **)((u8 *)moby + 0x68);
    kind = *(u8 *)((u8 *)vars + *(s32 *)((u8 *)vars + 0x7C));
    switch (kind) {
    case 1:
        triggered_hazard_deactivate(*(s32 *)((u8 *)vars + 0x80));
        break;
    case 2:
        collapsing_platform_return(*(s32 *)((u8 *)vars + 0x80));
        break;
    case 3:
        fire_hazard_deactivate(*(s32 *)((u8 *)vars + 0x80));
        break;
    case 0:
    default:
        break;
    }
    *(s32 *)((u8 *)vars + 0x7C) = 0;
    moby_set_state(moby, 0, -1);
}
/* localdecomp:end func_L07_003B94E0 */

/* localdecomp:start func_L07_003B9590 */
typedef int Q_003B9590 __attribute__((mode(TI)));
typedef struct {
    s32 w0;
    u8 p4[0x2C];
    s32 on[4];
    s32 handle[4];
    u8 p50[0x10];
    s32 w60;
} CameraVolumeTriggerVars;

extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 camera_volume_add(s32, s32);
void camera_volume_remove(s32, s32);
void camera_volume_trigger_reset(void *);
void camera_volume_trigger_apply_settings(u8 *, s32);

/* Update of a camera volume trigger: adds a camera volume while the hero is inside its cuboid
   (and, if a group is set, while that group has mobys left), and removes it otherwise. */
void camera_volume_trigger_update(u8 *moby) {
    Q_003B9590 ratchet_position;
    CameraVolumeTriggerVars *vars;
    s32 i;
    s32 volume;

    ratchet_position = *(Q_003B9590 *)hero_position;
    vars = *(CameraVolumeTriggerVars **)(moby + 0x68);
    i = 0;
    switch (moby[0x20]) {
    case 0:
        camera_volume_trigger_reset(moby);
        break;
    case 1:
        break;
    case 2:
        if (point_in_cuboid(&ratchet_position, vars->w0, 0) && vars->on[i] == 0
            && (vars->w60 == -1 || moby_group_count(vars->w60, -1, 0))) {
            volume = camera_volume_add(0, 5);
            vars->on[i] = 1;
            vars->handle[i] = volume;
            camera_volume_trigger_apply_settings(moby, i);
        } else if (vars->on[i] != 0) {
            if (!point_in_cuboid(&ratchet_position, vars->w0, 0)
                || (vars->w60 != -1 && !moby_group_count(vars->w60, -1, 0))) {
                camera_volume_remove(0, vars->handle[i]);
                vars->on[i] = 0;
            }
        }
        break;
    }
}
/* localdecomp:end func_L07_003B9590 */

/* localdecomp:start func_L07_003B96F8 */
typedef int Q_003B96F8 __attribute__((mode(TI)));
typedef struct { u8 pad[0x40]; u8 *targets[1]; } CameraVolumeSettings;
/* Copies the trigger's settings over the camera volume it added; a field holding -1 (or 0 for
   the four bytes) leaves the volume's own value. */
void camera_volume_trigger_apply_settings(u8 *moby, s32 index) {
    CameraVolumeSettings *vars = *(CameraVolumeSettings **)(moby + 0x68);
    if (*(f32 *)((u8 *)vars + 4) != -1.0f)
        *(f32 *)(vars->targets[index] + 0) = *(f32 *)((u8 *)vars + 4);
    if (*(f32 *)((u8 *)vars + 8) != -1.0f)
        *(f32 *)(vars->targets[index] + 4) = *(f32 *)((u8 *)vars + 8);
    if (*(f32 *)((u8 *)vars + 12) != -1.0f)
        *(f32 *)(vars->targets[index] + 8) = *(f32 *)((u8 *)vars + 12);
    if (*(f32 *)((u8 *)vars + 16) != -1.0f)
        *(f32 *)(vars->targets[index] + 12) = *(f32 *)((u8 *)vars + 16);
    if (*(f32 *)((u8 *)vars + 20) != -1.0f)
        *(f32 *)(vars->targets[index] + 16) = *(f32 *)((u8 *)vars + 20);
    if (*(f32 *)((u8 *)vars + 24) != -1.0f)
        *(f32 *)(vars->targets[index] + 20) = *(f32 *)((u8 *)vars + 24);
    if (*(s16 *)((u8 *)vars+0x1C) != -1)
        *(u8 *)(vars->targets[index]+0x18) = *(s16 *)((u8 *)vars+0x1C);
    if (*(s16 *)((u8 *)vars+0x1E) != -1)
        *(u16 *)(vars->targets[index]+0x1A) = *(s16 *)((u8 *)vars+0x1E);
    if (((u8 *)vars)[32] != 0)
        (vars->targets[index])[28] = ((u8 *)vars)[32];
    if (((u8 *)vars)[33] != 0)
        (vars->targets[index])[29] = ((u8 *)vars)[33];
    if (((u8 *)vars)[34] != 0)
        (vars->targets[index])[30] = ((u8 *)vars)[34];
    if (((u8 *)vars)[35] != 0)
        (vars->targets[index])[31] = ((u8 *)vars)[35];
    if (*(s16 *)((u8 *)vars+36) != -1)
        *(u16 *)(vars->targets[index]+48) = *(s16 *)((u8 *)vars+36);
    if (*(s16 *)((u8 *)vars+38) != -1)
        *(u16 *)(vars->targets[index]+50) = *(s16 *)((u8 *)vars+38);
    if (*(f32 *)((u8 *)vars+0x50) != -1.0f)
        *(Q_003B96F8 *)(vars->targets[index]+0x20) = *(Q_003B96F8 *)((u8 *)vars+0x50);
}
/* localdecomp:end func_L07_003B96F8 */

/* localdecomp:start func_L07_003B98E0 */
void camera_volume_remove(s32, s32);
void moby_set_state(void *, s32, s32);

/* Removes the trigger's camera volume if it has one, sets mode bit 2 and returns to state 1. */
void camera_volume_trigger_reset(void *moby) {
    void *vars;

    vars = *(void **)((u8 *)moby + 0x68);
    if ((*(s32 *)((u8 *)vars + 0x30)) != 0) {
        camera_volume_remove(0, (*(s32 *)((u8 *)vars + 0x40)));
        *(s32 *)((u8 *)vars + 0x30) = 0;
    }
    *(u16 *)((u8 *)moby + 0x34) = (u16) ((*(u16 *)((u8 *)moby + 0x34)) | 2);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003B98E0 */

/* localdecomp:start func_L07_003B9948 */
extern void moby_set_state(void *, int, int);

/* Turns the trigger on (state 2) if it is flagged for this challenge. */
void camera_volume_trigger_start(char *moby, unsigned char challenge)
{
    if (*(unsigned char *)(*(char **)(moby + 0x68) + challenge + 0x64) != 0) {
        *(unsigned short *)(moby + 0x34) &= 0xFFFD;
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L07_003B9948 */
