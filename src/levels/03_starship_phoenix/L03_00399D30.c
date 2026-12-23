#include "common.h"

/* localdecomp:start func_L03_00399D30 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 pos; } A_00399D30;
extern u8 *D_L03_0021F298[];
extern f32 func_00382538(void);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);

/* the unit vector at angle ang in the xy plane */
static __inline__ vu0_v4 angle_dir_00399D30(f32 ang) {
    vu0_v4 t;
    *(vu0_q *)&t = 0;
    t.x = func_0038D0B0(ang);
    t.y = func_0038D098(ang);
    return t;
}

/* Spawns one rising flame particle around the moby. */
void func_L03_00399D30(void *moby_arg) {
    A_00399D30 *moby = moby_arg;
    vu0_v4 velocity;
    vu0_v4 position;
    int i;
    for (i = 0; i >= 0; i--) {
        s32 lifetime;
        u8 *particle;
        {
            vu0_v4 dir;
            dir = angle_dir_00399D30(func_00382538());
            {
                f32 sp = func_003824E0(4.0f, 6.0f) * 0.020000001f;
                f32 life = (sp + sp) / 0.002f;
                f32 k = func_003824E0(0.8f, 1.6f);
                lifetime = life;
                func_0038CF68(&velocity, &dir, (1.2f - k) / life * 0.5f);
                velocity.z = sp;
                func_0038CF68(&dir, &dir, k);
            }
            vec_add_ba(&position, &moby->pos, &dir);
        }
        {
            f32 z = func_003824E0(0.5f, 1.5f);
            s32 sign = func_00382468(2) != 0 ? -2 : 2;
            z *= 210000.0f;
            particle = ((u8 *(*)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32))func_L01_0046FB40)(
                &position, &velocity, lifetime, 0x7FFFFFFF, sign, 0x7F, 0x7F, z, z, 0.002f, 0);
        }
        if (particle != 0) {
            particle[2] = D_L03_0021F298[23][0];
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L03_00399D30 */

/* localdecomp:start func_L03_00399F38 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; u8 *p68; } A_00399F38;
extern u8 *D_L03_0021F298[];
extern f32 func_00382538(void);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382498(s32, s32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);

/* Spawns three particles around the foot of a rising spawner, taller the further it has risen. */
void func_L03_00399F38(void *moby_arg) {
    A_00399F38 *moby = moby_arg;
    u8 *pvars = moby->p68;
    vu0_v4 velocity;
    vu0_v4 position;
    vu0_v4 dir;
    int i;
    for (i = 2; i >= 0; i--) {
        s32 lifetime;
        f32 size;
        u8 *particle;
        {
            f32 ang = func_00382538();
            vu0_v4 t;
            *(vu0_q *)&t = 0;
            t.x = func_0038D0B0(ang);
            t.y = func_0038D098(ang);
            dir = t;
        }
        func_0038CF68(&velocity, &dir, func_003824E0(2.0f, 4.0f) * 0.020000001f);
        lifetime = func_00382498(0x3C, 0x78);
        {
            f32 h = moby->pos.z - *(f32 *)(pvars + 0x44);
            if (h > 1.0f) h = 1.0f;
            size = func_003824E0(h * 0.5f, h);
        }
        func_0038CF68(&dir, &dir, 1.7f);
        vec_add_ba(&position, &moby->pos, &dir);
        position.z = *(f32 *)(pvars + 0x44) + size * 0.5f;
        {
            s32 sign = func_00382468(2) != 0 ? -2 : 2;
            particle = ((u8 *(*)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32))func_L01_0046FB40)(
                &position, &velocity, lifetime, 0x7FFFFFFF, sign, 0x7F, 0x20, size * 210000.0f, 0.0f, 0.0f, 0);
        }
        if (particle != 0) {
            particle[2] = D_L03_0021F298[23][0];
            particle[3] = 0x44;
        }
    }
}
/* localdecomp:end func_L03_00399F38 */

/* localdecomp:start func_L03_0039A118 */
#include "vu0.h"
extern u8 D_L03_001E24C0[];
extern u8 D_001D66B0;
extern u8 *D_L03_0021F2F4 __attribute__((section(".data")));
extern void func_0038CF68(void *, void *, f32);
extern s32 func_00382468(s32);
extern u8 *func_L01_0046FB40(void *, void *, s32, s32, s32, s32, s32, f32, f32, s32, f32);
/* Spawns a short glow particle most of the way from the moby towards the camera (probably), just
   above it. */
void func_L03_0039A118(void *moby) {
    vu0_v4 position;
    vu0_v4 offset;
    u8 *particle;
    vec_sub_ab(&offset, D_L03_001E24C0, (u8 *)moby + 0x10);
    func_0038CF68(&offset, &offset, 0.8f);
    vec_add_ba(&position, (u8 *)moby + 0x10, &offset);
    position.z += 0.625f;
    particle = func_L01_0046FB40(&position, &D_001D66B0, 100, 0x7FFFFFFF, func_00382468(2) != 0 ? -1 : 1, 0, 0x7F, 525000.0f, 525000.0f, 0, 0.0f);
    if (particle != 0) {
        particle[2] = D_L03_0021F2F4[0];
        particle[3] = 0x44;
    }
}
/* localdecomp:end func_L03_0039A118 */

/* localdecomp:start func_L03_0039A1F8 */
#include "vu0.h"
typedef struct { f32 ang; f32 spin; f32 h; f32 dh; } E_0039A1F8;
typedef struct { E_0039A1F8 e[4]; u8 pad40[0x7F - 0x40]; u8 b7F; u8 b80; } S_0039A1F8;
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; S_0039A1F8 *p68; } A_0039A1F8;
extern f32 func_00382538(void);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);
extern void func_L03_0039A5D0(void *, void *);
extern void func_L03_0039A4C8(void *);

