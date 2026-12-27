#include "common.h"
#include "names/levels/data_14.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_14.h"
#include "names/levels/shared.h"
#include "names/variants/levels/14_koros/gameplay/koros_breakable_tall_update.h"
#include "pvars/koros.h"
#include "structs/moby.h"
#include "vu0.h"

/* localdecomp:start func_L14_00353718 */
__asm__(".extern D_L14_001DD570, 4");
extern s32 koros_glow_widths;
__asm__(".extern D_L14_001DD578, 4");
extern s32 koros_glow_lengths;
__asm__(".extern D_L14_001DD550, 4");
extern s32 koros_glow_points;
__asm__(".extern D_L14_001DD588, 4");
extern s32 koros_glow_sprite_sizes;
__asm__(".extern D_L14_001DD580, 4");
extern s32 koros_glow_near_colour;
__asm__(".extern D_L14_001DD584, 4");
extern s32 koros_glow_far_colour;
extern void koros_glow_sprites_update(void *);
/* Glow object update: on the first frame fills its pvars with the tables of points, sizes and
   colors for 2 glows, then runs the shared glow sprite update. */
void koros_glow_pair_update(struct Moby *moby) {
    struct KorosGlowVars *vars = moby->pvar;
    s32 near_color, far_color;
    if (moby->state == 0) {
        moby->state = 1;
        near_color = koros_glow_near_colour;
        far_color = koros_glow_far_colour;
        *(s32 *)&vars->unk_14 = (s32)&koros_glow_widths;
        *(s32 *)&vars->unk_10 = (s32)&koros_glow_lengths;
        vars->count = 2;
        *(s32 *)&vars->points = (s32)&koros_glow_points;
        vars->far_color = far_color;
        vars->sizes = (s32)&koros_glow_sprite_sizes;
        vars->near_color_18 = near_color;
        *(s32 *)&vars->phase = 0;
        vars->near_color_20 = near_color;
    }
    koros_glow_sprites_update(moby);
}
/* localdecomp:end func_L14_00353718 */

