#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_35.h"
#include "names/levels/level_35.h"
#include "names/levels/shared.h"
#include "pvars/vidcomic_5.h"
#include "structs/hero.h"
#include "structs/moby.h"

/* declared by functions of L35_003A5780.c, which this file was cut from */
void vidcomic_hazard_touch_hero(void *);

/* localdecomp:start func_L35_003A5E20 */
extern struct Hero hero;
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
    struct Moby *moby = moby_addr;
    struct VidcomicHazardL35Vars *pvars = moby->pvar;
    struct Hero *ratchet;
    u8 hit_record[0x30];

    if (point_in_shape_group(&hero.pos, pvars->zone) != 0) {
        ratchet = &hero;
        if (ratchet->pos.z + vidcomic_hazard_sink_depth < pvars->height) {
            if (ratchet->state != 0xA0) {
                pvars->unk_44 = frame_counter;
            }
            hero_change_state_vidcomic(0xA0, 1);
        } else if (ratchet->pos.z + vidcomic_hazard_damage_depth < pvars->height) {
            damage_record_init(hit_record, moby, vidcomic_zero_vector, 1, 0, 20.0f);
            damage_queue(ratchet->body_moby, hit_record);
        }
    }
}
/* localdecomp:end func_L35_003A5E20 */
