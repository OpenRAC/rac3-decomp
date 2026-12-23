#include "common.h"

/* localdecomp:start func_L40_004142A8 */
#include "vu0.h"

typedef union Buf_004142A8 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_004142A8;

typedef struct Ent_004142A8 {
    u8 pad0[0x1E];
    s16 full_ammo;
    u8 pad20;
    s8 upgrade_row;
    u8 pad22[0x80 - 0x22];
} Ent_004142A8;

typedef struct Vars_004142A8 {
    f32 ring_size;
    f32 angle;
    s32 refilled;
    u8 *hero;
    u8 b10;
    u8 b11;
    u8 pad12[0x20 - 0x12];
    u8 a20[0x10];
    f32 f30;
} Vars_004142A8;

typedef struct Moby_004142A8 {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x30 - 0x21];
    u8 b30;
    u8 pad31[0x68 - 0x31];
    Vars_004142A8 *vars;
    u8 pad6C[0x96 - 0x6C];
    u16 h96;
} Moby_004142A8;

extern u8 D_L40_003AA040[];
extern u8 D_L40_003AA041[];
extern u32 D_L40_00247EC8;
extern Ent_004142A8 D_L40_003C2ED0[];
__asm__(".extern D_L40_00241640, 16");
extern u8 *D_L40_00241640;
extern s32 *D_L40_00241120;

