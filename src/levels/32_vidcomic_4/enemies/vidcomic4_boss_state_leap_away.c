#include "common.h"
#include "vu0.h"

/* declared by functions of L32_003A0BB8.c, which this file was cut from */
void func_L01_004450F0(s32, s32, s32);
s32 func_L01_004561B8(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern u8 *D_L32_001DFE1C;

/* declared by functions of L32_003A44A8.c, which this file was cut from */
extern u8 *D_L32_002A3E50[];
extern s32 D_L32_001DE980;
extern s32 D_L32_001E2320;
extern u8 D_00142660[];
extern void func_L01_004AA7E8(void *, s32);
extern u8 D_L32_001DE964;
extern f32 func_003824E0(f32, f32);
void func_L32_003A52A8(void *, s32);
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA50;
extern s32 func_L01_004561B8(void *);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);
extern s32 D_L32_001DE9BC;
extern s32 func_0038CAD0(void *);
extern void func_L32_003A5850(void *arg0);

/* localdecomp:start func_L32_003A5E48 */
extern f32 D_L32_001DE8E8;
extern f32 D_L32_001DE8E4;
extern f32 D_L32_001DEA44;
extern s32 D_L32_001DE9BC;
extern s32 D_L32_001DEAD8;
extern f32 D_L32_001DE944;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DE940;
extern f32 D_L32_001DE8F4;
extern f32 D_L32_001DE934;
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE8E4, 4");
__asm__(".extern D_L32_001DEA44, 4");
__asm__(".extern D_L32_001DE9BC, 4");
__asm__(".extern D_L32_001DEAD8, 4");
__asm__(".extern D_L32_001DE944, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DE940, 4");
__asm__(".extern D_L32_001DE8F4, 4");
__asm__(".extern D_L32_001DE934, 4");
extern u8 D_L32_002A2E40[];
extern s32 D_L32_001E2320;
__asm__(".extern D_L32_001E2320, 16");
extern f32 func_L01_004395E0(void *);
extern s32 func_L01_004561B8(void *);
extern void func_L02_003BAAB0(void *, void *);
extern void func_L30_0034C8A8(void *, void *);
s32 func_L32_00349958(u8 *, s32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A4360(void *);
extern f32 func_0038DB00(f32, f32);
extern void func_L32_003A52A8(void *, s32);

/* Boss state 4: a long leap to the far end of the arena, fading out on the way up and back in on
   the way down, with particles. On landing it picks a retreat spot and turns to face or walks
   there. */
void func_L32_003A5E48(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 frame;
    f32 distance;
    f32 gravity;
    f32 x;
    f32 k;
    s32 air_frames;
    s32 half_frames;
    s32 frames_left;
    s32 lim;
    s32 alpha;
    s32 alpha_step;
    s32 was_opaque;
    s8 old_alpha;

    frame = func_L01_004395E0(moby);
    if (func_L01_004561B8(moby) != 0) {
        x = *(f32 *)(moby + 0x10);
        if (*(f32 *)(moby + 0xF8) == D_L32_001DE8E8) {
            distance = *(f32 *)(pvars + 0x178) - x;
        } else {
            distance = *(f32 *)(pvars + 0x180) - x;
        }
        gravity = D_L32_001DEA44;
        if (!(distance < 0.0f)) {
            gravity = -gravity;
        }
        lim = D_L32_001DEAD8;
        *(s32 *)(pvars + 0x128) = D_L32_001DE9BC;
        air_frames = (s32)sqrt_asm(distance * -2.0f / gravity);
        half_frames = air_frames / 2;
        *(s32 *)(pvars + 0xA8) = air_frames;
        if (lim < half_frames) {
            half_frames = lim;
        }
        *(s32 *)(pvars + 0x124) = half_frames;
        *(f32 *)(pvars + 0x90) = -gravity * (f32)air_frames;
        func_L02_003BAAB0(moby, D_L32_002A2E40);
        func_L30_0034C8A8(&D_L32_001E2320, moby);
    }
    if (*(s32 *)(pvars + 0x124) >= 0) {
        alpha_step = (s32)((*(s32 *)(pvars + 0x124) < *(s32 *)(pvars + 0xA8) ? -127.0f : 127.0f) / (f32)D_L32_001DEAD8);
        alpha = moby[0x23];
        old_alpha = alpha;
        alpha += alpha_step;
        was_opaque = (u8)old_alpha >= 0x7F;
        if (alpha < 0) {
            alpha = 0;
        }
        if (alpha >= 0x80) {
            alpha = 0x7F;
        }
        moby[0x23] = alpha;
        if ((u8)alpha < 0x7F) {
            *(u16 *)(moby + 0x34) |= 8;
        } else {
            *(u16 *)(moby + 0x34) &= ~8;
            if (!was_opaque) {
                func_L02_003BAAB0(moby, D_L32_002A2E40);
        func_L30_0034C8A8(&D_L32_001E2320, moby);
            }
        }
    }
    frames_left = *(s32 *)(pvars + 0xA8);
    if (frames_left != 0) {
        k = D_L32_001DE944;
        frames_left--;
        *(s32 *)(pvars + 0xA8) = frames_left;
        func_L32_00349958(moby, frames_left, k);
    } else {
        *(f32 *)(moby + 0x48) = 1.0f;
    }
    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140,
        D_L32_001DE9D4, D_L32_001DE9D4, D_L32_001DEA88, 0.0f, 0.0f, D_L32_001DEA44, 1, 1, 1, 0);
    if ((moby[0x60] & 2) || D_L32_001DE940 <= frame) {
        *(s32 *)(pvars + 0x124) = -1;
        moby[0x23] = 0x7F;
        *(u16 *)(moby + 0x34) &= ~8;
        *(s32 *)(pvars + 0xF4) = -1;
        func_L32_003A4360(moby);
        x = *(f32 *)(moby + 0x10);
        if (fabs_asm(*(f32 *)(pvars + 0xE0) - x) < D_L32_001DE8F4) {
            if (fabs_asm(func_0038DB00(x < *(f32 *)(pvars + 0x17C) ? D_L32_001DE8E8 : D_L32_001DE8E4, *(f32 *)(moby + 0xF8))) <= D_L32_001DE934) {
                func_L32_003A52A8(moby, 1);
            } else {
                func_L32_003A52A8(moby, 0x12);
            }
        } else {
            func_L32_003A52A8(moby, 0xD);
        }
    }
}
/* localdecomp:end func_L32_003A5E48 */

/* localdecomp:start func_L32_003A6168 */
extern f32 D_L32_001DE8E8;
extern f32 D_L32_001DE934;
extern f32 D_L32_001DE914;
extern f32 D_L32_001DEA48;
extern s32 D_L32_001DE9C8;
extern f32 D_L32_001DE944;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DE940;
extern f32 D_L32_001DEB34;
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE934, 4");
__asm__(".extern D_L32_001DE914, 4");
__asm__(".extern D_L32_001DEA48, 4");
__asm__(".extern D_L32_001DE9C8, 4");
__asm__(".extern D_L32_001DE944, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DE940, 4");
__asm__(".extern D_L32_001DEB34, 4");
extern f32 func_L01_004395E0(void *);
s32 func_L32_00349958(u8 *, s32, f32);
s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
void func_L32_003A52A8(void *, s32);

typedef struct {
    u8 pad0[0x90];
    f32 speed;      /* 0x90 */
    u8 pad94[0x14];
    s32 timer;      /* 0xA8 */
    u8 padAC[0x54];
    s32 facing;       /* 0x100 */
    u8 pad104[0xC];
    s32 collision;       /* 0x110 */
    u8 pad114[0x14];
    s32 cooldown;       /* 0x128 */
    u8 pad12C[8];
    s32 hero_near_x; /* 0x134 */
    s32 hero_near_z; /* 0x138 */
    u8 pad13C[4];
    u8 f140[0x10];  /* 0x140 */
} S_003A6168;

/* Boss state 5, knocked back: slides away for a time set by the speed, then goes into a melee
   swing, early if the hero is already in range. */
