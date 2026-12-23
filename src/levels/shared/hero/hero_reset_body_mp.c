#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_0063A030.c, which this file was cut from */
extern u8 hero_value_decode_table[];

/* localdecomp:start func_L39_0063AC60 */
typedef union HeroResetDecodeBuf {
    u8 b[8];
    u32 w[2];
} HeroResetDecodeBuf;

typedef struct HeroResetMethods {
    u8 pad0[0x34];
    s32 (*f34)(void *, s32, s32, s32, s32);
} HeroResetMethods;

extern u8 hero_value_decode_table[];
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
void hero_reset_body_mp(u8 *ratchet) {
    *(f32 *)(ratchet + 0x1E0) = 0.8f;
    *(f32 *)(ratchet + 0x1E4) = 0.7f;
    *(f32 *)(ratchet + 0x1F4) = 0.45f;
    *(f32 *)(ratchet + 0x1E8) = *(f32 *)(ratchet + 0x1E0);
    *(f32 *)(ratchet + 0x1EC) = *(f32 *)(ratchet + 0x1E4);
    *(s32 *)(ratchet + 0x18D8) = 0;
    ClrSet_0063AC60(ratchet + 0x19E4);
    *(f32 *)(ratchet + 0x614) = 1.0f;
    hero_anim_clear_loop_mp(ratchet);
    (*(HeroResetMethods **)(ratchet + 0x14))->f34(ratchet, 0, 1, 0, 1);
    *(f32 *)(ratchet + 0xF0) = 1.0f;
    *(f32 *)(ratchet + 0xF4) = 1.0f;
    *(f32 *)(ratchet + 0xF8) = 1.0f;
    ratchet[0x1A13] = 0;
    hero_camera_publish_mp(ratchet);
    get_moby_color(*(s32 *)(ratchet + 0x2524), ratchet + 0x24DC, ratchet + 0x24E0, ratchet + 0x24E4);
}
/* localdecomp:end func_L39_0063AC60 */

/* localdecomp:start func_L39_0063AE10 */
typedef int Q_0063AE10 __attribute__((mode(TI)));
typedef struct HeroSphereCenter {
    f32 x, y, z, w;
} __attribute__((aligned(16))) HeroSphereCenter;

typedef union HeroMobySyncDecodeBuf {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} HeroMobySyncDecodeBuf;

extern u8 hero_value_decode_table[];
extern void hero_surface_bob_mp(u8 *);
extern void hero_surface_wobble_mp(u8 *);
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

/* Copies the hero's position, angles and matrix to his moby, updates its bounds and, while the
   protected value at +0x313 is 0, adds two collision spheres one above the other (the upper one
   a bit larger when state type is 4). */
void hero_moby_sync_mp(u8 *ratchet) {
    HeroSphereCenter center;
    u8 *moby;
    f32 upper_z;
    f32 height;

    (*(u8 **)(ratchet + 0x2524))[0xA8] = 0xFF;
    *(Q_0063AE10 *)(*(u8 **)(ratchet + 0x2524) + 0x10) = *(Q_0063AE10 *)(ratchet + 0xA0);
    hero_surface_bob_mp(ratchet);
    *(Q_0063AE10 *)(*(u8 **)(ratchet + 0x2524) + 0xF0) = *(Q_0063AE10 *)(ratchet + 0xB0);
    hero_surface_wobble_mp(ratchet);
    copy_memory_aligned(*(u8 **)(ratchet + 0x2524) + 0xC0, ratchet + 0x20, 0x30);
    moby_update_bounds(*(u8 **)(ratchet + 0x2524));
    moby = *(u8 **)(ratchet + 0x2524);
    if (*(u8 **)(moby + 0x24) != 0 && (*(u8 **)(moby + 0x24))[6] != 0) {
        moby[0x63] = 0x10;
    } else {
        (*(u8 **)(ratchet + 0x2524))[0x63] = 0x10;
    }
    if (get_half_0063AE10(ratchet + 0x313) != 0) {
        return;
    }
    if (*(s32 *)(*(u8 **)(ratchet + 0x2524) + 0x98) == 0) {
        return;
    }
    center = *(HeroSphereCenter *)(ratchet + 0xA0);
    hero_raise_along_up(ratchet, &center, &center, *(f32 *)(ratchet + 0x1E4));
    height = *(f32 *)(ratchet + 0x1E0) - *(f32 *)(ratchet + 0x1E4);
    if (height < 0.05f) {
        height = 0.05f;
    }
    moby_set_coll_entry(*(u8 **)(ratchet + 0x2524), 0, &center, *(f32 *)(ratchet + 0x1F4), height);
    upper_z = *(f32 *)(ratchet + 0x1F4) + 0.05f;
    if ((get_state_0063AE10(ratchet + 0x19E6) ^ 4) == 0) {
        upper_z += 0.15f;
    }
    center = *(HeroSphereCenter *)(ratchet + 0xA0);
    hero_raise_along_up(ratchet, &center, &center, upper_z);
    height = *(f32 *)(ratchet + 0x1E0) - upper_z;
    if (height < 0.05f) {
        height = 0.05f;
    }
    moby_set_coll_entry(*(u8 **)(ratchet + 0x2524), 1, &center, *(f32 *)(ratchet + 0x1F4), height);
}
/* localdecomp:end func_L39_0063AE10 */

