#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"

/*
 * NTSC-U version of `hero_item_switch_mp` in src/levels/shared/hero/hero_shadow_update_mp.c: the
 * 60 Hz timer arguments 50 and 90 (PAL 42, 75).
 */
/* localdecomp:start func_L39_0063DEC8 */
typedef union {
    u8 b[8];
    u16 h[4];
    u32 w[2];
} ItemSwitchValueBuf;

typedef struct {
    /* 0x00 */ u8 pad0[0x34];
    /* 0x34 */ s32 unk_34;
} Q_0063DEC8;


typedef struct {
    u8 pad000[0x2D8];
    s16 magnet_mode;
    u8 pad2DA[0x16];
    s32 state_timer;
    u8 pad2F4[0x83];
    u8 item;
    u8 pad378[0xD8];
    HeroShadowUpdateView pl[2];
    u8 pad4F0[0x250];
    Q_0063DEC8 *unk_740;
    Q_0063DEC8 *unk_744;
    s32 fire_layers;
    u8 pad74C[8];
    s32 unk_754;
    u8 pad758[0x948];
    s32 idle_timer;
    u8 pad10A4[0x1DC];
    u16 look_cam_flags;
    u8 pad1282[0x3E];
    f32 look_cam_range;
    u8 pad12C4[0x60C];
    s32 unk_18D0[2];
    u8 pad18D8[0x10C];
    u8 state;
    u8 pad19E5;
    u8 unk_19E6;
    u8 pad19E7[0x1E];
    u8 unk_1A05;
    u8 pad1A06;
    u8 pending_gadget;
    u8 pad1A08[4];
    u8 no_firing;
    u8 pad1A0D;
    u8 item_select_blocked;
    u8 pad1A0F[3];
    u8 unk_1A12;
    u8 unk_1A13;
    u8 pad1A14[3];
    u8 unk_1A17;
    u8 pad1A18;
    u8 h19[2];
    u8 pad1A1B[4];
    u8 h1F[2];
    u8 pad1A21[4];
    u8 h25[2];
    u8 pad1A27[4];
    u8 h2B[2];
    u8 pad1A2D[4];
    u8 unk_1A31;
    u8 pad1A32[0xE];
    u8 unk_1A40;
    u8 pad1A41[0xABE];
    u8 unk_24FF;
    u8 pad2500[0x1C];
    s32 guise_timer;
    u8 pad2520[0x14];
    ItemSwitchPad *unk_2534;
} MpHeroItemState;


__asm__(".extern D_L39_0024BAC8, 16");
extern u32 mp_menu_frame_count_us;
extern u8 hero_value16_decode_table_us[];
extern u8 hero_value16_spare_handle_us[];
extern u8 hero_value_decode_table_us[];
extern u8 hero_value_spare_handle_us[];
extern u8 hero_weapon_bits_decode_table_us[];
extern struct MpWeaponTable mp_weapon_table_us[];

extern s32 pad_pressed_within(s32, s32, s32, s32);
extern s32 hero_camera_option_active_mp_us(void *);
extern s32 hero_weapon_upgraded_mp_us(void *, s32);
extern s32 timer_tick_byte(void *);
extern void hero_fire_anim_pairs_clear_mp(void *);
extern s32 rand_int_mp_us(s32, s32);
extern void hero_fire_anim_stop_mp(void *);
extern s32 func_L01_00490CF0_0063DEC8(s32);
extern void func_L01_003EC700_0063DEC8(s32);
extern void moby_anim_blend_us(void *, s32, s32, s32);

static __inline__ struct MpWeaponTable *FindE_0063DEC8(MpHeroItemState *s, s32 i) {
    if (hero_weapon_upgraded_mp_us(s, i)) {
        return &mp_weapon_table_us[mp_weapon_table_us[i].mp_weapon_index2];
    }
    return &mp_weapon_table_us[i];
}

/* Store v into the protected variable whose handle byte is *h. The key multiply reads hk, a second
   copy of the handle pointer: retail keeps that copy in its own register (`move $t0, $t2` ahead of the
   *h == 0 test) and uses it for nothing else; see docs/game/protected-values.md. */
static __inline__ void SetA_0063DEC8(u8 *h, u32 v) {
    u8 *hk = h;
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*h == 0) {
        *h = ++hero_value16_decode_table_us[0];
    } else {
        u8 t = *h;
        *h = hero_value16_spare_handle_us[0];
        hero_value16_spare_handle_us[0] = t;
    }
    k = ((u32 *)hero_value16_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 0x182];
    o = ((u32)h - *h) & 7;
    buf.w[0] = (u32)h ^ k;
    buf.w[1] = ((v & 0xFFFF) | (v << 16)) ^ k;
    id = *h + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table_us[((o + i) & 7) * 0xC1 + id] = *p++;
    }
}