void func_L32_003A6168(void *moby) {
    S_003A6168 *pvars = *(S_003A6168 **)((u8 *)moby + 0x68);
    f32 frame;
    f32 speed;
    s32 frames_left;

    frame = func_L01_004395E0(moby);
    if (func_L01_004561B8(moby) != 0) {
        if (fabs_asm(*(f32 *)((u8 *)moby + 0xF8) - D_L32_001DE8E8) < D_L32_001DE934) {
            speed = -D_L32_001DE914;
        } else {
            speed = D_L32_001DE914;
        }
        pvars->timer = fabs_asm(speed) / D_L32_001DEA48;
        pvars->speed = speed;
        if (pvars->cooldown < D_L32_001DE9C8) {
            pvars->cooldown = D_L32_001DE9C8;
        }
    }
    frames_left = pvars->timer;
    if (frames_left != 0) {
        frames_left--;
        pvars->timer = frames_left;
        func_L32_00349958(moby, frames_left, D_L32_001DE944);
    } else {
        *(f32 *)((u8 *)moby + 0x48) = 1.0f;
    }
    pvars->collision = func_L30_0034D1E8(moby, (u8 *)moby + 0x10, &pvars->speed, pvars->f140,
        D_L32_001DE9D4, D_L32_001DE9D4, D_L32_001DEA88, 0.0f, 0.0f, D_L32_001DEA48, 1, 1, 1, 0);
    if ((*(u8 *)((u8 *)moby + 0x60) & 2) || D_L32_001DE940 <= frame) {
        func_L32_003A52A8(moby, pvars->facing != 0 ? 16 : 15);
    }
    if (D_L32_001DEB34 <= frame && pvars->hero_near_x != 0 && pvars->hero_near_z != 0) {
        func_L32_003A52A8(moby, pvars->facing != 0 ? 16 : 15);
    }
}
/* localdecomp:end func_L32_003A6168 */

/* localdecomp:start func_L32_003A6308 */
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA50;
extern s32 D_L32_001DE990;
extern s32 D_L32_001DEA74;
extern u8 D_L32_001DE964;
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DE990, 4");
__asm__(".extern D_L32_001DEA74, 4");
__asm__(".extern D_L32_001DE964, 1");
extern s32 func_L01_004561B8(void *);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);
extern s32 func_0038CAD0(void *);
extern void func_L32_003A5850(void *arg0);

/* Boss state 6: waits for its timer while moving with collision. If a melee swing hit earlier
   and the hero is in front it goes to state 0x11; otherwise it chooses the next attack when the
   timer ends. */
void func_L32_003A6308(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 collision, a, b;
    if (func_L01_004561B8(moby)) {
        *(s32 *)(pvars + 0xA8) = D_L32_001DE990;
    }
    collision = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_L32_001DE9D4, D_L32_001DE9D4, D_L32_001DEA88, 0.0f, 0.0f, D_L32_001DEA50, 1, 1, 1, 0);
    a = D_L32_001DE990;
    b = D_L32_001DEA74;
    *(s32 *)(pvars + 0x110) = collision;
    if (*(s32 *)(pvars + 0xA8) < a - b && D_L32_001DE964 && *(s32 *)(pvars + 0xFC)) {
        func_L32_003A52A8(moby, 0x11);
    } else if (func_0038CAD0(pvars + 0xA8)) {
        func_L32_003A5850(moby);
    }
}
/* localdecomp:end func_L32_003A6308 */

/* localdecomp:start func_L32_003A63E0 */
extern f32 D_L32_001DE994;
extern f32 D_L32_001DE950;
extern f32 D_L32_001DE998;
extern f32 D_L32_001DE9B0;
extern f32 D_L32_001DE9A8;
extern f32 D_L32_001DE9AC;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA80;
extern f32 D_L32_001DEA50;
__asm__(".extern D_L32_001DE994, 4");
__asm__(".extern D_L32_001DE950, 4");
__asm__(".extern D_L32_001DE998, 4");
__asm__(".extern D_L32_001DE9B0, 4");
__asm__(".extern D_L32_001DE9A8, 4");
__asm__(".extern D_L32_001DE9AC, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA80, 4");
__asm__(".extern D_L32_001DEA50, 4");
extern f32 func_L01_004395E0(void *);
extern void func_L32_003A4270(void *);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);

/* Boss state 7, jump take-off: at a set animation frame it computes the vertical and horizontal
   speeds needed to reach the target x. It goes to state 8 when the animation ends, or 9 if
   already falling. */
void func_L32_003A63E0(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 gravity_vec[4] __attribute__((aligned(16)));
    f32 frame;
    f32 distance;
    f32 height;
    f32 negative_min;
    f32 gravity;
    f32 z_speed;
    s32 air_frames;

    frame = func_L01_004395E0(moby);
    if (func_L01_004561B8(moby) != 0) {
        func_L32_003A4270(moby);
        *(s32 *)(pvars + 0x120) = 0;
        *(f32 *)(pvars + 0x90) = 0.0f;
    }
    if (D_L32_001DE994 <= frame && *(s32 *)(pvars + 0x120) == 0 && moby[0x42] == moby[0x43]) {
        *(s32 *)(pvars + 0x120) = 1;
        negative_min = -D_L32_001DE998;
        distance = *(f32 *)(pvars + 0xE0) - *(f32 *)(moby + 0x10);
        if (negative_min < distance && distance <= 0.0f) {
            distance = negative_min;
        }
        if (0.0f <= distance && distance < D_L32_001DE998) {
            distance = D_L32_001DE998;
        }
        height = D_L32_001DE9B0 * fabs_asm(distance);
        if (D_L32_001DE9A8 < height) {
            height = D_L32_001DE9A8;
        } else if (height < D_L32_001DE9AC) {
            height = D_L32_001DE9AC;
        }
        gravity = D_L32_001DE950;
        z_speed = sqrt_asm(gravity * -2.0f * height);
        *(f32 *)(pvars + 0x98) = z_speed;
        air_frames = (s32)fabs_asm((z_speed + z_speed) / gravity);
        if (air_frames <= 0) {
            air_frames = 1;
        }
        *(f32 *)(pvars + 0x90) = distance / (f32)air_frames;
    }
    qzero(gravity_vec);
    gravity_vec[2] = D_L32_001DE950;
    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, gravity_vec, D_L32_001DE9D4, D_L32_001DE9D4,
                          D_L32_001DEA88, D_L32_001DEA80, 0.0f, D_L32_001DEA50, 1, 1, 1, 0);
    if (moby[0x60] & 2) {
        func_L32_003A52A8(moby, 8);
    }
    if (*(s32 *)(pvars + 0x120) == 1 && *(f32 *)(pvars + 0x98) <= 0.0f) {
        func_L32_003A52A8(moby, 9);
    }
}
/* localdecomp:end func_L32_003A63E0 */

/* localdecomp:start func_L32_003A6608 */
extern f32 D_L32_001DE950;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA80;
extern f32 D_L32_001DEA50;
__asm__(".extern D_L32_001DE950, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA80, 4");
__asm__(".extern D_L32_001DEA50, 4");
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);

/* Boss state 8, rising: moves under gravity and goes to state 9 at the top of the jump or on a
   collision. */
void func_L32_003A6608(void *moby) {
    u8 *pvars = *(u8 **)((u8 *)moby + 0x68);
    f32 gravity_vec[4] __attribute__((aligned(16)));
    s32 collision;

    qzero(gravity_vec);
    gravity_vec[2] = D_L32_001DE950;
    collision = func_L30_0034D1E8(moby, (u8 *)moby + 0x10, pvars + 0x90, gravity_vec, D_L32_001DE9D4, D_L32_001DE9D4,
                          D_L32_001DEA88, D_L32_001DEA80, 0.0f, D_L32_001DEA50, 1, 1, 1, 0);
    *(s32 *)(pvars + 0x110) = collision;
    if (*(f32 *)(pvars + 0x98) <= 0.0f || collision != 0) {
        func_L32_003A52A8(moby, 9);
    }
}
/* localdecomp:end func_L32_003A6608 */

