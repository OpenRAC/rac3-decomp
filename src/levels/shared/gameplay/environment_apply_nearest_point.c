#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001e001c.h"
#include "names/levels/single/d_l01_001e0058.h"
#include "names/levels/single/d_l01_0021de20.h"
#include "names/variants/levels/shared/gameplay/environment_apply_nearest_point.h"

/* localdecomp:start func_L01_0043B260 */
#include "vu0.h"
typedef struct {
    s32 lights;
    u16 x, y, z;
    s16 hA;
    s16 hC;
    u8 bE;
    u8 bF;
    u8 light_color[3];
    u8 rgb[3];
    u8 b16;
    u8 b17, b18, b19;
    s16 fog_near;
    s16 fog_far;
    u8 pad1E[2];
} EnvSamplePoint;
extern s32 D_L01_001E00B4_0043B260;
extern EnvSamplePoint *D_L01_001E00C0_0043B260;
extern s32 game_mode_current;
typedef struct {
    u8 p0[0x40];
    u8 r, g, b;
    u8 flags;
    u8 p44[0x70];
    s32 fB4;
} EnvTintState;
extern EnvTintState sound_slots_base;
extern u8 level_fog_red;
extern u8 level_fog_green;
extern u8 level_fog_blue;
extern f32 level_fog_near_dist;
extern f32 level_fog_far_dist;
extern f32 level_fog_near_intensity;
extern f32 level_fog_far_intensity;
extern f32 lensq_cc2e8(void *);
extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
extern void music_restart_track(s32, s32, s32);
extern void fog_apply(s32);

/* Applies the nearest environment sample point within 20 units to the moby: its light color and
   lights word, and outside cutscenes the global tint and sound too; fog settings are applied
   when the point gives a near/far range. */
void environment_apply_nearest_point(u8 *moby) {
    vu0_v4 point_pos;
    vu0_v4 diff;
    s32 i;
    s32 nearest = -1;
    f32 nearest_dist_sq = 1000000.0f;
    f32 dist_sq;

    for (i = 0; i < D_L01_001E00B4_0043B260; i++) {
        point_pos.x = D_L01_001E00C0_0043B260[i].x * 0.25f;
        point_pos.y = D_L01_001E00C0_0043B260[i].y * 0.25f;
        point_pos.z = D_L01_001E00C0_0043B260[i].z * 0.25f;
        vec_sub_ab(&diff, moby + 0x10, &point_pos);
        dist_sq = lensq_cc2e8(&diff);
        if (dist_sq < nearest_dist_sq) {
            nearest_dist_sq = dist_sq;
            nearest = i;
        }
    }
    if (nearest == -1 || 400.0f < nearest_dist_sq) {
        return;
    }
    moby_pack_render_fields(moby, (D_L01_001E00C0_0043B260[nearest].light_color[2] << 16) + (D_L01_001E00C0_0043B260[nearest].light_color[1] << 8) | D_L01_001E00C0_0043B260[nearest].light_color[0], 0, 0, 0);
    *(s32 *)(moby + 0x38) = D_L01_001E00C0_0043B260[nearest].lights;
    if (game_mode_current != 2) {
        if (D_L01_001E00C0_0043B260[nearest].b16 != 0) {
            sound_slots_base.fB4 = D_L01_001E00C0_0043B260[nearest].hA;
            sound_slots_base.r = D_L01_001E00C0_0043B260[nearest].rgb[0];
            sound_slots_base.g = D_L01_001E00C0_0043B260[nearest].rgb[1];
            sound_slots_base.b = D_L01_001E00C0_0043B260[nearest].rgb[2];
            sound_slots_base.flags |= 7;
        }
    }
    if (game_mode_current != 2) {
        music_restart_track(D_L01_001E00C0_0043B260[nearest].hC, 1, 0x400);
    }
    if (D_L01_001E00C0_0043B260[nearest].fog_near < D_L01_001E00C0_0043B260[nearest].fog_far) {
        level_fog_red = D_L01_001E00C0_0043B260[nearest].b17;
        level_fog_green = D_L01_001E00C0_0043B260[nearest].b18;
        level_fog_blue = D_L01_001E00C0_0043B260[nearest].b19;
        level_fog_near_dist = D_L01_001E00C0_0043B260[nearest].fog_near * 1024.0f;
        level_fog_far_dist = D_L01_001E00C0_0043B260[nearest].fog_far * 1024.0f;
        level_fog_near_intensity = D_L01_001E00C0_0043B260[nearest].bE;
        level_fog_far_intensity = D_L01_001E00C0_0043B260[nearest].bF;
        fog_apply(0);
    }
}
/* localdecomp:end func_L01_0043B260 */

/* localdecomp:start func_L01_0043B510 */
extern u8 progress_flags[];
extern s32 level_current;

/* Sets the current level's progress flag `flag` (bit 0x80 of its byte); 0xFF is ignored. */
void progress_flag_set(s32 flag) {
    u8 *entry;

    if (flag != 0xFF) {
        entry = flag + (level_current * 0x10) + progress_flags;
        *entry |= 0x80;
    }
}
/* localdecomp:end func_L01_0043B510 */

/* localdecomp:start func_L01_0043B548 */
extern s32 class_vtable_get(s32 a0, s32 a1);
/* Looks up entry `n` of kind 0 for moby class `class_id` through `class_vtable_get`. */
void class_vtable_get_kind0(void *class_id, s32 n) {
    ((void (*)(void *, s32, s32))class_vtable_get)(class_id, 0, n);
}
/* localdecomp:end func_L01_0043B548 */

/* localdecomp:start func_L01_0043B568 */
typedef s32 (*Fn438488)(s32, s32, void *);
extern u8 *class_interface_get(s32);

