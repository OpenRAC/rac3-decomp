#include "common.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
} G391938A;
typedef struct {
    u8 pad0[336];
    s16 unk150;
    s16 unk152;
} G391938B;
typedef struct {
    u8 pad0[36];
    s32 unk24;
} V391938;
typedef struct {
    u8 pad0[104];
    V391938 *pVars;
} M391938;
typedef int s128 __attribute__((mode(TI)));
typedef union {
    s128 q;
    f32 f[4];
} V_003919E0;
typedef struct { u8 pad0[48]; s32 id; u8 pad1[28]; } Ent_00312A80;
typedef struct {
    u8 pad0[52];
    f32 angle;
    u8 pad38[72 - 56];
    f32 size;
    u8 pad4C[96 - 76];
    s32 alpha;
    u8 pad64[104 - 100];
    s32 color;
    u8 pad6C[112 - 108];
    s32 blend;
    u8 pad74[124 - 116];
    s32 owner;
} S_393258;

/* localdecomp:start func_L01_00391F98 */
extern G391938B D_001CFEC0;
extern void func_0038AF30(s32, s32, s32, s32, s32);
extern f32 func_L01_004451A8(f32);
extern void func_L01_00391EC8(void *);
/* Draw callback of the held-weapon effect: during its first 12 frames or so lays a fading white
   quad over the screen, then draws the glows. */
void func_L01_00391F98(u8 *moby) {
    s32 frames_left = *(s32 *)(*(u8 **)(moby + 0x68) + 4);

    if (frames_left >= 0x58) {
        f32 ease = func_L01_004451A8((f32)(frames_left - 0x57) / 12.0f);
        s32 colour = ease * 128.0f;

        colour = (colour << 24) | 0xFFFFFF;
        ((void (*)(s32, s32, s32, s32, unsigned long))func_0038AF30)(0, D_001CFEC0.unk152, 0, D_001CFEC0.unk150, colour);
    }
    func_L01_00391EC8(moby);
}
/* localdecomp:end func_L01_00391F98 */

/* localdecomp:start func_L01_00392040 */
/* Fills a quad draw packet with a unit square standing in the y-z plane, its texture coordinates
   and the default render settings. */
void func_L01_00392040(u8 *packet)
{
    *(unsigned long *)(packet + 128) = 0xFF9000000260;
    *(unsigned long *)(packet + 112) = 0;
    *(f32 *)(packet + 80) = 0.0f;
    *(f32 *)(packet + 84) = 0.0f;
    *(f32 *)(packet + 88) = 1.0f;
    *(f32 *)(packet + 92) = 0.0f;
    *(f32 *)(packet + 96) = 0.0f;
    *(f32 *)(packet + 100) = 1.0f;
    *(f32 *)(packet + 104) = 1.0f;
    *(f32 *)(packet + 108) = 1.0f;
    *(f32 *)(packet + 8) = -1.0f;
    *(f32 *)(packet + 24) = 1.0f;
    *(f32 *)(packet + 40) = -1.0f;
    *(f32 *)(packet + 56) = 1.0f;
    *(f32 *)(packet + 4) = -1.0f;
    *(f32 *)(packet + 36) = 1.0f;
    *(f32 *)(packet + 52) = 1.0f;
    *(f32 *)(packet + 0) = 0.0f;
    *(f32 *)(packet + 16) = 0.0f;
    *(f32 *)(packet + 32) = 0.0f;
    *(f32 *)(packet + 48) = 0.0f;
    *(f32 *)(packet + 12) = 1.0f;
    *(f32 *)(packet + 28) = 1.0f;
    *(f32 *)(packet + 20) = -1.0f;
    *(f32 *)(packet + 44) = 1.0f;
    *(f32 *)(packet + 60) = 1.0f;
}
/* localdecomp:end func_L01_00392040 */

