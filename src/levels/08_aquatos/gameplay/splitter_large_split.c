#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_08.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_08.h"
#include "names/levels/shared.h"
#include "names/variants/levels/08_aquatos/gameplay/splitter_large_split.h"

/* types of `splitter_large_split`, from upstream's L08_0039B088.c */
typedef int s128_0039AA50 __attribute__((mode(TI)));

/* declared by functions of L08_0039B088.c, which this file was cut from */
extern void splitter_large_split(u8 *self);
extern s32 level_current;
extern void moby_set_state(void *, s32, s32);

/* declarations `splitter_large_split`'s C had before it in L08_0039B088.c */
extern void vec_set_length(f32, void *, void *);
/* localdecomp:start func_L08_0039C480 */
/* PAL port of the NTSC-U match src/us/levels/func_L08_0039AA50.c */
#include "vu0.h"

extern s32 level_current;
extern f32 challenge_damage_scale_alt;
extern u8 story_flags[];
extern f32 challenge_damage_scales[];
extern s32 moby_play_sound(s32, s32, void *);
extern u8 *moby_spawn(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_lights_from_hero(void *);
extern s32 challenge_mode_active(void);
extern void splitter_medium_init(void *);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_killed(void *, s32, s32);

/* Splits the large enemy: plays two sounds and spawns two mobys of class 0x1968 to either side,
   passing on its target settings, then counts the kill. */
void splitter_large_split(u8 *moby) {
    vu0_v4 side_offset;
    u8 *pvars;
    u8 *child_pvars;
    u8 *child;
    f32 f;
    f32 g;
    s32 i;

    pvars = *(u8 **)(moby + 0x68);
    moby_play_sound(0, 0, moby);
    moby_play_sound(1, 0, moby);
    for (i = 0; i < 2; i++) {
        child = moby_spawn(0x1968, 0x260);
        if (child != 0) {
            *(s128_0039AA50 *)(child + 0xF0) = *(s128_0039AA50 *)(moby + 0xF0);
            moby_follow_parent(child, moby);
            *(u16 *)(child + 0x34) = *(u16 *)(child + 0x34) | 0x20;
            moby_lights_from_hero(child);
            child[0xB0] = moby[0xB0];
            child_pvars = *(u8 **)(child + 0x68);
            *(s32 *)(child_pvars + 0x180) = *(s32 *)(pvars + 0x2C0);
            *(s32 *)(child_pvars + 0x188) = *(s32 *)(pvars + 0x2C8);
            *(f32 *)(child_pvars + 0x18C) = *(f32 *)(pvars + 0x2CC);
            *(f32 *)(child_pvars + 0x184) = *(f32 *)(pvars + 0x2C4);
            *(u8 **)(child_pvars + 0x1C) = child_pvars + 0x70;
            *(u8 **)(child_pvars + 0xC) = child_pvars + 0x160;
            *(u8 **)(child_pvars + 0x0) = child_pvars + 0x30;
            *(s16 *)(child_pvars + 0x36) = 25;
            f = (f32)child_pvars[0x44];
            if (challenge_mode_active() != 0) {
                if (level_current != 7 || story_flags[0x7B] == 0) {
                    g = f * challenge_damage_scales[level_current];
                } else {
                    g = f * challenge_damage_scale_alt;
                }
            } else {
                g = f;
            }
            child_pvars[0x44] = (s32)g;
            f = (f32)child_pvars[0x45];
            if (challenge_mode_active() != 0) {
                if (level_current != 7 || story_flags[0x7B] == 0) {
                    g = f * challenge_damage_scales[level_current];
                } else {
                    g = f * challenge_damage_scale_alt;
                }
            } else {
                g = f;
            }
            child_pvars[0x45] = (s32)g;
            splitter_medium_init(child);
            *(f32 *)(child + 0x18) = *(f32 *)(child + 0x18) + 0.5f;
            moby_set_state(child, 2, 1);
            *(s128_0039AA50 *)(child_pvars + 0x1E0) = *(s128_0039AA50 *)(pvars + 0x330);
            moby_anim_cut(child, 6, 0);
            *(s32 *)(child_pvars + 0x1DC) = i;
            *(s32 *)(child_pvars + 0x190) = 500;
            if (i == 0) {
                if (level_current == 0x1C) {
                    vec_set_length(1.0f, &side_offset, moby + 0xD0);
                } else {
                    vec_set_length(0.57f, &side_offset, moby + 0xD0);
                }
            } else {
                if (level_current == 0x1C) {
                    vec_set_length(-1.0f, &side_offset, moby + 0xD0);
                } else {
                    vec_set_length(-0.57f, &side_offset, moby + 0xD0);
                }
            }
            vec_add_ab(child + 0x10, &side_offset, moby + 0x10);
            *(s16 *)(child + 0xB6) = 0x14;
        }
    }
    moby_killed(moby, 0, 3);
}
/* localdecomp:end func_L08_0039C480 */
