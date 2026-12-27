#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_07.h"
#include "names/levels/shared.h"
#include "names/variants/levels/07_annihilation_nation/moby/arena_object_placer_start.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/annihilation_nation_records.h"

/* localdecomp:start func_L07_003B90F0 */
void moby_set_state(void *, s32, s32);
void moby_sounds_stop(void *, s32);

/* Update of a simple prop: state 0 sets up its visibility and collision and enters state 1;
   state 2 stops its sounds, hides it and removes its collision. */
void hideable_prop_update(struct Moby *moby) {
    struct MobyClass *moby_class;
    s32 mode_flags;

    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        mode_flags = moby->mode_flags;
        moby_class = moby->pclass;
        mode_flags = mode_flags & 0xFFBE;
        moby->mode_flags = mode_flags;
        mode_flags = mode_flags | (moby_class->mode_flags & 0x1000);
        moby->mode_flags = mode_flags;
        mode_flags = mode_flags | 2;
        moby->collision = moby_class->collision;
        moby->collision = moby_class->collision;
        moby->mode_flags = mode_flags;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        break;
    case 2:
        moby->collision = 0;
        moby->mode_flags = (moby->mode_flags | 0x41) & 0xEFFF;
        moby_sounds_stop(moby, 1);
        moby->collision = 0;
        moby->mode_flags = moby->mode_flags | 2;
        break;
    }
}
/* localdecomp:end func_L07_003B90F0 */

/* localdecomp:start func_L07_003B91C8 */
/* localdecomp:start func_L07_003B91C8 */
typedef struct {
    /* 0x00 */ u8 kind[8];
    /* 0x08 */ u8 extra[8];
    /* 0x10 */ s16 a[8];
    /* 0x20 */ s16 b[8];
    /* 0x30 */ s16 c[8];
    /* 0x40 */ s16 d[8];
    /* 0x50 */ s32 params[8];
    /* 0x70 */ s32 index1;
    /* 0x74 */ s32 index3;
    /* 0x78 */ s32 index2;
    /* 0x7C */ s32 slot;
    /* 0x80 */ u8 *target;
} ArenaPlacerVars;
extern s16 *annihilation_group_members[];

extern u8 *annihilation_moby_base;
__asm__(".extern D_L07_001DF41C, 16");
extern s32 annihilation_last_group_id;
extern s32 triggered_hazard_activate(u8 *, u8 *, s32, u8, s32);
extern s32 collapsing_platform_place(u8 *, u8 *, u8, s32, u8, s32);
extern s32 fire_hazard_activate(u8 *, u8 *, s16, s16, s16, s16, s32, u8, s32);

/* Starts a placer moby for a challenge: by the kind set for that challenge, moves the first free
   member of one of its three groups to the placer's position, remembers it and enters state 2. */
void arena_object_placer_start(struct Moby *moby, s32 challenge, s32 controller) {
    ArenaPlacerVars *vars;
    s16 *entry;
    u8 *target;
    s32 placed;
    s16 *first_entry;
    u8 *first_target;
    moby->mode_flags &= 0xFFFD;
    vars = moby->pvar;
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
            placed = triggered_hazard_activate(first_target, &moby->position, controller, moby->group, vars->params[challenge]);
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
            placed = collapsing_platform_place(target, &moby->position, vars->extra[challenge], controller, moby->group, vars->params[challenge]);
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
            placed = fire_hazard_activate(target, &moby->position, vars->d[challenge], vars->a[challenge], vars->b[challenge], vars->c[challenge], controller, moby->group, vars->params[challenge]);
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
void arena_object_placer_reset(struct Moby *moby) {
    struct ArenaL07Vars *vars;
    u8 kind;

    moby->mode_flags = (u16)(moby->mode_flags & 0xFFFD);
    vars = moby->pvar;
    kind = *(u8 *)((u8 *)vars + vars->slot);
    switch (kind) {
    case 1:
        triggered_hazard_deactivate(vars->target);
        break;
    case 2:
        collapsing_platform_return(vars->target);
        break;
    case 3:
        fire_hazard_deactivate(vars->target);
        break;
    case 0:
    default:
        break;
    }
    vars->slot = 0;
    moby_set_state(moby, 0, -1);
}
/* localdecomp:end func_L07_003B94E0 */

/* localdecomp:start func_L07_003B9590 */
typedef struct {
    s32 cuboid_index;
    u8 unk_04[0x2C];
    s32 on[4];
    s32 handle[4];
    u8 unk_50[0x10];
    s32 moby_group;
} CameraVolumeTriggerVars;

extern u8 hero_position[];
extern s32 point_in_cuboid(void *, s32, s32);
extern s32 moby_group_count(s32, s32, s32);
extern s32 camera_volume_add(s32, s32);
void camera_volume_remove(s32, s32);
void camera_volume_trigger_reset(struct Moby *);
void camera_volume_trigger_apply_settings(struct Moby *, s32);

/* Update of a camera volume trigger: adds a camera volume while the hero is inside its cuboid
   (and, if a group is set, while that group has mobys left), and removes it otherwise. */
void camera_volume_trigger_update(struct Moby *moby) {
    vu0_q ratchet_position;
    CameraVolumeTriggerVars *vars;
    s32 i;
    s32 volume;

    ratchet_position = *(vu0_q *)hero_position;
    vars = moby->pvar;
    i = 0;
    switch (moby->state) {
    case 0:
        camera_volume_trigger_reset(moby);
        break;
    case 1:
        break;
    case 2:
        if (point_in_cuboid(&ratchet_position, vars->cuboid_index, 0) && vars->on[i] == 0
            && (vars->moby_group == -1 || moby_group_count(vars->moby_group, -1, 0))) {
            volume = camera_volume_add(0, 5);
            vars->on[i] = 1;
            vars->handle[i] = volume;
            camera_volume_trigger_apply_settings(moby, i);
        } else if (vars->on[i] != 0) {
            if (!point_in_cuboid(&ratchet_position, vars->cuboid_index, 0)
                || (vars->moby_group != -1 && !moby_group_count(vars->moby_group, -1, 0))) {
                camera_volume_remove(0, vars->handle[i]);
                vars->on[i] = 0;
            }
        }
        break;
    }
}
/* localdecomp:end func_L07_003B9590 */

/* localdecomp:start func_L07_003B96F8 */
typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ f32 unk_04;
    /* 0x08 */ f32 unk_08;
    /* 0x0C */ f32 unk_0C;
    /* 0x10 */ f32 unk_10;
    /* 0x14 */ f32 unk_14;
    /* 0x18 */ f32 unk_18;
    /* 0x1C */ s16 unk_1C;
    /* 0x1E */ s16 unk_1E;
    /* 0x20 */ u8 unk_20;
    /* 0x21 */ u8 unk_21;
    /* 0x22 */ u8 unk_22;
    /* 0x23 */ u8 unk_23;
    /* 0x24 */ s16 unk_24;
    /* 0x26 */ s16 unk_26;
    /* 0x28 */ u8 pad_28[0x18];
    /* 0x40 */ u8 *targets[1];
} CameraVolumeSettings;

