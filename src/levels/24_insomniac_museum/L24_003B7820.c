#include "common.h"

typedef int u128_t __attribute__((mode(TI)));

/* localdecomp:start func_L24_003B7820 */
extern s32 D_001DD570;
__asm__(".extern D_001DD570, 16");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern void func_L24_003B7A70(u8 *);
extern void func_L24_00355C18(u8 *, s32, s32, void *, s32, f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);

/* Update of player 2 of the bomb-dropping game: sets up in state 0, then lets its pad walk it
   and drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the
   level. */
void func_L24_003B7820(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 blast_pos[16];

    if (D_001DD570 != 0 && moby[0x20] < 2) return;
    if (D_001D545C != 0x539 && D_001D545C != 0x18) return;
    if (moby[0x20] == 0) func_L24_003B7A70(moby);
    if (moby[0x20] == 1) {
        func_L24_00355C18(moby, 1, 0, pvars + 0x130, *(s32 *)(pvars + 0x124), *(f32 *)(pvars + 0x128));
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
            if (moby[0x43] != 7) func_003C3A10(moby, 7, 0, 3);
        }
    } else if (moby[0x20] == 2 && (moby[0x60] & 2)) {
        moby[0xA8] = 0xFF;
        func_003C2F58(moby, 0, blast_pos);
        func_L01_003303B8(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
        func_L01_004450F0(moby, 3, -1);
        *(u16 *)(moby + 0x34) |= 2;
    }
    if (D_001D545C == 0x18) *(f32 *)(moby + 0x18) = 101.86f;
    else *(f32 *)(moby + 0x18) = 48.84f;
}
/* localdecomp:end func_L24_003B7820 */

/* localdecomp:start func_L24_003B7A70 */
typedef struct { u8 p0[0x10]; s32 w10; u8 p14[0x30]; u16 h44; } T_003B7A70;
typedef struct {
    u8 p0[0x24]; T_003B7A70 *p24; u8 p28[0xC]; u16 h34; u8 p36[0xD];
    u8 b43; u8 p44[0x24]; u8 *p68; u8 p6C[0x2C]; s32 w98;
} M_003B7A70;
typedef struct {
    u8 p0[0x30]; f32 f30; f32 f34; f32 f38; f32 f3C; f32 f40; u8 p44[0x18]; f32 f5C; f32 f60;
    u8 p64[0xC0]; s32 w124; f32 f128;
} P_003B7A70;
extern s32 D_L24_001DD584;
__asm__(".extern D_L24_001DD584, 16");
extern f32 D_L24_001DD580;
__asm__(".extern D_L24_001DD580, 16");
extern f32 D_L24_001DD57C;
__asm__(".extern D_L24_001DD57C, 16");
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);