/* localdecomp:start func_L32_003A66B0 */
extern f32 D_L32_001DE9A0;
extern f32 D_L32_001DE99C;
extern f32 D_L32_001DE950;
extern f32 D_L32_001DEA80;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA4C;
extern f32 D_L32_001DE9B4;
extern f32 D_L32_001DE9A4;
extern f32 D_L32_001DE938;
__asm__(".extern D_L32_001DE9A0, 4");
__asm__(".extern D_L32_001DE99C, 4");
__asm__(".extern D_L32_001DE950, 4");
__asm__(".extern D_L32_001DEA80, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA4C, 4");
__asm__(".extern D_L32_001DE9B4, 4");
__asm__(".extern D_L32_001DE9A4, 4");
__asm__(".extern D_L32_001DE938, 4");
extern f32 func_L32_00348900(u8 *);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern s32 func_L32_00349630(void *, void *, f32, f32, f32, f32, f32, f32, f32);
extern void func_L30_0034CB68(void *, void *, s32, s32, void *, s32, f32, f32);
extern void func_L32_003A52A8(void *, s32);

/* Boss state 9, falling and landing: falls with the animation matched to the height, damaging
   what it hits on the way. Once landed, the next state depends on the attack mode and where the
   hero is. */
void func_L32_003A66B0(void *moby_ptr) {
    u8 *moby = moby_ptr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 gravity_vec[4] __attribute__((aligned(16)));
    f32 frame;
    s32 past_early_frame;
    s32 anim_done;
    s32 mode;

    frame = func_L32_00348900(moby);
    past_early_frame = 1;
    if (!(D_L32_001DE9A0 <= frame)) {
        past_early_frame = 0;
    }
    anim_done = 0;
    if ((moby[0x60] & 2) || D_L32_001DE99C <= frame) {
        anim_done = 1;
    }
    qzero(gravity_vec);
    gravity_vec[2] = D_L32_001DE950;
    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, gravity_vec, D_L32_001DE9D4, D_L32_001DE9D4,
                          D_L32_001DEA88, *(s32 *)(pvars + 0x110) == 0 ? D_L32_001DEA80 : 0.0f, 0.0f,
                          D_L32_001DEA4C, 1, 1, 1, 0);
    if (*(s32 *)(pvars + 0x110) == 0) {
        func_L32_00349630(moby, moby + 0x10, D_L32_001DE9D4, *(f32 *)(pvars + 0x98), D_L32_001DE950,
                          D_L32_001DE9B4, D_L32_001DE9A4, D_L32_001DE950, D_L32_001DE9D4);
        func_L30_0034CB68(moby, gravity_vec, 1, -1, moby + 0x10, 0, (f32)pvars[0x44], D_L32_001DE938);
    } else {
        *(f32 *)(moby + 0x48) = 1.0f;
        *(f32 *)(pvars + 0x90) = 0.0f;
    }
    mode = *(s32 *)(pvars + 0xF4);
    if (mode == -3 && anim_done) {
        func_L32_003A52A8(moby, 0x11);
    } else if (mode == -1 || mode == 0 || mode == 2) {
        if (*(s32 *)(pvars + 0x100) != 0 ? *(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0x17C)
                                      : *(f32 *)(pvars + 0x17C) < *(f32 *)(moby + 0x10)) {
            if (past_early_frame) {
                func_L32_003A52A8(moby, 0x12);
            }
        } else if (anim_done) {
            func_L32_003A52A8(moby, mode == -1 ? 1 : (mode == 0 ? 10 : 0x14));
        }
    } else if (mode == 1) {
        if (*(s32 *)(pvars + 0xFC) != 0) {
            if (anim_done) {
                func_L32_003A52A8(moby, 0xE);
            }
        } else if (past_early_frame) {
            func_L32_003A52A8(moby, 0x12);
        }
    }
}
/* localdecomp:end func_L32_003A66B0 */

/* localdecomp:start func_L32_003A6920 */
__asm__(".extern D_L32_001DEACC, 4");
__asm__(".extern D_L32_001DEAC8, 4");
__asm__(".extern D_L32_001DEAB8, 4");
__asm__(".extern D_L32_001DEAB4, 4");
__asm__(".extern D_L32_001DEABC, 4");
__asm__(".extern D_L32_001DEAD4, 4");
__asm__(".extern D_L32_001DEAC4, 4");
__asm__(".extern D_L32_001DE9CC, 4");
__asm__(".extern D_L32_001DEB38, 4");
__asm__(".extern D_L32_001DEAD0, 4");
extern f32 D_L32_001DEACC;
extern f32 D_L32_001DEAC8;
extern s32 D_L32_001DEAB8;
extern s32 D_L32_001DEAB4;
extern f32 D_L32_001DEABC;
extern s32 D_L32_001DEAD4;
extern f32 D_L32_001DEAC4;
extern f32 D_L32_001DE9CC;
extern f32 D_L32_001DEB38;
extern f32 D_L32_001DEAD0;
extern s32 D_L32_001DF9C0;
extern u8 D_001A4C60[];
extern u8 *D_L32_002A3E50[];

typedef struct {
    u8 pad0[0x10];
    f32 x, y, z;
    u8 pad1C[0x23 - 0x1C];
    u8 alpha;
    u8 *cls;
    u8 pad28[0x34 - 0x28];
    u16 flags;
    u8 pad36[0x98 - 0x36];
    s32 collision_data;
    u8 pad9C[0xF8 - 0x9C];
    f32 yaw;
} M_003A6920;

extern f32 func_L03_0034B440(f32, f32, f32, s32, s32, s32);
extern void func_003C2F58(void *, s32, void *);
extern f32 func_003C4088(f32, f32, f32);
extern void func_L30_0034C958(vu0_v4 *, f32);
extern u8 *func_L32_003B47A0(void *, void *, f32);
extern void func_L01_004AA7E8(void *, s32);
extern s32 func_0038CAD0(void *);
extern void func_L32_003A52A8(void *, s32);

/* Boss state 11: fades in two mobys either side of it, then lobs projectiles from one of them in
   a sweep across the arena, fades them out and goes to state 12. */
