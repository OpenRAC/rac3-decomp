#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/floor_button_is_pressed.h"

typedef struct { u8 pad[0x18]; u8 *moby; } FloorButtonCollResultAquatos;

/* localdecomp:start func_L08_003A9348 */
extern u8 progress_flags[];
extern u8 level_visited[8];
extern u8 hero[];
extern FloorButtonCollResultAquatos coll_result;
extern s32 level_current;
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void progress_flag_set(s32);
extern void checkpoint_save(u8 *, u8 *);
extern u8 *moby_get_walker(u8 *);
/* Returns 1 when this trigger counts as activated: its progress flag or unlock byte is already
   set, the hero has been on it for two frames, or a walking moby of certain classes is standing
   on it. When the hero steps on it and pvars +0x20 is set, it also sets the progress flag and
   saves a checkpoint. Probably a floor button. */
s32 floor_button_is_pressed_aquatos(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *ratchet; u8 *hero_again; FloorButtonCollResultAquatos *contact; FloorButtonCollResultAquatos *contact2;
    u8 *walker;
    s32 class_id;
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
        contact = &coll_result;
        if (contact->moby != 0) {
            hero_again = hero;
            if (contact->moby == *(u8 **)(hero_again + 0x25C0) && *(u8 **)(hero_again + 0x35C) == moby) {
                if (*(s32 *)(pvars + 0x20) != 0) {
                    progress_flag_set(moby[0xB0]);
                    checkpoint_save(hero_again + 0x80, hero_again + 0x90);
                }
                return 1;
            }
            contact2 = &coll_result;
            if (*(u16 *)(contact2->moby + 0x34) & 0x20) {
                walker = moby_get_walker(contact2->moby);
                if (walker != 0 && (*(u8 **)(walker + 0x88) == moby || *(u8 **)(walker + 0x84) == moby)) {
                    class_id = *(s16 *)(contact2->moby + 0xAA);
                    if (class_id == 0x1A4E || class_id == 0x1AA0 || class_id == 0x1BD3 || class_id == 0x16BE || class_id == 0x1BA0) return 1;
                }
            }
        }
    }
    return 0;
}
/* localdecomp:end func_L08_003A9348 */
