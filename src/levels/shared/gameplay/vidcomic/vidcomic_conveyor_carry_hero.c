#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_30.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_30.h"
#include "names/levels/shared.h"

typedef int u128_t __attribute__((mode(TI)));
typedef union { u128_t q; f32 f[4]; } Vec4;

/* localdecomp:start func_L30_003A10B8 */
typedef struct { u8 pad0[0x100]; f32 carry_x; u8 pad1[0x35C - 0x104]; u8 *ground_moby; s32 ground_frames; } VidcomicConveyorHeroView;
extern VidcomicConveyorHeroView hero;
extern f32 vidcomic_conveyor_heading __attribute__((section(".data")));
extern f32 vidcomic_conveyor_speed;
extern f32 angle_between(f32, f32);
/* While the hero stands on this moby, sets his x carry for the frame to `vidcomic_conveyor_speed` per
   second (1/50 s step), positive when the moby's angle at +0xF8 is within 90 degrees of
   `vidcomic_conveyor_heading` and negative otherwise; probably a conveyor. */
void vidcomic_conveyor_carry_hero(u8 *moby) {
    VidcomicConveyorHeroView *hero_data = &hero;
    if (hero_data->ground_moby == moby && hero_data->ground_frames != 0) {
        if (angle_between(*(f32 *)(moby + 0xF8), vidcomic_conveyor_heading) < 1.5707964f) {
            hero_data->carry_x = vidcomic_conveyor_speed * 0.020000001f;
        } else {
            hero_data->carry_x = -(vidcomic_conveyor_speed * 0.020000001f);
        }
    }
}
/* localdecomp:end func_L30_003A10B8 */

/* localdecomp:start func_L30_003A1150 */
#include "vu0.h"
typedef struct S_003A1150h {
    Vec4 dir;
    void *src;
    u32 flags;
    u8 b28;
    u8 b29;
    s16 h2A;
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
    u8 pad0[0x30];
    f32 x;
    f32 y;
    f32 z;
} S_003A1150o;

typedef struct S_003A1150p {
    u8 pad0[0x1DC];
    s16 h1DC;
    u8 pad1DE[0x25C0 - 0x1DE];
    u8 *body;
    s32 state;
} S_003A1150p;

extern s32 level_current;
extern u8 *shape_group_table;
extern u8 *cuboid_table;
extern u8 *moby_list_first;
__asm__(".extern D_L30_001DF728, 4");
extern void moby_set_state(void *, s32, s32);
extern f32 moby_target_size(u8 *);
extern f32 vec_length(void *);
extern void hero_change_state_vidcomic(s32, s32);
extern void damage_queue(void *, void *);
extern s32 moby_play_sound(s32, s32, void *);

/* Update of an invisible damage volume. Each frame it queues damage on every moby of class
   category 5, and on the hero, whose circle in x and z overlaps one of the cuboids of the group
   named by pvars+0; pvars+4 is the damage (-1 for 1000, which also kills the hero's vid-comic
   form) and pvars+8 picks extra damage flags. */
void vidcomic_damage_volume_update(u8 *moby) {
    u8 *pvars;
    u8 *target;
    u8 *next;
    Vec4 target_top;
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

    pvars = *(u8 **)(moby + 0x68);
    switch (moby[0x20]) {
    case 0:
        moby[0x30] = 0xFF;
        moby_set_state(moby, 1, -1);
        break;
    case 1:
        damage.src = moby;
        damage.flags = 0x10001;
        if (*(s32 *)(pvars + 8) == 1) {
            damage.flags = 0x110001;
        }
        if (*(s32 *)(pvars + 8) == 2) {
            damage.flags |= 0x400000;
        }
        if (*(s32 *)(pvars + 4) == -1) {
            damage.damage = 1000.0f;
        } else {
            damage.damage = *(s32 *)(pvars + 4);
        }
        damage.b28 = 3;
        damage.b29 = 2;
        damage.h2A = *(u16 *)(moby + 0xAA);
        qzero(&damage.dir);
        group = (S_003A1150t *)(shape_group_table + (*(s32 *)pvars * 0x30 + 0x20));
        target = ((S_003A1150p *)&hero)->body;
        while (target != 0) {
            if ((*(u8 **)(target + 0x24) != 0 && *(*(u8 **)(target + 0x24) + 0x46) == 5) || target == ((S_003A1150p *)&hero)->body) {
                if (target[0x20] == 0x42 || target[0x20] == 0xFF) {
                    goto next;
                }
                radius = moby_target_size(target);
                target_top.q = *(u128_t *)(target + 0x10);
                target_top.f[2] += radius;
                for (i = 0; i < group->count; i++) {
                    cuboid = (S_003A1150o *)(cuboid_table + group->list[i] * 128);
                    half_width = vec_length(cuboid);
                    half_depth = vec_length((u8 *)cuboid + 0x20);
                    if (cuboid->x < *(f32 *)(target + 0x10)) {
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
                    if (cuboid->z < *(f32 *)(target + 0x18)) {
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
                        if (*(s32 *)(pvars + 4) == -1) {
                            if (*(s16 *)(target + 0xAA) == *(s16 *)(((S_003A1150p *)&hero)->body + 0xAA)) {
                                hero_change_state_vidcomic(0x9F, 1);
                            }
                            damage_queue(target, &damage);
                        } else {
                            damage_queue(target, &damage);
                        }
                        if (level_current == 0x22 && target == ((S_003A1150p *)&hero)->body) {
                            ratchet_state = ((S_003A1150p *)&hero)->state;
                            if (ratchet_state != 0x9E && ratchet_state != 0xAC && ratchet_state != 0x9F) {
                                moby_play_sound(0x1E, 0, target);
                                if (((S_003A1150p *)&hero)->h1DC != 0) {
                                    hero_change_state_vidcomic(0xAC, 1);
                                }
                            }
                        }
                    }
                }
            }
        next:
            if (target != ((S_003A1150p *)&hero)->body) {
                next = *(u8 **)(target + 0x28);
            } else {
                next = moby_list_first;
            }
            target = next;
        }
        break;
    }
}
/* localdecomp:end func_L30_003A1150 */
