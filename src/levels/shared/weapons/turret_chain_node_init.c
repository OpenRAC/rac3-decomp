#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"
#include "pvars/shared_effects.h"
#include "structs/moby.h"
#include "structs/shared_weapons_records.h"

/* localdecomp:start func_L04_003D0968 */
typedef struct TurretChainNodeVars TurretChainNodeVars;
struct TurretChainNodeVars {
    u8 pad0[0x40];
    f32 unk_40;
    u8 pad44[0x70 - 0x44];
    s32 unk_70;
    u8 pad74[0x90 - 0x74];
    s32 unk_90;
    struct Moby *moby;
    u8 pad98[0x9C - 0x98];
    struct Moby *unk_9C;
    void *moby2;
    s32 unk_A4;
};
typedef void (*Fn_003D0968)(void *, s32);

extern s32 frame_counter;
extern s32 turret_chain_node_idle_colour; __asm__(".extern D_L04_001DEAE0, 4");
extern s32 turret_chain_node_pulse_colour_a; __asm__(".extern D_L04_001DEAE4, 4");
extern s32 turret_chain_node_pulse_colour_b; __asm__(".extern D_L04_001DEAE8, 4");
extern s32 turret_chain_node_pulse_interval; __asm__(".extern D_L04_001DEAEC, 4");
extern s32 turret_chain_node_progress_colour_a; __asm__(".extern D_L04_001DEAF0, 4");
extern s32 turret_chain_node_progress_colour_b; __asm__(".extern D_L04_001DEAF4, 4");
extern s32 turret_chain_node_done_colour_a; __asm__(".extern D_L04_001DEAF8, 4");
extern s32 turret_chain_node_done_colour_b; __asm__(".extern D_L04_001DEAFC, 4");
extern s32 turret_chain_node_done_interval; __asm__(".extern D_L04_001DEB00, 4");
extern s32 turret_chain_node_init(struct Moby *, TurretChainNodeVars *);
extern s32 moby_state_entered(void *);
extern void moby_set_state(void *, s32, s32);
extern f32 rand_range(f32, f32);
extern s32 colour_lerp(s32, s32, f32);
extern void (**class_vtable_get_kind0(s32, s32))(u8 *);
extern void moby_set_triggered(void *, s32);
extern void moby_change_to_state_2(void *);
extern s32 sound_slot_active_for_moby(void *, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void draw_callback_add(void *, void *);
extern void turret_chain_node_beam_draw();

/* Update for one node of an ordered chain (pvar +0x90 is its place in it): waits its turn,
   watches its control object's progress, and once complete signals its neighbors, loops a sound
   and draws a beam to the next node. */
void turret_chain_node_update(struct Moby *moby) {
    TurretChainNodeVars *pvars = *(struct TurretChainNodeVars **)&moby->pvar;
    TurretChainNodeVars *control_pvars;

    if (moby->state == 0 && turret_chain_node_init(moby, pvars) == 0) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->glow_color = turret_chain_node_idle_colour;
            if (pvars->unk_90 == -1) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (pvars->unk_90 == -2) {
                moby_set_state(moby, 3, -1);
            }
            if (pvars->unk_9C != 0) {
                pvars->unk_9C->state = 7;
            }
        }
        if (frame_counter % turret_chain_node_pulse_interval != 0) {
            break;
        }
        if (pvars->unk_9C == 0) {
            break;
        }
        moby->glow_color = colour_lerp(turret_chain_node_pulse_colour_a, turret_chain_node_pulse_colour_b, rand_range(0.0f, 1.0f));
        control_pvars = *(struct TurretChainNodeVars **)&pvars->unk_9C->pvar;
        if (control_pvars->unk_40 > 0.0f) {
            s32 full_color = colour_lerp(turret_chain_node_progress_colour_a, turret_chain_node_progress_colour_b, rand_range(0.0f, 1.0f));
            moby->glow_color = colour_lerp(moby->glow_color, full_color, control_pvars->unk_40);
            if (control_pvars->unk_40 == 1.0f) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (pvars->unk_70 != 0) {
                ((Fn_003D0968 *)class_vtable_get_kind0(6625, 108))[2](moby, 1);
            } else {
                moby_set_triggered(moby, 1);
            }
            if (pvars->moby2 != 0) {
                moby_change_to_state_2(pvars->moby2);
            }
            if (pvars->moby != 0) {
                if (*(s32 *)&pvars->moby->guber == -2) {
                    moby_set_state(pvars->moby, 3, -1);
                } else {
                    moby_set_state(pvars->moby, 2, -1);
                }
            }
        }
        if (sound_slot_active_for_moby(moby, pvars->unk_A4) == 0) {
            pvars->unk_A4 = moby_play_sound(0, 4, moby);
        }
        if (frame_counter % turret_chain_node_done_interval == 0) {
            moby->glow_color = colour_lerp(turret_chain_node_done_colour_a, turret_chain_node_done_colour_b, rand_range(0.0f, 1.0f));
        }
        if (pvars->moby != 0) {
            draw_callback_add(turret_chain_node_beam_draw, moby);
        }
        break;
    }
}
/* localdecomp:end func_L04_003D0968 */

