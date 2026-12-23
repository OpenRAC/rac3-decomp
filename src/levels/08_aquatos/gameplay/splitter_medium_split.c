#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/splitter_medium_split.h"

/* declared by functions of L08_0039D188.c, which this file was cut from */
extern s32 splitter_medium_init(u8 *);
extern void splitter_medium_split(u8 *);
extern void moby_set_state(void *, s32, s32);

/* localdecomp:start func_L08_0039E8C8 */
#include "vu0.h"
typedef int q_0039E8C8 __attribute__((mode(TI)));
extern s32 moby_play_sound(s32, s32, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(u8 *, u8 *);
extern void moby_lights_from_hero(u8 *);
extern s32 challenge_mode_active(void);
extern s32 splitter_medium_init(u8 *);
extern void moby_set_state(void *, s32, s32);
extern void moby_anim_cut(void *, s32, s32);
extern void vec_set_length(void *, void *, f32);
extern void moby_killed(void *, s32, s32);
extern s32 level_current_sda;
__asm__(".extern D_001D545C_sda, 4");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern f32 challenge_damage_scale_alt;
__asm__(".extern D_001DA8B8_sda, 4");
extern u8 story_flags[];
extern f32 challenge_damage_scales[];

/* Scales a damage byte by the level's factor while challenge mode is on. */
static __inline__ u8 scale_0039E8C8(u8 value) {
    f32 base = value;
    f32 scaled;
    if (challenge_mode_active() != 0) {
        if (level_current_sda != 7 || story_flags[0x7B] == 0) {
            scaled = base * challenge_damage_scales[level_current_sda];
        } else {
            scaled = base * challenge_damage_scale_alt;
        }
    } else {
        scaled = base;
    }
    return scaled;
}

/* Splits the medium enemy: spawns two mobys of class 0x1969 to either side, passing on its
   target settings, then counts the kill and clears flag 0x20. */
void splitter_medium_split(u8 *moby) {
    u8 *pvars = *(u8 **)(moby + 0x68);
    u8 *child;
    u8 *child_pvars;
    s32 i;
    vu0_v4 side_offset;

    moby_play_sound(0, 0, moby);
    moby_play_sound(1, 0, moby);
    for (i = 0; i < 2; i++) {
        child = moby_spawn(0x1969, 0x260);
        if (child == 0) continue;
        *(q_0039E8C8 *)(child + 0xF0) = *(q_0039E8C8 *)(moby + 0xF0);
        moby_follow_parent(child, moby);
        *(u16 *)(child + 0x34) |= 0x20;
        moby_lights_from_hero(child);
        child[0xB0] = moby[0xB0];
        child_pvars = *(u8 **)(child + 0x68);
        *(s32 *)(child_pvars + 0x180) = *(s32 *)(pvars + 0x180);
        *(s32 *)(child_pvars + 0x188) = *(s32 *)(pvars + 0x188);
        *(f32 *)(child_pvars + 0x18C) = *(f32 *)(pvars + 0x18C);
        *(f32 *)(child_pvars + 0x184) = *(f32 *)(pvars + 0x184);
        *(void **)(child_pvars + 0x1C) = child_pvars + 0x70;
        *(void **)(child_pvars + 0xC) = child_pvars + 0x160;
        *(void **)(child_pvars + 0x0) = child_pvars + 0x30;
        *(s16 *)(child_pvars + 0x36) = 0x19;
        child_pvars[0x44] = scale_0039E8C8(child_pvars[0x44]);
        child_pvars[0x45] = scale_0039E8C8(child_pvars[0x45]);
        splitter_medium_init(child);
        *(f32 *)(child + 0x18) += 0.3f;
        moby_set_state(child, 2, 1);
        moby_anim_cut(child, 6, 0);
        *(q_0039E8C8 *)(child_pvars + 0x1E0) = *(q_0039E8C8 *)(pvars + 0x1E0);
        child_pvars[0x3F] = 1;
        *(s32 *)(child_pvars + 0x190) = 500;
        *(s32 *)(child_pvars + 0x1DC) = i;
        if (i == 0) {
            if (level_current == 0x1C) vec_set_length(&side_offset, moby + 0xD0, 1.0f);
            else vec_set_length(&side_offset, moby + 0xD0, 0.4f);
        } else {
            if (level_current == 0x1C) vec_set_length(&side_offset, moby + 0xD0, -1.0f);
            else vec_set_length(&side_offset, moby + 0xD0, -0.4f);
        }
        vec_add_ab(child + 0x10, &side_offset, moby + 0x10);
        *(s16 *)(child + 0xB6) = 10;
    }
    moby_killed(moby, 0, 3);
    *(u16 *)(moby + 0x34) &= ~0x20;
}
/* localdecomp:end func_L08_0039E8C8 */
