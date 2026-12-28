#include "common.h"
#include "version.h"
#include "names/us/mp_core.h"
#include "enums/image_header.h"
#include "structs/system_types.h"

/* NTSC-U version of func_00285A68 (src/mp_core/mp/init.c): it clears the state word where PAL sets it to 1, copies a
 * 33-byte and a 32-byte default into the profile where PAL copies three of 30, 32 and 34 bytes, and maps two system
 * languages where PAL maps four */

/* localdecomp:start func_U_00285AA8 */
typedef struct {
    /* 0x00 */ s32 state;
    /* 0x04 */ u8 pad4[0xA9];
    /* 0xAD */ u8 mode;
    /* 0xAE */ u8 padAE[9];
    /* 0xB7 */ u8 language;
} State;
typedef struct {
    /* 0x000 */ u8 pad0[0x64C];
    /* 0x64C */ s32 base;
    /* 0x650 */ u8 pad650[8];
    /* 0x658 */ s32 offset;
    /* 0x65C */ s32 sectors;
} Disc;
typedef struct {
    /* 0x00 */ u8 pad[0x24];
    /* 0x24 */ s32 a;
    /* 0x28 */ s32 b;
    /* 0x2C */ s32 c;
    /* 0x30 */ s32 d;
    /* 0x34 */ s32 e;
    /* 0x38 */ s32 f;
    /* 0x3C */ s32 g;
    /* 0x40 */ s32 h;
} Sizes;
typedef struct {
    /* 0x00 */ s32 a;
    /* 0x04 */ s32 b;
} Seg;
typedef struct {
    /* 0x00 */ u8 pad[0x40];
    /* 0x40 */ s32 off;
    /* 0x44 */ s32 size;
    /* 0x48 */ Seg seg[13];
} Img;
typedef struct {
#ifdef VERSION_KR
    /* 0x00 */ u8 c[29];
#else
    /* 0x00 */ u8 c[33];
#endif
} ProfileText;
typedef struct {
    /* 0x00 */ u8 c[32];
} N32;
typedef struct {
    u8 pad0[0x18];
    s32 team;
    s32 skin;
    u8 pad20[0x5E - 0x20];
    u8 name5E[0x17C - 0x5E];
    s32 startup_id;
    u8 enabled;
    u8 pad181[0x1A2 - 0x181];
    ProfileText unk_1A2;
    u8 pad1C3[0x202 - 0x1A2 - sizeof(ProfileText)];
    N32 unk_202;
    u8 pad222[0x2C4 - 0x222];
    s32 default_value;
    u8 defaults_ready;
} Prof;

extern State D_U_001A5990;
extern u8 D_U_0024151D;
__asm__(".extern D_U_0024151D, 16");
extern s32 D_U_00241520;
__asm__(".extern D_U_00241520, 16");
extern u8 D_U_002420B0[];
extern Disc D_U_001F0B80;
extern u8 D_U_0010F1A0[];
extern u8 D_U_01F2BEF8[];
extern u8 D_U_01F38000[];

extern Prof D_U_001A5E50;
extern ProfileText D_U_002420C8;
extern N32 D_U_002420F0;
extern Sizes D_U_001FC5D0;
extern Cache mp_core_transition_state_us;
extern s32 D_U_00240420;
__asm__(".extern D_U_00240420, 16");
extern s32 D_U_00240424;
__asm__(".extern D_U_00240424, 16");
extern s32 D_U_00240450;
__asm__(".extern D_U_00240450, 16");
extern s32 D_U_00240460;
__asm__(".extern D_U_00240460, 16");
extern u8 D_U_002477C0[];
extern u8 D_U_00247500[];

