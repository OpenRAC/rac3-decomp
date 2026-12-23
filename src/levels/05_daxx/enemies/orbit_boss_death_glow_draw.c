#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L05_003B2668 */
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_L05_003B27F8(u8 *, f32, f32, f32, u8);

/* Draw callback for the boss's death: two fading glow squares around it that grow as the
   progress value at pvars +0x29C approaches 0.95. */
void func_L05_003B2668(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 progress;
    f32 sin_progress;
    f32 fade;
    f32 size;
    f32 second_scale;
    u8 alpha;

    progress = *(f32 *)(pvars + 0x29C);
    *(f32 *)(pvars + 0x29C) = progress + (progress > 0.8f ? 0.02f : 0.08f);
    if (*(f32 *)(pvars + 0x29C) > 0.95f) {
        *(f32 *)(pvars + 0x29C) = 0.95f;
    }
    sin_progress = func_0038D0B0(*(f32 *)(pvars + 0x29C) * 3.1415927f * 0.5f);
    fade = func_0038D098(*(f32 *)(pvars + 0x29C) * 3.1415927f * 0.5f);
    fade = 1.0f - fade;
    alpha = (s32)((1.0f - fade) * 128.0f);
    second_scale = sin_progress * 0.6f + -0.3f + 1.0f;
    size = sin_progress * 10.0f + 5.0f;
    func_L05_003B27F8(moby, size, 0.0f, -0.2617994f, alpha);
    func_L05_003B27F8(moby, size * second_scale, 0.61086524f, -0.2617994f, alpha);
}
/* localdecomp:end func_L05_003B2668 */

