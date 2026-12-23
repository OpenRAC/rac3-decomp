#include "common.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));

/* localdecomp:start func_L01_00423068 */
typedef struct {
    vu0_v4 pos;
    u8 p10[0x10];
    s128 *buf;
    f32 f24;
    f32 f28;
    s32 f2C;
    u8 p30[0x10];
    void *f40[4];
} S_00423068;
typedef struct {
    u8 p0[0x34];
    s32 f34;
    u8 p38[0x18];
    S_00423068 *f50;
    u8 p54[0x1A0 - 0x54];
    void *list[1];
} G_00423068;
typedef struct {
    vu0_v4 dir;
    vu0_v4 pos;
    vu0_v4 rot;
    f32 f30;
    f32 size;
    s32 lo;
    s32 hi;
    s32 idx;
    s32 f44[4];
} L_00423068;
typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 p20[4];
    u8 *f24;
    u8 p28[4];
    f32 f2C;
    u8 p30[0xC0 - 0x30];
    u8 mtx[0x40];
} O_00423068;
extern G_00423068 D_L01_001E6D80;
extern u8 D_L01_001D6B00;
extern u8 D_L01_001D6B40;
extern u8 D_L01_001D6B80;
extern f32 D_L01_001D6B94;
extern u8 D_L01_001D6AF5;
__asm__(".extern D_L01_001D6B00, 1");
__asm__(".extern D_L01_001D6B40, 1");
__asm__(".extern D_L01_001D6B80, 1");
__asm__(".extern D_L01_001D6B94, 4");
__asm__(".extern D_L01_001D6AF5, 1");
extern void func_0038D308(void *, void *);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_L01_00404808(void *, s32);
extern void func_L01_00423690(void);
extern S_00423068 D_L01_002E68E0;
void func_L01_004234E8(s128 *a0, s32 a1);
void func_L01_00423530(s128 *a0, s32 a1);
void func_L01_00423580(void);

/* Sets up this frame's quads for a screen effect in the playing scene while the scene frame is
   inside its time window: transforms the four corners onto a moby and registers the picture and
   static draw callbacks. Also sets or clears the scene's pointer to the effect record and its
   four extra mobys. */
void func_L01_00423068(L_00423068 *screen, s32 *picture, s32 noise, s32 show_noise, O_00423068 *moby, s32 a5, s32 slot) {
    s128 basis[3];
    vu0_v4 corner;
    vu0_v4 local;
    s32 keep_view;
    s32 i;
    s32 j;
    s32 c;
    s32 first_corner;
    f32 scale;
    f32 moby_scale;

    keep_view = 1;
    if ((screen->lo * 5 + 2) / 6 <= D_L01_001E6D80.f34 && D_L01_001E6D80.f34 <= (screen->hi * 5 + 2) / 6) {
        scale = -1.0f;
        if (D_L01_002E68E0.buf == 0) {
            D_L01_002E68E0.buf = (s128 *)&D_L01_001D6B00;
        }
        func_0038D308(basis, &screen->rot);
        for (i = 0; i < 4; i++) {
            *(s128 *)&local = 0;
            local.y = screen->size;
            if (i < 2) {
                local.y = -screen->size;
            }
            if (i & 1) {
                local.z = 1.0f;
            } else {
                local.z = -1.0f;
            }
            *(s128 *)&corner = *(s128 *)&local;
            func_0038D000((s128 *)&D_L01_001D6B40 + i, &corner, basis);
            if (scale < 0.0f) {
                *(s128 *)&local = ((s128 *)&D_L01_001D6B40)[i];
                func_0038CF68(&local, &local, 1.0f);
                scale = 1.0f / fabs_asm(local.z);
            }
        }
        D_L01_002E68E0.f28 = 1.0f / screen->size;
        D_L01_002E68E0.f24 = D_L01_001D6B94;
        *(s128 *)&D_L01_002E68E0.pos = *(s128 *)&screen->pos;
        func_0038D000(&D_L01_001D6B80, screen, basis);
        if (moby == 0) {
            moby = D_L01_001E6D80.list[screen->idx];
        }
        moby_scale = moby->f2C / *(f32 *)(moby->f24 + 0x24);
        first_corner = slot * 4;
        for (j = 0; j < 4; j++) {
            func_0038CF68(&corner, (s128 *)&D_L01_001D6B40 + j, screen->f30 * scale);
            func_0038D000(D_L01_002E68E0.buf + (first_corner + j), &corner, moby->mtx);
            func_0038CE20(D_L01_002E68E0.buf + (first_corner + j), D_L01_002E68E0.buf + (first_corner + j), moby_scale);
            vec_add_ba(&D_L01_002E68E0.buf[first_corner + j], &D_L01_002E68E0.buf[first_corner + j], &moby->pos);
            vec_add_ba(&D_L01_002E68E0.buf[first_corner + j], &D_L01_002E68E0.buf[first_corner + j], &D_L01_001D6B80);
        }
        if (picture != 0 && (picture[0] * 5 + 2) / 6 <= D_L01_001E6D80.f34 && D_L01_001E6D80.f34 <= (picture[1] * 5 + 2) / 6) {
            func_L01_004234E8(D_L01_002E68E0.buf + first_corner, (s32)picture);
            func_L01_00404808(func_L01_00423580, 0);
            if (picture[5] == 0) {
                keep_view = 0;
            }
        }
        if (noise != 0 && show_noise != 0) {
            func_L01_00423530(D_L01_002E68E0.buf, noise);
            func_L01_00404808(func_L01_00423690, 0);
            if (D_L01_001D6AF5 != 0) {
                keep_view = 0;
            }
        }
    } else {
        keep_view = 0;
    }
    if (keep_view != 0 && screen->f44[0] >= 0) {
        D_L01_001E6D80.f50 = &D_L01_002E68E0;
        for (c = 0; c < 4; c++) {
            if (screen->f44[c] >= 0) {
                D_L01_001E6D80.f50->f40[c] = D_L01_001E6D80.list[screen->f44[c]];
            } else {
                D_L01_001E6D80.f50->f40[c] = 0;
            }
        }
        D_L01_001E6D80.f50->f2C = a5;
    } else {
        D_L01_001E6D80.f50 = 0;
    }
}
/* localdecomp:end func_L01_00423068 */

LINKER_REMNANT("asm/levels", func_L01_004234E0);
