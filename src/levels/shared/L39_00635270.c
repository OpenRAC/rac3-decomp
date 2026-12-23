#include "common.h"

/* declared by functions of L39_00634F80.c, which this file was cut from */
extern s32 D_L39_00241470;
extern void func_0038E150(s32);

/* localdecomp:start func_L39_00635270 */
#include "vu0.h"

typedef union Buf_00635270 {
    u8 b[8];
    u32 w[2];
    f32 f[2];
} Buf_00635270;

typedef struct Cam_00635270 {
    u8 pad[0x460];
} Cam_00635270;

extern u8 D_L39_004997E0[];
extern s32 D_L39_0024112C;
extern s32 D_L39_0024CF00;
__asm__(".extern D_L39_0024CF00, 4");
extern s32 D_L39_00246054;
__asm__(".extern D_L39_00246054, 4");
extern f32 D_L39_00246050;
__asm__(".extern D_L39_00246050, 4");
extern s32 D_L39_00242A04;
__asm__(".extern D_L39_00242A04, 4");
extern u8 *D_L39_0024BF5C;
extern u8 *D_L39_0024BF64;
extern s32 D_L39_00241118;
extern s32 D_L39_00241470;
extern u8 *D_L39_00241640;
extern u8 *D_L39_0024CE20[] __attribute__((section(".sdata")));
extern Cam_00635270 D_L39_0024DE80[];
extern u8 D_L39_0024CF18[][8] __attribute__((section(".sdata")));
extern s32 D_L39_0025F758[];
extern u8 D_L39_00246058[];
extern s32 D_L39_00240310;
extern s32 D_L39_00240314;
extern s32 D_L39_00240318;
extern s32 D_L39_0024031C;
typedef struct Tab_00635270 {
    u8 pad0[0xA4];
    u8 bA4[0x100];
} Tab_00635270;

extern Tab_00635270 D_001A5810;

