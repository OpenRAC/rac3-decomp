#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/globals_camera.h"
#include "structs/camera_types.h"

extern struct LevelCamerasMp *level_cameras_mp_us;
extern void copy_memory_aligned_us(void *, void *, s32);

/* localdecomp:start func_L39_00572858 */


typedef struct {
    u8 pad0[0x44];
    s16 timer;
    s16 timer2;
    u16 counter;
} CameraMobyHideVarsMp;


extern struct Moby *mp_moby_instances_us;
extern struct Moby *mp_moby_instances_last_us;
extern f32 screen_fade_mp_us[] __attribute__((section(".sdata")));
extern f32 angle_add_us(f32, f32);
extern void camera_fov_set_us(s32, s32, s32, f32, f32, f32, f32);
extern void matrix_from_angles_us(void *, void *);

/* Update of the class 0x21 camera: hides a fixed list of moby classes (sets mode bit 1), slowly
   turns, applies the fade-in or fade-out level and rebuilds the camera basis from its angles. */
void camera_moby_hide_update_mp_us(CameraMobyHideObjectMp *self) {
    f32 buf[16];
    CameraMobyHideVarsMp *o;
    struct Moby *p;
    f32 v;
    f32 w;
    if (self->unk_94 > 0) return;
    o = (CameraMobyHideVarsMp *)level_cameras_mp_us[self->unk_84].info;
    for (p = mp_moby_instances_us; p < mp_moby_instances_last_us; p++) {
        s16 h = p->oclass;
        if (h == 0x171C || h == 0x18CB || h == 0x18CC || h == 0x18CF || h == 0x18CD ||
            h == 0x1ADC || h == 0x16DB || h == 0x1CFC || h == 0x1E68 || h == 0x1E07 ||
            h == 0x1CFB || h == 0x1E77 || h == 0x1E78 || h == 0x1CFD || h == 0x1CFE ||
            h == 0x1E4C || h == 0x1E65 || h == 0x1E4D || h == 0x1E69 || h == 0x1E59 ||
            h == 0x1E7A || h == 0x1E83 || h == 0x109D || h == 0x109A || h == 0x109E ||
            h == 0x109F || h == 0x1A1B || h == 0x1A91 || h == 0x1094 || h == 0x1087 ||
            h == 0x1096 || h == 0x1089 || h == 0x108A || h == 0x18AB || h == 0x18DF ||
            h == 0x1098 || h == 0x1099 || h == 0x10A4 || h == 0x10A5 || h == 0x10A7 ||
            h == 0x1BDD || h == 0x1BDE) {
            p->mode_flags |= 1;
        }
    }
    self->angle = angle_add_us(self->angle, DEG_TO_RAD(15.0f) * NTSC_FRAME_TIME);
    o->counter++;
    camera_fov_set_us(0, 0, 0, DEG_TO_RAD(70.0f), 0.005f, 0.2f, 0.0f);
    if (o->timer >= 0) {
        v = (f32)o->timer / 30.0f;
        if (v > 1.0f) v = 1.0f;
        if (v < 0.0f) v = 0.0f;
        screen_fade_mp_us[0] = v;
        o->timer--;
    }
    if (o->timer2 >= 0) {
        w = (f32)o->timer2 / 30.0f;
        if (w > 1.0f) w = 1.0f;
        if (w < 0.0f) w = 0.0f;
        screen_fade_mp_us[0] = 1.0f - w;
        o->timer2--;
    }
    matrix_from_angles_us(buf, self->unk_40);
    copy_memory_aligned_us(self, buf, 0x30);
}
/* localdecomp:end func_L39_00572858 */
