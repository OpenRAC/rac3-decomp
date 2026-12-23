#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_19.h"
#include "names/levels/level_19.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L19_003AD6B0 */
typedef struct { u8 pad0[0x80]; u8 x80[0x10]; u8 x90[0x10]; u8 pada0[0x35C - 0xA0]; u8 *x35C; s32 x360; u8 pad364[0x25C0 - 0x364]; u8 *x25C0; } FloorButtonHeroView;
typedef struct { u8 pad[0x18]; u8 *x18; } FloorButtonHitView;
extern FloorButtonHeroView hero;
extern FloorButtonHitView coll_hit_result;
extern s32 level_current;
extern u8 progress_flags[];
extern u8 level_visited[8];
extern s32 coll_sphere_push(void *, s32, void *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(void *, void *);
extern u8 *moby_get_walker(u8 *);

/* Tells whether a floor button counts as pressed: by its saved progress flag or a global flag,
   by the hero standing on it, or by one of a few moby classes using it as its ground. The hero's
   first press sets the flag and saves a checkpoint. */
s32 floor_button_pressed(u8 *obj) {
    u8 *pvars = *(u8 **)(obj + 0x68);
    u8 *walker;
    s32 moby_class;
    FloorButtonHitView *hit;

    if (*(s32 *)(pvars + 0x20) != 0) {
        if (progress_flags[obj[0xB0] + level_current * 16] & 0x80)
            return 1;
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        if (level_visited[*(s32 *)(pvars + 0x30)] != 0)
            return 1;
    }
    if (hero.x35C == obj) {
        if (hero.x360 >= 2)
            return 1;
    }
    if (coll_sphere_push(obj + 0x10, 1, obj, *(f32 *)(obj + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(obj + 0x24) + 0x24)) == 0)
        return 0;
    if (coll_hit_result.x18 == 0)
        return 0;
    if (coll_hit_result.x18 == hero.x25C0 && hero.x35C == obj) {
        if (*(s32 *)(pvars + 0x20) != 0) {
            progress_flag_set(obj[0xB0]);
            checkpoint_save(hero.x80, hero.x90);
        }
        return 1;
    }
    hit = &coll_hit_result;
    if (*(u16 *)(hit->x18 + 0x34) & 0x20) {
        walker = moby_get_walker(hit->x18);
        if (walker != 0 && (*(u8 **)(walker + 0x88) == obj || *(u8 **)(walker + 0x84) == obj)) {
            moby_class = *(s16 *)(hit->x18 + 0xAA);
            if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0)
                return 1;
        }
    }
    return 0;
}
/* localdecomp:end func_L19_003AD6B0 */
