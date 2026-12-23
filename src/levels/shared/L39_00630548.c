#include "common.h"

typedef struct {
    u8 pad0[8128];
    f32 hist[224];
    s32 head;
    s32 count;
} S_0062F240;
typedef int u128_t __attribute__((mode(TI)));
typedef union {
    u128_t q;
    f32 f[4];
} Vec4;
typedef struct {
    u8 pad0[0x20];
    f32 m0[4][4];
    f32 m1[4][4];
    u8 pad[0x1A06 - 0xA0];
    u8 mode;
} Obj62FA50;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} S_62FD10;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 D_L39_004997E0[];
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);

/* localdecomp:start func_L39_00630548 */
#include "vu0.h"

typedef union Buf_00630548 {
    u8 b[8];
    u32 w[2];
    u128_t q;
    f32 f[4];
} Buf_00630548;

typedef struct T1_00630548 {
    u8 pad0[0x1E];
    u16 h1E;
} T1_00630548;

typedef struct T2_00630548 {
    u8 pad0[0x3C];
    s32 w3C;
} T2_00630548;

typedef struct G_00630548 {
    u8 pad0[0x18];
    void *p18;
    s32 s1C;
    Vec4 v20;
    u8 pad30[0x10];
    Vec4 v40;
} G_00630548;

typedef struct Self_00630548 {
    /* 0x000 */ u8 pad0[0xA0];
    /* 0x0A0 */ Vec4 position;
    /* 0x0B0 */ u8 padB0[0xD0 - 0xB0];
    /* 0x0D0 */ Vec4 vD0;
    /* 0x0E0 */ u8 padE0[0x1F4 - 0xE0];
    /* 0x1F4 */ f32 f1F4;
    /* 0x1F8 */ u8 pad1F8[0x230 - 0x1F8];
    /* 0x230 */ Vec4 ground_normal;
    /* 0x240 */ Vec4 v240;
    /* 0x250 */ Vec4 down_dir;
    /* 0x260 */ Vec4 ground_point;
    /* 0x270 */ Vec4 v270;
    /* 0x280 */ Vec4 v280;
    /* 0x290 */ f32 f290[2];
    /* 0x298 */ f32 f298[2];
    /* 0x2A0 */ f32 f2A0[2];
    /* 0x2A8 */ f32 ground_z;
    /* 0x2AC */ f32 ground_distance;
    /* 0x2B0 */ f32 ground_slope;
    /* 0x2B4 */ f32 f2B4;
    /* 0x2B8 */ f32 f2B8;
    /* 0x2BC */ f32 f2BC;
    /* 0x2C0 */ f32 water_z;
    /* 0x2C4 */ f32 f2C4;
    /* 0x2C8 */ s32 s2C8;
    /* 0x2CC */ void *p2CC;
    /* 0x2D0 */ s32 ground_frames;
    /* 0x2D4 */ s32 s2D4;
    /* 0x2D8 */ s16 h2D8;
    /* 0x2DA */ s16 h2DA;
    /* 0x2DC */ s16 h2DC;
    /* 0x2DE */ s16 air_frames;
    /* 0x2E0 */ u8 pad2E0[0x370 - 0x2E0];
    /* 0x370 */ s16 ground_material;
    /* 0x372 */ u8 pad372[0x37B - 0x372];
    /* 0x37B */ u8 b37B;
    /* 0x37C */ u8 pad37C[0x420 - 0x37C];
    /* 0x420 */ void *p420;
    /* 0x424 */ u8 pad424[0x14AC - 0x424];
    /* 0x14AC */ u8 b14AC;
    /* 0x14AD */ u8 pad14AD[0x1620 - 0x14AD];
    /* 0x1620 */ s32 s1620;
    /* 0x1624 */ u8 pad1624[0x19E4 - 0x1624];
    /* 0x19E4 */ u8 state_handle;
    /* 0x19E5 */ u8 pad19E5;
    /* 0x19E6 */ u8 state_type_handle;
    /* 0x19E7 */ u8 pad19E7[0x1A06 - 0x19E7];
    /* 0x1A06 */ u8 gravity_mode;
    /* 0x1A07 */ u8 pad1A07[0x1A14 - 0x1A07];
    /* 0x1A14 */ u8 b1A14;
    /* 0x1A15 */ u8 pad1A15[0x2524 - 0x1A15];
    /* 0x2524 */ s32 s2524;
    /* 0x2528 */ u8 pad2528[0x2544 - 0x2528];
    /* 0x2544 */ s32 s2544;
} Self_00630548;

__asm__(".extern D_L39_0024112C, 16");
extern s32 D_L39_0024112C;
extern G_00630548 D_L39_0025F740;
extern u8 D_L39_004997E0[];

