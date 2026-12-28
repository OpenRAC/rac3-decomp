#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_23.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"

#include "vu0.h"
extern f32 vec_length_us(void *);
#include "vu0.h"

/* localdecomp:start func_L23_003A6150 */
#include "vu0.h"
extern s16 shrub_class_ids_holostar_us[];
extern s32 shrub_debris_colour_us;
__asm__(".extern D_L23_001DE160, 4");
extern s32 shrub_debris_source_class_1bd6_us;
__asm__(".extern D_L23_001DE164, 4");
extern s32 shrub_debris_source_class_1bd7_us;
__asm__(".extern D_L23_001DE168, 4");
extern struct Moby *moby_spawn_us(s32, s32);
extern void moby_follow_parent(void *, void *);
extern void moby_set_colour_packed(void *, s32);
extern void mat3_from_euler_vu0_us(void *, void *);
extern void refresh_moby_spatial_bounds_from_basis_us(void *);
extern f32 fast_sin_us(f32);
extern void vec_random_direction_length(f32 *, f32, f32);
extern void debris_init_us(struct Moby *, s32, s32, s32, f32 *, s32, s32, f32);
extern void drop_piece_update(u8 *);

typedef struct {
    /* 0x00 */ u8 pad_00[0x30];
    /* 0x30 */ vu0_q unk_30;
} ShrubDebrisSpawnPos;

typedef struct {
    /* 0x00 */ u8 pad_00[0x54];
    /* 0x54 */ s32 unk_54;
} ShrubDebrisSpawnVars;


/* Spawns a moby of class 0x1BD6 or 0x1BD7 depending on a table lookup of src, places it at pos with
 * a scale from pos+0x20, sets its flags and a callback, and returns it (or 0 if the lookup matches
 * neither). */
struct Moby *shrub_debris_spawn_us(u8 *src, u8 *pos, s32 arg)
{
    s32 cls = -1;
    s16 id = shrub_class_ids_holostar_us[src[0x1A]];
    struct Moby *m;
    f32 s;
    f32 q[4];

    if (id == shrub_debris_source_class_1bd6_us) {
        cls = 0x1BD6;
    }
    if (id == shrub_debris_source_class_1bd7_us) {
        cls = 0x1BD7;
    }
    if (cls < 0) {
        return 0;
    }
    m = moby_spawn_us(cls, 0x80);
    if (m != 0) {
        moby_follow_parent(m, 0);
        moby_set_colour_packed(m, shrub_debris_colour_us);
        m->scale *= vec_length_us(pos + 0x20);
        *(vu0_q *)&m->position = ((ShrubDebrisSpawnPos *)pos)->unk_30;
        mat3_from_euler_vu0_us(m->matrix, &m->rotation);
        refresh_moby_spatial_bounds_from_basis_us(m);
        m->mode_flags = (m->mode_flags | 0x100) & ~0x30;
        m->update = drop_piece_update;
        m->collision = 0;
        ((ShrubDebrisSpawnVars *)m->pvar)->unk_54 = 0;
        s = fast_sin_us(DEG_TO_RAD(20.0f) * NTSC_FRAME_TIME);
        vec_random_direction_length(q, s, s);
        q[3] = sqrt_asm(1.0f - s * s);
        debris_init_us(m, 2, 0, arg, q, 0xFF, 0xB4, 15.0f);
        m->mode_flags &= ~2;
    }
    return m;
}
/* localdecomp:end func_L23_003A6150 */