/* Sets up player 2 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x150, then goes to state 1. */
void func_L24_003B7A70(u8 *moby_ptr) {
    M_003B7A70 *moby = (M_003B7A70 *)moby_ptr;
    P_003B7A70 *pvars;
    moby->h34 &= ~0x41;
    moby->h34 |= moby->p24->h44 & 0x1000;
    moby->w98 = moby->p24->w10;
    pvars = (P_003B7A70 *)moby->p68;
    pvars->f34 = 0.1f;
    pvars->f30 = 0.5f;
    pvars->f38 = 0.5f;
    pvars->f3C = 1.0f;
    pvars->f40 = 0.7853982f;
    pvars->f60 = 0.34906584f;
    pvars->f5C = 0.00392f;
    pvars->w124 = D_L24_001DD584;
    pvars->f128 = D_L24_001DD580;
    *(u128_t *)((u8 *)pvars + 0x150) = *(u128_t *)(moby_ptr + 0x10);
    func_L01_0045BD78(moby, D_L24_001DD57C, D_L24_001DD57C, 0.50265485f, 0.50265485f);
    if (moby->b43 != 0) func_003C3A10(moby, 0, 0, 3);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L24_003B7A70 */

/* localdecomp:start func_L24_003B7B88 */
/* log:
 * 1. copy of func_L24_003B7820 (same file) with this one's offsets, state 1, and the 0x300 copy
 */
extern s32 D_001DD570;
__asm__(".extern D_001DD570, 16");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
struct M_003B7DE8;
extern void func_L24_003B7DE8(struct M_003B7DE8 *);
extern void func_L24_00355C18(u8 *, s32, s32, void *, s32, f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);

/* Update of player 3 of the bomb-dropping game: sets up in state 0, then lets its pad walk it
   and drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the
   level. */
void func_L24_003B7B88(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 blast_pos[16];

    if (D_001DD570 != 0 && moby[0x20] < 2) return;
    if (D_001D545C != 0x539 && D_001D545C != 0x18) return;
    if (moby[0x20] == 0) func_L24_003B7DE8((struct M_003B7DE8 *)moby);
    if (moby[0x20] == 1) {
        func_L24_00355C18(moby, 2, 0, pvars + 0x940, *(s32 *)(pvars + 0x93C), *(f32 *)(pvars + 0x960));
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
            if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 3);
        }
    } else if (moby[0x20] == 2 && (moby[0x60] & 2)) {
        moby[0xA8] = 0xFF;
        func_003C2F58(moby, 1, blast_pos);
        func_L01_003303B8(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x300);
        func_L01_004450F0(moby, 3, -1);
        *(u16 *)(moby + 0x34) |= 2;
    }
    if (D_001D545C == 0x18) *(f32 *)(moby + 0x18) = 101.86f;
    else *(f32 *)(moby + 0x18) = 48.84f;
}
/* localdecomp:end func_L24_003B7B88 */

/* localdecomp:start func_L24_003B7DE8 */
typedef struct P_003B7DE8 {
    u8 pad0[0x70];
    f32 f70, f74, f78, f7C, f80;
    u8 pad84[0x18];
    f32 f9C, fA0;
    u8 padA4[0x898];
    s32 f93C;
    u8 pad940[0x20];
    f32 f960;
} P_003B7DE8;
typedef struct O_003B7DE8 {
    u8 pad0[0x10];
    s32 f10;
    u8 pad14[0x30];
    u16 f44;
} O_003B7DE8;
typedef struct M_003B7DE8 {
    u8 pad0[0x10];
    u128_t f10;
    u8 pad20[4];
    O_003B7DE8 *f24;
    u8 pad28[0xC];
    u16 f34;
    u8 pad36[0xD];
    u8 f43;
    u8 pad44[0x24];
    P_003B7DE8 *f68;
    u8 pad6C[0x2C];
    s32 f98;
} M_003B7DE8;
extern s32 D_001DD584;
__asm__(".extern D_001DD584, 16");
extern f32 D_001DD580;
__asm__(".extern D_001DD580, 16");
extern f32 D_001DD57C;
__asm__(".extern D_001DD57C, 16");
extern void func_L01_0045BD78(void *, f32, f32, f32, f32);