void func_L32_003A6920(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 near_x;
    f32 far_x;
    f32 progress;
    f32 fade;
    f32 x;
    f32 offset;
    s32 i;
    s32 placed;
    u8 *projectile;
    vu0_v4 origin;
    vu0_v4 target;

    if (func_L01_004561B8(moby) != 0) {
        (*(M_003A6920 **)(pvars + 0x16C))->flags &= ~0x41;
        (*(M_003A6920 **)(pvars + 0x16C))->flags |= *(u16 *)((*(M_003A6920 **)(pvars + 0x16C))->cls + 0x44) & 0x1000;
        (*(M_003A6920 **)(pvars + 0x16C))->collision_data = *(s32 *)((*(M_003A6920 **)(pvars + 0x16C))->cls + 0x10);
        (*(M_003A6920 **)(pvars + 0x170))->flags &= ~0x41;
        (*(M_003A6920 **)(pvars + 0x170))->flags |= *(u16 *)((*(M_003A6920 **)(pvars + 0x170))->cls + 0x44) & 0x1000;
        (*(M_003A6920 **)(pvars + 0x170))->collision_data = *(s32 *)((*(M_003A6920 **)(pvars + 0x170))->cls + 0x10);
        (*(M_003A6920 **)(pvars + 0x16C))->x = (*(M_003A6920 **)(pvars + 0x170))->x = *(f32 *)(moby + 0x10);
        (*(M_003A6920 **)(pvars + 0x16C))->y = *(f32 *)(moby + 0x14) - D_L32_001DEACC;
        (*(M_003A6920 **)(pvars + 0x170))->y = *(f32 *)(moby + 0x14) + D_L32_001DEACC;
        (*(M_003A6920 **)(pvars + 0x16C))->z = (*(M_003A6920 **)(pvars + 0x170))->z = *(f32 *)(moby + 0x18) + D_L32_001DEAC8;
        (*(M_003A6920 **)(pvars + 0x16C))->yaw = (*(M_003A6920 **)(pvars + 0x170))->yaw = *(f32 *)(moby + 0xF8);
        (*(M_003A6920 **)(pvars + 0x16C))->alpha = (*(M_003A6920 **)(pvars + 0x170))->alpha = 0;
        *(s32 *)(pvars + 0x11C) = 0;
        *(s32 *)(pvars + 0xA8) = D_L32_001DEAB8 - 1;
    }
    if (*(s32 *)(pvars + 0x11C) == 0) {
        fade = func_L03_0034B440((f32)*(s32 *)(pvars + 0xA8), (f32)D_L32_001DEAB8, 1.0f, 1, 0, 0);
        (*(M_003A6920 **)(pvars + 0x16C))->alpha = (*(M_003A6920 **)(pvars + 0x170))->alpha = (s32)(fade * 127.0f);
        if (func_0038CAD0(pvars + 0xA8) != 0) {
            *(s32 *)(pvars + 0xA8) = D_L32_001DEAB4 - 1;
            *(s32 *)(pvars + 0x11C) = 1;
            (*(M_003A6920 **)(pvars + 0x16C))->alpha = (*(M_003A6920 **)(pvars + 0x170))->alpha = 0x7F;
        }
    }
    if (*(s32 *)(pvars + 0x11C) == 1) {
        x = *(f32 *)(moby + 0x10);
        if (*(s32 *)(pvars + 0x100) != 0) {
            offset = -D_L32_001DEABC;
            near_x = x + offset;
        } else {
            near_x = x + D_L32_001DEABC;
        }
        if (*(s32 *)(pvars + 0x100) == 0) {
            far_x = *(f32 *)(pvars + 0x180) - D_L32_001DEABC;
        } else {
            far_x = *(f32 *)(pvars + 0x178) + D_L32_001DEABC;
        }
        progress = func_L03_0034B440((f32)*(s32 *)(pvars + 0xA8), (f32)D_L32_001DEAB4, 1.0f, 1, 0, 0);
        if (D_L32_001DF9C0 % D_L32_001DEAD4 == 0) {
            placed = 0;
            func_003C2F58(*(void **)(pvars + 0x170), 0, &origin);
            target = *(vu0_v4 *)D_001A4C60;
            target.x = func_003C4088(far_x, near_x, progress);
            target.z = *(f32 *)(pvars + 0x174) + D_L32_001DEAC4;
            func_L30_0034C958(&target, D_L32_001DE9CC);
            origin.y += D_L32_001DEB38 * (1.0f - progress);
            projectile = func_L32_003B47A0(&origin, &target, D_L32_001DEAD0);
            for (i = 0; i < 32 && !placed; i++) {
                if (D_L32_002A3E50[i] == 0) {
                    D_L32_002A3E50[i] = projectile;
                    placed = 1;
                }
            }
        }
        if (func_0038CAD0(pvars + 0xA8) != 0) {
            *(s32 *)(pvars + 0xA8) = D_L32_001DEAB8;
            *(s32 *)(pvars + 0x11C) = 2;
        }
    }
    if (*(s32 *)(pvars + 0x11C) == 2) {
        fade = func_L03_0034B440((f32)*(s32 *)(pvars + 0xA8), (f32)D_L32_001DEAB8, 1.0f, 0, 0, 0);
        (*(M_003A6920 **)(pvars + 0x16C))->alpha = (*(M_003A6920 **)(pvars + 0x170))->alpha = (s32)(fade * 127.0f);
        if (func_0038CAD0(pvars + 0xA8) != 0) {
            (*(M_003A6920 **)(pvars + 0x16C))->flags |= 0x41;
            (*(M_003A6920 **)(pvars + 0x16C))->flags &= ~0x1000;
            (*(M_003A6920 **)(pvars + 0x16C))->collision_data = 0;
            func_L01_004AA7E8(*(void **)(pvars + 0x16C), 1);
            (*(M_003A6920 **)(pvars + 0x170))->flags |= 0x41;
            (*(M_003A6920 **)(pvars + 0x170))->flags &= ~0x1000;
            (*(M_003A6920 **)(pvars + 0x170))->collision_data = 0;
            func_L01_004AA7E8(*(void **)(pvars + 0x170), 1);
            func_L32_003A52A8(moby, 0xC);
        }
    }
}
/* localdecomp:end func_L32_003A6920 */

/* localdecomp:start func_L32_003A6D70 */
__asm__(".extern D_L32_001DEA74, 4");
__asm__(".extern D_L32_001DE8F0, 4");
__asm__(".extern D_L32_001DE8EC, 4");
__asm__(".extern D_L32_001DEA84, 4");
__asm__(".extern D_L32_001DE8DC, 4");
__asm__(".extern D_L32_001DE8F4, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DE9D8, 4");
extern s32 D_L32_001DEA74;
extern f32 D_L32_001DE8F0;
extern f32 D_L32_001DE8EC;
extern f32 D_L32_001DEA84;
extern f32 D_L32_001DE8DC;
extern f32 D_L32_001DE8F4;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA50;
extern f32 D_L32_001DE9D8;
extern u8 D_001A4C60[];
extern s32 D_001A4BE0[];
extern s32 func_L01_004561B8(void *);
extern void func_L32_003A4360(void *);
extern void func_003C3A10(void *, s32, s32, s32);
extern void func_L31_00346B10(void *, void *, f32, f32, f32, f32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);
extern f32 func_0038CF00(void *, void *);

/* Boss state 13: walks to its target x, playing one of two walk animations by direction at a
   matching speed, and switches to the current attack's next state when the hero crosses over,
   comes into range or the target is reached. */
void func_L32_003A6D70(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 anim_speed;
    f32 x;

    if (func_L01_004561B8(moby) != 0) {
        func_L32_003A4360(moby);
    }
    if (*(s32 *)(pvars + 0x100) != 0 ? *(f32 *)(pvars + 0x90) > 0.0f : *(f32 *)(pvars + 0x90) < 0.0f) {
        if (moby[0x43] != 4) {
            func_003C3A10(moby, 4, 0, D_L32_001DEA74);
        }
        *(f32 *)(moby + 0x48) = D_L32_001DE8F0 * fabs_asm(*(f32 *)(pvars + 0x90)) / D_L32_001DEA84;
    } else {
        if (moby[0x43] != 3) {
            func_003C3A10(moby, 3, 0, D_L32_001DEA74);
        }
        *(f32 *)(moby + 0x48) = D_L32_001DE8EC * fabs_asm(*(f32 *)(pvars + 0x90)) / D_L32_001DEA84;
    }
    func_L31_00346B10(moby, pvars + 0x90, *(f32 *)(pvars + 0xE0), D_L32_001DE8F4, D_L32_001DEA84, D_L32_001DE8DC, D_L32_001DE8DC);
    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_L32_001DE9D4, D_L32_001DE9D4,
                                            D_L32_001DEA88, D_L32_001DEA84, 0.0f, D_L32_001DEA50, 1, 1, 1, 0);
    anim_speed = *(f32 *)(moby + 0x48);
    if (anim_speed > 5.0f) {
        *(f32 *)(moby + 0x48) = 5.0f;
    } else if (anim_speed < 0.5f) {
        *(f32 *)(moby + 0x48) = 0.5f;
    }
    /* hero pos.x (struct Hero +0x80) */
    if ((*(f32 *)((u8 *)D_001A4BE0 + 0x80) - *(f32 *)(moby + 0x10)) * (*(f32 *)(pvars + 0xE0) - *(f32 *)(moby + 0x10)) > 0.0f) {
        if (*(s32 *)(pvars + 0xF4) == 1) {
            func_L32_003A52A8(moby, 0x12);
        }
        if (*(s32 *)(pvars + 0xF4) == 2 || *(s32 *)(pvars + 0xF4) == 0) {
            func_L32_003A52A8(moby, 7);
        }
    }
    if (func_0038CF00(moby + 0x10, D_001A4C60) < D_L32_001DE9D8 && *(s32 *)(pvars + 0xFC) != 0 && *(s32 *)(pvars + 0xF0) != 0) {
        func_L32_003A52A8(moby, *(s32 *)(pvars + 0x100) != 0 ? 0x10 : 0xF);
        return;
    }
    if (fabs_asm(*(f32 *)(pvars + 0xE0) - *(f32 *)(moby + 0x10)) < D_L32_001DE8F4) {
        x = *(f32 *)(moby + 0x10);
        if (*(s32 *)(pvars + 0xF4) == 1) {
            func_L32_003A52A8(moby, *(s32 *)(pvars + 0xFC) != 0 ? 7 : 0x12);
        } else if (*(s32 *)(pvars + 0xF4) == 0 || *(s32 *)(pvars + 0xF4) == 2) {
            if (*(s32 *)(pvars + 0x100) != 0 ? x < *(f32 *)(pvars + 0x17C) : *(f32 *)(pvars + 0x17C) < x) {
                func_L32_003A52A8(moby, 0x12);
            } else {
                func_L32_003A52A8(moby, *(s32 *)(pvars + 0xF4) == 0 ? 0xA : 0x14);
            }
        } else if (*(s32 *)(pvars + 0xF4) == -1) {
            func_L32_003A52A8(moby, 0x12);
        }
    }
}
/* localdecomp:end func_L32_003A6D70 */