extern void func_L39_006318E8(void *, Vec4 *, Vec4 *, s32, f32, f32);
extern s32 func_003D3CB0(void *, void *, s32, s32, s32);
extern s32 func_L01_003FE908(void);
extern s32 func_003D5630(void);
extern f32 func_003C3EC8(void *, void *);
extern s32 func_L39_005B8928(void *);
extern T1_00630548 *func_00382348(void *);
extern T2_00630548 *func_003C4D58(void *);
extern f32 func_0038CF00(void *, void *);
extern void func_0013D528(void *, void *);
extern f32 func_L39_00632100(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_003C4138(f32 *, f32, f32);
extern void func_0038CF68(void *, void *, f32);
extern void func_L39_006321F0(void *, void *, f32, f32, f32, s32);

/* Reads the scrambled value behind a one-byte handle, using buf as scratch space; a zero handle
   reads as 0. */
static __inline__ u32 decode_00630548(u8 *handle, Buf_00630548 *buf) {
    u32 value;

    if (*handle == 0) {
        value = 0;
    } else {
        u32 word0;
        u32 word1;
        s32 index;
        s32 start;
        s32 offset;
        s32 i;
        u8 *out;

        index = *handle;
        start = ((u32)handle - index) & 7;
        offset = index + 1;
        out = buf->b;
        for (i = 0; i < 40; i += 5) {
            *out++ = D_L39_004997E0[offset + ((start + i) & 7) * 255];
        }
        word0 = buf->w[0] ^ (u32)handle;
        word1 = buf->w[1] ^ word0;
        buf->w[0] = word0;
        buf->w[1] = word1;
        value = word1;
    }
    return value;
}

/* Finds the ground under the multiplayer hero with a line cast along his up axis, and records
   its height, distance, normal and slope, water level and the moby stood on. It then updates the
   air and ground frame counts, sets the down direction and probes both sides of him for height
   and tilt offsets (only every eighth frame for some players). */
void func_L39_00630548(u8 *hero_bytes) {
    Self_00630548 *hero = (Self_00630548 *)hero_bytes;
    Vec4 probe_end;
    Vec4 probe_start;
    Buf_00630548 buf;
    Vec4 side_start;
    Vec4 side_end;
    f32 side_tilt[2];
    Vec4 side_normal;
    u32 dec;
    f32 probe_height;
    s32 i;
    Vec4 *down;
    s32 eq;

    qzero(&hero->ground_point);
    hero->air_frames++;
    hero->h2DC++;
    hero->ground_normal.f[0] = 0.0f;
    hero->ground_normal.f[1] = 0.0f;
    hero->ground_normal.f[2] = 1.0f;
    hero->ground_distance = 32.0f;
    hero->ground_slope = 0.0f;
    hero->ground_z = 0.0f;
    hero->h2DA = 0;
    hero->p2CC = 0;
    if (hero->s2C8 != 0) {
        hero->s2C8++;
    }
    probe_height = hero->f1F4 * 2.2f;
    eq = decode_00630548(&hero->state_type_handle, &buf) == 2;
    if (eq) {
        probe_height = hero->f1F4 * 2.9f;
    }
    func_L39_006318E8(hero, &probe_start, &probe_end, 1, probe_height, -32.0f);
    down = &hero->down_dir;
    if (func_003D3CB0(&probe_start, &probe_end, 2, hero->s2524, 0) == 0) {
        goto end;
    }
    hero->b37B = func_L01_003FE908();
    if (D_L39_0025F740.p18 != 0) {
        hero->b37B = 0;
    }
    hero->ground_material = func_003D5630();
    if (hero->ground_material == 0) {
        hero->water_z = func_003C3EC8(&D_L39_0025F740.v20, &hero->v240);
        if (hero->position.f[2] < hero->water_z && hero->s2C8 <= 0) {
            hero->s2C8 = 1;
        }
        if (func_003D3CB0(&probe_start, &probe_end, 0x24, hero->s2524, 0) == 0) {
            goto end;
        }
        hero->b37B = func_L01_003FE908();
    }
    if (hero->ground_material == 13) {
        hero->water_z = D_L39_0025F740.v20.f[2];
        probe_start.f[2] = D_L39_0025F740.v20.f[2] - 0.01f;
        if (func_003D3CB0(&probe_start, &probe_end, 4, hero->s2524, 0) == 0) {
            goto end;
        }
    }
    if (hero->ground_material == 11) {
        hero->f2C4 = D_L39_0025F740.v20.f[2];
    } else {
        if (D_L39_0025F740.p18 != 0) {
            T1_00630548 *t1;
            T2_00630548 *t2;

            if (func_L39_005B8928(D_L39_0025F740.p18) != 0) {
                hero->h2DA = 1;
            }
            t1 = func_00382348(D_L39_0025F740.p18);
            if (t1 != 0 && (t1->h1E & 8)) {
                hero->h2DA = 1;
            }
            t2 = func_003C4D58(D_L39_0025F740.p18);
            if (t2 != 0 && (t2->w3C & 8)) {
                hero->h2DA = 1;
            }
        }
        if (D_L39_0025F740.s1C > 0) {
            hero->ground_point.q = D_L39_0025F740.v20.q;
            hero->ground_z = D_L39_0025F740.v20.f[2];
            hero->ground_distance = func_0038CF00(&hero->position, &hero->ground_point);
            hero->p2CC = D_L39_0025F740.p18;
            func_0013D528(&hero->ground_normal, &D_L39_0025F740.v40);
            hero->ground_slope = func_L39_00632100(hero, &D_L39_0025F740.v40);
            hero->f2BC = func_0038D160(D_L39_0025F740.v40.f[0], D_L39_0025F740.v40.f[1]);
            vec_sub_ab(&buf, &hero->ground_point, &hero->position);
            if (0.0f < func_0038CE68(&buf, &hero->ground_normal)) {
                hero->ground_distance = -hero->ground_distance;
            }
            if (hero->ground_distance < 0.02f) {
                hero->h2DC = 0;
                if (hero->ground_slope <= 0.87266463f || hero->gravity_mode != 0) {
                    hero->air_frames = 0;
                    hero->p420 = D_L39_0025F740.p18;
                }
            }
        }
    }
end:
    if (hero->position.f[2] > hero->water_z) {
        hero->s2C8 = 0;
    }
    if (hero->air_frames != 0) {
        hero->ground_frames = 0;
    } else {
        hero->ground_frames++;
        hero->v270.q = hero->ground_point.q;
        eq = decode_00630548(&hero->state_handle, &buf) == 0x38;
        if (!eq) {
            hero->s1620 = 0;
        }
    }
    qzero(&hero->down_dir);
    switch (hero->gravity_mode) {
    case 0:
        hero->down_dir.f[2] = -1.0f;
        break;
    case 1:
        if (hero->v280.f[3] != 0.0f) {
            func_003C4138(&hero->v280.f[3], 0.0f, 1.0f);
            hero->down_dir.q = hero->v280.q;
        } else {
            hero->down_dir.q = hero->ground_normal.q;
            func_0038CE20(down, down, -1.0f);
        }
        break;
    case 2:
        probe_height = -1.0f;
        if (0.0f < hero->vD0.f[3]) {
            probe_height = 1.0f;
        }
        vec_sub_ab(&hero->down_dir, &hero->vD0, &hero->position);
        func_0038CF68(down, down, probe_height);
        break;
    }
    hero->f2B4 = 0.0f;
    hero->f2B8 = 0.0f;
    hero->f2A0[0] = 0.0f;
    hero->f2A0[1] = 0.0f;
    hero->f298[0] = 0.0f;
    hero->f298[1] = 0.0f;
    hero->f290[0] = 0.0f;
    hero->f290[1] = 0.0f;
    if (hero->b1A14 == 0 && hero->s2544 != (D_L39_0024112C & 7)) {
        return;
    }
    if (hero->h2D8 == 1) {
        return;
    }
    if (!(hero->ground_distance < 0.25f)) {
        return;
    }
    eq = decode_00630548(&hero->state_type_handle, &buf) == 0;
    if (!eq) {
        eq = decode_00630548(&hero->state_type_handle, &buf) == 12;
        if (!eq) {
            eq = decode_00630548(&hero->state_type_handle, &buf) == 9;
            if (!eq) {
                eq = decode_00630548(&hero->state_type_handle, &buf) == 7;
                if (!eq) {
                    eq = decode_00630548(&hero->state_type_handle, &buf) == 4;
                    if (!eq || hero->b14AC == 0) {
                        eq = decode_00630548(&hero->state_type_handle, &buf) == 1;
                        if (!eq) {
                            return;
                        }
                    }
                }
            }
        }
    }
    func_L39_006304A8(hero_bytes, &hero->ground_normal, buf.f);
    if (-0.7853982f < buf.f[1] && buf.f[1] < 0.7853982f) {
        hero->f2B4 = buf.f[1];
    }
    if (-0.7853982f < buf.f[0] && buf.f[0] < 0.7853982f) {
        hero->f2B8 = buf.f[0];
    }
    for (i = 0; i < 2; i++) {
        f32 yaw = 1.5707964f;

        if (i == 1) {
            yaw = -yaw;
        }
        func_L39_006321F0(hero, &side_start, 0.2f, yaw, 0.45f, 1);
        func_L39_006321F0(hero, &side_end, 0.2f, yaw, -0.45f, 1);
        if (func_003D3CB0(&side_start, &side_end, 0x22, hero->s2524, 0) != 0) {
            f32 d = D_L39_0025F740.v20.f[2] - hero->ground_z;

            hero->f290[i] = d;
            if (0.4f < fabs_asm(d)) {
                hero->f290[i] = 0.0f;
            }
            func_0013D528(&side_normal, &D_L39_0025F740.v40);
            func_L39_006304A8(hero_bytes, &side_normal, side_tilt);
            if (-0.7853982f < side_tilt[1] && side_tilt[1] < 0.7853982f) {
                hero->f298[i] = side_tilt[1];
            }
            if (-0.7853982f < side_tilt[0] && side_tilt[0] < 0.7853982f) {
                hero->f2A0[i] = side_tilt[0];
            }
        } else {
            hero->f290[i] = 0.0f;
            hero->f298[i] = hero->f2B4;
            hero->f2A0[i] = hero->f2B8;
        }
    }
}
/* localdecomp:end func_L39_00630548 */