extern void func_U_00133100(void);
extern void func_U_002858C8(void);
extern void func_U_002859A0(void);
extern void func_U_00285A88(void);
extern s32 func_U_002858F0(s32, s32, s32, s32, s32);
extern s32 func_U_0013AB78(s32);
extern void func_U_00283418(void);
extern void func_U_0028B8D8(void);
extern void func_U_0027DA80(s32);
extern void func_U_00194F40();
extern void func_U_0013A9D8(void *);
extern void func_U_00298E10(void);
extern void func_U_00298EE8(void);
extern void func_U_002993F0(void);
extern void func_U_0027DED0(void);
extern void func_U_00138748(s32);
extern void func_U_00138C48(s32);
extern s32 func_U_0012C740(void *);
extern s32 func_U_0012C6F0(void);
extern void func_U_00129490(s32);
extern void func_U_0012CD60(void);
extern void func_U_0012B8B8(void);
extern void func_U_0012CDB0(void);
extern s32 func_U_0012BD48(void);
extern s32 func_U_0012AA00(void);
extern s32 func_U_00194FC8(s32, s32, void *);
extern void func_U_001264E0(s32);
extern void func_U_00288AB8(unsigned char *);
extern void func_U_00298D50(u32);
extern void func_U_00195018(void *);
extern void func_U_0028BBA0(u8 *, u32);
extern s32 func_U_0012B9B0(s32, s32, s32);
extern void func_U_00195100(void);
extern s32 func_U_0027B958(s32);
extern void func_U_001206F4(void *, s32);
extern void func_U_002947B0(void);
extern void func_U_0028DEF8(void);
extern void func_U_0028B0F0(void);
extern void func_U_0027D1D0(void);
extern void func_U_0027D328(void);
extern void func_U_00293D68(void);
extern void func_U_0028C578(void);
extern void func_U_002879D0(void);
extern s32 func_U_00192030(void);
extern s32 func_U_00192098(void);
extern void func_U_00280170(void *, s32, s32);
extern void func_U_00139EA0(void *, s16, s16, s16, s16, s16, s16, s16);
extern void func_U_0013A1C8(void *, u8 *);
extern s32 func_U_001331A0(s32, s32);
extern void func_U_0027BB70(void);
extern s32 func_U_00286208(s32);
extern void func_U_00284630(void *);
/* Start video, disc, IOP and frame services. Load the startup image, seed the network state and
   prepare textures, fonts and timing for the first screen. */
