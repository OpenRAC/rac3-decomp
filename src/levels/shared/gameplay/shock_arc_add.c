#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_01.h"
#include "names/levels/shared.h"
#include "vu0.h"

typedef int s128 __attribute__((mode(TI)));
typedef struct {
    u8 pad0[124];
    s32 f124;
    u8 pad128[8];
    s32 f136;
    u8 pad140[20];
} ShockArcTip;
typedef struct {
    u8 pad0[48];
    ShockArcTip sub;
} Entry_0034CC80;

/* localdecomp:start func_L01_0034D078 */
typedef struct {
    s128 start_bend;
    s128 end_bend;
    u8 pad20[0x20];
    s128 source_offset;
    s128 target_offset;
    f32 phase[3];
    f32 phase_speed[3];
    f32 amplitude[3];
    f32 phase2[3];
    f32 phase_speed2[3];
    f32 amplitude2[3];
    s32 linger_frames;
    s32 owner;
    s32 target;
    s32 source;
    s32 reach_left;
    s32 reach_frames;
    s32 struck;
    s32 deals_damage;
    f32 damage;
    s32 shock_slot;
} ShockArc;

extern Entry_0034CC80 shock_arcs[];
extern f32 rand_range(f32, f32);
extern f32 rand_range_signed(f32, f32);

/* Takes the first free of the 48 shock arcs and sets it from source to target, with a point
   offset at each end, random wobble, the frames it takes to reach the target, the frames it then
   lingers, and whether it deals damage on arrival. Does nothing if all are in use. */
void shock_arc_add(s32 owner, s32 source, s32 target, s128 *source_offset, s128 *target_offset, s32 deals_damage, s32 reach_frames, s32 linger_frames, f32 damage, s32 shock_slot)
{
    s32 i;
    ShockArc *arc;
    ShockArc *arcs = (ShockArc *)shock_arcs;

    for (i = 0; i < 48; i++) {
        arc = &arcs[i];
        if (arc->owner == 0) {
            arc->owner = owner;
            arc->source_offset = *source_offset;
            arc->target_offset = *target_offset;
            arc->phase[0] = rand_range(-3.14159274f, 3.14159274f);
            arc->phase[1] = rand_range(-3.14159274f, 3.14159274f);
            arc->phase[2] = rand_range(-3.14159274f, 3.14159274f);
            arc->phase2[0] = rand_range(-3.14159274f, 3.14159274f);
            arc->phase2[1] = rand_range(-3.14159274f, 3.14159274f);
            arc->phase2[2] = rand_range(-3.14159274f, 3.14159274f);
            arc->phase_speed[0] = rand_range_signed(0.001f, 0.005f);
            arc->phase_speed[1] = rand_range_signed(0.001f, 0.005f);
            arc->phase_speed[2] = rand_range_signed(0.001f, 0.005f);
            arc->phase_speed2[0] = rand_range_signed(0.001f, 0.005f);
            arc->phase_speed2[1] = rand_range_signed(0.001f, 0.005f);
            arc->phase_speed2[2] = rand_range_signed(0.001f, 0.005f);
            arc->amplitude[0] = rand_range(3.25f, 4.75f);
            arc->amplitude[1] = rand_range(3.25f, 4.75f);
            arc->amplitude[2] = rand_range(3.25f, 4.75f);
            arc->amplitude2[0] = rand_range(3.25f, 4.75f);
            arc->amplitude2[1] = rand_range(3.25f, 4.75f);
            arc->amplitude2[2] = rand_range(3.25f, 4.75f);
            arc->reach_frames = reach_frames;
            arc->target = target;
            arc->source = source;
            arc->deals_damage = deals_damage;
            arc->struck = 0;
            arc->damage = damage;
            qzero(&arc->start_bend);
            arc->reach_left = reach_frames;
            arc->linger_frames = linger_frames;
            qzero(&arc->end_bend);
            arc->shock_slot = shock_slot;
            return;
        }
    }
}
/* localdecomp:end func_L01_0034D078 */
