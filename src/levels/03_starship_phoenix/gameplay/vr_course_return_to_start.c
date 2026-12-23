#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001dfa80.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/vr_course_return_to_start.h"

typedef struct VrCourseFinishVars {
    u8 pad0[0xF2];
    u16 f2;
    u8 f4;
    u8 pad1[0x108 - 0xF5];
    s32 f108;
} VrCourseFinishVars;

typedef struct EnemyGroupTokenVars {
    u8 pad[0xB4];
    s32 cnt[16];
} EnemyGroupTokenVars;

typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x10]; } VrCourseCuboid;
typedef struct { u8 pad0[0x68]; struct { u8 pad[0xD0]; s32 idx; } *p68; } Obj_32CF78;


/* localdecomp:start func_L03_0032CED0 */
extern u8 *cuboids;
__asm__(".extern D_L03_001DFA80, 16");
extern s32 D_L03_001DF514;
__asm__(".extern D_L03_001DF514, 16");
extern void hero_teleport(void *a, void *b, s32 c, s32 d);
extern void camera_scripted_set(s32, void *, void *, s32, s32, s32);
void moby_set_state(s32, s32, s32);

/* Puts the hero back at the controller's start cuboid, switches to the scripted camera, clears
   two result fields and sets state 2. */
void vr_course_return_to_start(void *moby) {
    u8 *vars = *(u8 **)((u8 *)moby + 0x68);
    u8 *cuboid = cuboids + (*(s32 *)(vars + 0xD0) << 7);
    hero_teleport(cuboid + 0x30, cuboid + 0x70, 0x74, 1);
    cuboid = cuboids + (*(s32 *)(vars + 0xD8) << 7);
    camera_scripted_set(0, cuboid + 0x30, cuboid + 0x70, 1, 0, 0);
    D_L03_001DF514 = 0;
    *(s32 *)(vars + 0x100) = 0;
    *(s32 *)(vars + 0x108) = 0;
    moby_set_state((s32)moby, 2, -1);
}
/* localdecomp:end func_L03_0032CED0 */

/* localdecomp:start func_L03_0032CF78 */
extern u8 *cuboids;
__asm__(".extern D_L03_001DFA80, 16");
extern void hero_teleport(void *a, void *b, s32 c, s32 d);
extern s32 challenge_find_by_item(void *a);
extern void vr_course_begin(void *a, s32 b);

/* Teleports the hero to the controller's start cuboid and begins the course that belongs to the
   item. */
void vr_course_enter_for_item(Obj_32CF78 *moby, void *item) {
    u8 *cuboid = cuboids + (moby->p68->idx << 7);
    hero_teleport(cuboid + 0x30, cuboid + 0x70, 0x74, 1);
    vr_course_begin(moby, challenge_find_by_item(item));
}
/* localdecomp:end func_L03_0032CF78 */

/* localdecomp:start func_L03_0032CFE8 */
typedef struct VrCourseBeginMoby {
    char pad0[0x68];
    void *p68;
} VrCourseBeginMoby;
typedef struct S_0032CFE8_p {
    char pad[0xCC]; s32 fCC; char padD0[4]; s32 fD4; char padD8[0x14];
    s32 fEC; u8 fF0; u8 fF1; u16 fF2; u8 fF4; char padF5[3]; s32 fF8;
    char padFC[0x10]; u16 f10C;
} S_0032CFE8_p;
typedef struct VrCourseTableEntry { char pad[0x14]; s32 f14; s32 f18; char pad2[0xC]; } VrCourseTableEntry;
extern u8 sound_stream_state[];
__asm__(".extern D_001CCFD0, 16");
extern u8 item_owned_11[];
extern char *cuboids_0032CFE8;
extern char *moby_array;
__asm__(".extern D_L03_001DF99C_0032CFE8, 16");
__asm__(".extern D_L03_001DFA80_0032CFE8, 16");
extern VrCourseTableEntry challenge_table[];
extern u8 item_owned[];
extern u8 item_ammo[];
extern u8 arena_stashed_item_ammo[];
extern u8 vr_course_lent_item[];
extern u8 item_new[];
extern s32 hero_max_health[];
extern u8 hero[];
__asm__(".extern D_001A4BE0, 16");
void item_give(s32);
void teleport_exit_transform();
void checkpoint_save();
void hero_teleport();
void moby_set_state();
void shield_charger_clear();
void objectives_refresh_all();
void hero_change_state();
void camera_end_current();
void items_refill_ammo();
/* Begins course number course_index: sets the time limit (table frames scaled by 5/6, probably
   60 to 50 frames a second), lends the course's item, refills health and resets the hero and
   camera. With index 0 it instead moves the hero out and sets state 1. */
