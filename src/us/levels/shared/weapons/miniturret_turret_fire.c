#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_01.h"
#include "names/us/levels/shared.h"
#include "pvars/shared_weapons.h"
#include "structs/moby.h"
#include "structs/enemy.h"

#include "vu0.h"
#include "structs/globals_gameplay.h"
extern s32 moby_play_sound_us(s32, s32, void *);
extern void vec_scale_us(void *, void *, f32);
extern void moby_point_position_us(void *, s32, void *);
extern struct DamageRecord *moby_damage_record_us(void *);
extern void gravity_up(void *, void *);
extern void vec_set_length_us(void *, void *, f32);

/* localdecomp:start func_L01_0032BF28 */
typedef struct {
    /* 0x00 */ u8 pad[0x4C];
    /* 0x4C */ f32 speed;
    /* 0x50 */ f32 delay;
    /* 0x54 */ u8 tail[0x9C];
} MiniturretFireRow;
extern struct ItemWeaponRows item_weapon_rows_us;
extern MiniturretFireRow weapon_table_l01_us[];
extern s32 miniturret_idle_time_us;
__asm__(".extern D_L01_001DCE88, 4");
extern void carry_position_by_delta(void *, void *, void *);
extern void miniturret_shot_spawn_us(void *, void *);
extern s32 moby_is_class_500_to_540_us(void *);


/* Fires one Miniturret shot at the target once the fire delay has run out and the turn is nearly
   done: plays the sound, restarts the idle and muzzle flash timers, uses up ammo and destroys the
   turret when none is left. */
void miniturret_turret_fire_us(struct Moby *m) {
    vu0_v4 direction, target, delta, reference, forward;
    struct MiniturretTurretFireVars *p = m->pvar;
    struct DamageRecord *desc;
    f32 scale;
    moby_point_position_us(m, 1, &reference);
    gravity_up(&m->position, &direction);
    if (p->unk_5C == 0.0f && p->unk_50 && (u8 *)&p->unk_68->bsphere) {
        desc = moby_damage_record_us(&p->unk_68->bsphere);
        target = p->unk_68->position;
        if (desc) {
            vec_scale_us(&forward, &p->unk_68->matrix[2], desc->aim_height);
            vec_add_ab(&target, &target, &forward);
        } else {
            target = *(vu0_v4 *)p->unk_68->pclass->unk_30;
            scale = p->unk_68->scale * 0.0009765625f;
            vec_scale_us(&target, &target, scale);
            target.w *= scale;
            vec_add_ab(&target, &p->unk_68->position, &target);
        }
        vec_sub_ab(&delta, &target, &reference);
        vec_set_length_us(&delta, &delta, item_weapon_rows_us.index[weapon_table_l01_us].speed * 0.016666668f);
        carry_position_by_delta(&delta, &delta, &reference);
        miniturret_shot_spawn_us(m, &delta);
        moby_play_sound_us(0, 0, m);
        p->unk_40 = miniturret_idle_time_us;
        p->unk_44 = 6;
        if (!moby_is_class_500_to_540_us(&p->unk_68->bsphere)) (p->timer)--;
        if ((s16)p->timer <= 0) m->state = 8;
        p->unk_5C = 1.0f / weapon_table_l01_us[item_weapon_rows_us.index].delay;
    }
}
/* localdecomp:end func_L01_0032BF28 */
