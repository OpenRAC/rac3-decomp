#include "common.h"
#include "names/levels/data_39.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/weapons/weapon_pickup_handle_event.h"

/* localdecomp:start func_L39_005607A0 */
#include "vu0.h"
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    f32 f[4];
} __attribute__((aligned(16))) V_005607A0;
extern void vec_scale(void *out, void *in, f32 s);
extern f32 vec3_dot(void *a, void *b);
extern void vec3_cross(void *out, void *a, void *b);
/* Builds an orthonormal basis of three vectors in out from the direction in dir: the third is
   the negated input, and the other two are cross products with the x axis (or the y axis when
   the input is nearly parallel to x). */
void weapon_pickup_basis_from_dir(void *out, void *dir) {
    V_005607A0 x;
    V_005607A0 y;
    V_005607A0 forward;
    f32 alignment;

    *(u128_t *)&x = 0;
    *(u128_t *)&y = 0;
    x.f[0] = 1.0f;
    y.f[1] = 1.0f;
    vec_scale(&forward, dir, -1.0f);
    alignment = vec3_dot(&x, &forward);
    if (fabs_asm(alignment) > 0.98f) {
        vec3_cross(out, &forward, &y);
    } else {
        vec3_cross(out, &forward, &x);
    }
    vec3_cross((u8 *)out + 16, out, &forward);
    *(u128_t *)((u8 *)out + 32) = *(u128_t *)&forward;
}
/* localdecomp:end func_L39_005607A0 */

/* localdecomp:start func_L39_00560868 */
typedef union WeaponEventDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} WeaponEventDecodeBuf;

typedef struct WeaponPickupPlayer {
    u8 pad0[0x1A14];
    u8 b1A14;
    u8 pad1A15[0x1A40 - 0x1A15];
    u8 b1A40;
    u8 b1A41;
    u8 pad1A42[0x10];
    u8 a1A52[0x10];
    u8 pad1A62[0x24C9 - 0x1A62];
    u8 b24C9;
} WeaponPickupPlayer;

typedef struct WeaponEventRow {
    u8 pad0[0x1E];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} WeaponEventRow;

typedef struct WeaponPickupVars {
    u8 pad0[4];
    s32 w4;
    u16 h8;
    u16 hA;
} WeaponPickupVars;

typedef struct WeaponEventVec3 {
    f32 x;
    f32 y;
    f32 z;
} WeaponEventVec3;

typedef struct WeaponEventVec4 {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} WeaponEventVec4;

typedef struct WeaponPickupMoby {
    u8 pad0[0x10];
    WeaponEventVec4 v10;
    u8 pad20[0x68 - 0x20];
    WeaponPickupVars *x68;
    u8 pad6C[0xC0 - 0x6C];
    u8 xC0[0x30];
    u8 xF0[0x10];
} WeaponPickupMoby;

typedef struct WeaponPickupEvent {
    u32 w0;
    u32 w4;
    u32 w8;
} WeaponPickupEvent;

