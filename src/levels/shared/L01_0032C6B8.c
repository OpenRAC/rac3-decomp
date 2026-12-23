#include "common.h"
#include "vu0.h"


/* localdecomp:start func_L01_0032C6B8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x48];
    s32 w48;
} S_32C6B8m;
typedef struct {
    u8 pad0[0x68];
    S_32C6B8m *p68;
} S_32C6B8;
extern u8 *func_L01_004C80D0(s32 a0);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_003C47E8(void *, void *);
extern void func_003C2F58(void *, s32, void *);

/* Rotates the Miniturret's barrel joint so that it points along the given direction. */
void func_L01_0032C6B8(S_32C6B8 *moby, vu0_q *direction) {
    struct { vu0_q a, b, c, d, e, f, g; } L;
    u8 *joint_layer;

    joint_layer = func_L01_004C80D0(moby->p68->w48);
    L.a = L.d = *direction;
    L.e = 0;
    ((f32 *)&L.e)[2] = 1.0f;
    func_0038CE90(&L.b, &L.a, &L.e);
    func_0038CF68(&L.b, &L.b, 1.0f);
    func_0038CE90(&L.c, &L.b, &L.a);
    func_003C47E8(joint_layer + 0x10, &L.a);
    func_003C2F58(moby, 0, &L.f);
    func_0038D000(&L.d, direction, (u8 *)moby + 0xC0);
    vec_add_ab(&L.g, &L.d, &L.f);
}
/* localdecomp:end func_L01_0032C6B8 */

/* localdecomp:start func_L01_0032C7A0 */
#include "vu0.h"

typedef int s128_0032C7A0 __attribute__((mode(TI)));

extern s32 D_001A71A0[];
extern u8 D_001425C0[];
typedef struct { u8 pad0[0x54]; u16 x54; u8 pad56[0xF0 - 0x56]; } T_2C5600_0032C7A0;
extern T_2C5600_0032C7A0 D_L01_002C5600_0032C7A0[];
extern s32 D_L01_001DCE48_0032C7A0;
__asm__(".extern D_L01_001DCE48_0032C7A0, 4");
extern u8 *func_003C24B0(s32, s32);
extern void func_0038D308(void *, void *);
extern void func_L01_004C7D98_0032C7A0(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0B0(f32);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D098(f32);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern s32 func_L01_004C80F8_0032C7A0(s32, s32);
extern void func_003C2880(void *);
extern s32 func_L01_004C85C8_0032C7A0(u8 *, s32, f32, f32, f32);
extern void func_003C7C38(void *);

/* Spawns a thrown Miniturret at a position with a starting velocity, oriented like the hero, and
   loads it with the ammo of the weapon's current level. Returns the moby, or 0 if no moby or
   joint layer was free. */
u8 *func_L01_0032C7A0(s128_0032C7A0 *pos, s128_0032C7A0 *velocity) {
    f32 gravity_up[4];
    f32 barrel_axis[4];
    f32 tilt_quat[4];
    f32 tilt_axis[4];
    f32 tilt_matrix[12];
    f32 half_angle;
    u16 ammo;
    s32 idle_frames;
    u8 *vars;
    u8 *position;
    u8 *moby = func_003C24B0(0x1366, 0x80);
    if (moby != 0) {
        *(f32 *)(moby + 0x2C) *= 0.75f;
        moby[0x30] = *(s16 *)(moby + 0x32) = 0xFF;
        *(u16 *)(moby + 0x34) |= 0x100;
        moby[0x20] = 0;
        position = moby + 0x10;
        vars = *(u8 **)(moby + 0x68);
        *(s128_0032C7A0 *)(moby + 0x10) = *pos;
        *(s128_0032C7A0 *)vars = *velocity;
        func_0038D308(moby + 0xC0, D_001A71A0[0] + 0xF0);
        func_L01_004C7D98_0032C7A0(position, gravity_up);
        func_0038CF68(barrel_axis, moby + 0xE0, 1.0f);
        func_0038CE90(tilt_axis, barrel_axis, gravity_up);
        half_angle = func_0038CE68(barrel_axis, gravity_up) * 0.5f;
        func_0038CE20(tilt_quat, tilt_axis, func_0038D0B0(half_angle));
        tilt_quat[3] = func_0038D098(half_angle);
        func_0038D810(tilt_quat, tilt_matrix);
        func_0038D5F0(moby + 0xC0, tilt_matrix, moby + 0xC0);
        idle_frames = (D_L01_001DCE48_0032C7A0 * 5 + 2) / 6;
        *(s32 *)(vars + 0x68) = 0;
        ammo = (D_L01_002C5600_0032C7A0 + D_001425C0[0x15])->x54;
        qzero(vars + 0x10);
        *(s16 *)(vars + 0x66) = 0;
        *(f32 *)(vars + 0x10) = 1.0f;
        *(s32 *)(vars + 0x50) = 0;
        *(s128_0032C7A0 *)(vars + 0x30) = *(s128_0032C7A0 *)(vars + 0x10);
        *(s32 *)(vars + 0x44) = 0;
        *(u16 *)(vars + 0x64) = ammo;
        *(s16 *)(vars + 0x4C) = 1;
        *(s128_0032C7A0 *)(vars + 0x20) = *(s128_0032C7A0 *)(vars + 0x10);
        *(f32 *)(vars + 0x58) = 0.031415928f;
        *(s32 *)(vars + 0x40) = idle_frames;
        *(s32 *)(vars + 0x48) = func_L01_004C80F8_0032C7A0((s32)moby, 0);
        if (*(s32 *)(vars + 0x48) == -1) {
            func_003C2880(moby);
            return 0;
        }
        *(s8 *)(vars + 0x4F) = func_L01_004C85C8_0032C7A0(moby, 0, 1.0f, 1.0f, 1.0f);
        *(s8 *)(vars + 0x4E) = -1;
        *(s32 *)(vars + 0x70) = 0;
        func_003C7C38(moby);
    }
    return moby;
}
/* localdecomp:end func_L01_0032C7A0 */

/* localdecomp:start func_L01_0032C9F0 */
typedef int s128 __attribute__((mode(TI)));
typedef struct {
    s128 q0;
    s128 q10;
    f32 f20;
    s32 w24;
    u8 pad28[0x30 - 0x28];
} S_277090;
typedef struct {
    s32 a[0x40];
    s32 b[0x40];
    s32 c[8];
    s32 w220;
    s32 w224;
    s32 w228;
} S_276E60;
extern S_277090 D_L01_00277090[];
extern S_276E60 D_L01_00276E60[];

/* Clears the 100 Miniturret shot slots and the list of deployed Miniturrets, which keeps at most
   5 of them active. */
void func_L01_0032C9F0(void) {
    s32 i;
    S_276E60 *list;

    for (i = 99; i >= 0; i--) {
        D_L01_00277090[i].w24 = 0;
    }
    list = D_L01_00276E60;
    list->w228 = 5;
    list->w224 = 0;
    list->w220 = 0;
    for (i = 0; i < 64; i++) {
        list->a[i] = 0;
        list->b[i] = 0;
    }
    for (i = 7; i >= 0; i--) {
        D_L01_00276E60->c[i] = 0;
    }
}
/* localdecomp:end func_L01_0032C9F0 */

/* localdecomp:start func_L01_0032CA80 */
extern void func_L01_004CAE90(void *a0);

/* Activates the deployed Miniturrets nearest the hero. */
void func_L01_0032CA80(void) {
    func_L01_004CAE90(D_L01_00276E60);
}
/* localdecomp:end func_L01_0032CA80 */

/* localdecomp:start func_L01_0032CAA0 */
typedef struct {
    u8 pad0[0x66];
    u16 h66;
} S_32CAA0m;
typedef struct {
    u8 pad0[0x68];
    S_32CAA0m *p68;
} S_32CAA0;
extern void func_003C2F58(void *, s32, void *);

/* Puts a shot in the first free slot, starting at the turret's joint point 1 with the given
   per-frame velocity and a lifetime of 100, and counts it as in flight. */
void func_L01_0032CAA0(S_32CAA0 *turret, s128 *velocity) {
    s128 muzzle;
    S_32CAA0m *vars;
    S_277090 *shot;
    s32 i;

    vars = turret->p68;
    func_003C2F58(turret, 1, &muzzle);
    for (i = 0; i < 100; i++) {
        if (D_L01_00277090[i].w24 == 0) {
            shot = &D_L01_00277090[i];
            vars->h66++;
            shot->w24 = (s32)turret;
            shot->f20 = 100.0f;
            shot->q10 = *velocity;
            shot->q0 = muzzle;
            break;
        }
    }
}
/* localdecomp:end func_L01_0032CAA0 */

/* localdecomp:start func_L01_0032CB38 */
typedef struct {
    vu0_q pos;
    vu0_q step;
    f32 timer;
    s32 owner;
    u8 pad28[8];
} Entry_32CB38;
typedef struct {
    u8 pad0[1];
    u8 tier;
    u8 pad2[0x6A];
    f32 damage;
    u8 pad70[0x80];
} Weapon_32CB38;
typedef struct {
    u8 pad0[0x18];
    u8 *hit;
    u8 pad1C[4];
    u8 point[16];
} Hit_32CB38;
typedef struct {
    vu0_q direction;
    u8 pad10[8];
    u8 type;
    u8 mode;
    u16 source;
    u8 pad1C[0x14];
} Damage_32CB38;

extern Entry_32CB38 D_L01_00277090_0032CB38[];
extern Weapon_32CB38 D_L01_002C5600_0032CB38[];
extern Hit_32CB38 D_L01_001EAA00_0032CB38;
extern u8 D_L01_001EAA20_0032CB38[];
extern u8 D_001425C0[];
extern struct { u8 pad[0x25C0]; u8 *moby; } D_001A4BE0;
extern s32 func_L01_0040E050(void *);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_00446978(void *, void *);
extern void func_L01_0034C9F0(void *, s32, void *);
extern void func_L01_0032DED0(u8 *, s32);

/* Moves every shot of this Miniturret and tests it against the world. A shot that times out or
   leaves the level is freed; one that hits an enemy damages it; each hit leaves sparkles. */
void func_L01_0032CB38(u8 *moby) {
    struct { vu0_q previous, direction; Damage_32CB38 damage; } frame;
    s32 i;
    u8 *vars = *(u8 **)(moby + 0x68);

    for (i = 0; i < 100; i++) {
        Entry_32CB38 *shot;
        f32 *pos;
        u8 *hit;
        Weapon_32CB38 *weapon;
        f32 damage_amount;

        if (D_L01_00277090_0032CB38[i].owner != (s32)moby)
            continue;
        shot = &D_L01_00277090_0032CB38[i];
        pos = (f32 *)&shot->pos;
        if (func_L01_0040E050(&shot->timer) ||
            pos[0] < 2.0f || pos[0] > 1021.0f ||
            pos[1] < 2.0f || pos[1] > 1021.0f ||
            pos[2] < 2.0f || pos[2] > 1021.0f) {
            shot->owner = 0;
            (*(u16 *)(vars + 0x66))--;
            continue;
        }
        frame.previous = shot->pos;
        vec_add_ab(&shot->pos, &shot->pos, &shot->step);
        if (func_L01_004CB2D8())
            func_L01_004CAB30(shot, shot);
        if (!func_003D3CB0(&frame.previous, shot, 0, moby, 0))
            continue;
        hit = D_L01_001EAA00_0032CB38.hit;
        if (hit != 0) {
        if ((*(u16 *)(hit + 0x34) & 0x1000) ||
            (*(u8 **)(hit + 0x24))[0x46] == 5) {
            if (hit != D_001A4BE0.moby && *(s16 *)(hit + 0xAA) != 0x1366) {
                func_0038CF68(&frame.direction, &shot->step, 1.0f);
                weapon = &D_L01_002C5600_0032CB38[D_001425C0[0x15]];
                damage_amount = weapon->damage;
                if (weapon->tier >= 2)
                    func_L01_00446760(&frame.damage, moby, 0x10010000, damage_amount, &frame.direction);
                else
                    func_L01_00446760(&frame.damage, moby, 0x10000, damage_amount, &frame.direction);
                frame.damage.type = 1;
                frame.damage.mode = 3;
                frame.damage.source = *(u16 *)(moby + 0xAA);
                func_L01_00446978(hit, &frame.damage);
                func_L01_0034C9F0(hit, 0x15, *(void **)(moby + 0xB8));
                shot->owner = 0;
                (*(u16 *)(vars + 0x66))--;
                func_L01_0032DED0(D_L01_001EAA20_0032CB38, 6);
                continue;
            }
        }
        shot->owner = 0;
        (*(u16 *)(vars + 0x66))--;
        func_L01_0032DED0(D_L01_001EAA20_0032CB38, 3);
        } else {
            shot->owner = 0;
            (*(u16 *)(vars + 0x66))--;
            func_L01_0032DED0(D_L01_001EAA00_0032CB38.point, 3);
        }
    }
}
/* localdecomp:end func_L01_0032CB38 */

/* localdecomp:start func_L01_0032CE18 */
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_0032DB08(void *, void *, void *);

/* Draws a tracer for every shot this Miniturret has in flight, from the shot back over 2.1 units
   of its path. */
void func_L01_0032CE18(void *turret) {
    u8 tail[16];
    S_277090 *shot;
    s32 i;

    for (i = 0; i < 100; i++) {
        shot = &D_L01_00277090[i];
        if (shot->w24 == (s32)turret) {
            func_0038CF68(tail, &shot->q10, 2.1f);
            vec_sub_ba(tail, shot, tail);
            func_L01_0032DB08(turret, shot, tail);
        }
    }
}
/* localdecomp:end func_L01_0032CE18 */

/* localdecomp:start func_L01_0032CEB8 */
/* Sets up a sprite quad for drawing: a 4 by 4 square in the YZ plane, standard texture
   coordinates and the default register words. */
void func_L01_0032CEB8(char *quad)
{
    *(long *)(quad + 112) = 0L;
    *(int *)(quad + 80) = 0;
    *(int *)(quad + 84) = 0;
    *(float *)(quad + 88) = 1.0f;
    *(int *)(quad + 92) = 0;
    *(int *)(quad + 96) = 0;
    *(float *)(quad + 100) = 1.0f;
    *(float *)(quad + 104) = 1.0f;
    *(float *)(quad + 108) = 1.0f;
    *(float *)(quad + 8) = -2.0f;
    *(float *)(quad + 24) = 2.0f;
    *(float *)(quad + 40) = -2.0f;
    *(float *)(quad + 56) = 2.0f;
    *(float *)(quad + 4) = -2.0f;
    *(float *)(quad + 36) = 2.0f;
    *(int *)(quad + 0) = 0;
    *(int *)(quad + 16) = 0;
    *(int *)(quad + 32) = 0;
    *(int *)(quad + 48) = 0;
    *(float *)(quad + 12) = 1.0f;
    *(float *)(quad + 28) = 1.0f;
    *(float *)(quad + 44) = 1.0f;
    *(long *)(quad + 128) = 0x0000FF9000000260L;
    *(float *)(quad + 20) = -2.0f;
    *(float *)(quad + 52) = 2.0f;
    *(float *)(quad + 60) = 1.0f;
}
/* localdecomp:end func_L01_0032CEB8 */

/* localdecomp:start func_L01_0032CF48 */
typedef struct { u8 p0[0x68]; u8 *w68; } M_32CAB0;
extern s32 func_0038CAD0(u8 *);
extern void func_L01_0032D348(M_32CAB0 *);
extern void func_L01_0032CE18(void *);

/* Draw callback of the Miniturret: draws the muzzle flash while its timer runs, then the shots
   in flight. */
void func_L01_0032CF48(M_32CAB0 *moby) {
    if (func_0038CAD0(moby->w68 + 68) == 0) {
        func_L01_0032D348(moby);
    }
    func_L01_0032CE18(moby);
}
/* localdecomp:end func_L01_0032CF48 */

/* localdecomp:start func_L01_0032CF90 */
typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    u8 pad50[0x20];
    long l70;
    long l78;
    long l80;
    long l88;
} A_0032CF90;
typedef struct {
    vu0_v4 m[4];
    vu0_v4 rot;
    vu0_v4 dir;
} B_0032CF90;

