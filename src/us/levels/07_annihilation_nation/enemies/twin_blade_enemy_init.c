#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/* localdecomp:start func_L07_00351810 */
void twin_blade_enemy_init_us(struct Moby *self) {
    extern s32 arena_get_mode(void);
    extern f32 annihilation_mode_scale(s32);
    extern void moby_class_change(void *, s32, s32);
    extern void walker_set_params(void *, f32, f32, f32, f32);
    extern void twin_blade_enemy_activate(s32);
    extern void twin_blade_enemy_spawn(s32);
    struct TwinBladeEnemyVars *v = self->pvar;
    s32 mode = arena_get_mode();
    struct TwinBladeEnemyRecord *p = &v->damage;
    f32 factor = annihilation_mode_scale(mode);
    p->health = v->damage.max_health * factor;
    v->damage.health = p->health;
    p->unk_14 = v->damage.damage * factor;
    p->unk_15 = v->damage.damage2 * factor;
    p->unk_16 = v->damage.damage3 * factor;
    if (mode == 1 || mode == 3) {
        moby_class_change(self, 0x1D8B, 0x1769);
    }
    p->unk_28 = 20;
    p->unk_2A = 14;
    p->unk_10 = 1.25f;
    p->unk_0F = 0;
    p->unk_09 = 0;
    v->reaction.behavior = 255;
    v->reaction.state = 5;
    v->reaction.ground_snap = 1.0f;
    v->reaction.guard_flags |= 1;
    v->walker.radius = 0.65f;
    v->reaction.probe_offset = v->reaction.probe_range = 0.5f;
    v->walker.clearance = v->reaction.repel = 0.15f;
    v->walker.step_down = v->walker.step_up = 0.5f;
    v->walker.max_slope = DEG_TO_RAD(180.0f);
    v->walker.turn_limit = DEG_TO_RAD(45.0f);
    v->walker.gravity = 0.0027222224f;
    v->walker.stop_distance = 0.2f;
    walker_set_params(self, 0.0022222223f, 0.041666668f, DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    {
        void (*cb244)(s32) = twin_blade_enemy_activate;
        void (*cb248)(s32) = twin_blade_enemy_spawn;
        v->unk_460 = 0;
        v->on_spawn = cb248;
        v->unk_25D = 2;
        v->unk_24C = -1;
        v->unk_25F = 7;
        v->on_reset = cb244;
    }
    twin_blade_enemy_spawn((s32)self);
}
/* localdecomp:end func_L07_00351810 */