extern s32 func_L39_005BE900(void *, s32, f32);
extern s32 func_L40_00414268(u8 *);
extern void func_003C2880(void *);
extern void func_L01_0043A430(void *, s32, void *);
extern void func_L01_004450F0(void *, s32, s32);
extern u8 *func_L39_0061BF38(s32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern void func_L39_005F33E0(s32, s32, void *);
extern s32 func_L01_004561B8(u8 *);
extern void func_L01_00404808(void *, void *);
extern void func_L40_004146C8(u8 *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_0038D750(void *, s32, f32);
extern f32 func_0038DB00(f32, f32);

/* ammo_pad_update: Moby update of a pad that refills the weapons of a player standing on it (a guess from the loop over 15 weapons that writes their scrambled count at hero +0x1A52 + weapon).
 * State 0 boots it (removed when the game setting at D_L40_00241640 +0x190 is 0), state 1 waits for a local hero that holds it (+0x2CC), is alive (+0x2DE) while the linked light is on, then gives every weapon
 * its full amount (upgraded weapons use the upgrade's row) and goes to state 2; state 2 grows the ring (pVar +0x0 to 0.85) and draws it, then back to state 1.
 * @param m the pad moby.
 */
void func_L40_004142A8(Moby_004142A8 *moby) {
    Vars_004142A8 *pvar = moby->vars;
    vu0_v4 sphere;
    s32 enabled;
    s32 i;
    s32 weapon;
    u8 *hero;

    if (moby->h96 < 0x7FFD) {
        moby->h96++;
    }
    sphere = moby->pos;
    sphere.w = 2.0f;
    if (func_L39_005BE900(&sphere, 0, (f32)moby->b30) == -1) {
        pvar->refilled = 0;
        return;
    }
    enabled = func_L40_00414268((u8 *)moby);
    switch (moby->b20) {
    case 0:
        if (*(s8 *)(D_L40_00241640 + 0x190) == 0) {
            func_003C2880(moby);
            return;
        }
        pvar->hero = 0;
        if (pvar->b11 == 0) {
            func_L01_0043A430(moby, 0, &pvar->b10);
        }
        func_L01_004450F0(moby, 1, -1);
    case 1:
        if (pvar->hero != 0) {
            if (*(Moby_004142A8 **)(pvar->hero + 0x2CC) != moby) {
                pvar->hero = 0;
            }
        } else {
            for (i = 0; i < *D_L40_00241120; i++) {
                hero = func_L39_0061BF38(i);
                if (hero != 0 && *(Moby_004142A8 **)(hero + 0x2CC) == moby && *(s16 *)(hero + 0x2DE) == 0 && enabled != 0) {
                    if (pvar->refilled == 0) {
                        pvar->refilled = 1;
                        for (weapon = 1; weapon < 16; weapon++) {
                            Ent_004142A8 *weapon_row;
                            u8 *ammo_field;
                            u8 *ammo_address;
                            s16 full_ammo;
                            Buf_004142A8 cipher;
                            u32 key;
                            s32 phase;
                            s32 base;
                            s32 x;
                            s32 byte_index;
                            u8 *out;

                            if (func_L39_00648AE0(hero, weapon)) {
                                weapon_row = &D_L40_003C2ED0[D_L40_003C2ED0[weapon].upgrade_row];
                            } else {
                                weapon_row = &D_L40_003C2ED0[weapon];
                    }
                    ammo_field = (u8 *)(weapon + (u32)hero);
                    ammo_field += 0x1A52;
                    ammo_address = ammo_field;
                    full_ammo = weapon_row->full_ammo;
                    if (*ammo_field == 0) {
                        *ammo_field = ++D_L40_003AA040[0];
                    } else {
                        x = *ammo_field;
                        *ammo_field = D_L40_003AA041[0];
                        D_L40_003AA041[0] = x;
                    }
                    key = ((u32 *)D_L40_003AA040)[((u32)ammo_address * D_L40_00247EC8) % 418];
                    phase = ((u32)ammo_field - *ammo_field) & 7;
                    cipher.h[2] = full_ammo;
                    cipher.w[0] = (u32)ammo_field ^ key;
                    cipher.w[1] = ((cipher.w[1] & 0xFFFF) | (cipher.w[1] << 16)) ^ key;
                    base = *ammo_field + 1;
                    out = cipher.b;
                    for (byte_index = 0; byte_index < 24; byte_index += 3) {
                        s32 table_offset = ((phase + byte_index) & 7) * 209 + base;
                        D_L40_003AA040[table_offset] = *out++;
                    }
                }
                func_L39_005F33E0(0, 0, moby);
                func_L01_004450F0(moby, 2, -1);
                pvar->hero = hero;
                break;
                    }
                } else {
                    pvar->refilled = 0;
                }
            }
        }
        break;
    case 2:
        if (func_L01_004561B8((u8 *)moby)) {
            pvar->ring_size = 0.0f;
        }
        if (pvar->ring_size < 0.85f) {
            func_L01_00404808(func_L40_004146C8, moby);
            func_003C4138(&pvar->ring_size, 0.85f, 0.040000003f);
        } else {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    }
    pvar->f30 = enabled ? 1.0f : 0.0f;
    func_0038D750(pvar->a20, 2, pvar->angle);
    pvar->angle = func_0038DB00(pvar->angle, 0.06981318f);
}
/* localdecomp:end func_L40_004142A8 */

/* localdecomp:start func_L40_004146C8 */
typedef struct {
    f32 x, y, z, w;
} V4_004146C8 __attribute__((aligned(16)));

typedef struct {
    f32 u, v;
} UV_004146C8;

typedef struct {
    V4_004146C8 pos[4];
    u32 col[4];
    UV_004146C8 uv[4];
    unsigned long a70;
    unsigned long a78;
    unsigned long a80;
    unsigned long a88;
} Q_004146C8;

typedef int U128_004146C8 __attribute__((mode(TI)));
extern void func_0038D570(void *, void *);
extern void func_0038D308(void *, void *);
extern s32 func_0038DBD8(s32, s32, f32);
extern unsigned long func_L39_00589890(s32);
extern void func_L04_0041AE18(void *, s32, void *, s32, void *);

__asm__(".extern D_L40_002474C0, 4");
__asm__(".extern D_L40_002474C4, 4");
__asm__(".extern D_L40_002474C8, 4");
__asm__(".extern D_L40_002474CC, 4");
__asm__(".extern D_L40_002474D0, 4");
__asm__(".extern D_L40_00247500, 4");
__asm__(".extern D_L40_00247508, 4");
extern s32 D_L40_002474C0;
extern s32 D_L40_002474C4;
extern s32 D_L40_002474C8;
extern s32 D_L40_002474CC;
extern s32 D_L40_002474D0;
__asm__(".extern D_L40_002474D8, 8");
__asm__(".extern D_L40_002474E0, 8");
extern u32 D_L40_002474D8[] __attribute__((section(".sdata")));
extern UV_004146C8 D_L40_002474E0[] __attribute__((section(".sdata")));
extern f32 D_L40_00247500;
extern f32 D_L40_00247508;
extern f32 D_L40_00247ED8;

/* Returns x, raised to lo when it is below it. */
static __inline__ f32 max_004146C8(f32 x, f32 minimum) {
    if (x < minimum) {
        x = minimum;
    }
    return x;
}

/* from func_L40_00435388 (L40_00434DA8.c): the same code with this function's data */
/* ammo_pad_draw: Draw callback of the pad: builds four textured quads around the pad's position (a ring that grows and fades with pVar +0x0) and sends them with func_L04_0041AE18.
 * @param a0 the pad moby.
 */
void func_L40_004146C8(u8 *moby) {
    Q_004146C8 quads[4];
    V4_004146C8 matrix[4];
    V4_004146C8 ring_matrix[3];
    V4_004146C8 rotation;
    f32 *ring = *(f32 **)(moby + 0x68);
    f32 fade, flare, overshoot, start_fraction;
    s32 quad;

    func_0038D570(matrix, moby + 0xC0);
    matrix[3] = *(V4_004146C8 *)(moby + 0x10);
    for (quad = 0; quad < 4; quad++) {
        quads[quad].a78 = func_L39_00589890(D_L40_002474D0);
        quads[quad].a80 = 0xFF9000000260UL;
        quads[quad].a70 = 0;
        quads[quad].a88 = (long)D_L40_002474C0 | ((long)D_L40_002474C4 << 2) | ((long)D_L40_002474C8 << 4) |
                    ((long)D_L40_002474CC << 6) | 0x8000000000UL;
    }

    fade = (0.85f - *ring) * 2.0f;
    flare = 0.15f;
    if (fade > 1.0f) {
        fade = 1.0f;
    } else if (fade < 0.0f) {
        fade = 0.0f;
    }
    if (*ring < 1.15f) {
        overshoot = max_004146C8(1.15f - *ring, 0.0f);
        start_fraction = max_004146C8((0.2f - *ring) / 0.2f, 0.0f);
        D_L40_00247ED8 = start_fraction;
        flare = overshoot + 0.15f;
    }

    {
        s32 i, j;
        f32 x;

        for (i = 0; i < 4; i++) {
            for (j = 0; j < 4; j++) {
                quads[i].uv[j].u = D_L40_002474E0[j].u;
                quads[i].uv[j].v = D_L40_002474E0[j].v;
                quads[i].col[j] = D_L40_002474D8[i != 0];
                quads[i].col[j] = func_0038DBD8(quads[i].col[j] & 0xFFFFFF, quads[i].col[j], fade);
                __asm__("sqc2 $vf0, %0" : "=m"(*(U128_004146C8 *)&quads[i].pos[j]));
                quads[i].pos[j].x = x = *ring + (i != 0 ? 0.01f : 0.0f);
                if (j & 1) {
                    switch (i) {
                    case 0:
                        quads[i].pos[j].z += D_L40_00247500 + flare;
                        break;
                    case 1:
                        quads[i].pos[j].z += D_L40_00247500 + D_L40_00247508;
                        break;
                    case 2:
                        quads[i].pos[j].z += D_L40_00247500 - flare * 0.8f + D_L40_00247508;
                        break;
                    case 3:
                        quads[i].pos[j].z += D_L40_00247500 + flare * 0.8f + D_L40_00247508;
                        break;
                    }
                } else {
                    switch (i) {
                    case 0:
                        quads[i].pos[j].z += D_L40_00247500 - flare;
                        break;
                    case 1:
                        quads[i].pos[j].z += D_L40_00247500 - D_L40_00247508;
                        break;
                    case 2:
                        quads[i].pos[j].z += D_L40_00247500 - flare * 0.8f - D_L40_00247508;
                        break;
                    case 3:
                        quads[i].pos[j].z += D_L40_00247500 + flare * 0.8f - D_L40_00247508;
                        break;
                    }
                }
            }
        }
    }

    *(U128_004146C8 *)&rotation = 0;
    rotation.z = 0.19634954f;
    func_0038D308(ring_matrix, &rotation);
    func_L04_0041AE18(quads, 4, ring_matrix, 0x20, matrix);
}
/* localdecomp:end func_L40_004146C8 */
