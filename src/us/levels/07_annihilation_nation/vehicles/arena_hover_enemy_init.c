#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"

/*
 * NTSC-U version of `arena_hover_enemy_init` in
 * src/levels/07_annihilation_nation/vehicles/arena_hover_enemy_update.c. Constants changed from
 * PAL to NTSC-U: 0.00392 -> 0.00272222; 0.0048 -> 0.00333333; 0.24 -> 0.2; 0.00251327 ->
 * 0.00174533; 0.125664 -> 0.10472.
 */
/* localdecomp:start func_L07_003ACBB8 */
typedef struct {
    u8 pad0[0x30];
    f32 walker_radius;
    f32 clearance;
    u8 pad38[8];
    f32 max_slope;
    u8 pad44[0x18];
    f32 f5c;
    f32 turn_limit;
    u8 pad64[0xB8];
    s32 f11c;
    f32 health_before;
    s16 life;
    u8 pad126[14];
    u8 d0;
    u8 d1;
    u8 d2;
    u8 pad137[0x39];
    u8 state;
    u8 light_hit_sequence;
    u8 heavy_hit_sequence;
    u8 pad173[0x35];
    u8 b1a8;
    u8 pad1a9[0x9B];
    void (*cb244)(int *);
    void (*cb248)(s32);
    s16 h24c;
    u8 pad24e[15];
    u8 b25d;
    u8 pad25e[1];
    u8 b25f;
} ArenaHoverEnemyVars;

extern s32 arena_get_mode(u8 *);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void walker_set_params(void *, f32, f32, f32, f32);
void arena_hover_enemy_activate(int *);
void arena_hover_enemy_reset(s32);

/* Initializes the hovering enemy: scales health and damage by the arena mode (changing class in
   modes 1 and 3), sets its movement tuning and its activate and reset callbacks, then resets it.
   */
void arena_hover_enemy_init_us(struct Moby *m) {
    ArenaHoverEnemyVars *v = m->pvar;
    s32 kind = arena_get_mode(m);
    struct ArenaHoverEnemyHealthBlock *q = (u8 *)v + 0x120;
    f32 scale = annihilation_mode_scale(kind);

    q->health_before = v->life * scale;
    v->health_before = q->health_before;
    q->unk_14 = v->d0 * scale;
    q->unk_15 = v->d1 * scale;
    q->unk_16 = v->d2 * scale;
    if (kind == 1 || kind == 3) {
        moby_class_change(m, 0x1D88, 0x19D2);
    }
    q->unk_28 = 20;
    q->unk_10 = 0.25f;
    q->unk_09 = 0;
    q->unk_2A = 14;
    v->f11c = 0;
    v->state = 5;
    v->b1a8 = 255;
    v->light_hit_sequence = 255;
    v->heavy_hit_sequence = 255;
    v->walker_radius = 0.8f;
    v->clearance = -0.3f;
    v->max_slope = DEG_TO_RAD(180.0f);
    v->turn_limit = DEG_TO_RAD(45.0f);
    v->f5c = 0.00272222236f;
    walker_set_params(m, 0.00333333341f, 0.200000018f, DEG_TO_RAD(6.0f) * NTSC_FRAME_TIME, DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME);
    v->cb244 = arena_hover_enemy_activate;
    v->cb248 = arena_hover_enemy_reset;
    v->b25d = 6;
    v->h24c = -1;
    v->b25f = 7;
    arena_hover_enemy_reset((s32)m);
}
/* localdecomp:end func_L07_003ACBB8 */
