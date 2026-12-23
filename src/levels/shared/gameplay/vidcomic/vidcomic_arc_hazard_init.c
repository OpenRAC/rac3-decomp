#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_31.h"
#include "names/levels/shared.h"

typedef struct {
    f32 f0;
    f32 f4;
    f32 f8;
    f32 fC;
    f32 f10;
    f32 f14;
    f32 f18;
    f32 f1C;
    f32 f20;
    f32 f24;
} VidcomicArcPath;
typedef struct {
    u8 pad[0x68];
    VidcomicArcPath *w68;
} VidcomicArcPathMoby;

/* localdecomp:start func_L31_00349A18 */
/* log: flags. Under the file's own flags (L31_003480E0.c, -mno-split-addresses, default as) the best was
   21 diff: retail splits %hi/%lo of `vidcomic_arc_vertex_colors`, `vidcomic_arc_vertex_coords` and `vidcomic_arc_particle_update` (lui early,
   addiu late) and builds -1.5707964f inline, which needs Ps2EeAs and gcc's split addresses: the flags
   of the next file, L31_00349D18.c (@ps2as, no -mno-split-addresses). Checked with
   --as ps2as --flags=-msplit-addresses: copy as if/else: 6; colour arrays indexed: 4; the list pointer
   set inside the loop (moved out by loop.c into the loop's preheader, as retail): MATCH.
   `particle_emitter_init` declared with its f32 fourth (same EABI registers as L03's (f32, u8 *, ...)): the
   argument setup order then matches; `vidcomic_arc_particle_emitter` sized 8 so gcc emits one la, as retail. */
typedef struct {
    f32 x, y, z, w;
} __attribute__((aligned(16))) V_00349A18;

typedef struct {
    u8 p0[0x30];
    V_00349A18 f30;
    u8 p40[0x40];
} VidcomicArcCuboid;

typedef int Q_00349A18 __attribute__((mode(TI)));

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
extern void vidcomic_arc_hazard_cycle(u8 *);
extern u8 *moby_spawn(s32, s32);
extern void moby_anim_keys(u8 *);
extern void moby_anim_advance(u8 *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void vidcomic_arc_particle_update();

/* Initialises the arcing hazard: saves its start and target points, resets the cycle and
   progress history, spawns the trail segments, fills the particle color and coordinate tables
   and sets up the emitter. */
void vidcomic_arc_hazard_init(u8 *moby) {
    u8 *vars;
    s32 i;
    s32 history_length;
    f32 f;
    f32 c;
    Q_00349A18 start;

    *(f32 *)(moby + 0xF8) = -1.5707964f;
    vars = *(u8 **)(moby + 0x68);
    *(s32 *)(moby + 0x98) = 0;
    if (moby[0x43] != 1) {
        moby_anim_blend(moby, 1, 0, 0);
    }
    *(s32 *)(vars + 0x30) = 0;
    start = *(Q_00349A18 *)(moby + 0x10);
    *(Q_00349A18 *)(vars + 0x10) = start;
    if (*(s32 *)(vars + 0x20) == -1) {
        *(Q_00349A18 *)vars = start;
    } else {
        *(Q_00349A18 *)vars = *(Q_00349A18 *)&vidcomic_cuboid_array[*(s32 *)(vars + 0x20)].f30;
    }
    *(s32 *)(vars + 0x44) = 0;
    *(s32 *)(vars + 0x40) = -1;
    vidcomic_arc_hazard_cycle(moby);
    history_length = vidcomic_arc_history_length;
    for (i = 0; i < history_length; i++) {
        if (*(s32 *)(vars + 0x28) != 0 && *(s32 *)(vars + 0x2C) != 0) {
            ((f32 *)(vars + 0x50))[i] = 1.0f - *(f32 *)(vars + 0x30);
        } else {
            ((f32 *)(vars + 0x50))[i] = *(f32 *)(vars + 0x30);
        }
    }
    moby[0x40] = vidcomic_arc_trail_count;
    moby[0x41] = vidcomic_arc_trail_count + 1;
    for (i = 0; i < vidcomic_arc_trail_count; i++) {
        u8 **pp = (u8 **)(vars + 0x90);

        pp[i] = moby_spawn(0x1649, 0xA0);
        if (pp[i] != 0) {
            *(f32 *)(pp[i] + 0xF8) = -1.5707964f;
            *(u16 *)(pp[i] + 0x34) &= ~4;
            *(u16 *)(pp[i] + 0x34) &= ~2;
            *(u16 *)(pp[i] + 0x34) &= ~1;
            *(s16 *)(pp[i] + 0x32) = 0xFF;
            *(s32 *)(*(u8 **)(pp[i] + 0x68) + 0x44) = 1;
            *(f32 *)(pp[i] + 0x2C) =
                *(f32 *)(*(u8 **)(pp[i] + 0x24) + 0x24)
                * (*(f32 *)(moby + 0x2C) / *(f32 *)(*(u8 **)(moby + 0x24) + 0x24));
            *(V_00349A18 *)(pp[i] + 0x10) = *(V_00349A18 *)(moby + 0x10);
            pp[i][0x42] = moby[0x43];
            pp[i][0x43] = moby[0x43];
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