/* localdecomp:start func_L04_003D0C40 */
#include "vu0.h"

extern u16 *moby_group_table[];
__asm__(".extern D_L04_001DFD9C, 16");
extern u8 *moby_array;
__asm__(".extern D_L04_001DFDD8, 4");
extern s32 moby_group_last_index;
__asm__(".extern D_L04_001DEB10, 4");
extern f32 turret_chain_node_control_offset;
__asm__(".extern D_L04_001DEB20, 4");
extern f32 turret_chain_node_turret_offset;
typedef void (*Fn_L04_003D0C40)(u8 *);
extern Fn_L04_003D0C40 *class_vtable_get_kind0(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern u8 *moby_spawn(s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_update_bounds(void *);
extern f32 angle_add(f32, f32);
extern u8 *auto_turret_spawn(void *, vu0_v4 *, vu0_v4 *, s32, s32, f32, f32, f32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x90];
    /* 0x90 */ s32 unk_90;
} TurretChainNodeInitVars;

typedef struct {
    /* 0x00 */ u8 pad_00[0xF0];
    /* 0xF0 */ vu0_q unk_F0;
} TurretChainNodeInitUnk9C;

typedef struct {
    /* 0x00 */ u8 pad_00[0x32];
    /* 0x32 */ u16 draw_dist;
} TurretChainNodeInitUnkA0;


/* Initializes a chain node: finds the next node in its moby group, then, unless it is an end
   marker (-1 or -2), spawns its control object (class 0xB57) and an automatic turret. Returns 0
   if class 0x19E1's handler takes over, else 1. */
s32 turret_chain_node_init(struct Moby *node, TurretChainNodeVars *node_pvars) {
    struct Moby *moby = (struct Moby *)node;
    struct TurretVars *pvars = (struct TurretVars *)node_pvars;
    u16 *member;
    struct Moby *other;
    struct MobyClass *moby_class;
    struct TurretChainNodeControlVars *control_pvars;
    vu0_v4 turret_pos;
    vu0_v4 turret_angles;

    moby_set_triggered(moby, 0);
    pvars->unk_36[2] = 1;
    *(s32 *)pvars->unk_A4 = -1;
    if (pvars->unk_70 > 0) {
        Fn_L04_003D0C40 *handler = class_vtable_get_kind0(0x19E1, 0x6C);
        pvars->unk_70 = -1;
        pvars->unk_7E = 4;
        handler[0](moby);
        return 0;
    found2:
        pvars->unk_94 = other;
        goto test3;
    found13:
        pvars->unk_94 = other;
        goto join;
    }
    pvars->unk_94 = 0;
    /* Dead store: e is set again before any read, and flow deletes it with its test. gcse needs the
       test: it is the first QImode load of m[0x21], so that load takes the lowest index in gcse's
       expression table (dumps -da: index 2, before hi(`moby_group_table`) and ze(m[0x21])). PRE inserts
       its copies at the end of each search's setup in index order, so retail's QI, hi, ze, and cse2
       then reads the QImode copy from the setup's lbu (memory_extend_rtx), not from the ze copy.
       Without it 16 differences. Precedent: `shock_blaster_update` (#254, dead initialisers that size
       gcse's expression table), `shuttle_fly_path`. */
    /* FAKEMATCH: dead store; its QImode read of m[0x21] orders gcse's PRE copies as retail. */
    if (moby->group == 0xFF) {
        other = 0;
    }
    if (*(s32 *)pvars->unk_90 == -1) {
        member = moby_group_table[moby->group];
        /* do { } while (0) as in rac2 src/game/0034CEA0-menu-g8.c: cse1 needs its loop-end note. After
           `goto join` the note sits between the barrier and the else-if's label, so
           cse_end_of_basic_block does not follow the -1 test's branch into the else-if test. That
           test then reloads +0x90, as retail does, and gcse copies the load to $t2 for the second
           search. A plain while with a fall-through end gives 28. */
        /* FAKEMATCH: do { } while (0) group; stops cse1 following the -1 test into the else-if. */
        do {
            while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_group_table[moby->group])) {
                other = moby_array + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (((TurretChainNodeInitVars *)other->pvar)->unk_90 == 1) {
                    goto found13;
                }
                member++;
            }
            goto join;
        } while (0);
    } else if (*(s32 *)pvars->unk_90 >= -1) {
        member = moby_group_table[moby->group];
        while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
               ((s16)member[-1] >= 0 || member == moby_group_table[moby->group])) {
            other = moby_array + ((*member & 0x7FFF) << 8);
            if (other == 0) {
                break;
            }
            if (((TurretChainNodeInitVars *)other->pvar)->unk_90 == *(s32 *)pvars->unk_90 + 1) {
                goto found2;
            }
            member++;
        }
    test3:
        if (pvars->unk_94 == 0) {
            member = moby_group_table[moby->group];
            while (moby->group != 0xFF && moby->group <= moby_group_last_index && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_group_table[moby->group])) {
                other = moby_array + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (((TurretChainNodeInitVars *)other->pvar)->unk_90 == -2) {
                    goto found13;
                }
                member++;
            }
        }
    }