/* localdecomp:start func_L32_003A70A0 */
__asm__(".extern D_L32_001DE8DC, 4");
__asm__(".extern D_L32_001DE8F4, 4");
__asm__(".extern D_L32_001DEA84, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DE8EC, 4");
__asm__(".extern D_L32_001DE93C, 4");
extern f32 D_L32_001DE8DC;
extern f32 D_L32_001DE8F4;
extern f32 D_L32_001DEA84;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA50;
extern f32 D_L32_001DE8EC;
extern s32 D_L32_001DE93C;
extern u8 D_001A4C60[];
extern void func_L31_00346B10(void *, void *, f32, f32, f32, f32, f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);

/* Boss state 14: runs at the hero. If it loses him it turns (state 0x12); once he has been
   within melee range for long enough it swings. */
void func_L32_003A70A0(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 anim_speed;
    s32 collision;

    func_L31_00346B10(moby, pvars + 0x90, *(f32 *)D_001A4C60, D_L32_001DE8F4, D_L32_001DEA84, D_L32_001DE8DC, D_L32_001DE8DC);
    collision = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_L32_001DE9D4, D_L32_001DE9D4,
                                            D_L32_001DEA88, D_L32_001DEA84, 0.0f, D_L32_001DEA50, 1, 1, 1, 0);
    anim_speed = D_L32_001DE8EC * fabs_asm(*(f32 *)(pvars + 0x90)) / D_L32_001DEA84;
    *(s32 *)(pvars + 0x110) = collision;
    *(f32 *)(moby + 0x48) = anim_speed;
    if (anim_speed > 5.0f) {
        *(f32 *)(moby + 0x48) = 5.0f;
    } else if (anim_speed < 0.5f) {
        *(f32 *)(moby + 0x48) = 0.5f;
    }
    if (*(s32 *)(pvars + 0xFC) == 0 || *(s32 *)(pvars + 0x12C) == 0) {
        func_L32_003A52A8(moby, 0x12);
    } else if (*(s32 *)(pvars + 0x134) != 0 && *(s32 *)(pvars + 0x138) != 0 && *(s32 *)(pvars + 0xF0) != 0) {
        s32 delay = D_L32_001DE93C;
        if (delay < ++*(s32 *)(pvars + 0x108)) {
            func_L32_003A52A8(moby, *(s32 *)(pvars + 0x100) != 0 ? 0x10 : 0xF);
        }
    }
}
/* localdecomp:end func_L32_003A70A0 */

/* localdecomp:start func_L32_003A7210 */
__asm__(".extern D_L32_001DE9E0, 4");
__asm__(".extern D_L32_001DEA08, 4");
__asm__(".extern D_L32_001DEA04, 4");
__asm__(".extern D_L32_001DEA34, 4");
__asm__(".extern D_L32_001DEA30, 4");
__asm__(".extern D_L32_001DEA38, 4");
__asm__(".extern D_L32_001DEA8C, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA54, 4");
__asm__(".extern D_L32_001DE9F8, 4");
__asm__(".extern D_L32_001DE9F4, 4");
__asm__(".extern D_L32_001DEA24, 4");
__asm__(".extern D_L32_001DEA20, 4");
__asm__(".extern D_L32_001DE90C, 4");
__asm__(".extern D_L32_001DE910, 4");
__asm__(".extern D_L32_001DE9EC, 4");
__asm__(".extern D_L32_001DE9FC, 4");
__asm__(".extern D_L32_001DEA18, 4");
__asm__(".extern D_L32_001DEA28, 4");
__asm__(".extern D_L32_001DE9C4, 4");
__asm__(".extern D_L32_001DE930, 4");
__asm__(".extern D_L32_001DE9B8, 4");
__asm__(".extern D_L32_001DEA3C, 4");
__asm__(".extern D_L32_001DE964, 1");
extern f32 D_L32_001DE9E0;
extern f32 D_L32_001DEA08;
extern f32 D_L32_001DEA04;
extern f32 D_L32_001DEA34;
extern f32 D_L32_001DEA30;
extern f32 D_L32_001DEA38;
extern f32 D_L32_001DEA8C;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA54;
extern f32 D_L32_001DE9F8;
extern f32 D_L32_001DE9F4;
extern f32 D_L32_001DEA24;
extern f32 D_L32_001DEA20;
extern f32 D_L32_001DE90C;
extern f32 D_L32_001DE910;
extern f32 D_L32_001DE9EC;
extern f32 D_L32_001DE9FC;
extern f32 D_L32_001DEA18;
extern f32 D_L32_001DEA28;
extern f32 D_L32_001DE9C4;
extern f32 D_L32_001DE930;
extern f32 D_L32_001DE9B8;
extern s32 D_L32_001DEA3C;
extern u8 D_L32_001DE964;
extern u8 *D_001E9998 __attribute__((section(".data")));
extern u8 D_001A4C60[];
extern f32 func_L01_004395E0(void *);
extern s32 func_L01_004561B8(void *);
extern s32 func_00382498(s32, s32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 func_L30_0034CE78(u8 *);
extern void func_003C2F58(void *, s32, void *);
extern void func_L32_00347FE8(u8 *, void *, f32, f32, s32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);
extern void func_L32_003A5850(void *arg0);

typedef struct {
    f32 x, y, z, w;
} V_003A7210 __attribute__((aligned(16)));

typedef struct {
    u8 pad0[0x84];
    f32 f84;
    u8 pad88[0x25C0 - 0x88];
    u8 *p25C0;
} S_1A4BE0_003A7210;
extern s32 D_001A4BE0[];

/* Boss states 15 and 16, the two melee swings: the entry state decides how many swings follow.
   The boss lunges and damages the hero during set animation frames, alternates swings while any
   remain, then chooses what to do next. */
void func_L32_003A7210(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 frame;
    f32 move_speed;

    frame = func_L01_004395E0(moby);
    if (func_L01_004561B8(moby) != 0) {
        if (moby[0x94] == 0xD) {
            *(s32 *)(pvars + 0x120) = 1;
        } else if (moby[0x94] == 4) {
            *(s32 *)(pvars + 0x120) = 2;
        } else if (moby[0x94] == 0xF || moby[0x94] == 0x10) {
            *(f32 *)(moby + 0x48) = D_L32_001DE9E0;
            if (*(s32 *)(pvars + 0x120) <= 0) {
                *(s32 *)(pvars + 0x120) = 1;
            }
        } else if (moby[0x94] == 0xE) {
            s32 swings = func_00382498(2, 3);
            *(s32 *)(pvars + 0x120) = swings;
            *(s32 *)(pvars + 0x11C) = swings == 3 && func_00382498(0, D_L32_001DEA3C) == 0;
        } else {
            *(s32 *)(pvars + 0x120) = 2;
        }
        *(f32 *)(pvars + 0x90) = 0.0f;
    }
    if ((moby[0x20] == 0xF && D_L32_001DEA08 < frame && frame < D_L32_001DEA04)
        || (moby[0x20] == 0x10 && D_L32_001DEA34 < frame && frame < D_L32_001DEA30)) {
        f32 o = *(f32 *)(pvars + 0x90);
        f32 k;
        f32 swings;

        if (*(s32 *)(pvars + 0x100) != 0) {
            k = -D_L32_001DEA38;
            swings = o + k;
        } else {
            k = D_L32_001DEA38;
            swings = o + k;
        }
        *(f32 *)(pvars + 0x90) = swings;
        move_speed = D_L32_001DEA8C;
    } else {
        move_speed = 0.0f;
    }
    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_L32_001DE9D4, D_L32_001DE9D4,
                                            D_L32_001DEA88, move_speed, D_L32_001DEA54, 0.0f, 1, 1, 1, 0);
    if ((moby[0x20] == 0xF && D_L32_001DE9F8 < frame && frame < D_L32_001DE9F4)
        || (moby[0x20] == 0x10 && D_L32_001DEA24 < frame && frame < D_L32_001DEA20 && *(s32 *)(pvars + 0xFC) != 0)) {
        V_003A7210 a;
        V_003A7210 b;
        V_003A7210 d;
        f32 s;
        f32 o;
        f32 k;
        f32 swings;

        qzero(&a);
        s = 1.0f;
        if (*(s32 *)(pvars + 0x100) != 0) {
            s = -1.0f;
        }
        b.x = *(f32 *)(moby + 0x10);
        a.x = s;
        b.y = ((S_1A4BE0_003A7210 *)D_001A4BE0)->f84;
        b.z = *(f32 *)(moby + 0x18) + func_L30_0034CE78(((S_1A4BE0_003A7210 *)D_001A4BE0)->p25C0);
        func_003C2F58(moby, moby[0x20] != 0xF, &d);
        o = d.x;
        if (b.x < o) {
            k = -D_L32_001DE90C;
            swings = o + k;
        } else {
            k = D_L32_001DE90C;
            swings = o + k;
        }
        d.x = swings;
        func_L32_00347FE8(moby, &a, pvars[0x44], D_L32_001DE910, -1, -1, (s32)&d, (s32)&b, 1);
        if (D_001E9998 != 0 && *(s16 *)(D_001E9998 + 0xAA) == *(s16 *)(((S_1A4BE0_003A7210 *)D_001A4BE0)->p25C0 + 0xAA)) {
            D_L32_001DE964 = 1;
        }
    }
    if ((moby[0x60] & 2)
        || (moby[0x20] == 0xF && moby[0x42] == 8
            && ((*(s32 *)(pvars + 0x120) >= 2 && D_L32_001DE9EC < frame) || D_L32_001DE9FC <= frame))
        || (moby[0x20] == 0x10 && moby[0x43] == 9
            && ((*(s32 *)(pvars + 0x120) >= 2 && D_L32_001DEA18 < frame) || D_L32_001DEA28 <= frame))) {
        if (--*(s32 *)(pvars + 0x120) != 0) {
            func_L32_003A52A8(moby, moby[0x20] == 0xF ? 0x10 : 0xF);
        } else {
            func_L32_003A5850(moby);
            if (*(s32 *)(pvars + 0xF4) == 1) {
                if (*(s32 *)(pvars + 0x11C) != 0) {
                    func_L32_003A52A8(moby, 2);
                } else if (D_L32_001DE964 != 0 && *(s32 *)(pvars + 0xFC) != 0) {
                    func_L32_003A52A8(moby, 0x11);
                } else if (*(s32 *)(pvars + 0xFC) != 0) {
                    f32 d = *(s32 *)(pvars + 0x100) != 0 ? fabs_asm(*(f32 *)(moby + 0x10) - (*(f32 *)(pvars + 0x180) - D_L32_001DE9C4))
                                                     : fabs_asm(*(f32 *)(moby + 0x10) - (*(f32 *)(pvars + 0x178) + D_L32_001DE9C4));

                    if (*(s32 *)(pvars + 0x134) != 0 && *(s32 *)(pvars + 0x138) != 0 && *(s32 *)(pvars + 0xF0) != 0) {
                        func_L32_003A52A8(moby, *(s32 *)(pvars + 0x100) != 0 ? 0x10 : 0xF);
                    } else if (d < D_L32_001DE930) {
                        func_L32_003A52A8(moby, 0x12);
                    } else if (d < fabs_asm(*(f32 *)D_001A4C60 - *(f32 *)(moby + 0x10))) {
                        func_L32_003A52A8(moby, 0xE);
                    } else {
                        func_L32_003A52A8(moby, 0xD);
                    }
                } else {
                    f32 d = *(s32 *)(pvars + 0x100) == 0 ? fabs_asm(*(f32 *)(moby + 0x10) - (*(f32 *)(pvars + 0x180) - D_L32_001DE9C4))
                                                     : fabs_asm(*(f32 *)(moby + 0x10) - (*(f32 *)(pvars + 0x178) + D_L32_001DE9C4));

                    if (fabs_asm(D_L32_001DE9B8 * (*(f32 *)(pvars + 0x180) - *(f32 *)(pvars + 0x178))) < d) {
                        func_L32_003A52A8(moby, 7);
                    } else {
                        func_L32_003A52A8(moby, 0x12);
                    }
                }
            }
        }
        D_L32_001DE964 = 0;
    }
}
/* localdecomp:end func_L32_003A7210 */

