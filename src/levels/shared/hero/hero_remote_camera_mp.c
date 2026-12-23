#include "common.h"

typedef struct N_65FDA0 { u32 w0; s32 w4; s32 w8; u8 p0[0x49]; u8 b55; u8 p1x; struct N_65FDA0 *next; } N_65FDA0;
typedef struct N_65FE10 { u8 pad[0x58]; struct N_65FE10 *next; } N_65FE10;
typedef void (*Fn_6600D8)(void *, void *);
typedef struct {
    u32 pad0 : 4;
    u32 cap : 6;
    u32 pad1 : 22;
} S_6601C8;

/* localdecomp:start func_L39_00663950 */
#include "vu0.h"
extern s32 D_001D5A1C_sda;
extern u8 D_L39_004997E0[];
extern void func_L39_005BA418(void *, void *);
extern void func_0038D308(f32 *, f32 *);
extern void func_0038CF68(void *, void *, f32);

/* Updates a remote player's camera from his current network packet: takes the frame's packed aim
   when the packet carries one, then places the pivot above the hero, at a height that depends on
   his state and state type, and behind him along the aim in some states. */
void func_L39_00663950(u8 *hero) {
    u8 *net_data = *(u8 **)(hero + 0x2558);
    u8 *q = *(u8 **)(net_data + 0xC44);
    u8 *packet = 0;
    s32 x1, x2, x3;
    f32 height, back_offset;

    if (q != 0 && (net_data[0xC42] == 0 || D_001D5A1C_sda - *(s32 *)(net_data + 0xC3C) >= *(s8 *)(net_data + 0xC41))) {
        packet = q;
    }
    if (packet == 0) {
        return;
    }
    {
        u8 frame = (*(u8 **)(hero + 0x2558))[0xC31];
        if ((*(u32 *)(packet + 0x14) & 0xC000000) != 0x4000000) {
            func_L39_005BA418(hero + 0x23B0, (s32 *)packet + frame);
        }
    }
    *(s32 *)(hero + 0x23BC) = 0;
    func_0038D308((f32 *)(hero + 0x23C0), (f32 *)(hero + 0x23B0));
    if (*(u32 *)(hero + 0x1310) < 2) {
        height = 2.0f;
        back_offset = -3.0f;
    } else {
        {
            u32 buf[4];
            u8 *p = hero + 0x19E4;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 i;

            if (*p == 0) {
                x1 = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (i = 0; i < 40; i += 5) {
                    *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                x1 = buf[1];
            }
        }
        if ((x1 ^ 4) == 0) {
            goto chk;
        }
        {
            u32 buf[4];
            u8 *p = hero + 0x19E4;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 i;

            if (*p == 0) {
                x2 = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (i = 0; i < 40; i += 5) {
                    *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                x2 = buf[1];
            }
        }
        if ((x2 ^ 0x15) == 0) {
chk:
            if (*(s32 *)(hero + 0x1310) == 2) {
                goto small;
            }
        }
        if (hero[0x24FD] != 0) {
small:
            height = 0.6f;
        } else {
            height = 1.15f;
        }
        {
            u32 buf[4];
            u8 *p = hero + 0x19E6;
            u8 *b;
            s32 m;
            s32 k;
            s32 n;
            s32 i;

            if (*p == 0) {
                x3 = 0;
            } else {
                n = *p;
                m = n + 1;
                k = ((s32)p - n) & 7;
                b = (u8 *)buf;
                for (i = 0; i < 40; i += 5) {
                    *b++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
                }
                buf[0] ^= (u32)p;
                buf[1] ^= buf[0];
                x3 = buf[1];
            }
        }
        if ((x3 ^ 3) == 0) {
            height = 1.75f;
        }
        back_offset = 0.0f;
    }
    func_0038CF68(hero + 0x23A0, hero + 0x40, height);
    vec_add_ab(hero + 0x23A0, hero + 0x23A0, hero + 0xA0);
    if (back_offset != 0.0f) {
        vu0_v4 v;
        func_0038CF68(&v, hero + 0x23C0, back_offset);
        vec_add_ab(hero + 0x23A0, hero + 0x23A0, &v);
    }
    *(vu0_q *)(*(u8 **)(hero + 0x2530) + 0x10) = *(vu0_q *)(hero + 0x23B0);
    *(vu0_q *)(*(u8 **)(hero + 0x2530)) = *(vu0_q *)(hero + 0x23A0);
}
/* localdecomp:end func_L39_00663950 */

/* localdecomp:start func_L39_00663C80 */
#include "vu0.h"

typedef union Buf_00663C80 {
    u8 b[8];
    u32 w[2];
} Buf_00663C80;

extern u8 D_L39_004997E0[];
extern void func_L39_00648C20(void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);

/* Runs a method of the hero, adds the pending correction vector at +0x4D90 to the vector at
   +0x120 and clears it. In state type 14, halves the vector at +0x15A0 when it points strongly
   against the one at +0x120. */
void func_L39_00663C80(u8 *hero) {
    Buf_00663C80 work;
    u8 *scrambled;
    u32 state_type;
    s32 n;
    s32 k;
    s32 m;
    s32 i;
    u8 *d;
    u32 a;
    f32 length;

    func_L39_00648C20(hero);
    vec_add_ab(hero + 0x120, hero + 0x120, hero + 0x4D90);
    scrambled = hero + 0x19E6;
    qzero(hero + 0x4D90);
    if (*scrambled == 0) {
        state_type = 0;
    } else {
        n = *scrambled;
        k = ((u32)scrambled - n) & 7;
        m = n + 1;
        d = work.b;
        for (i = 0; i < 40; i += 5) {
            *d++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        a = work.w[0] ^ (u32)scrambled;
        state_type = work.w[1] ^ a;
        work.w[0] = a;
        work.w[1] = state_type;
    }
    if ((state_type ^ 14) == 0) {
        length = func_0038CEA8(hero + 0x120);
        if (func_0038CE68(hero + 0x15A0, hero + 0x120) < length * length * -0.6f) {
            func_0038CE20(hero + 0x15A0, hero + 0x15A0, 0.5f);
        }
    }
}
/* localdecomp:end func_L39_00663C80 */

/* localdecomp:start func_L39_00663DA8 */
typedef struct VT_00663DA8 {
    u8 pad0[0x28];
    void (*f28)(void *);
    u8 pad2C[8];
    void (*f34)(void *, s32, s32, s32, s32);
} VT_00663DA8;

typedef struct Cam_00663DA8 {
    u8 pad0[0x44];
    f32 f44;
} Cam_00663DA8;

typedef struct Lnk_00663DA8 {
    u8 pad0[4];
    Cam_00663DA8 *p4;
} Lnk_00663DA8;

typedef union Buf_00663DA8 {
    u8 b[16];
    u32 w[4];
    f32 f[2];
} Buf_00663DA8;

extern u8 D_L39_004997E1[];
extern u32 D_L39_0024B9C8;
extern void func_003C4A40(void *, void *);
extern void func_L39_00665568(u8 *);
extern void func_L39_00663950(u8 *);
extern void func_L39_00622450(u8 *);
extern void func_L39_00622990(u8 *);
extern void func_L39_00622C28(u8 *);
extern void func_L39_006233A8(u8 *, void *, void *, void *);
extern void func_L39_00629FE0(u8 *, s32);
extern void func_L39_00656F28(u8 *);
extern void func_L39_0063EE68_00663DA8(u8 *);
extern void func_L39_0063A230(u8 *);
extern void func_L39_006390D0(u8 *);
extern s32 func_L39_00639D90(void *);
extern void func_L39_006217C0(u8 *);
extern void func_L39_0063C468(u8 *);
extern void func_L39_0063C840(u8 *);
extern void func_L39_0063EE70_00663DA8(u8 *);
extern void func_L39_0063EC20(u8 *);
extern void func_L39_0063EC78(u8 *);
extern void func_L35_003A53C0(s32);
extern void func_L39_0063AE10(u8 *);
extern void func_L39_0062B838(u8 *, s32);
extern void func_L39_0063EE78(u8 *);
extern void func_L39_00621388(u8 *);
extern void func_L39_00621600(u8 *);
extern void func_L39_00631E90(u8 *);
extern void func_L39_0063A540(u8 *);
extern void func_L39_00644D08(u8 *);
extern void func_L01_0044ABD0(void *, void *);
extern void func_L01_004436F4(void *);
extern void func_L39_0063F0C8(u8 *);
extern void func_L39_0063B0A8(u8 *);
extern s32 func_L39_00636F30(u8 *, s32, s32);
extern void func_L39_00664760(u8 *);

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 Dec_00663DA8(u8 *scrambled) {
    Buf_00663DA8 work;
    u32 r;
    s32 index;
    s32 m;
    s32 k;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        r = 0;
    } else {
        index = *scrambled;
        m = index + 1;
        k = ((s32)scrambled - index) & 7;
        out_byte = work.b;
        for (i = 0; i < 40; i += 5) {
            *out_byte++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
        }
        work.w[0] ^= (u32)scrambled;
        work.w[1] ^= work.w[0];
        r = work.w[1];
    }
    return r;
}

/* Returns 1 when the hero has a camera whose byte at +0x27B is set and his state is st. */
static __inline__ s32 IsState_00663DA8(u8 *hero, u32 state) {
    u8 matches;

    if (*(u8 **)(hero + 0x2530) != 0) {
        matches = 0;
        if ((*(u8 **)(hero + 0x2530))[0x27B] != 0 && (Dec_00663DA8(hero + 0x19E4) ^ state) == 0) {
            matches |= 1;
        }
    } else {
        matches = 0;
    }
    return matches;
}

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static __inline__ void Prep_00663DA8(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++D_L39_004997E0[0];
    } else {
        old_index = *scrambled;
        *scrambled = D_L39_004997E1[0];
        D_L39_004997E1[0] = old_index;
    }
}

/* Stores value as a scrambled float at scrambled: moves it to another table slot, masks it with
   a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void SetF_00663DA8(u8 *scrambled, f32 value) {
    u8 *address = scrambled;
    Buf_00663DA8 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    Prep_00663DA8(scrambled);
    key = ((u32 *)D_L39_004997E0)[((u32)address * D_L39_0024B9C8) % 510];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.f[1] = value;
    work.w[1] ^= key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        D_L39_004997E0[m + ((k + i) & 7) * 255] = *in_byte++;
    }
}

/* Per-frame update of a remote player's hero: applies a pending knockback or hit event, applies
   his packet's weapons and camera, runs movement, collision, weapons and animation, rolls him
   back to an earlier position if he leaves the world bounds, and applies the received position
   and health. */
void func_L39_00663DA8(u8 *hero) {
    u8 *q;
    s32 airborne;

    if (hero[0x24FC] != 0) {
        if (hero[0x24FA] & 0x40) {
            (*(VT_00663DA8 **)(hero + 0x14))->f34(hero, 0x8E, 1, 0, 1);
            hero[0x24FC] = 0;
        } else {
            s8 b = *(s8 *)(hero + 0x24F9);

            if (b & 0xF0) {
                if (*(s32 *)(hero + 0x24D0) == 4 || *(s8 *)(hero + 0x2502) == (b >> 4) - 1) {
                    f32 *impulse;
                    u8 found;

                    found = IsState_00663DA8(hero, 0x31);
                    impulse = (f32 *)(hero + 0x24EC);
                    if (!found) {
                        func_003C4A40(*(void **)(hero + 0x2524), hero + 0x2504);
                        (*(VT_00663DA8 **)(hero + 0x14))->f34(hero, 0x16, 1, 0, 1);
                    }
                    {
                        vu0_v4 push;

                        push.x = impulse[0];
                        push.y = impulse[1];
                        push.z = impulse[2];
                        push.w = 0.0f;
                        vec_add_ba(hero + 0x120, hero + 0x120, &push);
                        vec_add_ab(hero + 0x140, hero + 0x140, &push);
                    }
                    *(s8 *)(hero + 0x2502) = -1;
                    hero[0x24FC] = 0;
                }
            } else if (hero[0x24FA] & 0x20) {
                hero[0x24FC] = 0;
            } else {
                f32 *impulse;
                u8 found;

                found = IsState_00663DA8(hero, 0x31);
                impulse = (f32 *)(hero + 0x24EC);
                if (!found) {
                    (*(VT_00663DA8 **)(hero + 0x14))->f34(hero, 0x16, 1, 0, 1);
                }
                {
                    vu0_v4 push;

                    push.x = impulse[0];
                    push.y = impulse[1];
                    push.z = impulse[2];
                    push.w = 0.0f;
                    vec_add_ba(hero + 0x120, hero + 0x120, &push);
                    vec_add_ab(hero + 0x140, hero + 0x140, &push);
                }
                hero[0x24FC] = 0;
            }
        }
    }
    *(s16 *)(hero + 0x19E2) = 0;
    *(s16 *)(hero + 0x19E0) = 0;
    func_L39_00665568(hero);
    func_L39_00663950(hero);
    func_L39_00622450(hero);
    (*(VT_00663DA8 **)(hero + 0x14))->f28(hero);
    func_L39_00622990(hero);
    if (*(f32 *)(hero + 0xA0) < 2.0f || 1021.0f < *(f32 *)(hero + 0xA0) ||
        *(f32 *)(hero + 0xA4) < 2.0f || 1021.0f < *(f32 *)(hero + 0xA4) ||
        *(f32 *)(hero + 0xA8) < 2.0f || 1021.0f < *(f32 *)(hero + 0xA8)) {
        if (*(s32 *)(hero + 0x234C) >= 2) {
            *(s32 *)(hero + 0x234C) -= 1;
            *(s32 *)(hero + 0x2348) = (*(s32 *)(hero + 0x2348) + 31) % 32;
        }
        *(vu0_q *)(hero + 0xA0) = *(vu0_q *)(hero + 0x1DC0 + *(s32 *)(hero + 0x2348) * 16);
    }
    func_L39_00622C28(hero);
    airborne = 0;
    func_L39_006233A8(hero, hero + 0xA0, hero + 0xB0, hero + 0x1540);
    if (*(f32 *)(hero + 0x2A8) == 0.0f || *(s16 *)(hero + 0x370) != -1 || 10.0f < *(f32 *)(hero + 0x2AC)) {
        airborne = 1;
    }
    if (*(s32 *)(hero + 0x478) == 0xB || airborne) {
        func_L39_00629FE0(hero, airborne);
        if (airborne && (hero[0x1A0E] == 0 || *(s32 *)(hero + 0x251C) != 0) && hero[0x1A0B] == 0 && hero[0x15EE] != 0) {
            hero[0x1A13] = 1;
        }
    }
    func_L39_00656F28(hero);
    func_L39_0063EE68_00663DA8(hero);
    func_L39_0063A230(hero);
    if (*(u8 **)(hero + 0x2524) != 0 && (*(u8 **)(hero + 0x2524))[0x31] != 0 && *(s32 *)(hero + 0x2544) == (D_001D5A1C_sda & 7)) {
        func_L39_006390D0(hero);
    } else if (*(s32 *)(hero + 0x4A0) != 0) {
        *(f32 *)(hero + 0xACC) = 0.01f;
        *(f32 *)(hero + 0xB7C) = 0.01f;
    }
    if (hero[0x1A08] != 0 || func_L39_00639D90(hero) != 0 || (Dec_00663DA8(hero + 0x19E4) ^ 1) == 0 ||
        (Dec_00663DA8(hero + 0x19E4) ^ 0x1D) == 0 || *(s32 *)(hero + 0x2544) == (D_001D5A1C_sda & 7)) {
        func_L39_006217C0(hero);
    }
    if (*(u8 **)(hero + 0x2524) != 0 && ((*(u8 **)(hero + 0x2524))[0x31] != 0 || *(s32 *)(hero + 0x1078) != 0)) {
        func_L39_0063C468(hero);
        func_L39_0063C840(hero);
    }
    func_L39_0063EE70_00663DA8(hero);
    if (*(u8 **)(hero + 0x2524) != 0 && ((*(u8 **)(hero + 0x2524))[0x31] != 0 || *(s32 *)(hero + 0x1078) != 0)) {
        func_L39_0063EC20(hero);
    } else {
        func_L39_0063EC78(hero);
    }
    func_L35_003A53C0((s32)hero);
    func_L39_0063AE10(hero);
    func_L39_0062B838(hero, 0);
    func_L39_0063EE78(hero);
    if (hero[0x1A0A] != 0) {
        func_L39_00621388(hero);
    } else {
        func_L39_00621600(hero);
    }
    if (*(u8 **)(hero + 0x2524) != 0 && (*(u8 **)(hero + 0x2524))[0x31] != 0) {
        func_L39_00631E90(hero);
    }
    func_L39_0063A540(hero);
    func_L39_00644D08(hero);
    if (*(s16 *)(hero + 0x2504) != 0) {
        func_L01_0044ABD0(*(void **)(hero + 0x2524), hero + 0x2504);
    }
    if (*(u8 **)(hero + 0x2524) != 0 && (*(u8 **)(hero + 0x2524))[0x31] != 0) {
        func_L01_004436F4(*(void **)(hero + 0x2524));
    }
    if (*(u8 **)(hero + 0x2524) != 0 && (*(u8 **)(hero + 0x2524))[0x31] != 0) {
        func_L39_0063F0C8(hero);
    }
    if (func_L39_00639D90(hero) != 0) {
        *(s32 *)(hero + 0x2450) = 0x20;
    }
    func_L39_0063B0A8(hero);
    q = *(u8 **)(hero + 0x2528);
    if (q != 0 && (*(u8 **)(q + 0x2D8) == hero || *(u8 **)(q + 0x2DC) == hero)) {
        *(vu0_q *)(hero + 0xA0) = *(vu0_q *)(*(u8 **)(q + 0x2D0) + 0x10);
    }
    if ((Dec_00663DA8(hero + 0x19E4) ^ 0x90) != 0 && func_L39_00636F30(hero, 0x90, 10) == 0) {
        Lnk_00663DA8 *link = *(Lnk_00663DA8 **)(hero + 0x2558);
        if (link != 0 && link->p4 != 0) {
            SetF_00663DA8(hero + 0x2476, link->p4->f44);
        }
    }
    func_L39_00664760(hero);
}
/* localdecomp:end func_L39_00663DA8 */

/* localdecomp:start func_L39_00664760 */
#include "vu0.h"

typedef union Buf_00664760 {
    u8 b[8];
    u32 w[2];
} Buf_00664760;

extern s32 D_001D5A1C_sda;
extern u8 D_L39_004997E0[];
extern void func_0038CC88(void *, void *, s32);
extern void func_L39_005BA418(void *, void *);
extern s32 func_L39_00636F30(u8 *, s32, s32);
extern f32 func_0038DBA0(f32, f32);
extern void func_0038D308(f32 *, f32 *);
extern void func_L39_00633308(void *, s32, f32, f32, f32);
extern s32 func_L02_003E71A8(f32, void *, void *);
extern void func_L39_00637EC8(void *, void *, void *, s32, s32, s32, s32);
extern void func_0019B478(void *);

/* Decodes the scrambled 32-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ u32 decode_00664760(u8 *scrambled) {
    Buf_00664760 work;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 40; i += 5) {
        *out_byte++ = D_L39_004997E0[m + ((k + i) & 7) * 255];
    }
    work.w[0] ^= (u32)scrambled;
    work.w[1] ^= work.w[0];
    return work.w[1];
}

/* Copies the three floats at s into d and zeroes the fourth word. */
static __inline__ void set_00664760(vu0_v4 *dest, f32 *source) {
    dest->x = source[0];
    dest->y = source[1];
    dest->z = source[2];
    ((s32 *)dest)[3] = 0;
}

/* Returns 1 when the hero has a camera whose byte at +0x27B is set and his state is st. */
static __inline__ s32 flag_00664760(u8 *hero, u32 state) {
    u8 matches;

    if (*(u8 **)(hero + 0x2530) != 0) {
        matches = 0;
        if ((*(u8 **)(hero + 0x2530))[0x27B] != 0 && (decode_00664760(hero + 0x19E4) ^ state) == 0) {
            matches |= 1;
        }
    } else {
        matches = 0;
    }
    return matches;
}

/* Keeps a remote player in step with his network packets: notes where he was, reads the next
   packet's position and state, changes his state or facing to match, sets up the position
   correction, fires any queued placement event and advances the packet frame. */
void func_L39_00664760(u8 *hero) {
    u8 *net_data = *(u8 **)(hero + 0x2558);
    u8 *q = *(u8 **)(net_data + 0xC44);
    u8 *packet;
    u8 *next_packet;
    s32 frame;

    if (q != 0 && (net_data[0xC42] == 0 || D_001D5A1C_sda - *(s32 *)(net_data + 0xC3C) >= *(s8 *)(net_data + 0xC41))) {
        packet = q;
    } else {
        packet = 0;
    }
    if (packet == 0) {
        return;
    }
    frame = (*(u8 **)(hero + 0x2558))[0xC31];
    if (frame == 2) {
        *(vu0_q *)(hero + 0x4D40) = *(vu0_q *)(hero + 0xA0);
        *(vu0_q *)(hero + 0x4D70) = *(vu0_q *)(hero + 0xB0);
        hero[0x4D24] = decode_00664760(hero + 0x19E4);
        *(s32 *)(hero + 0x4D88) = packet[0x16];
        {
            u8 *c = *(u8 **)(*(u8 **)(hero + 0x2558) + 0xC44);

            next_packet = 0;
            if (c != 0) {
                next_packet = *(u8 **)(c + 0x98);
            }
        }
        if (next_packet == 0) {
            goto end;
        }
        if (next_packet[0x16] != (packet[0x16] + 1) % 256) {
            goto end;
        }
        {
            vu0_v4 next_position __attribute__((aligned(16)));
            f32 correction_range;

            ((s32 *)&next_position)[3] = 0;
            if (*(u32 *)(next_packet + 0x14) & 0x1000000) {
                u8 next_state = next_packet[0x6C];

                func_0038CC88(&next_position, next_packet + 0x6D, 12);
                if (decode_00664760(hero + 0x19E4) == next_state) {
                    goto copy;
                }
                if (next_state != 0) {
                    if ((decode_00664760(hero + 0x19E6) ^ 0x14) != 0) {
                        goto copy;
                    }
                    if (next_state == 0x76) {
                        goto copy;
                    }
                }
                if ((decode_00664760(hero + 0x19E4) ^ 0x37) == 0) {
                    goto copy;
                }
                if (next_state == 0x37) {
                    goto copy;
                }
                if ((decode_00664760(hero + 0x19E4) ^ 0x66) == 0) {
                    goto copy;
                }
                if (next_state == 0x16) {
                    goto copy;
                }
                if (next_state == 0x2B) {
                    goto copy;
                }
                if ((decode_00664760(hero + 0x19E4) ^ 0x8F) == 0) {
                    goto copy;
                }
                if ((decode_00664760(hero + 0x19E4) ^ 0x8E) == 0) {
                    goto copy;
                }
                if ((decode_00664760(hero + 0x19E4) ^ 0x22) == 0) {
                    goto copy;
                }
                if ((decode_00664760(hero + 0x19E4) ^ 0x31) == 0 && *(s32 *)(hero + 0x2F0) < 501) {
                    goto copy;
                }
                {
                    u8 found = flag_00664760(hero, 0x31);
                    if (found) {
                        goto copy;
                    }
                }
                if (func_L39_00636F30(hero, 0x8F, 10)) {
                    goto copy;
                }
                if ((decode_00664760(hero + 0x19E4) ^ 0x16) == 0 && *(s32 *)(hero + 0x2F0) < 33) {
                    goto copy;
                }
                if ((decode_00664760(hero + 0x19E6) ^ 0x14) == 0 && *(s32 *)(hero + 0x2F0) < 176) {
                    goto copy;
                }
                (*(void (**)(void *, s32, s32, s32, s32))(*(u8 **)(hero + 0x14) + 0x34))(hero, next_state, 1, 1, 1);
copy:
                {
                vu0_v4 next_rotation __attribute__((aligned(16)));
                s32 b4;

                func_0038CC88(&b4, next_packet + 0x68, 4);
                func_L39_005BA418(&next_rotation, &b4);
                ((s32 *)&next_rotation)[3] = 0;
                if ((decode_00664760(hero + 0x19E6) ^ 0xE) != 0 &&
                    func_0038DBA0(*(f32 *)(hero + 0xB8), ((f32 *)&next_rotation)[2]) > 229.18311f) {
                    vu0_v4 n[3];

                    *(f32 *)(hero + 0xFD0) = ((f32 *)&next_rotation)[2];
                    func_0038D308((f32 *)n, (f32 *)&next_rotation);
                    *(vu0_q *)(hero + 0xFC0) = *(vu0_q *)&n[0];
                    func_L39_00633308(hero, 0, 0.288000017f, 0.648f, 0.488692194f);
                }
                }
            } else {
                ((f32 *)&next_position)[0] = *(u16 *)(next_packet + 0x10) * 0.015625f;
                ((f32 *)&next_position)[1] = *(u16 *)(next_packet + 0x12) * 0.015625f;
                ((f32 *)&next_position)[2] = *(u16 *)(next_packet + 0x14) * 0.015625f;
            }
            correction_range = 0.3f;
            if (*(u32 *)(next_packet + 0x14) & 0x1000000) {
                correction_range = 0.2f;
            }
            vec_sub_ab(hero + 0x4D50, hero + 0x4D30, &next_position);
            if ((decode_00664760(hero + 0x19E6) ^ 0xE) != 0) {
                if (func_L02_003E71A8(correction_range, hero + 0xA0, &next_position) == 0) {
                    hero[0x4D23] = 4;
                    vec_sub_ab(hero + 0x4D50, hero + 0x4D30, hero + 0x4D40);
                    goto end;
                }
            }
            if ((decode_00664760(hero + 0x19E6) ^ 0xE) != 0) {
                hero[0x4D23] = 0;
            }
        }
    }
end:
    if (frame >= hero[0x255F] && hero[0x255E] == packet[0x16]) {
        if (decode_00664760(hero + 0x19E4) != hero[0x255D]) {
            vu0_v4 v0 __attribute__((aligned(16)));
            vu0_v4 v1 __attribute__((aligned(16)));

            set_00664760(&v0, (f32 *)(hero + 0x2560));
            set_00664760(&v1, (f32 *)(hero + 0x256C));
            if (hero[0x255D] != 0x76) {
                if (hero[0x255D] != 0x39 ||
                    ((decode_00664760(hero + 0x19E4) ^ 0x8F) != 0 && (decode_00664760(hero + 0x19E4) ^ 0x39) != 0 &&
                     (decode_00664760(hero + 0x19E7) ^ 0x8F) != 0)) {
                    func_L39_00637EC8(hero, &v0, &v1, hero[0x255D], 0, 0, 0);
                }
            }
        }
        hero[0x255D] = 0;
        hero[0x255F] = 0xFF;
    }
    (*(u8 **)(hero + 0x2558))[0xC31]++;
    if ((*(u8 **)(hero + 0x2558))[0xC31] == 4) {
        func_0019B478(*(u8 **)(hero + 0x2558));
        if (++hero[0x4D22] >= 11) {
            hero[0x4D20] = 1;
        }
    }
}
/* localdecomp:end func_L39_00664760 */

/* localdecomp:start func_L39_00665568 */
typedef union Buf_00665568 {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} Buf_00665568;

typedef struct Z_00665568 {
    u8 pad0[0x48];
    u32 w48;
    u8 pad4C[0x80 - 0x4C];
    u16 h80;
    u16 h82;
    u16 h84;
} Z_00665568;

typedef struct Y_00665568 {
    u32 pad0;
    Z_00665568 *p4;
} Y_00665568;

typedef struct G_00665568 {
    u8 pad0[0x478];
    u32 w478;
    u8 pad47C[0x1A19 - 0x47C];
    u8 b1A19;
    u8 pad1A1A[0x1A40 - 0x1A1A];
    u8 owned_weapons;
    u8 b1A41;
    u8 pad1A42[0x1A52 - 0x1A42];
    u8 weapon_ammo[16];
    u8 pad1A62[0x2558 - 0x1A62];
    Y_00665568 *net_data;
} G_00665568;

extern u8 D_L39_00483A00[];
extern u8 D_L39_00483A01[];
extern u8 D_L39_00480760[];
extern u8 D_L39_00480761[];
extern u32 D_L39_0024B9C8;
extern void func_L39_00673540(void *, s32, s32);

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. */
static __inline__ void PrepC_00665568(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++D_L39_00483A00[0];
    } else {
        old_index = *scrambled;
        *scrambled = D_L39_00483A01[0];
        D_L39_00483A01[0] = old_index;
    }
}

