#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/ring_shot_update.h"

/* localdecomp:start func_L03_003B8B28 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x1A];
    s16 h1A;
    u8 pad1C[0x14];
} RingShotCollRecord;
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, u8 *, f32);
extern void ring_game_count_blocker_shot(void);
extern void ring_game_count_pickup_shot(void);
extern void ring_shot_burst(vu0_v4 *, s32, u32, u32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_remove(void *);
extern void ring_shot_emit_sparkle(u8 *);
extern u8 *coll_hit_moby[];

/* Update of a player shot (class 0x1C16): flies it down its lane, bursting on a projectile
   (counting wrong hits on pickups and blockers for the hints) and vanishing at the end. */
void ring_shot_update(u8 *moby) {
    u8 *vars = *(u8 **)(moby + 0x68);
    vu0_v4 path;
    vu0_v4 previous_pos;
    RingShotCollRecord hit;
    u8 *target;
    s32 kind;
    u8 *owner;
    vu0_v4 burst_pos;

    moby_point_position(*(void **)(vars + 0x28), *(s32 *)(vars + 0x2C), vars + 0x10);
    moby_point_position(*(void **)(vars + 0x28), *(s32 *)(vars + 0x2C) - 0x20, vars);
    *(f32 *)(vars + 0x24) += *(f32 *)(vars + 0x20);
    previous_pos = *(vu0_v4 *)(moby + 0x10);
    vec_sub_ba(&path, vars, vars + 0x10);
    vec_set_length(&path, &path, *(f32 *)(vars + 0x24));
    vec_add_ab(moby + 0x10, vars + 0x10, &path);
    damage_info_fill_unpushed(&hit, moby, 1, 1.0f);
    hit.h1A = *(s16 *)(moby + 0xAA);
    if (coll_line(&previous_pos, moby + 0x10, 0, moby, &hit) != 0 || coll_sphere_push(moby + 0x10, 0, moby, 0.3f) != 0) {
        target = coll_hit_moby[0];
        if (target != 0 && (*(s16 *)(target + 0xAA) == 0x1C04 || *(s16 *)(target + 0xAA) == 0x1C06)) {
            if (*(s16 *)(target + 0xAA) != 0x1C06) {
                if (*(s16 *)(target + 0xAA) == 0x1C04) {
                    kind = *(s32 *)(*(u8 **)(target + 0x68) + 0x24);
                    if (kind != 0 && kind != 3 && kind != 6) {
                        ring_game_count_pickup_shot();
                        burst_pos = *(vu0_v4 *)(moby + 0x10);
                        ring_shot_burst(&burst_pos, 100, 0x88202020, 0x88208020);
                        class_sound_play(0xB, 0, *(s32 *)(moby + 0xB8), 0x1AE0);
                    } else {
                        burst_pos = *(vu0_v4 *)(moby + 0x10);
                        ring_shot_burst(&burst_pos, 100, 0xDD0044FF, 0xFF0010FF);
                        class_sound_play(4, 0, *(s32 *)(moby + 0xB8), 0x1AE0);
                    }
                }
                ball_damage_pushed(moby, moby + 0x10, 0x10000, 0, 1, 0, 0.3f, 1.0f, 0.0f);
            } else {
                ring_game_count_blocker_shot();
                burst_pos = *(vu0_v4 *)(moby + 0x10);
                ring_shot_burst(&burst_pos, 0x14, 0xDD0044FF, 0xFF0010FF);
                owner = *(u8 **)(moby + 0xB8);
                if (owner != 0 && *(s16 *)(owner + 0xAA) == 0x1AE0) {
                    class_sound_play(0xA, 0, (s32)owner, 0x1AE0);
                }
            }
            moby_remove(moby);
            return;
        }
    }
    if (vec_distance_xy(moby + 0x10, vars) <= *(f32 *)(vars + 0x20) * 0.88f) {
        moby_remove(moby);
    } else {
        ring_shot_emit_sparkle(moby);
    }
}
/* localdecomp:end func_L03_003B8B28 */

/* localdecomp:start func_L03_003B8DF8 */
typedef int u128_3B8DF8 __attribute__((mode(TI)));
extern u8 *moby_spawn(s32, s32);
extern void moby_point_position(void *, s32, void *);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void ring_shot_particle_update(u8 *, void *);
__asm__(".extern D_L03_001DEA88, 4");
extern s32 ring_shot_emitter_created;
extern u8 ring_shot_emitter[8];

/* Fires a player shot (class 0x1C16) down the lane at the given joint and speed, creating its
   particle emitter on first use. */
u8 *ring_shot_spawn(u8 *owner, s32 joint, f32 speed) {
    u8 *shot = moby_spawn(0x1C16, 0x80);
    u8 *vars;
    u8 *owner_vars;
    if (shot != 0) {
        vars = *(u8 **)(shot + 0x68);
        shot[0x30] = 0xFF;
        *(u16 *)(shot + 0x32) = 0x40;
        shot[0x31] = 1;
        *(u8 **)(shot + 0xB8) = owner;
        *(f32 *)(vars + 0x20) = speed * 0.020000001f;
        *(s32 *)(vars + 0x24) = 0;
        *(s32 *)(vars + 0x2C) = joint;
        owner_vars = *(u8 **)(owner + 0x68);
        moby_point_position(*(void **)owner_vars, joint, vars + 0x10);
        moby_point_position(*(void **)owner_vars, joint - 0x20, vars);
        *(s32 *)(vars + 0x28) = *(s32 *)owner_vars;
        *(u128_3B8DF8 *)(shot + 0x10) = *(u128_3B8DF8 *)(vars + 0x10);
    }
    if (ring_shot_emitter_created == 0) {
        ring_shot_emitter_created = 1;
        particle_emitter_init(ring_shot_emitter, 0x19, 0x11, 2.1f, 2, ring_shot_particle_update);
    }
    return shot;
}
/* localdecomp:end func_L03_003B8DF8 */