/* localdecomp:start func_L39_0063B0A8 */
typedef int Q_0063B0A8 __attribute__((mode(TI)));

typedef union HeroPublishDecodeBuf {
    u8 b[8];
    u32 w[2];
} HeroPublishDecodeBuf;

typedef struct HeroPublishMethods {
    u8 pad0[0x40];
    s32 (*f40)(void *);
} HeroPublishMethods;

extern u8 hero_value_decode_table[];
extern void copy_memory_aligned(void *, void *, s32);
extern s32 hero_camera_option_active_mp(void *);

/* Reads the protected state word whose one-byte handle is given (0 for an empty handle). */
static __inline__ s32 get_state_0063B0A8(u8 *handle) {
    HeroPublishDecodeBuf buf;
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

/* Copies the hero's matrix, position, angles, state and input-related fields into the snapshot
   block at +0x150 of the camera (+0x2530). */
void hero_camera_publish_mp(void *hero_ptr) {
    u8 *ratchet = hero_ptr;
    u8 *camera = *(u8 **)(ratchet + 0x2530);
    u8 *snapshot = camera + 0x150;

    *(Q_0063B0A8 *)(camera + 0x150) = *(Q_0063B0A8 *)(ratchet + 0x20);
    *(Q_0063B0A8 *)(camera + 0x160) = *(Q_0063B0A8 *)(ratchet + 0x30);
    *(Q_0063B0A8 *)(camera + 0x170) = *(Q_0063B0A8 *)(ratchet + 0x40);
    *(Q_0063B0A8 *)(camera + 0x180) = *(Q_0063B0A8 *)(ratchet + 0x50);
    *(Q_0063B0A8 *)(camera + 0x190) = *(Q_0063B0A8 *)(ratchet + 0xA0);
    *(Q_0063B0A8 *)(camera + 0x1A0) = *(Q_0063B0A8 *)(ratchet + 0xB0);
    *(Q_0063B0A8 *)(camera + 0x1B0) = *(Q_0063B0A8 *)(ratchet + 0xE0);
    *(Q_0063B0A8 *)(camera + 0x1C0) = *(Q_0063B0A8 *)(ratchet + 0x180);
    *(Q_0063B0A8 *)(camera + 0x1D0) = *(Q_0063B0A8 *)(ratchet + 0x250);
    *(Q_0063B0A8 *)(camera + 0x1E0) = *(Q_0063B0A8 *)(ratchet + 0x1530);
    *(Q_0063B0A8 *)(camera + 0x1F0) = *(Q_0063B0A8 *)(ratchet + 0xD0);
    *(Q_0063B0A8 *)(camera + 0x230) = *(Q_0063B0A8 *)(ratchet + 0x11D0);
    copy_memory_aligned(camera + 0x200, ratchet + 0x11A0, 0x30);
    *(s32 *)(snapshot + 0xF0) = *(s32 *)(ratchet + 0x2524);
    *(s32 *)(snapshot + 0xF4) = (*(HeroPublishMethods **)(ratchet + 0x14))->f40(ratchet);
    *(s32 *)(snapshot + 0xF8) = *(s32 *)(ratchet + 0x2CC);
    *(s32 *)(snapshot + 0xFC) = *(s32 *)(ratchet + 0x2450);
    if ((get_state_0063B0A8(ratchet + 0x19E4) ^ 0x90) == 0 && (get_state_0063B0A8(ratchet + 0x19E7) ^ 0x76) == 0) {
        *(s32 *)(snapshot + 0x100) = 0x76;
    } else {
        *(s32 *)(snapshot + 0x100) = get_state_0063B0A8(ratchet + 0x19E4);
    }
    *(s32 *)(snapshot + 0x104) = get_state_0063B0A8(ratchet + 0x19E6);
    *(s32 *)(snapshot + 0x108) = get_state_0063B0A8(ratchet + 0x19E7);
    *(f32 *)(snapshot + 0x10C) = *(f32 *)(ratchet + 0x1A0);
    *(f32 *)(snapshot + 0x110) = *(f32 *)(ratchet + 0x1A4);
    *(f32 *)(snapshot + 0x114) = *(f32 *)(ratchet + 0x2AC);
    *(f32 *)(snapshot + 0x118) = *(f32 *)(ratchet + 0x2C0);
    *(s32 *)(snapshot + 0x11C) = *(s32 *)(ratchet + 0x2D0);
    *(s16 *)(snapshot + 0x120) = *(s16 *)(ratchet + 0x2DC);
    *(s16 *)(snapshot + 0x122) = *(s16 *)(ratchet + 0x2DE);
    *(s16 *)(snapshot + 0x124) = *(s16 *)(ratchet + 0x2D8);
    *(s16 *)(snapshot + 0x126) = *(s16 *)(ratchet + 0x3E4);
    *(s16 *)(snapshot + 0x128) = *(s16 *)(ratchet + 0x14BE);
    snapshot[0x12A] = ratchet[0x14AE];
    if ((get_state_0063B0A8(ratchet + 0x19E4) ^ 0x31) != 0) {
        snapshot[0x12B] = 0;
    }
    snapshot[0x12C] = 1;
    snapshot[0x133] = ratchet[0x1A11];
    snapshot[0x12D] = hero_camera_option_active_mp(ratchet);
    snapshot[0x12E] = ratchet[0x375];
    snapshot[0x12F] = ratchet[0x379];
    snapshot[0x130] = ratchet[0x376];
    snapshot[0x131] = ratchet[0x37A];
    snapshot[0x132] = ratchet[0x374];
    *(s32 *)(snapshot + 0x134) = *(s32 *)(ratchet + 0x2534);
    *(s32 *)(snapshot + 0x144) = *(s16 *)(ratchet + 0x340);
    *(f32 *)(snapshot + 0x148) = *(f32 *)(ratchet + 0x1564);
    if ((get_state_0063B0A8(ratchet + 0x19E6) ^ 0xE) == 0) {
        *(s32 *)(snapshot + 0x138) = *(s32 *)(ratchet + 0x15E4);
        *(f32 *)(snapshot + 0x13C) = *(f32 *)(ratchet + 0x15FC);
        *(f32 *)(snapshot + 0x140) = *(f32 *)(ratchet + 0x15F0);
    }
}
/* localdecomp:end func_L39_0063B0A8 */

/* localdecomp:start func_L39_0063B5E0 */
typedef union HeroHealthDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
    f32 f[2];
} HeroHealthDecodeBuf;