/* localdecomp:start func_L32_003A77D8 */
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DEB3C, 4");
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA50;
extern f32 D_L32_001DEB3C;
extern s32 D_001A4BE0[];
extern u8 D_00142660[];
extern s32 func_L01_004561B8(void *);
extern void func_L32_003C3F98(s32, s32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern void func_L32_003A52A8(void *, s32);
extern void func_L32_003A5850(void *arg0);

/* Boss state 17, taunt: on entry it flags lines on the moby at pvars +0x184 (always the first
   time, later by chance), then waits out the animation, swinging if the hero comes into range. */
void func_L32_003A77D8(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    s32 mode;

    if (func_L01_004561B8(moby) != 0) {
        mode = *(s32 *)(pvars + 0xF4);
        if (mode == -3 && !(D_001A4BE0[0x6CE] & 4)) {
            D_001A4BE0[0x6CE] |= 4; /* byte 0x1B38 */
            D_00142660[0x77] |= 4;
            func_L32_003C3F98(*(s32 *)(pvars + 0x184), 1);
            func_L32_003C3F98(*(s32 *)(pvars + 0x184), 6);
        } else if (mode == 0 || mode == 2) {
            if (func_003824E0(0.0f, 1.0f) < D_L32_001DEB3C) {
                func_L32_003C3F98(*(s32 *)(pvars + 0x184), func_00382498(0, 1) ? 0 : 2);
            }
        }
    }
    *(s32 *)(pvars + 0x110) = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_L32_001DE9D4, D_L32_001DE9D4,
                                            D_L32_001DEA88, 0.0f, 0.0f, D_L32_001DEA50, 1, 1, 1, 0);
    if (*(s32 *)(pvars + 0x134) != 0 && *(s32 *)(pvars + 0x138) != 0 && *(s32 *)(pvars + 0xF0) != 0) {
        func_L32_003A52A8(moby, *(s32 *)(pvars + 0x100) != 0 ? 0x10 : 0xF);
    }
    if (moby[0x60] & 2) {
        func_L32_003A5850(moby);
    }
}
/* localdecomp:end func_L32_003A77D8 */

