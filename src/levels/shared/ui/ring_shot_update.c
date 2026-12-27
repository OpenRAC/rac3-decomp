#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/ui/ring_shot_update.h"
#include "pvars/shared_ui.h"
#include "structs/moby.h"

/* localdecomp:start func_L03_003B8B28 */
#include "vu0.h"
typedef struct {
    u8 pad0[0x1A];
    s16 oclass;
    u8 pad1C[0x14];
} RingShotCollRecord;
extern void moby_point_position(void *, s32, void *);
extern void vec_set_length(void *, void *, f32);
extern void damage_info_fill_unpushed(void *, void *, s32, f32);
extern s32 coll_line(void *, void *, s32, void *, void *);
extern s32 coll_sphere_push(void *, s32, struct Moby *, f32);
extern void ring_game_count_blocker_shot(void);
extern void ring_game_count_pickup_shot(void);
extern void ring_shot_burst(vu0_v4 *, s32, u32, u32);
extern s32 class_sound_play(s32, s32, s32, s32);
extern void ball_damage_pushed(struct Moby *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 vec_distance_xy(void *, void *);
extern void moby_remove(void *);
extern void ring_shot_emit_sparkle(struct Moby *);
extern u8 *coll_hit_moby[];

typedef struct {
    /* 0x00 */ u8 pad_00[0x24];
    /* 0x24 */ s32 kind;
} RingShotUpdateVars;


/* Update of a player shot (class 0x1C16): flies it down its lane, bursting on a projectile
   (counting wrong hits on pickups and blockers for the hints) and vanishing at the end. */
void ring_shot_update(struct Moby *moby) {
    struct RingShotVars *vars = moby->pvar;
    vu0_v4 path;
    vu0_v4 previous_pos;
    RingShotCollRecord hit;
    struct Moby *target;
    s32 kind;
    struct Moby *owner;
    vu0_v4 burst_pos;

    moby_point_position(vars->moby, vars->joint, &vars->unk_10);
    moby_point_position(vars->moby, vars->joint - 0x20, vars);
    vars->unk_24 += vars->unk_20;
    previous_pos = moby->position;
    vec_sub_ba(&path, vars, &vars->unk_10);
    vec_set_length(&path, &path, vars->unk_24);
    vec_add_ab(&moby->position, &vars->unk_10, &path);
    damage_info_fill_unpushed(&hit, moby, 1, 1.0f);
    hit.oclass = moby->oclass;
    if (coll_line(&previous_pos, &moby->position, 0, moby, &hit) != 0 || coll_sphere_push(&moby->position, 0, moby, 0.3f) != 0) {
        target = coll_hit_moby[0];
        if (target != 0 && (target->oclass == 0x1C04 || target->oclass == 0x1C06)) {
            if (target->oclass != 0x1C06) {
                if (target->oclass == 0x1C04) {
                    kind = ((RingShotUpdateVars *)target->pvar)->kind;
                    if (kind != 0 && kind != 3 && kind != 6) {
                        ring_game_count_pickup_shot();
                        burst_pos = moby->position;
                        ring_shot_burst(&burst_pos, 100, 0x88202020, 0x88208020);
                        class_sound_play(0xB, 0, (s32)moby->parent, 0x1AE0);
                    } else {
                        burst_pos = moby->position;
                        ring_shot_burst(&burst_pos, 100, 0xDD0044FF, 0xFF0010FF);
                        class_sound_play(4, 0, (s32)moby->parent, 0x1AE0);
                    }
                }
                ball_damage_pushed(moby, &moby->position, 0x10000, 0, 1, 0, 0.3f, 1.0f, 0.0f);
            } else {
                ring_game_count_blocker_shot();
                burst_pos = moby->position;
                ring_shot_burst(&burst_pos, 0x14, 0xDD0044FF, 0xFF0010FF);
                owner = moby->parent;
                if (owner != 0 && owner->oclass == 0x1AE0) {
                    class_sound_play(0xA, 0, (s32)owner, 0x1AE0);
                }
            }
            moby_remove(moby);
            return;
        }
    }
    if (vec_distance_xy(&moby->position, vars) <= vars->unk_20 * 0.88f) {
        moby_remove(moby);
    } else {
        ring_shot_emit_sparkle(moby);
    }
}
/* localdecomp:end func_L03_003B8B28 */

/* localdecomp:start func_L03_003B8DF8 */
extern struct Moby *moby_spawn(s32, s32);
extern void particle_emitter_init(u8 *, s32, s32, f32, s32, void *);
extern void ring_shot_particle_update(u8 *, void *);
__asm__(".extern D_L03_001DEA88, 4");
extern s32 ring_shot_emitter_created;
extern u8 ring_shot_emitter[8];

/* Fires a player shot (class 0x1C16) down the lane at the given joint and speed, creating its
   particle emitter on first use. */
struct Moby *ring_shot_spawn(struct Moby *owner, s32 joint, f32 speed) {
    struct Moby *shot = moby_spawn(0x1C16, 0x80);
    struct RingShot2Vars *vars;
    struct RingVars *owner_vars;
    if (shot != 0) {
        vars = shot->pvar;
        shot->update_dist = 0xFF;
        shot->draw_dist = 0x40;
        shot->in_view = 1;
        shot->parent = owner;
        vars->unk_20 = speed * 0.020000001f;
        vars->unk_24 = 0;
        vars->joint = joint;
        owner_vars = owner->pvar;
        moby_point_position((void *)owner_vars->owner, joint, &vars->position);
        moby_point_position((void *)owner_vars->owner, joint - 0x20, vars);
        vars->owner = owner_vars->owner;
        shot->position = vars->position;
    }
    if (ring_shot_emitter_created == 0) {
        ring_shot_emitter_created = 1;
        particle_emitter_init(ring_shot_emitter, 0x19, 0x11, 2.1f, 2, ring_shot_particle_update);
    }
    return shot;
}
/* localdecomp:end func_L03_003B8DF8 */
