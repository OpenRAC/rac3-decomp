#include "common.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    union {
        s128 q;
        f32 f[4];
    } pos;
    s128 normal;
} E_001E8D00;

typedef struct {
    u8 pad0[4];
    s16 s4;
    u8 pad6[0x11];
    u8 weapon_item;
    u8 *attacker;
    s16 hit_frames;
} Rec_004474E8;
typedef struct {
    u8 pad0[0x20];
    u8 *attacker;
    u32 flags;
    u8 b28;
    u8 pad29[3];
    f32 damage;
} Src_004474E8;

/* localdecomp:start func_L01_004471A8 */


extern s32 D_L01_001DF9E0;
extern E_001E8D00 D_L01_001E8C80[];
extern s128 D_L01_001EAA40[];
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_003D5630(void);

/* Adds a blob shadow on the ground under a moby to this frame's list (at most 32). The shadow
   shrinks, down to a quarter of size, as the moby gets further from the ground. */
void func_L01_004471A8(u8 *moby, f32 size)
{
    f32 ground_z;
    f32 height_factor;
    E_001E8D00 *shadow;
    s32 count;

    if (moby[49] == 0) {
        return;
    }
    if (D_L01_001DF9E0 >= 32) {
        return;
    }
    D_L01_001E8C80[D_L01_001DF9E0].pos.q = *(s128 *)(moby + 16);
    ground_z = func_003C3D30(moby + 16, 0, 0, 0.5f);
    if (func_003D5630() == 0) {
        return;
    }
    count = D_L01_001DF9E0;
    shadow = &D_L01_001E8C80[count];
    shadow->pos.f[2] = ground_z + 0.025f;
    D_L01_001E8C80[count].normal = D_L01_001EAA40[0];
    height_factor = (8.0f - __builtin_fabsf(*(f32 *)(moby + 24) - ground_z)) * 0.125f;
    if (height_factor < 0.25f) {
        height_factor = 0.25f;
    }
    D_L01_001DF9E0 = count + 1;
    shadow->pos.f[3] = size * height_factor;
}
/* localdecomp:end func_L01_004471A8 */

/* localdecomp:start func_L01_004472C0 */
#include "vu0.h"
typedef struct {
    vu0_v4 v0, pos;
    u8 pad20[0x70 - 0x20]; f32 f70, f74;
    u8 pad78[0xBD - 0x78]; u8 bBD;
    u8 padBE[0xE0 - 0xBE]; vu0_v4 normal;
} Obj_004472C0;
extern s32 D_L01_001D673C;
__asm__(".extern D_L01_001D673C, 16");
extern vu0_v4 D_L01_001EAA20[];
/* Finds the ground under a moby and stores its distance and a second value at +0x70 and +0x74
   (both 0 without a hit). Normally it casts straight down and only for a nearly upright moby;
   with D_L01_001D673C set it casts along the moby's down axis. */
void func_L01_004472C0(Obj_004472C0 *moby) {
    extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
    extern void func_0038CE50(void *, void *, f32);
    extern void func_0038CE20(void *, void *, f32);
    extern f32 func_0038CE68(void *, void *);
    vu0_v4 line_start, line_end, to_hit;
    f32 h, scale;
    if (D_L01_001D673C == 0) {
        /* Tilted mobys get no ground on the straight-down path. */
        if (moby->normal.z < 0.9f) goto fail;
        *(vu0_q *)&line_start = *(vu0_q *)&moby->pos;
        line_start.z -= 16.0f;
        if (line_start.z < 0.5f) line_start.z = 0.5f;
        *(vu0_q *)&line_end = *(vu0_q *)&moby->pos;
        line_end.z += 0.5f;
        if (!func_003D3CB0(&line_end, &line_start, 0x22, 0, 0)) goto fail;
        *(f32 *)((u8 *)moby + 0x70) = D_L01_001EAA20[0].z - moby->pos.z;
        *(f32 *)((u8 *)moby + 0x74) = moby->v0.w * 0.000244140625f;
        return;

    } else {
        func_0038CE50(&line_start, moby, 0.0009765625f);
        func_0038CE20(&line_end, &moby->normal, -8.0f);
        vec_add_ab(&line_end, &line_start, &line_end);
        if (!func_003D3CB0(&line_start, &line_end, 0x22, 0, 0)) goto fail;
        vec_sub_ba(&to_hit, D_L01_001EAA20, &moby->pos);
        *(f32 *)((u8 *)moby + 0x70) = func_0038CE68(&to_hit, &moby->normal);
        *(f32 *)((u8 *)moby + 0x74) = 0.2f;
        moby->bBD = 255;
    }
    return;
fail:
    *(s32 *)((u8 *)moby + 0x70) = 0;
    *(s32 *)((u8 *)moby + 0x74) = 0;
}
/* localdecomp:end func_L01_004472C0 */

