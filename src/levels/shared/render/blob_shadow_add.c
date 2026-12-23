#include "common.h"
#include "names/levels/data_01.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l01_001d673c.h"
#include "names/variants/levels/shared/render/blob_shadow_add.h"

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
} MobyDamageRecord;
typedef struct {
    u8 pad0[0x20];
    u8 *attacker;
    u32 flags;
    u8 b28;
    u8 pad29[3];
    f32 damage;
} MobyHit;

/* localdecomp:start func_L01_004471A8 */


extern s32 blob_shadow_count;
extern E_001E8D00 blob_shadows[];
extern s128 coll_hit_normal[];
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern s32 collision_hit_material(void);

/* Adds a blob shadow on the ground under a moby to this frame's list (at most 32). The shadow
   shrinks, down to a quarter of size, as the moby gets further from the ground. */
void blob_shadow_add(u8 *moby, f32 size)
{
    f32 ground_z;
    f32 height_factor;
    E_001E8D00 *shadow;
    s32 count;

    if (moby[49] == 0) {
        return;
    }
    if (blob_shadow_count >= 32) {
        return;
    }
    blob_shadows[blob_shadow_count].pos.q = *(s128 *)(moby + 16);
    ground_z = raycast_down_height_front(moby + 16, 0, 0, 0.5f);
    if (collision_hit_material() == 0) {
        return;
    }
    count = blob_shadow_count;
    shadow = &blob_shadows[count];
    shadow->pos.f[2] = ground_z + 0.025f;
    blob_shadows[count].normal = coll_hit_normal[0];
    height_factor = (8.0f - __builtin_fabsf(*(f32 *)(moby + 24) - ground_z)) * 0.125f;
    if (height_factor < 0.25f) {
        height_factor = 0.25f;
    }
    blob_shadow_count = count + 1;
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
} GroundProbeMoby;
extern s32 level_custom_gravity;
__asm__(".extern D_L01_001D673C, 16");
extern vu0_v4 coll_hit_point_l01[];
/* Finds the ground under a moby and stores its distance and a second value at +0x70 and +0x74
   (both 0 without a hit). Normally it casts straight down and only for a nearly upright moby;
   with `level_custom_gravity` set it casts along the moby's down axis. */
void moby_ground_probe(GroundProbeMoby *moby) {
    extern s32 coll_line(void *, void *, s32, s32, s32);
    extern void vec4_scale(void *, void *, f32);
    extern void vec_scale(void *, void *, f32);
    extern f32 vec3_dot(void *, void *);
    vu0_v4 line_start, line_end, to_hit;
    f32 h, scale;
    if (level_custom_gravity == 0) {
        /* Tilted mobys get no ground on the straight-down path. */
        if (moby->normal.z < 0.9f) goto fail;
        *(vu0_q *)&line_start = *(vu0_q *)&moby->pos;
        line_start.z -= 16.0f;
        if (line_start.z < 0.5f) line_start.z = 0.5f;
        *(vu0_q *)&line_end = *(vu0_q *)&moby->pos;
        line_end.z += 0.5f;
        if (!coll_line(&line_end, &line_start, 0x22, 0, 0)) goto fail;
        *(f32 *)((u8 *)moby + 0x70) = coll_hit_point_l01[0].z - moby->pos.z;
        *(f32 *)((u8 *)moby + 0x74) = moby->v0.w * 0.000244140625f;
        return;

    } else {
        vec4_scale(&line_start, moby, 0.0009765625f);
        vec_scale(&line_end, &moby->normal, -8.0f);
        vec_add_ab(&line_end, &line_start, &line_end);
        if (!coll_line(&line_start, &line_end, 0x22, 0, 0)) goto fail;
        vec_sub_ba(&to_hit, coll_hit_point_l01, &moby->pos);
        *(f32 *)((u8 *)moby + 0x70) = vec3_dot(&to_hit, &moby->normal);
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
extern void moby_ground_probe_00447450();
 
/* Calls the ground probe (`moby_ground_probe`), passing its argument straight through. */
void moby_ground_probe_thunk(void) {
    moby_ground_probe_00447450();
}
/* localdecomp:end func_L01_00447450 */

/* localdecomp:start func_L01_00447470 */
extern void colour_lerp();
 
/* Calls the color lerp (`colour_lerp`), passing its arguments straight through. */
void func_L01_00447470(void) {
    colour_lerp();
}
/* localdecomp:end func_L01_00447470 */

/* localdecomp:start func_L01_00447490 */
typedef struct {
    u8 pad0[0x24];
    u32 flags;
    u8 pad28[0x10];
    u8 *owner;
    u8 pad3C[4];
} DamageQueueEntry;

extern DamageQueueEntry damage_queue_entries[];

/* Returns the effect slot this object owns if its flags match the mask, else frees the slot unless asked to keep it. */
void *damage_queue_get(u8 *moby, s32 mask, s32 keep) {
    DamageQueueEntry *hit;

    if (moby[168] == 255 || (hit = &damage_queue_entries[moby[168]])->owner != moby) {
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
extern MobyDamageRecord *moby_damage_record(s32 a0);
extern u8 moby_weapon_item(u8 *p);
extern u8 *moby_reaction_vars(s32 a0);

/* Returns how much damage a hit does a moby after the repeat check on its damage record: the
   same attacker does nothing again within a few frames. It also records the attacker and its
   weapon item, and sets an effect type (0 to 4) from the hit's flags. */
f32 moby_hit_damage(s32 moby, MobyHit *hit) {
    MobyDamageRecord *record = moby_damage_record(moby);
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
                    record->weapon_item = moby_weapon_item(hit->attacker);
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
                u8 *o = moby_reaction_vars(moby);
                if (o != 0) o[0x18] = 1;
            } else if (hit->flags & 0x200000) {
                u8 *o = moby_reaction_vars(moby);
                if (o != 0) o[0x18] = 2;
            } else if (hit->flags & 0x400000) {
                u8 *o = moby_reaction_vars(moby);
                if (o != 0) o[0x18] = 3;
            } else if (hit->flags & 0x10000000) {
                u8 *o = moby_reaction_vars(moby);
                if (o != 0) o[0x18] = 4;
            } else {
                u8 *o = moby_reaction_vars(moby);
                if (o != 0) o[0x18] = 0;
            }
        }
    }
    return damage;
}
/* localdecomp:end func_L01_004474E8 */