typedef struct {
    /* 0x00 */ u8 pad_00[0x20];
    /* 0x20 */ vu0_q unk_20;
} CameraVolumeSettingsTargets;

/* Copies the trigger's settings over the camera volume it added; a field holding -1 (or 0 for
   the four bytes) leaves the volume's own value. */
void camera_volume_trigger_apply_settings(struct Moby *moby, s32 index) {
    CameraVolumeSettings *vars = moby->pvar;
    if (vars->unk_04 != -1.0f)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_00 = vars->unk_04;
    if (vars->unk_08 != -1.0f)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_04 = vars->unk_08;
    if (vars->unk_0C != -1.0f)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_08 = vars->unk_0C;
    if (vars->unk_10 != -1.0f)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_0C = vars->unk_10;
    if (vars->unk_14 != -1.0f)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_10 = vars->unk_14;
    if (vars->unk_18 != -1.0f)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_14 = vars->unk_18;
    if (vars->unk_1C != -1)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_18 = vars->unk_1C;
    if (vars->unk_1E != -1)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_1A = vars->unk_1E;
    if (vars->unk_20 != 0)
        (vars->targets[index])[28] = vars->unk_20;
    if (vars->unk_21 != 0)
        (vars->targets[index])[29] = vars->unk_21;
    if (vars->unk_22 != 0)
        (vars->targets[index])[30] = vars->unk_22;
    if (vars->unk_23 != 0)
        (vars->targets[index])[31] = vars->unk_23;
    if (vars->unk_24 != -1)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_30 = vars->unk_24;
    if (vars->unk_26 != -1)
        ((struct CameraVolumeTarget *)vars->targets[index])->unk_32 = vars->unk_26;
    if (*(f32 *)&vars->targets[4] != -1.0f)
        ((CameraVolumeSettingsTargets *)vars->targets[index])->unk_20 = *(vu0_q *)&vars->targets[4];
}
/* localdecomp:end func_L07_003B96F8 */

/* localdecomp:start func_L07_003B98E0 */
void camera_volume_remove(s32, s32);
void moby_set_state(void *, s32, s32);

/* Removes the trigger's camera volume if it has one, sets mode bit 2 and returns to state 1. */
void camera_volume_trigger_reset(struct Moby *moby) {
    struct CameraVolumeTriggerResetVars *vars;

    vars = moby->pvar;
    if ((vars->unk_30) != 0) {
        camera_volume_remove(0, (vars->volume));
        vars->unk_30 = 0;
    }
    moby->mode_flags = (u16) ((moby->mode_flags) | 2);
    moby_set_state(moby, 1, -1);
}
/* localdecomp:end func_L07_003B98E0 */

/* localdecomp:start func_L07_003B9948 */
extern void moby_set_state(void *, int, int);

typedef struct {
    /* 0x00 */ u8 pad_00[0x64];
    /* 0x64 */ unsigned char unk_64;
} ArenaObjectPlacerStartChallenge;


/* Turns the trigger on (state 2) if it is flagged for this challenge. */
void camera_volume_trigger_start(struct Moby *moby, unsigned char challenge)
{
    if (((ArenaObjectPlacerStartChallenge *)((s8 *)moby->pvar + challenge))->unk_64 != 0) {
        moby->mode_flags &= 0xFFFD;
        moby_set_state(moby, 2, -1);
    }
}
/* localdecomp:end func_L07_003B9948 */
