#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/data_10.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_10.h"
#include "names/levels/shared.h"
#include "names/variants/levels/10_zeldrin_starport/collision/animated_cuboid_platform_update.h"
#include "pvars/shared_hero.h"
#include "pvars/zeldrin_starport.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/zeldrin_starport_records.h"
#include "structs/sound.h"
#include "structs/collision_types.h"
#include "structs/cuboid.h"

/* localdecomp:start func_L10_003587D8 */
typedef struct {
    /* 0x00 */ u8 unk_00[0x30];
    /* 0x30 */ u8 motion_record[0x3C];
    /* 0x6C */ s32 flags;
    /* 0x70 */ vu0_v4 home;
    /* 0x80 */ vu0_v4 homerot;
    /* 0x90 */ s32 end_cuboid;
    /* 0x94 */ f32 travel_frames;
    /* 0x98 */ f32 t;
    /* 0x9C */ s16 new_class;
    /* 0x9E */ u8 start_at_end;
    /* 0x9F */ u8 one_way;
    /* 0xA0 */ s8 start_anim;
    /* 0xA1 */ s8 leave_start_anim;
    /* 0xA2 */ s8 end_anim;
    /* 0xA3 */ s8 leave_end_anim;
    /* 0xA4 */ u8 fired;
    /* 0xA5 */ u8 ride_frames;
    /* 0xA6 */ u8 sound;
    /* 0xA7 */ u8 sound_loops;
    /* 0xA8 */ s32 sound_slot;
} AnimatedCuboidPlatformVars;
extern struct Hero hero;
extern u8 sound_slots_base[];
extern s32 level_chunk_is_current_at(void *);
extern void moby_anim_cut(void *, s32, s32);
extern void moby_set_state(s32, s32, s32);
extern void moby_change_class(void *,s32);
extern Cuboid *cuboids;
extern Cuboid *cuboids_003587D8;
__asm__(".extern D_L10_001DF380, 4");
extern f32 fast_cos(f32);
extern void moby_lerp_to_cuboid(void *,void *,void *,s32,f32);
extern s32 platform_hero_side(struct Moby *);

extern void moby_anim_blend(void *, s32, s32, s32);
extern s32 moby_is_triggered(void *);
extern s32 moby_state_entered(void *);
extern s32 moby_play_sound(s32, s32, void *);
extern void sound_stop(s32);
extern void moby_record_motion(void *, void *, void *, void *);

/* Update for an animated platform that travels between its starting pose and a cuboid's pose. It
   plays a separate animation at each end and when leaving it, starts when triggered, when the
   hero is nearer the other end or after he has stood on it for 8 frames, and records its motion
   each frame so that riders are carried. */
