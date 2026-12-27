#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/shared_hero_records.h"
#include "structs/hero_types.h"

extern u8 hero_value_decode_table_us[];

/* localdecomp:start func_L39_0061F5C0 */
typedef struct {
    u8 pad0[0xB];
    s8 unk_0B;
    s16 unk_0C;
    s16 unk_0E;
    s16 unk_10;
    u8 pad12[0x20 - 0x12];
    u8 unk_20;
    s8 unk_21;
    u8 pad22[0x80 - 0x22];
} HeroFireWeaponRow;


extern HeroFireWeaponRow D_L39_0049C950_0061F5C0[];
extern s32 hero_anim_layer_points_us[] __attribute__((section(".sdata")));

extern s32 hero_weapon_upgraded_mp_us(u8 *, s32);
extern void hero_fire_anim_pairs_clear_mp(void *);
extern s32 rand_int_mp_us(s32, s32);
extern void hero_anim_set_mp(void *, s32, s32, s32, f32);
extern void moby_anim_layer_free(s32, void *);
extern HeroFireLayer *moby_anim_layer_add_mp(s32, s32, void *, s32);
extern void moby_anim_layer_set(s32, void *, s32, s32, s32, s32);

/* the weapon table entry of idx (its upgraded row when `hero_weapon_upgraded_mp_us` says so) */
static __inline__ HeroFireWeaponRow *ent_00621D60(HeroFireStartState *o, s32 idx) {
    if (hero_weapon_upgraded_mp_us((u8 *)o, idx)) {
        return &D_L39_0049C950_0061F5C0[((HeroFireWeaponRow *)((u8 *)D_L39_0049C950_0061F5C0 + (idx << 7)))->unk_21];
    }
    return (HeroFireWeaponRow *)((u8 *)D_L39_0049C950_0061F5C0 + (idx << 7));
}

/* A slot of 0 reads as 0. */
static __inline__ u32 Dec_00621D60(u8 *p) {
    HeroFireAnimStartView buf;
    u8 *d;
    s32 x;
    long t;
    s32 i;

    t = *p;
    if (t == 0) {
        x = 0;
    } else {
        s32 m;
        s32 kk;
        s32 n = *p;
        m = n + 1;
        kk = ((s32)p - n) & 7;
        d = buf.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((kk + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)p;
        buf.w[1] ^= buf.w[0];
        x = buf.w[1];
    }
    return x;
}

/* A slot of 0 reads as 0. */
static __inline__ u32 DecB_00621D60(u8 *p) {
    HeroFireAnimStartView buf;
    u32 z;

    if (*p == 0) {
        z = 0;
    } else {
        s32 n = *p;
        s32 m = n + 1;
        s32 kk = ((s32)p - n) & 7;
        u8 *d = buf.b;
        s32 i;
        for (i = 0; i < 40; i += 5) {
            *d++ = hero_value_decode_table_us[m + ((kk + i) & 7) * 255];
        }
        buf.w[0] ^= (u32)p;
        buf.w[1] ^= buf.w[0];
        z = buf.w[1];
    }
    return z;
}

/* A slot of 0 reads as 0. */
static __inline__ u32 DecC_00621D60(u8 *p2) {
    HeroFireAnimStartView buf;
    u32 r;

    if (*p2 == 0) {
        r = 0;
    } else {
        u32 aa;
        u32 bb;
        s32 n = *p2;
        s32 m = n + 1;
        s32 kk = ((u32)p2 - n) & 7;
        u8 *d = buf.b;
        s32 i;
        for (i = 0; i < 24; i += 3) {
            *d++ = hero_value_decode_table_us[m + ((kk + i) & 7) * 255];
        }
        aa = buf.w[0] ^ (u32)p2;
        bb = buf.w[1] ^ aa;
        buf.w[0] = aa;
        buf.w[1] = (bb >> 16) / (((bb ^ (bb >> 16)) << 16) + 1);
        r = buf.b[4];
    }
    return r;
}

/* Starts the firing animation of an item (-1 means the held one) from its weapon table row: on
   the whole body when the hero is standing freely, otherwise layered on the upper body, on a
   second layer too for one item kind. */
void hero_fire_anim_start_mp_us(struct GetStateRecord *self, s32 idx) {
    HeroFireStartState *o = self;
    s32 stk;
    s32 x;
    s32 z;
    s32 a;
    s32 b;
    s32 h12;
    s32 h14;
    s32 k;

    if (idx == -1) {
        s32 r;
        if (o->unk_474 == 2) {
            r = o->item_in_hand;
        } else {
            r = -1;
        }
        idx = r;
    }
    if (idx == -1 || idx == 0) {
        return;
    }
    o->unk_244C = idx;
    h12 = ent_00621D60(o, idx)->unk_0C;
    h14 = ent_00621D60(o, idx)->unk_0E;
    x = Dec_00621D60(&o->unk_19E6);
    if ((x ^ 0xC) == 0 || o->unk_24FD != 0) {
        h14 = ent_00621D60(o, idx)->unk_10;
    }
    o->unk_1A05 = ent_00621D60(o, idx)->unk_20;
    o->firing = 1;
    stk = 0;
    a = -1;
    if (ent_00621D60(o, idx)->unk_0B == 0) {
        a = 9;
        stk = 7;
    } else if (h12 == 0x2E || idx == 2) {
        a = 2;
    } else if (idx == 1) {
        a = 5;
    }
    b = a;
    if (a < 0) {
        b = 11;
    }
    hero_fire_anim_pairs_clear_mp(o);
    o->idle_look_timer = rand_int_mp_us(0x5A, 0x78);
    z = DecB_00621D60(&o->unk_19E6);
    if (z == 0 && o->wading == 0 && o->unk_24FD == 0) {
        o->unk_2448 = h12;
        hero_anim_set_mp(o, h12, stk, 0, (f32)a);
        o->fire_layers_fade = 1;
        return;
    }
    if (h14 == -1) {
        for (k = 0; k < 2; k++) {
            if (o->unk_748[k] != 0) {
                moby_anim_layer_free(o->body_moby, &o->unk_748[k]);
            }
        }
        return;
    }
    for (k = 0; k < 2; k++) {
        HeroFireLayer *q;
        if (k == 1) {
            if ((DecC_00621D60(&o->unk_1A17) ^ 2) != 0) {
                return;
            }
        }
        if (o->unk_748[k] != 0) {
            moby_anim_layer_free(o->body_moby, &o->unk_748[k]);
        }
        q = moby_anim_layer_add_mp(o->body_moby, hero_anim_layer_points_us[k], &o->unk_2580[k * 0x3C0], 0x3C0);
        o->unk_748[k] = q;
        if (q != 0) {
            o->unk_2448 = h14;
            o->fire_layers_fade = 0;
            q->unk_08 = 1.0f;
            moby_anim_layer_set(o->body_moby, q, o->unk_2448, 0, b, 1);
        }
    }
}
/* localdecomp:end func_L39_0061F5C0 */
