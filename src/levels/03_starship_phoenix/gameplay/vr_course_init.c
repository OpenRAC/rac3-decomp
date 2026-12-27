#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_03.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l03_001df99c.h"
#include "names/variants/levels/03_starship_phoenix/gameplay/vr_course_init.h"
#include "pvars/starship_phoenix.h"
#include "structs/hero.h"
#include "structs/moby.h"


/* declared by functions of L03_0032C3A8.c, which this file was cut from */
extern void *challenge_menu_moby;

/* localdecomp:start func_L03_0032C918 */
typedef struct VrCourseController {
    char pad0[0x20];
    u8 unk_20;
    char pad1[0x68 - 0x21];
    struct VrCourseSetupVars *p;
} VrCourseController;
typedef struct VrCourseSetupVars {
    s32 pad0[0xC];
    struct { s32 a; s32 b; } unk_30[4];
    s32 unk_50[4];
    char pad1[0xA8 - 0x60];
    s32 unk_A8[3];
    s32 unk_B4[1];
    char pad2[0xC4 - 0xB8];
    s32 unk_C4;
    char pad3[0xDC - 0xC8];
    s32 unk_DC;
    s32 unk_E0[2];
    s32 unk_E8;
    s32 unk_EC;
    char pad4[0xF5 - 0xF0];
    u8 unk_F5;
    char pad5[0xFE - 0xF6];
    u8 unk_FE;
    char pad6[0x104 - 0xFF];
    s32 unk_104;
} VrCourseSetupVars;
extern u8 D_001BBB30[];
extern u8 *moby_array;
extern s32 moby_group_last_index;
__asm__(".extern D_001DD104_sda, 4");
extern s32 D_001DCF18_sda[1];
__asm__(".extern D_001DCF18_sda, 4");
extern int moby_group_member_lists[];
extern u8 story_flags[];
extern s32 item_ammo_22[];
extern char hero_position[];


void challenge_return_lent_item(void);
void *challenge_enemy_record(void *);
void challenge_close_sections(int);
void vr_course_return_to_start(void *);
s32 point_in_sphere(void *, s32);
void moby_set_state(void *, s32, s32);

/* On the first update, resets the course controller's pvars, points every enemy in its three
   groups back at the controller and sets each group's attack token count. If the hero is already
   inside a sphere named in its pvars it sends him to the start (state 2), otherwise it goes to
   state 1. */
void vr_course_init(struct Moby *moby) {
    VrCourseController *self = moby;
    VrCourseSetupVars *vars;
    s32 i, j, k, m;
    if (self->unk_20 == 0) {
        vars = self->p;
        if (D_001BBB30[0] == 0) {
            ((struct Moby *)(moby_array + (vars->unk_DC << 8)))->mode_flags |= 3;
        }
        challenge_menu_moby = self;
        challenge_return_lent_item();
        for (j = 0; j < 4; j++) vars->unk_50[j] = -1;
        for (k = 0; k < 4; k++) {
            vars->unk_30[k].a = -1;
            vars->unk_30[k].b = -1;
        }
        vars->unk_104 = -1;
        for (m = 0; m < 2; m++) vars->unk_E0[m] = 0;
        for (i = 0; i < 3; i++) {
            short *member;
            vars->unk_B4[i] = D_001DCF18_sda[i];
            member = (short *)moby_group_member_lists[vars->unk_A8[i]];
            while ((vars->unk_A8[i] & 0xFF) != 0xFF && moby_group_last_index >= vars->unk_A8[i] && member != 0 &&
                   (member[-1] >= 0 || member == (short *)moby_group_member_lists[vars->unk_A8[i]])) {
                u8 *member_moby = moby_array + ((*(u16 *)member & 0x7FFF) << 8);
                if (member_moby == 0) break;
                member++;
                *(void **)challenge_enemy_record(member_moby) = self;
            }
        }
        if (story_flags[0xE3] != 0) {
            s32 stashed_ammo = story_flags[0xE3];
            story_flags[0xE3] = 0;
            item_ammo_22[0] = stashed_ammo - 1;
        }
        vars->unk_E8 = 0;
        vars->unk_F5 = 0;
        vars->unk_FE = 0;
        vars->unk_EC = -1;
        challenge_close_sections((int)self);
        if (point_in_sphere(hero_position, vars->unk_C4) != 0) {
            vr_course_return_to_start(self);
        } else {
            moby_set_state(self, 1, -1);
        }
    }
}
/* localdecomp:end func_L03_0032C918 */

