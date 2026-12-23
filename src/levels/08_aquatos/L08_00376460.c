#include "common.h"

/* localdecomp:start func_L08_00376460 */
#include "vu0.h"

typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00376460;

typedef struct {
    u8 pad_00[0x10];
    s32 collision;
    u8 pad_14[0x46 - 0x14];
    u8 unk_46;
} PV_00376460;

typedef struct {
    u8 pad_00[0x10];
    V_00376460 pos;          /* 0x10 */
    u8 state;                /* 0x20 */
    u8 pad_21[3];
    PV_00376460 *moby_class;       /* 0x24 */
    u8 pad_28[0x98 - 0x28];
    s32 collision;              /* 0x98 */
    u8 pad_9c[0xAA - 0x9C];
    s16 oclass;              /* 0xAA */
    u8 pad_ac[0xC0 - 0xAC];
    V_00376460 forward_axis;       /* 0xC0 */
    u8 pad_d0[0xE0 - 0xD0];
    V_00376460 up_axis;       /* 0xE0 */
    u8 pad_f0[0xF8 - 0xF0];
    f32 yaw;              /* 0xF8 */
} Moby_00376460;

typedef struct {
    u8 pad_00[0x80];
    f32 x;
    f32 y;
    u8 pad_88[0x344 - 0x88];
    f32 unk_344;
    u8 pad_348[0x368 - 0x348];
    s16 unk_368;
    u8 pad_36a[0x25C0 - 0x36A];
    Moby_00376460 *moby;     /* 0x25C0 */
} Hero_00376460;

typedef struct {
    u8 pad_00[0xA];
    u8 radius;               /* 0x0A: in eighths */
    u8 pad_0b[3];
    u8 kind;                 /* 0x0E */
    u8 pad_0f;
    f32 height;              /* 0x10 */
} Info_00376460;

typedef struct {
    u8 pad_00[0x10];
    Moby_00376460 *target;
} Tgt_00376460;

typedef struct {
    u8 pad_00[0x68];
    Tgt_00376460 *tgt;
} Self_00376460;

extern Hero_00376460 D_001A4BE0;
extern Moby_00376460 *D_L08_0021C2E0[];
extern Moby_00376460 *D_L08_001E8A98 __attribute__((section(".data")));
extern V_00376460 D_L08_001E8AA0;
extern s32 D_L08_001D673C;
__asm__(".extern D_L08_001D673C, 16");
extern s32 D_L08_001D6740;
extern f32 D_L08_001DD870;
__asm__(".extern D_L08_001DD870, 4");
extern f32 D_L08_001DD874;
__asm__(".extern D_L08_001DD874, 4");

extern s32 func_003D3CB0(void *, void *, s32, void *, s32);
extern Info_00376460 *func_00382348(void *);
extern void func_0038CE20(void *, void *, f32);
extern f32 func_0038D160(f32, f32);
extern f32 func_0038DBA0(f32, f32);
extern f32 func_0038CF00(void *, void *);
extern f32 func_0038CF38(void *, void *);
extern f32 func_0038CE68(void *, void *);
extern f32 func_0038CEA8(void *);
extern f32 func_0038D0C8(f32);
extern void func_00382760(void *, f32, f32, f32);

/* Picks the moby to aim at from a shot origin: a nearby one in front of the hero, or one in
   range and close to the aim direction with a clear line to it, favoring the previous target.
   Writes the yaw and pitch towards it and returns it, or 0 when there is none. */
