#include "common.h"
#include "names/levels/data_04.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_04.h"
#include "names/levels/shared.h"
#include "names/levels/single/d_l04_001dfd9c.h"
#include "names/levels/single/d_l04_001dfdd8.h"
#include "names/levels/single/d_l04_0021c9a0.h"

/* localdecomp:start func_L04_003D0968 */
typedef struct TurretChainNodeVars TurretChainNodeVars;
typedef struct {
    u8 pad0[0x20];
    u8 state;
    u8 pad21[0x68 - 0x21];
    TurretChainNodeVars *vars;
    u8 pad6C[0x78 - 0x6C];
    s32 color;
    u8 pad7C[0x90 - 0x7C];
    s32 w90;
} TurretChainNodeMoby;
struct TurretChainNodeVars {
    u8 pad0[0x40];
    f32 f40;
    u8 pad44[0x70 - 0x44];
    s32 w70;
    u8 pad74[0x90 - 0x74];
    s32 w90;
    TurretChainNodeMoby *p94;
    u8 pad98[0x9C - 0x98];
    TurretChainNodeMoby *p9C;
    void *pA0;
    s32 wA4;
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
extern s32 turret_chain_node_init(TurretChainNodeMoby *, TurretChainNodeVars *);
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
void turret_chain_node_update(TurretChainNodeMoby *moby) {
    TurretChainNodeVars *pvars = moby->vars;
    TurretChainNodeVars *control_pvars;

    if (moby->state == 0 && turret_chain_node_init(moby, pvars) == 0) {
        return;
    }
    switch (moby->state) {
    case 1:
        if (moby_state_entered(moby) != 0) {
            moby->color = turret_chain_node_idle_colour;
            if (pvars->w90 == -1) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 2:
        if (moby_state_entered(moby) != 0) {
            if (pvars->w90 == -2) {
                moby_set_state(moby, 3, -1);
            }
            if (pvars->p9C != 0) {
                pvars->p9C->state = 7;
            }
        }
        if (frame_counter % turret_chain_node_pulse_interval != 0) {
            break;
        }
        if (pvars->p9C == 0) {
            break;
        }
        moby->color = colour_lerp(turret_chain_node_pulse_colour_a, turret_chain_node_pulse_colour_b, rand_range(0.0f, 1.0f));
        control_pvars = pvars->p9C->vars;
        if (control_pvars->f40 > 0.0f) {
            s32 full_color = colour_lerp(turret_chain_node_progress_colour_a, turret_chain_node_progress_colour_b, rand_range(0.0f, 1.0f));
            moby->color = colour_lerp(moby->color, full_color, control_pvars->f40);
            if (control_pvars->f40 == 1.0f) {
                moby_set_state(moby, 3, -1);
            }
        }
        break;
    case 3:
        if (moby_state_entered(moby) != 0) {
            if (pvars->w70 != 0) {
                ((Fn_003D0968 *)class_vtable_get_kind0(6625, 108))[2](moby, 1);
            } else {
                moby_set_triggered(moby, 1);
            }
            if (pvars->pA0 != 0) {
                moby_change_to_state_2(pvars->pA0);
            }
            if (pvars->p94 != 0) {
                if (pvars->p94->w90 == -2) {
                    moby_set_state(pvars->p94, 3, -1);
                } else {
                    moby_set_state(pvars->p94, 2, -1);
                }
            }
        }
        if (sound_slot_active_for_moby(moby, pvars->wA4) == 0) {
            pvars->wA4 = moby_play_sound(0, 4, moby);
        }
        if (frame_counter % turret_chain_node_done_interval == 0) {
            moby->color = colour_lerp(turret_chain_node_done_colour_a, turret_chain_node_done_colour_b, rand_range(0.0f, 1.0f));
        }
        if (pvars->p94 != 0) {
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
extern void moby_set_triggered(void *, s32);
extern Fn_L04_003D0C40 *class_vtable_get_kind0(s32, s32);
extern void moby_sounds_stop(void *, s32);
extern u8 *moby_spawn(s32, s32);
extern void vec_rotate_by_matrix(void *, void *, void *);
extern void mat3_from_euler_vu0(void *, void *);
extern void moby_update_bounds(void *);
extern f32 angle_add(f32, f32);
extern u8 *auto_turret_spawn(void *, vu0_v4 *, vu0_v4 *, s32, s32, f32, f32, f32);
extern void moby_set_state(void *, s32, s32);

/* Initializes a chain node: finds the next node in its moby group, then, unless it is an end
   marker (-1 or -2), spawns its control object (class 0xB57) and an automatic turret. Returns 0
   if class 0x19E1's handler takes over, else 1. */
s32 turret_chain_node_init(TurretChainNodeMoby *node, TurretChainNodeVars *node_pvars) {
    u8 *moby = (u8 *)node;
    u8 *pvars = (u8 *)node_pvars;
    u16 *member;
    u8 *other;
    u8 *moby_class;
    u8 *control_pvars;
    vu0_v4 turret_pos;
    vu0_v4 turret_angles;

    moby_set_triggered(moby, 0);
    pvars[0x38] = 1;
    *(s32 *)(pvars + 0xA4) = -1;
    if (*(s32 *)(pvars + 0x70) > 0) {
        Fn_L04_003D0C40 *handler = class_vtable_get_kind0(0x19E1, 0x6C);
        *(s32 *)(pvars + 0x70) = -1;
        pvars[0x7E] = 4;
        handler[0](moby);
        return 0;
    found2:
        *(u8 **)(pvars + 0x94) = other;
        goto test3;
    found13:
        *(u8 **)(pvars + 0x94) = other;
        goto join;
    }
    *(u8 **)(pvars + 0x94) = 0;
    /* Dead store: e is set again before any read, and flow deletes it with its test. gcse needs the
       test: it is the first QImode load of m[0x21], so that load takes the lowest index in gcse's
       expression table (dumps -da: index 2, before hi(`moby_group_table`) and ze(m[0x21])). PRE inserts
       its copies at the end of each search's setup in index order, so retail's QI, hi, ze, and cse2
       then reads the QImode copy from the setup's lbu (memory_extend_rtx), not from the ze copy.
       Without it 16 differences. Precedent: `shock_blaster_update` (#254, dead initialisers that size
       gcse's expression table), `shuttle_fly_path`. */
    /* FAKEMATCH: dead store; its QImode read of m[0x21] orders gcse's PRE copies as retail. */
    if (moby[0x21] == 0xFF) {
        other = 0;
    }
    if (*(s32 *)(pvars + 0x90) == -1) {
        member = moby_group_table[moby[0x21]];
        /* do { } while (0) as in rac2 src/game/0034CEA0-menu-g8.c: cse1 needs its loop-end note. After
           `goto join` the note sits between the barrier and the else-if's label, so
           cse_end_of_basic_block does not follow the -1 test's branch into the else-if test. That
           test then reloads +0x90, as retail does, and gcse copies the load to $t2 for the second
           search. A plain while with a fall-through end gives 28. */
        /* FAKEMATCH: do { } while (0) group; stops cse1 following the -1 test into the else-if. */
        do {
            while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_group_table[moby[0x21]])) {
                other = moby_array + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (*(s32 *)(*(u8 **)(other + 0x68) + 0x90) == 1) {
                    goto found13;
                }
                member++;
            }
            goto join;
        } while (0);
    } else if (*(s32 *)(pvars + 0x90) >= -1) {
        member = moby_group_table[moby[0x21]];
        while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
               ((s16)member[-1] >= 0 || member == moby_group_table[moby[0x21]])) {
            other = moby_array + ((*member & 0x7FFF) << 8);
            if (other == 0) {
                break;
            }
            if (*(s32 *)(*(u8 **)(other + 0x68) + 0x90) == *(s32 *)(pvars + 0x90) + 1) {
                goto found2;
            }
            member++;
        }
    test3:
        if (*(u8 **)(pvars + 0x94) == 0) {
            member = moby_group_table[moby[0x21]];
            while (moby[0x21] != 0xFF && moby[0x21] <= moby_group_last_index && member != 0 &&
                   ((s16)member[-1] >= 0 || member == moby_group_table[moby[0x21]])) {
                other = moby_array + ((*member & 0x7FFF) << 8);
                if (other == 0) {
                    break;
                }
                if (*(s32 *)(*(u8 **)(other + 0x68) + 0x90) == -2) {
                    goto found13;
                }
                member++;
            }
        }
    }
join:
    if (*(s32 *)(pvars + 0x90) == -2 || *(s32 *)(pvars + 0x90) == -1) {
        *(u16 *)(moby + 0x34) = (*(u16 *)(moby + 0x34) | 0x41) & ~0x1000;
        *(s32 *)(moby + 0x98) = 0;
        moby_sounds_stop(moby, 1);
        *(u8 **)(pvars + 0x9C) = 0;
        *(u8 **)(pvars + 0xA0) = 0;
    } else {
        moby_class = *(u8 **)(moby + 0x24);
        *(u16 *)(moby + 0x34) &= ~0x41;
        *(u16 *)(moby + 0x34) |= *(u16 *)(moby_class + 0x44) & 0x1000;
        *(s32 *)(moby + 0x98) = *(s32 *)(moby_class + 0x10);
        *(u8 **)(pvars + 0x9C) = moby_spawn(0xB57, 0xA0);
        (*(u8 **)(pvars + 0x9C))[0x30] = moby[0x30];
        *(u16 *)(*(u8 **)(pvars + 0x9C) + 0x32) = *(u16 *)(moby + 0x32);
        control_pvars = *(u8 **)(*(u8 **)(pvars + 0x9C) + 0x68);
        *(s32 *)(control_pvars + 0x60) = *(s32 *)(pvars + 0x98);
        *(f32 *)(control_pvars + 0x68) = 1.0f;
        *(s32 *)(control_pvars + 0x74) = -1;
        *(s32 *)(control_pvars + 0x90) = -1;
        *(f32 *)(control_pvars + 0x70) = 3.5f;
        *(s32 *)(control_pvars + 0x6C) = 0;
        vec_rotate_by_matrix(*(u8 **)(pvars + 0x9C) + 0x10, &turret_chain_node_control_offset, moby + 0xC0);
        vec_add_ba(*(u8 **)(pvars + 0x9C) + 0x10, *(u8 **)(pvars + 0x9C) + 0x10, moby + 0x10);
        *(vu0_q *)(*(u8 **)(pvars + 0x9C) + 0xF0) = *(vu0_q *)(moby + 0xF0);
        mat3_from_euler_vu0(*(u8 **)(pvars + 0x9C) + 0xC0, *(u8 **)(pvars + 0x9C) + 0xF0);
        *(f32 *)(control_pvars + 0x7C) = *(f32 *)(*(u8 **)(pvars + 0x9C) + 0x18);
        *(s32 *)(control_pvars + 0x40) = 0;
        moby_set_triggered(*(u8 **)(pvars + 0x9C), 0);
        (*(u8 **)(pvars + 0x9C))[0x20] = 6;
        moby_update_bounds(*(u8 **)(pvars + 0x9C));
        vec_rotate_by_matrix(&turret_pos, &turret_chain_node_turret_offset, moby + 0xC0);
        vec_add_ab(&turret_pos, &turret_pos, moby + 0x10);
        *(vu0_q *)&turret_angles = *(vu0_q *)(moby + 0xF0);
        turret_angles.z = angle_add(turret_angles.z, 3.14159274f);
        *(u8 **)(pvars + 0xA0) = auto_turret_spawn(moby, &turret_pos, &turret_angles, *(s32 *)(pvars + 0x80), *(s32 *)(pvars + 0x88),
                                               *(f32 *)(pvars + 0x84), *(f32 *)(pvars + 0x8C), pvars[0x44]);
        (*(u8 **)(pvars + 0xA0))[0x30] = moby[0x30];
        *(u16 *)(*(u8 **)(pvars + 0xA0) + 0x32) = *(u16 *)(moby + 0x32);
        moby_update_bounds(*(u8 **)(pvars + 0xA0));
    }
    if (*(s32 *)(pvars + 0x90) == -3) {
        moby_set_state(moby, 2, -1);
    } else {
        moby_set_state(moby, 1, -1);
    }
    return 1;
}
/* localdecomp:end func_L04_003D0C40 */