static __inline__ void SetAVN_0063DEC8(u8 *h, u32 v) {
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*h == 0) {
        *h = ++hero_value16_decode_table_us[0];
    } else {
        u8 t = *h;
        *h = hero_value16_spare_handle_us[0];
        hero_value16_spare_handle_us[0] = t;
    }
    k = ((u32 *)hero_value16_decode_table_us)[((u32)h * mp_menu_frame_count_us) % 0x182];
    o = ((u32)h - *h) & 7;
    buf.w[0] = (u32)h ^ k;
    buf.w[1] = ((v & 0xFFFF) | (v << 16)) ^ k;
    id = *h + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table_us[((o + i) & 7) * 0xC1 + id] = *p++;
    }
}

/* Store 0: retail's zero stores keep no second copy of h. */
static __inline__ void ClrA_0063DEC8(u8 *hp) {
    u8 *h = hp;
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*h == 0) {
        *h = ++hero_value16_decode_table_us[0];
    } else {
        u8 t = *h;
        *h = hero_value16_spare_handle_us[0];
        hero_value16_spare_handle_us[0] = t;
    }
    k = ((u32 *)hero_value16_decode_table_us)[((u32)h * mp_menu_frame_count_us) % 0x182];
    o = ((u32)h - *h) & 7;
    buf.w[1] = k;
    buf.w[0] = (u32)h ^ k;
    id = *h + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value16_decode_table_us[((o + i) & 7) * 0xC1 + id] = *p++;
    }
}

/* Store v into the protected variable whose handle byte is *h. The key multiply reads hk, a second
   copy of the handle pointer: retail keeps that copy in its own register (`move $t0, $t2` ahead of the
   *h == 0 test) and uses it for nothing else; see docs/game/protected-values.md. */
static __inline__ void SetB3_0063DEC8(u8 *h, u32 v) {
    u8 *hk = h;
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*h == 0) {
        *h = ++hero_value_decode_table_us[0];
    } else {
        u8 t = *h;
        *h = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
    k = ((u32 *)hero_value_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 0x1FE];
    o = ((u32)h - *h) & 7;
    buf.w[0] = (u32)h ^ k;
    buf.w[1] = ((v & 0xFFFF) | (v << 16)) ^ k;
    id = *h + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[id + ((o + i) & 7) * 0xFF] = *p++;
    }
}

/* Store 0: retail's zero stores keep no second copy of h. */
static __inline__ void ClrB3_0063DEC8(u8 *h) {
    ItemSwitchValueBuf buf;
    u32 k;
    s32 o;
    s32 id;
    s32 i;
    u8 *p;

    if (*h == 0) {
        *h = ++hero_value_decode_table_us[0];
    } else {
        u8 t = *h;
        *h = hero_value_spare_handle_us[0];
        hero_value_spare_handle_us[0] = t;
    }
    k = ((u32 *)hero_value_decode_table_us)[((u32)h * mp_menu_frame_count_us) % 0x1FE];
    o = ((u32)h - *h) & 7;
    buf.w[1] = k;
    buf.w[0] = (u32)h ^ k;
    id = *h + 1;
    p = buf.b;
    for (i = 0; i < 24; i += 3) {
        hero_value_decode_table_us[id + ((o + i) & 7) * 0xFF] = *p++;
    }
}

static __inline__ u32 GetA_0063DEC8(u8 *q) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value16_decode_table_us[((k + i) & 7) * 0xC1 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}


static __inline__ u32 GetB3_0063DEC8(u8 *q) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 0xFF];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.w[1];
}

static __inline__ u32 GetB3b_0063DEC8(u8 *q) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 0xFF];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.b[4];
}

static __inline__ u32 GetB5_0063DEC8(u8 *q) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        *d++ = hero_value_decode_table_us[m + ((k + i) & 7) * 255];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = b;
    return b;
}

static __inline__ u32 GetC_0063DEC8(u8 *q) {
    ItemSwitchValueBuf buf;
    u32 a;
    u32 b;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    if (*q == 0) {
        return 0;
    }
    n = *q;
    k = ((u32)q - n) & 7;
    m = n + 1;
    d = buf.b;
    for (i = 0; i < 24; i += 3) {
        *d++ = hero_weapon_bits_decode_table_us[((k + i) & 7) * 0xD1 + m];
    }
    a = buf.w[0] ^ (u32)q;
    b = buf.w[1] ^ a;
    buf.w[0] = a;
    buf.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return buf.h[2];
}

