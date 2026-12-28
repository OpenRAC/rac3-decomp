#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_05.h"
#include "names/us/levels/shared.h"
#include "vu0.h"
#include "structs/moby.h"

/* localdecomp:start func_L05_0032A4B0 */
typedef struct {
    s32 ids[5];
    s32 cuboid_id;
    u8 standing_mask;
    u8 finished_mask;
    u8 pad1A[6];
    vu0_v4 velocity;
    vu0_v4 spin_axis;
} TopplingStructureVars;

extern struct Moby *D_001DFC1C_sda;
__asm__(".extern D_001DFC1C_sda, 4");
extern u8 *D_001DFD00_sda;
__asm__(".extern D_001DFD00_sda, 4");
extern vu0_v4 camera_position_l05_us;
extern void toppling_structure_init(void *);
extern s32 moby_is_triggered(void *);
extern void toppling_structure_segment_burst_us(void *);
extern void moby_set_triggered(void *, s32);
extern void moby_play_sound_us(s32, s32, void *);
extern void moby_set_state(void *, s32, s32);
extern s32 moby_state_entered(void *);
extern void vec_set_length_us(void *, void *, f32);
extern f32 vec3_dot_us(void *, void *);
extern void vec3_cross_us(void *, void *, void *);
extern void toppling_piece_move(void *, void *, void *, f32);
extern void toppling_piece_burst(void *, void *, s32);
extern void moby_remove_us(void *);

/* Steps a moby's state machine: state 1 wakes five linked child mobies and moves to state 2; state
 * 2 turns toward the hero when it is in front, using vec_set_length and cross products. */
void toppling_structure_update_us(struct Moby *a) {
    TopplingStructureVars *s;
    vu0_v4 w0;
    vu0_v4 w10;
    vu0_v4 w20;
    vu0_v4 w30;
    u8 *ent;
    struct Moby *child;
    f32 k;
    s32 i;
    s32 j;

    s = a->pvar;
    toppling_structure_init(a);
    switch (a->state) {
    case 0:
        break;
    case 1:
        if (moby_is_triggered(a) != 0) {
            for (i = 0; i < 5; i++) {
                if (s->ids[i] != -1) {
                    child = D_001DFC1C_sda;
                    child = (struct Moby *)((u8 *)child + (s->ids[i] << 8));
                    child->mode_flags |= 0x100;
                    toppling_structure_segment_burst_us(child);
                    moby_set_triggered(child, 1);
                }
            }
            moby_play_sound_us(1, 0, a);
            moby_set_state(a, 2, -1);
        }
        break;
    case 2:
        if (moby_state_entered(a) != 0 && s->cuboid_id != -1) {
            ent = (u8 *)((s->cuboid_id << 7) + (s32)D_001DFD00_sda);
            vec_sub_ba(&s->velocity, ent + 0x30, &a->position);
            s->velocity.z = 0.0f;
            vec_set_length_us(&s->velocity, &s->velocity, 1.0f);
            vec_sub_ba(&w0, &camera_position_l05_us, &a->position);
            w0.z = 0.0f;
            vec_set_length_us(&w0, &w0, 1.0f);
            if (0.707f < vec3_dot_us(&s->velocity, &w0)) {
                vec3_cross_us(&w10, &w0, &s->velocity);
                w20 = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
                w20.z = 1.0f;
                if (0.0f < w10.z) {
                    vec3_cross_us(&w30, &w20, &w0);
                } else {
                    vec3_cross_us(&w30, &w0, &w20);
                }
                vec_add_ab(&s->velocity, &w30, &w0);
            }
            vec_set_length_us(&s->velocity, &s->velocity, 0.10833334f);
            vec3_cross_us(&s->spin_axis, &s->velocity, &a->matrix[2]);
        }
        if (s->standing_mask != 0) {
        w10 = (vu0_v4){0.0f, 0.0f, 0.0f, 0.0f};
        k = DEG_TO_RAD(95.0f) * NTSC_FRAME_TIME;
        w10.x = s->velocity.x;
        w10.y = s->velocity.y;
        w0 = w10;
        w10 = s->velocity;
        if (15.5f < a->position.z) {
            toppling_piece_move(a, a, &w10, k);
            if (a->position.z <= 19.5f && !(s->finished_mask & 0x20)) {
                toppling_piece_burst(a, a, 5);
            }
        }
        for (j = 0; j < 5; j++) {
            vec_add_ab(&w10, &w10, &w0);
            k = k * 0.85f;
            if (s->ids[j] != -1) {
                child = (struct Moby *)((u8 *)D_001DFC1C_sda + (s->ids[j] << 8));
                if (child->position.z <= 19.5f && (((s->finished_mask >> j) ^ 1) & 1)) {
                    toppling_piece_burst(a, child, j);
                }
                if (child->position.z <= 15.5f) {
                    if ((s->finished_mask >> j) & 1) {
                        s->standing_mask = s->standing_mask & ~(1 << j);
                        moby_remove_us(child);
                    }
                } else {
                    toppling_piece_move(a, child, &w10, k);
                }
            }
        }
        s->velocity.z = s->velocity.z - 0.0027222224f;
        s->velocity.x = s->velocity.x * 0.98f;
        s->velocity.y = s->velocity.y * 0.98f;
        if (s->velocity.z < -0.19f) {
            s->velocity.z = -0.19f;
        }
        } else {
            moby_set_state(a, 3, -1);
        }
        break;
    case 3:
        moby_remove_us(a);
        break;
    }
}
/* localdecomp:end func_L05_0032A4B0 */
