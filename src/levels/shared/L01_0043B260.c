#include "common.h"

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
} Pt_0043B260;
extern s32 D_L01_001E00B4_0043B260;
extern Pt_0043B260 *D_L01_001E00C0_0043B260;
extern s32 D_L01_001D6694_0043B260;
typedef struct {
    u8 p0[0x40];
    u8 r, g, b;
    u8 flags;
    u8 p44[0x70];
    s32 fB4;
} S_1A30B0_0043B260;
extern S_1A30B0_0043B260 D_001A30B0;
extern u8 D_L01_001DF9E4_0043B260;
extern u8 D_L01_001DF9E5_0043B260;
extern u8 D_L01_001DF9E6_0043B260;
extern f32 D_L01_001DF9E8_0043B260;
extern f32 D_L01_001DF9EC_0043B260;
extern f32 D_L01_001DF9F0_0043B260;
extern f32 D_L01_001DF9F4_0043B260;
extern f32 func_L01_0040E4C0_0043B260(void *);
extern void func_003C6F90(void *, s32, s32, s32, s32);
extern void func_003A1930(s32, s32, s32);
extern void func_003864C0(s32);

/* Applies the nearest environment sample point within 20 units to the moby: its light color and
   lights word, and outside cutscenes the global tint and sound too; fog settings are applied
   when the point gives a near/far range. */
void func_L01_0043B260(u8 *moby) {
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
        dist_sq = func_L01_0040E4C0_0043B260(&diff);
        if (dist_sq < nearest_dist_sq) {
            nearest_dist_sq = dist_sq;
            nearest = i;
        }
    }
    if (nearest == -1 || 400.0f < nearest_dist_sq) {
        return;
    }
    func_003C6F90(moby, (D_L01_001E00C0_0043B260[nearest].light_color[2] << 16) + (D_L01_001E00C0_0043B260[nearest].light_color[1] << 8) | D_L01_001E00C0_0043B260[nearest].light_color[0], 0, 0, 0);
    *(s32 *)(moby + 0x38) = D_L01_001E00C0_0043B260[nearest].lights;
    if (D_L01_001D6694_0043B260 != 2) {
        if (D_L01_001E00C0_0043B260[nearest].b16 != 0) {
            D_001A30B0.fB4 = D_L01_001E00C0_0043B260[nearest].hA;
            D_001A30B0.r = D_L01_001E00C0_0043B260[nearest].rgb[0];
            D_001A30B0.g = D_L01_001E00C0_0043B260[nearest].rgb[1];
            D_001A30B0.b = D_L01_001E00C0_0043B260[nearest].rgb[2];
            D_001A30B0.flags |= 7;
        }
    }
    if (D_L01_001D6694_0043B260 != 2) {
        func_003A1930(D_L01_001E00C0_0043B260[nearest].hC, 1, 0x400);
    }
    if (D_L01_001E00C0_0043B260[nearest].fog_near < D_L01_001E00C0_0043B260[nearest].fog_far) {
        D_L01_001DF9E4_0043B260 = D_L01_001E00C0_0043B260[nearest].b17;
        D_L01_001DF9E5_0043B260 = D_L01_001E00C0_0043B260[nearest].b18;
        D_L01_001DF9E6_0043B260 = D_L01_001E00C0_0043B260[nearest].b19;
        D_L01_001DF9E8_0043B260 = D_L01_001E00C0_0043B260[nearest].fog_near * 1024.0f;
        D_L01_001DF9EC_0043B260 = D_L01_001E00C0_0043B260[nearest].fog_far * 1024.0f;
        D_L01_001DF9F0_0043B260 = D_L01_001E00C0_0043B260[nearest].bE;
        D_L01_001DF9F4_0043B260 = D_L01_001E00C0_0043B260[nearest].bF;
        func_003864C0(0);
    }
}
/* localdecomp:end func_L01_0043B260 */

/* localdecomp:start func_L01_0043B510 */
extern u8 D_001BBC40[];
extern s32 D_001D545C;

/* Sets the current level's progress flag `flag` (bit 0x80 of its byte); 0xFF is ignored. */
void func_L01_0043B510(s32 flag) {
    u8 *entry;

    if (flag != 0xFF) {
        entry = flag + (D_001D545C * 0x10) + D_001BBC40;
        *entry |= 0x80;
    }
}
/* localdecomp:end func_L01_0043B510 */

/* localdecomp:start func_L01_0043B548 */
extern s32 func_L01_0043B568(s32 a0, s32 a1);
/* Looks up entry `n` of kind 0 for moby class `class_id` through func_L01_0043B568. */
void func_L01_0043B548(void *class_id, s32 n) {
    ((void (*)(void *, s32, s32))func_L01_0043B568)(class_id, 0, n);
}
/* localdecomp:end func_L01_0043B548 */

/* localdecomp:start func_L01_0043B568 */
typedef s32 (*Fn438488)(s32, s32, void *);
extern u8 *func_L01_0045E420(s32);

/* Calls the lookup function in the class's interface record with the class id and `kind`;
   returns 0 if the class has no record or no function. */