static __inline__ s32 EqA_0063DEC8(u8 *q, u32 v) { return GetA_0063DEC8(q) == v; }
static __inline__ s32 EqB3_0063DEC8(u8 *q, u32 v) { return GetB3_0063DEC8(q) == v; }
static __inline__ s32 EqB5_0063DEC8(u8 *q, u32 v) { return GetB5_0063DEC8(q) == v; }
static __inline__ s32 EqC_0063DEC8(u8 *q, u32 v) { return GetC_0063DEC8(q) == v; }

static __inline__ void CopyA_0063DEC8(u8 *d, u8 *src) {
    u8 *q = src;

    SetA_0063DEC8(d, GetA_0063DEC8(q));
}

static __inline__ u32 Map_0063DEC8(u32 v) {
    if (v == 0x19) {
        return 0;
    }
    return v;
}

static __inline__ s32 Mode_0063DEC8(MpHeroItemState *s) {
    if (s->pl[0].unk_24 == 2) {
        return s->pl[0].unk_28;
    }
    return -1;
}

static __inline__ s32 IsMode_0063DEC8(s32 m) {
    if (m == 6 || m == 12) {
        return 1;
    }
    return 0;
}

/*
 * Item switching for one of the hero's two slots (0 hand, 1 the other, which probably holds
 * boots): takes requests from the pad, the game and the pending handles, and when the item changes
 * resets aim, animations and the slot state.
 */
