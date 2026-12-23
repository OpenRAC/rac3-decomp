#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l39_0025f740.h"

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
} HeroGravityFrame;
typedef struct {
    u8 pad[32];
    u8 m20[64];
    u8 m60[6662 - 96];
    u8 mode;
} S_62FD10;

/* declared by functions of L39_0062D7C8.c, which this file was cut from */
extern u8 hero_value_decode_table[];
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);

/* localdecomp:start func_L39_00630548 */
#include "vu0.h"

typedef union HandleDecodeBuf {
    u8 b[8];
    u32 w[2];
    u128_t q;
    f32 f[4];
} HandleDecodeBuf;

typedef struct T1_00630548 {
    u8 pad0[0x1E];
    u16 h1E;
} T1_00630548;

typedef struct T2_00630548 {
    u8 pad0[0x3C];
    s32 w3C;
} T2_00630548;

typedef struct CollResult {
    u8 pad0[0x18];
    void *p18;
    s32 s1C;
    Vec4 v20;
    u8 pad30[0x10];
    Vec4 v40;
} CollResult;

typedef struct HeroMp {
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
} HeroMp;

__asm__(".extern D_L39_0024112C, 16");
extern s32 frame_count_mp;
extern CollResult coll_result;
extern u8 hero_value_decode_table[];