void vr_course_begin(void *moby, s32 course_index) {
    VrCourseBeginMoby *self = moby;
    char placement[0x20];
    S_0032CFE8_p *vars;
    u16 *music;
    music = (u16 *)sound_stream_state;
    vars = self->p68;
    if ((u16)(music[0x76/2] - 6) >= 2) music[0x76/2] = 5;
    if ((u16)(music[0x9E/2] - 6) >= 2) music[0x9E/2] = 5;
    if (course_index == 0) {
        if (item_owned_11[0] == 0) {
            item_give(11);
            item_give(20);
        }
        teleport_exit_transform(moby_array + (vars->fCC << 8), placement, placement + 16);
        checkpoint_save(placement, placement + 16);
        {
            char *cuboid = cuboids_0032CFE8 + (vars->fD4 << 7);
            hero_teleport(cuboid + 0x30, cuboid + 0x70, 0, 1);
        }
        moby_set_state(self, 1, -1);
    } else {
        s32 is_basic_course;
        u8 *q;
        VrCourseTableEntry *course = &challenge_table[course_index];
        vars->fF1 = course_index;
        vars->fEC = -1;
        if (course->f14 != -1) vars->fEC = (course->f14 * 5 + 2) / 6;
        is_basic_course = course_index < 9;
        if (course->f18 != -1) {
            u8 *owned = item_owned;
            if (owned[0x16] != 0) {
                u8 ammo = item_ammo[0x58];
                *(s32 *)(item_ammo + 0x58) = 0;
                arena_stashed_item_ammo[0] = ammo + 1;
                shield_charger_clear();
            }
            if (!is_basic_course && owned[course->f18] == 0) {
                owned[course->f18] = 1;
                item_new[course->f18] = 1;
                objectives_refresh_all();
                vr_course_lent_item[0] = course->f18;
            }
        }
        {
            q = hero;
            *(s32 *)(q + 0x2850) = hero_max_health[0];
        }
        hero_change_state(0, 1);
        camera_end_current(0, 2);
        vars->fF0 = 0; vars->fF4 = 0; vars->fF8 = 0; vars->f10C = 0;
        if (is_basic_course) checkpoint_save(q + 0x80, q + 0x90);
        items_refill_ammo();
        vars->fF2 = 0x11;
        moby_set_state(self, 4, -1);
    }
}
/* localdecomp:end func_L03_0032CFE8 */

/* localdecomp:start func_L03_0032D228 */
extern u8 story_flags[];
extern s32 item_ammo_22[];
extern u8 hero_item_locked[];
s32 class_sound_play(s32, s32, s32, s32);
void moby_set_state(s32, s32, s32);
void font_color_codes_on_level(void);

/* Ends a course, won or failed: plays the sound for the outcome, restores the stashed item ammo
   and starts the 200-frame result state (9). */
void vr_course_finish(u8 *moby) {
    VrCourseFinishVars *vars = *(VrCourseFinishVars **)(moby + 0x68);
    u8 *save_flags;
    s32 stashed;
    u32 stashed_plus_one;

    if (vars->f4 != 0) {
        class_sound_play(8, 0, (s32) moby, 0x1936);
    } else {
        vars->f108 = 0;
        class_sound_play(9, 0, (s32) moby, 0x1936);
    }
    save_flags = story_flags;
    stashed = save_flags[0xE3];
    stashed_plus_one = stashed;
    if (stashed != 0) {
        s32 *item_22_ammo = item_ammo_22;
        stashed = 0;
        save_flags[0xE3] = 0;
        do {
            *item_22_ammo = stashed_plus_one - 1;
        } while (0);
    }
    hero_item_locked[0] = 0;
    font_color_codes_on_level();
    vars->f2 = 0xC8;
    moby_set_state((s32) moby, 9, -1);
}
/* localdecomp:end func_L03_0032D228 */

/* localdecomp:start func_L03_0032D2D8 */
extern s32 enemy_group_share_tokens(void *p, s32 i);

/* Shares out attack tokens in all three enemy groups; returns 1 while any group still has a
   member. */
s32 vr_course_update_tokens(void *moby) {
    s32 group = 0;
    s32 any_left = 0;
    s32 one = 1;

    do {
        s32 has_member = enemy_group_share_tokens(moby, group);
        group++;
        if (has_member != 0) {
            any_left = one;
        }
    } while (group < 3);
    return any_left;
}
/* localdecomp:end func_L03_0032D2D8 */