extern u8 hero_weapon_bits_decode_table[];
extern u8 hero_weapon_bits_spare_handle[];
extern u32 mp_menu_frame_count;
__asm__(".extern D_L39_0024B9C8, 16");
extern u32 weapon_pickup_grant_flags[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024D5D8, 64");
extern u32 *guber_type7_channel;
__asm__(".extern D_L39_00246330, 16");
extern WeaponEventRow mp_weapon_table[];
extern s32 weapon_pickup_new_count;
__asm__(".extern D_L39_0024B440, 4");
extern void guber_event_read(void *, void *, s32);
extern void weapon_pickup_basis_from_dir(void *, void *);
extern void matrix_to_angles(void *, void *);
extern WeaponPickupPlayer *guber_find_player(u32);
extern s32 class_sound_play_mp(s32, s32, void *, s32);
extern void mp_weapon_give(void *, s32, s32);
extern void mp_weapon_upgrade(void *, s32);
extern s32 hero_weapon_upgraded_mp(void *, s32);
extern s32 mp_profile_flag_test(void *, s32);
extern void help_show_mp(void *, s32);
extern void message_show(s32, s32, s32);
extern void mp_hud_weapon_icon_row_show(void *, s32);
extern void moby_set_state(void *, s32, s32);

/* Decodes the obfuscated 16-bit value whose key byte is at q. A zero key decodes to 0. */
static inline u16 Dec16_00560868(u8 *key) {
    WeaponEventDecodeBuf buf;
    u32 a;
    u32 b;
    s32 seed;
    s32 phase;
    s32 m;
    s32 i;
    u8 *dst;

    if (*key == 0) {
        return 0;
    }
    seed = *key;
    phase = ((u32)key - seed) & 7;
    m = seed + 1;
    dst = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((phase + i) & 7) * 209 + m;
        *dst++ = hero_weapon_bits_decode_table[x];
    }
    a = buf.w[0] ^ (u32)key;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

/* Gives the key byte at q a new value before encoding: a fresh counter value if it was 0,
   otherwise it swaps with a spare value. */
static inline void Prep_00560868(u8 *key) {
    s32 old_key;
    if (*key == 0) {
        *key = ++hero_weapon_bits_decode_table[0];
    } else {
        old_key = *key;
        *key = hero_weapon_bits_spare_handle[0];
        hero_weapon_bits_spare_handle[0] = old_key;
    }
}

/* Stores the 16-bit value v in obfuscated form under the key byte at q, picking a new key and
   writing the encoded bytes into the lookup table. */
static inline void Set16_00560868(u8 *key_byte, s16 value) {
    u8 *hk = key_byte;
    WeaponEventDecodeBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *src;

    Prep_00560868(key_byte);
    key = ((u32 *)hero_weapon_bits_decode_table)[((u32)hk * mp_menu_frame_count) % 418];
    k = ((u32)key_byte - *key_byte) & 7;
    buf.h[2] = value;
    buf.w[0] = (u32)key_byte ^ key;
    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
    m = *key_byte + 1;
    src = buf.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 209 + m;
        hero_weapon_bits_decode_table[x] = *src++;
    }
}

/* Copies the three components of v into d and sets w to 0. */
static __inline__ void set_00560868(WeaponEventVec4 *dst, WeaponEventVec3 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
    dst->w = 0;
}

/* Handles a network event for a weapon pickup. The sender's own event only sets its position,
   orientation and weapon masks. Other events give the named player the weapons and upgrades in
   the masks and refill ammo for weapons already held (kind 0), replace the masks (kind 1), or
   remove it (kind 2). */
void weapon_pickup_handle_event(WeaponPickupMoby *moby, WeaponPickupEvent *event) {
    WeaponPickupVars *pvars = moby->x68;
    u8 ok;
    if ((ok = event != 0 && event->w8 == *guber_type7_channel)) {
        if ((event->w0 & 0xF) == 0) {
            WeaponEventVec3 v;
            WeaponEventVec3 w;
            WeaponEventVec4 t;
            u8 *e = moby->xC0;
            guber_event_read(event, &v, 12);
            guber_event_read(event, &w, 12);
            set_00560868(&moby->v10, &v);
            set_00560868(&t, &w);
            weapon_pickup_basis_from_dir(e, &t);
            matrix_to_angles(e, moby->xF0);
            guber_event_read(event, &pvars->h8, 2);
            guber_event_read(event, &pvars->hA, 2);
        }
    } else {
        switch (event->w0 & 0xF) {
        case 0: {
            s32 id;
            s32 i;
            WeaponPickupPlayer *p;
            u32 *flags;
            guber_event_read(event, &id, 4);
            p = guber_find_player(id);
            if (p != 0 && p->b1A14 != 0) {
                class_sound_play_mp(0, 0, moby, 0x1AFC);
            }
            pvars->w4 = id;
            weapon_pickup_new_count = 0;
            flags = weapon_pickup_grant_flags;
            for (i = 0; i < 16; i++) {
                flags[i] = 0;
                if ((pvars->hA >> i) & 1) {
                    if (!((s16)Dec16_00560868(&p->b1A40) >> i & 1)) {
                        mp_weapon_give(&p->b1A40, i, 0);
                        pvars->h8 &= ~(1 << i);
                    }
                    pvars->hA &= ~(1 << i);
                    if (!((s16)Dec16_00560868(&p->b1A41) >> i & 1)) {
                        flags[i] = 2;
                        weapon_pickup_new_count++;
                        mp_weapon_upgrade(&p->b1A40, i);
                    }
                } else if ((pvars->h8 >> i) & 1) {
                    if (!((s16)Dec16_00560868(&p->b1A40) >> i & 1)) {
                        flags[i] = 1;
                        weapon_pickup_new_count++;
                        mp_weapon_give(&p->b1A40, i, 0);
                        pvars->h8 &= ~(1 << i);
                    } else if (((pvars->h8 >> i) & 1) && ((s16)Dec16_00560868(&p->b1A40) >> i & 1)) {
                        s16 h;
                        WeaponEventRow *q;
                        if (hero_weapon_upgraded_mp(p, i)) {
                            q = mp_weapon_table + mp_weapon_table[i].b21;
                        } else {
                            q = &mp_weapon_table[i];
                        }
                        h = q->h1E;
                        if (h != 0) {
                            Set16_00560868(&p->a1A52[i], h);
                        }
                    }
                }
            }
            if (p->b1A14 != 0) {
                message_show(0xD2C, -1, p->b24C9);
                if (mp_profile_flag_test(p, 0x23) == 0) {
                    help_show_mp(p, 0x23);
                }
                mp_hud_weapon_icon_row_show(flags, p->b24C9);
            }
            moby_set_state(moby, 3, -1);
            break;
        }
        case 1:
            guber_event_read(event, &pvars->h8, 2);
            guber_event_read(event, &pvars->hA, 2);
            moby_set_state(moby, 5, -1);
            break;
        case 2:
            moby_set_state(moby, 5, -1);
            break;
        }
    }
}
/* localdecomp:end func_L39_00560868 */