/* localdecomp:start func_L32_003A7948 */
__asm__(".extern D_L32_001DE8E8, 4");
__asm__(".extern D_L32_001DE8E4, 4");
__asm__(".extern D_L32_001DEA78, 4");
__asm__(".extern D_L32_001DEA7C, 4");
__asm__(".extern D_L32_001DEA84, 4");
__asm__(".extern D_L32_001DE8DC, 4");
__asm__(".extern D_L32_001DE9D4, 4");
__asm__(".extern D_L32_001DEA88, 4");
__asm__(".extern D_L32_001DEA50, 4");
__asm__(".extern D_L32_001DE8EC, 4");
__asm__(".extern D_L32_001DE934, 4");
__asm__(".extern D_L32_001DE9C4, 4");
__asm__(".extern D_L32_001DE8F4, 4");
__asm__(".extern D_L32_001DE9E8, 4");
__asm__(".extern D_L32_001DEA0C, 4");
extern f32 D_L32_001DE8E8;
extern f32 D_L32_001DE8E4;
extern f32 D_L32_001DEA78;
extern f32 D_L32_001DEA7C;
extern f32 D_L32_001DEA84;
extern f32 D_L32_001DE8DC;
extern f32 D_L32_001DE9D4;
extern f32 D_L32_001DEA88;
extern f32 D_L32_001DEA50;
extern f32 D_L32_001DE8EC;
extern f32 D_L32_001DE934;
extern f32 D_L32_001DE9C4;
extern f32 D_L32_001DE8F4;
extern f32 D_L32_001DE9E8;
extern f32 D_L32_001DEA0C;
extern u8 D_001A4C60[];
extern s32 func_L01_004561B8(void *);
extern void func_L01_00448890(void *, void *, s32, f32, f32, f32, f32);
extern f32 func_0038DB00(f32, f32);
extern f32 func_0038DB48(f32);
extern f32 func_0038D098(f32);
extern s32 func_L30_0034D1E8(void *, void *, void *, void *, f32, f32, f32, f32, f32, f32, s32, s32, s32, s32);
extern f32 func_003C4088(f32, f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_L32_003A52A8(void *, s32);

/* Boss state 18: turns towards the hero or the arena's middle, braking as it goes, and once
   facing that way picks the state the current attack continues with. */
void func_L32_003A7948(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    f32 target_yaw;
    f32 yaw_error;
    f32 forward_speed;
    f32 abs_error;
    f32 accel;
    f32 velocity;
    f32 lim;
    f32 k;
    f32 turn_fraction;
    f32 rate;
    f32 anim;
    s32 collision;
    s32 near_end;

    if (func_L01_004561B8(moby) != 0) {
        *(s32 *)(pvars + 0x130) = 0;
        *(f32 *)(pvars + 0x90) = 0.0f;
    }
    if (*(s32 *)(pvars + 0xF4) == 1) {
        target_yaw = *(f32 *)(moby + 0x10) < *(f32 *)D_001A4C60 ? D_L32_001DE8E8 : D_L32_001DE8E4;
    } else if (*(s32 *)(pvars + 0xF4) == 0 || *(s32 *)(pvars + 0xF4) == 2 || *(s32 *)(pvars + 0xF4) == -1) {
        target_yaw = *(f32 *)(moby + 0x10) < *(f32 *)(pvars + 0x17C) ? D_L32_001DE8E8 : D_L32_001DE8E4;
    }
    func_L01_00448890(moby + 0xF8, pvars + 0x130, target_yaw == D_L32_001DE8E4 ? -1 : 1, target_yaw, D_L32_001DEA78, D_L32_001DEA78, D_L32_001DEA7C);
    yaw_error = func_0038DB00(target_yaw, *(f32 *)(moby + 0xF8));
    forward_speed = func_0038D098(func_0038DB48(yaw_error));
    if (forward_speed < 0.0f) {
        forward_speed = 0.0f;
    }
    forward_speed = D_L32_001DEA84 * fabs_asm(forward_speed);
    if (forward_speed > 0.0f && *(s32 *)(pvars + 0xF4) != 2 && *(s32 *)(pvars + 0xF4) != -1 && *(s32 *)(pvars + 0xF4) != 0) {
        velocity = *(f32 *)(pvars + 0x90);
        if (target_yaw != D_L32_001DE8E8) {
            accel = -D_L32_001DE8DC;
        } else {
            accel = D_L32_001DE8DC;
        }
        *(f32 *)(pvars + 0x90) = velocity + accel;
    }
    abs_error = fabs_asm(yaw_error);
    collision = func_L30_0034D1E8(moby, moby + 0x10, pvars + 0x90, pvars + 0x140, D_L32_001DE9D4, D_L32_001DE9D4,
                          D_L32_001DEA88, forward_speed, 0.0f, D_L32_001DEA50, 1, 1, 1, 0);
    k = D_L32_001DE8EC;
    rate = k * fabs_asm(*(f32 *)(pvars + 0x90)) / D_L32_001DEA84;
    turn_fraction = abs_error / 2.0943952f;
    *(s32 *)(pvars + 0x110) = collision;
    anim = func_003C4088(rate, k, turn_fraction);
    lim = D_L32_001DE934;
    *(f32 *)(moby + 0x48) = anim;
    if (abs_error <= lim) {
        near_end = 0;
        if (*(f32 *)(moby + 0x10) <= *(f32 *)(pvars + 0x178) + D_L32_001DE9C4 + D_L32_001DE8F4 ||
            *(f32 *)(pvars + 0x180) - D_L32_001DE9C4 - D_L32_001DE8F4 <= *(f32 *)(moby + 0x10)) {
            near_end = 1;
        }
        if (*(s32 *)(pvars + 0xF4) == -1) {
            func_L32_003A52A8(moby, near_end ? 1 : 0xD);
        }
        if (*(s32 *)(pvars + 0xF4) == 0) {
            func_L32_003A52A8(moby, near_end ? 0xA : 0xD);
        }
        if (*(s32 *)(pvars + 0xF4) == 1) {
            if (func_003824E0(0.0f, 1.0f) < D_L32_001DE9E8 &&
                D_L32_001DEA0C <= fabs_asm(*(f32 *)D_001A4C60 - *(f32 *)(moby + 0x10))) {
                func_L32_003A52A8(moby, 7);
            } else {
                func_L32_003A52A8(moby, 0xE);
            }
        }
        if (*(s32 *)(pvars + 0xF4) == 2) {
            func_L32_003A52A8(moby, near_end ? 0x14 : 0xD);
        }
    }
}
/* localdecomp:end func_L32_003A7948 */

/* localdecomp:start func_L32_003A7C88 */
__asm__(".extern D_L32_001DEC54, 4");
__asm__(".extern D_L32_001DE980, 4");
__asm__(".extern D_L32_001DE8E0, 4");
extern s32 D_L32_001DEC54;
extern s32 D_L32_001DE980;
extern s32 D_L32_001DE984;
extern s32 D_L32_001DE988;
extern s32 D_L32_001DE8E0;
extern f32 D_L32_001E1AF0;
extern f32 D_L32_001E1AF4;
extern f32 D_L32_001E1AF8;
extern f32 D_L32_001E1AFC;
extern f32 D_L32_001E1B00;
extern f32 D_L32_001E1B04;
extern s32 func_L01_004561B8(void *);
extern s32 func_00382380(void *, s32, s32);
extern void func_L01_00456230(void *, s32);
extern void func_L30_004CF4B0(s32, s32);
extern void func_L01_0045F1E8(s32, s32);
extern s32 func_0038CAD0(void *);
extern void func_L32_003A52A8(void *, s32);
extern u8 D_001A4C60[];
extern u8 *D_L32_001DFE1C;

/* Boss state 19, the intro: once the hero enters the cuboid at pvars +0xD8 it switches the
   camera weights, puts the hero in state 0x74, resets the health bar, starts the music and,
   after a delay, drops in (state 9). */
void func_L32_003A7C88(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *weights;
    u8 *camera;
    f32 top, middle, bottom;
    s32 track;

    if (func_L01_004561B8(moby) != 0) {
        *(s32 *)(pvars + 0x120) = -1;
    }
    if (func_00382380(D_001A4C60, *(s32 *)(pvars + 0xD8), 0) != 0) {
        camera = *(u8 **)(pvars + 0x160);
        if (camera != 0) {
            camera = *(u8 **)(camera + 0x68);
            if (camera != 0 && *(s32 *)(pvars + 0xD4) != 0 && *(s32 *)(pvars + 0xC0) != -1 && *(s32 *)(pvars + 0xD0) != -1
                && *(s32 *)(pvars + 0x120) == -1) {
                weights = camera + 0x4C;
                *(f32 *)(weights + (*(s32 *)(pvars + 0xC0) << 5)) = 1.0f;
                *(s32 *)(weights + (*(s32 *)(pvars + 0xD0) << 5)) = 0;
                D_L32_001DEC54 = 0;
                func_L30_004CF4B0(0x74, 1);
                *(s32 *)(pvars + 0x11C) = 0;
                if (*(s32 *)(pvars + 0xC4) != -1) {
                    func_L01_00456230(D_L32_001DFE1C + (*(s32 *)(pvars + 0xC4) << 8), 1);
                }
                track = *(s32 *)(pvars + 0x194);
                top = D_L32_001DE980;
                middle = D_L32_001DE984;
                bottom = D_L32_001DE988;
                D_L32_001E1AF4 = top;
                D_L32_001E1AFC = middle;
                D_L32_001E1B04 = bottom;
                D_L32_001E1AF0 = top;
                D_L32_001E1AF8 = middle;
                D_L32_001E1B00 = bottom;
                *(s32 *)(pvars + 0x120) = D_L32_001DE8E0;
                func_L01_0045F1E8(track, -1);
            }
        }
    }
    if (*(s32 *)(pvars + 0x120) >= 0) {
        if (func_0038CAD0(pvars + 0x120) != 0) {
            func_L32_003A52A8(moby, 9);
        }
    }
}
/* localdecomp:end func_L32_003A7C88 */

/* localdecomp:start func_L32_003A7E18 */
extern s32 D_L32_001DEA68;
extern s32 D_L32_001DEA64;
extern s32 D_L32_001DE9D0;
extern f32 D_L32_001DEA98;
extern f32 D_L32_001DEA9C;
extern f32 D_L32_001DEAA0;
__asm__(".extern D_L32_001DEA68, 4");
__asm__(".extern D_L32_001DEA64, 4");
__asm__(".extern D_L32_001DE9D0, 4");
__asm__(".extern D_L32_001DEA98, 4");
__asm__(".extern D_L32_001DEA9C, 4");
__asm__(".extern D_L32_001DEAA0, 4");
extern s32 func_L01_004561B8(void *);
extern f32 func_003824E0(f32, f32);
extern void func_L32_003A52A8(void *, s32);
extern s32 func_0038CAD0(void *);
extern void func_L32_003A5850(void *arg0);
extern void func_L32_003BE8E0(void *, s32);

/* Boss state 21: spawns a row of class 0x1D82 mobys (probably delayed explosions) stepping
   across the arena, then goes to state 0x11 or chooses the next attack. */
void func_L32_003A7E18(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    vu0_v4 pos;
    f32 x, start_x, jitter;
    if (func_L01_004561B8(moby)) {
        s32 e = D_L32_001DEA68;
        *(s32 *)(pvars + 0xA8) = 0;
        *(s32 *)(pvars + 0x120) = e;
        x = *(f32 *)(moby + 0x10);
        *(f32 *)(pvars + 0x13C) = x;
        if (*(s32 *)(pvars + 0x100)) {
            start_x = x - D_L32_001DEA98;
        } else {
            start_x = x + D_L32_001DEA98;
        }
        jitter = D_L32_001DEA9C;
        *(f32 *)(pvars + 0x13C) = start_x;
        *(f32 *)(pvars + 0x13C) += func_003824E0(-jitter, jitter);
    }
    if (func_0038CAD0(pvars + 0x120)) {
        s32 t;
        s32 interval = D_L32_001DEA68;
        s32 u = D_L32_001DEA64;
        *(s32 *)(pvars + 0xA8) += 1;
        *(s32 *)(pvars + 0x120) = interval;
        t = u - interval;
        pos = *(vu0_v4 *)(moby + 0x10);
        pos.x = *(f32 *)(pvars + 0x13C);
        pos.z = *(f32 *)(pvars + 0x174);
        func_L32_003BE8E0(&pos, *(s32 *)(pvars + 0xA8) * t);
        x = *(f32 *)(pvars + 0x13C);
        if (*(s32 *)(pvars + 0x100)) {
            *(f32 *)(pvars + 0x13C) = x - D_L32_001DEAA0;
        } else {
            *(f32 *)(pvars + 0x13C) = x + D_L32_001DEAA0;
        }
    }
    if (*(s32 *)(pvars + 0xA8) >= D_L32_001DE9D0) {
        if (*(s32 *)(pvars + 0xFC)) {
            func_L32_003A52A8(moby, 0x11);
        } else {
            func_L32_003A5850(moby);
        }
    }
}
/* localdecomp:end func_L32_003A7E18 */

/* localdecomp:start func_L32_003A7F48 */
extern f32 D_L32_001DE8C0;
extern f32 D_L32_001DE8D4;
extern f32 D_L32_001DE8C8;
extern f32 D_L32_001DE8C4;
extern s32 D_L32_001DE8A8;
extern s32 D_L32_001DE8AC;
extern f32 D_L32_001DE8B0;
extern f32 D_L32_001DE8D0;
extern f32 D_L32_001DE8D8_003A7F48;
extern u8 D_L32_002A2E40[];
__asm__(".extern D_L32_001DE8C0, 4");
__asm__(".extern D_L32_001DE8D4, 4");
__asm__(".extern D_L32_001DE8C8, 4");
__asm__(".extern D_L32_001DE8C4, 4");
__asm__(".extern D_L32_001DE8A8, 4");
__asm__(".extern D_L32_001DE8AC, 4");
__asm__(".extern D_L32_001DE8B0, 4");
__asm__(".extern D_L32_001DE8D0, 4");
__asm__(".extern D_L32_001DE8D8_003A7F48, 4");
extern void func_L02_003BAFA0(void *, void *, void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_0038DBD8(s32, s32, f32);
extern s32 func_00382498(s32, s32);
extern f32 func_L03_0034B440(f32, f32, f32, s32, s32, s32);
extern f32 func_L03_0034B148(s32, s32, f32);
extern f32 func_003C4088(f32, f32, f32);

typedef struct { u8 pad00[0x68]; u8 *vars; } Owner_003A7F48;
typedef struct {
    Owner_003A7F48 *owner;
    void *system;
    s16 life;
    u16 flags;
    s16 threshold;
    u16 color;
    f32 speedY, speedX, speedX2, speedZ;
} Params_003A7F48;
typedef struct {
    u8 pad00[4];
    u32 color;
    u8 alpha;
    u8 pad09;
    s16 age;
    f32 size, x, y, z;
} Particle_003A7F48;

/* Update callback for the boss's particle emitter: on the first frame it places the particle at
   a random point on the boss's body with a random color and size, then drifts it with the boss's
   velocity, fades it out near the end of its life and pulses its alpha byte. */
void func_L32_003A7F48(Particle_003A7F48 *particle, Params_003A7F48 *params) {
    Owner_003A7F48 *owner;
    u8 *pvars;
    void *volumes;
    f32 y;
    f32 age_curve, fade, lo, x;
    s32 al;
    if (params != 0) {
        owner = params->owner;
        pvars = owner->vars;
        volumes = params->system;
        if (owner != 0) {
            if (pvars != 0 && volumes != 0) {
                if (params->flags & 1) {
                    func_L02_003BAFA0(owner, D_L32_002A2E40, &particle->x, &params->speedX, 0.0f);
                    particle->y = particle->y + D_L32_001DE8C0;
                    params->speedY = 0.0f;
                    params->speedX2 = D_L32_001DE8D4 * *(f32 *)(pvars + 0x90);
                    params->speedZ = D_L32_001DE8D4 * *(f32 *)(pvars + 0x98);
                    particle->color = func_0038DBD8(D_L32_001DE8A8, D_L32_001DE8AC, func_003824E0(0.0f, 1.0f));
                    y = func_003824E0(D_L32_001DE8C8, D_L32_001DE8C4);
                    particle->size = y;
                    params->threshold = func_00382498(0, params->life);
                }
                age_curve = func_L03_0034B440((f32)particle->age, (f32)params->life, 1.0f, 1, 0, 0);
                if (particle->age < params->threshold) {
                    params->speedY = params->speedY + D_L32_001DE8B0;
                    particle->z = particle->z + params->speedY;
                    particle->x = particle->x + params->speedX2;
                    particle->z = particle->z + params->speedZ;
                }
                fade = (1.0f - age_curve) / D_L32_001DE8D0;
                al = particle->color & 0xFFFFFF;
                if (1.0f < fade) {
                    al |= 128 << 24;
                    particle->color = al;
                } else {
                    al |= (s32)(fade * 128.0f) << 24;
                    particle->color = al;
                }
                lo = params->color & 0xFF;
                x = lo + (lo + D_L32_001DE8D8_003A7F48 * params->life * (params->color >> 8) * 0.00390625f);
                particle->alpha = (s32)func_003C4088(lo, x, func_L03_0034B148(particle->age, params->life, 0.0f)) % 256;
            }
        }
    }
}
/* localdecomp:end func_L32_003A7F48 */
