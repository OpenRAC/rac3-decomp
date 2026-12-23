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

/* localdecomp:start func_L31_003498F8 */
__asm__(".extern D_L31_001DD0AC, 4");
__asm__(".extern D_L31_001DD0F0, 4");
__asm__(".extern D_L31_001DD0F4, 4");
extern s32 vidcomic_arc_trail_count;
extern s32 vidcomic_arc_trail_spacing;
extern f32 vidcomic_arc_trail_alpha;
extern u8 vidcomic_arc_particle_emitter[];
extern void vidcomic_arc_point(VidcomicArcPathMoby *o, f32 *out1, f32 *out2, f32 t);
extern void mat3_from_euler_vu0(u8 *, u8 *);
extern void refresh_moby_spatial_bounds_from_basis(u8 *);
extern s32 vidcomic_point_in_view(u8 *, f32);
extern void particle_emitter_update(u8 *, u8 *);

/* Places the hazard's trail segments at older points of its arc with fading opacity, then spawns
   particles from the emitter while it is in view. */
void vidcomic_arc_hazard_trail(u8 *moby) {
    s32 i = 0;
    u8 *vars = *(u8 **)(moby + 0x68);
    u8 **segment;
    f32 *history;

    if (vidcomic_arc_trail_count > 0) {
        history = (f32 *)(vars + 0x50);
        segment = (u8 **)(vars + 0x90);
        do {
            vidcomic_arc_point((VidcomicArcPathMoby *)moby, (f32 *)(*segment + 0x10), (f32 *)(*segment + 0xF0), *(f32 *)((u8 *)history + ((i * vidcomic_arc_trail_spacing + vidcomic_arc_trail_spacing) << 2)));
            mat3_from_euler_vu0(*segment + 0xC0, *segment + 0xF0);
            (*segment)[0x23] = (s32)(vidcomic_arc_trail_alpha * (f32)(vidcomic_arc_trail_count - i) / (f32)(vidcomic_arc_trail_count + 1));
            i++;
            refresh_moby_spatial_bounds_from_basis(*segment);
            segment++;
        } while (i < vidcomic_arc_trail_count);
    }
    if (vidcomic_point_in_view(moby + 0x10, 1.1f) != 0) {
        particle_emitter_update(vidcomic_arc_particle_emitter, moby);
    }
}
/* localdecomp:end func_L31_003498F8 */