extern void hero_probe_segment_mp(void *, Vec4 *, Vec4 *, s32, f32, f32);
extern s32 coll_line(void *, void *, s32, s32, s32);
extern s32 coll_hit_footstep_set(void);
extern s32 collision_hit_material(void);
extern f32 surface_height_at(void *, void *);
extern s32 moby_is_class_type_9_mp(void *);
extern T1_00630548 *moby_damage_record(void *);
extern T2_00630548 *moby_moving_collision(void *);
extern f32 vec_distance(void *, void *);
extern void func_0013D528(void *, void *);
extern f32 hero_slope_angle_mp(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 approach_float(f32 *, f32, f32);
extern void vec_set_length(void *, void *, f32);
extern void hero_point_polar_mp(void *, void *, f32, f32, f32, s32);

/* Reads the scrambled value behind a one-byte handle, using buf as scratch space; a zero handle
   reads as 0. */
static __inline__ u32 decode_00630548(u8 *handle, HandleDecodeBuf *buf) {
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
            *out++ = hero_value_decode_table[offset + ((start + i) & 7) * 255];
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
void hero_l39_ground_probe_mp(u8 *hero_bytes) {
    HeroMp *ratchet = (HeroMp *)hero_bytes;
    Vec4 probe_end;
    Vec4 probe_start;
    HandleDecodeBuf buf;
    Vec4 side_start;
    Vec4 side_end;
    f32 side_tilt[2];
    Vec4 side_normal;
    u32 dec;
    f32 probe_height;
    s32 i;
    Vec4 *down;
    s32 eq;

    qzero(&ratchet->ground_point);
    ratchet->air_frames++;
    ratchet->h2DC++;
    ratchet->ground_normal.f[0] = 0.0f;
    ratchet->ground_normal.f[1] = 0.0f;
    ratchet->ground_normal.f[2] = 1.0f;
    ratchet->ground_distance = 32.0f;
    ratchet->ground_slope = 0.0f;
    ratchet->ground_z = 0.0f;
    ratchet->h2DA = 0;
    ratchet->p2CC = 0;
    if (ratchet->s2C8 != 0) {
        ratchet->s2C8++;
    }
    probe_height = ratchet->f1F4 * 2.2f;
    eq = decode_00630548(&ratchet->state_type_handle, &buf) == 2;
    if (eq) {
        probe_height = ratchet->f1F4 * 2.9f;
    }
    hero_probe_segment_mp(ratchet, &probe_start, &probe_end, 1, probe_height, -32.0f);
    down = &ratchet->down_dir;
    if (coll_line(&probe_start, &probe_end, 2, ratchet->s2524, 0) == 0) {
        goto end;
    }
    ratchet->b37B = coll_hit_footstep_set();
    if (coll_result.p18 != 0) {
        ratchet->b37B = 0;
    }
    ratchet->ground_material = collision_hit_material();
    if (ratchet->ground_material == 0) {
        ratchet->water_z = surface_height_at(&coll_result.v20, &ratchet->v240);
        if (ratchet->position.f[2] < ratchet->water_z && ratchet->s2C8 <= 0) {
            ratchet->s2C8 = 1;
        }
        if (coll_line(&probe_start, &probe_end, 0x24, ratchet->s2524, 0) == 0) {
            goto end;
        }
        ratchet->b37B = coll_hit_footstep_set();
    }
    if (ratchet->ground_material == 13) {
        ratchet->water_z = coll_result.v20.f[2];
        probe_start.f[2] = coll_result.v20.f[2] - 0.01f;
        if (coll_line(&probe_start, &probe_end, 4, ratchet->s2524, 0) == 0) {
            goto end;
        }
    }
    if (ratchet->ground_material == 11) {
        ratchet->f2C4 = coll_result.v20.f[2];
    } else {
        if (coll_result.p18 != 0) {
            T1_00630548 *t1;
            T2_00630548 *t2;

            if (moby_is_class_type_9_mp(coll_result.p18) != 0) {
                ratchet->h2DA = 1;
            }
            t1 = moby_damage_record(coll_result.p18);
            if (t1 != 0 && (t1->h1E & 8)) {
                ratchet->h2DA = 1;
            }
            t2 = moby_moving_collision(coll_result.p18);
            if (t2 != 0 && (t2->w3C & 8)) {
                ratchet->h2DA = 1;
            }
        }
        if (coll_result.s1C > 0) {
            ratchet->ground_point.q = coll_result.v20.q;
            ratchet->ground_z = coll_result.v20.f[2];
            ratchet->ground_distance = vec_distance(&ratchet->position, &ratchet->ground_point);
            ratchet->p2CC = coll_result.p18;
            func_0013D528(&ratchet->ground_normal, &coll_result.v40);
            ratchet->ground_slope = hero_slope_angle_mp(ratchet, &coll_result.v40);
            ratchet->f2BC = fast_atan2(coll_result.v40.f[0], coll_result.v40.f[1]);
            vec_sub_ab(&buf, &ratchet->ground_point, &ratchet->position);
            if (0.0f < vec3_dot(&buf, &ratchet->ground_normal)) {
                ratchet->ground_distance = -ratchet->ground_distance;
            }
            if (ratchet->ground_distance < 0.02f) {
                ratchet->h2DC = 0;
                if (ratchet->ground_slope <= 0.87266463f || ratchet->gravity_mode != 0) {
                    ratchet->air_frames = 0;
                    ratchet->p420 = coll_result.p18;
                }
            }
        }
    }
end:
    if (ratchet->position.f[2] > ratchet->water_z) {
        ratchet->s2C8 = 0;
    }
    if (ratchet->air_frames != 0) {
        ratchet->ground_frames = 0;
    } else {
        ratchet->ground_frames++;
        ratchet->v270.q = ratchet->ground_point.q;
        eq = decode_00630548(&ratchet->state_handle, &buf) == 0x38;
        if (!eq) {
            ratchet->s1620 = 0;
        }
    }
    qzero(&ratchet->down_dir);
    switch (ratchet->gravity_mode) {
    case 0:
        ratchet->down_dir.f[2] = -1.0f;
        break;
    case 1:
        if (ratchet->v280.f[3] != 0.0f) {
            approach_float(&ratchet->v280.f[3], 0.0f, 1.0f);
            ratchet->down_dir.q = ratchet->v280.q;
        } else {
            ratchet->down_dir.q = ratchet->ground_normal.q;
            vec_scale(down, down, -1.0f);
        }
        break;
    case 2:
        probe_height = -1.0f;
        if (0.0f < ratchet->vD0.f[3]) {
            probe_height = 1.0f;
        }
        vec_sub_ab(&ratchet->down_dir, &ratchet->vD0, &ratchet->position);
        vec_set_length(down, down, probe_height);
        break;
    }
    ratchet->f2B4 = 0.0f;
    ratchet->f2B8 = 0.0f;
    ratchet->f2A0[0] = 0.0f;
    ratchet->f2A0[1] = 0.0f;
    ratchet->f298[0] = 0.0f;
    ratchet->f298[1] = 0.0f;
    ratchet->f290[0] = 0.0f;
    ratchet->f290[1] = 0.0f;
    if (ratchet->b1A14 == 0 && ratchet->s2544 != (frame_count_mp & 7)) {
        return;
    }
    if (ratchet->h2D8 == 1) {
        return;
    }
    if (!(ratchet->ground_distance < 0.25f)) {
        return;
    }
    eq = decode_00630548(&ratchet->state_type_handle, &buf) == 0;
    if (!eq) {
        eq = decode_00630548(&ratchet->state_type_handle, &buf) == 12;
        if (!eq) {
            eq = decode_00630548(&ratchet->state_type_handle, &buf) == 9;
            if (!eq) {
                eq = decode_00630548(&ratchet->state_type_handle, &buf) == 7;
                if (!eq) {
                    eq = decode_00630548(&ratchet->state_type_handle, &buf) == 4;
                    if (!eq || ratchet->b14AC == 0) {
                        eq = decode_00630548(&ratchet->state_type_handle, &buf) == 1;
                        if (!eq) {
                            return;
                        }
                    }
                }
            }
        }
    }
    hero_normal_tilt_mp(hero_bytes, &ratchet->ground_normal, buf.f);
    if (-0.7853982f < buf.f[1] && buf.f[1] < 0.7853982f) {
        ratchet->f2B4 = buf.f[1];
    }
    if (-0.7853982f < buf.f[0] && buf.f[0] < 0.7853982f) {
        ratchet->f2B8 = buf.f[0];
    }
    for (i = 0; i < 2; i++) {
        f32 yaw = 1.5707964f;

        if (i == 1) {
            yaw = -yaw;
        }
        hero_point_polar_mp(ratchet, &side_start, 0.2f, yaw, 0.45f, 1);
        hero_point_polar_mp(ratchet, &side_end, 0.2f, yaw, -0.45f, 1);
        if (coll_line(&side_start, &side_end, 0x22, ratchet->s2524, 0) != 0) {
            f32 d = coll_result.v20.f[2] - ratchet->ground_z;

            ratchet->f290[i] = d;
            if (0.4f < fabs_asm(d)) {
                ratchet->f290[i] = 0.0f;
            }
            func_0013D528(&side_normal, &coll_result.v40);
            hero_normal_tilt_mp(hero_bytes, &side_normal, side_tilt);
            if (-0.7853982f < side_tilt[1] && side_tilt[1] < 0.7853982f) {
                ratchet->f298[i] = side_tilt[1];
            }
            if (-0.7853982f < side_tilt[0] && side_tilt[0] < 0.7853982f) {
                ratchet->f2A0[i] = side_tilt[0];
            }
        } else {
            ratchet->f290[i] = 0.0f;
            ratchet->f298[i] = ratchet->f2B4;
            ratchet->f2A0[i] = ratchet->f2B8;
        }
    }
}
/* localdecomp:end func_L39_00630548 */
