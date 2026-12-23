#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"

/* declared by functions of L35_003A5780.c, which this file was cut from */
void vidcomic_hazard_touch_hero(void *);

/* localdecomp:start func_L35_003A5E20 */
extern u8 hero[];
extern f32 vidcomic_hazard_sink_depth;
__asm__(".extern D_L35_001DEAA8, 4");
extern f32 vidcomic_hazard_damage_depth;
__asm__(".extern D_L35_001DEAA4, 4");
extern s32 frame_counter;
__asm__(".extern D_L35_001DF440, 4");
extern u8 vidcomic_zero_vector[] __attribute__((section(".sdata")));
extern s32 point_in_shape_group(void *, s32);
extern void hero_change_state_vidcomic(s32, s32);
extern void damage_record_init(void *, void *, void *, s32, s32, f32);
extern void damage_queue(void *, void *);

/* When the hero is in the hazard's area: puts him into state 0xA0 if he is deep below the
   surface, or damages him if he is just below it. */
void vidcomic_hazard_touch_hero(void *moby_addr) {
    u8 *moby = moby_addr;
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *ratchet;
    u8 hit_record[0x30];

    if (point_in_shape_group(hero + 0x80, *(s32 *)(pvars + 0x40)) != 0) {
        ratchet = hero;
        if (*(f32 *)(ratchet + 0x88) + vidcomic_hazard_sink_depth < *(f32 *)(pvars + 0x48)) {
            if (*(s32 *)(ratchet + 0x25C4) != 0xA0) {
                *(s32 *)(pvars + 0x44) = frame_counter;
            }
            hero_change_state_vidcomic(0xA0, 1);
        } else if (*(f32 *)(ratchet + 0x88) + vidcomic_hazard_damage_depth < *(f32 *)(pvars + 0x48)) {
            damage_record_init(hit_record, moby, vidcomic_zero_vector, 1, 0, 20.0f);
            damage_queue(*(void **)(ratchet + 0x25C0), hit_record);
        }
    }
}
/* localdecomp:end func_L35_003A5E20 */
