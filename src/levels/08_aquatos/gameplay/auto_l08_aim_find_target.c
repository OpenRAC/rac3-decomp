#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l08_001d6740.h"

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
} AquatosAimMobyClass;

typedef struct {
    u8 pad_00[0x10];
    V_00376460 pos;          /* 0x10 */
    u8 state;                /* 0x20 */
    u8 pad_21[3];
    AquatosAimMobyClass *moby_class;       /* 0x24 */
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
} AquatosAimMoby;

typedef struct {
    u8 pad_00[0x80];
    f32 x;
    f32 y;
    u8 pad_88[0x344 - 0x88];
    f32 unk_344;
    u8 pad_348[0x368 - 0x348];
    s16 unk_368;
    u8 pad_36a[0x25C0 - 0x36A];
    AquatosAimMoby *moby;     /* 0x25C0 */
} AquatosAimHero;

typedef struct {
    u8 pad_00[0xA];
    u8 radius;               /* 0x0A: in eighths */
    u8 pad_0b[3];
    u8 kind;                 /* 0x0E */
    u8 pad_0f;
    f32 height;              /* 0x10 */
} AquatosAimDamageRecord;

typedef struct {
    u8 pad_00[0x10];
    AquatosAimMoby *target;
} AquatosAimState;

typedef struct {
    u8 pad_00[0x68];
    AquatosAimState *tgt;
} AquatosAimShooter;

extern AquatosAimHero hero;
extern AquatosAimMoby *aim_search_mobys[];
extern AquatosAimMoby *coll_hit_moby __attribute__((section(".data")));
extern V_00376460 coll_hit_point_aquatos;
extern s32 level_custom_gravity;
__asm__(".extern D_L08_001D673C, 16");
extern s32 gravity_cylinder_mode;
extern f32 aquatos_aim_cone_degrees;
__asm__(".extern D_L08_001DD870, 4");
extern f32 aquatos_aim_max_range;
__asm__(".extern D_L08_001DD874, 4");

extern s32 coll_line(void *, void *, s32, void *, s32);
extern AquatosAimDamageRecord *moby_damage_record(void *);
extern void vec_scale(void *, void *, f32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_between(f32, f32);
extern f32 vec_distance(void *, void *);
extern f32 vec_distance_xy(void *, void *);
extern f32 vec3_dot(void *, void *);
extern f32 vec_length(void *);
extern f32 fast_asin(f32);
extern void dir_from_angles(void *, f32, f32, f32);

/* Picks the moby to aim at from a shot origin: a nearby one in front of the hero, or one in
   range and close to the aim direction with a clear line to it, favoring the previous target.
   Writes the yaw and pitch towards it and returns it, or 0 when there is none. */
AquatosAimMoby *auto_l08_aim_find_target(AquatosAimShooter *self, V_00376460 pos, f32 *yaw, f32 *pitch) {
    V_00376460 off;
    V_00376460 eye;
    AquatosAimMoby *passed_mobys[128];
    V_00376460 aim_point;
    V_00376460 offset;
    V_00376460 ray_start;
    V_00376460 up_part;
    AquatosAimState *aim_state;
    AquatosAimMoby *result;
    AquatosAimMoby *m;
    s32 passed_count;
    s32 i;
    s32 found;
    s32 j;
    s32 k;
    AquatosAimDamageRecord *damage_record;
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
    best_distance = aquatos_aim_max_range;
    vec_scale(&off, &hero.moby->up_axis, 0.5f);
    vec_add_ba(&eye, &hero.moby->pos, &off);
    if (coll_line(&eye, &pos, 6, hero.moby, 0)) {
        pos = coll_hit_point_aquatos;
        return 0;
    }
    passed_count = 0;
    for (i = 0; (m = aim_search_mobys[i]) != 0; i++) {
        V_00376460 *hp = &coll_hit_point_aquatos;

        if (m->state == 0xFE) continue;
        if (m->state == 0xFD) continue;
        if (m->oclass == 0x1BC3 || m->oclass == 0x189B || m->oclass == 0x1D3E || m->oclass == 0x1A90) continue;
        aim_point = m->pos;
        damage_record = moby_damage_record(m);
        if (damage_record == 0) continue;
        if (damage_record->kind == 3) continue;
        vec_scale(&offset, &m->up_axis, damage_record->height);
        vec_add_ab(&aim_point, &aim_point, &offset);
        if (m == 0 || m->moby_class == 0 || m->moby_class->unk_46 != 5) continue;
        found = 0;
        target_yaw = fast_atan2(aim_point.x - pos.x, aim_point.y - pos.y);
        target_pitch = fast_atan2(vec_distance_xy(&pos, &aim_point), aim_point.z - pos.z);
        yaw_error = angle_between(*yaw, target_yaw);
        distance = vec_distance(&pos, &aim_point);
        if (level_custom_gravity != 0 || hero.unk_368 != 0 || gravity_cylinder_mode != 0) {
            if (distance < 2.5f) {
                vec_sub_ab(&ray_start, &m->pos, &hero.moby->pos);
                height = vec3_dot(&ray_start, &hero.moby->up_axis);
                if (fabs_asm(height) < 2.0f) {
                    vec_scale(&up_part, &hero.moby->up_axis, height);
                    vec_sub_ab(&ray_start, &ray_start, &up_part);
                    forward_dot = vec3_dot(&ray_start, &hero.moby->forward_axis);
                    length = vec_length(&ray_start);
                    if (length != 0.0f) {
                        if (1.5707964f - fast_asin(forward_dot / length) < 1.0471976f) found = 1;
                    }
                }
            }
        } else {
            if (distance < 2.5f) {
                AquatosAimMoby *hm = hero.moby;
                if (angle_between(hm->yaw, fast_atan2(m->pos.x - hero.x, m->pos.y - hero.y)) < 1.0471976f) {
                    if (fabs_asm(pos.z - aim_point.z) < 2.0f) found = 1;
                }
            }
        }
        if (found) {
            if (!coll_line(&pos, &aim_point, 6, hero.moby, 0)) {
                result = m;
                *pitch = -target_pitch;
                *yaw = target_yaw;
                break;
            }
        }
        if (best_distance < distance && m != aim_state->target) continue;
        if (aquatos_aim_max_range < distance) continue;
        dir_from_angles(&offset, distance, *yaw, *pitch + hero.unk_344 * 0.5f);
        vec_add_ab(&offset, &offset, &pos);
        off_aim_angle = 2.0f * fast_asin(vec_distance(&offset, &aim_point) / (distance + distance));
        if (aquatos_aim_cone_degrees * 0.017453292f < off_aim_angle) {
            damage_record = moby_damage_record(m);
            if (damage_record != 0) {
                f32 rad = (f32)damage_record->radius * 0.125f;
                f32 t = fast_asin(rad / distance);
                if (rad < distance) {
                    off_aim_angle -= t;
                    if (off_aim_angle < 0.0f) off_aim_angle = 0.0f;
                }
            }
        }
        if (off_aim_angle < aquatos_aim_cone_degrees * 0.017453292f) {
            found = 1;
            ray_start = pos;
            for (j = 0; coll_line(&ray_start, &aim_point, 6, self, 0); ) {
                AquatosAimMoby *hit;
                if (++j >= 7) break;
                hit = coll_hit_moby;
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
