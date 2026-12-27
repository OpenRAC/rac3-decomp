#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"
#include "pvars/shared_gameplay.h"
#include "structs/moby.h"
#include "vu0.h"
#include "structs/shared_gameplay_records.h"


/* localdecomp:start func_L31_00349A18 */
/*
 * Under the file's own flags (L31_003480E0.c, -mno-split-addresses, default as) the best was 21
 * diff: retail splits %hi/%lo of `vidcomic_arc_vertex_colors`, `vidcomic_arc_vertex_coords` and
 * `vidcomic_arc_particle_update` (lui early, addiu late) and builds -1.5707964f inline, which
 * needs Ps2EeAs and gcc's split addresses: the flags of the next file, L31_00349D18.c (@ps2as, no
 * -mno-split-addresses). Checked with --as ps2as --flags=-msplit-addresses: copy as if/else: 6;
 * colour arrays indexed: 4; the list pointer set inside the loop (moved out by loop.c into the
 * loop's preheader, as retail): MATCH. `particle_emitter_init` declared with its f32 fourth (same
 * EABI registers as L03's (f32, u8 *, ...)): the argument setup order then matches;
 * `vidcomic_arc_particle_emitter` sized 8 so gcc emits one la, as retail.
 */

typedef struct {
    u8 unk_00[0x30];
    vu0_v4 position;
    u8 unk_40[0x40];
} VidcomicArcCuboid;


typedef struct {
    f32 a, b;
} VidcomicArcTexCoord;

extern VidcomicArcCuboid *vidcomic_cuboid_array;
extern s32 vidcomic_arc_vertex_colors[];
extern VidcomicArcTexCoord vidcomic_arc_vertex_coords[];
extern s32 vidcomic_arc_particle_emitter[2];
extern s32 vidcomic_arc_tables_built;
__asm__(".extern D_L31_001DD0A4, 4");
extern s32 vidcomic_arc_trail_count;
__asm__(".extern D_L31_001DD0AC, 4");
extern s32 vidcomic_arc_history_length;
__asm__(".extern D_L31_001DD0B0, 4");
extern s32 vidcomic_arc_vertex_blue;
__asm__(".extern D_L31_001DD0C8, 4");
extern s32 vidcomic_arc_vertex_green;
__asm__(".extern D_L31_001DD0CC, 4");
extern s32 vidcomic_arc_vertex_red;
__asm__(".extern D_L31_001DD0D0, 4");
extern s32 vidcomic_arc_particle_life_max;
__asm__(".extern D_L31_001DD0D8, 4");
extern s32 vidcomic_arc_particle_life_min;
__asm__(".extern D_L31_001DD0DC, 4");
extern f32 vidcomic_arc_particle_rate;
__asm__(".extern D_L31_001DD0E0, 4");
extern s32 vidcomic_arc_particle_texture;
__asm__(".extern D_L31_001DD0E4, 4");
extern void moby_anim_blend(void *, s32, s32, s32);
extern void vidcomic_arc_hazard_cycle(struct Moby *);
extern u8 *moby_spawn(s32, s32);
extern void moby_anim_keys(u8 *);
extern void moby_anim_advance(u8 *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic_arc_particle_update();

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s32 unk_44;
} VidcomicArcHazardRecordUnk68;

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ f32 unk_24;
} VidcomicArcHazardRecordUnk24;



/*
 * Initialises the arcing hazard: saves its start and target points, resets the cycle and progress
 * history, spawns the trail segments, fills the particle color and coordinate tables and sets up
 * the emitter. Log: flags.
 */
void vidcomic_arc_hazard_init(struct Moby *moby) {
    struct VidcomicArcHazardVars *vars;
    s32 i;
    s32 history_length;
    f32 f;
    f32 c;
    vu0_q start;

    moby->rotation.z = -1.5707964f;
    vars = moby->pvar;
    moby->collision = 0;
    if (moby->cur_seq != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    *(s32 *)&vars->unk_30 = 0;
    start = *(vu0_q *)&moby->position;
    *(vu0_q *)&vars->position2 = start;
    if (vars->vidcomic_cuboid_index == -1) {
        *(vu0_q *)&vars->position = start;
    } else {
        vars->position = vidcomic_cuboid_array[vars->vidcomic_cuboid_index].position;
    }
    vars->unk_44 = 0;
    vars->light_handle = -1;
    vidcomic_arc_hazard_cycle(moby);
    history_length = vidcomic_arc_history_length;
    for (i = 0; i < history_length; i++) {
        if (vars->unk_28 != 0 && vars->unk_2C != 0) {
            ((f32 *)((u8 *)vars + 0x50))[i] = 1.0f - vars->unk_30;
        } else {
            ((f32 *)((u8 *)vars + 0x50))[i] = vars->unk_30;
        }
    }
    moby->prev_key = vidcomic_arc_trail_count;
    moby->cur_key = vidcomic_arc_trail_count + 1;
    for (i = 0; i < vidcomic_arc_trail_count; i++) {
        u8 **pp = (u8 **)((u8 *)vars + 0x90);

        pp[i] = moby_spawn(0x1649, 0xA0);
        if (pp[i] != 0) {
            ((struct VidcomicArcHazardRecord *)pp[i])->unk_F8 = -1.5707964f;
            ((struct VidcomicArcHazardRecord *)pp[i])->unk_34 &= ~4;
            ((struct VidcomicArcHazardRecord *)pp[i])->unk_34 &= ~2;
            ((struct VidcomicArcHazardRecord *)pp[i])->unk_34 &= ~1;
            ((struct VidcomicArcHazardRecord *)pp[i])->unk_32 = 0xFF;
            ((VidcomicArcHazardRecordUnk68 *)((struct VidcomicArcHazardRecord *)pp[i])->unk_68)->unk_44 = 1;
            ((struct VidcomicArcHazardRecord *)pp[i])->unk_2C =
                ((VidcomicArcHazardRecordUnk24 *)((struct VidcomicArcHazardRecord *)pp[i])->unk_24)->unk_24
                * (moby->scale / moby->pclass->scale);
            ((struct VidcomicArcHazardRecord *)pp[i])->unk_10 = *(vu0_v4 *)&moby->position;
            pp[i][0x42] = moby->cur_seq;
            pp[i][0x43] = moby->cur_seq;
            pp[i][0x40] = vidcomic_arc_trail_count - 1 - i;
            pp[i][0x41] = vidcomic_arc_trail_count - i;
            moby_anim_keys(pp[i]);
            moby_anim_advance(pp[i]);
        }
    }
    if (vidcomic_arc_tables_built == 0) {
        vidcomic_arc_tables_built = 0;
        c = vidcomic_arc_history_length;
        for (i = 0; i < 32; i++) {
            f = (f32)(i / 2) / c;
            vidcomic_arc_vertex_colors[i] = ((s32)(f * 128.0f) << 24) | (vidcomic_arc_vertex_blue << 16) | (vidcomic_arc_vertex_green << 8)
                                | vidcomic_arc_vertex_red;
            if (!(i & 1)) {
                vidcomic_arc_vertex_coords[i].a = 0.0f;
            } else {
                vidcomic_arc_vertex_coords[i].a = 1.0f;
            }
            vidcomic_arc_vertex_coords[i].b = f;
        }
        particle_emitter_init((u8 *)vidcomic_arc_particle_emitter, vidcomic_arc_particle_life_max, vidcomic_arc_particle_life_min, vidcomic_arc_particle_rate, vidcomic_arc_particle_texture, vidcomic_arc_particle_update);
    }
}
/* localdecomp:end func_L31_00349A18 */