/* localdecomp:start func_L39_00560FC0 */
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern f32 vec_distance_squared(void *, void *);
extern s32 weapon_pickup_player_can_collect(u8 *, u8 *, s32);
extern s32 pickup_offers_new_weapon(u8 *, u8 *);
extern s32 pickup_expire_event_pending(s32);
extern void pickup_send_expire_event(s32);
extern s32 pickup_contents_event_pending(s32);
extern void pickup_send_take_event(s32, s32);
extern void pickup_send_contents_event(u8 *);
extern s32 net_time[];
extern u8 *mp_player_objects[] __attribute__((section(".sdata")));
__asm__(".extern D_L39_0024B43C, 4");
__asm__(".extern D_L39_0024B40C, 4");
extern s32 weapon_pickup_lifetime;
extern f32 weapon_pickup_radius;

/* Update function of the weapon pickup. With init set it resets the pvars and records the spawn
   time. Otherwise it expires after a time limit, sends a take event for a nearby eligible
   player, and in state 3 broadcasts its contents. */
s32 weapon_pickup_update(u8 *moby, s32 init) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 i;
    u8 *player;
    if (init != 0) {
        *(s32 *)pvars = -1;
        *(u32 *)(pvars + 4) = 0xFFFFFFFF;
        *(s32 *)(pvars + 0xC) = net_time[0];
        return 0;
    }
    switch (moby[0x20]) {
    case 0:
        return 0;
    case 1:
    case 2:
        if (*(s32 *)(pvars + 0xC) + weapon_pickup_lifetime < net_time[0]) {
            moby_set_state(moby, 4, -1);
            if (pickup_expire_event_pending((s32)moby) == 0) {
                pickup_send_expire_event((s32)moby);
            }
            return 0;
        }
        for (i = 0; i < 8; i++) {
            player = mp_player_objects[i];
            if (player != 0 && vec_distance_squared(player + 0xA0, moby + 0x10) < weapon_pickup_radius
                && (weapon_pickup_player_can_collect(player, moby, 1) != 0 || pickup_offers_new_weapon(player, moby) != 0)) {
                pickup_send_take_event((s32)moby, *(s32 *)player);
                break;
            }
        }
        return 0;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (pickup_contents_event_pending((s32)moby) == 0) {
                pickup_send_contents_event(moby);
            }
        }
        return 0;
    }
    return 0;
}
/* localdecomp:end func_L39_00560FC0 */