/* Picks the table slot for a new write of the scrambled value at scrambled: a first write takes
   the next slot number, a later one trades its slot for the spare one, so the bytes move on
   every write. Uses the second 16-bit table's counters. */
static __inline__ void PrepE_00665568(u8 *scrambled) {
    s32 old_index;
    if (*scrambled == 0) {
        *scrambled = ++D_L39_00480760[0];
    } else {
        old_index = *scrambled;
        *scrambled = D_L39_00480761[0];
        D_L39_00480761[0] = old_index;
    }
}

/* Decodes the scrambled 16-bit value kept at scrambled: the byte there and its address select
   eight table bytes, gathered into work and unmasked with XOR. Returns 0 when the byte is 0. */
static __inline__ s16 Dec16C_00665568(void *address) {
    u8 *scrambled = address;
    Buf_00665568 work;
    u32 a;
    u32 b;
    s32 index;
    s32 k;
    s32 m;
    s32 i;
    u8 *out_byte;

    if (*scrambled == 0) {
        return 0;
    }
    index = *scrambled;
    k = ((u32)scrambled - index) & 7;
    m = index + 1;
    out_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 209 + m;
        *out_byte++ = D_L39_00483A00[x];
    }
    a = work.w[0] ^ (u32)scrambled;
    b = work.w[1] ^ a;
    work.w[0] = a;
    work.w[1] = (b >> 16) / (((b ^ (b >> 16)) << 16) + 1);
    return work.h[2];
}

