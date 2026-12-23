#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006606E0 (src/levels/shared/L39_0065D0A0.c) */
extern u8 hero_value_decode_table_us[];
extern u8 hero_value_decode_table_us[];
extern s32 frame_count_mp_us;

/* localdecomp:start func_L39_0065DE08 */
typedef struct HeroHandSlot {
    /* 0x00 */ u8 b0;
    /* 0x01 */ u8 pad1[7];
    /* 0x08 */ s32 f8;
    /* 0x0C */ u8 padC[0x11 - 0xC];
    /* 0x11 */ u8 b11;
    /* 0x12 */ u8 pad12[0x18 - 0x12];
    /* 0x18 */ s32 f18;
    /* 0x1C */ s32 f1C;
    /* 0x20 */ s32 f20;
    /* 0x24 */ u8 pad24[0x50 - 0x24];
} HeroHandSlot;

typedef struct MpWeaponFireRow {
    /* 0x00 */ u8 pad0[0xB];
    /* 0x0B */ s8 b0B;
    /* 0x0C */ u8 pad0C[0x21 - 0xC];
    /* 0x21 */ s8 b21;
    /* 0x22 */ u8 pad22[0x28 - 0x22];
    /* 0x28 */ f32 f28;
    /* 0x2C */ u8 pad2C[0x80 - 0x2C];
} MpWeaponFireRow;

typedef struct HeroHandFire {
    /* 0x000 */ u8 pad0[0x2F0];
    /* 0x2F0 */ s32 s2F0;
    /* 0x2F4 */ u8 pad2F4[0x320 - 0x2F4];
    /* 0x320 */ s16 h320;
    /* 0x322 */ u8 pad322[0x328 - 0x322];
    /* 0x328 */ f32 f328;
    /* 0x32C */ u8 pad32C[0x458 - 0x32C];
    /* 0x458 */ HeroHandSlot ent[1];
    /* 0x4A8 */ u8 pad4A8[0x628 - 0x4A8];
    /* 0x628 */ f32 f628;
    /* 0x62C */ u8 pad62C[0x14E4 - 0x62C];
    /* 0x14E4 */ s32 s14E4;
    /* 0x14E8 */ u8 pad14E8[0x153C - 0x14E8];
    /* 0x153C */ u8 b153C;
    /* 0x153D */ u8 pad153D[0x19E4 - 0x153D];
    /* 0x19E4 */ u8 b19E4;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 b19E6;
    /* 0x19E7 */ u8 pad19E7[0x1A07 - 0x19E7];
    /* 0x1A07 */ u8 b1A07;
    /* 0x1A08 */ unsigned long q1A08;
    /* 0x1A10 */ u8 pad1A10[0x1A40 - 0x1A10];
    /* 0x1A40 */ u8 b1A40;
    /* 0x1A41 */ u8 pad1A41;
    /* 0x1A42 */ u8 b1A42[1];
    /* 0x1A43 */ u8 pad1A43[0x2488 - 0x1A43];
    /* 0x2488 */ s16 h2488;
    /* 0x248A */ u8 pad248A[0x2534 - 0x248A];
    /* 0x2534 */ void *p2534;
} HeroHandFire;

typedef union HeroFireDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroFireDecodeBuf;

extern u8 hero_value_decode_table_us[];