s32 func_L01_0043B568(s32 class_id, s32 kind) {
    s32 scratch[4];
    u8 *record;
    record = func_L01_0045E420(class_id);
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
extern s32 D_L01_001E005C;
extern s32 D_L01_001E0058;
extern s32 D_L01_0021DE20[];
extern s32 D_L01_001E00C8;
/* Empties every moby group slot in the pooled range and restarts the pool cursor. */
void func_L01_0043B5C8(void) {
    s32 i;
    for (i = D_L01_001E005C; i < D_L01_001E0058; i++) {
        D_L01_0021DE20[i] = 0;
    }
    D_L01_001E00C8 = 0;
}
/* localdecomp:end func_L01_0043B5C8 */

/* localdecomp:start func_L01_0043B618 */
extern s32 D_L01_001E005C;
extern s32 D_L01_0021DE20[];
extern s32 D_L01_001E00C8;
typedef struct { s16 v[24]; } Ent_0043B618;
extern Ent_0043B618 D_L01_0021E260_0043B618[];
extern u8 *D_L01_001E001C;

/* Creates a moby group containing `moby` in a free pooled slot, stores the group id in the moby
   (+0x21) and returns it; 0xFF if all 32 are taken. */
s32 func_L01_0043B618(u8 *moby) {
    s32 i;
    s32 group;

    for (i = 0; i < 32; i++) {
        group = D_L01_001E005C + (D_L01_001E00C8 + i) % 32;
        if (D_L01_0021DE20[group] == 0) {
            break;
        }
    }
    if (i == 32) {
        return 0xFF;
    }
    i = (D_L01_001E00C8 + i) % 32;
    D_L01_001E00C8 = (i + 1) % 32;
    *(Ent_0043B618 **)&D_L01_0021DE20[group] = &D_L01_0021E260_0043B618[i];
    (*(Ent_0043B618 **)&D_L01_0021DE20[group])->v[0] = ((moby - D_L01_001E001C) >> 8) | 0x8000;
    moby[33] = group;
    return group;
}
/* localdecomp:end func_L01_0043B618 */

LINKER_REMNANT("asm/levels", func_L01_0043B748);

/* localdecomp:start func_L01_0043B750 */
extern s32 D_L01_0021DE20[];
typedef struct { s16 v[24]; } Ent_00438670;
extern Ent_00438670 D_L01_0021E260[];
extern s32 D_L01_001E005C;
extern u8 *D_L01_001E001C;
/* Adds the moby to group `group`, creating the group's list if it is empty. The last member has
   bit 0x8000. Returns 0 if the list is full. */
s32 func_L01_0043B750(s32 group, u8 *moby) {
    Ent_00438670 **list_ptr;
    Ent_00438670 *members;
    Ent_00438670 *fresh;
    s32 i;
    list_ptr = (Ent_00438670 **)((u8 *)((Ent_00438670 * *)&D_L01_0021DE20) + group * 4);
    if (*list_ptr == 0) {
        fresh = (Ent_00438670 *)((u8 *)D_L01_0021E260 + (group - D_L01_001E005C) * 48);
        *list_ptr = fresh;
        fresh->v[0] = ((moby - D_L01_001E001C) >> 8) | 0x8000;
        moby[33] = group;
        return 1;
    }
    members = (Ent_00438670 *)((u8 *)D_L01_0021E260 + (group - D_L01_001E005C) * 48);
    for (i = 0; i < 23; i++) {
        if (members->v[i] & 0x8000) {
            members->v[i] &= 0x7FFF;
            i++;
            *(s16 *)((u8 *)members + i * 2) = ((moby - D_L01_001E001C) >> 8) | 0x8000;
            moby[33] = group;
            return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0043B750 */

/* localdecomp:start func_L01_0043B840 */
extern s32 D_L01_0021DE20[];
extern Ent_00438670 D_L01_0021E260[];
typedef struct { s16 v[24]; } Ent_00438760;
extern s32 D_L01_001E005C;
extern u8 *D_L01_001E001C;
/* Removes the moby from group `group`, emptying the slot if it was the only member. Returns 1 if
   it was in the group. */
s32 func_L01_0043B840(s32 group, u8 *moby) {
    Ent_00438760 *members;
    s32 moby_index;
    s32 i;
    if (*(Ent_00438760 **)((u8 *)((Ent_00438760 * *)&D_L01_0021DE20) + group * 4) == 0) {
        return 0;
    }
    members = (Ent_00438760 *)((u8 *)((Ent_00438760 *)&D_L01_0021E260) + (group - D_L01_001E005C) * 48);
    moby_index = (moby - D_L01_001E001C) >> 8;
    for (i = 0; i < 24; i++) {
        if ((members->v[i] & 0x7FFF) == moby_index) {
            moby[33] = 0xFF;
            if (members->v[i] & 0x8000) {
                if (i == 0) {
                    *(Ent_00438760 **)((u8 *)((Ent_00438760 * *)&D_L01_0021DE20) + group * 4) = 0;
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
extern s32 D_L01_0021DE20[];

/* Returns 1 if group `group` is empty or is 0xFF (no group). */
s32 func_L01_0043B930(s32 group) {
    if (group == 255) {
        return 1;
    }
    return D_L01_0021DE20[group] == 0;
}
/* localdecomp:end func_L01_0043B930 */
