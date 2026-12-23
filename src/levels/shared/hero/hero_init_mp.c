#include "common.h"

/* localdecomp:start func_L39_0063A888 */
typedef int Q_0063A888 __attribute__((mode(TI)));
typedef struct V4_0063A888 {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V4_0063A888;

typedef struct VT_0063A888 {
    u8 pad0[0x20];
    void (*f20)(void *);
} VT_0063A888;

extern Q_0063A888 D_L39_0025F760;
typedef struct Glob_0063A888 {
    u8 pad0[0xA4];
    u8 bA4[1];
} Glob_0063A888;

extern Glob_0063A888 D_001A5810;
extern void func_L39_0063ED28(void *);
extern void func_L39_0061D7F8(void *, void *);
extern void func_0038D308(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_L39_00630548(void *);
extern void func_L39_0063AE10(u8 *);
extern void func_L39_0062B670(void *, s32, s32);
extern s32 func_L39_005B43C8(s32, s32);
extern void func_L01_00412E70(void *, void *, f32, f32, u8 *);
extern void func_L39_00648258();
extern void func_L39_00672C00(void *, void *);

/* Initializes a multiplayer hero for player id: binds his moby (obj, or the current one), puts
   it at the position and rotation snapped to the ground, sets up collision, camera, joint
   springs and sound handles, and fills in the default values. */
void func_L39_0063A888(u8 *hero, u8 *moby, void *position, void *rotation, s32 player_index) {
    s32 item_ids[6];
    V4_0063A888 top;
    V4_0063A888 bottom;
    Q_0063A888 va, vb, vc;
    u8 *m;
    s32 i;
    V4_0063A888 *top_ptr = &top;
    V4_0063A888 *bottom_ptr = &bottom;
    u8 *fps_cam;
    u8 *eye;
    u8 *ctl;
    s16 *ids;
    s32 *sound_handles;

    for (i = 0; i < 6; i++) {
        item_ids[i] = *(s32 *)(hero + 0x478 + i * 0x50);
    }
    if (moby == 0) {
        moby = *(u8 **)(hero + 0x2524);
    }
    ids = (s16 *)(hero + 0x1DB0);
    sound_handles = (s32 *)(hero + 0x2400);
    fps_cam = hero + 0x11A0;
    eye = hero + 0xA0;
    ctl = hero + 0x1A40;
    (*(VT_0063A888 **)(hero + 0x14))->f20(hero);
    *(s32 *)(hero + 0x2544) = player_index;
    func_L39_0063ED28(hero);
    for (i = 0; i < 6; i++) {
        item_ids[i] = *(s32 *)(hero + 0x478 + i * 0x50);
    }
    *(u8 **)(hero + 0x2524) = moby;
    *(u16 *)(moby + 0x34) |= 8;
    func_L39_0061D7F8(hero, moby);
    *(Q_0063A888 *)(*(u8 **)(hero + 0x2524) + 0x10) = *(Q_0063A888 *)position;
    *(Q_0063A888 *)(*(u8 **)(hero + 0x2524) + 0xF0) = *(Q_0063A888 *)rotation;
    *(Q_0063A888 *)(hero + 0xA0) = *(Q_0063A888 *)position;
    *(Q_0063A888 *)(hero + 0xB0) = *(Q_0063A888 *)rotation;
    m = *(u8 **)(hero + 0x2524);
    func_0038D308(m + 0xC0, m + 0xF0);
    func_0038CF68(bottom_ptr, *(u8 **)(hero + 0x2524) + 0xE0, -3.0f);
    func_0038CF68(top_ptr, *(u8 **)(hero + 0x2524) + 0xE0, 1.0f);
    __asm__("lqc2 %0, %1" : "=j"(vc) : "m"(*(V4_0063A888 *)(hero + 0xA0)));
    __asm__("lqc2 %0, %1" : "=j"(va) : "m"(top));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(va) : "j"(va), "j"(vc));
    __asm__("sqc2 %1, %0" : "=m"(top) : "j"(va) : "memory");
    __asm__("lqc2 %0, %1" : "=j"(vb) : "m"(bottom));
    __asm__("vadd.xyz %0, %1, %2" : "=j"(vb) : "j"(vb), "j"(vc));
    __asm__("sqc2 %1, %0" : "=m"(bottom) : "j"(vb));
    if (func_003D3CB0(top_ptr, bottom_ptr, 2, *(u8 **)(hero + 0x2524), 0)) {
        *(Q_0063A888 *)(hero + 0xA0) = D_L39_0025F760;
    }
    *(u16 *)(*(u8 **)(hero + 0x2524) + 0x34) |= 2;
    *(u8 **)(hero + 0x424) = *(u8 **)(hero + 0x2524);
    func_L39_00630548(hero);
    func_L39_0063AE10(hero);
    func_L39_0062B670(hero, 0, 0);
    *(s8 *)(hero + 0x2502) = -1;
    for (i = 0; i < 2; i++) {
        ids[i] = -1;
    }
    if (*(s32 *)(hero + 0x18D0) == 0) {
        *(s32 *)(hero + 0x18D0) = 1;
    }
    for (i = 0; i < 9; i++) {
        sound_handles[i] = -1;
    }
    *(f32 *)(hero + 0x2478) = 2.125f;
    *(f32 *)(hero + 0x247C) = 1.25f;
    *(s32 *)(hero + 0x10A0) = func_L39_005B43C8(0x96, 0xFA);
    *(s32 *)(hero + 0x24AC) = 0;
    *(f32 *)(hero + 0x10A4) = 0.007f;
    *(f32 *)(hero + 0x10A8) = 0.3f;
    *(f32 *)(hero + 0xFA0) = 1.16f;
    *(f32 *)(hero + 0x2498) = 37.0f;
    *(f32 *)(hero + 0x249C) = 13.0f;
    *(s32 *)(hero + 0x24B4) = 11;
    func_L01_00412E70(fps_cam, eye, *(f32 *)(hero + 0xB8), 0.0f, *(u8 **)(hero + 0x424));
    *(f32 *)(hero + 0x132C) = 1.15f;
    if (hero[0x1A14] != 0) {
        *(u8 **)(hero + 0x1288) = hero + 0x1100;
        *(u8 **)(hero + 0x128C) = hero + 0x1130;
    } else {
        *(u8 **)(hero + 0x1288) = hero + 0x20;
        *(u8 **)(hero + 0x128C) = hero + 0x60;
    }
    *(u16 *)(hero + 0x1280) |= 1;
    *(void **)(hero + 0x1284) = func_L39_00648258;
    *(s32 *)(hero + 0x12CC) = hero[0x24C9];
    *(s32 *)(hero + 0x12D8) = *(s32 *)(hero + 0x2544);
    *(u8 **)(hero + 0x12D0) = hero;
    if (D_001A5810.bA4[*(s32 *)(hero + 0x2544)] == 1) {
        *(f32 *)(hero + 0x1260) = -6.0f;
        *(f32 *)(hero + 0x12C4) = 6.0f;
        *(s32 *)(hero + 0x1268) = 0;
    }
    *(s8 *)(hero + 0x24D8) = -1;
    func_L39_00672C00(ctl, hero);
    *(s16 *)(hero + 0x2480) = 1;
    *(s16 *)(hero + 0x2510) = 4;
    *(s16 *)(hero + 0x2512) = 15;
    hero[0x250B] = 0xFF;
}
/* localdecomp:end func_L39_0063A888 */