/* localdecomp:start func_L01_00447450 */
extern void func_L01_004472C0_00447450();
 
/* Calls the ground probe (func_L01_004472C0), passing its argument straight through. */
void func_L01_00447450(void) {
    func_L01_004472C0_00447450();
}
/* localdecomp:end func_L01_00447450 */

/* localdecomp:start func_L01_00447470 */
extern void func_0038DBD8_00447470();
 
/* Calls the color lerp (func_0038DBD8), passing its arguments straight through. */
void func_L01_00447470(void) {
    func_0038DBD8_00447470();
}
/* localdecomp:end func_L01_00447470 */

/* localdecomp:start func_L01_00447490 */
typedef struct {
    u8 pad0[0x24];
    u32 flags;
    u8 pad28[0x10];
    u8 *owner;
    u8 pad3C[4];
} Slot_00447490;

extern Slot_00447490 D_L01_001EEC80[];

/* Returns the effect slot this object owns if its flags match the mask, else frees the slot unless asked to keep it. */
void *func_L01_00447490(u8 *moby, s32 mask, s32 keep) {
    Slot_00447490 *hit;

    if (moby[168] == 255 || (hit = &D_L01_001EEC80[moby[168]])->owner != moby) {
        return 0;
    }
    if (hit->flags & mask) {
        return hit;
    }
    if (keep == 0) {
        hit->owner[168] = 255;
    }
    return 0;
}
/* localdecomp:end func_L01_00447490 */

/* localdecomp:start func_L01_004474E8 */
extern Rec_004474E8 *func_00382348(s32 a0);
extern u8 func_L01_0044CE88(u8 *p);
extern u8 *func_L01_00448FF0(s32 a0);

/* Returns how much damage a hit does a moby after the repeat check on its damage record: the
   same attacker does nothing again within a few frames. It also records the attacker and its
   weapon item, and sets an effect type (0 to 4) from the hit's flags. */
f32 func_L01_004474E8(s32 moby, Src_004474E8 *hit) {
    Rec_004474E8 *record = func_00382348(moby);
    f32 damage = 0.0f;
    if (record != 0) {
        u8 *last_attacker = record->attacker;
        if (last_attacker != 0) {
            u8 state = last_attacker[0x20];
            if (state != 0xFE) {
                if (state == 0xFD) {
                    record->hit_frames = 0;
                    record->attacker = 0;
                }
            } else {
                record->hit_frames = 0;
                record->attacker = 0;
            }
        }
        {
            short frames = record->hit_frames;
            if (frames != 0) {
                record->hit_frames = (unsigned short)record->hit_frames + 1;
                if (frames >= 0x65) {
                    record->attacker = 0;
                    record->hit_frames = 0;
                }
            }
        }
        if (hit != 0) {
            u8 *attacker = hit->attacker;
            damage = hit->damage;
            if (attacker != 0) {
                if (record->attacker != attacker) {
                    record->attacker = attacker;
                    record->weapon_item = func_L01_0044CE88(hit->attacker);
                    record->hit_frames = 1;
                } else {
                    if (hit->b28 == 9) {
                        if (record->hit_frames < 0x32) damage = 0.0f;
                        else record->hit_frames = 1;
                    } else {
                        if (record->hit_frames < 8) damage = 0.0f;
                        record->hit_frames = 1;
                    }
                }
            }
            if ((f32)record->s4 <= 1.0f && damage > 0.0f && damage < 1.0f) damage = 1.0f;
            if (hit->flags & 0x100000) {
                u8 *o = func_L01_00448FF0(moby);
                if (o != 0) o[0x18] = 1;
            } else if (hit->flags & 0x200000) {
                u8 *o = func_L01_00448FF0(moby);
                if (o != 0) o[0x18] = 2;
            } else if (hit->flags & 0x400000) {
                u8 *o = func_L01_00448FF0(moby);
                if (o != 0) o[0x18] = 3;
            } else if (hit->flags & 0x10000000) {
                u8 *o = func_L01_00448FF0(moby);
                if (o != 0) o[0x18] = 4;
            } else {
                u8 *o = func_L01_00448FF0(moby);
                if (o != 0) o[0x18] = 0;
            }
        }
    }
    return damage;
}
/* localdecomp:end func_L01_004474E8 */