/* localdecomp:start func_L05_003B27F8 */
typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 x50, x54, x58, x5C, x60, x64, x68, x6C;
    long x70, x78, x80, x88;
} S_3B27F8;
extern void func_0038D308(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern long func_00389598(s32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws one textured square of half-size scale, turned by rx and ry relative to the moby's
   orientation and set back 1.8 units along its third axis. */
void func_L05_003B27F8(u8 *moby, f32 scale, f32 rx, f32 ry, u8 alpha) {
    vu0_v4 angles;
    vu0_v4 rotation[3];
    vu0_v4 axes[3];
    vu0_v4 offset;
    vu0_v4 pos;
    S_3B27F8 quad;
    s32 i;
    s32 color;

    *(vu0_q *)&angles = 0;
    angles.x = rx;
    angles.y = ry;
    func_0038D308(rotation, &angles);
    func_0038D5F0(axes, moby + 0xC0, rotation);
    func_0038CF68(&offset, &axes[2], -1.8f);
    vec_add_ab(&pos, moby + 0x10, &offset);
    quad.x78 = func_00389598(0x3D);
    quad.x88 = ((long)alpha << 32) | 0x48;
    color = (alpha << 24) | 0x204080;
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 0;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    for (i = 0; i < 4; i++) {
        quad.m[i].x = (i & 1) == 0 ? -1.0f : 1.0f;
        quad.m[i].y = (i < 2) ? -1.0f : 1.0f;
        quad.m[i].z = 0.0f;
        quad.m[i].w = 1.0f;
        func_0038D000(&quad.m[i], &quad.m[i], axes);
        func_0038CE20(&quad.m[i], &quad.m[i], scale);
        vec_add_ba(&quad.m[i], &pos, &quad.m[i]);
    }
    quad.x50 = 0.0f;
    quad.x54 = 0.0f;
    quad.x58 = 1.0f;
    quad.x5C = 0.0f;
    quad.x60 = 0.0f;
    quad.x64 = 1.0f;
    quad.x68 = 1.0f;
    quad.x6C = 1.0f;
    func_003D2DA0(&quad, 0, 0);
}
/* localdecomp:end func_L05_003B27F8 */

/* localdecomp:start func_L05_003B29D0 */
typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_3B29D0;
extern void func_0038CF68(void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
extern long func_00389598(s32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern void func_003A9440(s32, long);
extern void func_003D2DA0(void *, void *, s32);

/* Draw callback for the final flash of the boss: a quickly growing, fading square with a
   rotating texture, followed by a second additive-looking layer. Does nothing once the progress
   value passes 1. */
void func_L05_003B29D0(u8 *moby) {
    vu0_v4 pos;
    vu0_v4 offset;
    S_3B29D0 quad;
    u8 *pvars;
    f32 progress;
    f32 size;
    f32 angle;
    f32 r;
    s32 i;
    s32 j;
    s32 alpha;
    s32 color;

    pvars = *(u8 **)(moby + 0x68);
    *(f32 *)(pvars + 0x29C) += 0.04f;
    if (*(f32 *)(pvars + 0x29C) > 1.0f) {
        *(f32 *)(pvars + 0x29C) = 1.0f;
        return;
    }
    func_0038CF68(&offset, moby + 0xE0, 1.0f);
    vec_add_ba(&pos, moby + 0x10, &offset);
    *(f32 *)(pvars + 0x298) = func_0038DAB8(*(f32 *)(pvars + 0x298), 0.05235988f);
    progress = *(f32 *)(pvars + 0x29C);
    if (progress < 0.5f) {
        size = (progress + progress) * 45.0f + 5.0f;
    } else {
        size = 50.0f;
    }
    alpha = (u8)(s32)((1.0f - progress) * 128.0f);
    quad.x78 = func_00389598(pvars[0x2C3] + 0x64);
    quad.x88 = ((long)alpha << 32) | 0x4A;
    color = (alpha << 24) | 0x808080;
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 0;
    quad.c4C = color;
    quad.c48 = color;
    quad.c44 = color;
    quad.c40 = color;
    for (i = 0; i < 4; i++) {
        quad.m[i].x = 0.0f;
        quad.m[i].y = (i & 1) == 0 ? -1.0f : 1.0f;
        quad.m[i].z = (i < 2) ? -1.0f : 1.0f;
        quad.m[i].w = 1.0f;
        func_0038D000(&quad.m[i], &quad.m[i], moby + 0xC0);
        func_0038CE20(&quad.m[i], &quad.m[i], size);
        vec_add_ba(&quad.m[i], &pos, &quad.m[i]);
    }
    angle = func_0038DB00(6.2831855f, *(f32 *)(pvars + 0x298));
    for (j = 0; j < 4; j++) {
        if (j < 2) {
            quad.uv[j][0] = func_0038D098(angle) * 0.70710677f + 0.5f;
            quad.uv[j][1] = func_0038D0B0(angle) * 0.70710677f + 0.5f;
        } else {
            quad.uv[j ^ 1][0] = func_0038D098(angle) * 0.70710677f + 0.5f;
            quad.uv[j ^ 1][1] = func_0038D0B0(angle) * 0.70710677f + 0.5f;
        }
        angle = func_0038DAB8(angle, 1.5707964f);
    }
    func_003A9440(0x47, 0x31001);
    func_003D2DA0(&quad, 0, 0);
    progress = 1.0f - progress * 0.25f;
    angle = *(f32 *)(pvars + 0x298);
    for (j = 0; j < 4; j++) {
        if (j < 2) {
            r = progress * 0.70710677f;
            quad.uv[j][0] = r * func_0038D098(angle) + 0.5f;
            r *= func_0038D0B0(angle);
            r += 0.5f;
            quad.uv[j][1] = r;
        } else {
            r = progress * 0.70710677f;
            quad.uv[j ^ 1][0] = r * func_0038D098(angle) + 0.5f;
            r *= func_0038D0B0(angle);
            r += 0.5f;
            quad.uv[j ^ 1][1] = r;
        }
        angle = func_0038DAB8(angle, 1.5707964f);
    }
    quad.x78 = func_00389598(0x68);
    quad.x80 = 0xFF9000000260L;
    quad.x70 = 5;
    quad.x88 = 0x8000000054L;
    func_003A9440(0x47, 0x53001);
    func_003D2DA0(&quad, 0, 0);
    func_003A9440(0x47, 0x5360B);
}
/* localdecomp:end func_L05_003B29D0 */

/* localdecomp:start func_L05_003B2E40 */
extern s32 func_00382498(s32, s32);
extern void func_L01_004450F0(s32, s32, s32);

/* Picks the boss's next attack at random and switches to its state (9, 12 or 15). Phase 1 only
   allows 15, phase 2 also 12, and from phase 3 all three. */
void func_L05_003B2E40(u8 *moby) {
    s32 choice;
    s32 lowest;

    lowest = 0;
    if (*(u8 *)(*(u8 **)(moby + 0x68) + 0x2B8) < 3) {
        lowest = 3 - *(u8 *)(*(u8 **)(moby + 0x68) + 0x2B8);
    }
    choice = func_00382498(lowest, 2);
    switch (choice) {
    case 0:
        func_L01_004450F0((s32) moby, 9, -1);
        return;
    case 1:
        func_L01_004450F0((s32) moby, 0xC, -1);
        return;
    case 2:
        func_L01_004450F0((s32) moby, 0xF, -1);
        return;
    }
}
/* localdecomp:end func_L05_003B2E40 */

/* localdecomp:start func_L05_003B2EF0 */
__asm__(".extern D_001D545C, 4");
typedef struct { u8 pad[0x18]; u8 *f18; } S_3B2EF0;
extern u8 D_001BBC40[];
__asm__(".extern D_001D5570, 16");
extern u8 D_001D5570[8];
extern u8 D_001A4BE0[];
extern S_3B2EF0 D_L05_001EA6C0;
extern s32 D_001D545C;
extern s32 func_L01_003FB640(void *, s32, u8 *, f32);
extern void func_L01_0043B510(s32);
extern void func_L01_004A3610(u8 *, u8 *);
extern u8 *func_L01_0045B958(u8 *);
/* Returns 1 once this moby counts as pressed: its saved progress flag or save byte is set, the
   hero is standing on it, or a walker of one of five classes rests on it. Probably a floor
   button. */
s32 func_L05_003B2EF0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *hero; u8 *hero_on; S_3B2EF0 *hit; S_3B2EF0 *hit_again;
    u8 *walker;
    s32 class_id;
    if (*(s32 *)(pvars + 0x20) != 0) {
        if (D_001BBC40[moby[0xB0] + (D_001D545C << 4)] & 0x80) return 1;
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        if (D_001D5570[*(s32 *)(pvars + 0x30)] != 0) return 1;
    }
    hero = D_001A4BE0;
    if (*(u8 **)(hero + 0x35C) == moby) {
        if (*(s32 *)(hero + 0x360) >= 2) return 1;
    }
    if (func_L01_003FB640(moby + 0x10, 1, moby, *(f32 *)(moby + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)) != 0) {
        hit = &D_L05_001EA6C0;
        if (hit->f18 != 0) {
            hero_on = D_001A4BE0;
            if (hit->f18 == *(u8 **)(hero_on + 0x25C0) && *(u8 **)(hero_on + 0x35C) == moby) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    func_L01_0043B510(moby[0xB0]);
                    func_L01_004A3610(hero_on + 0x80, hero_on + 0x90);
                }
                return 1;
            }
            hit_again = &D_L05_001EA6C0;
            if (*(u16 *)(hit_again->f18 + 0x34) & 0x20) {
                walker = func_L01_0045B958(hit_again->f18);
                if (walker != 0 && (*(u8 **)(walker + 0x88) == moby || *(u8 **)(walker + 0x84) == moby)) {
                    class_id = *(s16 *)(hit_again->f18 + 0xAA);
                    if (class_id == 0x1A4E || class_id == 0x1AA0 || class_id == 0x1BD3 || class_id == 0x16BE || class_id == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L05_003B2EF0 */