static inline u32 Dec_006606E0(u8 *q) {
    HeroFireDecodeBuf buf;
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

static inline s32 DecEq_006606E0(u8 *q, s32 v) {
    return Dec_006606E0(q) == v;
}

__asm__(".extern D_L39_002412AC, 16");
extern s32 frame_count_mp_us;
extern u32 mp_menu_frame_count_us;
extern u8 hero_fire_frame_decode_table_us[];
extern u8 hero_fire_frame_spare_handle_us[];
extern MpWeaponFireRow mp_weapon_table_us[];

extern s32 pad_buttons_latest_mp(void *);
extern s32 hero_ammo_mp(void *, s32);
extern s32 hero_ammo_use_mp(void *, s32, s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void gadget_event_add(void *, s32, s32, s32, s32, s32);

static inline HeroHandFire *Slot_006606E0(HeroHandFire *s, s32 i) {
    return (HeroHandFire *)((u8 *)s + i * 0x50);
}

static inline MpWeaponFireRow *TabGet_006606E0(HeroHandFire *s, s32 mode) {
    MpWeaponFireRow *e;
    if (hero_weapon_upgraded_mp((u8 *)s, mode)) {
        e = &mp_weapon_table_us[((MpWeaponFireRow *)((u8 *)mp_weapon_table_us + (mode << 7)))->b21];
    } else {
        e = (MpWeaponFireRow *)((u8 *)mp_weapon_table_us + (mode << 7));
    }
    return e;
}

static inline void Prep_006606E0(u8 *q) {
    s32 t;
    if (*q == 0) {
        *q = ++hero_fire_frame_decode_table_us[0];
    } else {
        t = *q;
        *q = hero_fire_frame_spare_handle_us[0];
        hero_fire_frame_spare_handle_us[0] = t;
    }
}

static inline void SetW_006606E0(u8 *q, s32 v) {
    u8 *hk = q;
    HeroFireDecodeBuf buf;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;

    Prep_006606E0(q);
    key = ((u32 *)hero_fire_frame_decode_table_us)[((u32)hk * mp_menu_frame_count_us) % 0x182];
    k = ((u32)q - *q) & 7;
    buf.w[0] = (u32)q ^ key;
    buf.w[1] = v ^ key;
    m = *q + 1;
    d = buf.b;
    for (i = 0; i < 40; i += 5) {
        hero_fire_frame_decode_table_us[m + ((k + i) & 7) * 0xC1] = *d++;
    }
}

void hero_weapon_trigger_mp(HeroHandFire *s, s32 i) {
    s32 mode = Slot_006606E0(s, i)->ent[0].f20;
    s32 ok;
    s32 f;
    MpWeaponFireRow *t;
    HeroHandFire *e;

    if (i == 0) {
        if (mode != 10 && s->h320 == 0 && s->ent[0].f18 >= 5) {
            ok = 0;
            f = 0;
            if ((s->q1A08 & 0xFFFFFF00000000UL) != 0 ||
                DecEq_006606E0(&s->b19E6, 0x14) || DecEq_006606E0(&s->b19E4, 0x66) ||
                DecEq_006606E0(&s->b19E4, 0x64) || s->h2488 != 0) {
                f = 1;
            }
            if (f == 0 && (pad_buttons_latest_mp(s->p2534) & (e = Slot_006606E0(s, i))->ent[0].f8) != 0) {
                ok = 1;
                if (hero_ammo_mp(s, mode)) {
                    if (e->ent[0].b0 == 0) {
                        e->ent[0].b0 = 1;
                        gadget_event_add(&s->b1A40, 1, -1, -1, 0, 0);
                    }
                } else if (e->ent[0].b0 == 1) {
                    e->ent[0].b0 = 0;
                    gadget_event_add(&s->b1A40, 2, -1, -1, 0, 0);
                }
            } else if (Slot_006606E0(s, i)->ent[0].b0 == 1) {
                Slot_006606E0(s, i)->ent[0].b0 = 0;
                gadget_event_add(&s->b1A40, 2, -1, -1, 0, 0);
            }
            if (f != 0) {
                return;
            }
            if (DecEq_006606E0(&s->b19E4, 0x1D) && s->s2F0 < 0x14) {
                return;
            }
            if (Slot_006606E0(s, i)->ent[0].f18 < 0x17) {
                return;
            }
            if (s->f328 != 0.0f) {
                return;
            }
            if (DecEq_006606E0(&s->b19E4, 0xE) && 25.0f < s->f628 && s->f628 < 35.0f) {
                return;
            }
            if (DecEq_006606E0(&s->b19E4, 0xB) && s->s14E4 == 3 && 10.0f < s->f628 &&
                s->f628 < 20.0f) {
                return;
            }
            if (ok == 0) {
                return;
            }
            t = TabGet_006606E0(s, mode);
            if (t->b0B != 0 ||
                ((DecEq_006606E0(&s->b19E6, 0) || DecEq_006606E0(&s->b19E6, 1) ||
                  DecEq_006606E0(&s->b19E6, 0xC) || DecEq_006606E0(&s->b19E6, 5) ||
                  DecEq_006606E0(&s->b19E6, 0xF) ||
                  (DecEq_006606E0(&s->b19E6, 4) && s->b153C != 0)) &&
                 s->b1A07 == 0) ||
                (DecEq_006606E0(&s->b19E4, 0x22) && 20.0f < s->f628)) {
                t = TabGet_006606E0(s, mode);
                if ((t->b0B == 0 && hero_ammo_mp(s, -1)) || hero_ammo_use_mp(s, -1, 1)) {
                    gadget_event_add(&s->b1A40, 8, -1, -1, 0, 0);
                    t = TabGet_006606E0(s, mode);
                    if (t->b0B == 0) {
                        s->ent[0].b11 = 0x14;
                    }
                } else {
                    gadget_event_add(&s->b1A40, 4, -1, -1, 0, 0);
                }
                t = TabGet_006606E0(s, mode);
                s->f328 = 1.0f / t->f28;
                SetW_006606E0(&s->b1A42[mode], frame_count_mp_us);
            }
        }
    }
}
/* localdecomp:end func_L39_0065DE08 */
