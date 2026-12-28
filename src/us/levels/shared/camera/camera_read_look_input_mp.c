#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/globals_camera.h"
#include "structs/globals_movie.h"
#include "structs/camera_types.h"
#include "structs/mp_hero.h"

/* localdecomp:start func_L39_0056D288 */
extern struct MpGameCameraHeroes mp_game_camera_heroes_us[];
extern struct MpPlayerSettings mp_player_settings_us;
extern s32 net_camera_invert_x_us[][8];
extern s32 net_camera_invert_y_us[][8];
extern f32 D_L39_00242518[];
extern u8 *hero_local_get_us(s32);

/* Reads the player's look stick into x and y, applying the invert options, and substitutes stored
   automatic turn values when the stick is idle or locked out. */
void camera_read_look_input_mp_us(MpLookCamera *o, f32 *a1, f32 *a2) {
    CameraStickState *q = &o->unk_70->q;
    struct MpGameCameraHeroes *e = &mp_game_camera_heroes_us[o->player];
    s32 idx = ((struct MpHero *)hero_local_get_us(o->player))->player_index;
    f32 f;
#ifdef VERSION_KR
    f32 k = 1.0f / DEG_TO_RAD(40.0f);
#else
    f32 k = DEG_TO_RAD(40.0f);
#endif

    if (q->unk_10 & 1) {
        *a1 = 0;
    } else {
        *a1 = e->unk_134->unk_100;
        if (net_camera_invert_x_us[mp_player_settings_us.time[idx]][idx] == 0) *a1 = -*a1;
    }
    if (*a1 == 0) {
        if (q->unk_1C != 0) *a1 = q->unk_1C;
    } else {
        q->unk_14 = D_L39_00242518[o->player];
    }
    if (q->unk_10 & 2) {
        *a2 = 0;
#ifdef VERSION_KR
        if (*a2 == 0) *a2 = q->unk_24 * k;
#else
        if (*a2 == 0) *a2 = q->unk_24 / k;
#endif
    } else {
        f = e->unk_134->unk_104;
        *a2 = -f;
        if (net_camera_invert_y_us[mp_player_settings_us.time[idx]][idx] == 0) *a2 = f;
        if (*a2 == 0) *a2 = q->unk_24 / DEG_TO_RAD(40.0f);
    }
}
/* localdecomp:end func_L39_0056D288 */
