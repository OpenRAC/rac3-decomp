#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_boss_place_opposite_hero.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/obani_draco_records.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 class_vtable_get(s32, s32, s32);

/* localdecomp:start func_L21_003381D8 */
#include "vu0.h"
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void boss_fight_tally_fighters(void *arg0);
extern u8 *level_moby_array_base;
extern struct Hero hero;
extern vu0_v4 obani_zero_vector __attribute__((section(".sdata")));
extern f32 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 obani_arena_center_y;

typedef s32 (*Fn1_003381D8)(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 unk_24;
} BossFightBossPlaceOppositeHeroVars;


/* Unless the boss is already occupied, moves it to a point 9 units from the arena center on the
   side away from the hero, facing the center. */
void boss_fight_boss_place_opposite_hero(struct Moby *moby) {
    u8 *boss;
    struct BossFightBossPlaceOppositeHeroBossFuncs *boss_funcs;
    vu0_v4 position;
    vu0_v4 facing;
    struct Hero *hero_data;

    boss = level_moby_array_base + (((BossFightBossPlaceOppositeHeroVars *)moby->pvar)->unk_24 << 8);
    boss_funcs = class_vtable_get(0x1BC5, 0, 0x44);
    if (boss_funcs == 0) {
        return;
    }
    if (((Fn1_003381D8)(boss_funcs->unk_1C))(boss) != 0) {
        return;
    }
    hero_data = &hero;
    position.x = fast_cos(angle_add(fast_atan2(hero_data->pos.x - obani_arena_center,
                                                      hero_data->pos.y - obani_arena_center_y), DEG_TO_RAD(180.0f))) * 9.0f;
    position.y = fast_sin(angle_add(fast_atan2(hero_data->pos.x - obani_arena_center,
                                                      hero_data->pos.y - obani_arena_center_y), DEG_TO_RAD(180.0f))) * 9.0f;
    position.z = 0.0f;
    vec_add_ab(&position, &obani_arena_center, &position);
    position.z = raycast_down_height_front(&position, 0, 0, 0.5f);
    facing = obani_zero_vector;
    facing.z = fast_atan2(obani_arena_center - position.x, obani_arena_center_y - position.y);
    ((void (*)(u8 *, s32, void *, void *))(boss_funcs->unk_0C))(boss, 3, &position, &facing);
    ((void (*)(u8 *, s32))(boss_funcs->unk_18))(boss, 3);
    ((void (*)(u8 *, s32))(boss_funcs->unk_10))(boss, 1);
    boss_fight_tally_fighters(moby);
}
/* localdecomp:end func_L21_003381D8 */