extern u8 hero_value_decode_table[];
extern u8 hero_value_spare_handle[];
extern u32 mp_menu_frame_count;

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

typedef struct HeroHealthRecord {
    u8 pad0[0x44];
    f32 f44;
} HeroHealthRecord;

typedef struct HeroHealthLink {
    u8 pad0[4];
    HeroHealthRecord *p4;
} HeroHealthLink;

/* Damages a local multiplayer hero: subtracts damage from the protected health (+0x2476), not
   below 0, restarts the delay at +0x2514 (300) and copies the health to the linked record. */
void hero_take_damage_mp(u8 *ratchet, s32 damage) {
    if (ratchet[0x1A14] != 0 && damage != 0) {
        u8 *q = ratchet + 0x2476;
        f32 amount = damage;
        *(s32 *)(ratchet + 0x24D4) = damage;
        SetF_0063B5E0(q, DecF_0063B5E0(q) - amount);
        if ((u8)LtF_0063B5E0(ratchet + 0x2476, 0.0f)) {
            SetF_0063B5E0(ratchet + 0x2476, 0.0f);
        }
        *(s32 *)(ratchet + 0x2514) = 300;
        if (*(HeroHealthLink **)(ratchet + 0x2558) != 0 && (*(HeroHealthLink **)(ratchet + 0x2558))->p4 != 0) {
            (*(HeroHealthLink **)(ratchet + 0x2558))->p4->f44 = DecF_0063B5E0(ratchet + 0x2476);
        }
    }
}
/* localdecomp:end func_L39_0063B5E0 */
