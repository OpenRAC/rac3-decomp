#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_22.h"
#include "names/levels/level_22.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L22_003BC778 */
__asm__(".extern D_001D545C, 4");
typedef struct { u8 pad[0x18]; u8 *f18; } FloorButtonContact;
extern u8 progress_flags[];
__asm__(".extern D_001D5570, 16");
extern u8 level_visited[8];
extern u8 hero[];
extern FloorButtonContact coll_hit_result;
extern s32 level_current;
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern u8 *moby_get_walker(u8 *);
/* Returns 1 when the moby counts as activated: its progress flag or an item flag is set, the
   hero is riding or touching it (which may set the flag and save a checkpoint), or one of
   certain creatures stands on it. */
s32 floor_button_is_pressed_mylon(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *ratchet; u8 *hero_again; FloorButtonContact *last_hit; FloorButtonContact *last_hit_again;
    u8 *walker;
    s32 moby_class;
    if (*(s32 *)(pvars + 0x20) != 0) {
        if (progress_flags[moby[0xB0] + (level_current << 4)] & 0x80) return 1;
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        if (level_visited[*(s32 *)(pvars + 0x30)] != 0) return 1;
    }
    ratchet = hero;
    if (*(u8 **)(ratchet + 0x35C) == moby) {
        if (*(s32 *)(ratchet + 0x360) >= 2) return 1;
    }
    if (coll_sphere_push(moby + 0x10, 1, moby, *(f32 *)(moby + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24)) != 0) {
        last_hit = &coll_hit_result;
        if (last_hit->f18 != 0) {
            hero_again = hero;
            if (last_hit->f18 == *(u8 **)(hero_again + 0x25C0) && *(u8 **)(hero_again + 0x35C) == moby) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    progress_flag_set(moby[0xB0]);
                    checkpoint_save(hero_again + 0x80, hero_again + 0x90);
                }
                return 1;
            }
            last_hit_again = &coll_hit_result;
            if (*(u16 *)(last_hit_again->f18 + 0x34) & 0x20) {
                walker = moby_get_walker(last_hit_again->f18);
                if (walker != 0 && (*(u8 **)(walker + 0x88) == moby || *(u8 **)(walker + 0x84) == moby)) {
                    moby_class = *(s16 *)(last_hit_again->f18 + 0xAA);
                    if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L22_003BC778 */