/* localdecomp:start func_L01_003920C8 */
extern void func_0038CE20(f32 *, f32 *, f32);
/* Scales the four vectors of a quad (16 floats) by s. */
void func_L01_003920C8(f32 *corners, f32 scale) {
    func_0038CE20(corners, corners, scale);
    func_0038CE20(corners + 4, corners + 4, scale);
    func_0038CE20(corners + 8, corners + 8, scale);
    func_0038CE20(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_003920C8 */

/* localdecomp:start func_L01_00392130 */
#include "vu0.h"
typedef struct { u8 pad[0x140]; f32 x_140, y_144, z_148, w_14C; } Camera_00392130;

extern Camera_00392130 D_L01_001E2880_00392130;
extern void func_L01_00392040_00392130(u8 *pkt);
extern unsigned long func_00389598(s32);
extern float func_0038D160(float a, float b);
extern f32 func_0038CF38(void *, void *);
extern void func_0038D328(float *matrix, float *quat);
extern void func_0038CF68(void *dst, void *src, f32 scale);
extern void func_003D2DA0(void *pkt, f32 *matrix, s32 mode);
extern void func_L01_003920C8(f32 *m, f32 s);

/* Draws a textured quad at pos turned to face the camera: color rgb with the given alpha, effect
   texture and blend mode, scaled by size, rolled by angle and pulled toward the camera by
   camera_pull. */
void func_L01_00392130(char *pos, int colour, int alpha, s32 texture, int blend,
                       float size, float angle, float camera_pull)
{
    char packet[144];
    float matrix[16];
    float angles[4];
    float toward_camera[4];
    long tex0;
    func_L01_00392040_00392130((u8 *)packet);
    tex0 = func_00389598(texture);
    *(long *)(packet + 136) = ((long)blend << 2) | 0x8000000040L;
    *(long *)(packet + 128) = 0xFF9000000260L;
    *(int *)(packet + 76) = colour + (alpha << 24);
    *(int *)(packet + 72) = colour + (alpha << 24);
    *(int *)(packet + 68) = colour + (alpha << 24);
    *(int *)(packet + 64) = colour + (alpha << 24);
    *(long *)(packet + 112) = 0L;
    *(long *)(packet + 120) = tex0;
    angles[3] = 0.0f;
    angles[2] = func_0038D160(D_L01_001E2880_00392130.x_140 - *(float *)(pos + 0),
                           D_L01_001E2880_00392130.y_144 - *(float *)(pos + 4));
    angles[1] = -func_0038D160(func_0038CF38(pos, &D_L01_001E2880_00392130.x_140),
                             D_L01_001E2880_00392130.z_148 - *(float *)(pos + 8));
    angles[0] = angle;
    func_0038D328(matrix, angles);
    vec_sub_ba(toward_camera, &D_L01_001E2880_00392130.x_140, pos);
    func_0038CF68(toward_camera, toward_camera, camera_pull);
    matrix[12] = *(float *)(pos + 0) + toward_camera[0];
    matrix[13] = *(float *)(pos + 4) + toward_camera[1];
    matrix[14] = *(float *)(pos + 8) + toward_camera[2];
    matrix[15] = 1.0f;
    func_L01_003920C8((f32 *)packet, size);
    func_003D2DA0(packet, matrix, 0);
}
/* localdecomp:end func_L01_00392130 */

/* localdecomp:start func_L01_003922E0 */
/* Rounds n up to a multiple of 16. */
s32 func_L01_003922E0(s32 value) {
    s32 alignment = 16;
    if (value % alignment != 0) {
        value = ((s32)((f32)value / (f32)alignment) + 1) * alignment;
    }
    return value;
}
/* localdecomp:end func_L01_003922E0 */

/* localdecomp:start func_L01_00392328 */
typedef struct {
    u8 p0[0x10];
    f32 radius;
    s32 timer;
    f32 grow_speed;
    s32 column_alpha;
    u8 p20[4];
    s32 flash_alpha;
    s32 slot;
} St_392328;

typedef struct {
    u8 p0[0x10];
    vu0_v4 pos;
    u8 b20;
    u8 p21[0x34 - 0x21];
    u16 h34;
    u8 p36[0x68 - 0x36];
    St_392328 *s;
    u8 p6C[0xAA - 0x6C];
    s16 hAA;
} Mb_392328;

typedef struct {
    u8 p0[0x30];
    s32 f30;
    u8 p34[4];
    s32 f38;
} G_392328;

typedef struct {
    u8 p0[0x7C];
    s32 f7C;
} Pt_392328;

typedef struct {
    vu0_v4 v;
    u8 p10[8];
    u8 b18;
    u8 b19;
    u16 h1A;
    u8 p1C[4];
    s32 f20;
} Info_392328;

typedef struct {
    u8 p0[0x25C0];
    Mb_392328 *f25C0;
} H_392328;

typedef struct {
    u8 p0[0x20];
    f32 f20;
    u8 p24[4];
    s32 f28;
    s32 f2C;
} T_392328;

extern void func_L01_004CAB30(void *, void *);
extern s32 func_L01_004572B0(void *, s32, void *);
extern char *func_L01_00457480(s32, s32);
extern void func_003C5180(void *, void *, s32);
extern void func_L01_0044BB30(void *, void *, f32, f32, s32);
extern void func_L01_00392A90_00392328(void *, void *);
extern s32 func_003D4D00(void *, s32, void *, void *, f32);
extern s32 func_0038CAD0(void *);
extern void *func_00382348(void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_L01_00446760(void *, void *, s32, f32, void *);
extern void func_L01_0031B090(void *, s32, s32);
typedef struct { u8 pad[0x6C]; f32 damage; u8 pad70[0x80]; } Gun_392328;
extern Gun_392328 D_L01_002C5600_00392328[];
extern u8 D_001425C0_00392328[];
extern void func_L01_00446978(void *, void *);
extern void func_L01_00404A10_00392328(void *, void *);
extern void func_L01_00393DA8(s32);
extern s32 func_L01_00457458(s32, s32);
extern void func_L01_00392A80(void);
extern void func_003C2880(u8 *);
extern s32 func_L01_00459590(V_003919E0 *, s32, f32);
extern void func_L01_00392E28(u8 *);
extern void func_L01_00393C80(u8 *, s32, V_003919E0 *, V_003919E0 *, f32);

extern u8 *D_L01_001E2018_00392328_b;
extern G_392328 *D_L01_001E2018_00392328;
extern Pt_392328 *D_L01_001E201C_00392328;
extern s32 *D_L01_001E2020_00392328;
__asm__(".extern D_L01_001E2018_00392328_b, 4");
__asm__(".extern D_L01_001E2018_00392328, 16");
__asm__(".extern D_L01_001E201C_00392328, 16");
__asm__(".extern D_L01_001E2020_00392328, 16");
extern T_392328 D_L01_001E2A40_00392328;
extern Mb_392328 *D_L01_001EEA80_00392328[];
extern u8 D_001A4BE0[];
extern f32 D_L01_001DDFFC_00392328;
extern f32 D_L01_001DDFF8_00392328;
__asm__(".extern D_L01_001DDFFC_00392328, 4");
__asm__(".extern D_L01_001DDFF8_00392328, 4");

/* Update of the Dread blast. It takes a shared particle buffer, then grows while damaging what
   is inside its expanding radius, fades for 33 frames, and waits for its flame particles to
   finish before deleting itself. */
void func_L01_00392328(Mb_392328 *self) {
    St_392328 *vars;
    u8 *point;
    u8 *position;
    u8 *hit_ptr;
    vu0_v4 burst_position;
    vu0_v4 up;
    vu0_v4 view_sphere;
    vu0_v4 push;
    Info_392328 hit;
    s32 out;
    s32 *timer;
    s32 hit_count;
    s32 remaining;
    u16 t;
    s32 i;
    char *slot_data;
    Mb_392328 **hit_list;
    Pt_392328 *flames;

    vars = self->s;
    if (self->b20 != 0) {
        if (func_L01_00457458(self->hAA, vars->slot) == 0) {
            func_L01_00392A80();
            func_003C2880(self);
            return;
        }
    }
    point = (u8 *)self + 0x10;
    func_L01_004CAB30(point, point);
    position = point;
    switch (self->b20) {
    case 0:
        self->b20 = 1;
        vars->radius = 0.0f;
        vars->timer = 0x11;
        vars->grow_speed = 0.8000001f;
        vars->column_alpha = 0x7F;
        vars->flash_alpha = 0x6F;
        vars->slot = func_L01_004572B0(self, 0, &out);
        slot_data = func_L01_00457480(self->hAA, vars->slot);
        D_L01_001E2018_00392328_b = (u8 *)slot_data;
        D_L01_001E201C_00392328 = (Pt_392328 *)func_L01_003922E0((s32)(slot_data + 0x50));
        D_L01_001E2020_00392328 = (s32 *)func_L01_003922E0((s32)D_L01_001E201C_00392328 + 0x9600);
        point = (u8 *)&view_sphere;
        for (i = 0; i < 0x90; i++) {
            D_L01_001E2020_00392328[i] = 0;
        }
        flames = D_L01_001E201C_00392328;
        for (i = 299; i >= 0; i--) {
            flames[i].f7C = 0;
        }
        D_L01_001E2018_00392328->f30 = 0;
        burst_position = self->pos;
        func_003C5180(position, &up, 1);
        vec_add_ba(&burst_position, &self->pos, &up);
        func_L01_0044BB30(self, &burst_position, 2.0f, 20.0f, -1);
        func_L01_00393C80(self, 0x11, position, vars, 0.20000002f);
        func_L01_00392A90_00392328(self, position);
        view_sphere = burst_position;
        view_sphere.w = 2.0f;
        if (func_L01_00459590((V_003919E0 *)point, 0, 100.0f) != -1) {
            D_L01_001E2A40_00392328.f20 = 0.45f;
            D_L01_001E2A40_00392328.f28 = 0x21;
            D_L01_001E2A40_00392328.f2C = 0;
        }
        /* fall through */
    case 1:
        vars->flash_alpha -= 5;
        if (vars->flash_alpha < 0) {
            vars->flash_alpha = 0;
        }
        timer = &vars->timer;
        vars->radius = vars->radius + vars->grow_speed;
        hit_count = func_003D4D00(position, 0, self, 0, (1.0f - (f32)vars->timer / 17.0f) * 8.0f + 0.001f);
        if (hit_count > 0) {
            hit_list = D_L01_001EEA80_00392328;
            remaining = hit_count;
            do {
                if ((func_00382348(*hit_list) != 0 || ((*hit_list)->h34 & 0x4000) != 0)
                    && *hit_list != ((H_392328 *)D_001A4BE0)->f25C0
                    && (*hit_list)->hAA != 0xA5A) {
                    vec_sub_ab(&push, &(*hit_list)->pos, &self->pos);
                    func_0038CF68(&push, &push, 1.0f);
                    hit_ptr = (u8 *)&hit;
                    func_0038CF68(hit_ptr, hit_ptr, 2.0f);
                    func_L01_00446760(hit_ptr, self, 0x01030000, ((Gun_392328 *)((s32)D_L01_002C5600_00392328 + D_001425C0_00392328[0x57] * 240))->damage, &push);
                    hit.v = push;
                    hit.f20 = 1;
                    t = 3;
                    hit.b19 = t;
                    hit.v.w = 5627.925f;
                    hit.b18 = 5;
                    t = (*hit_list)->hAA;
                    hit.h1A = t;
                    func_L01_00446978(*hit_list, hit_ptr);
                    func_L01_0031B090(*hit_list, 0x57, *(s32 *)((u8 *)self + 0xB8));
                }
                hit_list++;
                remaining--;
            } while (remaining != 0);
        }
        if (func_0038CAD0(timer) != 0) {
            self->b20 = 2;
            vars->timer = 0x21;
        }
        break;
    case 2:
        vars->radius = vars->radius + vars->grow_speed;
        {
            s32 cur = vars->timer;
            f32 ratio = (f32)cur / 40.0f;
            if (cur == 0x14) {
                func_L01_00392A90_00392328(self, point);
            }
            if (func_0038CAD0(&vars->timer) != 0) {
                if (vars->column_alpha != 0) {
                    vars->column_alpha = vars->column_alpha - 1;
                } else {
                    vars->column_alpha = 0;
                    self->b20 = 6;
                }
            } else {
                vars->column_alpha = (s32)(ratio * 127.0f);
            }
        }
        break;
    case 6:
        vars->grow_speed = vars->grow_speed - 0.020000001f;
        if (vars->grow_speed < 0.10000001f) {
            vars->grow_speed = 0.10000001f;
        }
        vars->radius = vars->radius + vars->grow_speed;
        if (D_L01_001E2018_00392328->f38 == 0) {
            func_L01_00392A80();
            func_003C2880(self);
            return;
        }
        break;
    }
    D_L01_001DDFFC_00392328 = D_L01_001DDFFC_00392328 - 0.04f;
    if (D_L01_001DDFF8_00392328 < -8.0f) {
        D_L01_001DDFF8_00392328 = D_L01_001DDFF8_00392328 + 8.0f;
    }
    if (D_L01_001DDFFC_00392328 < -8.0f) {
        D_L01_001DDFFC_00392328 = D_L01_001DDFFC_00392328 + 8.0f;
    }
    func_L01_00393DA8((s32)self);
    func_L01_00404A10_00392328((void *)func_L01_00392E28, self);
}
/* localdecomp:end func_L01_00392328 */

/* localdecomp:start func_L01_00392908 */
typedef int u128_392908 __attribute__((mode(TI)));
typedef struct {
    u128_392908 origin;        /* 0x00 */
} DreadVars_392908;
typedef struct {
    u8 pad_0[0x10];
    u128_392908 position;      /* 0x10 */
    s8 state;                  /* 0x20 */
    u8 pad_21[0x30 - 0x21];
    u8 update_dist;            /* 0x30-0x32: names from Horizon Private Server's libuya */
    u8 drawn;
    u16 draw_dist;
    u16 mode_flags;            /* 0x34: 0x100 draw the matrix at +0xC0 as set */
    u8 pad_36[0x68 - 0x36];
    DreadVars_392908 *vars;    /* 0x68 */
    u8 pad_6C[0xC0 - 0x6C];
    u128_392908 matrix[3];     /* 0xC0 */
    u128_392908 rotation;      /* 0xF0 */
} Moby_392908;

/* The Dread blast now out; a new one removes it */
__asm__(".extern D_L01_001DE000, 4");
extern s32 D_L01_001DE000;
extern u8 *D_001A71A0[];
extern void *func_003C24B0(s32 class_id, s32 flags);
extern void func_0038D308(u8 *, u8 *);
extern void func_003C5180(void *position, void *normal, s32 flags);
extern void func_0038CF68(void *out, void *in, f32 length);
extern void func_0038CE90(f32 *, f32 *, f32 *);
extern f32 func_0038CE68(f32 *, f32 *);
extern f32 func_0038D0B0(f32 angle);
extern void func_0038CE20(f32 *, f32 *, f32);
extern f32 func_0038D098(f32);
extern void func_0038D810(void *quat, void *matrix);
extern void func_0038D5F0(void *a0, void *a1, void *a2);
extern void func_003C2880(u8 *);

/* dread_blast_spawn: spawns the Dread blast (class 0x188F), the Agents of Dread's end at V5,
   turned so its up lies along the ground's normal under it */
Moby_392908 *func_L01_00392908(u128_392908 *position, u128_392908 *origin) {
    f32 turn[4];
    f32 axis[4];
    f32 normal[4];
    u128_392908 rot[3];
    f32 half;
    Moby_392908 *blast = func_003C24B0(0x188F, 0x80);
    DreadVars_392908 *vars = blast->vars;

    if (blast != 0) {
        u128_392908 *centre = &blast->position;

        blast->mode_flags |= 0x100;
        blast->state = 0;
        blast->draw_dist = 0xFF;
        blast->update_dist = 0xFF;
        blast->position = *position;
        vars->origin = *origin;
        func_0038D308((u8 *)blast->matrix, D_001A71A0[0] + 0xF0);
        func_003C5180(centre, normal, 1);
        func_0038CF68(normal, normal, 1.0f);
        /* turn its z row toward the ground's normal: a quaternion about their cross product,
           from half their dot product through the two VU0 trig helpers */
        func_0038CE90(axis, (f32 *)&blast->matrix[2], normal);
        half = func_0038CE68((f32 *)&blast->matrix[2], normal) * 0.5f;
        func_0038CE20(turn, axis, func_0038D0B0(half));
        turn[3] = func_0038D098(half);
        func_0038D810(turn, rot);
        func_0038D5F0(blast->matrix, rot, blast->matrix);
        if (D_L01_001DE000 != 0) {
            func_003C2880((u8 *)D_L01_001DE000);
        }
        D_L01_001DE000 = (s32)blast;
    }
    return blast;
}
/* localdecomp:end func_L01_00392908 */

/* localdecomp:start func_L01_00392A78 */
extern s32 D_L01_001DE000;

/* Forgets the active Dread blast. */
void func_L01_00392A78(void) { D_L01_001DE000 = 0; }
/* localdecomp:end func_L01_00392A78 */

/* localdecomp:start func_L01_00392A80 */
extern u8 *D_L01_001E2018;

/* Forgets the active Dread blast and its particle buffer. */
void func_L01_00392A80(void) {
    D_L01_001E2018 = 0;
    D_L01_001DE000 = 0;
}
/* localdecomp:end func_L01_00392A80 */

/* localdecomp:start func_L01_00392A90 */
#include "vu0.h"
extern vu0_v4 D_L01_001E2A40;
/* Throws one large piece of debris from position toward the camera and seven small ones in
   random upward directions, turned by the blast's matrix. */
void func_L01_00392A90(u8 *blast, vu0_v4 *position) {
    extern f32 func_0038CEA8_00392A90(void *);
    extern f32 func_003824E0(f32, f32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_0040E6B8(void *, void *, f32);
    extern s32 func_00382498(s32, s32);
    extern void func_L01_003298C8(void *, void *, s32, s32, s32, u32, s32, s32, s32, s32, f32, f32);
    extern f32 func_00382538(void);
    extern void func_00382760(void *, f32, f32, f32);
    extern s32 func_0013D3E0(void);
    extern void func_0038D000(void *, void *, void *);
    vu0_v4 to_camera, velocity, random;
    f32 distance;
    s32 i;
    s32 kind;
    f32 pitch, yaw;
    vu0_v4 *d = &to_camera;
    vec_sub_ab(&to_camera, &D_L01_001E2A40, position);
    distance = func_0038CEA8_00392A90(d);
    *(vu0_q *)&random = 0;
    random.x = func_003824E0(-1.0f, 1.0f);
    random.y = func_003824E0(-1.0f, 1.0f);
    random.z = func_003824E0(-1.0f, 1.0f);
    to_camera.z += distance * 0.5f;
    velocity = random;
    func_0038CF68(&velocity, &velocity, distance / 5.0f * 0.020000001415610313f);
    func_0038CF68(d, d, distance * 2.0f * 0.020000001415610313f);
    vec_add_ab(&velocity, &velocity, &to_camera);
    func_L01_0040E6B8(&velocity, &velocity, 0.20000001788139343f);
    func_L01_003298C8(position, &velocity, func_00382498(50,75), 3, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    for (i = 6; i >= 0; --i) {
        pitch = func_003824E0(0.2617993950843811f, 1.3089969158172607f);
        yaw = func_00382538();
        func_00382760(&random, func_003824E0(8.0f, 12.0f) * 0.020000001415610313f, yaw, pitch);
        random.z += 0.06000000238418579f;
        if (func_0013D3E0() % 3 == 0) {
            kind = 1;
        } else {
            kind = 0;
        }
        func_0038D000(&random, &random, blast + 0xC0);
        func_L01_003298C8(position, &random, func_00382498(50,75), kind, 0, 0x80808080, 0, 1, 50, 120, 1.6f, 14.6f);
    }
}
/* localdecomp:end func_L01_00392A90 */

/* localdecomp:start func_L01_00392D80 */




extern G391938A D_001A1ED0;
extern G391938B D_001CFEC0;
extern void func_003A9440(s32, unsigned long);
extern void func_0038AF30(s32, s32, s32, s32, s32);

/* Covers the screen in white at the blast's flash opacity, with depth writes turned off while it
   draws. */
void func_L01_00392D80(M391938 *moby) {
    V391938 *vars = moby->pVars;

    if (vars->unk24 != 0) {
        func_003A9440(78, (long)((D_001A1ED0.unk8 >> 13) | 0x1000000) | 0x100000000);
        func_0038AF30(0, D_001CFEC0.unk152, 0, D_001CFEC0.unk150, (vars->unk24 << 24) | 0xFFFFFF);
        func_003A9440(78, 0x1000000 | (D_001A1ED0.unk8 >> 13));
    }
}
/* localdecomp:end func_L01_00392D80 */

/* localdecomp:start func_L01_00392E28 */
extern void func_L01_00393E90(s32 id);
extern void func_L01_00392D80(M391938 *m);


extern s32 func_L01_00457458(s32, s32);
extern void func_L01_00392A80(void);
extern void func_003C2880(u8 *);
extern s32 func_L01_00459590(V_003919E0 *, s32, f32);
extern void func_L01_00392F08(u8 *);
extern void func_L01_00393150(u8 *);
extern void func_L01_00393390(u8 *);
extern void func_L01_003937E8(u8 *);

/* Draw callback of the Dread blast: deletes it if its shared slot was taken away; otherwise,
   when it is in view, draws its flash and two rings (until state 6), column, ball and flames. */
void func_L01_00392E28(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 104);
    V_003919E0 sphere;
    if (moby == 0) {
        return;
    }
    if (moby[32] == 254) {
        return;
    }
    if (moby[32] == 253) {
        return;
    }
    if (vars == 0) {
        return;
    }
    if (func_L01_00457458(*(s16 *)(moby + 170), *(s32 *)(vars + 40)) == 0) {
        func_L01_00392A80();
        func_003C2880(moby);
        return;
    }
    sphere.q = *(s128 *)(moby + 16);
    sphere.f[3] = 2.0f;
    if (func_L01_00459590(&sphere, 0, 100.0f) == -1) {
        return;
    }
    if (moby[32] != 6) {
        func_L01_00392F08(moby);
        func_L01_00393150(moby);
        ((void (*)(u8 *))func_L01_00392D80)(moby);
    }
    func_L01_00393390(moby);
    func_L01_003937E8(moby);
    ((void (*)(u8 *))func_L01_00393E90)(moby);
}
/* localdecomp:end func_L01_00392E28 */

/* localdecomp:start func_L01_00392F08 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_311DE8_00392F08;
extern unsigned long func_00389598(s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE20_00392F08(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, f32 *, s32);
extern s32 D_L01_001DE004_00392F08, D_L01_001DE008_00392F08, D_L01_001DE00C_00392F08, D_L01_001DE010_00392F08, D_L01_001DE014_00392F08, D_L01_001DE018_00392F08, D_L01_001DE01C_00392F08;
extern f32 D_L01_001DE020_00392F08;
__asm__(".extern D_L01_001DE004_00392F08, 4");
__asm__(".extern D_L01_001DE008_00392F08, 4");
__asm__(".extern D_L01_001DE00C_00392F08, 4");
__asm__(".extern D_L01_001DE010_00392F08, 4");
__asm__(".extern D_L01_001DE014_00392F08, 4");
__asm__(".extern D_L01_001DE018_00392F08, 4");
__asm__(".extern D_L01_001DE01C_00392F08, 4");
__asm__(".extern D_L01_001DE020_00392F08, 4");
extern s16 D_L01_002B7070_00392F08[][4][2];
extern vu0_v4 D_L01_002B6B70_00392F08[];
extern f32 D_L01_002B7470_00392F08[][2];

/* Draws the blast's large ring: 64 textured quads scaled to (2r, 2r, r/4) and turned by the
   moby's matrix, faded by the flash opacity. */
void func_L01_00392F08(u8 *moby) {
    S_311DE8_00392F08 packet;
    vu0_v4 scale_matrix[3];
    vu0_v4 up;
    u8 *vars;
    s32 colour;
    s32 i;
    s32 j;
    s32 vertex_index;
    s32 uv_index;

    vars = *(u8 **)(moby + 0x68);
    packet.x78 = func_00389598(D_L01_001DE018_00392F08);
    packet.x88 = (long)D_L01_001DE004_00392F08 | ((long)D_L01_001DE008_00392F08 << 2) | ((long)D_L01_001DE00C_00392F08 << 4) |
            ((long)D_L01_001DE010_00392F08 << 6) | ((long)D_L01_001DE014_00392F08 << 32);
    packet.x80 = 0xFF9000000260L;
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    packet.x70 = 0;
    scale_matrix[0].x = *(f32 *)(vars + 0x10) + *(f32 *)(vars + 0x10);
    scale_matrix[1].y = *(f32 *)(vars + 0x10) + *(f32 *)(vars + 0x10);
    scale_matrix[2].z = *(f32 *)(vars + 0x10) * 0.25f;
    colour = D_L01_001DE01C_00392F08 + (*(s32 *)(vars + 0x24) << 24);
    packet.c4C = colour;
    packet.c48 = colour;
    packet.c44 = colour;
    packet.c40 = colour;
    func_003C5180((moby + 0x10), &up, 1);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            vertex_index = D_L01_002B7070_00392F08[i][j][0];
            uv_index = D_L01_002B7070_00392F08[i][j][1];
            func_0038CE20_00392F08(&packet.m[j], &D_L01_002B6B70_00392F08[vertex_index], D_L01_001DE020_00392F08);
            packet.uv[j][0] = D_L01_002B7470_00392F08[uv_index][0];
            packet.uv[j][1] = D_L01_002B7470_00392F08[uv_index][1];
            func_0038D000(&packet.m[j], &packet.m[j], scale_matrix);
            func_0038D000(&packet.m[j], &packet.m[j], (u8 *)moby + 0xC0);
            vec_add_ab(&packet.m[j], &packet.m[j], (moby + 0x10));
            /* This halves the up offset at every vertex, so it is only visible on the first few. */
            func_0038CF68(&up, &up, 0.5f);
            vec_add_ab(&packet.m[j], &packet.m[j], &up);
        }
        func_003D2DA0(&packet, 0, 0);
    }
}
/* localdecomp:end func_L01_00392F08 */

/* localdecomp:start func_L01_00393150 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c40, c44, c48, c4C;
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_312030_00393150;
extern unsigned long func_00389598(s32);
extern void func_003C5180(void *, void *, s32);
extern void func_0038CE20_00393150(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, f32 *, s32);
extern s32 D_L01_001DE004_00393150, D_L01_001DE008_00393150, D_L01_001DE00C_00393150, D_L01_001DE010_00393150, D_L01_001DE014_00393150, D_L01_001DE018_00393150, D_L01_001DE01C_00393150;
extern f32 D_L01_001DE020_00393150;
__asm__(".extern D_L01_001DE004_00393150, 4");
__asm__(".extern D_L01_001DE008_00393150, 4");
__asm__(".extern D_L01_001DE00C_00393150, 4");
__asm__(".extern D_L01_001DE010_00393150, 4");
__asm__(".extern D_L01_001DE014_00393150, 4");
__asm__(".extern D_L01_001DE018_00393150, 4");
__asm__(".extern D_L01_001DE01C_00393150, 4");
__asm__(".extern D_L01_001DE020_00393150, 4");
extern s16 D_L01_002B7070_00393150[][4][2];
extern vu0_v4 D_L01_002B6B70_00393150[];
extern f32 D_L01_002B7470_00393150[][2];

/* Draws the blast's second ring, like the large one but scaled to (r, r, r/8). */
void func_L01_00393150(u8 *moby) {
    S_312030_00393150 packet;
    vu0_v4 scale_matrix[3];
    vu0_v4 up;
    u8 *vars;
    s32 colour;
    s32 i;
    s32 j;
    s32 vertex_index;
    s32 uv_index;

    vars = *(u8 **)(moby + 0x68);
    packet.x78 = func_00389598(D_L01_001DE018_00393150);
    packet.x88 = (long)D_L01_001DE004_00393150 | ((long)D_L01_001DE008_00393150 << 2) | ((long)D_L01_001DE00C_00393150 << 4) |
            ((long)D_L01_001DE010_00393150 << 6) | ((long)D_L01_001DE014_00393150 << 32);
    packet.x80 = 0xFF9000000260L;
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    packet.x70 = 0;
    scale_matrix[0].x = *(f32 *)(vars + 0x10);
    scale_matrix[1].y = *(f32 *)(vars + 0x10);
    scale_matrix[2].z = *(f32 *)(vars + 0x10) * 0.125f;
    colour = D_L01_001DE01C_00393150 + (*(s32 *)(vars + 0x24) << 24);
    packet.c4C = colour;
    packet.c48 = colour;
    packet.c44 = colour;
    packet.c40 = colour;
    func_003C5180((moby + 0x10), &up, 1);
    for (i = 0; i < 64; i++) {
        for (j = 0; j < 4; j++) {
            vertex_index = D_L01_002B7070_00393150[i][j][0];
            uv_index = D_L01_002B7070_00393150[i][j][1];
            func_0038CE20_00393150(&packet.m[j], &D_L01_002B6B70_00393150[vertex_index], D_L01_001DE020_00393150);
            packet.uv[j][0] = D_L01_002B7470_00393150[uv_index][0];
            packet.uv[j][1] = D_L01_002B7470_00393150[uv_index][1];
            func_0038D000(&packet.m[j], &packet.m[j], scale_matrix);
            func_0038D000(&packet.m[j], &packet.m[j], (u8 *)moby + 0xC0);
            vec_add_ab(&packet.m[j], &packet.m[j], (moby + 0x10));
            func_0038CF68(&up, &up, 0.5f);
            vec_add_ab(&packet.m[j], &packet.m[j], &up);
        }
        func_003D2DA0(&packet, 0, 0);
    }
}
/* localdecomp:end func_L01_00393150 */

/* localdecomp:start func_L01_00393390 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_312270_00393390;
extern unsigned long func_00389598(s32);
extern void func_0038CE20_00393390(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, f32 *, s32);
extern f32 func_0038D098(f32);
extern void func_0038CE90_00393390(void *, void *, void *);
extern f32 func_0038CE68_00393390(void *, void *);
extern s32 D_L01_001DE024_00393390, D_L01_001DE028_00393390, D_L01_001DE02C_00393390, D_L01_001DE030_00393390, D_L01_001DE034_00393390, D_L01_001DE038_00393390, D_L01_001DE03C_00393390;
extern f32 D_L01_001DE040_00393390, D_L01_001DDFF8_00393390, D_L01_001DDFFC_00393390;
__asm__(".extern D_L01_001DE024_00393390, 4");
__asm__(".extern D_L01_001DE028_00393390, 4");
__asm__(".extern D_L01_001DE02C_00393390, 4");
__asm__(".extern D_L01_001DE030_00393390, 4");
__asm__(".extern D_L01_001DE034_00393390, 4");
__asm__(".extern D_L01_001DE038_00393390, 4");
__asm__(".extern D_L01_001DE03C_00393390, 4");
__asm__(".extern D_L01_001DE040_00393390, 4");
__asm__(".extern D_L01_001DDFF8_00393390, 4");
__asm__(".extern D_L01_001DDFFC_00393390, 4");
extern s16 D_L01_002B8400_00393390[][4][2];
extern vu0_v4 D_L01_002B7720_00393390[];
extern f32 D_L01_002B9180_00393390[][2];
extern vu0_v4 D_L01_001E2A40_00393390;

/* Draws the blast's column: 215 quads with scrolling texture, flared by a sine of their height,
   turned by the moby's matrix; only quads facing the camera are drawn. */
void func_L01_00393390(u8 *moby) {
    S_312270_00393390 packet;
    vu0_v4 scale_matrix[3];
    vu0_v4 view_dir;
    vu0_v4 centre;
    vu0_v4 edge_a;
    vu0_v4 edge_b;
    vu0_v4 *vertex;
    u8 *vars;
    s32 colour;
    s32 i;
    s32 j;
    s32 vertex_index;
    s32 uv_index;

    vars = *(u8 **)(moby + 0x68);
    packet.x78 = func_00389598(D_L01_001DE038_00393390);
    packet.x88 = (long)D_L01_001DE024_00393390 | ((long)D_L01_001DE028_00393390 << 2) | ((long)D_L01_001DE02C_00393390 << 4) |
            ((long)D_L01_001DE030_00393390 << 6) | ((long)D_L01_001DE034_00393390 << 32);
    packet.x80 = 0xFF9000000260L;
    packet.x70 = 0;
    colour = D_L01_001DE03C_00393390 + (*(s32 *)(vars + 0x1C) << 24);
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    scale_matrix[0].x = 1.0f;
    packet.c[3] = colour;
    packet.c[2] = colour;
    packet.c[1] = colour;
    packet.c[0] = colour;
    scale_matrix[1].y = 1.0f;
    scale_matrix[2].z = *(f32 *)(vars + 0x10) * 0.865f;
    for (i = 0; i < 215; i++) {
        for (j = 0; j < 4; j++) {
            vertex_index = D_L01_002B8400_00393390[i][j][0];
            uv_index = D_L01_002B8400_00393390[i][j][1];
            vertex = &D_L01_002B7720_00393390[vertex_index];
            func_0038CE20_00393390(&packet.m[j], vertex, D_L01_001DE040_00393390);
            packet.uv[j][0] = D_L01_002B9180_00393390[uv_index][0] + D_L01_001DDFF8_00393390;
            packet.uv[j][1] = D_L01_002B9180_00393390[uv_index][1] + D_L01_001DDFFC_00393390;
            if (vertex->z == -0.001052f) {
                packet.c[j] = D_L01_001DE03C_00393390;
            } else {
                packet.c[j] = D_L01_001DE03C_00393390 | (*(s32 *)(vars + 0x1C) << 24);
            }
        }
        func_0038D000(&packet.m[0], &packet.m[0], scale_matrix);
        func_0038D000(&packet.m[1], &packet.m[1], scale_matrix);
        func_0038D000(&packet.m[2], &packet.m[2], scale_matrix);
        func_0038D000(&packet.m[3], &packet.m[3], scale_matrix);
        qzero(&centre);
        for (j = 0; j < 4; j++) {
            packet.uv[j][0] -= packet.m[j].z * 0.125f;
            packet.m[j].x *= func_0038D098(packet.m[j].z) + 2.0f;
            packet.m[j].y *= func_0038D098(packet.m[j].z) + 2.0f;
            func_0038D000(&packet.m[j], &packet.m[j], (u8 *)moby + 0xC0);
            packet.m[j].x += ((f32 *)(moby + 0x10))[0];
            packet.m[j].y += ((f32 *)(moby + 0x10))[1];
            packet.m[j].z += ((f32 *)(moby + 0x10))[2];
            vec_add_ba(&centre, &centre, &packet.m[j]);
        }
        func_0038CE20_00393390(&centre, &centre, 0.25f);
        vec_sub_ab(&view_dir, &centre, &D_L01_001E2A40_00393390);
        func_0038CF68(&view_dir, &view_dir, 1.0f);
        vec_sub_ab(&edge_a, &packet.m[2], &packet.m[0]);
        vec_sub_ab(&edge_b, &packet.m[2], &packet.m[1]);
        func_0038CE90_00393390(&centre, &edge_a, &edge_b);
        func_0038CF68(&centre, &centre, 1.0f);
        if (0.0f < func_0038CE68_00393390(&view_dir, &centre)) {
            func_003D2DA0(&packet, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_00393390 */

/* localdecomp:start func_L01_003937E8 */
#include "vu0.h"

typedef struct {
    vu0_v4 m[4];
    s32 c[4];
    f32 uv[4][2];
    long x70, x78, x80, x88;
} S_3126C8_003937E8;
extern unsigned long func_00389598(s32);
extern void func_0038CE20_003937E8(void *, void *, f32);
extern void func_0038D000(void *, void *, void *);
extern void func_0038CF68(void *, void *, f32);
extern void func_003D2DA0(void *, f32 *, s32);
extern f32 func_0038CED8(void *);
extern f32 func_L01_004451A8_003937E8(f32);
extern void func_0038CE90_003937E8(void *, void *, void *);
extern f32 func_0038CE68_003937E8(void *, void *);
extern u8 *func_L01_00393EF8_003937E8(s32, s32, f32, f32, void *);
extern s32 D_L01_001DE044_003937E8, D_L01_001DE048_003937E8, D_L01_001DE04C_003937E8, D_L01_001DE050_003937E8, D_L01_001DE054_003937E8, D_L01_001DE058_003937E8, D_L01_001DE05C_003937E8;
extern f32 D_L01_001DE060_003937E8, D_L01_001DDFFC_003937E8;
__asm__(".extern D_L01_001DE044_003937E8, 4");
__asm__(".extern D_L01_001DE048_003937E8, 4");
__asm__(".extern D_L01_001DE04C_003937E8, 4");
__asm__(".extern D_L01_001DE050_003937E8, 4");
__asm__(".extern D_L01_001DE054_003937E8, 4");
__asm__(".extern D_L01_001DE058_003937E8, 4");
__asm__(".extern D_L01_001DE05C_003937E8, 4");
__asm__(".extern D_L01_001DE060_003937E8, 4");
__asm__(".extern D_L01_001DDFFC_003937E8, 4");
extern s16 D_L01_002BA0E0_003937E8[][4][2];
extern vu0_v4 D_L01_002B9880_003937E8[];
extern f32 D_L01_002BA9E0_003937E8[][2];
extern vu0_v4 D_L01_001E2A40_003937E8;
extern s32 D_L01_001E2018_003937E8;
extern u8 **D_L01_001E2020_003937E8;

/* Draws the blast's ball: 143 quads with a ripple near the axis, drawing only those facing the
   camera, and keeps a flame particle at the center of each of those (not once the blast is in
   state 6). */
void func_L01_003937E8(u8 *moby) {
    S_3126C8_003937E8 packet;
    vu0_v4 scale_matrix[3];
    vu0_v4 view_dir;
    vu0_v4 centre;
    vu0_v4 quad_centre;
    vu0_v4 edge_a;
    vu0_v4 edge_b;
    u8 *vars;
    u8 *flame;
    f32 ripple;
    s32 colour;
    s32 i;
    s32 j;
    s32 vertex_index;
    s32 uv_index;

    vars = *(u8 **)(moby + 0x68);
    packet.x78 = func_00389598(D_L01_001DE058_003937E8);
    qzero(&scale_matrix[0]);
    qzero(&scale_matrix[1]);
    qzero(&scale_matrix[2]);
    packet.x80 = 0xFF9000000260L;
    packet.x88 = (long)D_L01_001DE044_003937E8 | ((long)D_L01_001DE048_003937E8 << 2) | ((long)D_L01_001DE04C_003937E8 << 4) |
            ((long)D_L01_001DE050_003937E8 << 6) | ((long)D_L01_001DE054_003937E8 << 32);
    packet.x70 = 0;
    scale_matrix[0].x = *(f32 *)(vars + 0x10) * 0.0625f + 1.0f;
    scale_matrix[1].y = *(f32 *)(vars + 0x10) * 0.0625f + 1.0f;
    scale_matrix[2].z = 1.0f;
    colour = D_L01_001DE05C_003937E8 + (*(s32 *)(vars + 0x1C) << 24);
    packet.c[3] = colour;
    packet.c[2] = colour;
    packet.c[1] = colour;
    packet.c[0] = colour;
    for (i = 0; i < 143; i++) {
        for (j = 0; j < 4; j++) {
            vertex_index = D_L01_002BA0E0_003937E8[i][j][0];
            uv_index = D_L01_002BA0E0_003937E8[i][j][1];
            func_0038CE20_003937E8(&packet.m[j], &D_L01_002B9880_003937E8[vertex_index], D_L01_001DE060_003937E8);
            packet.uv[j][0] = D_L01_002BA9E0_003937E8[uv_index][0];
            packet.uv[j][1] = D_L01_002BA9E0_003937E8[uv_index][1] - D_L01_001DDFFC_003937E8;
        }
        qzero(&centre);
        for (j = 0; j < 4; j++) {
            func_0038D000(&packet.m[j], &packet.m[j], scale_matrix);
            ripple = 1.5f - func_0038CED8(&packet.m[j]) / 1.5f;
            ripple = 0.0f < ripple ? ripple : 0.0f;
            packet.m[j].z += func_L01_004451A8_003937E8(ripple / 1.5f) * 1.5f * *(f32 *)(vars + 0x10) * 0.00825f;
            packet.m[j].z += *(f32 *)(vars + 0x10) * 0.15f;
            func_0038D000(&packet.m[j], &packet.m[j], (u8 *)moby + 0xC0);
            packet.m[j].x += ((f32 *)(moby + 0x10))[0];
            packet.m[j].y += ((f32 *)(moby + 0x10))[1];
            packet.m[j].z += ((f32 *)(moby + 0x10))[2];
            vec_add_ba(&centre, &centre, &packet.m[j]);
        }
        func_0038CE20_003937E8(&centre, &centre, 0.25f);
        quad_centre = centre;
        vec_sub_ba(&view_dir, &centre, &D_L01_001E2A40_003937E8);
        func_0038CF68(&view_dir, &view_dir, 1.0f);
        vec_sub_ab(&edge_a, &packet.m[2], &packet.m[0]);
        vec_sub_ab(&edge_b, &packet.m[2], &packet.m[1]);
        func_0038CE90_003937E8(&centre, &edge_a, &edge_b);
        func_0038CF68(&centre, &centre, 1.0f);
        if (0.0f < func_0038CE68_003937E8(&view_dir, &centre)) {
            flame = D_L01_001E2020_003937E8[i];
            if (flame == 0) {
                if (moby[0x20] != 6) {
                    D_L01_001E2020_003937E8[i] = func_L01_00393EF8_003937E8(D_L01_001E2018_003937E8, 1, 0.0f, 0.0f, &quad_centre);
                }
            } else if (*(s32 *)(flame + 0x7C) == 0) {
                if (moby[0x20] != 6) {
                    D_L01_001E2020_003937E8[i] = func_L01_00393EF8_003937E8(D_L01_001E2018_003937E8, 1, 0.0f, 0.0f, &quad_centre);
                } else {
                    D_L01_001E2020_003937E8[i] = 0;
                }
            }
            if (D_L01_001E2020_003937E8[i] != 0) {
                *(vu0_v4 *)D_L01_001E2020_003937E8[i] = quad_centre;
            }
            func_003D2DA0(&packet, 0, 0);
        }
    }
}
/* localdecomp:end func_L01_003937E8 */

/* localdecomp:start func_L01_00393C80 */
#include "vu0.h"
extern u8 *D_L01_001E2018;
/* Claims the free shared effect record for owner with the given lifetime, position, axis and
   radius, then spawns 48 flames spread evenly in a circle around the axis. */
void func_L01_00393C80(u8 *owner, s32 duration, V_003919E0 *position, V_003919E0 *axis, f32 radius) {
    extern void func_0038CF68(void *, void *, f32);
    extern void func_0038CE90(f32 *, f32 *, f32 *);
    extern f32 func_00382538(void);
    extern u8 *func_L01_00393EF8(void *, s32, f32, f32, void *);
    extern f32 func_0038DAB8(f32, f32);
    V_003919E0 ahead;
    u8 *records = D_L01_001E2018;
    s32 i = 0, j;
    f32 angle;
    for (i = 0; i <= 0; i++) {
        u8 *record = records + i * 0x50;
        if (*(u8 **)(record + 0x30) == 0) {
            *(u8 **)(record + 0x30) = owner;
            *(s32 *)(record + 0x34) = duration;
            *(f32 *)(record + 0x3C) = radius;
            *(s32 *)(record + 0x38) = 0;
            *(s128 *)record = axis->q;
            *(s128 *)(record + 0x20) = position->q;
            *(f32 *)(record + 0x28) = *(f32 *)(owner + 0x18);
            func_0038CF68(&ahead, axis, 2.0f);
            vec_add_ab(&ahead, &ahead, record + 0x20);
            func_0038CE90((f32 *)(record + 0x10), (f32 *)(record + 0x20), ahead.f);
            angle = func_00382538();
            for (j = 47; j >= 0; j--) {
                func_L01_00393EF8(record, 2, angle, 0.0f, 0);
                angle = func_0038DAB8(angle, 0.13368479907512665f);
            }
            *(s32 *)(record + 0x40) = 0;
            *(s32 *)(record + 0x44) = 0;
            return;
        }
    }
}
/* localdecomp:end func_L01_00393C80 */

/* localdecomp:start func_L01_00393DA8 */
extern u8 *D_L01_001E2018;
extern s32 func_0038CAD0(void *);
extern s32 func_0013D3E0(void);
extern u8 *func_L01_00393EF8(void *, s32, f32, f32, void *);
extern void func_L01_00394390(void *);

/* Per-frame update of the flame emitter owned by the moby: spawns two flames every other frame
   on average until its timer ends, frees it once no particles remain, and updates the particles. */
void func_L01_00393DA8(s32 moby) {
    s32 i;
    for (i = 0; i < 1; i++) {
        u8 *record = (u8 *)(i * 80 + (s32)D_L01_001E2018);
        if (*(s32 *)(record + 48) == moby) {
            if (func_0038CAD0(record + 52) != 0) {
                if (*(s32 *)(record + 56) == 0) {
                    *(s32 *)(record + 48) = 0;
                }
            } else if (!(func_0013D3E0() & 1)) {
                func_L01_00393EF8(record, 0, 0.0f, 0.0f, 0);
                func_L01_00393EF8(record, 0, 0.0f, 0.0f, 0);
            }
            func_L01_00394390(record);
        }
    }
}
/* localdecomp:end func_L01_00393DA8 */

/* localdecomp:start func_L01_00393E90 */
extern void func_L01_003946B8(s32 id);
extern u8 *D_L01_001E2018;
/* Draws the flames of the shared effect record owned by the moby. */
void func_L01_00393E90(s32 moby) {
    s32 i;
    for (i = 0; i < 1; i++) {
        if ((*(Ent_00312A80 * *)&D_L01_001E2018)[i].id == moby) ((void (*)(Ent_00312A80 *))func_L01_003946B8)(&(*(Ent_00312A80 * *)&D_L01_001E2018)[i]);
    }
}
/* localdecomp:end func_L01_00393E90 */

/* localdecomp:start func_L01_00393EF8 */
#include "vu0.h"
typedef vu0_v4 V_00393EF8;
typedef vu0_q Q_00393EF8;
typedef struct { V_00393EF8 axis,side,pos; char p30[8]; int particle_count; float radius; int circle_count,point_count; } Source_00393EF8;
typedef struct { V_00393EF8 pos,dir; float f20,speed,f28,f2c,spin_end,angle,rise_start,rise,rise_end,size_start,size,size_end; int f50,timer,duration,alpha_start,alpha,color_start,color,color_end,blend,state,kind; Source_00393EF8 *owner; } Particle_00393EF8;
extern Particle_00393EF8 *D_L01_001E201C_00393EF8;
__asm__(".extern D_L01_001E201C_00393EF8, 16");
extern int func_00382498(int,int);
extern float func_00382538(void),func_003824E0(float,float),func_L01_00443A18(float,float);
extern void func_0038D890(void *,void *,void *,float),func_0038CF68(void *,void *,float);

/* Takes the first free of 300 flame particles for an emitter and initializes it: kind 0 on a
   random point of the circle, kind 1 at the given point, kind 2 at the given angle on the
   circle. Returns it, or 0 when none is free or the emitter has 139 of that kind. */
u8 *func_L01_00393EF8(void *emitter_ptr,s32 kind,f32 angle,f32 unused,void *point_ptr) {
    Source_00393EF8 *emitter=emitter_ptr;
    V_00393EF8 *point=point_ptr;
    V_00393EF8 offset,side_offset;
    int i,c0,c1,c2;
    Particle_00393EF8 *particle;
    for(i=0;i<300;i++) {
        if(D_L01_001E201C_00393EF8[i].owner)continue;
        switch(kind) {
        case 0:
            if(++emitter->circle_count==140) {emitter->circle_count--;return 0;}
            break;
        case 1:
            if(++emitter->point_count==140) {emitter->point_count--;return 0;}
            break;
        }
        particle=&D_L01_001E201C_00393EF8[i];
        particle->owner=emitter;
        emitter->particle_count++;
        particle->alpha_start=particle->alpha=func_00382498(95,127);particle->kind=kind;
        if(kind==0) {
            func_0038D890(&particle->dir,&emitter->side,&emitter->axis,func_00382538());
            particle->rise=particle->rise_start=emitter->radius*func_003824E0(0,1.25f);
            particle->rise_end=0;
            c0=func_00382498(0,13);
            particle->color_end=(c0<<16)+(c0<<8)+c0;
            particle->size=particle->size_start=func_003824E0(0.25f,0.35f);
            particle->size_end=func_003824E0(0.75f,1);
            particle->speed=0;
            particle->duration=particle->timer=func_00382498(83,100);
            *(Q_00393EF8*)&particle->pos=*(Q_00393EF8*)&particle->owner->pos;
            func_0038CF68(&offset,&particle->dir,func_003824E0(0.15f,0.75f));
            vec_add_ab(&particle->pos,&offset,&particle->pos);
            particle->blend=2;particle->spin_end=0;
        } else if(kind==1) {
            func_0038D890(&particle->dir,&emitter->side,&emitter->axis,func_00382538());
            particle->rise_end=particle->rise=particle->rise_start=0.0f;
            c1=func_00382498(0,13);
            particle->color_end=(c1<<16)+(c1<<8)+c1;
            particle->size=particle->size_start=func_003824E0(0.25f,0.5f);
            particle->size_end=func_003824E0(1,1.5f);
            particle->speed=func_003824E0(0.080000006f,0.10000001f);
            particle->duration=particle->timer=func_00382498(83,100);
            *(Q_00393EF8*)&particle->pos=*(Q_00393EF8*)point;particle->blend=2;particle->spin_end=0;
        } else if(kind==2) {
            func_0038D890(&particle->dir,&emitter->side,&emitter->axis,angle);
            particle->rise_end=particle->rise=particle->rise_start=0.0f;
            c2=func_00382498(1,10);
            particle->color_end=(c2<<16)+(c2<<8)+c2;
            particle->size=particle->size_start=func_003824E0(0.15f,0.25f)*0.5f;
            particle->size_end=func_003824E0(0.5f,0.8f)*1.15f;
            particle->speed=0.07000001f;
            particle->duration=particle->timer=75;
            func_0038CF68(&offset,particle->owner,0.2f);
            vec_add_ba(&particle->pos,&particle->owner->pos,&offset);
            func_0038CF68(&side_offset,&particle->dir,0.75f);
            vec_add_ab(&particle->pos,&side_offset,&particle->pos);
            particle->spin_end=func_L01_00443A18(0.06283186f,0.12566371f);
            particle->blend=kind;
        }
        particle->color=particle->color_start=0x103080;
        particle->f20=0.00080000004f;
        particle->f2c=particle->f28=func_L01_00443A18(0.37699115f,0.4276057f);
        particle->angle=func_00382538();
        particle->state=0;
        return (u8 *)particle;
    }
    return 0;
}
/* localdecomp:end func_L01_00393EF8 */

/* localdecomp:start func_L01_00394390 */
#include "vu0.h"
typedef struct {
    vu0_v4 pos, velocity;
    f32 f20,scale,spin_start,spin,spin_end,angle,rise_start,rise,rise_end,size_start,size,size_end;
    s32 f50,timer,duration,alpha_start,alpha,color_start,color,color_end,blend,state,kind;
    u8 *owner;
} Particle_00394390;
extern S_393258 *D_L01_001E201C;
/* Updates the flame particles of one emitter: interpolates color, spin, rise and size over each
   phase, moves them along their velocity and the gravity up axis, switches them to fading when
   the blast is ending, and frees the finished ones. */
void func_L01_00394390(void *emitter) {
    extern f32 func_L01_004451A0(f32);
    extern f32 func_L01_004451A8(f32);
    extern void func_0038CF68(void *,void *,f32);
    extern s32 func_0038DBD8(s32,s32,f32);
    extern void func_003C5180(void *,void *,s32);
    extern f32 func_0038DAB8(f32,f32);
    extern s32 func_00382498(s32,s32);
    extern s32 func_0038CAD0(void *);
    vu0_v4 travel,up,rise_step;
    s32 i;

    qzero(&travel);
    for(i=0;i<300;i++) {
        Particle_00394390 *particle=(Particle_00394390 *)((i<<7)+(s32)D_L01_001E201C);
        u8 *blast,*blast_vars;
        f32 progress;
        s32 active;
        s32 one=1;
        if(particle->owner!=emitter) continue;
        progress=1.0f-(f32)particle->timer/(f32)particle->duration;
        if(particle->state==0) goto interpolate;
        else if(particle->state==one) {
            particle->alpha=(s32)((f32)particle->alpha_start-(f32)particle->alpha_start*func_L01_004451A0(progress));
            if(particle->kind==2) goto plain_scale;
interpolate:
            particle->color=func_0038DBD8(particle->color_start,particle->color_end,progress);
            particle->spin=particle->spin_start+(particle->spin_end-particle->spin_start)*progress;
            particle->rise=particle->rise_start+(particle->rise_end-particle->rise_start)*progress;
            particle->size=particle->size_start+(particle->size_end-particle->size_start)*progress;
            { void *velocity=&particle->velocity; f32 factor=func_L01_004451A8(progress); func_0038CF68(&travel,velocity,particle->scale*factor); }
            goto update;
plain_scale:
            func_0038CF68(&travel,&particle->velocity,particle->scale);
        }
update:
        func_003C5180(*(u8 **)((u8 *)emitter+0x30)+0x10,&up,1);
        active=1;
        func_0038CF68(&rise_step,&up,particle->rise);
        __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(particle->pos) : "m"(particle->pos),"m"(rise_step) : "vf1","vf2");
        if(particle->kind!=1) {
            __asm__("lqc2 $vf1, %1\n\tlqc2 $vf2, %2\n\tvadd.xyz $vf1, $vf1, $vf2\n\tsqc2 $vf1, %0" : "=m"(particle->pos) : "m"(travel),"m"(particle->pos) : "vf1","vf2");
        }
        blast=*(u8 **)(particle->owner+0x30);
        blast_vars=*(u8 **)(blast+0x68);
        particle->angle=func_0038DAB8(particle->angle,particle->spin);
        if(blast[0x20]==2 && *(s32 *)(blast_vars+0x14)<32 && particle->kind!=2) {
            s32 n;
            particle->state=active;
            n=(func_00382498(30,45)*5+2)/6;
            particle->size_start=particle->size;
            particle->color_start=particle->color;
            particle->rise_start=particle->rise;
            particle->alpha_start=particle->alpha;
            particle->spin_start=particle->spin;
            particle->timer=n; particle->duration=n;
        }
        if(func_0038CAD0(&particle->timer)) {
            if(particle->state==0) {
                s32 n;
                particle->state=one;
                if(particle->kind==one) { particle->duration=25;particle->timer=25; }
                else { particle->duration=46;particle->timer=46; }
            } else if(particle->alpha>0) {
                particle->state=2;particle->alpha--;
            } else {
                (*(s32 *)(particle->owner+0x38))--;
                if(particle->kind==0) goto dec0;
                if(particle->kind==one) goto dec1;
                goto clear;
dec0:
                (*(s32 *)(particle->owner+0x40))--;
                goto clear;
dec1:
                (*(s32 *)(particle->owner+0x44))--;
clear:
                particle->owner=0;
            }
        }
    }
}
/* localdecomp:end func_L01_00394390 */

/* localdecomp:start func_L01_003946B8 */

extern S_393258 *D_L01_001E201C;
extern void func_L01_00394828(S_393258 *a0, f32 f12, s32 a1, s32 a2, f32 f13, s32 a3, s32 t0, f32 f14);

/* Draws every flame particle belonging to the emitter, using texture 46. */
void func_L01_003946B8(s32 emitter) {
    s32 i;
    S_393258 *particle;
    for (i = 0; i < 300; i++) {
        if (D_L01_001E201C[i].owner == emitter) {
            particle = &D_L01_001E201C[i];
            func_L01_00394828(particle, particle->size, particle->color, particle->alpha, particle->angle, 46, particle->blend, 0.25f);
        }
    }
}
/* localdecomp:end func_L01_003946B8 */

/* localdecomp:start func_L01_00394738 */
/* Fills a quad draw packet with a unit square standing in the y-z plane, its texture coordinates
   and the default render settings. */
void func_L01_00394738(u8 *packet)
{
    *(unsigned long *)(packet + 128) = 0xFF9000000260;
    *(unsigned long *)(packet + 112) = 0;
    *(f32 *)(packet + 80) = 0.0f;
    *(f32 *)(packet + 84) = 0.0f;
    *(f32 *)(packet + 88) = 1.0f;
    *(f32 *)(packet + 92) = 0.0f;
    *(f32 *)(packet + 96) = 0.0f;
    *(f32 *)(packet + 100) = 1.0f;
    *(f32 *)(packet + 104) = 1.0f;
    *(f32 *)(packet + 108) = 1.0f;
    *(f32 *)(packet + 8) = -1.0f;
    *(f32 *)(packet + 24) = 1.0f;
    *(f32 *)(packet + 40) = -1.0f;
    *(f32 *)(packet + 56) = 1.0f;
    *(f32 *)(packet + 4) = -1.0f;
    *(f32 *)(packet + 36) = 1.0f;
    *(f32 *)(packet + 52) = 1.0f;
    *(f32 *)(packet + 0) = 0.0f;
    *(f32 *)(packet + 16) = 0.0f;
    *(f32 *)(packet + 32) = 0.0f;
    *(f32 *)(packet + 48) = 0.0f;
    *(f32 *)(packet + 12) = 1.0f;
    *(f32 *)(packet + 28) = 1.0f;
    *(f32 *)(packet + 20) = -1.0f;
    *(f32 *)(packet + 44) = 1.0f;
    *(f32 *)(packet + 60) = 1.0f;
}
/* localdecomp:end func_L01_00394738 */

/* localdecomp:start func_L01_003947C0 */
extern void func_0038CE20(f32 *, f32 *, f32);
/* Scales the four vectors of a quad (16 floats) by s. */
void func_L01_003947C0(f32 *corners, f32 scale) {
    func_0038CE20(corners, corners, scale);
    func_0038CE20(corners + 4, corners + 4, scale);
    func_0038CE20(corners + 8, corners + 8, scale);
    func_0038CE20(corners + 12, corners + 12, scale);
}
/* localdecomp:end func_L01_003947C0 */

/* localdecomp:start func_L01_00394828 */
#include "vu0.h"

typedef struct {
    f32 m[16];
    u32 c40[4];
    u8 pad50[0x70 - 0x50];
    unsigned long d70;
    unsigned long d78;
    unsigned long d80;
    unsigned long d88;
} Packet_00394828;

extern f32 D_L01_001E2A40_00394828[];
extern void func_L01_00394738_00394828(u8 *);
extern unsigned long func_00389598(s32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038CF38(void *, void *);
extern void func_0038D328(f32 *, f32 *);
extern void func_0038CF68(void *dst, void *src, f32 s);
extern void func_L01_003947C0_00394828(f32 *m, f32 s);
extern void func_003D2DA0(void *, f32 *, s32);

/* Draws one flame particle as a camera-facing textured quad with the given size, color, alpha,
   roll angle, texture and blend mode, pulled toward the camera by camera_pull. */
void func_L01_00394828(S_393258 *particle, f32 size, s32 colour, s32 alpha, f32 angle, s32 texture, s32 blend, f32 camera_pull) {
    Packet_00394828 packet;
    f32 matrix[16];
    f32 angles[4];
    vu0_v4 toward_camera;
    u32 rgba;
    f32 *position = (f32 *)particle;

    func_L01_00394738_00394828((u8 *)&packet);
    packet.d78 = func_00389598(texture);
    packet.d80 = 0xFF9000000260L;
    packet.d88 = ((long)blend << 2) | 0x8000000040L;
    packet.d70 = 0;
    rgba = colour + (alpha << 24);
    packet.c40[3] = rgba;
    packet.c40[2] = rgba;
    packet.c40[1] = rgba;
    packet.c40[0] = rgba;
    angles[3] = 0.0f;
    angles[2] = func_0038D160(D_L01_001E2A40_00394828[0] - position[0], D_L01_001E2A40_00394828[1] - position[1]);
    angles[1] = -func_0038D160(func_0038CF38(particle, D_L01_001E2A40_00394828), D_L01_001E2A40_00394828[2] - position[2]);
    angles[0] = angle;
    func_0038D328(matrix, angles);
    vec_sub_ba(&toward_camera, D_L01_001E2A40_00394828, particle);
    func_0038CF68(&toward_camera, &toward_camera, camera_pull);
    matrix[12] = position[0] + toward_camera.x;
    matrix[13] = position[1] + toward_camera.y;
    matrix[14] = position[2] + toward_camera.z;
    matrix[15] = 1.0f;
    func_L01_003947C0_00394828(packet.m, size);
    func_003D2DA0(&packet, matrix, 0);
}
/* localdecomp:end func_L01_00394828 */

/* localdecomp:start func_L01_003949E8 */
typedef struct { s128 direction; s128 origin; u8 pad20[0x10]; f32 random; s32 timer; s32 owner; f32 value; s32 kind; s32 zero44; s32 zero48; s32 effect; } Vars_003949E8;
typedef struct { u8 pad0[0x10]; s128 position; u8 state; u8 pad21[0xf]; u8 update; u8 pad31; u16 distance; u16 flags; u8 pad36[0x32]; Vars_003949E8 *vars; u8 pad6c[0x2c]; s32 zero98; } Moby_003949E8;
extern void *func_003C24B0(s32 class_id, s32 flags);
extern f32 func_00382538(void);
extern s32 func_L01_004C85C8(void *moby, void *a1, f32 a2, f32 a3, f32 a4);
extern void func_L01_004AA7E8(void *, s32);
/* Spawns the Plasma Whip's V4 shock wave (class 0x1890) at position, heading along direction,
   and stores its owner, damage and kind. */
Moby_003949E8 *func_L01_003949E8(s32 owner, s128 *position, s128 *direction, f32 damage, s32 kind, s32 unused) {
    Moby_003949E8 *wave = func_003C24B0(0x1890, 0x80);

    if (wave) {
        Vars_003949E8 *vars;

        wave->state = 0;
        wave->distance = 255;
        wave->update = 255;
        vars = wave->vars;
        wave->position = *position;
        vars->direction = *direction;
        vars->kind = kind;
        vars->owner = owner;
        vars->random = func_00382538();
        vars->value = damage;
        vars->timer = 0;
        vars->zero44 = 0;
        vars->zero48 = 0;
        vars->origin = *position;
        vars->effect = func_L01_004C85C8(wave, 0, 1.0f, 1.0f, 1.0f);
        wave->zero98 = 0;
        wave->flags |= 0x41;
        wave->flags &= 0xefff;
        func_L01_004AA7E8(wave, 1);
    }
    return wave;
}
/* localdecomp:end func_L01_003949E8 */

/* localdecomp:start func_L01_00394AF0 */
#include "vu0.h"
extern s32 D_L01_001DFB40;
extern u8 D_0014263F[];
extern u8 D_L01_002C5600_00394AF0[][240];
typedef struct { u8 pad[0x20]; f32 strength; s32 pad24; s32 frames, timer; } Effect_00394AF0;
extern Effect_00394AF0 D_L01_001E2A40_00394AF0;
extern s32 D_L01_001D673C;
extern vu0_q D_L01_001EAA20;
/* Update of the Plasma Whip's V4 shock wave: it flies forward and, every third frame after the
   first eight, casts downward and sets off an explosion where it hits; it ends after 34 frames
   or outside the level. */
void func_L01_00394AF0(u8 *moby) {
    extern s32 func_L01_004CB2D8(void *);
    extern void func_L01_004CAB30(void *, void *);
    extern void func_L01_004C8688(s32, void *, s32);
    extern void func_L01_004C8668(s32);
    extern void func_0038CF68(void *, void *, f32);
    extern void func_L01_004C7D98(void *, void *);
    extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
    extern void func_L01_00395020(void *);
    extern void func_L01_003303B8_00394AF0(void *, f32, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
    extern void func_L01_00446780_00394AF0(void *, void *, s32, s32, s32, s32, f32, f32, f32);
    extern s32 func_003D5630(void);
    extern void func_L01_00395288(void *, s32);
    extern f32 func_003824E0(f32, f32);
    extern u8 *func_L01_003016B0(void *, s32, f32, f32);
    extern void func_L01_0043B9E8(void *, s32, s32, s32);
    extern void func_L01_004450F0(void *, s32, s32);
    extern void func_003C2880(u8 *);
    vu0_v4 ray, delta, origin;
    vu0_q impact;
    u8 *vars = *(u8 **)(moby + 0x68);
    s32 old_frames, weapon_type, cheap, small, surface, frame_phase, frames;
    u8 (*weapon_rows)[0xF0];
    vu0_v4 *position;
    u8 *spawned;
    if (func_L01_004CB2D8(moby)) func_L01_004CAB30(moby + 0x10, moby + 0x10);
    switch (moby[0x20]) {
    case 0:
        func_L01_004C8688(*(s32 *)(vars + 0x4C), vars, 0);
        vec_add_ab((vu0_v4 *)(moby + 0x10), vars, moby + 0x10);
        frame_phase = D_L01_001DFB40 % 3;
        position = (vu0_v4 *)(moby + 0x10);
        old_frames = *(s32 *)(vars + 0x34);
        frames = old_frames + 1;
        *(s32 *)(vars + 0x34) = frames;
        if (frame_phase == 0 && frames >= 9) {
            if ((u32)(old_frames - 9) < 2) {
                D_L01_001E2A40_00394AF0.strength = 0.45f;
                D_L01_001E2A40_00394AF0.frames = 21;
                D_L01_001E2A40_00394AF0.timer = 0;
            }
            weapon_rows = D_L01_002C5600_00394AF0;
            weapon_type = weapon_rows[D_0014263F[0]][1];
            func_L01_004C7D98(position, &ray);
            func_0038CF68(&ray, &ray, -10.0f);
            func_0038CF68(&delta, vars, -6.0f);
            vec_add_ba(&origin, &delta, moby + 0x10);
            vec_add_ab(&ray, &ray, &origin);
            if (func_003D3CB0(&origin, &ray, 0, moby, 0)) {
                impact = D_L01_001EAA20;
                small = weapon_type < 4;
                cheap = D_L01_001D673C == 0;
                if (!small) {
                    func_L01_00395020(&impact);
                    func_L01_003303B8_00394AF0(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    func_L01_00446780_00394AF0(moby, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(vars + 0x3C) * 0.5f, 0.5f);
                } else {
                    func_L01_003303B8_00394AF0(&impact, 0.5f, 0, 2, 2, 2, 5, 2, 0, 0.0f, 0.0f, 2.0f, cheap, 0, 0, 0, 0, 0, 0x10000, 0, 0x00FF2E10, 0x00FF8020, 0x00FF7F40, 0x00FF3020, 0x00FF8F5F, 0x00FF8020, 0x7FFF3030, 0x28FF8020, 0x00FF8040, 0);
                    func_L01_00446780_00394AF0(moby, &impact, 0x210000, 0, 1, 0, 2.0f, *(f32 *)(vars + 0x3C) * 0.5f, 0.5f);
                }
                surface = func_003D5630();
                if ((u32)surface >= 2 && surface != 11) func_L01_00395288(&impact, !small);
                spawned = func_L01_003016B0(&impact, 5, func_003824E0(3.5f, 4.5f), 1.04f);
                if (spawned) {
                    if (!small) func_L01_0043B9E8(spawned, 64, 16, 255);
                    else func_L01_0043B9E8(spawned, 16, 16, 255);
                }
            }
        }
        if (*(s32 *)(vars + 0x34) >= 34 || *(f32 *)(moby + 0x10) < 2.0f || *(f32 *)(moby + 0x10) > 1021.0f ||
            *(f32 *)(moby + 0x14) < 2.0f || *(f32 *)(moby + 0x14) > 1021.0f ||
            *(f32 *)(moby + 0x18) < 2.0f || *(f32 *)(moby + 0x18) > 1021.0f) {
            func_L01_004450F0(moby, 1, -1);
        }
        break;
    case 1:
        func_L01_004C8668(*(s32 *)(vars + 0x4C));
        func_003C2880(moby);
        break;
    }
}
/* localdecomp:end func_L01_00394AF0 */

/* localdecomp:start func_L01_00395020 */
#include "vu0.h"
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_395020;
typedef struct { u8 pad0[0xD4]; u8 *puff_tex; u8 pad1[0x184 - 0xD8]; u8 *rock_tex; } S_221098_395020;
extern f32 D_L01_001DE088;
__asm__(".extern D_L01_001DE088, 4");
extern f32 D_L01_001DE08C;
__asm__(".extern D_L01_001DE08C, 4");
extern S_221098_395020 D_L01_00221098_00395020;
extern s32 D_001D545C;
extern void func_L01_00443B88(V4_395020 *v, f32 a, f32 b);
extern f32 func_003824E0(f32 a, f32 b);
extern f32 func_L01_00443A18(f32 a, f32 b);
extern s32 func_00382468(s32 a);
extern u8 *func_L01_004713C8(void *pos, V4_395020 *vel, s32 life, s32 col, s32 d, s32 e, s32 f, f32 a, f32 b, f32 c, s32 g);

/* whip_wave_dark_puffs: four casts of black then violet puffs from the V5 shock wave */
void func_L01_00395020(void *pos) {
    V4_395020 velocity;
    f32 up, size, scale;
    s32 i, d;
    u8 *puff;

    for (i = 3; i >= 0; i--) {
        func_L01_00443B88(&velocity, 0.0300000012f, 0.0800000057f);
        up = velocity.z;
        up = fabs_asm(up);
        up += func_003824E0(1.0f, 3.0f) * 0.0200000014156f;
        velocity.z = up;
        size = func_003824E0(D_L01_001DE088, D_L01_001DE08C);
        func_00382468(3);
        switch (D_001D545C) {
        case 0x29: func_00382468(3); break;
        case 0x2A: func_00382468(3); break;
        }
        scale = 1.25f;
        d = (s32)func_L01_00443A18(2.0f, 3.0f);
        puff = func_L01_004713C8(pos, &velocity, 0x32, 0, d, 0x7F, 0x7F,
                              func_003824E0(0.800000011921f, scale) * 210000.0f * size, size * 2100.0f, 0.00624000048f, 6);
        if (puff != 0) {
            puff[3] = 0x44;
            puff[2] = D_L01_00221098_00395020.puff_tex[0];
        }
        d = (s32)func_L01_00443A18(2.0f, 3.0f);
        puff = func_L01_004713C8(pos, &velocity, 0x32, 0x7C0030, d, 0x30, 0x30,
                              func_003824E0(0.800000011921f, scale) * 210000.0f * scale * size, size * 4200.0f, 0.00624000048f, 0);
        if (puff != 0) {
            puff[3] = 0x44;
            puff[2] = D_L01_00221098_00395020.puff_tex[0];
        }
    }
}
/* localdecomp:end func_L01_00395020 */

/* localdecomp:start func_L01_00395288 */
extern S_221098_395020 D_L01_00221098_00395288;
extern s32 D_L01_001DE090;
__asm__(".extern D_L01_001DE090, 4");
extern f32 D_L01_001DE094;
__asm__(".extern D_L01_001DE094, 4");
extern f32 D_L01_001DE098;
__asm__(".extern D_L01_001DE098, 4");
extern f32 D_L01_001DE09C;
__asm__(".extern D_L01_001DE09C, 4");
extern s32 func_00382498(s32 a, s32 b);

/* whip_wave_rocks: two 0x61 rocks thrown up where the whip's V4 shock wave casts onto some ground materials */
void func_L01_00395288(void *pos, s32 high) {
    V4_395020 velocity;
    f32 size;
    s32 i, col_a, col_b, pick;
    u8 *rock;

    for (i = 0; i < D_L01_001DE090; i++) {
        if (high == 0) {
            func_L01_00443B88(&velocity, 0.0200000014156f, D_L01_001DE094 * 0.0200000014156f);
            velocity.z = fabs_asm(velocity.z) + func_003824E0(D_L01_001DE098, D_L01_001DE09C) * 0.0200000014156f;
        } else {
            func_L01_00443B88(&velocity, 0.0200000014156f, 0.0500000044703f);
            velocity.z = fabs_asm(velocity.z) + func_003824E0(7.0f, 10.5f) * 0.0200000014156f;
        }
        size = func_003824E0(0.0599999986589f, 0.219999998808f);
        func_00382468(3);
        if (D_001D545C == 0x29) {
            pick = func_00382468(3);
            col_a = 0x5A523E; col_b = 0x605129;
        } else {
            pick = func_00382468(3);
            col_a = 0x273538; col_b = 0x263438;
        }
        if (pick != 0) col_a = col_b;
        rock = func_L01_004713C8(pos, &velocity, (func_00382498(90, 150) * 5 + 2) / 6, col_a, -2, 0x7F, 0x7F, size * 210000.0f, size * 210000.0f, 0.00624000048f, 0);
        if (rock != 0) {
            u8 tex = D_L01_00221098_00395288.rock_tex[func_00382468(3) + 10];
            rock[3] = 0x44;
            rock[2] = tex;
        }
    }
}
/* localdecomp:end func_L01_00395288 */

LINKER_REMNANT("asm/levels", func_L01_00395480);

/* localdecomp:start func_L01_00395498 */
/* Rounds n up to a multiple of 16. */
s32 func_L01_00395498(s32 value) {
    s32 alignment = 16;
    if (value % alignment != 0) {
        value = ((s32)((f32)value / (f32)alignment) + 1) * alignment;
    }
    return value;
}
/* localdecomp:end func_L01_00395498 */

/* localdecomp:start func_L01_003954E0 */
#include "vu0.h"
typedef struct {
    vu0_v4 vel;                 /* 0x00 */
    vu0_v4 trail[3];            /* 0x10 */
    vu0_v4 normal;              /* 0x40 */
    s32 timer;                  /* 0x50 */
    f32 angle;                  /* 0x54 */
    f32 angle_step;             /* 0x58 */
    s32 f5C;
    s32 slot;                   /* 0x60 */
    s32 owner_class;            /* 0x64 */
    s32 curve_slot;             /* 0x68 */
    s32 stuck;                  /* 0x6C */
    s32 mode;                   /* 0x70 */
    void *target;               /* 0x74 */
} St_3954E0;
typedef struct {
    u8 pad0[0x10];
    vu0_v4 pos;                 /* 0x10 */
    u8 state;                   /* 0x20 */
    u8 pad21[0x2C - 0x21];
    f32 f2C;                    /* 0x2C */
    u8 pad30[4];
    u16 flags;                  /* 0x34 */
    u8 pad36[0x68 - 0x36];
    St_3954E0 *vars;            /* 0x68 */
    u8 pad6C[0x78 - 0x6C];
    s32 color;                  /* 0x78 */
    u8 pad7C[0xB8 - 0x7C];
    s32 fB8;                    /* 0xB8 */
    u8 padBC[4];
    u8 fC0[0x10];               /* 0xC0 */
} M_3954E0;
typedef struct {
    u8 pad0[0x18];
    u8 *obj;                    /* 0x18 */
    u8 pad1C[4];
    vu0_v4 pos;                 /* 0x20 */
    u8 pad30[0x10];
    vu0_v4 normal;              /* 0x40 */
} Hit_3954E0;
typedef struct { u8 pad0[0x6C]; f32 damage; u8 pad70[0xF0 - 0x70]; } Dmg_3954E0;
typedef struct {
    vu0_v4 dir;                 /* 0x00 */
    u8 f10[0x18 - 0x10];
    s8 kind;                    /* 0x18 */
    u8 one;                     /* 0x19 */
    u16 type;                   /* 0x1A */
    u8 pad1C[4];
    s32 f20;                    /* 0x20 */
} HitInfo_3954E0;
extern Hit_3954E0 D_L01_001EAA00;
extern Dmg_3954E0 D_L01_002C5600[];
extern u8 D_001425C0[];
extern u8 D_L01_001D66B0;
extern f32 D_L01_001DE0C4;
__asm__(".extern D_L01_001DE0C4, 4");
extern void func_L01_00396E08(void *);
extern void func_L01_004C8688(s32, void *, s32);
extern void func_L01_004CB128(void *, void *, s32);
extern void func_L01_004C7D40(void *, void *, f32);
extern void func_L01_004CAC78(void *, void *, f32, f32, f32);
extern void func_L01_004C8668(s32);
extern void func_L01_00404A10(void *, void *);
extern f32 func_0038CEA8();
extern void func_0038CDF8(void *, void *, void *, f32);
extern f32 func_0038DAB8(f32, f32);
typedef struct { u8 pad0[0x16B0]; s32 f16B0; } G_3954E0;
extern G_3954E0 D_001A4BE0_003954E0;
extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern s32 func_L01_003FB640(void *, s32, void *, f32);
extern void func_L01_00446780(void *, void *, f32, f32, f32, s32, s32, s32, s32);
extern void func_L01_003303B8(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
    s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);
extern void func_L01_00466F50(void *, void *, s32, f32, f32);
extern void func_L01_00396B78(void *, s32, void *, void *, f32);
extern u8 *func_L01_004669B0(void *, s32, void *, u32, f32, f32, f32, f32, s32);
extern void func_L01_004729D8(void *, void *, void *, s32, s32, s32, s32, s32, f32, s32, s32);
extern void func_L01_00397278(void *, u32, f32, s32, f32, s32, s32, void *);

/* Update of the agents' comet. In flight it falls, homes on its target and trails smoke and
   sparks; on hitting something or a moby it deals damage and explodes, then lingers as a glow
   for 12 frames before it is deleted. */
void func_L01_003954E0(M_3954E0 *self) {
    St_3954E0 *vars = self->vars;
    u8 *hit_moby;
    vu0_v4 *position;
    vu0_v4 old_position;         /* 0x90 */
    vu0_v4 to_target;          /* 0xA0 */
    vu0_v4 step;        /* 0xB0 */
    union { vu0_v4 v; s32 i[4]; } c0;  /* 0xC0 */
    vu0_v4 d0;          /* 0xD0 */
    HitInfo_3954E0 info;/* 0xE0 */
    vu0_v4 v110;        /* 0x110 */
    s32 i, k, n, shade, hit;
    f32 f;
    u8 *particle, *particle_data;

    if (self->state != 0) {
        func_L01_004CAB30(&self->pos, &self->pos);
        for (i = 0; i < 3; i++) {
            func_L01_004CAB30(&vars->trail[i], &vars->trail[i]);
        }
    }

    switch (self->state) {
    case 0:
        for (i = 0; i < 3; i++) {
            *(vu0_q *)&vars->trail[i] = *(vu0_q *)&self->pos;
        }
        self->state = 1;
        if (D_001A4BE0_003954E0.f16B0 != 0) {
            func_L01_004CAC78(vars, &self->pos, func_0038CEA8(vars), 30.0f, 1.39626336f);
        }
    case 1:

        {
            vu0_v4 *pos = &self->pos;
            old_position = *pos;
        }
        func_L01_004C8688(vars->curve_slot, vars, 0);
        vec_add_ab(&self->pos, &self->pos, &vars->vel);
        if (vars->target != 0) {
            func_L01_004CB128(&c0.v, vars->target, 0);
            vec_sub_ba(&to_target, &c0.v, &self->pos);
            func_0038CF68(&step, &to_target, 0.300000012f);
            vec_add_ab(&self->pos, &self->pos, &step);
        }
        func_L01_004CAB30(&self->pos, &self->pos);
        func_L01_004C7D40(&self->pos, vars, D_L01_001DE0C4 * 0.000400000019f);
        for (i = 2; i > 0; i--) {
            func_0038CDF8(&vars->trail[i], &vars->trail[i], &vars->trail[i - 1], 0.200000003f);
        }
        *(vu0_q *)&vars->trail[0] = *(vu0_q *)&self->pos;
        vars->angle = func_0038DAB8(vars->angle, vars->angle_step);
        qzero(&to_target);
        to_target.y = vars->angle * 0.5f;
        to_target.x = vars->angle * 0.25f;
        to_target.z = vars->angle * 0.375f;
        func_0038D308(self->fC0, (u8 *)&to_target);
        shade = func_00382498(0x7F, 0xFF);
        self->color = ((shade << 16) + (shade << 8) + shade) | 0x7F000000;
        func_0038CE20((f32 *)&step, (f32 *)vars, -0.125f);
        if (func_0013D3E0() % 10 == 0) {
            qzero(&d0);
            c0.v.x = self->pos.x + func_003824E0(-0.150000006f, 0.150000006f);
            c0.v.y = self->pos.y + func_003824E0(-0.150000006f, 0.150000006f);
            c0.v.z = self->pos.z + func_003824E0(-0.150000006f, 0.150000006f);
            d0.x = func_003824E0(-0.0250000004f, 0.0250000004f);
            d0.y = func_003824E0(-0.0250000004f, 0.0250000004f);
            d0.z = func_003824E0(0.0f, 0.0250000004f);
            func_0038CF68(&d0, &d0, 0.0500000007f);
            func_L01_00466F50(&c0.v, &d0, 0, -1.0f, 0.0f);
        }
        if (func_0038CAD0(&vars->timer) != 0) {
            goto destroy;
        }
        if (func_003D3CB0(&old_position, &self->pos, 0, self, 0) != 0) {
            hit = 1;
        } else {
            hit = func_L01_003FB640(&self->pos, 0, self, 0.0500000007f) != 0;
        }
        if (hit) {
            hit_moby = D_L01_001EAA00.obj;
            if (hit_moby != 0) {
                if ((*(unsigned long *)(hit_moby + 0x30) & 0x500000000000UL) && hit_moby != D_001A71A0[0]
                    && *(s16 *)(hit_moby + 0xAA) != 0x5C9) {
                    vec_sub_ba(&c0.v, hit_moby + 0x10, D_001A71A0[0] + 0x10);
                    func_0038CF68(&c0.v, &c0.v, 1.0f);
                    func_0038CF68(&info, &info, 1.0f);
                    func_L01_00446760(&info, self, 0x1110000, (D_L01_002C5600 + D_001425C0[0x87])->damage, &c0.v);
                    *(vu0_q *)&info.dir = *(vu0_q *)&c0.v;
                    info.dir.w = 5627.9248f;
                    info.kind = 5;
                    info.f20 = 1;
                    info.one = 1;
                    info.type = *(u16 *)(D_L01_001EAA00.obj + 0xAA);
                    func_L01_00446978(D_L01_001EAA00.obj, &info);
                    func_L01_0031B090(D_L01_001EAA00.obj, 0x87, self->fB8);
                    *(vu0_q *)&d0 = *(vu0_q *)(D_L01_001EAA00.obj + 0x10);
                    *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA00.pos;
                    self->state = 2;
                    d0.z += 5.0f;
                    *(vu0_q *)&c0.v = *(vu0_q *)&d0;
                    c0.v.z -= 10.0f;
                    if (vars->mode != 0) {
                        func_L01_00446780(self, &self->pos, 2.0f, (D_L01_002C5600 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5600 + D_001425C0[0x87])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&vars->normal = *(vu0_q *)&D_L01_001EAA00.normal;
                    vars->stuck = 1;
                    for (i = 0; i < 3; i++) {
                        func_0038CF68(&v110, &D_L01_001EAA00.normal, func_003824E0(0.200000018f, 0.400000036f));
                        v110.x += func_003824E0(-0.150000006f, 0.150000006f);
                        v110.y += func_003824E0(-0.150000006f, 0.150000006f);
                        v110.z += func_003824E0(-0.150000006f, 0.150000006f);
                        func_0038CF68(&v110, &v110, func_003824E0(0.0400000028f, 0.120000005f));
                        func_L01_00466F50(&self->pos, &v110, 0, -1.0f, 0.0f);
                    }
                } else {
                    *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA00.pos;
                    self->state = 2;
                    if (vars->mode != 0) {
                        func_L01_00446780(self, &self->pos, 2.0f, (D_L01_002C5600 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                        func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    } else {
                        func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5600 + D_001425C0[0x8B])->damage, 3.0f,
                            1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                    }
                    self->flags |= 0x41;
                    *(vu0_q *)&vars->normal = *(vu0_q *)&D_L01_001EAA00.normal;
                    for (i = 0; i < 6; i++) {
                        func_0038CF68(&c0.v, &D_L01_001EAA00.normal, func_003824E0(0.200000018f, 0.400000036f));
                        c0.v.x += func_003824E0(-0.150000006f, 0.150000006f);
                        c0.v.y += func_003824E0(-0.150000006f, 0.150000006f);
                        c0.v.z += func_003824E0(-0.150000006f, 0.150000006f);
                        func_0038CF68(&c0.v, &c0.v, func_003824E0(0.0400000028f, 0.120000005f));
                        func_L01_00466F50(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                    }
                }
            } else {
                *(vu0_q *)&self->pos = *(vu0_q *)&D_L01_001EAA00.pos;
                self->state = 2;
                if (vars->mode != 0) {
                    func_L01_00446780(self, &self->pos, 2.0f, (D_L01_002C5600 + D_001425C0[0x57])->damage, 1.0f, 0x10000, 0, 1, 0);
                    func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, 0.0f, 2.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                } else {
                    func_L01_003303B8(&self->pos, 0, 10, 10, 10, 10, 10, 1, 0.899999976f, 0.0f, (D_L01_002C5600 + D_001425C0[0x8B])->damage, 3.0f,
                        1, 1, 0, 0, 0, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF, 0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
                }
                self->flags |= 0x41;
                *(vu0_q *)&vars->normal = *(vu0_q *)&D_L01_001EAA00.normal;
                for (i = 0; i < 6; i++) {
                    func_0038CF68(&c0.v, &D_L01_001EAA00.normal, func_003824E0(0.200000018f, 0.400000036f));
                    c0.v.x += func_003824E0(-0.150000006f, 0.150000006f);
                    c0.v.y += func_003824E0(-0.150000006f, 0.150000006f);
                    c0.v.z += func_003824E0(-0.150000006f, 0.150000006f);
                    func_0038CF68(&c0.v, &c0.v, func_003824E0(0.0400000028f, 0.120000005f));
                    func_L01_00466F50(&self->pos, &c0.v, 0, -1.0f, 0.0f);
                }
            }
            vars->timer = 12;
            func_L01_00396B78(self, 12, &self->pos, &D_L01_001EAA00.normal, 0.100000009f);
        }
        break;
    case 2: {
        f32 f1, large_size, medium_size, small_size;
        c0.i[0] = 0x44;
        c0.i[1] = 0x48;
        func_0038CF68(&d0, vars, 3.0f);
        position = &self->pos;
        vec_add_ab(&d0, &d0, position);
        func_0038CE90((f32 *)&info, (f32 *)position, (f32 *)&d0);
        func_0038CF68(&info, &info, 2.0f);
        func_0038D890(&info, &info, vars, func_00382538());
        f1 = func_003824E0(0.0100000007f, 0.0600000024f);
        func_L01_004729D8(position, vars, &info, c0.i[func_0013D3E0() % 2], func_00382498(0x19, 0x2A), 0, 0, 0, f1, 0, 0);
        large_size = func_003824E0(0.75f, 1.20000005f);
        func_L01_00397278(position, 0x103080, large_size, func_00382498(0x3F, 0x5F), func_00382538(), 11, 2, vars);
        medium_size = func_003824E0(0.75f, 1.20000005f) * 0.75f;
        func_L01_00397278(position, 0x103080, medium_size, func_00382498(0x4F, 0x6F), func_00382538(), 11, 2, vars);
        small_size = func_003824E0(0.75f, 1.20000005f) * 0.5f;
        func_L01_00397278(position, 0x103080, small_size, func_00382498(0x5F, 0x7F), func_00382538(), 11, 2, vars);
        if (func_0038CAD0(&vars->timer) != 0) {
            goto destroy;
        }
        if (vars->stuck == 0) {
            for (i = 2; i > 0; i--) {
                func_0038CDF8(&vars->trail[i], &vars->trail[i], &vars->trail[i - 1], 0.200000003f);
            }
        } else {
            for (i = 2; i > 0; i--) {
                func_0038CDF8(&vars->trail[i], &vars->trail[i], &vars->trail[i - 1], 0.5f);
            }
        }
        *(vu0_q *)&vars->trail[0] = *(vu0_q *)&self->pos;
        self->f2C += 0.000500000024f;
        }
        break;
    case 5:
        goto destroy;
    }

    if (self->state == 1) {
        for (k = 0; k < 4; k++) {
            n = func_00382468(5);
            particle = func_L01_004669B0(&self->pos, func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7F204080, 0.200000003f, 1.0f, 0.899999976f, 210000.0f, 1);
            particle_data = particle + 0x20;
            if (particle != 0) {
                *(s16 *)(particle + 0xA) = 4;
                particle[9] = 0x44;
                *(s32 *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x30;
                particle_data[0xB] = particle[0xA];
            }
        }
        for (k = 0; k < 3; k++) {
            n = func_00382468(3);
            particle = func_L01_004669B0(&self->pos, func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7F4080FF, 0.0500000007f, 1.0f, 0.899999976f, 157500.0f, 1);
            particle_data = particle + 0x20;
            if (particle != 0) {
                *(s16 *)(particle + 0xA) = 2;
                particle[9] = 0x44;
                *(s32 *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x40;
                particle_data[0xB] = particle[0xA];
            }
        }
        for (k = 0; k < 2; k++) {
            n = func_00382468(3);
            particle = func_L01_004669B0(&self->pos, func_00382468(2) == 0 ? n : -n, &D_L01_001D66B0, 0x7FFFFFFF, 0.0500000007f, 1.0f, 0.899999976f, 105000.0f, 1);
            particle_data = particle + 0x20;
            if (particle != 0) {
                *(s16 *)(particle + 0xA) = 2;
                particle[9] = 0x44;
                *(s32 *)(particle_data + 4) = 2;
                particle_data[0xA] = 0x60;
                particle_data[0xB] = particle[0xA];
            }
        }
    }
    if (func_L01_00457458(vars->owner_class, vars->slot) == 0) {
destroy:
        func_L01_004C8668(vars->curve_slot);
        func_003C2880((u8 *)self);
    } else {
        func_L01_00404A10(func_L01_00396E08, self);
    }
}
/* localdecomp:end func_L01_003954E0 */

/* localdecomp:start func_L01_003968E8 */
/* Sets the moby's state to 5, in which the agents' comet is deleted. */
void func_L01_003968E8(u8 *moby) {
    moby[0x20] = 5;
}
/* localdecomp:end func_L01_003968E8 */

/* localdecomp:start func_L01_003968F8 */
typedef int u128_t_396 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_3968F8;
typedef struct {
    u8 pad0[0x10];
    u128_t_396 pos;                /* 0x10 */
    s8 state;                      /* 0x20 */
    u8 pad21[2];
    u8 opacity;                    /* 0x23 */
    u8 pad24[8];
    f32 scale;                     /* 0x2C */
    u8 x30;
    u8 pad31;
    s16 draw_dist;                 /* 0x32 */
    u16 flags;                     /* 0x34 */
    u8 pad36[0x68 - 0x36];
    u8 *pvar;                      /* 0x68 */
    u8 pad6c[0x78 - 0x6c];
    u32 colour;                    /* 0x78 */
} M_3968F8;
typedef struct { u8 pad0[0xBD8]; void *lock_target; } H_3968F8;
extern s32 D_L01_001DE0B0;
__asm__(".extern D_L01_001DE0B0, 4");
extern f32 D_L01_001DE0B4;
__asm__(".extern D_L01_001DE0B4, 4");
extern f32 D_L01_001DE0B8;
__asm__(".extern D_L01_001DE0B8, 4");
extern s32 D_L01_001E2030;
__asm__(".extern D_L01_001E2030, 4");
extern s32 D_L01_001E2034;
__asm__(".extern D_L01_001E2034, 4");
extern s32 D_L01_001E2038;
__asm__(".extern D_L01_001E2038, 4");
extern H_3968F8 D_001A4BE0_003968F8;
extern void *func_003C24B0(s32 class_id, s32 flags);
extern f32 func_00382538(void);
extern f32 func_003824E0(f32 a, f32 b);
extern f32 func_0038CEA8(V4_3968F8 *v);
extern void func_L01_00457588(void *target, void *from, f32 s, V4_3968F8 *v);
extern void func_0038CF68(void *dst, void *src, f32 s);
extern s32 func_L01_00395498(s32 n);
extern s32 func_L01_004C85C8(void *moby, void *a1, f32 a2, f32 a3, f32 a4);

/* from rac2-decomp's func_L00_003DBF50 */
/* agent_comet_spawn: the agents' comet (class 0x1893), scale 0.025 */
M_3968F8 *func_L01_003968F8(M_3968F8 *owner, s32 slot, u128_t_396 *pos, V4_3968F8 *dir, s32 variant, s32 target) {
    M_3968F8 *comet;
    u8 *vars;
    V4_3968F8 v;
    f32 speed;
    s32 s, a, b;

    comet = (M_3968F8 *)func_003C24B0(0x1893, 0x80);
    if (comet != 0) {
        comet->state = 0;
        vars = comet->pvar;
        comet->x30 = 0xFF;
        comet->draw_dist = 0xFF;
        *(f32 *)(vars + 0x54) = func_00382538();
        *(f32 *)(vars + 0x58) = func_003824E0(0.446804314852f, 0.753982305527f);
        *(s32 *)(vars + 0x64) = *(s16 *)((u8 *)owner + 0xAA);
        *(s32 *)(vars + 0x6C) = 0;
        *(s32 *)(vars + 0x74) = target;
        *(u128_t_396 *)((u8 *)comet + 0x10) = *pos;
        comet->opacity = 0x50;
        comet->flags |= 0x100;
        comet->scale = 0.0250000003725f;
        comet->colour = 0x7F4080FF;
        *(s32 *)(vars + 0x70) = variant;
        *(s32 *)(vars + 0x60) = slot;
        {
            u8 *ps = owner->pvar;

            if (D_L01_001DE0B0 == 0) {
                s = *(s32 *)(ps + 8);
                D_L01_001E2030 = s;
                a = func_L01_00395498(s + 0x100);
                D_L01_001E2034 = a;
                b = func_L01_00395498(a + 0x4B00);
                D_L01_001E2038 = b;
                func_L01_00395498(b + 0xA0);
                D_L01_001DE0B0 = 1;
            }
        }
        if (D_001A4BE0_003968F8.lock_target != 0) {
            speed = func_0038CEA8(dir);
            if (speed == 0.0f) speed = 1.0f;
            func_L01_00457588(D_001A4BE0_003968F8.lock_target, pos, speed, dir);
            *(u128_t_396 *)vars = *(u128_t_396 *)dir;
        } else {
            *(u128_t_396 *)vars = *(u128_t_396 *)dir;
        }
        v = *dir;
        v.x += func_003824E0(-0.150000005960f, 0.150000005960f);
        v.y += func_003824E0(-0.150000005960f, 0.150000005960f);
        func_0038CF68(&v, &v, func_003824E0(D_L01_001DE0B8 * 0.0200000014156f, D_L01_001DE0B4 * 0.0200000014156f) * 0.5f);
        *(s32 *)(vars + 0x5C) = 0x60;
        *(s32 *)(vars + 0x50) = 0x237;
        *(s32 *)(vars + 0x68) = ((s32 (*)(void *, f32, f32, f32, s32))func_L01_004C85C8)(comet, 1.0f, 1.0f, 1.0f, 0);
    }
    return comet;
}
/* localdecomp:end func_L01_003968F8 */

LINKER_REMNANT("asm/levels", func_L01_00396B68);
