#include "common.h"
#include "names/us/levels/level_07.h"
#include "names/us/levels/shared.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
#include "structs/cutscene.h"

/* localdecomp:start func_U_L07_00422138 */
#include "vu0.h"

extern CutscenePlayback annihilation_playing_scene_us;
extern u8 *D_U_00238870[];
extern s32 level_current_us;
__asm__(".extern D_001D545C, 16");
extern f32 annihilation_pulse_phase_class_1dee_us[2];
__asm__(".extern D_U_001D6A90, 8");
extern f32 annihilation_pulse_phase_class_1977_us;
__asm__(".extern D_U_001D6A94, 16");
extern f32 annihilation_pulse_phase_class_1766_us;
__asm__(".extern D_U_001D6A98, 16");
typedef struct {
    u8 pad_00[0x2C];
    s32 unk_2C;
    u8 pad_30[0x10];
    f32 unk_40;
    u8 pad_44[4];
    s32 unk_48;
} Fx_001E1EC0;

extern Fx_001E1EC0 D_U_001E1EC0;

extern void func_U_00421AC0();
extern void func_U_004A6D88(struct Moby *, s32);
extern void func_U_004AB8D0();
extern void func_U_004220B0();
extern void func_U_00403C00(void *, void *);
extern void func_U_004039F8(void *, void *);
extern void func_U_0044F0A8(struct Moby *, void *, s32, s32, f32);
extern void func_U_00421C50(s32, s32, s32);
extern void func_U_00421ED0(u8 *, s32);
extern f32 func_U_00440E30(f32, f32);
extern void func_U_00449618(void *, f32);
extern void func_U_0040CA00(void *, void *, f32);
extern u8 *func_U_003AC0A0(u8 *, void *, void *, s32, s32, s32, s32, f32, f32);
extern void func_U_0032CC58(void *, s32, s32, s32, s32, s32, s32, s32, f32, f32, f32, f32,
                              s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    /* 0x00 */ u8 pad_00[0x10];
    /* 0x10 */ vu0_v4 unk_10;
} AnnihilationCutsceneUpdateData;


/*
 * Per-frame extras for the scenes of Annihilation Nation: gives the scene's mobys their color
 * pulses and draw callbacks by class.
 */
void annihilation_level_update_us(void) {
    s32 i;
    struct Moby *obj;
    u8 *o;
    s32 j;
    vu0_v4 tmp;
    vu0_v4 v;
    vu0_v4 *q1;
    vu0_v4 *q2;

    func_U_00421AC0();
    for (i = 0; i < annihilation_playing_scene_us.actor_count; i++) {
        obj = annihilation_playing_scene_us.actors[i];
        if (obj != 0 && obj->oclass == 0xE29) {
            obj->mode_flags |= 0x800;
        }
        if (obj->oclass == 0xD54) {
            obj->metal_dist = 0;
            for (j = 0; D_U_00238870[j] != 0; j++) {
                if (D_U_00238870[j][0x63] != 0) {
                    D_U_00238870[j][0x63] = 1;
                }
            }
            func_U_004A6D88(obj, 0);
            func_U_00403C00(func_U_004AB8D0, obj);
        }
        if (obj != 0) {
            if (obj->oclass == 0xFA0) {
                if (obj->pvar != 0) {
                    func_U_0044F0A8(obj, (u8 *)obj->pvar + 0xC, 0x80AAAAD2, 0x80396464,
                                      DEG_TO_RAD(210.0f) * NTSC_FRAME_TIME);
                }
            } else if (obj->oclass == 0x1DEE || obj->oclass == 0x19BC) {
                func_U_0044F0A8(obj, annihilation_pulse_phase_class_1dee_us, 0x80505080, 0x80404038,
                                  DEG_TO_RAD(110.0f) * NTSC_FRAME_TIME);
            } else if (obj->oclass == 0x1977) {
                func_U_0044F0A8(obj, &annihilation_pulse_phase_class_1977_us, 0x8080AAAA, 0x80464646,
                                  DEG_TO_RAD(130.0f) * NTSC_FRAME_TIME);
            } else if (obj->oclass == 0x1766) {
                func_U_0044F0A8(obj, &annihilation_pulse_phase_class_1766_us, 0x80AAAAFF, 0x80646496,
                                  DEG_TO_RAD(380.0f) * NTSC_FRAME_TIME);
            } else if (obj->oclass == 0x195B || obj->oclass == 0x1B58 ||
                       obj->oclass == 0x195C || obj->oclass == 0x175A) {
                func_U_004039F8(func_U_004220B0, obj);
            }
        }
    }
    if (level_current_us != 7) {
        return;
    }
    switch (annihilation_playing_scene_us.slot) {
    case 1:
        func_U_00421C50(0x3E8, 0, 3);
        if (annihilation_playing_scene_us.frame >= 0) {
            o = annihilation_playing_scene_us.actors[6];
            if (o != 0) {
                func_U_00421ED0(o, 0);
                func_U_00421ED0(o, 1);
            }
        }
        break;
    case 2:
        if (annihilation_playing_scene_us.frame >= 0) {
            o = annihilation_playing_scene_us.actors[3];
            if (o != 0) {
                func_U_00421ED0(o, 0);
                func_U_00421ED0(o, 1);
            }
        }
        break;
    case 4:
        if ((u32)(annihilation_playing_scene_us.frame - 2300) < 21) {
            o = annihilation_playing_scene_us.actors[0];
            if (o != 0) {
                q1 = &tmp;
                tmp = ((AnnihilationCutsceneUpdateData *)o)->unk_10;
                tmp.x = tmp.x + func_U_00440E30(-3.5f, 3.5f);
                tmp.y = tmp.y + func_U_00440E30(-3.5f, 3.5f);
                tmp.z = tmp.z + 4.0f;
                func_U_00449618(q1, 0.1f);
                vec_sub_ba(&v, o + 0x10, &tmp);
                func_U_0040CA00(&v, &v, 1.0f);
                func_U_003AC0A0(0, q1, &v, 0x60FF1010, 0x60DDDDDD, 0x7F1010, 0xFF1010, 0.0f, 0.65f);
            }
        }
        if ((u32)(annihilation_playing_scene_us.frame - 2320) < 6) {
            q2 = &tmp;
            tmp = ((AnnihilationPlayingSceneObjs *)annihilation_playing_scene_us.actors[0])->position;
            tmp.z = tmp.z + 0.3f;
            func_U_00449618(q2, 0.1f);
            D_U_001E1EC0.unk_40 = func_U_00440E30(0.1f, 0.2f);
            D_U_001E1EC0.unk_48 = 40;
            D_U_001E1EC0.unk_2C = 0;
            func_U_0032CC58(q2, 1, 0x19, 0x14, 0x14, 0x14, 0x2D, 2, 1.0f, 0.0f, 0.0f, 2.0f,
                              1, 1, 1, 0, 1, 0, 0x1010000, 0, 0x388EF7, 0x63F7, 0x407FFF, 0x20FF, 0x8FFF, 0x3064FF,
                              0x7F60A0FF, 0x280000FF, 0x3064FF, 0);
        }
        break;
    }
}
/* localdecomp:end func_U_L07_00422138 */