void hero_item_switch_mp_us(MpHeroItemState *s, s32 b) {
    s32 f, g;
    u32 t, v, x1, x2, y, z;
    u32 w1, w2, w3, w4, w5, w6;
    s32 c;
    struct MpWeaponTable *e;

    if (b == 0 && s->item_select_blocked != 0 && s->pl[0].unk_28 != 10) {
        s->unk_1A12 = 1;
    }
    if (s->no_firing != 0 && b == 0 && (s->unk_1A12 == 0 || s->pl[0].unk_28 == 10)) {
        s->unk_1A12 = 0;
        return;
    }
    f = 0;
    if (pad_pressed_within(0x80, 3, 0, (s32)s->unk_2534) == 0 && s->unk_1A12 == 0) {
        goto L9D0;
    }
    if (b != 0) {
        goto F30;
    }
    w1 = s->pl[0].unk_28;
    if (w1 == 10) {
        goto L9D0;
    }
    if (s->unk_1A13 != 0) {
        goto L9D0;
    }
    if (s->unk_1A12 != 0 && w1 != 0) {
        SetA_0063DEC8(&s->h25[b], w1);
    }
    { u32 st = 10; SetA_0063DEC8(&s->h1F[b], st); }
    f = 1;
L9D0:
    if (b != 0) {
        goto F34;
    }
    if (s->unk_1A13 == 0) {
        goto LCDC;
    }
    if (s->pl[0].unk_28 == 0xB) {
        goto LCD0;
    }
    if (EqA_0063DEC8(&s->h1F[0], 0xB)) {
        goto LCD0;
    }
    if (EqB5_0063DEC8(&s->unk_19E6, 0x14)) {
        goto LCD0;
    }
    w2 = s->pl[0].unk_28;
    if (w2 != 0) {
        SetA_0063DEC8(&s->h25[0], w2);
    }
    { u32 st = 0xB; SetA_0063DEC8(&s->h1F[0], st); }
    f = 1;
LCD0:
    if (s->unk_1A13 != 0) {
        goto F34;
    }
LCDC:
    t = s->unk_2534->unk_1A4;
    if (!(t & 0x20)) {
        if (!(t & 8)) {
            goto F34;
        }
        if (hero_camera_option_active_mp_us(s) == 0) {
            goto F34;
        }
    }
    if (s->item_select_blocked != 0) {
        goto F34;
    }
    if (EqB5_0063DEC8(&s->state, 0x13) && s->state_timer < 8) {
        goto F34;
    }
    if (EqB5_0063DEC8(&s->state, 0x14)) {
        goto F30;
    }
    w3 = s->unk_18D0[b];
    if (s->pl[0].unk_28 == w3) {
        goto F34;
    }
    if (w3 == 0) {
        goto F34;
    }
    SetA_0063DEC8(&s->h1F[b], w3);
    f = 1;
F30:
F34:
    if (b != 1) {
        goto L17B0;
    }
    if (s->item == 0) {
        goto L12C0;
    }
    c = GetC_0063DEC8(&s->unk_1A40);
    if ((((u32)c >> 14) & 1) == 0) {
        goto L12B4;
    }
    if (s->unk_18D0[1] == 0xE && s->pl[b].unk_28 != 0) {
        goto L12B8;
    }
    { u32 st = 0xE; SetA_0063DEC8(&s->h19[1], st); }
    w4 = s->pl[b].unk_28;
    if (w4 != 0) {
        SetA_0063DEC8(&s->h25[b], w4);
    } else {
        u32 st = 0x19;
        SetA_0063DEC8(&s->h25[b], st);
    }
    goto L17B0;
L12B4:
L12B8:
    if (s->item != 0) {
        goto L162C;
    }
L12C0:
    c = GetC_0063DEC8(&s->unk_1A40);
    if ((s16)c >= 0) {
        goto L162C;
    }
    if (s->unk_18D0[1] == 0xF && s->pl[b].unk_28 != 0) {
        goto L162C;
    }
    { u32 st = 0xF; SetA_0063DEC8(&s->h19[1], st); }
    w5 = s->pl[b].unk_28;
    if (w5 != 0) {
        SetA_0063DEC8(&s->h25[b], w5);
    } else {
        u32 st = 0x19;
        SetA_0063DEC8(&s->h25[b], st);
    }
    goto L17B0;
L162C:
    if (s->magnet_mode != 0) {
        goto L17B0;
    }
    if (s->pl[1].unk_28 != 0xE) {
        goto L17B0;
    }
    if (GetA_0063DEC8(&s->h25[1]) != 0) {
        { u32 st = 1; SetA_0063DEC8(&s->h2B[1], st); }
    }
L17B0:
    if (GetA_0063DEC8(&s->h2B[b]) == 0) {
        goto L20B8;
    }
    ClrA_0063DEC8(&s->h2B[b]);
    if (GetA_0063DEC8(&s->h25[b]) == 0) {
        goto L20B8;
    }
    w6 = s->pl[b].unk_28;
    if (GetA_0063DEC8(&s->h25[b]) == w6) {
        goto L20B8;
    }
    if (EqA_0063DEC8(&s->h25[b], 0x19)) {
        goto L1CEC;
    }
    if (EqA_0063DEC8(&s->h25[b], 0xA)) {
        goto L1CEC;
    }
    y = GetA_0063DEC8(&s->h25[b]);
    c = GetC_0063DEC8(&s->unk_1A40);
    if (!((((s16)c) >> y) & 1)) {
        goto L20B8;
    }
L1CEC:
    v = Map_0063DEC8(GetA_0063DEC8(&s->h25[b]));
    if (!EqA_0063DEC8(&s->h25[b], 0xA)) {
        s->unk_18D0[b] = v;
    }
    SetAVN_0063DEC8(&s->h1F[b], v);
    ClrA_0063DEC8(&s->h25[b]);
    if (b == 0) {
        z = GetA_0063DEC8(&s->h1F[0]);
        e = FindE_0063DEC8(s, z);
        e->unk_1C = 0x20;
    }
    f = 1;
L20B8:
    if (b != 0) {
        goto L2630;
    }
    if (s->guise_timer == 0) {
        goto L2630;
    }
    if (f == 0) {
        if (GetA_0063DEC8(&s->h19[0]) == 0) {
            goto L2630;
        }
        x1 = GetA_0063DEC8(&s->h1F[b]);
        if (GetA_0063DEC8(&s->h19[b]) == x1) {
            goto L2630;
        }
    }
    if (EqA_0063DEC8(&s->h1F[b], 0xB)) {
        goto L2630;
    }
    if (EqA_0063DEC8(&s->h1F[b], 0xA)) {
        goto L2630;
    }
    f = 0;
    ClrA_0063DEC8(&s->h1F[b]);
    ClrB3_0063DEC8(&s->unk_1A31);
    ClrA_0063DEC8(&s->h19[b]);
L2630:
    g = 0;
    if (GetA_0063DEC8(&s->h19[b]) == 0) {
        goto L2E78;
    }
    x2 = GetA_0063DEC8(&s->h1F[b]);
    if (GetA_0063DEC8(&s->h19[b]) == x2) {
        goto L2DB0;
    }
    if (b == 1) {
        y = GetA_0063DEC8(&s->h25[1]);
    }
    if (EqA_0063DEC8(&s->h19[b], 0x19)) {
        ClrA_0063DEC8(&s->h1F[b]);
        s->unk_18D0[b] = 0;
        goto L2DA4;
    }
    if (b == 0 && s->unk_18D0[0] != 0) {
        y = GetA_0063DEC8(&s->h19[0]);
    }
    CopyA_0063DEC8(&s->h1F[b], &s->h19[b]);
    s->unk_18D0[b] = GetA_0063DEC8(&s->h1F[b]);
    if (b != 0) {
        goto L2DA4;
    }
    z = GetA_0063DEC8(&s->h1F[0]);
    e = FindE_0063DEC8(s, z);
    e->unk_1C = 0x20;
L2DA4:
    f = 1;
    g = 1;
    goto L2E74;
L2DB0:
    ClrA_0063DEC8(&s->h19[b]);
L2E74:
L2E78:
    if (s->pl[b].unk_1C == 2) {
        f = 0;
    }
    if (s->pl[b].unk_1C == 1) {
        if (s->pl[b].unk_19 == 0) {
            s->pl[b].unk_19 = s->pl[b].unk_1D;
        }
    }
    if (timer_tick_byte(&s->pl[b].unk_19) == 0) {
        if (s->unk_1A13 != 0 && s->pending_gadget != 0 && IsMode_0063DEC8(Mode_0063DEC8(s))) {
            if (s->fire_layers != 0) {
                s->unk_754 = 1;
            }
            s->unk_24FF = 1;
            s->pending_gadget = 0;
            s->unk_1A05 = 0;
            s->pl[b].unk_19 = 0;
        } else {
            f = 0;
        }
    }
L2F44:
    if (b != 0) {
        goto L3474;
    }
    if (f == 0) {
        goto L30BC;
    }
    SetB3_0063DEC8(&s->unk_1A31, GetA_0063DEC8(&s->h1F[0]));
    f = 0;
L30BC:
    if (GetB3_0063DEC8(&s->unk_1A31) == 0) {
        goto L3474;
    }
    z = GetB3_0063DEC8(&s->unk_1A31);
    z = FindE_0063DEC8(s, z)->primary;
    if (func_L01_00490CF0_0063DEC8(z) == 0) {
        func_L01_003EC700_0063DEC8(z);
        goto L3474;
    }
    SetA_0063DEC8(&s->h1F[b], GetB3_0063DEC8(&s->unk_1A31));
    ClrB3_0063DEC8(&s->unk_1A31);
    f = 1;
L3474:
    if (f != 0) {
        s->pl[b].unk_20 = 3;
        hero_fire_anim_pairs_clear_mp(s);
        s->idle_timer = rand_int_mp_us(50, 90);
        if (s->pending_gadget != 0) {
            hero_fire_anim_stop_mp(s);
        }
        if (b == 0) {
            switch (GetA_0063DEC8(&s->h1F[0])) {
            case 3:
                s->look_cam_range = 200.0f;
                break;
            case 4:
                s->look_cam_range = 120.0f;
                break;
            case 1:
                s->look_cam_range = 35.0f;
                break;
            case 2:
                s->look_cam_range = 30.0f;
                break;
            case 10:
            case 11:
                s->look_cam_range = 0.0f;
                break;
            default:
                s->look_cam_range = 20.0f;
                break;
            }
            s->look_cam_flags &= 0xFFDF;
        }
        s->pl[b].unk_1A = 0;
        ClrA_0063DEC8(&s->h19[b]);
        s->unk_1A12 = 0;
        z = GetA_0063DEC8(&s->h1F[b]);
        if (b == 0) {
            e = FindE_0063DEC8(s, z);
            if (e->tag != GetB3b_0063DEC8(&s->unk_1A17)) {
                if (s->unk_740 != 0) {
                    s->unk_740->unk_34 = 1;
                }
                if (s->unk_744 != 0) {
                    s->unk_744->unk_34 = 1;
                }
            }
        }
        if (s->pl[b].moby != 0 && s->pl[b].moby->unk_24->unk_0C >= 3) {
            moby_anim_blend_us(s->pl[b].moby, 2, 0, 2);
        }
        if (s->pl[b].moby2 != 0 && b != 3 && s->pl[b].moby2->unk_24->unk_0C >= 3) {
            moby_anim_blend_us(s->pl[b].moby2, 2, 0, 2);
        }
        s->pl[b].unk_24 = 3;
    } else if (g != 0) {
        ClrA_0063DEC8(&s->h1F[b]);
    }
}
/* localdecomp:end func_L39_0063DEC8 */