/* localdecomp:start func_L14_00353790 */
extern u8 zero_vector;
extern s32 koros_breakables_broken_count;
extern s32 damage_queue_get(void *, s32, s32);
extern s32 moby_play_sound(s32, s32, void *);
extern void crate_debris_spawn(void *, s32, u8 *, s32, s32, s32, s32, s32, f32, f32, f32, f32, f32, f32, f32, f32, s32, s32);
extern void glint_pieces_spawn_00353790(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
extern void bolts_drop_level(void *, s32, f32);
extern void skill_point_award(s32);
extern void moby_remove(void *);
extern void vec_set_length(void *, void *, f32);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and
   glints, drops the level's bolts and deletes itself. Each one counts towards skill point 17,
   awarded at 100. */
void koros_breakable_counted_update(struct Moby *moby) {
    vu0_v4 origin;
    vu0_v4 offset;
    vu0_v4 *origin_ptr;
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 7, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        origin_ptr = &origin;
        *origin_ptr = moby->position;
        origin.z += 1.5f;
        vec_set_length(&offset, &moby->matrix[1], 1.0f);
        vec_add_ab(origin_ptr, origin_ptr, &offset);
        glint_pieces_spawn_00353790(moby, origin_ptr, 5, 0, &zero_vector, 0x463C5028, 0, 0xA7, 1.0f, 30.0f, 1.5f, 2.5f);
        bolts_drop_level(moby, 1, 0.0f);
        koros_breakables_broken_count = koros_breakables_broken_count + 1;
        if (koros_breakables_broken_count >= 100) {
            skill_point_award(0x11);
        }
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_00353790 */

/* localdecomp:start func_L14_00353910 */
extern void glint_pieces_spawn(void *, void *, f32, s32, s32, void *, f32, f32, f32, s32, void *, s32);
extern void moby_particle_spray(void *, void *, f32, void *, s32, s32, f32, f32, f32, f32, s32);
/* Throws five glint pieces and a small particle spray from pos. The dir and n arguments have no
   effect. */
void koros_breakable_burst_glints(void *moby, void *pos, void *dir, s32 n) {
    vu0_v4 origin;
    vu0_v4 unused_dir;
    origin = *(vu0_v4 *)pos;
    unused_dir = *(vu0_v4 *)dir;
    glint_pieces_spawn(moby, &origin, 0.0f, 5, 0, &zero_vector, 10.0f, 0.8f, 1.2f, 0xC850C828, 0, 0x7D);
    moby_particle_spray(moby, &origin, 0.0f, &zero_vector, 10, 0, 0.050000004f, 1.5f, 3.0f, 1.0f, 1);
}
/* localdecomp:end func_L14_00353910 */

/* localdecomp:start func_L14_003539E0 */
extern vu0_v4 zero_vector_v __attribute__((section(".sdata")));
extern void vec3_lerp(f32 *, f32 *, f32 *, f32);
extern void koros_breakable_burst_glints(void *, void *, void *, s32);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and
   bursts glints and spray at three heights scaled with the moby, drops the level's bolts and
   deletes itself. */
void koros_breakable_tall_update(struct Moby *moby) {
    vu0_v4 burst_point;
    vu0_v4 burst_dir;
    vu0_v4 side;
    f32 relative_scale;
    f32 u;
    s32 n;
    if (damage_queue_get(moby, -1, 0) != 0) {
        relative_scale = moby->scale / moby->pclass->scale;
        n = (s32)(relative_scale * 15.0f);
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 7, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        side = moby->matrix[1];
        vec_sub_ab(&side, &zero_vector_v, &side);
        vec3_lerp((f32 *)&burst_dir, &moby->matrix[0].x, (f32 *)&side, 0.5f);
        vec_set_length(&burst_dir, &burst_dir, 1.0f);
        vec_add_ba(&burst_point, &moby->position, &burst_dir);
        koros_breakable_burst_glints(moby, &burst_point, &burst_dir, n);
        burst_point.z += relative_scale * 1.1f;
        koros_breakable_burst_glints(moby, &burst_point, &burst_dir, n);
        u = (relative_scale + relative_scale) * 1.1f;
        burst_point.z -= u;
        koros_breakable_burst_glints(moby, &burst_point, &burst_dir, n);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_003539E0 */

/* localdecomp:start func_L14_00353BC8 */
extern void glint_pieces_spawn_00353BC8(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and
   glints, drops the level's bolts and deletes itself. */
void koros_breakable_update_a(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 7, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        glint_pieces_spawn_00353BC8(moby, &moby->position, 5, 0, &zero_vector, 0x963C6428, 0, 0x7D, 2.0f, 10.0f, 1.5f, 2.0f);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_00353BC8 */

/* localdecomp:start func_L14_00353CD0 */
extern void glint_pieces_spawn_00353CD0(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 7) and
   glints, drops the level's bolts and deletes itself. */
void koros_breakable_update_b(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 7, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        glint_pieces_spawn_00353CD0(moby, &moby->position, 5, 0, &zero_vector, 0x963C6428, 0, 0x7D, 2.0f, 10.0f, 1.5f, 2.0f);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_00353CD0 */

/* localdecomp:start func_L14_00353DD8 */
extern void glint_pieces_spawn_00353DD8(void *, void *, s32, s32, u8 *, u32, s32, s32, f32, f32, f32, f32);
/* Update of a breakable object: once hit it plays its first sound, throws pieces (mask 1) and
   glints, drops the level's bolts and deletes itself. */
void koros_breakable_one_piece_update(struct Moby *moby) {
    if (damage_queue_get(moby, -1, 0) != 0) {
        moby_play_sound(0, 0, moby);
        crate_debris_spawn(moby, 1, &zero_vector, 0xFF, 0xB4, 0, 0, 0x23, 3.0f, 6.0f, 3.0f, 6.0f, -1.0f, -1.0f, 1.0f, 1.0f, 0, 3);
        glint_pieces_spawn_00353DD8(moby, &moby->position, 5, 0, &zero_vector, 0x963C6428, 0, 0x7D, 2.0f, 10.0f, 1.5f, 2.0f);
        bolts_drop_level(moby, 1, 0.0f);
        moby_remove(moby);
    }
}
/* localdecomp:end func_L14_00353DD8 */