join:
    if (*(s32 *)pvars->unk_90 == -2 || *(s32 *)pvars->unk_90 == -1) {
        moby->mode_flags = (moby->mode_flags | 0x41) & ~0x1000;
        moby->collision = 0;
        moby_sounds_stop(moby, 1);
        *(u8 **)pvars->unk_9C = 0;
        *(u8 **)&pvars->unk_A0 = 0;
    } else {
        moby_class = (struct MobyClass *)moby->pclass;
        moby->mode_flags &= ~0x41;
        moby->mode_flags |= moby_class->mode_flags & 0x1000;
        moby->collision = moby_class->collision;
        *(u8 **)pvars->unk_9C = moby_spawn(0xB57, 0xA0);
        (*(u8 **)pvars->unk_9C)[0x30] = moby->update_dist;
        ((struct TurretChainNodeRecord2 *)*(u8 **)pvars->unk_9C)->draw_dist = (u16)moby->draw_dist;
        control_pvars = ((struct TurretChainNodeRecord2 *)*(u8 **)pvars->unk_9C)->control_pvars;
        control_pvars->unk_60 = pvars->timer_98;
        control_pvars->unk_68 = 1.0f;
        control_pvars->unk_74 = -1;
        control_pvars->unk_90 = -1;
        control_pvars->unk_70 = 3.5f;
        control_pvars->unk_6C = 0;
        vec_rotate_by_matrix(*(u8 **)pvars->unk_9C + 0x10, &turret_chain_node_control_offset, moby->matrix);
        vec_add_ba(*(u8 **)pvars->unk_9C + 0x10, *(u8 **)pvars->unk_9C + 0x10, &moby->position);
        ((TurretChainNodeInitUnk9C *)(*(u8 **)pvars->unk_9C))->unk_F0 = *(vu0_q *)&moby->rotation;
        mat3_from_euler_vu0(*(u8 **)pvars->unk_9C + 0xC0, *(u8 **)pvars->unk_9C + 0xF0);
        control_pvars->unk_7C = ((struct TurretChainNodeRecord2 *)*(u8 **)pvars->unk_9C)->unk_18;
        control_pvars->unk_40 = 0;
        moby_set_triggered(*(u8 **)pvars->unk_9C, 0);
        (*(u8 **)pvars->unk_9C)[0x20] = 6;
        moby_update_bounds(*(u8 **)pvars->unk_9C);
        vec_rotate_by_matrix(&turret_pos, &turret_chain_node_turret_offset, moby->matrix);
        vec_add_ab(&turret_pos, &turret_pos, &moby->position);
        turret_angles = moby->rotation;
        turret_angles.z = angle_add(turret_angles.z, 3.14159274f);
        *(u8 **)&pvars->unk_A0 = auto_turret_spawn(moby, &turret_pos, &turret_angles, *(s32 *)&pvars->unk_80, *(s32 *)&pvars->angle,
                                               *(f32 *)pvars->unk_84, pvars->unk_8C, pvars->velocity);
        (*(u8 **)&pvars->unk_A0)[0x30] = moby->update_dist;
        ((TurretChainNodeInitUnkA0 *)(*(u8 **)&pvars->unk_A0))->draw_dist = (u16)moby->draw_dist;
        moby_update_bounds(*(u8 **)&pvars->unk_A0);
    }
    if (*(s32 *)pvars->unk_90 == -3) {
        moby_set_state(moby, 2, -1);
    } else {
        moby_set_state(moby, 1, -1);
    }
    return 1;
}
/* localdecomp:end func_L04_003D0C40 */