void animated_cuboid_platform_update(struct Moby *moby) {
    struct AnimatedCuboidPlatformVars *pvars = moby->pvar;
    vu0_v4 prev_position, prev_angles, movement;
    s32 anim_ready, hero_at_other_end;

    prev_position = moby->position;
    prev_angles = moby->rotation;
    if (level_chunk_is_current_at(&moby->position) == 0) return;
    if (hero.ground_moby == moby && hero.ground_frames >= 2 && hero.air_frames <= 0) {
        pvars->ride_frames++;
    } else if (hero.ground_moby != moby && pvars->ride_frames != 0) {
        pvars->ride_frames--;
    }
    if (pvars->ride_frames >= 9) pvars->ride_frames = 8;
    /* States: 0 set up, 1 waiting at the start, 2 traveling out, 3 waiting at the far end, 4
       traveling back, 5 finished. */
    switch (moby->state) {
    case 0:
        if (pvars->end_cuboid==-1 && pvars->start_anim==-1) {
            moby->mode_flags|=2;
            moby_set_state(moby,6,-1);
            return;
        }
        pvars->flags |= 1;
        pvars->home = moby->position;
        pvars->homerot = moby->rotation;
        moby_change_class(moby,pvars->new_class);
        pvars->fired = 0;
        if (pvars->start_at_end) {
            if (pvars->end_cuboid!=-1) {
                *(vu0_q *)&moby->position=*(vu0_q *)&cuboids[pvars->end_cuboid].position;
                moby->rotation=cuboids_003587D8[pvars->end_cuboid].angles;
            }
            pvars->unk_98=1.0f;
            if (pvars->end_anim!=-1) moby_anim_cut(moby,pvars->end_anim,0);
            moby_set_state(moby,3,-1);
        } else {
        if (pvars->start_anim != -1) moby_anim_cut(moby, pvars->start_anim, 0);
        pvars->unk_98 = 0.0f;
        moby_set_state((s32)moby, 1, -1);
        }
        break;
    case 1:
        anim_ready = 1;
        if (moby->anim_flags & 2) {
            if (pvars->start_anim != -1) {
                if (moby->cur_seq != pvars->start_anim) moby_anim_blend(moby, pvars->start_anim, 0, 5);
                else *(s32 *)&moby->anim_speed = 0;
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (pvars->start_anim != -1 && moby->prev_seq != pvars->start_anim) anim_ready = 0;
        hero_at_other_end = platform_hero_side(moby) == 0;
        if (anim_ready && pvars->fired == 0) {
            if (moby_is_triggered(moby) != 0 || hero_at_other_end || pvars->ride_frames >= 8) {
                pvars->fired = 1;
                if (pvars->leave_start_anim != -1 && moby->cur_seq != pvars->leave_start_anim) moby_anim_blend(moby, pvars->leave_start_anim, 0, 5);
                moby_set_state((s32)moby, 2, -1);
                break;
            }
        }
        if (moby_is_triggered(moby) == 0 && pvars->ride_frames == 0) pvars->fired = 0;
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (pvars->sound_loops) pvars->sound_slot = moby_play_sound(pvars->sound, 4, moby);
            else moby_play_sound(pvars->sound, 0, moby);
        }
        pvars->unk_98 += 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
        if (pvars->unk_98>1.0f) pvars->unk_98=1.0f;
        moby_lerp_to_cuboid(moby,&pvars->home,&pvars->homerot,pvars->end_cuboid,(1.0f-fast_cos(pvars->unk_98*3.1415927f))*0.5f);
        if (moby->anim_flags & 2) {
            if (pvars->end_anim != -1) {
                if (moby->cur_seq != pvars->end_anim) moby_anim_blend(moby, pvars->end_anim, 0, 5);
                else *(s32 *)&moby->anim_speed = 0;
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (1.0f <= pvars->unk_98) {
            if (pvars->sound_loops) {
                if (pvars->sound_slot != -1) {
                    struct SoundSlot *slot = (struct SoundSlot *)&sound_slots_base[pvars->sound_slot << 7];
                    if (slot->owner == moby && slot->state != 0) sound_stop(pvars->sound_slot);
                }
                pvars->sound_slot = -1;
            }
            pvars->unk_98 = 1.0f;
            if (pvars->one_way) moby_set_state((s32)moby,5,-1);
            else moby_set_state((s32)moby, 3, -1);
        }
        break;
    case 3:
        anim_ready = 1;
        if (moby->anim_flags & 2) {
            if (pvars->end_anim != -1) {
                if (moby->cur_seq != pvars->end_anim) moby_anim_blend(moby, pvars->end_anim, 0, 5);
                else *(s32 *)&moby->anim_speed = 0;
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (pvars->end_anim != -1 && moby->prev_seq != pvars->end_anim) anim_ready = 0;
        hero_at_other_end = platform_hero_side(moby) == 1;
        if (anim_ready && pvars->fired == 0) {
            if (moby_is_triggered(moby) != 0 || hero_at_other_end || pvars->ride_frames >= 8) {
                pvars->fired = 1;
                if (pvars->leave_end_anim != -1 && moby->cur_seq != pvars->leave_end_anim) moby_anim_blend(moby, pvars->leave_end_anim, 0, 5);
                moby_set_state((s32)moby, 4, -1);
                break;
            }
        }
        if (moby_is_triggered(moby) == 0 && pvars->ride_frames == 0) pvars->fired = 0;
        break;
    case 4:
        if (moby_state_entered(moby) != 0) {
            if (pvars->sound_loops) pvars->sound_slot = moby_play_sound(pvars->sound, 4, moby);
            else moby_play_sound(pvars->sound, 0, moby);
        }
        pvars->unk_98 -= 1.0f / ((pvars->travel_frames * 5.0f + 2.0f) / 6.0f);
        if (pvars->unk_98<0.0f) pvars->unk_98=0.0f;
        moby_lerp_to_cuboid(moby,&pvars->home,&pvars->homerot,pvars->end_cuboid,(1.0f-fast_cos(pvars->unk_98*3.1415927f))*0.5f);
        if (moby->anim_flags & 2) {
            if (pvars->start_anim != -1) {
                if (moby->cur_seq != pvars->start_anim) moby_anim_blend(moby, pvars->start_anim, 0, 5);
                else *(s32 *)&moby->anim_speed = 0;
            } else {
                *(s32 *)&moby->anim_speed = 0;
            }
        }
        if (pvars->unk_98 <= 0.0f) {
            if (pvars->sound_loops) {
                if (pvars->sound_slot != -1) {
                    struct SoundSlot *slot = (struct SoundSlot *)&sound_slots_base[pvars->sound_slot << 7];
                    if (slot->owner == moby && slot->state != 0) sound_stop(pvars->sound_slot);
                }
                pvars->sound_slot = -1;
            }
            pvars->unk_98 = 0.0f;
            if (pvars->one_way) moby_set_state((s32)moby,5,-1);
            else moby_set_state((s32)moby, 1, -1);
        }
        break;
    case 5:
        moby->mode_flags |= 2;
        break;
    }
    if (moby->state < 5) {
        vec_sub_ba(&movement, &moby->position, &prev_position);
        moby_record_motion(&pvars->unk_00[48], &movement, &prev_angles, &moby->rotation);
    }
}
/* localdecomp:end func_L10_003587D8 */

/* localdecomp:start func_L10_00358F48 */
extern u8 hero_position[];
extern void lift_init(struct Moby *);
extern int lift_group_cleared(struct Moby *);
extern s32 point_in_cuboid(void *, s32, s32);

/* Update for a lift with a rise of 5 units. It rises when the hero enters one cuboid and sinks
   when he enters another; a lift of mode 1 whose moby group is not yet empty stays usable after
   reaching the top, otherwise it stays up for good. */
void lift_update(struct Moby *moby) {
    struct LiftL10Vars *pvars = moby->pvar;
    struct SoundSlot *slot;
    s32 sound_slot_index;
    f32 bottom_height;

    lift_init(moby);
    /* States: 1 waiting at the bottom, 2 rising, 3 waiting at the top, 4 sinking, 5 called back
       down, 6 finished. */
    switch (moby->state) {
    case 1:
        if (pvars->raise_cuboid != -1 && point_in_cuboid(hero_position, pvars->raise_cuboid, 0) != 0) {
            moby->state = 2;
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
        break;
    case 2:
        moby->position.z += 0.036000002f;
        if (pvars->top_height <= moby->position.z) {
            sound_slot_index = pvars->sound_slot;
            if (sound_slot_index != -1) {
                slot = (sound_slots_base + (sound_slot_index << 7));
                if (slot->owner == moby && slot->state != 0) {
                    sound_stop(sound_slot_index);
                }
            }
            pvars->sound_slot = -1;
            moby->position.z = pvars->top_height;
            if (pvars->mode == 1 && lift_group_cleared(moby) == 0) {
                moby->state = 3;
            } else {
                moby->state = 6;
            }
        }
        break;
    case 3:
        if (pvars->lower_cuboid != -1 && point_in_cuboid(hero_position, pvars->lower_cuboid, 0) != 0) {
            moby->state = 4;
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
        break;
    case 4:
        if (point_in_cuboid(hero_position, pvars->raise_cuboid, 0) != 0) {
            moby->state = 2;
            break;
        }
        moby->position.z -= 0.036000002f;
        if (moby->position.z <= pvars->top_height - 5.0f) {
            sound_slot_index = pvars->sound_slot;
            if (sound_slot_index != -1) {
                slot = (sound_slots_base + (sound_slot_index << 7));
                if (slot->owner == moby && slot->state != 0) {
                    sound_stop(sound_slot_index);
                }
            }
            bottom_height = pvars->top_height - 5.0f;
            pvars->sound_slot = -1;
            moby->state = 5;
            moby->position.z = bottom_height;
        }
        break;
    case 5:
        if (lift_group_cleared(moby) != 0 || point_in_cuboid(hero_position, pvars->raise_cuboid, 0) != 0) {
            moby->state = 2;
            pvars->sound_slot = moby_play_sound(0, 4, moby);
        }
        break;
    case 6:
        moby->mode_flags |= 2;
        break;
    }
}
/* localdecomp:end func_L10_00358F48 */

/* localdecomp:start func_L10_003591B0 */
/* Sets up the lift on its first update: the top height is 5 units above where it stands. A lift
   of mode 2 goes to state 5, the others to state 1. */
void lift_init(struct Moby *moby) {
    struct LiftL10Vars *pvars;

    pvars = moby->pvar;
    if ((moby->state) == 0) {
        pvars->top_height = (f32) ((moby->position.z) + 5.0f);
        if ((pvars->mode) == 2) {
            moby->state = 5U;
            return;
        }
        moby->state = 1U;
    }
}
/* localdecomp:end func_L10_003591B0 */

/* localdecomp:start func_L10_003591F8 */
extern int moby_group_count(int, int, int);
/* Returns 1 if the lift has a moby group (pvars+0x10) and that group has no members left. */
int lift_group_cleared(struct Moby *moby) {
    struct LiftL10Vars *pvars = moby->pvar;
    int group = pvars->group;
    if (group != -1) return moby_group_count(group, -1, 0) == 0;
    return 0;
}
/* localdecomp:end func_L10_003591F8 */

/* localdecomp:start func_L10_00359238 */
extern u8 *moby_array;
extern void linked_breakable_init(struct Moby *);
extern void vec_set_length(void *, void *, f32);
extern void crate_debris_spawn(void *, s32, void *, s32, s32, s32, s32, s32, s32, s32,
                          f32, f32, f32, f32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void moby_remove(void *);

/* Update for an object tied to another moby (index at pvars+0). Once that moby is gone, this one
   breaks: it plays a sound, throws debris, drops bolts and deletes itself. */
void linked_breakable_update(struct Moby *moby) {
    struct LinkedBreakableVars *pvars = moby->pvar;
    vu0_v4 debris_velocity;
    s32 linked_index;

    linked_breakable_init(moby);
    switch (moby->state) {
    case 1:
        linked_index = pvars->linked_index;
        if (linked_index != -1 && *(moby_array + (linked_index << 8) + 0x20) >= 0xFD) {
            moby_set_state((s32)moby, 2, -1);
        }
        break;
    case 2:
        vec_set_length(&debris_velocity, moby->matrix, 0.10000001f);
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 0x3F, &debris_velocity, 0xFF, 0xB4, 0, 0, 0x23, 0, 3, 3.0f, 6.0f,
                          3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
        break;
    }
}
/* localdecomp:end func_L10_00359238 */

/* localdecomp:start func_L10_00359368 */
void moby_set_state(s32, s32, s32);
/* Moves a newly spawned moby from state 0 to state 1. */
void linked_breakable_init(struct Moby *moby) {
    if ((moby->state) == 0) {
        moby_set_state((s32) moby, 1, -1);
    }
}
/* localdecomp:end func_L10_00359368 */