/* localdecomp:start func_L03_0032CBD8 */
extern struct Hero hero;
__asm__(".extern D_001A4BE0, 16");
extern u8 challenge_table[];
extern s32 play_time_ticks;
__asm__(".extern D_001D4C38_sda, 4");
extern s32 D_L03_001D7C20;
__asm__(".extern D_L03_001D7C20, 16");
extern s32 D_L03_001DFA98;

typedef struct {
    /* 0x00 */ u8 pad_00[0x18];
    /* 0x18 */ s32 unk_18;
} VrCourseInitCourse;

__asm__(".extern D_L03_001DFA98, 16");
void vr_course_camera_update(void *a);
s32 class_sound_play(s32 a, s32 b, void *c, s32 d);
void challenge_l03_hud_update(struct Moby *a);
s32 timer_tick(void *a);
void vr_course_finish(struct Moby *a);
void message_slot_show(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g);
void hero_item_request(s32 a);
s32 challenge_out_of_ammo(void *a, s32 b);
void draw_callback2_add(void *a, void *b);
void challenge_draw_scrolling_plane(void *a);
s32 vr_course_is_running(void *a);
void font_color_codes_on_level(void);

/* Per-frame work of the course controller: the countdown with a beep in each of the last five
   seconds (50 frames a second), ending the course when it runs out, holding the course's forced
   item in the hero's hands, and drawing. */
void vr_course_frame_update(struct Moby *moby) {
    struct VrCourseVars *vars = moby->pvar;
    s32 frames_left, seconds_left, frame_remainder;
    vr_course_camera_update(moby);
    if ((u8)(moby->state - 5) < 4) {
        frames_left = vars->frames_left;
        if (frames_left != -1) {
            seconds_left = frames_left / 50;
            frame_remainder = frames_left % 50;
            if (frame_remainder == 0) {
                if (seconds_left == 5) class_sound_play(2, 0, moby, 0x1936);
                else if (seconds_left == 4) class_sound_play(3, 0, moby, 0x1936);
                else if (seconds_left == 3) class_sound_play(4, 0, moby, 0x1936);
                else if (seconds_left == 2) class_sound_play(5, 0, moby, 0x1936);
                else if (seconds_left == 1) class_sound_play(6, 0, moby, 0x1936);
                challenge_l03_hud_update(moby);
            }
            if (timer_tick(&vars->frames_left)) {
                vars->sound = class_sound_play(6, 0, moby, 0x1936);
                vars->frames_left = 0x11;
                vr_course_finish(moby);
            }
        }
    }
    if ((u8)(moby->state - 4) < 5) {
        
        VrCourseInitCourse *course = challenge_table + vars->unk_F1 * 0x28;
        if (course->unk_18 != -1) {
            message_slot_show(0, 5, 0, 1, 0, 0, 0);
            if (hero.item_slots[0].moby == 0 || hero.item_slots[0].item != course->unk_18) {
                hero_item_request(course->unk_18);
                hero.unk_28C9 = 0;
            } else {
                hero.unk_28C9 = 1;
            }
            if (challenge_out_of_ammo(moby, course->unk_18)) vr_course_finish(moby);
        }
        hero.pickup_reach = 25.0f;
    }
    if (moby->state >= 2) draw_callback2_add(challenge_draw_scrolling_plane, moby);
    if (vr_course_is_running(moby)) {
        s32 w = play_time_ticks;
        if (vars->unk_F1 < 9) D_L03_001D7C20 = vars->unk_F1; else D_L03_001D7C20 = 9;
        D_L03_001DFA98 = w;
    }
    if (hero.state_type == 0x14 && vars->unk_F5 == 0) {
        vars->unk_F5 = 1;
        font_color_codes_on_level();
    }
}
/* localdecomp:end func_L03_0032CBD8 */
