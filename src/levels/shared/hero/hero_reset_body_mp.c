#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "structs/moby.h"
#include "structs/mp_hero.h"
#include "structs/shared_gameplay_records.h"
#include "structs/shared_hero_records.h"
#include "vu0.h"
#include "structs/hero_types.h"

/* declared by functions of L39_0063A030.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0063AC60 */
typedef union HeroResetDecodeBuf {
    u8 b[8];
    u32 w[2];
} HeroResetDecodeBuf;

typedef struct HeroResetMethods {
    u8 pad0[0x34];
    s32 (*unk_34)(void *, s32, s32, s32, s32);
} HeroResetMethods;

extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;
extern void hero_anim_clear_loop_mp(void *);
extern void hero_camera_publish_mp(void *);
extern void get_moby_color(s32, void *, void *, void *);

/* Before a protected value is rewritten, gives its handle a pool entry: a new one if empty,
   otherwise it swaps with the spare entry. */
static inline void Prep_0063AC60(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old;
    }
}

/* Stores 0 in the protected word of the handle (pool `hero_value_decode_table`). */
static inline void ClrSet_0063AC60(u8 *handle) {
    HeroResetDecodeBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    Prep_0063AC60(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)handle * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.w[1] = key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *src++;
    }
}

/* Resets the multiplayer hero's body and state: sets his collision heights and radius, clears
   the protected state byte, enters state 0, publishes him to the camera and records his moby's
   color. */
void hero_reset_body_mp(struct MpHero *ratchet) {
    ratchet->capsule_top = 0.8f;
    ratchet->capsule_bottom = 0.7f;
    ratchet->radius = 0.45f;
    ratchet->capsule_top_target = ratchet->capsule_top;
    ratchet->capsule_bottom_target = ratchet->capsule_bottom;
    ratchet->unk_18D8 = 0;
    ClrSet_0063AC60(&ratchet->state);
    ratchet->anim_key_rate = 1.0f;
    hero_anim_clear_loop_mp(ratchet);
    ((struct HeroResetMethods *)ratchet->vtable)->unk_34(ratchet, 0, 1, 0, 1);
    ratchet->unk_F0.x = 1.0f;
    ratchet->unk_F0.y = 1.0f;
    ratchet->unk_F0.z = 1.0f;
    ratchet->unk_1A13 = 0;
    hero_camera_publish_mp(ratchet);
    get_moby_color((s32)ratchet->body_moby, &ratchet->unk_24DC, &ratchet->unk_24E0, &ratchet->unk_24E4);
}
/* localdecomp:end func_L39_0063AC60 */

/* localdecomp:start func_L39_0063AE10 */

typedef union HeroMobySyncDecodeBuf {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} HeroMobySyncDecodeBuf;

extern void hero_surface_bob_mp(struct MpHero *);
extern void hero_surface_wobble_mp(struct MpHero *);
extern void copy_memory_aligned(void *, void *, s32);
extern void moby_update_bounds(void *);
extern void hero_raise_along_up(void *, void *, void *, f32);
extern void moby_set_coll_entry(void *, s32, void *, f32, f32);