void mp_initialize_front_end_us(void) {
    u32 work[512];
    u32 sentinel;
    Img *image;
    Img *copy;
    Prof *p;
    u8 *heap;
    s32 result;

    func_U_00133100();
    func_U_0013AB78(1);
    if (!D_U_0024151D) {
        D_U_00241520 = 0;
        D_U_001A5990.mode = 0;
    }
    func_U_00283418();
    func_U_0028B8D8();
    func_U_0027DA80(1);
    func_U_0013A9D8(func_U_00194F40);
    func_U_00298E10();
    func_U_002859A0();
    func_U_00298E10();
    func_U_00298EE8();
    func_U_002993F0();
    func_U_0027DED0();
    func_U_00138748(0);
    func_U_00138C48(0);
    while (!func_U_0012C740(D_U_002420B0)) {}
    while (!func_U_0012C6F0()) {}
    func_U_00129490(0);
    func_U_0012CD60();
    func_U_0012B8B8();
    func_U_0012CDB0();
    func_U_0012BD48();
    func_U_00138748(0);
    func_U_00138C48(0);
    func_U_00285A88();
    func_U_0012AA00();
    func_U_00194FC8(1000, 1, &work);
    func_U_001264E0(0);
    D_U_001A5990.state = 0;
    func_U_00288AB8(&work);
    func_U_00298D50((u32)D_U_0010F1A0);
    func_U_00195018(D_U_01F2BEF8);
    heap = D_U_01F38000 - (D_U_001F0B80.sectors << 11);
    func_U_00194FC8(D_U_001F0B80.offset + D_U_001F0B80.base, D_U_001F0B80.sectors, heap);
    func_U_001264E0(0);
    image = (Img *)IMAGE_HEADER_ADDRESS;
    func_U_0028BBA0(heap, (u32)image);
    result = func_U_0012B9B0(0, 0x4E900, 0);
    sentinel = 0x132400;
    func_U_002858F0(image->off + (s32)image, image->size, result, 0x51, (s32)&sentinel - 1);
    func_U_002858C8();
    p = &D_U_001A5E50;
    p->team = 0;
    p->skin = 1;
    p->name5E[0] = 0;
    p->startup_id = 0;
    p->unk_1A2 = D_U_002420C8;
    p->unk_202 = D_U_002420F0;
    p->default_value = BY_VERSION(0x275B, 0x275B, 0x2747);
    p->skin = p->skin % 22;
    p->team = p->team % 2;
    p->defaults_ready = 1;
    p->enabled = 1;
    if (p->name5E[0] == 0) {
        func_U_001206F4(p->name5E, func_U_0027B958(0x14BE));
    }
    func_U_002858C8();
    func_U_00195100();
    copy = (Img *)D_U_01F38000;
    copy->seg[0] = image->seg[0];
    copy->seg[0].a -= (s32)copy - (s32)heap;
    copy->seg[1] = image->seg[1];
    copy->seg[1].a -= (s32)copy - (s32)heap;
    copy->seg[2] = image->seg[2];
    copy->seg[2].a -= (s32)copy - (s32)heap;
    copy->seg[3] = image->seg[3];
    copy->seg[3].a -= (s32)copy - (s32)heap;
    copy->seg[4] = image->seg[4];
    copy->seg[4].a -= (s32)copy - (s32)heap;
    copy->seg[5] = image->seg[5];
    copy->seg[5].a -= (s32)copy - (s32)heap;
    copy->seg[6] = image->seg[6];
    copy->seg[6].a -= (s32)copy - (s32)heap;
    copy->seg[7] = image->seg[7];
    copy->seg[7].a -= (s32)copy - (s32)heap;
    copy->seg[8] = image->seg[8];
    copy->seg[8].a -= (s32)copy - (s32)heap;
    copy->seg[9] = image->seg[9];
    copy->seg[9].a -= (s32)copy - (s32)heap;
    copy->seg[10] = image->seg[10];
    copy->seg[10].a -= (s32)copy - (s32)heap;
    copy->seg[11] = image->seg[11];
    copy->seg[11].a -= (s32)copy - (s32)heap;
    copy->seg[12] = image->seg[12];
    copy->seg[12].a -= (s32)copy - (s32)heap;
    func_U_002947B0();
    func_U_00138C48(0);
    func_U_0028DEF8();
    D_U_001FC5D0.a = 0;
    D_U_001FC5D0.b = 0x60000;
    D_U_001FC5D0.c = 0x70000;
    D_U_001FC5D0.d = 0xB0000;
    D_U_001FC5D0.e = 0xF0000;
    D_U_001FC5D0.f = 0x160000;
    D_U_001FC5D0.g = 0x1D0000;
    D_U_001FC5D0.h = 0x1E0000;
    D_U_00240424 = 0;
    D_U_00240420 = -1;
    D_U_00240450 = -1;
    D_U_00240460 = -1;
    mp_core_transition_state_us.b = -1;
    mp_core_transition_state_us.a = -1;
    func_U_00138C48(0);
    func_U_0028B0F0();
    func_U_0027D1D0();
    func_U_0027D328();
    func_U_00298EE8();
    func_U_002858C8();
    func_U_00138C48(0);
    func_U_00293D68();
    func_U_002858C8();
    func_U_0028C578();
    func_U_002858C8();
    func_U_002879D0();
#ifndef VERSION_ASIA
    if (!D_U_0024151D) {
        switch (func_U_00192030()) {
        case 2: D_U_001A5990.language = 2; break;
        case 3: D_U_001A5990.language = 4; break;
        case 1: default: D_U_001A5990.language = 0; break;
        }
    }
#endif
#ifdef VERSION_KR
    D_U_001A5990.language = 2;
#endif
    if (!D_U_0024151D) {
        switch (func_U_00192098()) {
        case 1: D_U_001A5990.mode = 1; break;
#ifdef VERSION_ASIA
        case 0: D_U_001A5990.mode = 0; break;
        case 2: D_U_001A5990.mode = 0; break;
#else
        case 0: case 2: D_U_001A5990.mode = 0; break;
#endif
        }
    }
    func_U_00280170(D_U_002477C0, 0x80808080, 0x100);
    func_U_00139EA0(&work, 0x3FFB, 1, 0, 0, 0, 8, 8);
    func_U_001264E0(0);
    func_U_0013A1C8(&work, D_U_002477C0);
    func_U_001331A0(0, 0);
    func_U_0027BB70();
    func_U_00286208(0);
    *(volatile u32 *)0x10000810 = 0x82;
    *(volatile u32 *)0x10000800 = 0;
    func_U_00284630(D_U_00247500);
    func_U_002858C8();
}
/* localdecomp:end func_U_00285AA8 */
