#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/hero_types.h"


/* localdecomp:start func_L30_003A10B8 */
extern struct Hero hero;
extern f32 vidcomic_conveyor_heading __attribute__((section(".data")));
extern f32 vidcomic_conveyor_speed;
extern f32 angle_between(f32, f32);
/*
 * While the hero stands on this moby, sets his x carry for the frame to `vidcomic_conveyor_speed`
 * per second (1/50 s step), positive when the moby's angle is within 90 degrees of
 * `vidcomic_conveyor_heading` and negative otherwise; probably a conveyor.
 */
void vidcomic_conveyor_carry_hero(struct Moby *moby) {
    struct Hero *hero_data = &hero;
    if (hero_data->ground_moby == moby && hero_data->ground_frames != 0) {
        if (angle_between(moby->rotation.z, vidcomic_conveyor_heading) < 1.5707964f) {
            hero_data->carry_accum.x = vidcomic_conveyor_speed * 0.020000001f;
        } else {
            hero_data->carry_accum.x = -(vidcomic_conveyor_speed * 0.020000001f);
        }
    }
}
/* localdecomp:end func_L30_003A10B8 */

/* localdecomp:start func_L30_003A1150 */
#include "vu0.h"
typedef struct S_003A1150h {
    GatlingVec4 dir;
    void *src;
    u32 flags;
    u8 b28;
    u8 b29;
    s16 oclass;
    f32 damage;
    u8 pad30[0x10];
} S_003A1150h;

typedef struct S_003A1150t {
    u8 pad0[0x12];
    s16 count;
    u8 pad14[0x20 - 0x14];
    s32 *list;
} S_003A1150t;


typedef struct S_003A1150o {
    /* 0x00 */ u8 unk_00[0x20];
    /* 0x20 */ vu0_v4 unk_20;
    /* 0x30 */ f32 x;
    /* 0x34 */ f32 y;
    /* 0x38 */ f32 z;
} S_003A1150o;


extern s32 level_current;
extern u8 *shape_group_table;
extern u8 *cuboid_table;
extern u8 *moby_list_first;
__asm__(".extern D_L30_001DF728, 4");
extern void moby_set_state(void *, s32, s32);
extern f32 moby_target_size(struct Moby *);
extern f32 vec_length(void *);
extern void hero_change_state_vidcomic(s32, s32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);

/* Update of an invisible damage volume. Each frame it queues damage on every moby of class
   category 5, and on the hero, whose circle in x and z overlaps one of the cuboids of the group
   named by pvars+0; pvars+4 is the damage (-1 for 1000, which also kills the hero's vid-comic
   form) and pvars+8 picks extra damage flags. */
void vidcomic_damage_volume_update(struct Moby *moby) {
    struct VidcomicDamageVolumeVars *pvars;
    struct Moby *target;
    u8 *next;
    GatlingVec4 target_top;
    S_003A1150h damage;
    S_003A1150t *group;
    S_003A1150o *cuboid;
    s32 i;
    f32 radius;
    f32 half_width;
    f32 half_depth;
    f32 gap;
    f32 dx;
    f32 dz;
    s32 ratchet_state;

    pvars = moby->pvar;
    switch (moby->state) {
    case 0:
        moby->update_dist = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        damage.src = moby;
        damage.flags = 0x10001;
        if (pvars->unk_08 == 1) {
            damage.flags = 0x110001;
        }
        if (pvars->unk_08 == 2) {
            damage.flags |= 0x400000;
        }
        if (pvars->damage == -1) {
            damage.damage = 1000.0f;
        } else {
            damage.damage = pvars->damage;
        }
        damage.b28 = 3;
        damage.b29 = 2;
        damage.oclass = moby->oclass;
        qzero(&damage.dir);
        group = (shape_group_table + (pvars->unk_00 * 0x30 + 0x20));
        target = hero.body_moby;
        while (target != 0) {
            if ((target->pclass != 0 && target->pclass->kind == 5) || target == hero.body_moby) {
                if (target->state == 0x42 || target->state == 0xFF) {
                    goto next;
                }
                radius = moby_target_size(target);
                target_top.q = *(vu0_q *)&target->position;
                target_top.f[2] += radius;
                for (i = 0; i < group->count; i++) {
                    cuboid = (cuboid_table + group->list[i] * 128);
                    half_width = vec_length(cuboid);
                    half_depth = vec_length(&cuboid->unk_20);
                    if (cuboid->x < target->position.x) {
                        gap = target_top.f[0] - (cuboid->x + half_width);
                        dx = 0.0f;
                    } else {
                        gap = (cuboid->x - half_width) - target_top.f[0];
                        dx = 0.0f;
                    }
                    if (0.0f < gap) {
                        dx = gap;
                    }
                    if (radius < dx) {
                        continue;
                    }
                    if (cuboid->z < target->position.z) {
                        gap = target_top.f[2] - (cuboid->z + half_depth);
                        dz = 0.0f;
                    } else {
                        gap = (cuboid->z - half_depth) - target_top.f[2];
                        dz = 0.0f;
                    }
                    if (0.0f < gap) {
                        dz = gap;
                    }
                    if (dz * dz + dx * dx < radius * radius) {
                        if (pvars->damage == -1) {
                            if (target->oclass == hero.body_moby->oclass) {
                                hero_change_state_vidcomic(0x9F, 1);
                            }
                            damage_queue(target, &damage);
                        } else {
                            damage_queue(target, &damage);
                        }
                        if (level_current == 0x22 && target == hero.body_moby) {
                            ratchet_state = hero.state;
                            if (ratchet_state != 0x9E && ratchet_state != 0xAC && ratchet_state != 0x9F) {
                                moby_play_sound(0x1E, 0, target);
                                if (hero.invulnerable_frames != 0) {
                                    hero_change_state_vidcomic(0xAC, 1);
                                }
                            }
                        }
                    }
                }
            }
        next:
            if (target != hero.body_moby) {
                next = target->next;
            } else {
                next = moby_list_first;
            }
            target = next;
        }
        break;
    }
}
/* localdecomp:end func_L30_003A1150 */