Moby_00376460 *func_L08_00376460(Self_00376460 *self, V_00376460 pos, f32 *yaw, f32 *pitch) {
    V_00376460 off;
    V_00376460 eye;
    Moby_00376460 *passed_mobys[128];
    V_00376460 aim_point;
    V_00376460 offset;
    V_00376460 ray_start;
    V_00376460 up_part;
    Tgt_00376460 *aim_state;
    Moby_00376460 *result;
    Moby_00376460 *m;
    s32 passed_count;
    s32 i;
    s32 found;
    s32 j;
    s32 k;
    Info_00376460 *damage_record;
    f32 best_distance;
    f32 target_yaw;
    f32 target_pitch;
    f32 yaw_error;
    f32 distance;
    f32 height;
    f32 length;
    f32 off_aim_angle;
    f32 forward_dot;

    aim_state = self->tgt;
    result = 0;
    best_distance = D_L08_001DD874;
    func_0038CE20(&off, &D_001A4BE0.moby->up_axis, 0.5f);
    vec_add_ba(&eye, &D_001A4BE0.moby->pos, &off);
    if (func_003D3CB0(&eye, &pos, 6, D_001A4BE0.moby, 0)) {
        pos = D_L08_001E8AA0;
        return 0;
    }
    passed_count = 0;
    for (i = 0; (m = D_L08_0021C2E0[i]) != 0; i++) {
        V_00376460 *hp = &D_L08_001E8AA0;

        if (m->state == 0xFE) continue;
        if (m->state == 0xFD) continue;
        if (m->oclass == 0x1BC3 || m->oclass == 0x189B || m->oclass == 0x1D3E || m->oclass == 0x1A90) continue;
        aim_point = m->pos;
        damage_record = func_00382348(m);
        if (damage_record == 0) continue;
        if (damage_record->kind == 3) continue;
        func_0038CE20(&offset, &m->up_axis, damage_record->height);
        vec_add_ab(&aim_point, &aim_point, &offset);
        if (m == 0 || m->moby_class == 0 || m->moby_class->unk_46 != 5) continue;
        found = 0;
        target_yaw = func_0038D160(aim_point.x - pos.x, aim_point.y - pos.y);
        target_pitch = func_0038D160(func_0038CF38(&pos, &aim_point), aim_point.z - pos.z);
        yaw_error = func_0038DBA0(*yaw, target_yaw);
        distance = func_0038CF00(&pos, &aim_point);
        if (D_L08_001D673C != 0 || D_001A4BE0.unk_368 != 0 || D_L08_001D6740 != 0) {
            if (distance < 2.5f) {
                vec_sub_ab(&ray_start, &m->pos, &D_001A4BE0.moby->pos);
                height = func_0038CE68(&ray_start, &D_001A4BE0.moby->up_axis);
                if (fabs_asm(height) < 2.0f) {
                    func_0038CE20(&up_part, &D_001A4BE0.moby->up_axis, height);
                    vec_sub_ab(&ray_start, &ray_start, &up_part);
                    forward_dot = func_0038CE68(&ray_start, &D_001A4BE0.moby->forward_axis);
                    length = func_0038CEA8(&ray_start);
                    if (length != 0.0f) {
                        if (1.5707964f - func_0038D0C8(forward_dot / length) < 1.0471976f) found = 1;
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                Moby_00376460 *hm = D_001A4BE0.moby;
                if (func_0038DBA0(hm->yaw, func_0038D160(m->pos.x - D_001A4BE0.x, m->pos.y - D_001A4BE0.y)) < 1.0471976f) {
                    if (fabs_asm(pos.z - aim_point.z) < 2.0f) found = 1;
                }
            }
        }
        if (found) {
            if (!func_003D3CB0(&pos, &aim_point, 6, D_001A4BE0.moby, 0)) {
                result = m;
                *pitch = -target_pitch;
                *yaw = target_yaw;
                break;
            }
        }
        if (best_distance < distance && m != aim_state->target) continue;
        if (D_L08_001DD874 < distance) continue;
        func_00382760(&offset, distance, *yaw, *pitch + D_001A4BE0.unk_344 * 0.5f);
        vec_add_ab(&offset, &offset, &pos);
        off_aim_angle = 2.0f * func_0038D0C8(func_0038CF00(&offset, &aim_point) / (distance + distance));
        if (D_L08_001DD870 * 0.017453292f < off_aim_angle) {
            damage_record = func_00382348(m);
            if (damage_record != 0) {
                f32 rad = (f32)damage_record->radius * 0.125f;
                f32 t = func_0038D0C8(rad / distance);
                if (rad < distance) {
                    off_aim_angle -= t;
                    if (off_aim_angle < 0.0f) off_aim_angle = 0.0f;
                }
            }
        }
        if (off_aim_angle < D_L08_001DD870 * 0.017453292f) {
            found = 1;
            ray_start = pos;
            for (j = 0; func_003D3CB0(&ray_start, &aim_point, 6, self, 0); ) {
                Moby_00376460 *hit;
                if (++j >= 7) break;
                hit = D_L08_001E8A98;
                if (hit != 0) {
                    if (hit->oclass == 0x1BC3 || hit->oclass == 0x189B || hit->oclass == 0x1D3E) {
                        passed_mobys[passed_count++] = hit;
                        hit->collision = 0;
                        if (passed_count >= 128) break;
                        ray_start = *hp;
                        continue;
                    }
                    if (hit == m) break;
                }
                found = 0;
                break;
            }
            if (found) {
                *pitch = -target_pitch;
                best_distance = distance;
                if (yaw_error < 0.17453292f) *yaw = target_yaw;
                result = m;
                if (m == aim_state->target) return result;
            }
        }
    }
    /* Restore the collision of the mobys the line-of-sight ray was let through. */
    for (k = 0; k < passed_count; k++) {
        passed_mobys[k]->collision = passed_mobys[k]->moby_class->collision;
    }
    return result;
}
/* localdecomp:end func_L08_00376460 */