/* Reads the protected 16-bit value whose one-byte handle is given (0 for an empty handle). */
static __inline__ s16 get_half_0063AE10(u8 *handle) {
    HeroMobySyncDecodeBuf buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    u32 a;
    u32 c;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    c = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (c >> 16) / (((c ^ (c >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063AE10(u8 *handle) {
    HeroMobySyncDecodeBuf buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;
    long t;

    t = *handle;
    if (t == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/*
 * Copies the hero's position, angles and matrix to his moby, updates its bounds and, while the
 * protected value is 0, adds two collision spheres one above the other (the upper one a bit larger
 * when state type is 4).
 */
void hero_moby_sync_mp(struct MpHero *ratchet) {
    vu0_v4 center;
    struct Moby *moby;
    f32 upper_z;
    f32 height;

    ratchet->body_moby->hit = 0xFF;
    ratchet->body_moby->position = ratchet->position;
    hero_surface_bob_mp(ratchet);
    ratchet->body_moby->rotation = ratchet->rotation;
    hero_surface_wobble_mp(ratchet);
    copy_memory_aligned(ratchet->body_moby->matrix, &ratchet->matrix_x, 0x30);
    moby_update_bounds((u8 *)ratchet->body_moby);
    moby = (u8 *)ratchet->body_moby;
    if ((u8 *)moby->pclass != 0 && moby->pclass->metal_count != 0) {
        moby->metal_dist = 0x10;
    } else {
        ratchet->body_moby->metal_dist = 0x10;
    }
    if (get_half_0063AE10(ratchet->unk_313) != 0) {
        return;
    }
    if (ratchet->body_moby->collision == 0) {
        return;
    }
    center = *(vu0_v4 *)&ratchet->position;
    hero_raise_along_up(ratchet, &center, &center, ratchet->capsule_bottom);
    height = ratchet->capsule_top - ratchet->capsule_bottom;
    if (height < 0.05f) {
        height = 0.05f;
    }
    moby_set_coll_entry((u8 *)ratchet->body_moby, 0, &center, ratchet->radius, height);
    upper_z = ratchet->radius + 0.05f;
    if ((get_state_0063AE10(ratchet->state_type) ^ 4) == 0) {
        upper_z += 0.15f;
    }
    center = *(vu0_v4 *)&ratchet->position;
    hero_raise_along_up(ratchet, &center, &center, upper_z);
    height = ratchet->capsule_top - upper_z;
    if (height < 0.05f) {
        height = 0.05f;
    }
    moby_set_coll_entry((u8 *)ratchet->body_moby, 1, &center, ratchet->radius, height);
}
/* localdecomp:end func_L39_0063AE10 */

/* localdecomp:start func_L39_0063B0A8 */


typedef struct HeroPublishMethods {
    u8 pad0[0x40];
    s32 (*unk_40)(void *);
} HeroPublishMethods;

extern s32 hero_camera_option_active_mp(void *);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063B0A8(u8 *handle) {
    HeroResetDecodeBuf buf;
    u8 *dst;
    s32 m;
    s32 k;
    s32 n;
    s32 i;

    if (*handle == 0) {
        return 0;
    }
    n = *handle;
    m = n + 1;
    k = ((s32)handle - n) & 7;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    buf.w[0] ^= (u32)handle;
    buf.w[1] ^= buf.w[0];
    return buf.w[1];
}

/*
 * Copies the hero's matrix, position, angles, state and input-related fields into the snapshot
 * block of the camera.
 */
void hero_camera_publish_mp(void *hero_ptr) {
    struct MpHero *ratchet = hero_ptr;
    struct PickupRecord *camera = ratchet->own_camera;
    struct HeroCameraPublishSnapshot *snapshot = &camera->snapshot;

    camera->snapshot = ratchet->matrix_x;
    camera->unk_160 = ratchet->matrix_y;
    camera->unk_170 = ratchet->matrix_z;
    camera->unk_180 = ratchet->unk_50;
    camera->position = ratchet->position;
    camera->rotation = ratchet->rotation;
    camera->body_center = ratchet->body_center;
    camera->unk_1C0 = ratchet->carried;
    camera->gravity_dir = ratchet->gravity_dir;
    camera->unk_1E0 = *(vu0_v4 *) &ratchet->air_gravity;
    camera->unk_1F0 = ratchet->unk_D0;
    camera->unk_230 = ratchet->unk_11D0;
    copy_memory_aligned(camera->unk_200, &ratchet->look_cam_matrix, 0x30);
    snapshot->body_moby = (s32)ratchet->body_moby;
    snapshot->unk_F4 = ((struct HeroPublishMethods *)ratchet->vtable)->unk_40(ratchet);
    snapshot->unk_F8 = ratchet->unk_2CC;
    snapshot->camera_request = ratchet->camera_request;
    if ((get_state_0063B0A8(&ratchet->state) ^ 0x90) == 0 && (get_state_0063B0A8(ratchet->prev_state) ^ 0x76) == 0) {
        snapshot->unk_100 = 0x76;
    } else {
        snapshot->unk_100 = get_state_0063B0A8(&ratchet->state);
    }
    snapshot->unk_104 = get_state_0063B0A8(ratchet->state_type);
    snapshot->unk_108 = get_state_0063B0A8(ratchet->prev_state);
    snapshot->full_speed = ratchet->full_speed;
    snapshot->flat_speed = ratchet->flat_speed;
    snapshot->ground_distance = ratchet->ground_distance;
    snapshot->unk_118 = ratchet->water_height;
    snapshot->unk_11C = ratchet->ground_frames;
    snapshot->frames_off_ground = ratchet->frames_off_ground;
    snapshot->air_frames = ratchet->air_frames;
    snapshot->magnet_mode = ratchet->magnet_mode;
    snapshot->lockon_strafing = ratchet->lockon_strafing;
    snapshot->frames_to_land = ratchet->frames_to_land;
    snapshot->past_jump_apex = ratchet->past_jump_apex;
    if ((get_state_0063B0A8(&ratchet->state) ^ 0x31) != 0) {
        snapshot->unk_12B = 0;
    }
    snapshot->unk_12C = 1;
    snapshot->pickup_instant = ratchet->pickup_instant;
    snapshot->unk_12D = hero_camera_option_active_mp(ratchet);
    snapshot->unk_12E = ratchet->unk_375;
    snapshot->unk_12F = ratchet->unk_379;
    snapshot->unk_130 = ratchet->unk_376;
    snapshot->unk_131 = ratchet->unk_37A;
    snapshot->unk_132 = ratchet->unk_374;
    snapshot->unk_134 = (s32)ratchet->pad;
    snapshot->unk_144 = ratchet->timer_340;
    snapshot->ledge_wall_yaw = ratchet->ledge_wall_yaw;
    if ((get_state_0063B0A8(ratchet->state_type) ^ 0xE) == 0) {
        snapshot->swing_target_moby = (s32)ratchet->swing_target_moby;
        snapshot->swing_yaw = ratchet->swing_yaw;
        snapshot->swing_rest_length = ratchet->swing_rest_length;
    }
}
/* localdecomp:end func_L39_0063B0A8 */

/* localdecomp:start func_L39_0063B5E0 */


/* Before a protected value is rewritten, gives its handle a pool entry: a new one if empty,
   otherwise it swaps with the spare entry. */
static __inline__ void Prep_0063B5E0(u8 *handle) {
    s32 old;
    if (*handle == 0) {
        *handle = ++hero_value_decode_table[0];
    } else {
        old = *handle;
        *handle = hero_value_spare_handle[0];
        hero_value_spare_handle[0] = old;
    }
}

/* Reads the protected float of the handle (0.0 for an empty handle). */
static __inline__ f32 DecF_0063B5E0(u8 *handle) {
    HeroHealthDecodeBuf buf;
    u32 a;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *dst;

    if (*handle == 0) {
        return 0.0f;
    }
    n = *handle;
    k = ((u32)handle - n) & 7;
    m = n + 1;
    dst = buf.b;
    for (i = 0; i < 40; i += 5) {
        *dst++ = hero_value_decode_table[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)handle;
    buf.w[0] = a;
    buf.w[1] ^= a;
    return buf.f[1];
}

/* Stores value in the protected float of the handle. */
static __inline__ void SetF_0063B5E0(u8 *handle, f32 value) {
    u8 *hk = handle;
    HeroHealthDecodeBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    Prep_0063B5E0(handle);
    key = ((u32 *)hero_value_decode_table)[((u32)hk * mp_menu_frame_count) % 510];
    k = ((u32)handle - *handle) & 7;
    buf.w[0] = (u32)handle ^ key;
    buf.f[1] = value;
    buf.w[1] ^= key;
    m = *handle + 1;
    src = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_value_decode_table[m + ((k + i) & 7) * 255] = *src++;
    }
}

/* Returns whether the protected float of the handle is less than limit. */
static __inline__ s32 LtF_0063B5E0(u8 *handle, f32 limit) {
    return DecF_0063B5E0(handle) < limit;
}


/*
 * Damages a local multiplayer hero: subtracts damage from the protected health, not below 0,
 * restarts the delay (300) and copies the health to the linked record.
 */
void hero_take_damage_mp(struct MpHero *ratchet, s32 damage) {
    if (ratchet->is_local != 0 && damage != 0) {
        u8 *q = ratchet->health;
        f32 amount = damage;
        ratchet->unk_24D4 = damage;
        SetF_0063B5E0(q, DecF_0063B5E0(q) - amount);
        if ((u8)LtF_0063B5E0(ratchet->health, 0.0f)) {
            SetF_0063B5E0(ratchet->health, 0.0f);
        }
        ratchet->unk_2514 = 300;
        if ((HeroHealthLink *)ratchet->net_data != 0 && ((HeroHealthLink *)ratchet->net_data)->unk_04 != 0) {
            ((HeroHealthLink *)ratchet->net_data)->unk_04->unk_44 = DecF_0063B5E0(ratchet->health);
        }
    }
}
/* localdecomp:end func_L39_0063B5E0 */
