#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_weapons.h"
#include "structs/hero_types.h"

extern u8 hero_value_decode_table_us[];
extern s32 frame_count_mp_us;

/* localdecomp:start func_L39_0065DE08 */


typedef union HeroFireDecodeBuf {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} HeroFireDecodeBuf;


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
extern u32 mp_menu_frame_count_us;
extern u8 hero_fire_frame_decode_table_us[];
extern u8 hero_fire_frame_spare_handle_us[];
extern struct MpWeaponTable mp_weapon_table_us[];

extern s32 pad_buttons_latest_mp(void *);
extern s32 hero_ammo_mp(void *, s32);
extern s32 hero_ammo_use_mp(void *, s32, s32);
extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void gadget_event_add_us(void *, s32, s32, s32, s32, s32);

static inline HeroHandFire *Slot_006606E0(HeroHandFire *s, s32 i) {
    return (HeroHandFire *)((u8 *)s + i * 0x50);
}

static inline struct MpWeaponTable *TabGet_006606E0(HeroHandFire *s, s32 mode) {
    struct MpWeaponTable *e;
    if (hero_weapon_upgraded_mp_us((u8 *)s, mode)) {
        e = &mp_weapon_table_us[((struct MpWeaponTable *)((u8 *)mp_weapon_table_us + (mode << 7)))->mp_weapon_index2];
    } else {
        e = (struct MpWeaponTable *)((u8 *)mp_weapon_table_us + (mode << 7));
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

/* Handles the fire button of the weapon in hand slot 0 (nothing happens for other slots, or for
   weapon 10): tracks press and release, and when the hero's state allows it, fires the shot or
   signals a dry fire, starts the cooldown and records the frame it was fired. */
void hero_weapon_trigger_mp_us(HeroHandFire *s, s32 i) {
    s32 mode = Slot_006606E0(s, i)->ent[0].unk_20;
    s32 ok;
    s32 f;
    struct MpWeaponTable *t;
    HeroHandFire *e;

    if (i == 0) {
        if (mode != 10 && s->unk_320 == 0 && s->ent[0].unk_18 >= 5) {
            ok = 0;
            f = 0;
            if ((s->unk_1A08 & 0xFFFFFF00000000UL) != 0 ||
                DecEq_006606E0(&s->unk_19E6, 0x14) || DecEq_006606E0(&s->unk_19E4, 0x66) ||
                DecEq_006606E0(&s->unk_19E4, 0x64) || s->unk_2488 != 0) {
                f = 1;
            }
            if (f == 0 && (pad_buttons_latest_mp(s->unk_2534) & (e = Slot_006606E0(s, i))->ent[0].unk_08) != 0) {
                ok = 1;
                if (hero_ammo_mp(s, mode)) {
                    if (e->ent[0].unk_00 == 0) {
                        e->ent[0].unk_00 = 1;
                        gadget_event_add_us(&s->queue, 1, -1, -1, 0, 0);
                    }
                } else if (e->ent[0].unk_00 == 1) {
                    e->ent[0].unk_00 = 0;
                    gadget_event_add_us(&s->queue, 2, -1, -1, 0, 0);
                }
            } else if (Slot_006606E0(s, i)->ent[0].unk_00 == 1) {
                Slot_006606E0(s, i)->ent[0].unk_00 = 0;
                gadget_event_add_us(&s->queue, 2, -1, -1, 0, 0);
            }
            if (f != 0) {
                return;
            }
            if (DecEq_006606E0(&s->unk_19E4, 0x1D) && s->unk_2F0 < 0x14) {
                return;
            }
            if (Slot_006606E0(s, i)->ent[0].unk_18 < 0x17) {
                return;
            }
            if (s->unk_328 != 0.0f) {
                return;
            }
            if (DecEq_006606E0(&s->unk_19E4, 0xE) && 25.0f < s->unk_628 && s->unk_628 < 35.0f) {
                return;
            }
            if (DecEq_006606E0(&s->unk_19E4, 0xB) && s->unk_14E4 == 3 && 10.0f < s->unk_628 &&
                s->unk_628 < 20.0f) {
                return;
            }
            if (ok == 0) {
                return;
            }
            t = TabGet_006606E0(s, mode);
            if (t->tag != 0 ||
                ((DecEq_006606E0(&s->unk_19E6, 0) || DecEq_006606E0(&s->unk_19E6, 1) ||
                  DecEq_006606E0(&s->unk_19E6, 0xC) || DecEq_006606E0(&s->unk_19E6, 5) ||
                  DecEq_006606E0(&s->unk_19E6, 0xF) ||
                  (DecEq_006606E0(&s->unk_19E6, 4) && s->unk_153C != 0)) &&
                 s->unk_1A07 == 0) ||
                (DecEq_006606E0(&s->unk_19E4, 0x22) && 20.0f < s->unk_628)) {
                t = TabGet_006606E0(s, mode);
                if ((t->tag == 0 && hero_ammo_mp(s, -1)) || hero_ammo_use_mp(s, -1, 1)) {
                    gadget_event_add_us(&s->queue, 8, -1, -1, 0, 0);
                    t = TabGet_006606E0(s, mode);
                    if (t->tag == 0) {
                        s->ent[0].unk_11 = 0x14;
                    }
                } else {
                    gadget_event_add_us(&s->queue, 4, -1, -1, 0, 0);
                }
                t = TabGet_006606E0(s, mode);
                s->unk_328 = 1.0f / t->rate;
                SetW_006606E0(&s->unk_1A42[mode], frame_count_mp_us);
            }
        }
    }
}
/* localdecomp:end func_L39_0065DE08 */
