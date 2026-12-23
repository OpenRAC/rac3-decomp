#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L07_003B0B08 (src/levels/07_annihilation_nation/L07_003AF398.c) */
/* localdecomp:start func_L07_003AF268 */
extern void enemy_l07_spawner_init(void *);
extern void class_sounds_stop(s32, void *);
extern void enemy_spawner_release(void *);
extern void enemy_spawner_follow_parts(void *);
extern void enemy_spawner_set_state(void *, s32);
extern s32 enemy_spawner_is_clear(void *);
extern void enemy_spawner_crush(void *);
extern f32 func_003BE6A8(f32, f32, f32);
extern void func_003C26C8(void *);

/* Per-frame update of a moby with a state switch: opens and closes a linked part by easing it
 * between 0 and -90 degrees, advancing states when the animation ends and stopping class sounds. */
void enemy_l07_spawner_update(void *arg0) {
    u8 *obj = (u8 *)arg0;
    u8 *vars;

    enemy_l07_spawner_init(obj);
    vars = *(u8 **)(obj + 0x68);
    switch (obj[0x20]) {
    case 1:
        break;
    case 3:
        if (obj[0x60] & 2) {
            class_sounds_stop(0, obj);
            enemy_spawner_release(obj);
            enemy_spawner_set_state(obj, 4);
        } else {
            enemy_spawner_follow_parts(obj);
        }
        break;
    case 4:
        *(f32 *)(vars + 0x48) = *(f32 *)(vars + 0x48) + 0.01f;
        if (*(f32 *)(vars + 0x48) >= 1.0f) {
            *(f32 *)(vars + 0x48) = 1.0f;
            class_sounds_stop(1, obj);
            enemy_spawner_set_state(obj, 2);
        }
        *(f32 *)(*(u8 **)(vars + 0x44) + 0xF0) = func_003BE6A8(0.0f, -1.5707964f, *(f32 *)(vars + 0x48));
        func_003C26C8(*(u8 **)(vars + 0x44));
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
        *(f32 *)(vars + 0x48) = *(f32 *)(vars + 0x48) - 0.01f;
        if (*(f32 *)(vars + 0x48) <= 0.0f) {
            *(f32 *)(vars + 0x48) = 0.0f;
            class_sounds_stop(1, obj);
            enemy_spawner_set_state(obj, 6);
        }
        *(f32 *)(*(u8 **)(vars + 0x44) + 0xF0) = func_003BE6A8(0.0f, -1.5707964f, *(f32 *)(vars + 0x48));
        func_003C26C8(*(u8 **)(vars + 0x44));
        break;
    case 6:
        if (obj[0x60] & 2) {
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