/* Calls the lookup function in the class's interface record with the class id and `kind`;
   returns 0 if the class has no record or no function. */
s32 class_vtable_get(s32 class_id, s32 kind) {
    s32 scratch[4];
    u8 *record;
    record = class_interface_get(class_id);
    if (record == 0) {
        return 0;
    }
    if (*(Fn438488 *)(record + 24) == 0) {
        return 0;
    }
    return (*(Fn438488 *)(record + 24))(class_id, kind, scratch);
}
/* localdecomp:end func_L01_0043B568 */

/* localdecomp:start func_L01_0043B5C8 */
extern s32 moby_group_pool_start;
extern s32 moby_group_total;
extern s32 moby_groups[];
extern s32 moby_group_pool_cursor;
/* Empties every moby group slot in the pooled range and restarts the pool cursor. */
void moby_groups_reset(void) {
    s32 i;
    for (i = moby_group_pool_start; i < moby_group_total; i++) {
        moby_groups[i] = 0;
    }
    moby_group_pool_cursor = 0;
}
/* localdecomp:end func_L01_0043B5C8 */

/* localdecomp:start func_L01_0043B618 */
extern s32 moby_group_pool_start;
extern s32 moby_groups[];
extern s32 moby_group_pool_cursor;
typedef struct { s16 v[24]; } Ent_0043B618;
extern Ent_0043B618 moby_group_pool_lists_0043B618[];
extern u8 *moby_array;

/* Creates a moby group containing `moby` in a free pooled slot, stores the group id in the moby
   (+0x21) and returns it; 0xFF if all 32 are taken. */
s32 moby_group_create(u8 *moby) {
    s32 i;
    s32 group;

    for (i = 0; i < 32; i++) {
        group = moby_group_pool_start + (moby_group_pool_cursor + i) % 32;
        if (moby_groups[group] == 0) {
            break;
        }
    }
    if (i == 32) {
        return 0xFF;
    }
    i = (moby_group_pool_cursor + i) % 32;
    moby_group_pool_cursor = (i + 1) % 32;
    *(Ent_0043B618 **)&moby_groups[group] = &moby_group_pool_lists_0043B618[i];
    (*(Ent_0043B618 **)&moby_groups[group])->v[0] = ((moby - moby_array) >> 8) | 0x8000;
    moby[33] = group;
    return group;
}
/* localdecomp:end func_L01_0043B618 */

LINKER_REMNANT("asm/levels", func_L01_0043B748);

/* localdecomp:start func_L01_0043B750 */
extern s32 moby_groups[];
typedef struct { s16 v[24]; } MobyGroupMembers;
extern MobyGroupMembers moby_group_pool_lists[];
extern s32 moby_group_pool_start;
extern u8 *moby_array;
/* Adds the moby to group `group`, creating the group's list if it is empty. The last member has
   bit 0x8000. Returns 0 if the list is full. */
s32 moby_group_add(s32 group, u8 *moby) {
    MobyGroupMembers **list_ptr;
    MobyGroupMembers *members;
    MobyGroupMembers *fresh;
    s32 i;
    list_ptr = (MobyGroupMembers **)((u8 *)((MobyGroupMembers * *)&moby_groups) + group * 4);
    if (*list_ptr == 0) {
        fresh = (MobyGroupMembers *)((u8 *)moby_group_pool_lists + (group - moby_group_pool_start) * 48);
        *list_ptr = fresh;
        fresh->v[0] = ((moby - moby_array) >> 8) | 0x8000;
        moby[33] = group;
        return 1;
    }
    members = (MobyGroupMembers *)((u8 *)moby_group_pool_lists + (group - moby_group_pool_start) * 48);
    for (i = 0; i < 23; i++) {
        if (members->v[i] & 0x8000) {
            members->v[i] &= 0x7FFF;
            i++;
            *(s16 *)((u8 *)members + i * 2) = ((moby - moby_array) >> 8) | 0x8000;
            moby[33] = group;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0043B750 */

/* localdecomp:start func_L01_0043B840 */
extern s32 moby_groups[];
extern MobyGroupMembers moby_group_pool_lists[];
typedef struct { s16 v[24]; } Ent_00438760;
extern s32 moby_group_pool_start;
extern u8 *moby_array;
/* Removes the moby from group `group`, emptying the slot if it was the only member. Returns 1 if
   it was in the group. */
s32 moby_group_remove(s32 group, u8 *moby) {
    Ent_00438760 *members;
    s32 moby_index;
    s32 i;
    if (*(Ent_00438760 **)((u8 *)((Ent_00438760 * *)&moby_groups) + group * 4) == 0) {
        return 0;
    }
    members = (Ent_00438760 *)((u8 *)((Ent_00438760 *)&moby_group_pool_lists) + (group - moby_group_pool_start) * 48);
    moby_index = (moby - moby_array) >> 8;
    for (i = 0; i < 24; i++) {
        if ((members->v[i] & 0x7FFF) == moby_index) {
            moby[33] = 0xFF;
            if (members->v[i] & 0x8000) {
                if (i == 0) {
                    *(Ent_00438760 **)((u8 *)((Ent_00438760 * *)&moby_groups) + group * 4) = 0;
                } else {
                    members->v[i - 1] |= 0x8000;
                }
            } else {
                for (; i < 23; i++) {
                    members->v[i] = members->v[i + 1];
                }
            }
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0043B840 */

/* localdecomp:start func_L01_0043B930 */
extern s32 moby_groups[];

/* Returns 1 if group `group` is empty or is 0xFF (no group). */
s32 moby_group_is_empty(s32 group) {
    if (group == 255) {
        return 1;
    }
    return moby_groups[group] == 0;
}
/* localdecomp:end func_L01_0043B930 */
