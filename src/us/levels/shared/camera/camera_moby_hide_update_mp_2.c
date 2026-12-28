#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/camera.h"
#include "structs/globals_camera.h"

extern struct GameCamera mp_game_cameras_us[];
extern s32 D_L39_002412A8;
extern struct LevelCamerasMp *level_cameras_mp_us;
extern struct Moby *mp_moby_instances_us;
extern struct Moby *mp_moby_instances_last_us;
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);

/* localdecomp:start func_L39_00572C20 */
typedef struct {
    u8 pad0[0x7E];
    s16 ending;
    u8 pad80[4];
    s16 level_cameras_index;
    u8 pad86[0xE];
    s32 player;
} CameraMobyHideCheckObjectMp;


extern s32 mp_last_local_player_index_us;
extern f32 D_L39_0024BAD0_00572C20;

typedef struct {
    /* 0x00 */ u8 pad_00[0x44];
    /* 0x44 */ s16 unk_44;
} CameraMobyHideUpdateMp2Data;


/* Check of the class 0x21 camera: once the game mode is 0 again, restores the field of view, ends
   the camera with a cut and unhides the moby classes its update hid. */
void camera_moby_hide_check_mp_us(CameraMobyHideCheckObjectMp *self) {
    struct Moby *p;
    CameraMobyHideUpdateMp2Data *t;
    struct Moby *end;
    if (self->player > 0) return;
    if (D_L39_002412A8 != 0) return;
    t = (u8 *)level_cameras_mp_us[self->level_cameras_index].info;
    if (mp_last_local_player_index_us != 0) {
        D_L39_0024BAD0_00572C20 = 0.0f;
    } else {
        t->unk_44 = 0x1E;
    }
    camera_fov_set_us(0, 0, 0, DEG_TO_RAD(63.6f), 0.005f, 0.2f, 0.0f);
    self->ending = 4;
    (mp_game_cameras_us + self->player)->reset_timer = 3;
    for (p = mp_moby_instances_us; p < mp_moby_instances_last_us; p++) {
        s32 h = p->oclass;
        if (h == 0x171C || h == 0x18CB || h == 0x18CC || h == 0x18CF || h == 0x18CD ||
            h == 0x1ADC || h == 0x16DB || h == 0x1CFC || h == 0x1E68 || h == 0x1E07 ||
            h == 0x1CFB || h == 0x1E77 || h == 0x1E78 || h == 0x1CFD || h == 0x1CFE ||
            h == 0x1E4C || h == 0x1E65 || h == 0x1E4D || h == 0x1E69 || h == 0x1E59 ||
            h == 0x1E7A || h == 0x1E83 || h == 0x109D || h == 0x109A || h == 0x109E ||
            h == 0x109F || h == 0x1A1B || h == 0x1A91 || h == 0x1094 || h == 0x1087 ||
            h == 0x1096 || h == 0x1089 || h == 0x108A || h == 0x18AB || h == 0x18DF ||
            h == 0x1098 || h == 0x1099 || h == 0x10A4 || h == 0x10A5 || h == 0x10A7 ||
            h == 0x1BDD || h == 0x1BDE) {
            if ((*(unsigned long *)&p->update_dist & 0x104000000000L) != 0x4000000000L) {
                p->mode_flags &= 0xFFFE;
            }
        }
    }
}
/* localdecomp:end func_L39_00572C20 */
