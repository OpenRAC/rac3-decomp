#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_31.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/gameplay_types.h"

/*
 * NTSC-U version of `vidcomic_throw_piece` in
 * src/levels/shared/gameplay/vidcomic/vidcomic_update_piece_lights.c. Constants changed from PAL
 * to NTSC-U: 0.02 -> 0.0166667.
 */
extern u8 D_L31_001D66B0_0034A1C8[8];
extern s32 vidcomic_boss_piece_light_ids_us[8] __attribute__((section(".sdata")));

/* localdecomp:start func_L31_0034A1C8 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x158];
    struct Moby *owner;
    s32 unk_15C;
} Vars;

__asm__(".extern D_L31_001DD348, 4");
__asm__(".extern D_L31_001DD34C, 4");
__asm__(".extern D_L31_001DD350, 4");
extern f32 vidcomic_boss_piece_spread_speed_us;
extern f32 vidcomic_boss_piece_back_speed_us;
extern f32 vidcomic_boss_piece_up_speed_us;
__asm__(".extern D_L31_001DD2E8, 8");
extern s32 vidcomic_boss_piece_light_ids_us[] __attribute__((section(".sdata")));
extern void *vidcomic_boss_thrown_pieces_us[] __attribute__((section(".sdata")));
extern void rand_direction_us(void *, f32, f32);
extern void vec_scale_us(void *, void *, f32);
extern f32 rand_range_us(f32, f32);
extern void *debris_moby_spawn_us(void *, s32, s32, s32, void *, void *, void *, s32, f32, f32, s32, s32, s32);
extern void vidcomic_add_piece_light(struct Moby *, s32);

/* Spawns one child object (class 0x165E) at base plus an offset, with a random velocity and tint,
 * stores it in a global table at idx and, for even idx when the slot is free, in the owner's slot
 * list, then calls `vidcomic_add_piece_light`. */
void vidcomic_throw_piece_us(struct Moby *m, vu0_v4 *base, s32 idx) {
    Vars *v = m->pvar;
    void **slots = *(void * **)&v->owner->pvar;
    vu0_v4 vel;
    vu0_v4 off;
    vu0_v4 pos;
    s32 type;
    void *r;

    rand_direction_us(&vel, vidcomic_boss_piece_spread_speed_us * 0.6f * NTSC_FRAME_TIME, vidcomic_boss_piece_spread_speed_us * NTSC_FRAME_TIME);
    vec_scale_us(&off, &m->matrix[0].x, BY_VERSION(-(vidcomic_boss_piece_back_speed_us * NTSC_FRAME_TIME), -(vidcomic_boss_piece_back_speed_us * NTSC_FRAME_TIME), vidcomic_boss_piece_back_speed_us * -NTSC_FRAME_TIME));
    vec_add_ab(&vel, &vel, &off);
    vel.z += rand_range_us(vidcomic_boss_piece_up_speed_us * 0.5f, vidcomic_boss_piece_up_speed_us) * NTSC_FRAME_TIME;
    vel.y = rand_range_us(-1.0f, 1.0f) * NTSC_FRAME_TIME;
    qzero(&pos);
    type = 1;
    if (idx == 0) {
        type = 13;
        pos.x = m->matrix[0].x * 12.0f;
    } else if (idx == 13) {
        type = 0;
    } else {
        pos.x = m->matrix[0].x * 2.0f;
    }
    vec_add_ba(&pos, &pos, base);
    r = debris_moby_spawn_us(m, 2, 0x165E, type, &pos, D_L31_001D66B0_0034A1C8, &vel, 0xFF, 30.0f, 15.0f, 0xB4, 0, 0x80);
    vidcomic_boss_thrown_pieces_us[idx] = r;
    if (!(idx & 1)) {
        if (vidcomic_boss_piece_light_ids_us[v->unk_15C] == -1) {
            void **e = slots + idx;

            *e = r;
            vidcomic_add_piece_light(m, idx);
        }
    }
}
/* localdecomp:end func_L31_0034A1C8 */
