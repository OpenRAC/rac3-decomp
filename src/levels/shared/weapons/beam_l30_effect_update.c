#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "vu0.h"

typedef struct S {
    int colour;
    int colour2;
    char pad8[8];
    float width;
    float width2;
    float overlap;
    char pad1C[12];
    unsigned char alpha;
    unsigned char alpha2;
    unsigned char unk_2A;
    unsigned char unk_2B;
    char pad2C[4];
    char points[1];
} S;

/* localdecomp:start func_L30_00340F68 */
extern void gravity_direction(void *, void *, s32);
extern s32 rand_below(s32);
extern void jittery_beam_update(struct Moby *);
extern void beam_effect_draw(int *);
extern void draw_callback_add(void *, void *);
extern void moby_remove(struct Moby *);
extern s32 timer_tick(void *);

/* Update function of a beam effect moby: follows the point in its pvars, builds and draws the
   beam, and removes itself when it leaves the world bounds (2 to 1021) or its lifetime at
   pvars+0x2C reaches 0 (-1 lasts for ever). */
void beam_l30_effect_update(struct Moby *moby) {
    vu0_q loc[3];
    struct BeamEffect2Vars *pvars = moby->pvar;
    vu0_q *pos = (vu0_q *)&moby->position;

    *pos = *(vu0_q *)pvars->colors_24;
    loc[0] = *pos;
    gravity_direction(pos, &loc[1], 1);
    loc[2] = *pos;
    switch (moby->state) {
    case 0:
        moby->state = 1;
        moby->mode_flags |= 0x41;
        moby->state_time = rand_below(0xFFFF);
        break;
    case 1:
        jittery_beam_update(moby);
        draw_callback_add(beam_effect_draw, moby);
        break;
    }
    if (moby->position.x < 2.0f || moby->position.x > 1021.0f
        || moby->position.y < 2.0f || moby->position.y > 1021.0f
        || moby->position.z < 2.0f || moby->position.z > 1021.0f
        || pvars->colors_2C == 0) {
        moby_remove(moby);
    } else {
        u16 *frame_count = &moby->state_time;
        *frame_count = *frame_count + 1;
        if (*frame_count > 0xFFFE) {
            *frame_count = 0;
        }
        if (pvars->colors_2C != -1) {
            timer_tick(&pvars->colors_2C);
        }
    }
}
/* localdecomp:end func_L30_00340F68 */

/* localdecomp:start func_L30_003410F0 */
void ribbon_draw(void *, int, int, float, float, float, int, int, int);
/* Draw callback of the beam effect: draws its ribbon once, or twice with a wider, fainter second
   pass when the double flag is set. */
void beam_effect_draw(int *moby) {
    S *pvars = ((struct Moby *)moby)->pvar;
    if (pvars != 0) {
        if (pvars->unk_2A == 0) {
            ribbon_draw(pvars->points, pvars->alpha, pvars->alpha2, pvars->width, pvars->width2, pvars->overlap, 5, pvars->colour, pvars->colour2);
        } else {
            if (pvars->unk_2B != 0) {
                ribbon_draw(pvars->points, pvars->alpha, pvars->alpha2, pvars->width, pvars->width2, pvars->overlap, 5, 0xBFBFBF, 0xBFBFBF);
            } else {
                ribbon_draw(pvars->points, pvars->alpha, pvars->alpha2, pvars->width, pvars->width2, pvars->overlap, 5, pvars->colour, pvars->colour2);
            }
            ribbon_draw(pvars->points, pvars->alpha << 1, pvars->alpha2 << 1, pvars->width * 0.0001f, pvars->width2 + pvars->width2, pvars->overlap * 1.15f, 5, pvars->colour, pvars->colour2);
        }
    }
}
/* localdecomp:end func_L30_003410F0 */