/* Draws the spawner's glow and, for each of four arcs not yet latched (pvars+0x80), a crackling
   bolt that wanders around it. */
void func_L03_0039A1F8(void *moby_arg) {
    A_0039A1F8 *moby = moby_arg;
    S_0039A1F8 *pvars = moby->p68;
    vu0_v4 centre;
    int i;
    centre = moby->pos;
    centre.z += 1.7f;
    func_003D9508(&centre, 0x29, 0x20404040, 1, 0.8f, 0.0f, 0.0f);
    func_003D9508(&centre, 0x31, 0x80802020, 1, 1.0f, 0.0f, func_00382538());
    func_003D9508(&centre, 0x2C, 0xA0A0A0A0, 1, 0.2f, 0.0f, func_00382538());
    for (i = 0; i < 4; i++) {
        E_0039A1F8 *arc = &pvars->e[i];
        vu0_v4 w;
        vu0_v4 v;
        if (((pvars->b80 >> i) ^ 1) & 1) {
            if (((pvars->b7F >> i) & 1) || func_00382468(0x5A) == 0) {
                arc->h = func_003824E0(-0.95f, 1.15f);
                arc->dh = func_003824E0(-4.0f, 4.0f) * 0.020000001f;
                arc->ang = func_00382538();
                arc->spin = func_003824E0(-90.0f, 90.0f) * 0.017453292f * 0.020000001f;
                pvars->b7F &= ~(1 << i);
            }
            arc->h = arc->h + arc->dh;
            if (arc->h > 1.15f) {
                arc->h = 1.15f;
                arc->dh = -arc->dh;
            } else if (arc->h < -0.95f) {
                arc->h = -0.95f;
                arc->dh = -arc->dh;
            }
            arc->ang = func_0038DAB8(arc->ang, arc->spin);
            *(vu0_q *)&v = 0;
            v.x = func_0038D0B0(arc->ang) * 2.2f;
            v.y = func_0038D098(arc->ang) * 2.2f;
            v.z = arc->h;
            w = v;
            vec_add_ab(&w, &w, &centre);
            func_L03_0039A5D0(&centre, &w);
        }
    }
    if (pvars->b80 != 0) func_L03_0039A4C8(moby);
}
/* localdecomp:end func_L03_0039A1F8 */

/* localdecomp:start func_L03_0039A4C8 */
#include "vu0.h"
typedef struct { u8 pad0[0x10]; vu0_v4 pos; u8 pad20[0x48]; u8 *p68; } A_0039A4C8;
typedef struct { u8 pad0[0x44]; f32 f44; u8 pad48[0x28]; f32 f70; f32 f74; u8 pad78[8]; u8 b80; u8 b81; } P_0039A4C8;
extern f32 func_0038D098(f32);
extern f32 func_0038D0B0(f32);
extern f32 func_0038DAB8(f32, f32);
extern void func_L03_0039A5D0(void *, void *);
/* Draws a bolt down to the floor for each arc that is latched and has not yet released its
   flash. */
void func_L03_0039A4C8(void *moby_arg) {
    A_0039A4C8 *moby = moby_arg;
    P_0039A4C8 *pvars = (P_0039A4C8 *)moby->p68;
    f32 angle = pvars->f74;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (((pvars->b80 & ~pvars->b81) >> i) & 1) {
            vu0_v4 centre;
            vu0_v4 end;
            vu0_v4 offset = {0, 0, 0, 0};
            centre = moby->pos;
            centre.z += 1.7f;
            offset.x = pvars->f70 * func_0038D0B0(angle);
            offset.y = pvars->f70 * func_0038D098(angle);
            end = offset;
            vec_add_ab(&end, &centre, &end);
            end.z = pvars->f44;
            func_L03_0039A5D0(&centre, &end);
        }
        angle = func_0038DAB8(angle, 1.5707964f);
    }
}
/* localdecomp:end func_L03_0039A4C8 */

