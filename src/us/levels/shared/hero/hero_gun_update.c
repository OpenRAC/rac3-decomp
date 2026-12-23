/* NTSC-U counterpart of func_L01_004EAB10 (src/levels/shared/L01_004E8EE0.c). */
#include "common.h"
typedef int s128 __attribute__((mode(TI)));
typedef struct M004E9888 {
    u8 pad0[16];
    s128 pos;
    u8 pad20[52 - 32];
    u16 h52;
    u8 pad36[64 - 54];
    u8 b64;
    u8 b65;
    u8 b66;
    u8 b67;
    u8 pad44[88 - 68];
    s32 w88;
    s32 w92;
    u8 pad60[156 - 96];
    s32 w156;
} M004E9888;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x18];
    s32 category;
    u8 pad1C[0x24 - 0x1C];
    s32 primary;
    s32 held;
    s32 alternate;
    s32 flags;
    u8 pad34[0xF0 - 0x34];

} Def_004EA7D8;
typedef struct {
    u8 first[0x600];
    u8 second[0x600];
} Buf_004EA7D8;
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern s32 func_L01_004E5470();
extern s32 func_L01_004E5470();
extern s32 func_L01_004E5470();
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern f32 func_00388A28(f32 a, f32 b);
#include "vu0.h"
extern f32 func_00388A28(f32 a, f32 b);
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001A4BE0[];
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_L01_00436C90(M004E9888 *, s32 *);
extern void func_L01_00436D30(u8 *, u8 *);
extern u8 D_001A4BE0[];
extern void func_L01_00436C90(M004E9888 *, s32 *);
extern void func_L01_00436D30(u8 *, u8 *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern Def_004EA7D8 D_L01_002C5640[];
extern Buf_004EA7D8 D_L01_00255900[];
extern s32 func_L01_004E5470();
extern void func_L01_00437108(void *, u8 *, s32, s32, s32, s32);
#include "vu0.h"
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern Def_004EA7D8 D_L01_002C5640[];
extern Buf_004EA7D8 D_L01_00255900[];
extern void func_L01_00436C90(M004E9888 *, s32 *);
extern void func_L01_00437108(void *, u8 *, s32, s32, s32, s32);
extern u8 D_001A4BE0[];


/* localdecomp:start func_L01_004E6D40 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x80];
    f32 x;
    f32 y;
    u8 pad88[0x8];
    u128_t rot;
    u8 padA0[0x5EC - 0xA0];
    f32 yaw;
    f32 pitch;
    u8 pad5F4[0x640 - 0x5F4];
    f32 target_yaw;
    u8 pad644[0x4];
    u8 *target;
    u8 pad64C[0x6C0 - 0x64C];
    u128_t gun_matrix[3];
    u128_t gun_pos;
    u128_t gun_rot;
    u8 pad710[0xE78 - 0x710];
    u8 *hands[2];
    u8 padE80[0x4];
    s32 holster;
    u8 padE88[0x1434 - 0xE88];
    s16 lock;
    u8 pad1436[0x16B0 - 0x1436];
    s32 camera_mode;
    u8 pad16B4[0x25C0 - 0x16B4];
    void *moby;
    u8 pad25C4[0x25CC - 0x25C4];
    s32 mode;
    u8 pad25D0[0x25E9 - 0x25D0];
    u8 active;
    u8 pad25EA[0x1];
    u8 flags;
    u8 pad25EC[0x25F4 - 0x25EC];
    u8 first_person;
    u8 pad25F5[0x2830 - 0x25F5];
    s32 anim;
    s32 item;
} H_004EAB10;
extern u8 D_001A4BE0[];
extern u8 D_001425C0[];
extern Def_004EA7D8 D_L01_002C5640[];
extern Buf_004EA7D8 D_L01_00255900[];
extern u8 D_L01_002F4580[];
extern s32 func_L01_0050DA08(s32);
extern void func_L01_004E6CB0(void);
extern s32 func_L01_004E5470();
extern void func_L01_00437108(void *, u8 *, s32, s32, s32, s32);
extern void func_L01_00436D30(u8 *, u8 *);
extern f32 func_003BEBF8(f32 *, f32, f32);
extern void func_L01_00436C90(M004E9888 *, s32 *);
extern f32 func_00388A28(f32, f32);
extern f32 func_00389380(f32, f32);
extern void func_00388BD0(void *, void *);
extern void func_003888C8(void *, void *, void *);
extern void func_00388EB8(void *, void *, void *);
extern s32 func_L01_0045D358(s32, s32, s32, s32);
/* hero_gun_update: runs the two arm layers of the firing animation (fading in at 0.24 a frame,
 * out at 0.084, or 0.3 when cut), stops firing when the held gun is done, and sets the fire
 * direction (gun_matrix, gun_rot) from the hero's matrix and angles: toward the target in mode 15,
 * else with the yaw turned by the camera's unless in first person. */
void func_L01_004E6D40(void) {
    u128_t matrix[3];
    Vec4 v;
    H_004EAB10 *hero;
    s32 i;
    f32 angle;

    if (((H_004EAB10 *)D_001A4BE0)->active && ((H_004EAB10 *)D_001A4BE0)->flags && !func_L01_0050DA08(-1)) {
        func_L01_004E6CB0();
    }
    for (i = 0; i < 2; i++) {
        s32 item;
        if (!((H_004EAB10 *)D_001A4BE0)->hands[i]) continue;
        *(u8 **)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 0x38) = D_L01_00255900[i].first;
        *(u8 **)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 0x3C) = D_L01_00255900[i].second;
        item = func_L01_004E5470(0);
        if (item == ((H_004EAB10 *)D_001A4BE0)->item) {
            Def_004EA7D8 *def = &D_L01_002C5640[D_001425C0[item]];
            s32 anim = def->held;
            if (((H_004EAB10 *)D_001A4BE0)->mode == 12) anim = def->alternate;
            if (anim != -1 && ((H_004EAB10 *)D_001A4BE0)->hands[i][0x23] != anim) {
                ((H_004EAB10 *)D_001A4BE0)->anim = anim;
                func_L01_00437108(((H_004EAB10 *)D_001A4BE0)->moby, ((H_004EAB10 *)D_001A4BE0)->hands[i], anim, 0, 8, 1);
            }
        }
        func_L01_00436D30((u8 *)((H_004EAB10 *)D_001A4BE0)->moby, ((H_004EAB10 *)D_001A4BE0)->hands[i]);
        if (((H_004EAB10 *)D_001A4BE0)->holster) {
            if (((H_004EAB10 *)D_001A4BE0)->holster == 2) {
                func_003BEBF8((f32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 8), 0.0f, 0.25f);
            } else {
                func_003BEBF8((f32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 8), 0.0f, 0.0700000003f);
            }
            if (*(f32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 8) == 0.0f) {
                func_L01_00436C90((M004E9888 *)((H_004EAB10 *)D_001A4BE0)->moby, (s32 *)&((H_004EAB10 *)D_001A4BE0)->hands[i]);
                return;
            }
        } else {
            func_003BEBF8((f32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 8), 1.0f, 0.200000003f);
            if ((((H_004EAB10 *)D_001A4BE0)->hands[i][5] & 2) && !((H_004EAB10 *)D_001A4BE0)->flags) {
                ((H_004EAB10 *)D_001A4BE0)->holster = 1;
                *(s32 *)(((H_004EAB10 *)D_001A4BE0)->hands[i] + 0x28) = 0;
                ((H_004EAB10 *)D_001A4BE0)->active = 0;
                return;
            }
        }
    }
    hero = (H_004EAB10 *)D_001A4BE0;
    if (hero->mode == 15) {
        u8 *target = hero->target;
        u128_t *m;
        if (target) {
            f32 x = hero->x;
            f32 y = hero->y;
            hero->gun_rot = hero->rot;
            ((f32 *)&hero->gun_rot)[2] = func_00388A28(*(f32 *)(target + 0x10) - x, *(f32 *)(target + 0x14) - y);
            ((f32 *)&hero->gun_rot)[1] = -hero->pitch;
        } else {
            hero->gun_rot = hero->rot;
            ((f32 *)&hero->gun_rot)[2] = func_00389380(hero->yaw, hero->target_yaw);
            ((f32 *)&hero->gun_rot)[1] = -hero->pitch;
        }
        m = ((H_004EAB10 *)D_001A4BE0)->gun_matrix;
        func_00388BD0(m, m + 4);
        qzero(m + 3);
        *(f32 *)(m + 3) = 1.0f;
        func_003888C8(m + 3, m + 3, m);
        return;
    }
    angle = 0.0f;
    if (hero->lock == 0 && (hero->camera_mode != 1 || !func_L01_0045D358(40, 2, 0, 0))) {
        u8 *camera = D_L01_002F4580;
        f32 yaw = *(f32 *)(camera + 0xF8);
        angle = func_00389380(*(f32 *)(camera + 0x1A8), yaw);
    }
    qzero(&v);
    v.f[2] = angle;
    func_00388BD0(matrix, &v);
    {
        u128_t *m = ((H_004EAB10 *)D_001A4BE0)->gun_matrix;
        u8 *moby;
        func_00388EB8(m, m, matrix);
        moby = ((H_004EAB10 *)D_001A4BE0)->moby;
        m[0] = *(u128_t *)(moby + 0xC0);
        m[1] = *(u128_t *)(moby + 0xD0);
        m[2] = *(u128_t *)(moby + 0xE0);
        qzero(&((H_004EAB10 *)D_001A4BE0)->gun_pos);
        *(f32 *)&((H_004EAB10 *)D_001A4BE0)->gun_pos = 1.0f;
        func_003888C8(&((H_004EAB10 *)D_001A4BE0)->gun_pos, &((H_004EAB10 *)D_001A4BE0)->gun_pos, ((H_004EAB10 *)D_001A4BE0)->gun_matrix);
        ((H_004EAB10 *)D_001A4BE0)->gun_rot = ((H_004EAB10 *)D_001A4BE0)->rot;
        if (!((H_004EAB10 *)D_001A4BE0)->first_person) {
            ((f32 *)&((H_004EAB10 *)D_001A4BE0)->gun_rot)[2] = func_00389380(((f32 *)&((H_004EAB10 *)D_001A4BE0)->gun_rot)[2], angle);
        }
    }
}
/* localdecomp:end func_L01_004E6D40 */
