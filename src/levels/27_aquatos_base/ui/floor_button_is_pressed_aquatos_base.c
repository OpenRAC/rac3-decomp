#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_27.h"
#include "names/levels/level_27.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L27_003A43A8 */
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
/* Returns 1 when a floor button (probably) counts as pressed: its saved progress flag or a level
   flag is set, the hero has been on it for two frames, or something touching it is the hero or a
   creature of one of five classes standing on it. If pvars +0x20 is set, the hero's touch also
   saves the flag and a checkpoint. */
s32 floor_button_is_pressed_aquatos_base(u8 *self) {
    u8 *pvars = *(u8 **)(self + 0x68);
    u8 *ratchet; u8 *hero_again; FloorButtonContact *contact; FloorButtonContact *contact_again;
    u8 *walker;
    s32 moby_class;
    if (*(s32 *)(pvars + 0x20) != 0) {
        if (progress_flags[self[0xB0] + (level_current << 4)] & 0x80) return 1;
    }
    if (*(s32 *)(pvars + 0x30) != 0) {
        if (level_visited[*(s32 *)(pvars + 0x30)] != 0) return 1;
    }
    ratchet = hero;
    if (*(u8 **)(ratchet + 0x35C) == self) {
        if (*(s32 *)(ratchet + 0x360) >= 2) return 1;
    }
    if (coll_sphere_push(self + 0x10, 1, self, *(f32 *)(self + 0x2C) * 1.1f / *(f32 *)(*(u8 **)(self + 0x24) + 0x24)) != 0) {
        contact = &coll_hit_result;
        if (contact->f18 != 0) {
            hero_again = hero;
            if (contact->f18 == *(u8 **)(hero_again + 0x25C0) && *(u8 **)(hero_again + 0x35C) == self) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    progress_flag_set(self[0xB0]);
                    checkpoint_save(hero_again + 0x80, hero_again + 0x90);
                }
                return 1;
            }
            contact_again = &coll_hit_result;
            if (*(u16 *)(contact_again->f18 + 0x34) & 0x20) {
                walker = moby_get_walker(contact_again->f18);
                if (walker != 0 && (*(u8 **)(walker + 0x88) == self || *(u8 **)(walker + 0x84) == self)) {
                    moby_class = *(s16 *)(contact_again->f18 + 0xAA);
                    if (moby_class == 0x1A4E || moby_class == 0x1AA0 || moby_class == 0x1BD3 || moby_class == 0x16BE || moby_class == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L27_003A43A8 */
