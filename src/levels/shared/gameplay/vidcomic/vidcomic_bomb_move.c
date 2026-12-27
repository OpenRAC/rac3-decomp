#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_bomb_move.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/globals_gameplay.h"
#include "structs/gameplay_types.h"

/* declared by functions of L30_0034EDE0.c, which this file was cut from */
typedef struct {
    /* 0x00 */ u8 pad[0x10];
    /* 0x10 */ u8 position[0x9A];
    /* 0xAA */ s16 oclass;
} VidcomicBombTarget;

/* localdecomp:start func_L30_0034EFB8 */
#include "vu0.h"

typedef struct {
    vu0_v4 v;
    u8 *o;
    s32 flags;
    u8 unk_18;
    u8 unk_19;
    u16 unk_1A;
    f32 unk_1C;
    s32 unk_20;
} VidcomicBombDamageRecord;
__asm__(".extern D_L30_001DD5EC, 4");
__asm__(".extern D_L30_001DD5F8, 4");
__asm__(".extern D_L30_001DD5FC, 4");
__asm__(".extern D_L30_001DD604, 4");
__asm__(".extern D_L30_001DD610, 4");
extern s32 vidcomic_bomb_blast_damage;
extern f32 vidcomic_bomb_gravity;
extern f32 vidcomic_bomb_bounce_restitution;
extern f32 vidcomic_bomb_bounce_tangent_scale;
extern f32 vidcomic_bomb_radius;
extern struct Hero hero;
extern struct CollResult coll_result;
extern vu0_v4 crawler_coll_hit_point;
extern void damage_record_init(void *, u8 *, void *, s32, s32, f32);
extern void vidcomic_bomb_steer(struct Moby *, VidcomicBombTarget *);
extern f32 angle_sub(f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 moby_is_vidcomic_platform(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_split_along(void *, void *, void *, void *);
extern void vec_scale(void *, void *, f32);

/* Moves the bomb: homes on a target until its first bounce, spins, and on contact either
   explodes (when the moby hit is not a platform or class 0x1B1C) or bounces off with damping;
   without contact gravity pulls it down. */
void vidcomic_bomb_move(struct Moby *moby) {
    VidcomicBombDamageRecord record;
    vu0_v4 normal;
    vu0_v4 along;
    vu0_v4 across;
    struct VidcomicBombVars *pvars = moby->pvar;
    VidcomicBombTarget *target;
    u8 *hit_moby;

    damage_record_init(&record, (u8 *)hero.body_moby, pvars, 0, 0, (f32)vidcomic_bomb_blast_damage);
    if (pvars->counter <= 0) {
        target = vidcomic_bomb_find_target(moby);
        if (target != 0) {
            vidcomic_bomb_steer(moby, target);
        }
    }
    vec_add_ab(&moby->position, &moby->position, pvars);
    pvars->angle2 = angle_sub(pvars->angle2, pvars->vector.x / vidcomic_bomb_radius);
    if (coll_sphere_push(&moby->position, 0, (u8 *)hero.body_moby, vidcomic_bomb_radius) != 0) {
        hit_moby = (u8 *)coll_result.moby;
        if (hit_moby != 0 && moby_is_vidcomic_platform(hit_moby) == 0 && coll_result.moby->oclass != 0x1B1C) {
            moby_set_state(moby, 1, -1);
            return;
        }
        pvars->counter++;
        moby_play_sound(0, 0, moby);
        vec_sub_ba(&normal, &crawler_coll_hit_point, &moby->position);
        vec_set_length(&normal, &normal, 1.0f);
        if (vec3_dot(pvars, &normal) > 0.0f) {
            vec_split_along(pvars, &normal, &along, &across);
            vec_scale(&along, &along, -vidcomic_bomb_bounce_restitution);
            vec_scale(&across, &across, vidcomic_bomb_bounce_tangent_scale);
            vec_add_ab(pvars, &along, &across);
        }
    } else {
        pvars->vector.z -= vidcomic_bomb_gravity;
    }
}
/* localdecomp:end func_L30_0034EFB8 */