/* Sets up player 3 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x300, then goes to state 1. */
void func_L24_003B7DE8(M_003B7DE8 *moby) {
    O_003B7DE8 *obj;
    P_003B7DE8 *pvars;

    moby->f34 &= ~0x41;
    obj = moby->f24;
    pvars = moby->f68;
    moby->f34 |= obj->f44 & 0x1000;
    moby->f98 = obj->f10;
    pvars->f70 = 0.5f;
    pvars->f74 = 0.1f;
    pvars->f78 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 0.785398185f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    pvars->f93C = D_001DD584;
    pvars->f960 = D_001DD580;
    *(u128_t *)((u8 *)pvars + 0x300) = moby->f10;
    func_L01_0045BD78(moby, D_001DD57C, D_001DD57C, 0.50265485f, 0.50265485f);
    if (moby->f43 != 0) func_003C3A10(moby, 0, 0, 3);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L24_003B7DE8 */

/* localdecomp:start func_L24_003B7F00 */
/* log:
 * 1. copy of func_L24_003B7B88 (same task) with this one's offsets and callee
 */
extern s32 D_001DD570;
__asm__(".extern D_001DD570, 16");
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern void func_L24_003B8160(u8 *);
extern void func_L24_00355C18(u8 *, s32, s32, void *, s32, f32);
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_003303B8(u8 *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_004AA7E8(void *, s32);

/* Update of player 4 of the bomb-dropping game: sets up in state 0, then lets its pad walk it
   and drop bombs; when a hit arrives it explodes and is hidden. Also fixes its height for the
   level. */
void func_L24_003B7F00(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 blast_pos[16];

    if (D_001DD570 != 0 && moby[0x20] < 2) return;
    if (D_001D545C != 0x539 && D_001D545C != 0x18) return;
    if (moby[0x20] == 0) func_L24_003B8160(moby);
    if (moby[0x20] == 1) {
        func_L24_00355C18(moby, 2, 0, pvars + 0x170, *(s32 *)(pvars + 0x168), *(f32 *)(pvars + 0x16C));
        if (func_L01_00447490(moby, -1, 0) != 0) {
            func_L01_004450F0(moby, 2, -1);
            if (moby[0x43] != 1) func_003C3A10(moby, 1, 0, 3);
        }
    } else if (moby[0x20] == 2 && (moby[0x60] & 2)) {
        moby[0xA8] = 0xFF;
        func_003C2F58(moby, 2, blast_pos);
        func_L01_003303B8(blast_pos, 0, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 0.75f, 0.0f, 0.0f, 2.0f,
            0, 1, 0, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF,
            0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & 0xEFFF;
        *(s32 *)(moby + 0x98) = 0;
        func_L01_004AA7E8(moby, 1);
        *(u128_t *)(moby + 0x10) = *(u128_t *)(pvars + 0x190);
        func_L01_004450F0(moby, 3, -1);
        *(u16 *)(moby + 0x34) |= 2;
    }
    if (D_001D545C == 0x18) *(f32 *)(moby + 0x18) = 101.86f;
    else *(f32 *)(moby + 0x18) = 48.84f;
}
/* localdecomp:end func_L24_003B7F00 */

/* localdecomp:start func_L24_003B8160 */
/* log: v1 from func_L24_003B7A70 (same file), offsets +0x40 */
typedef struct {
    u8 p0[0x70]; f32 f70; f32 f74; f32 f78; f32 f7C; f32 f80; u8 p84[0x18]; f32 f9C; f32 fA0;
    u8 pA4[0xC4]; s32 w168; f32 f16C;
} P_003B8160;

/* Sets up player 4 of the bomb-dropping game: clears two mode bits, sets walker settings, bomb
   limit and size, remembers the start position in pvars+0x190, then goes to state 1. */
void func_L24_003B8160(u8 *moby_ptr) {
    M_003B7A70 *moby = (M_003B7A70 *)moby_ptr;
    P_003B8160 *pvars;
    moby->h34 &= ~0x41;
    moby->h34 |= moby->p24->h44 & 0x1000;
    moby->w98 = moby->p24->w10;
    pvars = (P_003B8160 *)moby->p68;
    pvars->f74 = 0.1f;
    pvars->f70 = 0.5f;
    pvars->f78 = 0.5f;
    pvars->f7C = 1.0f;
    pvars->f80 = 0.7853982f;
    pvars->fA0 = 0.34906584f;
    pvars->f9C = 0.00392f;
    pvars->w168 = D_L24_001DD584;
    pvars->f16C = D_L24_001DD580;
    *(u128_t *)((u8 *)pvars + 0x190) = *(u128_t *)(moby_ptr + 0x10);
    func_L01_0045BD78(moby, D_L24_001DD57C, D_L24_001DD57C, 0.50265485f, 0.50265485f);
    if (moby->b43 != 0) func_003C3A10(moby, 0, 0, 3);
    func_L01_004450F0(moby, 1, -1);
}
/* localdecomp:end func_L24_003B8160 */