/* Stores value as a scrambled 16-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void Set16C_00665568(u8 *scrambled, s16 value) {
    u8 *address = scrambled;
    Buf_00665568 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    PrepC_00665568(scrambled);
    key = ((u32 *)D_L39_00483A00)[((u32)address * D_L39_0024B9C8) % 418];
    k = ((u32)scrambled - *scrambled) & 7;
    work.h[2] = value;
    work.w[0] = (u32)scrambled ^ key;
    work.w[1] = ((work.w[1] & 0xFFFF) | (work.w[1] << 16)) ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 209 + m;
        D_L39_00483A00[x] = *in_byte++;
    }
}

/* Stores value as a scrambled 32-bit value at scrambled: moves it to another table slot, masks
   it with a key picked by the address and scatters the eight bytes through the table. */
static __inline__ void Set32E_00665568(u8 *scrambled, u32 value) {
    Buf_00665568 work;
    u32 key;
    s32 k;
    s32 m;
    s32 i;
    u8 *in_byte;

    PrepE_00665568(scrambled);
    key = ((u32 *)D_L39_00480760)[((u32)scrambled * D_L39_0024B9C8) % 386];
    k = ((u32)scrambled - *scrambled) & 7;
    work.w[0] = (u32)scrambled ^ key;
    work.w[1] = ((value & 0xFFFF) | (value << 16)) ^ key;
    m = *scrambled + 1;
    in_byte = work.b;
    for (i = 0; i < 24; i += 3) {
        s32 x = ((k + i) & 7) * 193 + m;
        D_L39_00480760[x] = *in_byte++;
    }
}

