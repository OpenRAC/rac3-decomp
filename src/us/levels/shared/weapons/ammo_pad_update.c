#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L40_004142A8 (src/levels/shared/L40_004142A8.c): 0.04 -> 0.0333333; 0.0698132 -> 0.0581776 */
/* localdecomp:start func_L40_00413A70 */
#include "vu0.h"

typedef union AmmoPadCipher {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} AmmoPadCipher;

typedef struct AmmoPadWeaponRow {
    u8 pad0[0x1E];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} AmmoPadWeaponRow;

typedef struct AmmoPadVars {
    f32 f0;
    f32 f4;
    s32 i8;
    u8 *pC;
    u8 b10;
    u8 b11;
    u8 pad12[0x20 - 0x12];
    u8 a20[0x10];
    f32 f30;
} AmmoPadVars;

typedef struct AmmoPadMoby {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 pad31[0x68 - 0x31];
    AmmoPadVars *vars;
    u8 pad6C[0x96 - 0x6C];
    u16 h96;
} AmmoPadMoby;

extern u8 hero_weapon_bits_decode_table_l40_us[];
extern u8 hero_weapon_bits_spare_handle_l40_us[];
extern u32 scramble_key_multiplier_us;
extern AmmoPadWeaponRow D_L40_003C3010[];
__asm__(".extern D_L40_002417C0, 16");
extern u8 *D_L40_002417C0;
extern s32 *D_L40_002412A0;

extern s32 sphere_in_view_mp(void *, s32, f32);
extern s32 pad_linked_light_enabled(u8 *);
extern void func_003BD360(void *);
extern void joint_layer_hook(void *, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern u8 *hero_local_get(s32);
extern s32 hero_weapon_upgraded_mp(u8 *, s32);
extern void moby_play_sound_mp(s32, s32, void *);
extern s32 moby_state_entered(u8 *);
extern void draw_callback2_add(void *, void *);
extern void ammo_pad_draw(u8 *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_00389018(void *, s32, f32);
extern f32 func_003893C8(f32, f32);

/* Steps a moby that waits for a player to claim it: removes itself if a level flag is clear,
 * otherwise tracks the player linked to it, records an encoded value for 15 slots, plays a sound,
 * and animates a glow with draw_callback2_add. */
void weapon_refill_pad_update_mp(AmmoPadMoby *m) {
    AmmoPadVars *v = m->vars;
    vu0_v4 sph;
    s32 r;
    s32 i;
    s32 j;
    u8 *e;

    if (m->h96 < 0x7FFD) {
        m->h96++;
    }
    sph = m->pos;
    sph.w = 2.0f;
    if (sphere_in_view_mp(&sph, 0, (f32)m->b30) == -1) {
        v->i8 = 0;
        return;
    }
    r = pad_linked_light_enabled((u8 *)m);
    switch (m->b20) {
    case 0:
        if (*(s8 *)(D_L40_002417C0 + 0x190) == 0) {
            func_003BD360(m);
            return;
        }
        v->pC = 0;
        if (v->b11 == 0) {
            joint_layer_hook(m, 0, &v->b10);
        }
        moby_set_state(m, 1, -1);
    case 1:
        if (v->pC != 0) {
            if (*(AmmoPadMoby **)(v->pC + 0x2CC) != m) {
                v->pC = 0;
            }
        } else {
            for (i = 0; i < *D_L40_002412A0; i++) {
                e = hero_local_get(i);
                if (e != 0 && *(AmmoPadMoby **)(e + 0x2CC) == m && *(s16 *)(e + 0x2DE) == 0 && r != 0) {
                    if (v->i8 == 0) {
                        v->i8 = 1;
                        for (j = 1; j < 16; j++) {
                            AmmoPadWeaponRow *t;
                            u8 *q;
                            u8 *hk;
                            s16 h;
                            AmmoPadCipher buf;
                            u32 key;
                            s32 k;
                            s32 n;
                            s32 x;
                            s32 ii;
                            u8 *d;

                            if (hero_weapon_upgraded_mp(e, j)) {
                                t = &D_L40_003C3010[D_L40_003C3010[j].b21];
                            } else {
                                t = &D_L40_003C3010[j];
                    }
                    q = (u8 *)(j + (u32)e);
                    q += 0x1A52;
                    hk = q;
                    h = t->h1E;
                    if (*q == 0) {
                        *q = ++hero_weapon_bits_decode_table_l40_us[0];
                    } else {
                        x = *q;
                        *q = hero_weapon_bits_spare_handle_l40_us[0];
                        hero_weapon_bits_spare_handle_l40_us[0] = x;
                    }
                    key = ((u32 *)hero_weapon_bits_decode_table_l40_us)[((u32)hk * scramble_key_multiplier_us) % 418];
                    k = ((u32)q - *q) & 7;
                    buf.h[2] = h;
                    buf.w[0] = (u32)q ^ key;
                    buf.w[1] = ((buf.w[1] & 0xFFFF) | (buf.w[1] << 16)) ^ key;
                    n = *q + 1;
                    d = buf.b;
                    for (ii = 0; ii < 24; ii += 3) {
                        s32 o = ((k + ii) & 7) * 209 + n;
                        hero_weapon_bits_decode_table_l40_us[o] = *d++;
                    }
                }
                moby_play_sound_mp(0, 0, m);
                moby_set_state(m, 2, -1);
                v->pC = e;
                break;
                    }
                } else {
                    v->i8 = 0;
                }
            }
        }
        break;
    case 2:
        if (moby_state_entered((u8 *)m)) {
            v->f0 = 0.0f;
        }
        if (v->f0 < 0.85f) {
            draw_callback2_add(ammo_pad_draw, m);
            func_003BEBF8(&v->f0, 0.85f, 0.0333333351f);
        } else {
            moby_set_state(m, 1, -1);
        }
        break;
    }
    v->f30 = r ? 1.0f : 0.0f;
    func_00389018(v->a20, 2, v->f4);
    v->f4 = func_003893C8(v->f4, 0.0581776462f);
}
/* localdecomp:end func_L40_00413A70 */