extern u8 D_001425C0[];
extern u8 D_L01_002C5600_0032CF90[];
extern u8 D_L01_001E2880_0032CF90[];
extern long func_00389598(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_00382538(void);
extern void func_0038D328(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws the muzzle glow as three camera-facing sprites, each half the size of the one before;
   the colors depend on the weapon's level. */
void func_L01_0032CF90(void *m, vu0_v4 *pos) {
    A_0032CF90 quad;
    B_0032CF90 transform;
    f32 size;
    u8 *camera;
    u8 *row_late;
    u8 *row;
    long texture;
    s32 alpha;

    func_L01_0032CEB8_0032CF90((char *)&quad);
    texture = func_00389598(0x2C);
    quad.l70 = 0;
    quad.l78 = texture;
    quad.l80 = 0x0000FF9000000260L;
    quad.l88 = 0x0000008000000048L;
    alpha = func_00382498(0x30, 0x40);
    row = D_L01_002C5600_0032CF90 + D_001425C0[0x15] * 0xF0;
    if (row[1] >= 2) {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x4F1808;
    } else {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x8183F;
    }
    camera = D_L01_001E2880_0032CF90;
    transform.rot.w = 0.0f;
    transform.rot.z = func_0038D160(((vu0_v4 *)(camera + 0x140))->x - pos->x, ((vu0_v4 *)(camera + 0x140))->y - pos->y);
    transform.rot.y = -func_0038D160(func_0038CF38(pos, camera + 0x140), ((vu0_v4 *)(camera + 0x140))->z - pos->z);
    transform.rot.x = func_00382538();
    func_0038D328(&transform, &transform.rot);
    vec_sub_ba(&transform.dir, camera + 0x140, pos);
    func_0038CF68(&transform.dir, &transform.dir, 0.25f);
    transform.m[3].x = pos->x + transform.dir.x;
    transform.m[3].y = pos->y + transform.dir.y;
    transform.m[3].z = pos->z + transform.dir.z;
    transform.m[3].w = 1.0f;
    size = func_003824E0(0.3f, 0.4f);
    func_0038CE20(&quad.m[0], &quad.m[0], size);
    func_0038CE20(&quad.m[1], &quad.m[1], size);
    func_0038CE20(&quad.m[2], &quad.m[2], size);
    func_0038CE20(&quad.m[3], &quad.m[3], size);
    func_003D2DA0(&quad, &transform, 0);
    func_0038CE20(&quad.m[0], &quad.m[0], 0.5f);
    func_0038CE20(&quad.m[1], &quad.m[1], 0.5f);
    func_0038CE20(&quad.m[2], &quad.m[2], 0.5f);
    func_0038CE20(&quad.m[3], &quad.m[3], 0.5f);
    alpha = func_00382498(0x40, 0x7F);
    row_late = D_L01_002C5600_0032CF90 + D_001425C0[0x15] * 0xF0;
    if (row_late[1] >= 2) {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x803010;
    } else {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x103080;
    }
    func_003D2DA0(&quad, &transform, 0);
    func_0038CE20(&quad.m[0], &quad.m[0], 0.5f);
    func_0038CE20(&quad.m[1], &quad.m[1], 0.5f);
    func_0038CE20(&quad.m[2], &quad.m[2], 0.5f);
    func_0038CE20(&quad.m[3], &quad.m[3], 0.5f);
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (func_00382498(0x40, 0x7F) << 24) + 0x7F7F7F;
    func_003D2DA0(&quad, &transform, 0);
}
/* localdecomp:end func_L01_0032CF90 */

/* localdecomp:start func_L01_0032D348 */
typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    f32 uv[8];
    long l70;
    long l78;
    long l80;
    long l88;
} A_0032D348;

extern u8 D_001425C0[];
extern u8 D_L01_002C5600_0032D348[];
extern vu0_v4 D_L01_001E29C0;
extern void func_L01_0032CEB8_0032D348(char *);
extern void func_L01_0032CF90_0032D348(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_003824E0(f32, f32);
extern s32 func_0013D3E0(void);
extern long func_00389598(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);

/* Draws the muzzle flash: two textured streaks, a narrow one and a twice as wide one, along the
   barrel from joint point 1, with a random length and a randomly flipped texture. */
void func_L01_0032D348(M_32CAB0 *moby) {
    A_0032D348 inner_quad;
    A_0032D348 outer_quad;
    vu0_v4 basis[4];
    vu0_v4 start;
    vu0_v4 end;
    vu0_v4 muzzle;
    vu0_v4 inner_half_width;
    vu0_v4 outer_half_width;
    u8 *q;
    u8 *r;
    u8 *vars;

    vars = moby->w68;
    func_003C2F58(moby, 1, &muzzle);
    start = muzzle;
    func_0038CF68(&end, vars + 0x30, func_003824E0(2.0f, 4.0f));
    func_0038D000(&end, &end, (u8 *)moby + 0xC0);
    vec_add_ab(&end, &end, &muzzle);
    func_L01_0032CF90_0032D348(moby, &start);
    inner_quad.l78 = func_00389598(0x17);
    inner_quad.l70 = 0;
    inner_quad.l80 = 0x0000FF9000000260L;
    inner_quad.l88 = 0x0000008000000048L;
    q = D_L01_002C5600_0032D348 + D_001425C0[0x15] * 0xF0;
    if (q[1] >= 2) {
        inner_quad.col[2] = inner_quad.col[3] = 0x803010;
        inner_quad.col[0] = inner_quad.col[1] = 0x7F803010;
    } else {
        inner_quad.col[2] = inner_quad.col[3] = 0x103080;
        inner_quad.col[0] = inner_quad.col[1] = 0x7F103080;
    }
    outer_quad.l78 = func_00389598(0x17);
    outer_quad.l80 = 0x0000FF9000000260L;
    outer_quad.l88 = 0x0000008000000048L;
    outer_quad.l70 = 0;
    r = D_L01_002C5600_0032D348 + D_001425C0[0x15] * 0xF0;
    if (r[1] >= 2) {
        outer_quad.col[2] = outer_quad.col[3] = 0x803010;
        outer_quad.col[0] = outer_quad.col[1] = 0x3F803010;
    } else {
        outer_quad.col[2] = outer_quad.col[3] = 0x103080;
        outer_quad.col[0] = outer_quad.col[1] = 0x3F103080;
    }
    *(vu0_q *)&inner_half_width = 0;
    *(vu0_q *)&outer_half_width = 0;
    inner_half_width.w = 1.0f;
    outer_half_width.w = 1.0f;
    inner_half_width.z = func_003824E0(0.1f, 0.3f);
    outer_half_width.z = inner_half_width.z + inner_half_width.z;
    func_L01_0032CEB8_0032D348((char *)&inner_quad);
    func_L01_0032CEB8_0032D348((char *)&outer_quad);
    if ((func_0013D3E0() & 1) == 0) {
        inner_quad.uv[0] = 0.0f;
        inner_quad.uv[1] = 0.0f;
        inner_quad.uv[2] = 0.0f;
        inner_quad.uv[3] = 1.0f;
        inner_quad.uv[4] = 1.0f;
        inner_quad.uv[5] = 0.0f;
        inner_quad.uv[6] = 1.0f;
        inner_quad.uv[7] = 1.0f;
        outer_quad.uv[0] = 0.0f;
        outer_quad.uv[1] = 0.0f;
        outer_quad.uv[2] = 0.0f;
        outer_quad.uv[3] = 1.0f;
        outer_quad.uv[4] = 1.0f;
        outer_quad.uv[5] = 0.0f;
        outer_quad.uv[6] = 1.0f;
        outer_quad.uv[7] = 1.0f;
    } else {
        inner_quad.uv[0] = 0.0f;
        inner_quad.uv[1] = 1.0f;
        inner_quad.uv[2] = 0.0f;
        inner_quad.uv[3] = 0.0f;
        inner_quad.uv[4] = 1.0f;
        inner_quad.uv[5] = 1.0f;
        inner_quad.uv[6] = 1.0f;
        inner_quad.uv[7] = 0.0f;
        outer_quad.uv[0] = 0.0f;
        outer_quad.uv[1] = 1.0f;
        outer_quad.uv[2] = 0.0f;
        outer_quad.uv[3] = 0.0f;
        outer_quad.uv[4] = 1.0f;
        outer_quad.uv[5] = 1.0f;
        outer_quad.uv[6] = 1.0f;
        outer_quad.uv[7] = 0.0f;
    }
    vec_sub_ba(&basis[0], &end, &start);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &D_L01_001E29C0, &start);
    func_0038CE90(&basis[2], &basis[1], &basis[0]);
    func_0038CF68(&basis[2], &basis[2], 1.0f);
    func_0038CE90(&basis[1], &basis[0], &basis[2]);
    basis[3] = start;
    inner_quad.m[0] = inner_half_width;
    outer_quad.m[0] = outer_half_width;
    func_0038CE20(&inner_quad.m[1], &inner_quad.m[0], -1.0f);
    func_0038CE20(&outer_quad.m[1], &outer_quad.m[0], -1.0f);
    func_0038D028(&inner_quad.m[0], &inner_quad.m[0], basis);
    func_0038D028(&inner_quad.m[1], &inner_quad.m[1], basis);
    func_0038D028(&outer_quad.m[0], &outer_quad.m[0], basis);
    func_0038D028(&outer_quad.m[1], &outer_quad.m[1], basis);
    inner_half_width.z = inner_half_width.z * 0.15f;
    basis[3] = end;
    outer_half_width.z = inner_half_width.z + inner_half_width.z;
    inner_quad.m[2] = inner_half_width;
    outer_quad.m[2] = outer_half_width;
    func_0038CE20(&inner_quad.m[3], &inner_quad.m[2], -1.0f);
    func_0038CE20(&outer_quad.m[3], &outer_quad.m[2], -1.0f);
    func_0038D028(&inner_quad.m[2], &inner_quad.m[2], basis);
    func_0038D028(&inner_quad.m[3], &inner_quad.m[3], basis);
    func_0038D028(&outer_quad.m[2], &outer_quad.m[2], basis);
    func_0038D028(&outer_quad.m[3], &outer_quad.m[3], basis);
    func_003D2DA0(&inner_quad, 0, 0);
    func_003D2DA0(&outer_quad, 0, 0);
}
/* localdecomp:end func_L01_0032D348 */

/* localdecomp:start func_L01_0032D7E8 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    u8 pad50[0x20];
    long l70;
    long l78;
    long l80;
    long l88;
} A_0032D7E8;
typedef struct {
    vu0_v4 m[4];
    vu0_v4 rot;
    vu0_v4 dir;
} B_0032D7E8;

extern u8 D_001425C0[];
extern u8 D_L01_002C5600_0032D7E8[];
extern u8 D_L01_001E2880_0032D7E8[];
extern void func_L01_0032CEB8_0032D7E8(char *);
extern long func_00389598(s32);
extern s32 func_00382498(s32, s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern f32 func_00382538(void);
extern void func_0038D328(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_003D2DA0(void *, void *, s32);

/* Draws the glow of a shot as three camera-facing sprites of shrinking size; the outer color
   depends on the weapon's level. */
void func_L01_0032D7E8(void *m, vu0_v4 *pos) {
    A_0032D7E8 quad;
    B_0032D7E8 transform;
    f32 size;
    u8 *camera;
    u8 *row;
    long texture;
    s32 alpha;

    func_L01_0032CEB8_0032D7E8((char *)&quad);
    texture = func_00389598(0xB);
    quad.l70 = 0;
    quad.l78 = texture;
    quad.l80 = 0x0000FF9000000260L;
    quad.l88 = 0x0000008000000048L;
    alpha = func_00382498(0x30, 0x40);
    row = D_L01_002C5600_0032D7E8 + D_001425C0[0x15] * 0xF0;
    if (row[1] >= 2) {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x806060;
    } else {
        quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (alpha << 24) + 0x80;
    }
    camera = D_L01_001E2880_0032D7E8;
    transform.rot.w = 0.0f;
    transform.rot.z = func_0038D160(((vu0_v4 *)(camera + 0x140))->x - pos->x, ((vu0_v4 *)(camera + 0x140))->y - pos->y);
    transform.rot.y = -func_0038D160(func_0038CF38(pos, camera + 0x140), ((vu0_v4 *)(camera + 0x140))->z - pos->z);
    transform.rot.x = func_00382538();
    func_0038D328(&transform, &transform.rot);
    vec_sub_ba(&transform.dir, camera + 0x140, pos);
    func_0038CF68(&transform.dir, &transform.dir, 0.25f);
    transform.m[3].x = pos->x;
    transform.m[3].y = pos->y;
    transform.m[3].z = pos->z;
    transform.m[3].w = 1.0f;
    size = func_003824E0(0.03f, 0.0625f);
    func_0038CE20(&quad.m[0], &quad.m[0], size);
    func_0038CE20(&quad.m[1], &quad.m[1], size);
    func_0038CE20(&quad.m[2], &quad.m[2], size);
    func_0038CE20(&quad.m[3], &quad.m[3], size);
    func_003D2DA0(&quad, &transform, 0);
    func_0038CE20(&quad.m[0], &quad.m[0], 0.5f);
    func_0038CE20(&quad.m[1], &quad.m[1], 0.5f);
    func_0038CE20(&quad.m[2], &quad.m[2], 0.5f);
    func_0038CE20(&quad.m[3], &quad.m[3], 0.5f);
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (func_00382498(0x40, 0x7F) << 24) + 0x1F1F1F;
    func_003D2DA0(&quad, &transform, 0);
    func_0038CE20(&quad.m[0], &quad.m[0], 0.5f);
    func_0038CE20(&quad.m[1], &quad.m[1], 0.5f);
    func_0038CE20(&quad.m[2], &quad.m[2], 0.5f);
    func_0038CE20(&quad.m[3], &quad.m[3], 0.5f);
    quad.col[0] = quad.col[1] = quad.col[2] = quad.col[3] = (func_00382498(0x40, 0x7F) << 24) + 0x7F7F7F;
    func_003D2DA0(&quad, &transform, 0);
}
/* localdecomp:end func_L01_0032D7E8 */

/* localdecomp:start func_L01_0032DB08 */
typedef struct {
    vu0_v4 m[4];
    u32 col[4];
    f32 uv[8];
    long l70;
    long l78;
    long l80;
    long l88;
} A_0032DB08;

extern u8 D_001425C0[];
extern u8 D_L01_002C5600_0032DB08[];
extern vu0_v4 D_L01_001E29C0;
extern void func_L01_0032CEB8_0032DB08(char *);
extern void func_L01_0032D7E8_0032DB08(void *, void *);
extern long func_00389598(s32);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D028(void *, void *, void *);
extern void func_003D2DA0(void *, void *, s32);

/* Draws one shot: its glow at the head and two textured streaks from there to the tail point. */
void func_L01_0032DB08(void *turret, void *head_point, void *tail_point) {
    vu0_v4 *head = head_point;
    vu0_v4 *tail = tail_point;
    A_0032DB08 core_quad;
    A_0032DB08 glow_quad;
    vu0_v4 basis[4];
    vu0_v4 core_half_width;
    vu0_v4 glow_half_width;
    u8 *q;
    u8 *r;

    core_quad.l78 = func_00389598(0xE);
    core_quad.col[0] = core_quad.col[1] = 0x7F7F7F7F;
    core_quad.l80 = 0x0000FF9000000260L;
    core_quad.l70 = 0;
    core_quad.l88 = 0x0000008000000048L;
    glow_quad.l78 = func_00389598(0xE);
    glow_quad.l80 = 0x0000FF9000000260L;
    glow_quad.l88 = 0x0000008000000048L;
    glow_quad.l70 = 0;
    q = D_L01_002C5600_0032DB08 + D_001425C0[0x15] * 0xF0;
    if (q[1] >= 2) {
        glow_quad.col[0] = glow_quad.col[1] = 0x7F806060;
    } else {
        glow_quad.col[0] = glow_quad.col[1] = 0x7F000080;
    }
    *(vu0_q *)&core_half_width = 0;
    *(vu0_q *)&glow_half_width = 0;
    core_half_width.z = 0.015f;
    glow_half_width.z = 0.0824999958f;
    core_half_width.w = 1.0f;
    glow_half_width.w = 1.0f;
    func_L01_0032CEB8_0032DB08((char *)&core_quad);
    func_L01_0032CEB8_0032DB08((char *)&glow_quad);
    func_L01_0032D7E8_0032DB08(turret, head);
    core_quad.uv[0] = 0.0f;
    core_quad.uv[1] = 0.0f;
    core_quad.uv[2] = 0.0f;
    core_quad.uv[3] = 1.0f;
    core_quad.uv[4] = 1.0f;
    core_quad.uv[5] = 0.0f;
    core_quad.uv[6] = 1.0f;
    core_quad.uv[7] = 1.0f;
    glow_quad.uv[0] = 0.0f;
    glow_quad.uv[1] = 0.0f;
    glow_quad.uv[2] = 0.0f;
    glow_quad.uv[3] = 1.0f;
    glow_quad.uv[4] = 1.0f;
    glow_quad.uv[5] = 0.0f;
    glow_quad.uv[6] = 1.0f;
    glow_quad.uv[7] = 1.0f;
    vec_sub_ba(&basis[0], tail, head);
    func_0038CF68(&basis[0], &basis[0], 1.0f);
    vec_sub_ba(&basis[1], &D_L01_001E29C0, head);
    func_0038CE90(&basis[2], &basis[1], &basis[0]);
    func_0038CF68(&basis[2], &basis[2], 1.0f);
    func_0038CE90(&basis[1], &basis[0], &basis[2]);
    basis[3] = *head;
    core_quad.m[0] = core_half_width;
    glow_quad.m[0] = glow_half_width;
    func_0038CE20(&core_quad.m[1], &core_quad.m[0], -1.0f);
    func_0038CE20(&glow_quad.m[1], &glow_quad.m[0], -1.0f);
    func_0038D028(&core_quad.m[0], &core_quad.m[0], basis);
    func_0038D028(&core_quad.m[1], &core_quad.m[1], basis);
    func_0038D028(&glow_quad.m[0], &glow_quad.m[0], basis);
    func_0038D028(&glow_quad.m[1], &glow_quad.m[1], basis);
    basis[3] = *tail;
    r = D_L01_002C5600_0032DB08 + D_001425C0[0x15] * 0xF0;
    if (r[1] >= 2) {
        glow_quad.col[2] = glow_quad.col[3] = 0x806060;
    } else {
        glow_quad.col[2] = glow_quad.col[3] = 0x80;
    }
    core_half_width.z = core_half_width.z * 0.25f;
    glow_half_width.z = core_half_width.z * 5.5f;
    core_quad.m[2] = core_half_width;
    glow_quad.m[2] = glow_half_width;
    func_0038CE20(&core_quad.m[3], &core_quad.m[2], -1.0f);
    func_0038CE20(&glow_quad.m[3], &glow_quad.m[2], -1.0f);
    func_0038D028(&core_quad.m[2], &core_quad.m[2], basis);
    func_0038D028(&core_quad.m[3], &core_quad.m[3], basis);
    func_0038D028(&glow_quad.m[2], &glow_quad.m[2], basis);
    func_0038D028(&glow_quad.m[3], &glow_quad.m[3], basis);
    func_003D2DA0(&core_quad, 0, 0);
    func_003D2DA0(&glow_quad, 0, 0);
}
/* localdecomp:end func_L01_0032DB08 */

/* localdecomp:start func_L01_0032DED0 */
extern vu0_v4 D_L01_001E29C0;
extern f32 D_L01_001DCE90;
__asm__(".extern D_L01_001DCE90, 4");
extern f32 D_L01_001DCE94;
__asm__(".extern D_L01_001DCE94, 4");
extern f32 D_L01_001DCE98;
__asm__(".extern D_L01_001DCE98, 4");
extern f32 D_L01_001DCE9C;
__asm__(".extern D_L01_001DCE9C, 4");
extern f32 D_L01_001DCEA0;
__asm__(".extern D_L01_001DCEA0, 4");
extern f32 D_L01_001DCEA4;
__asm__(".extern D_L01_001DCEA4, 4");
extern f32 D_L01_001DCEA8;
__asm__(".extern D_L01_001DCEA8, 4");
extern u8 D_001425C0[];
extern u8 D_L01_002C5600[];
extern void func_L01_004C7D98(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_00382468(s32);
extern void func_0038D890(void *, void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern f32 func_L01_00443A18(f32, f32);
extern s32 func_0013D3E0(void);
extern u8 *func_L01_0046B458(void *, s32, f32, f32, u32, s32, s32, void *, f32, s32);

/* Spawns the given number of pairs of sparkle particles at a shot's impact point, thrown out
   around the surface's up direction. */
void func_L01_0032DED0(u8 *pos, s32 count) {
    vu0_v4 velocity, at, to_camera, gravity_up, base, camera_push;
    f32 size, speed;
    s32 spin, i;
    u32 colour;
    u8 *sparkle;
    u8 *row;

    vec_sub_ab(&to_camera, &D_L01_001E29C0, pos);
    func_L01_004C7D98(pos, &gravity_up);
    speed = func_0038CE68(&gravity_up, &to_camera);
    func_0038CE20(&base, &gravity_up, speed);
    vec_sub_ab(&to_camera, &to_camera, &base);
    for (i = 0; i < count; i++) {
            colour = 0x7F000080;
            size = func_003824E0(D_L01_001DCEA4, D_L01_001DCEA8);
            spin = func_00382468(2);
            if (spin == 0) spin--;
            func_0038D890(&velocity, &to_camera, &gravity_up, func_003824E0(-1.0471976f, 1.0471976f));
            speed = func_003824E0(D_L01_001DCE90, D_L01_001DCE94) * 0.020000001f;
            func_0038CF68(&velocity, &velocity, speed);
            velocity.z = func_003824E0(D_L01_001DCE98, D_L01_001DCE9C) * 0.020000001f;
            *(vu0_q *)&at = *(vu0_q *)pos;
            at.x += func_L01_00443A18(0.0f, 0.15f);
            at.y += func_L01_00443A18(0.0f, 0.15f);
            at.z += func_L01_00443A18(0.0f, 0.15f);
            row = D_L01_002C5600 + D_001425C0[0x15] * 0xF0;
            if (row[1] >= 2) colour = 0x7F806060;
            if ((func_0013D3E0() & 1) == 0) {
                func_0038CE20(&velocity, &velocity, 1.5f);
                sparkle = func_L01_0046B458(&at, 0x32, size * 0.1f * 3.5f, size, colour, 0, spin, &velocity, D_L01_001DCEA0 * 1.44f, 1);
                if (sparkle) sparkle[9] = 0x74;
                sparkle = func_L01_0046B458(&at, 0x32, size * 0.07f * 3.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DCEA0 * 1.44f, 1);
                if (sparkle) sparkle[9] = 0x74;
            } else {
                vec_sub_ba(&camera_push, &D_L01_001E29C0, &at);
                func_0038CF68(&camera_push, &camera_push, speed);
                vec_add_ab(&velocity, &velocity, &camera_push);
                sparkle = func_L01_0046B458(&at, 0x21, size * 0.1f * 20.5f, size, colour, 0, spin, &velocity, D_L01_001DCEA0 * 1.44f, 1);
                if (sparkle) sparkle[9] = 0x74;
                sparkle = func_L01_0046B458(&at, 0x21, size * 0.07f * 20.5f, size * 0.7f, 0x7F7F7F7F, 1, -spin, &velocity, D_L01_001DCEA0 * 1.44f, 1);
                if (sparkle) sparkle[9] = 0x74;
            }
        }
}
/* localdecomp:end func_L01_0032DED0 */

/* localdecomp:start func_L01_0032E2B0 */
/* Switches a Miniturret that is not already being destroyed to state 8, which blows it up. */
void func_L01_0032E2B0(void *moby) {
    if ((u8) (*(u8 *)((u8 *)moby + 0x20)) < 8U) {
        *(u8 *)((u8 *)moby + 0x20) = 8U;
    }
}
/* localdecomp:end func_L01_0032E2B0 */

/* localdecomp:start func_L01_0032E2D0 */
typedef struct {
    vu0_v4 start, to, velocity;
    u8 *hit;
    s32 *ignore;
    s32 ignore_count;
    f32 radius, bounce_keep, scale;
    s32 zero48, zero4c, enabled;
    u8 *material;
    s32 enabled58;
    f32 skin;
} Query_0032E2D0;

extern s32 D_L01_001DCE4C;
__asm__(".extern D_L01_001DCE4C, 16");
extern f32 D_L01_001DCEB0;
__asm__(".extern D_L01_001DCEB0, 4");
extern f32 D_L01_001DCEB8;
__asm__(".extern D_L01_001DCEB8, 4");
extern void *D_L01_001E1090;
__asm__(".extern D_L01_001E1090, 4");
extern void *D_L01_001E1098_0032E2D0;
__asm__(".extern D_L01_001E1098_0032E2D0, 16");
extern u8 D_L01_00278990[];
extern u8 *D_L01_00278350[];
extern f32 D_L01_002784E0[][3];
extern u8 *D_L01_001DAFEC;
extern s32 D_L01_001D673C_0032E2D0, D_L01_001D6740_0032E2D0;
__asm__(".extern D_L01_001D673C_0032E2D0, 16");
__asm__(".extern D_L01_001D6740_0032E2D0, 16");
extern u8 *D_L01_001EEA80[];
extern vu0_v4 D_001A4C60;
extern s32 D_001A71A4[];

extern void func_L01_004C7D98(void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_0038CE90(void *, void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038D0B0(f32);
extern f32 func_0038D098(f32);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038D810(void *, void *);
extern void func_0038D5F0(void *, void *, void *);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_004C7D40(void *, void *, f32);
extern s32 func_L01_004C7E70(Query_0032E2D0 *, s32);
extern s32 func_L01_004CB2D8(void);
extern void func_L01_004CAB30(void *, void *);
extern s32 func_L01_004CB018(void *);
extern void func_L01_004C67A0(void *, void *, s32, f32, f32, f32, f32);
extern u8 *func_L01_003016B0(void *, s32, f32, f32);
extern s32 func_L01_004CADE8(void *, void *);
extern void func_L01_0032FB80(void);
extern s32 func_L01_004AAC98(s32, s32, void *, s32);
extern void func_L01_00444F38(void *, s32, s32, s32, s32);
extern void func_L01_004C8668(s32);
extern void func_0038D5B0(void *, void *);
extern void func_0038D028(void *, void *, void *);
extern void func_0038D000(void *, void *, void *);
extern f32 func_L01_004395E0(void *);
extern void func_L01_0032F1B8_0032E2D0(void *);
extern s32 func_L01_004C85C8(void *, s32, f32, f32, f32);
extern f32 func_L01_0040E570(void *, void *);
extern s32 func_0038CB00(void *);
extern s32 func_003D4D00(void *, s32, void *, s32, f32);
extern s32 func_00382498(s32, s32);
extern void func_L01_004450F0(void *, s32, s32);
extern void func_L01_0032F4E0_0032E2D0(void *);
extern void func_L01_0032F3E0_0032E2D0(void *);
extern s32 func_L01_004C80F8(void *, s32);
extern void func_L01_0032EF88_0032E2D0(void *);
extern void func_L01_0032F020_0032E2D0(void *);
extern void func_L01_0044BB30(void *, void *, s32, f32, f32);
extern void func_L01_004C81A8(s32);
extern void func_L01_004CAE60(void *, s32);
extern void func_003C2880(void *);
extern s32 func_003A52A0(s32, s32, void *);
extern void func_L01_00409428(void *, void *, void *, void *, void *, s32, s32, s32, u32, u32);
extern void func_00382580(void *, f32, f32);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 func_L01_0032EE48_0032E2D0(void *, void *, void *, f32);
extern void func_L01_0032F718(void *);
extern s32 func_0038CAD0(u8 *);
extern void func_L01_0032F0D8_0032E2D0(void *);
extern void func_L01_0032F138_0032E2D0(void *);
extern void func_L01_00404A10(void (*)(void *), void *);
extern void func_L01_0032FBA0(void *);

typedef struct { u8 pad[0x100]; s32 slot[16]; } Tbl_0032E2D0;
extern Tbl_0032E2D0 D_L01_00278990_0032E2D0;
typedef struct { u8 pad0[0x80]; vu0_v4 pos; u8 pad90[0x368 - 0x90]; s16 h368; u8 pad36a[0x25C0 - 0x36A]; u8 *moby; } Hero_0032E2D0;
extern Hero_0032E2D0 D_001A4BE0_0032E2D0;
/* Copies three floats. */
static __inline__ void copy3_0032E2D0(f32 *d, f32 *s) {
    d[0] = s[0];
    d[1] = s[1];
    d[2] = s[2];
}
/* Update of the upgraded, missile-firing Miniturret. States 1 to 9 follow the plain turret (fly,
   deploy, search, fire, fold, wait, sink, explode, remove); 10 and 11 move it to a new spot near
   the hero, which it does when enemies are near the hero but the turret is far away. */
void func_L01_0032E2D0(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 old_position;
    s32 ignored_classes[2];
    vu0_v4 gravity_up, barrel_axis, tilt_quat, tilt_axis, tilt_matrix[3];
    Query_0032E2D0 sweep;
    vu0_v4 offset, platform_inverse[4];
    s32 sweep_result, surface_class, idx, n, found;
    f32 half_angle;
    u8 *other;
    u8 **unused_it;

    switch (moby[0x20]) {
    case 0:
        moby[0x20] = 1;
        {
            s32 id = D_L01_001DCE4C;
            *(s32 *)(vars + 0x6C) = id;
            D_L01_001DCE4C = (id + 1) % 100;
        }
        *(s16 *)(vars + 0x90) = 150;
        *(s32 *)(moby + 0x98) = 0;
    case 1:
        func_L01_004C7D98(moby + 0x10, &gravity_up);
        func_0038CF68(&barrel_axis, moby + 0xE0, 1.0f);
        func_0038CE90(&tilt_axis, &barrel_axis, &gravity_up);
        half_angle = func_0038CE68(&barrel_axis, &gravity_up) * 0.5f;
        func_0038CE20(&tilt_quat, &tilt_axis, func_0038D0B0(half_angle));
        tilt_quat.w = func_0038D098(half_angle);
        func_0038D810(&tilt_quat, tilt_matrix);
        func_0038D5F0(moby + 0xC0, tilt_matrix, moby + 0xC0);
        old_position = *(vu0_v4 *)(moby + 0x10);
        vec_add_ba(moby + 0x10, moby + 0x10, vars);
        func_L01_004C8688(*(s8 *)(vars + 0x4F), vars, 0);
        func_L01_004C7D40(moby + 0x10, vars, D_L01_001DCEB0 * 0.00040000002f);
        ignored_classes[0] = 0;
        ignored_classes[1] = 0xC5A;
        sweep.start = old_position;
        sweep.to = *(vu0_v4 *)(moby + 0x10);
        sweep.velocity = *(vu0_v4 *)vars;
        sweep.ignore = ignored_classes;
        sweep.radius = 0.13f;
        sweep.bounce_keep = D_L01_001DCEB8;
        sweep.scale = 0.5555556f;
        sweep.skin = 0.0962f;
        sweep.hit = moby;
        sweep.ignore_count = 2;
        sweep.zero48 = 0;
        sweep.zero4c = 0;
        sweep.enabled = 1;
        sweep.enabled58 = 1;
        sweep_result = func_L01_004C7E70(&sweep, -1);
        *(vu0_v4 *)(moby + 0x10) = sweep.to;
        *(vu0_v4 *)vars = sweep.velocity;
        if (func_L01_004CB2D8() != 0) {
            func_L01_004CAB30(moby + 0x10, moby + 0x10);
        }
        if (sweep_result != 2) {
            break;
        }
        if (sweep.hit == 0 || (*(s16 *)(sweep.hit + 0xAA) != 0xCB && *(s16 *)(sweep.hit + 0xAA) != 0x1366 &&
                               *(s16 *)(sweep.hit + 0xAA) != 0x1367)) {
            u8 *hit;
            qzero(vars);
            hit = sweep.hit;
            *(u8 **)(vars + 0x70) = hit;
            if (hit != 0) {
                *(f32 *)(vars + 0x74) = *(f32 *)(hit + 0x10);
                *(f32 *)(vars + 0x78) = *(f32 *)(hit + 0x14);
                *(f32 *)(vars + 0x7C) = *(f32 *)(hit + 0x18);
            }
            surface_class = func_L01_004CB018(sweep.material);
            if (surface_class == sweep_result) {
                *(f32 *)(vars + 8) = -0.030000001f;
                moby[0x20] = 7;
                if (sweep.material == 0) {
                    u8 *effect;
                    func_L01_004C67A0(D_L01_001E1090, D_L01_001E1098_0032E2D0, 1, *(f32 *)(moby + 0x10), *(f32 *)(moby + 0x14), 0.5f, -0.35f);
                    effect = func_L01_003016B0(moby + 0x10, 3, 2.0f, 1.025f);
                    if (effect != 0) {
                        effect[0x23] = 0x70;
                    }
                }
            } else if (surface_class == 1) {
                moby[0x20] = 8;
            } else {
                *(s8 *)(vars + 0x4E) = func_L01_004CADE8(&D_L01_00278990_0032E2D0, moby);
                func_L01_0032FB80();
                if (D_L01_00278990_0032E2D0.slot[*(s8 *)(vars + 0x4E)] != 0) {
                    moby[0x20] = 2;
                    func_L01_004AAC98(1, 0, moby, 0x1367);
                    func_L01_00444F38(moby, 1, 0, 0, 0);
                } else {
                    moby[0x20] = 6;
                }
            }
            func_L01_004C8668(*(s8 *)(vars + 0x4F));
            D_L01_00278350[*(s32 *)(vars + 0x6C)] = D_L01_001DAFEC;
            if (D_L01_001DAFEC != 0) {
                vec_sub_ab(&offset, moby + 0x10, D_L01_001DAFEC + 0x10);
                func_0038D5B0(platform_inverse, D_L01_00278350[*(s32 *)(vars + 0x6C)] + 0xC0);
                func_0038D028(&offset, &offset, platform_inverse);
                copy3_0032E2D0(D_L01_002784E0[*(s32 *)(vars + 0x6C)], (f32 *)&offset);
            }
            *(s32 *)(moby + 0x98) = *(s32 *)(*(u8 **)(moby + 0x24) + 0x10);
        } else {
            func_0038CE20(vars, vars, 1.1f);
        }
        break;
    case 2:
        if (6.5f <= func_L01_004395E0(moby)) {
            func_L01_00444F38(moby, 2, 0, 0, 0);
            moby[0x20] = 3;
        }
        break;
    case 3:
        func_L01_0032F1B8_0032E2D0(moby);
        other = *(u8 **)(vars + 0x70);
        if (other != 0) {
            if (other[0x20] == 0xFE) {
                *(s32 *)(moby + 0x98) = 0;
                *(s8 *)(vars + 0x4F) = func_L01_004C85C8(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            } else if (other[0x20] == 0xFD) {
                *(s32 *)(moby + 0x98) = 0;
                *(s8 *)(vars + 0x4F) = func_L01_004C85C8(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            }
        }
        if (D_001A4BE0_0032E2D0.h368 == 0 && D_L01_001D673C_0032E2D0 == 0 && D_L01_001D6740_0032E2D0 == 0) {
            if (400.0f < func_L01_0040E570(&D_001A4BE0_0032E2D0.pos, moby + 0x10) && func_0038CB00(vars + 0x90) != 0) {
                s32 j;
                found = 0;
                n = func_003D4D00(&D_001A4BE0_0032E2D0.pos, 1, D_001A4BE0_0032E2D0.moby, 0, 20.0f);
                for (j = 0; j < n; j++) {
                    other = D_L01_001EEA80[j];
                    if (other != 0 && *(u8 **)(other + 0x24) != 0 && (*(u8 **)(other + 0x24))[0x46] == 5) {
                        found = 1;
                    }
                }
                if (found != 0) {
                    *(s16 *)(vars + 0x90) = (func_00382498(180, 240) * 5 + 2) / 6;
                    func_L01_004450F0(moby, 10, -1);
                }
            }
        }
        break;
    case 4:
        func_L01_0032F3E0_0032E2D0(moby);
        func_L01_0032F4E0_0032E2D0(moby);
        other = *(u8 **)(vars + 0x70);
        if (other != 0) {
            if (other[0x20] == 0xFE) {
                *(s32 *)(moby + 0x98) = 0;
                *(s8 *)(vars + 0x4F) = func_L01_004C85C8(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            } else if (other[0x20] == 0xFD) {
                *(s32 *)(moby + 0x98) = 0;
                *(s8 *)(vars + 0x4F) = func_L01_004C85C8(moby, 0, 1.0f, 1.0f, 1.0f);
                moby[0x20] = 1;
                *(s32 *)(vars + 0x70) = 0;
            }
        }
        break;
    case 5:
        if (func_L01_004395E0(moby) <= 1.0f) {
            func_L01_00444F38(moby, 0, 0, 0, 0);
            *(f32 *)(moby + 0x48) = 1.0f;
            moby[0x20] = 6;
        }
        break;
    case 6:
        if (D_L01_00278990_0032E2D0.slot[*(s8 *)(vars + 0x4E)] != 0) {
            moby[0x20] = 2;
            func_L01_004AAC98(1, 0, moby, 0x1367);
            func_L01_00444F38(moby, 1, 0, 0, 0);
            *(s32 *)(vars + 0x48) = func_L01_004C80F8(moby, 0);
        }
        break;
    case 7:
        func_L01_0032EF88_0032E2D0(moby);
        func_L01_0032F020_0032E2D0(moby);
        break;
    case 8:
        func_L01_004AAC98(3, 0, moby, 0x1367);
        func_L01_0044BB30(moby, moby + 0x10, -1, 0.5f, 13.0f);
        moby[0x20] = 9;
        *(u16 *)(moby + 0x34) = *(u16 *)(moby + 0x34) | 0x41;
        break;
    case 9:
        if (*(s32 *)(vars + 0x48) != -1) {
            func_L01_004C81A8(*(s32 *)(vars + 0x48));
        }
        if (*(s8 *)(vars + 0x4E) != -1) {
            func_L01_004CAE60(&D_L01_00278990_0032E2D0, *(s8 *)(vars + 0x4E));
        }
        func_003C2880(moby);
        return;
    case 11:
        if (*(s16 *)(vars + 0x9E) == 2) {
            func_L01_004450F0(moby, 3, -1);
            break;
        }
        if ((*(unsigned long *)(vars + 0x98) & 0xFFFFFFFF00000000UL) == 0x0001002100000000UL) {
            func_003A52A0(5, 0, moby);
        }
        func_L01_00409428(moby, vars + 0x9C, vars + 0x9E, vars + 0x80, moby + 0xF0, 2, 3, 0x25, 0xFF8040, 0x8F1010);
        break;
    case 10:
        func_00382580(&offset, 3.0f, 6.5f);
        vec_add_ab(&offset, &offset, &D_001A4C60);
        if (offset.z < D_001A4C60.z) {
            offset.z = D_001A4C60.z;
        }
        offset.z = func_003C3D30(&offset, 0, 0, 0.5f) + 1.0f;
        if (func_L01_0032EE48_0032E2D0(vars + 0x80, &offset, moby, 10.0f) != 0 &&
            400.0f < func_L01_0040E570(&D_001A4C60, moby + 0x10) && func_L01_004CB2D8() == 0) {
            func_L01_004450F0(moby, 11, -1);
            func_003A52A0(5, 0, moby);
            *(s16 *)(vars + 0x9E) = 0;
            *(s16 *)(vars + 0x9C) = 0x25;
            break;
        }
        func_L01_004450F0(moby, 3, -1);
        break;
    case 12:
        break;
    default:
        break;
    }
    if (moby[0x20] >= 2 && D_L01_00278350[*(s32 *)(vars + 0x6C)] != 0) {
        copy3_0032E2D0((f32 *)&gravity_up, D_L01_002784E0[*(s32 *)(vars + 0x6C)]);
        gravity_up.w = 0.0f;
        func_0038D000(&gravity_up, &gravity_up, D_L01_00278350[*(s32 *)(vars + 0x6C)] + 0xC0);
        vec_add_ab(moby + 0x10, D_L01_00278350[*(s32 *)(vars + 0x6C)] + 0x10, &gravity_up);
    }
    if (moby[0x20] == 3 || moby[0x20] == 4) {
        func_L01_0032F718(moby);
    }
    func_L01_0040E050(vars + 0x5C);
    if (func_0038CAD0(vars + 0x40) != 0 || D_001A71A4[0] == 0x74) {
        if (moby[0x20] != 9) {
            moby[0x20] = 8;
        }
    }
    if (moby[0x20] == 3 || moby[0x20] == 4) {
        func_L01_0032F0D8_0032E2D0(moby);
        if (D_L01_00278990_0032E2D0.slot[*(s8 *)(vars + 0x4E)] == 0) {
            func_L01_00444F38(moby, 1, 9, 0, 0);
            moby[0x20] = 5;
            *(f32 *)(moby + 0x48) = -1.0f;
            func_L01_004C81A8(*(s32 *)(vars + 0x48));
            *(s32 *)(vars + 0x48) = -1;
            *(s16 *)(vars + 0x4C) = 1;
            *(s32 *)(vars + 0x50) = 0;
            *(s32 *)(vars + 0x44) = 0;
            *(s32 *)(vars + 0x64) = 0;
            *(vu0_v4 *)(vars + 0x30) = *(vu0_v4 *)(vars + 0x10);
            *(vu0_v4 *)(vars + 0x20) = *(vu0_v4 *)(vars + 0x10);
        }
    }
    if (moby[0x20] < 8 && *(u8 **)(vars + 0x70) != 0) {
        if (*(s32 *)(*(u8 **)(vars + 0x70) + 0x24) != 0) {
            func_L01_0032F138_0032E2D0(moby);
        } else {
            *(s32 *)(vars + 0x70) = 0;
        }
    }
    func_L01_00404A10(func_L01_0032FBA0, moby);
}
/* localdecomp:end func_L01_0032E2D0 */

/* localdecomp:start func_L01_0032EE48 */
#include "vu0.h"

typedef struct {
    u8 pad0[0x18];
    s32 m18;
    u8 pad1c[0x20 - 0x1C];
    vu0_q m20;
} G_32EE48_0032EE48;
extern G_32EE48_0032EE48 D_L01_001EAA00_0032EE48;
extern s32 D_001A71A0[];
extern void func_L01_004C7D98_0032EE48(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_003D5630(void);
extern s32 func_L01_003FB640_0032EE48(f32 *, s32, u8 *, f32);

/* Looks for standing room below a point, along the moby's up direction. On acceptable ground it
   writes the hit point, records the moby stood on (pvars +0x70) and returns 1; otherwise returns
   0. */
s32 func_L01_0032EE48(vu0_q *hit_point, f32 *pos, u8 *moby, f32 depth) {
    vu0_v4 up;
    vu0_v4 end;
    u32 material;
    u8 *vars;
    s32 hero_moby;
    s32 ground_moby;
    vu0_q *coll_point;

    func_L01_004C7D98_0032EE48(moby + 0x10, &up);
    func_0038CE20(&up, &up, -depth);
    vec_add_ba(&end, pos, &up);
    if (func_003D3CB0(pos, &end, 0x10, moby, 0) != 0) {
        material = func_003D5630();
        if (material >= 2) {
            if (material != 11 && material != 7 && material != 13 && material != 14) {
                vars = *(u8 **)(moby + 0x68);
                coll_point = &D_L01_001EAA00_0032EE48.m20;
                *hit_point = *coll_point;
                hero_moby = D_001A71A0[0];
                if (D_L01_001EAA00_0032EE48.m18 != hero_moby) {
                    if (func_L01_003FB640_0032EE48(pos, 2, (u8 *)hero_moby, 0.9f) != 0) {
                        return 0;
                    }
                    ground_moby = D_L01_001EAA00_0032EE48.m18;
                    if (ground_moby != 0 && vars != 0) {
                        *(s32 *)(vars + 0x70) = ground_moby;
                    } else {
                        *(s32 *)(vars + 0x70) = 0;
                    }
                    return 1;
                }
            }
            return 0;
        }
    }
    return 0;
}
/* localdecomp:end func_L01_0032EE48 */

/* localdecomp:start func_L01_0032EF88 */
#include "vu0.h"
extern float D_L01_001DCEB0;
__asm__(".extern D_L01_001DCEB0, 4");
extern void func_L01_004C7D40(void *, void *, f32);
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 pad21[0x68 - 0x21];
    vu0_v4 *vel;
} GeObj;
/* Moves the upgraded turret while it sinks in liquid, with a tenth of the normal gravity, and
   switches to state 8 when it hits something. */
void func_L01_0032EF88(GeObj *moby) {
    vu0_v4 old_position;
    vu0_v4 *velocity = moby->vel;
    old_position = moby->pos;
    vec_add_ab(&moby->pos, &moby->pos, velocity);
    func_L01_004C7D40(&moby->pos, velocity, D_L01_001DCEB0 * 0.00040000002f * 0.1f);
    if (func_003D3CB0(&old_position, &moby->pos, 0x10, moby, 0) != 0) {
        moby->b20 = 8;
    }
}
/* localdecomp:end func_L01_0032EF88 */

/* localdecomp:start func_L01_0032F020 */
extern s32 func_00382468(s32);
extern f32 func_003C3EC8(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_003824E0(f32, f32);
extern s32 func_L01_00468678(s32, s32, f32, f32, s32);

/* Spawns a bubble at the sinking upgraded turret, on about one call in four. */
void func_L01_0032F020(u8 *moby) {
    f32 velocity[4];
    f32 surface_height;
    u8 *vars = *(u8 **)(moby + 0x68);

    if (func_00382468(4) != 0) {
        return;
    }
    surface_height = func_003C3EC8(moby + 0x10, velocity);
    func_0038CE20(velocity, vars, 0.25f);
    func_L01_00468678((s32)(moby + 0x10), (s32)velocity, func_003824E0(0.05f, 0.1f) * 210000.0f, surface_height, 0x88A0A0A0);
}
/* localdecomp:end func_L01_0032F020 */

/* localdecomp:start func_L01_0032F0D8 */
extern void func_003C2F58(void *, s32, void *);
extern s32 func_L01_003FB640(f32 *, s32, u8 *, f32);
extern s32 D_L01_001EAA1C[];

/* Destroys the upgraded turret (state 8) when a small sphere at its joint point 0 is pushed out
   of collision and D_L01_001EAA1C is positive. */
void func_L01_0032F0D8(u8 *moby) {
    f32 point[4];

    func_003C2F58(moby, 0, point);
    if (func_L01_003FB640(point, 2, moby, 0.25f) && D_L01_001EAA1C[0] > 0) {
        moby[32] = 8;
    }
}
/* localdecomp:end func_L01_0032F0D8 */

/* localdecomp:start func_L01_0032F138 */
extern s32 func_L01_0044C638(u8 *, s32, u8 *, u8 *, u8 *, u8 *);
extern f32 func_003C3D30(void *, s32, s32, f32);
extern s32 D_001D545C;
__asm__(".extern D_001D545C, 16");
extern void *D_L01_001EAA18[];

/* Carries the upgraded turret along with the moby it stands on (pvars +0x70). On level 7 it also
   lets go when the ground probe below finds no moby. */
void func_L01_0032F138(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);

    func_L01_0044C638(moby, *(s32 *)(vars + 0x70), moby + 0x10, moby + 0xF0, moby + 0x10, moby + 0xF0);
    if (D_001D545C == 7) {
        func_003C3D30(moby + 0x10, 0, 0, 0.5f);
        if (D_L01_001EAA18[0] == 0) {
            *(s32 *)(vars + 0x70) = 0;
        }
    }
}
/* localdecomp:end func_L01_0032F138 */

/* localdecomp:start func_L01_0032F1B8 */
typedef struct { s32 w[3]; } Params_0032F1B8;
typedef struct { f32 x, y, z, w; } Vec_0032F1B8;
typedef struct {
    u8 p0[0x10];
    vu0_q q10;
    Vec_0032F1B8 v20;
    vu0_q q30;
    u8 p40[0xC];
    s16 h4C;
    u8 p4E[6];
    s32 w54;
    u8 p58[4];
    s32 w5C;
    u8 *w60;
    u8 *w64;
    u8 p68[4];
} S_0032F1B8;
extern Params_0032F1B8 D_L01_001DCED8_0032F1B8;
extern u8 D_L01_001DAFF0;
__asm__(".extern D_L01_001DAFF0, 16");
extern f32 D_L01_001DCEC4;
__asm__(".extern D_L01_001DCEC4, 4");
extern void func_L01_004C7D98(void *, void *);
extern void func_003C2F58(void *, s32, void *);
extern u8 *func_L01_004501E8(void *, void *, f32, f32, f32, void *, s32, s32, s32, f32, f32, s32, void *, s32, s32, s32);
extern void func_0038CE90(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003C48A8(void *, void *);
extern f32 func_L01_00443A18(f32, f32);
extern f32 func_0038DAB8(f32, f32);
extern f32 func_003824E0(f32, f32);
extern void func_00382760(void *, f32, f32, f32);

/* Searches for a target for the upgraded turret; on finding one it starts firing (state 4).
   Without one, each time the current turn has finished it picks a new random direction to sweep
   towards. */
void func_L01_0032F1B8(u8 *moby) {
    S_0032F1B8 *vars = *(S_0032F1B8 **)(moby + 0x68);
    vu0_v4 gravity_up;
    vu0_v4 muzzle;
    Params_0032F1B8 params;
    vu0_v4 angles;
    vu0_v4 basis[4];
    vu0_v4 axis;
    Vec_0032F1B8 aim_hit;
    f32 yaw;
    f32 pitch;

    func_L01_004C7D98(moby + 0x10, &gravity_up);
    func_003C2F58(moby, 0, &muzzle);
    if (vars->w64 == 0) {
        params = D_L01_001DCED8_0032F1B8;
        if (D_L01_001DAFF0 != 0) {
            vars->w64 = func_L01_004501E8(&muzzle, moby + 0xC0, 6.2831855f, 6.2831855f, 35.0f, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 0, &params, 1, -1, 0);
        } else {
            vars->w64 = func_L01_004501E8(&muzzle, moby + 0xC0, 6.2831855f, 6.2831855f, D_L01_001DCEC4, &aim_hit, 0, 0, 0, 0.0f, 0.0f, 0, &params, 1, -1, 0);
        }
        if (vars->w64 != 0) {
            moby[0x20] = 4;
            vars->w5C = 0;
        }
    }
    if (vars->h4C != 0 || vars->w64 != 0) {
        if (vars->w64 == 0) {
            *(vu0_q *)&axis = 0;
            axis.z = 1.0f;
            basis[0] = *(vu0_v4 *)&vars->q30;
            func_0038CE90(&basis[1], &basis[0], &axis);
            func_0038CF68(&basis[1], &basis[1], 1.0f);
            func_0038CE90(&basis[2], &basis[1], &basis[0]);
            basis[3].x = 0.0f;
            basis[3].y = 0.0f;
            basis[3].z = 0.0f;
            basis[3].w = 1.0f;
            func_003C48A8(&basis[0], &angles);
            pitch = func_L01_00443A18(0.7853982f, 1.5707964f);
            yaw = func_0038DAB8(angles.z, pitch);
            pitch = func_003824E0(-0.1f, 0.45f);
            func_00382760(&vars->v20, 1.0f, yaw, pitch);
        }
        vars->h4C = 0;
        vars->w54 = 0;
        vars->q10 = vars->q30;
    }
}
/* localdecomp:end func_L01_0032F1B8 */

/* localdecomp:start func_L01_0032F3E0 */
#include "vu0.h"

extern u8 *func_00382348(void *);
extern void func_L01_004C7D98_0032F3E0(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_0040EE50_0032F3E0(void *, void *);
extern void func_0038D000(void *, void *, void *);

/* Aims the upgraded turret at its target: stores the direction from joint point 0 to the target,
   in the turret's own frame, as the direction to turn to. Drops back to state 3 when the target
   is gone or no longer targetable. */
void func_L01_0032F3E0(u8 *moby) {
    vu0_v4 aim_point, gravity_up, muzzle, offset;
    vu0_v4 inverse[3];
    u8 *vars;
    u8 *damage_record;
    u8 *target;

    vars = *(u8 **)(moby + 0x68);
    damage_record = func_00382348(*(void **)(vars + 0x64));
    func_L01_004C7D98_0032F3E0(moby + 0x10, &gravity_up);
    *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(vars + 0x64) + 0x10);
    if (damage_record != 0) {
        func_0038CE20(&offset, *(u8 **)(vars + 0x64) + 0xE0, *(f32 *)(damage_record + 0x10));
        vec_add_ab(&aim_point, &aim_point, &offset);
    }
    target = *(u8 **)(vars + 0x64);
    if (target == 0 || target[0x20] == 0xFE || target[0x20] == 0xFD || !(*(u16 *)(target + 0x34) & 0x1000)) {
        moby[0x20] = 3;
        *(u8 **)(vars + 0x64) = 0;
    } else {
        func_003C2F58(moby, 0, &muzzle);
        vec_sub_ab(&offset, &aim_point, &muzzle);
        func_L01_0040EE50_0032F3E0(inverse, moby + 0xC0);
        func_0038D000(vars + 0x20, &offset, inverse);
    }
}
/* localdecomp:end func_L01_0032F3E0 */

/* localdecomp:start func_L01_0032F4E0 */
#include "vu0.h"

extern s32 D_L01_001DFB40_0032F4E0;
extern s32 D_L01_001DCEC8_0032F4E0;
__asm__(".extern D_L01_001DCEC8_0032F4E0, 4");
extern u8 D_001425C0[];
extern u8 D_L01_002C5600_0032F4E0[];
extern void func_003C2F58(void *, s32, void *);
extern void func_L01_004C7D98_0032F4E0(void *, void *);
extern u8 *func_00382348(void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_0038CF68(void *, void *, f32);
extern s32 func_L01_004AAC98_0032F4E0(s32, s32, void *, s32);
extern u8 *func_L01_00344A88_0032F4E0(void *, void *, u8, u8, u8, u8, u16, f32, f32, f32, f32, void *, s32, s32);

/* Fires one missile once the fire delay has run out and the turn is nearly done, alternating
   between joint points 1 and 2. The turret is destroyed after its last missile. */
void func_L01_0032F4E0(u8 *moby) {
    vu0_v4 gravity_up, aim_point, missile_velocity, muzzle, offset;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 *damage_record;
    u8 *missile;
    u8 *row;

    if (D_L01_001DFB40_0032F4E0 & 1) {
        func_003C2F58(moby, 1, &muzzle);
    } else {
        func_003C2F58(moby, 2, &muzzle);
    }
    func_L01_004C7D98_0032F4E0(moby + 0x10, &gravity_up);
    if (*(f32 *)(vars + 0x5C) == 0.0f && *(s32 *)(vars + 0x50) != 0 && *(void **)(vars + 0x64) != 0) {
        damage_record = func_00382348(*(void **)(vars + 0x64));
        *(vu0_q *)&aim_point = *(vu0_q *)(*(u8 **)(vars + 0x64) + 0x10);
        if (damage_record != 0) {
            func_0038CE20(&offset, *(u8 **)(vars + 0x64) + 0xE0, *(f32 *)(damage_record + 0x10));
            vec_add_ab(&aim_point, &aim_point, &offset);
        }
        vec_sub_ab(&missile_velocity, &aim_point, &muzzle);
        row = D_L01_002C5600_0032F4E0 + D_001425C0[0x15] * 0xF0;
        func_0038CF68(&missile_velocity, &missile_velocity, *(f32 *)(row + 0x4C) * 0.020000001f);
        func_L01_004AAC98_0032F4E0(0, 0, moby, 0x1367);
        missile = func_L01_00344A88_0032F4E0(&muzzle, &missile_velocity, 0x50, 0xC8, 1, 0, 0x10E, 2.0f, 15.0f, 0.5f,
                              *(f32 *)(D_L01_002C5600_0032F4E0 + D_001425C0[0x15] * 0xF0 + 0x6C), *(void **)(vars + 0x64), 0, 0);
        if (missile != 0) {
            *(s32 *)(missile + 0xB8) = *(s32 *)(vars + 0x68);
        }
        *(s32 *)(vars + 0x40) = (D_L01_001DCEC8_0032F4E0 * 5 + 2) / 6;
        *(s32 *)(vars + 0x44) = 5;
        if (--*(s32 *)(vars + 0x60) <= 0) {
            moby[0x20] = 8;
        }
        *(f32 *)(vars + 0x5C) = 0.41666669f;
    }
}
/* localdecomp:end func_L01_0032F4E0 */