/* Applies the weapon data in a remote player's packet: selects weapons newly added to the owned
   mask, stores both weapon masks, updates the per-weapon ammo flags and stores the received
   value at +0x478 when it differs. */
void func_L39_00665568(u8 *hero) {
    G_00665568 *self = (G_00665568 *)hero;
    s32 weapon;
    s32 added;
    s32 i;

    added = self->net_data->p4->h80 & (((s16)Dec16C_00665568(&self->owned_weapons) ^ self->net_data->p4->h80));
    if (added != 0) {
        for (i = 0; i < 16; i++) {
            if ((added >> i) & 1) {
                func_L39_00673540(&self->owned_weapons, i, 0);
            }
        }
    }
    Set16C_00665568(&self->owned_weapons, self->net_data->p4->h80);
    Set16C_00665568(&self->b1A41, self->net_data->p4->h82);
    for (weapon = 0; weapon < 16; weapon++) {
        if ((u16)Dec16C_00665568(&self->weapon_ammo[weapon]) != 0) {
            if ((1 << weapon) == 0) {
                if (self->net_data->p4->h84 & 1) {
                    Set16C_00665568(&self->weapon_ammo[weapon], 0);
                }
            }
        } else {
            if ((self->net_data->p4->h84 >> weapon) & 1) {
                Set16C_00665568(&self->weapon_ammo[weapon], 1);
            }
        }
    }
    if (self->net_data->p4->w48 != self->w478) {
        Set32E_00665568(&self->b1A19, self->net_data->p4->w48);
    }
}
/* localdecomp:end func_L39_00665568 */
