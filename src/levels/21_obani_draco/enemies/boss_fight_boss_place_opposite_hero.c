#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_21.h"
#include "names/levels/shared.h"
#include "names/variants/levels/21_obani_draco/enemies/boss_fight_boss_place_opposite_hero.h"

/* declared by functions of L21_00336EF0.c, which this file was cut from */
extern s32 class_vtable_get(s32, s32, s32);

/* localdecomp:start func_L21_003381D8 */
#include "vu0.h"
extern s32 class_vtable_get(s32, s32, s32);
extern f32 fast_atan2(f32, f32);
extern f32 angle_add(f32, f32);
extern f32 fast_cos(f32);
extern f32 fast_sin(f32);
extern f32 raycast_down_height_front(void *, s32, s32, f32);
extern void boss_fight_tally_fighters(void *arg0);
extern u8 *level_moby_array_base;
extern u8 hero[];
extern vu0_v4 obani_zero_vector __attribute__((section(".sdata")));
extern f32 obani_arena_center;
__asm__(".extern D_L21_001DCF40, 4");
extern f32 obani_arena_center_y;

typedef s32 (*Fn1_003381D8)(u8 *);

/* Unless the boss is already occupied, moves it to a point 9 units from the arena center on the
   side away from the hero, facing the center. */
void boss_fight_boss_place_opposite_hero(void *moby) {
    u8 *boss;
    u8 *boss_funcs;
    vu0_v4 position;
    vu0_v4 facing;
    u8 *hero_data;

    boss = level_moby_array_base + (*(s32 *)(*(u8 **)((u8 *)moby + 0x68) + 0x24) << 8);
    boss_funcs = (u8 *)class_vtable_get(0x1BC5, 0, 0x44);
    if (boss_funcs == 0) {
        return;
    }
    if (((Fn1_003381D8)(*(void **)(boss_funcs + 0x1C)))(boss) != 0) {
        return;
    }
    hero_data = hero;
    position.x = fast_cos(angle_add(fast_atan2(*(f32 *)(hero_data + 0x80) - obani_arena_center,
                                                      *(f32 *)(hero_data + 0x84) - obani_arena_center_y), 3.1415927f)) * 9.0f;
    position.y = fast_sin(angle_add(fast_atan2(*(f32 *)(hero_data + 0x80) - obani_arena_center,
                                                      *(f32 *)(hero_data + 0x84) - obani_arena_center_y), 3.1415927f)) * 9.0f;
    position.z = 0.0f;
    vec_add_ab(&position, &obani_arena_center, &position);
    position.z = raycast_down_height_front(&position, 0, 0, 0.5f);
    facing = obani_zero_vector;
    facing.z = fast_atan2(obani_arena_center - position.x, obani_arena_center_y - position.y);
    ((void (*)(u8 *, s32, void *, void *))(*(void **)(boss_funcs + 0xC)))(boss, 3, &position, &facing);
    ((void (*)(u8 *, s32))(*(void **)(boss_funcs + 0x18)))(boss, 3);
    ((void (*)(u8 *, s32))(*(void **)(boss_funcs + 0x10)))(boss, 1);
    boss_fight_tally_fighters(moby);
}
/* localdecomp:end func_L21_003381D8 */
