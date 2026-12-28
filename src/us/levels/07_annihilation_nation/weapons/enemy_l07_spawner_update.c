#include "common.h"
#include "version.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "pvars/annihilation_nation.h"
#include "structs/moby.h"
#include "structs/annihilation_nation_records.h"

/* localdecomp:start func_L07_003AF268 */
extern void enemy_l07_spawner_init(void *);
extern void class_sounds_stop(s32, void *);
extern void enemy_spawner_release_us(void *);
extern void enemy_spawner_follow_parts(void *);
extern void enemy_spawner_set_state(void *, s32);
extern s32 enemy_spawner_is_clear(void *);
extern void enemy_spawner_crush(void *);
extern f32 cosine_ease_us(f32, f32, f32);
extern void moby_update_bounds_us(void *);

/* Per-frame update of a moby with a state switch: opens and closes a linked part by easing it
 * between 0 and -90 degrees, advancing states when the animation ends and stopping class sounds. */
void enemy_l07_spawner_update_us(struct Moby *moby) {
    struct Moby *obj = moby;
    struct EnemySpawnerVars *vars;

    enemy_l07_spawner_init(obj);
    vars = obj->pvar;
    switch (obj->state) {
    case 1:
        break;
    case 3:
        if (obj->anim_flags & 2) {
#ifdef VERSION_ASIA
            moby_anim_frame_number(obj); /* the result is not used */
#endif
            class_sounds_stop(0, obj);
            enemy_spawner_release_us(obj);
            enemy_spawner_set_state(obj, 4);
        } else {
            enemy_spawner_follow_parts(obj);
        }
        break;
    case 4:
        vars->unk_48 = vars->unk_48 + 0.01f;
        if (vars->unk_48 >= 1.0f) {
            vars->unk_48 = 1.0f;
            class_sounds_stop(1, obj);
            enemy_spawner_set_state(obj, 2);
        }
        ((struct EnemyL07SpawnerRecord *)vars->attached_44)->unk_F0 = cosine_ease_us(0.0f, -DEG_TO_RAD(90.0f), vars->unk_48);
        moby_update_bounds_us(vars->attached_44);
        break;
    case 2:
        if (enemy_spawner_is_clear(obj) != 0) {
            enemy_spawner_set_state(obj, 5);
        }
        break;
    case 5:
        if (enemy_spawner_is_clear(obj) == 0) {
            enemy_spawner_set_state(obj, 4);
            break;
        }
        vars->unk_48 = vars->unk_48 - 0.01f;
        if (vars->unk_48 <= 0.0f) {
            vars->unk_48 = 0.0f;
            class_sounds_stop(1, obj);
            enemy_spawner_set_state(obj, 6);
        }
        ((struct EnemyL07SpawnerRecord *)vars->attached_44)->unk_F0 = cosine_ease_us(0.0f, -DEG_TO_RAD(90.0f), vars->unk_48);
        moby_update_bounds_us(vars->attached_44);
        break;
    case 6:
        if (obj->anim_flags & 2) {
            class_sounds_stop(0, obj);
            enemy_spawner_crush(obj);
            enemy_spawner_set_state(obj, 1);
        } else {
            enemy_spawner_follow_parts(obj);
        }
        break;
    }
}
/* localdecomp:end func_L07_003AF268 */