/* localdecomp:start func_L03_0039A5D0 */
#include "vu0.h"
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4C18(f32 *v, f32 r);
extern void func_L01_00409658(void *, f32, f32, f32, s32, s32, s32, s32, s32, s32);
extern f32 func_00382538(void);
extern void func_003D9508(void *, s32, s32, s32, f32, f32, f32);

/* Draws a jagged five-point lightning bolt between two points with a glow at the far end. */
void func_L03_0039A5D0(void *from, void *to) {
    vu0_v4 point;
    vu0_v4 step;
    f32 points[5][4];
    int i;
    vec_sub_ba(&step, to, from);
    func_0038CE20(&step, &step, 0.25f);
    point = *(vu0_v4 *)from;
    for (i = 0; i < 5; i++) {
        *(vu0_v4 *)points[i] = point;
        if (i != 0 && i != 4) {
            func_003C4C18(points[i], 0.3f);
        }
        points[i][3] = 0.05f;
        vec_add_ab(&point, &point, &step);
    }
    func_L01_00409658(points, 0.05f, 4.0f, 0.0f, 0x17, 0x17, 6, -1, 0x80802020, 0);
    func_003D9508(to, 0x31, -1, 1, 0.15f, 0.0f, func_00382538());
    func_003D9508(to, 0x31, 0x80802020, 1, 0.6f, 0.0f, func_00382538());
}
/* localdecomp:end func_L03_0039A5D0 */

/* localdecomp:start func_L03_0039A780 */
typedef struct S_0039A780 {
    u8 pad0[2];
    u8 b2;
    u8 pad3[5];
    u8 b8;
} S_0039A780;
typedef S_0039A780 *(*Spawn_0039A780)(void *, void *, s32, s32, s32, s32, s32, f32, f32, f32, s32);
extern void func_00382760(void *, f32, f32, f32);
extern s32 func_00382498(s32, s32);

/* -1 or 1 at random */
static __inline__ s32 rsign_0039A780(void) {
    return func_00382468(2) ? -1 : 1;
}

/* Spawns a flash and twenty pairs of blue sparks at a point. */
void func_L03_0039A780(void *position) {
    S_0039A780 *flash;
    s32 frame = 0;
    s32 i;

    flash = ((Spawn_0039A780)func_L01_0046FB40)(position, &D_001D66B0, 15, 0xFFFFFF, 1, 0x7F, 0x7F, 420000.0f, 210000.0f, 0.0f, 0);
    if (flash != 0) {
        frame = flash->b8 + 0x20;
        flash->b2 = *D_L03_0021F298[89];
    }
    flash = ((Spawn_0039A780)func_L01_0046FB40)(position, &D_001D66B0, 15, 0x802020, 1, 0x40, 0x20, 630000.0f, 630000.0f, 0.0f, 0);
    if (flash != 0) {
        flash->b2 = *D_L03_0021F298[89];
        flash->b8 = frame;
    }
    for (i = 0; i < 20; i++) {
        f32 velocity[4];
        s32 lifetime;
        f32 size;
        S_0039A780 *spark;

        {
            f32 s = (func_003824E0(-1.0f, 1.0f) + 4.0f) * 0.0200000014f;
            f32 x = func_00382538();
            f32 y = func_00382538();
            func_00382760(velocity, s, x, y);
        }
        lifetime = func_00382498(-10, 10) + 30;
        size = func_003824E0(-0.4f, 0.4f) + 0.8f;
        {
            s32 sign = rsign_0039A780();

            spark = ((Spawn_0039A780)func_L01_0046FB40)(position, velocity, lifetime, 0x802020, sign, 0x40, 0x20, size * 210000.0f, size * 210000.0f, 0.00392f, 0);
            if (spark != 0) {
                frame = spark->b8 + 0x20;
                spark->b2 = *D_L03_0021F298[89];
            }
        }
        {
            s32 sign = rsign_0039A780();

            spark = ((Spawn_0039A780)func_L01_0046FB40)(position, velocity, lifetime, 0xF7F7F7, sign, 0x30, 0x30, size * 0.6f * 210000.0f, size * 0.6f * 210000.0f, 0.00392f, 0);
            if (spark != 0) {
                spark->b2 = *D_L03_0021F298[89];
                spark->b8 = frame;
            }
        }
    }
}
/* localdecomp:end func_L03_0039A780 */