extern u8 *func_L39_0061D7B0(void *);
extern void func_L39_00634F80(void);
extern void func_003C5458(void *, s32, f32, f32);
extern f32 func_0038D0B0(f32);
extern void func_L39_0058B1B8(s32, s32, s32, s32);
extern void func_003A9440(s32, unsigned long);
extern void func_0038E150(s32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_0040E548(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_003860A8(f32 *, void *);
extern u32 func_L39_0066C788(s32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_L01_00412858(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern void func_L39_00587E80(void);
extern void func_0038E138(void);
extern s32 func_0011FFA8(char *, s32, const char *, ...);
extern void func_00120D28(void *, void *, s32);

typedef struct Ring_00635270 {
    u8 v[8][16];
    s32 a[8];
    f32 b[8];
    f32 c[8];
    s16 n;
} Ring_00635270;

typedef struct Names_00635270 {
    u8 name[8][16];
    u8 tag[8][8];
} Names_00635270;

/* Reads the scrambled 32-bit value behind a one-byte handle; a zero handle reads as 0. */
static __inline__ u32 obf_get_00635270(u8 *handle) {
    Buf_00635270 buf;
    u32 word0;
    u32 word1;
    s32 index;
    s32 start;
    s32 offset;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0;
    }
    index = *handle;
    start = ((u32)handle - index) & 7;
    offset = index + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[offset + ((start + i) & 7) * 255];
    }
    word0 = buf.w[0] ^ (u32)handle;
    word1 = buf.w[1] ^ word0;
    buf.w[0] = word0;
    buf.w[1] = word1;
    return word1;
}

/* Returns whether the scrambled value behind handle equals value. */
static __inline__ s32 obf_is_00635270(u8 *handle, u32 value) {
    return obf_get_00635270(handle) == value;
}

/* Reads the scrambled float behind a one-byte handle; a zero handle reads as 0. */
static __inline__ f32 obf_getf_00635270(u8 *handle) {
    Buf_00635270 buf;
    u32 word0;
    u32 word1;
    s32 index;
    s32 start;
    s32 offset;
    s32 i;
    u8 *out;

    if (*handle == 0) {
        return 0.0f;
    }
    index = *handle;
    start = ((u32)handle - index) & 7;
    offset = index + 1;
    out = buf.b;
    for (i = 0; i < 40; i += 5) {
        *out++ = D_L39_004997E0[offset + ((start + i) & 7) * 255];
    }
    word0 = buf.w[0] ^ (u32)handle;
    word1 = buf.w[1] ^ word0;
    buf.w[0] = word0;
    buf.w[1] = word1;
    return buf.f[1];
}

/* Returns whether the scrambled float behind handle is at most limit. */
static __inline__ s32 obf_le_00635270(u8 *handle, f32 limit) {
    return obf_getf_00635270(handle) <= limit;
}

/* Draw callback for a player's view: draws the hero's queued sprites and timed screen flash,
   then the names (and tags) of the other players who are on screen, on the same side of a height
   split and in sight, in team colors and faded when they are out of health or in some states.
   Line of sight is rechecked for a quarter of the players each frame. */
void func_L39_00635270(void *moby) {
    u8 *hero;
    u8 *m;
    s32 sprite;
    s32 i;
    s32 below_split;
    s32 saved_font;
    s32 check_sight;
    s32 visible;
    s32 x;
    s32 y;
    s32 color;
    Names_00635270 *names;
    Cam_00635270 *cam;

    hero = func_L39_0061D7B0(moby);
    if (D_L39_0024CF00 != D_L39_0024112C) {
        D_L39_0024CF00 = D_L39_0024112C;
        D_L39_00246054 = (D_L39_00246054 + 1) & 3;
    }
    if (hero == 0) {
        return;
    }
    if (D_L39_00242A04 != 0) {
        func_L39_00634F80();
    }
    if (D_L39_00246050 == 0.0f) {
        D_L39_00246050 = 1.0f;
        for (m = D_L39_0024BF5C; m < D_L39_0024BF64; m += 0x100) {
            if (*(s16 *)(m + 0xAA) == 0x1C57) {
                D_L39_00246050 = *(f32 *)(m + 0x18) + 10.0f;
                break;
            }
        }
    }
    below_split = *(f32 *)(hero + 0xA8) < D_L39_00246050;
    for (sprite = 0; sprite < ((Ring_00635270 *)(hero + 0x1900))->n; sprite++) {
        Ring_00635270 *r = (Ring_00635270 *)(hero + 0x1900);
        func_003C5458(r->v[sprite], r->a[sprite], r->b[sprite], r->c[sprite]);
    }
    if (*(u8 *)(hero + 0x24C9) == D_L39_00241118) {
        if (*(s16 *)(hero + 0x342) != 0) {
            f32 s = func_0038D0B0((f32)*(s16 *)(hero + 0x342) * 3.1415927f / 15.0f);
            func_L39_0058B1B8(0xAA, 0, 0, (s32)((s * 0.5f + 0.5f) * 80.0f));
            func_003A9440(0x47, 0x5360B);
        }
        saved_font = D_L39_00241470;
        func_0038E150(1);
        if (D_L39_00241640 != 0 && D_L39_00241640[0x19F] == 0) {
            return;
        }
        for (i = 0; i < 8; i++) {
            u8 *other = D_L39_0024CE20[i];
            if (other == 0 || other == hero) {
                continue;
            }
            if (below_split != (*(f32 *)(other + 0xA8) < D_L39_00246050)) {
                continue;
            }
            if (obf_is_00635270(other + 0x19E6, 0x14) && D_L39_0024CE20[i][0x1A0A] != 0) {
                continue;
            }
            if (obf_is_00635270(D_L39_0024CE20[i] + 0x19E4, 0x76)) {
                continue;
            }
            if (obf_is_00635270(D_L39_0024CE20[i] + 0x19E7, 0x76) &&
                obf_is_00635270(D_L39_0024CE20[i] + 0x19E4, 0x90)) {
                continue;
            }
            {
                vu0_v4 pos;
                vu0_v4 ofs;

                check_sight = 1;
                other = D_L39_0024CE20[i];
                pos = *(vu0_v4 *)(other + 0xA0);
                func_0038CF68(&ofs, *(u8 **)(other + 0x2524) + 0xE0, 1.75f);
                vec_add_ab(&pos, &pos, &ofs);
                if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] == 0
                        ? *(void **)(hero + 0x24E8) == *(void **)(D_L39_0024CE20[i] + 0x2524)
                        : *(void **)(hero + 0x122C) == *(void **)(D_L39_0024CE20[i] + 0x2524) &&
                              *(f32 *)(hero + 0x1250) > 0.7f) {
                    check_sight = 0;
                } else {
                    if (obf_is_00635270(D_L39_0024CE20[i] + 0x19E6, 3)) {
                        continue;
                    }
                    if (func_L01_0040E548(&D_L39_0024DE80[D_L39_00241118], &pos) > 1225.0f) {
                        continue;
                    }
                }
                {
                    vu0_v4 dir;
                    u8 dead;

                    cam = &D_L39_0024DE80[D_L39_00241118];
                    vec_sub_ab(&dir, &pos, cam);
                    func_0038CF68(&dir, &dir, 1.0f);
                    if (func_0038CE68(&dir, (u8 *)&D_L39_0024DE80[D_L39_00241118] + 0x380) < 0.5f) {
                        continue;
                    }
                    func_003860A8((f32 *)&dir, &pos);
                    x = (dir.x - (f32)D_L39_00240310) * 0.0625f;
                    y = (dir.y - (f32)D_L39_00240314) * 0.0625f;
                    if (x > D_L39_00240318 + 0x40 || x < -0x40 || y > D_L39_0024031C + 0x40 || y < -0x40) {
                        continue;
                    }
                    color = func_L39_0066C788(*(s32 *)(D_L39_0024CE20[i] + 0x2548));
                    if (D_L39_00246054 == (i & 3)) {
                        visible = 1;
                        if (check_sight) {
                            if (func_003D3CB0(&D_L39_0024DE80[D_L39_00241118], &pos, 0x82, 0, 0) != 0) {
                                s32 hit = D_L39_0025F758[0];
                                visible = 0;
                                if (hit != 0) {
                                    u8 *t = *(u8 **)(D_L39_0024CE20[i] + 0x2528);
                                    if (t != 0 && *(s32 *)(t + 0x2D0) != 0) {
                                        visible = hit == *(s32 *)(t + 0x2D0);
                                    }
                                }
                            }
                        }
                        D_L39_0024CF18[D_L39_00241118][i] = visible;
                    }
                    if (D_L39_0024CF18[D_L39_00241118][i] == 0) {
                        continue;
                    }
                    dead = obf_le_00635270(D_L39_0024CE20[i] + 0x2476, 0.0f);
                    if (dead ||
                        obf_is_00635270(D_L39_0024CE20[i] + 0x19E4, 0x39) ||
                        obf_is_00635270(D_L39_0024CE20[i] + 0x19E4, 0x90)) {
                        color = func_0038DBD8(color, 0x80002000, 0.5f);
                    }
                    {
                        char text[32];

                        names = (Names_00635270 *)D_L39_00241640;
                        if (names->tag[i][0] != 0) {
                            func_0011FFA8(text, 0x17, D_L39_00246058, names->name[i], names->tag[i]);
                        } else {
                            func_00120D28(text, names->name[i], 0xF);
                        }
                        text[0x18] = 0;
                        func_003A9440(0x42, 0x8000000044UL);
                        ((s32 (*)(s32, s32, unsigned long, char *, s32))func_L01_00412858)(x, y - 3, 0x80000000UL, text, -1);
                        ((s32 (*)(s32, s32, unsigned long, char *, s32))func_L01_00412858)(x - 1, y - 4, color, text, -1);
                        func_003A9440(0x47, 0x5360B);
                    }
                }
            }
        }
        func_0038E150(saved_font);
    }
    func_L39_00587E80();
    func_0038E138();
}
/* localdecomp:end func_L39_00635270 */
