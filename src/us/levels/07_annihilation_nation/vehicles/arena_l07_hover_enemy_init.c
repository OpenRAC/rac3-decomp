#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/annihilation_nation_records.h"
#include "structs/moby.h"
#include "vu0.h"

/*
 * NTSC-U version of `func_L07_003BC4D8`. Constants changed from PAL to NTSC-U: 0.00502655 ->
 * 0.00349066; 0.00392 -> 0.00272222; 0.125664 -> 0.10472.
 */
/* localdecomp:start func_L07_003BABC8 */
extern void moby_set_class(void *, s32);
extern s32 arena_get_mode(void);
extern f32 annihilation_mode_scale(s32);
extern void moby_class_change(void *, s32, s32);
extern void arena_l07_hover_enemy_reset(void *);
/* localdecomp:start func_L07_003BABC8 */
void arena_l07_hover_enemy_init_us(struct Moby *obj) {
    struct ArenaHoverEnemyVars *p = obj->pvar;
    struct ArenaHoverEnemyStats *sub;
    struct ArenaHoverEnemyWalker *g;
    struct ArenaHoverEnemyHitConfig *other;
    s32 mode;
    f32 scale;
    moby_set_class(obj, 0x19D2);
    sub = &p->damage;
    mode = arena_get_mode();
    scale = annihilation_mode_scale(mode);
    sub->health = (s16)(p->damage.max_health * scale);
    p->damage.health = sub->health;
    sub->unk_14 = (u8)(p->damage.damage * scale);
    sub->unk_15 = (u8)(p->damage.damage2 * scale);
    sub->unk_16 = (u8)(p->damage.damage3 * scale);
    if (mode == 1 || mode == 3) moby_class_change(obj, 0x1D88, 0x19D2);
    sub->unk_28 = 20;
    sub->unk_2A = 14;
    sub->unk_10 = 0.25f;
    sub->unk_09 = 0;
    p->position = obj->position;
    p->rotation = obj->rotation;
    other = &p->reaction;
    other->unk_10 = 7;
    other->unk_48 = 255;
    other->unk_11 = 255;
    other->unk_12 = 255;
    g = &p->walker.radius;
    p->walker.radius = 0.8f;
    g->unk_38 |= 0x404;
    g->unk_04 = -0.3f;
    g->unk_34 = 0.3f;
    g->unk_2C = 0.00272222236f;
    g->unk_B4 = DEG_TO_RAD(360.0f) * NTSC_FRAME_TIME;
    g->unk_14 = DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME;
    g->unk_18 = DEG_TO_RAD(12.0f) * NTSC_FRAME_TIME;
    g->unk_EC = 0;
    obj->lod_dist = 0;
    arena_l07_hover_enemy_reset(obj);
}
/* localdecomp:end func_L07_003BABC8 */
