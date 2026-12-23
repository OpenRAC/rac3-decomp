#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/gameplay/vidcomic/vidcomic_bomb_move.h"

/* declared by functions of L30_0034EDE0.c, which this file was cut from */
typedef struct { u8 pad[0x10]; u8 x10[0x9A]; s16 xAA; } VidcomicBombTarget;
typedef struct { u8 pad[0x10]; u8 x10[0x10]; } VidcomicBombSeeker;

/* localdecomp:start func_L30_0034EFB8 */
#include "vu0.h"

typedef struct {
    vu0_v4 v;
    u8 *o;
    s32 flags;
    u8 b18;
    u8 b19;
    u16 h1A;
    f32 f1C;
    s32 i20;
} VidcomicBombDamageRecord;
typedef struct {
    u8 pad[0x18];
    u8 *x18;
} VidcomicBombCollResult;
typedef struct {
    f32 x0;
    f32 x4;
    f32 x8;
    f32 xC;
    s32 x10;
    u8 pad14[8];
    f32 x1C;
} VidcomicBombMotionVars;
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
typedef struct {
    u8 pad[0x25C0];
    u8 *p25C0;
} VidcomicBombHero;
extern VidcomicBombHero hero;
extern VidcomicBombCollResult coll_result;
extern vu0_v4 crawler_coll_hit_point;
extern void damage_record_init(void *, u8 *, void *, s32, s32, f32);
extern void vidcomic_bomb_steer(u8 *, VidcomicBombTarget *);
extern f32 angle_sub(f32, f32);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern s32 func_L30_003445B8(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_play_sound(s32, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void vec_split_along(void *, void *, void *, void *);
extern void vec_scale(void *, void *, f32);

/* Moves the bomb: homes on a target until its first bounce, spins, and on contact either
   explodes (when the moby hit is not a platform or class 0x1B1C) or bounces off with damping;
   without contact gravity pulls it down. */
void vidcomic_bomb_move(u8 *moby) {
    VidcomicBombDamageRecord record;
    vu0_v4 normal;
    vu0_v4 along;
    vu0_v4 across;
    VidcomicBombMotionVars *pvars = *(VidcomicBombMotionVars **)(moby + 0x68);
    VidcomicBombTarget *target;
    u8 *hit_moby;

    damage_record_init(&record, hero.p25C0, pvars, 0, 0, (f32)vidcomic_bomb_blast_damage);
    if (pvars->x10 <= 0) {
        target = vidcomic_bomb_find_target((VidcomicBombSeeker *)moby);
        if (target != 0) {
            vidcomic_bomb_steer(moby, target);
        }
    }
    vec_add_ab(moby + 0x10, moby + 0x10, pvars);
    pvars->x1C = angle_sub(pvars->x1C, pvars->x0 / vidcomic_bomb_radius);
    if (coll_sphere_push(moby + 0x10, 0, hero.p25C0, vidcomic_bomb_radius) != 0) {
        hit_moby = coll_result.x18;
        if (hit_moby != 0 && func_L30_003445B8(hit_moby) == 0 && *(s16 *)(coll_result.x18 + 0xAA) != 0x1B1C) {
            moby_set_state(moby, 1, -1);
            return;
        }
        pvars->x10++;
        moby_play_sound(0, 0, moby);
        vec_sub_ba(&normal, &crawler_coll_hit_point, moby + 0x10);
        vec_set_length(&normal, &normal, 1.0f);
        if (vec3_dot(pvars, &normal) > 0.0f) {
            vec_split_along(pvars, &normal, &along, &across);
            vec_scale(&along, &along, -vidcomic_bomb_bounce_restitution);
            vec_scale(&across, &across, vidcomic_bomb_bounce_tangent_scale);
            vec_add_ab(pvars, &along, &across);
        }
    } else {
        pvars->x8 -= vidcomic_bomb_gravity;
    }
}
/* localdecomp:end func_L30_0034EFB8 */
