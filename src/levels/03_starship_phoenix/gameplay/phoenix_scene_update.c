#include "common.h"
#include "names/levels/boot_elf.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_03.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L03_004121B8 */
typedef struct CutsceneMoby {
    char pad0[0x34];
    unsigned short flags;
    char pad1[0x63 - 0x36];
    unsigned char b63;
    char pad2[4];
    int p68;
    char pad2b[3];
    unsigned char b6f;
    char pad3[0xAA - 0x70];
    short id;
} CutsceneMoby;
typedef struct PlayingScene {
    char pad0[0x30];
    int v30;
    int v34;
    char pad1[0x44 - 0x38];
    short n;
    char pad2[0x1A0 - 0x46];
    CutsceneMoby *list[8];
} PlayingScene;
extern PlayingScene phoenix_playing_scene;
extern CutsceneMoby *D_L03_00238E70[];
__asm__(".extern D_L03_00238E70, 16");
extern s32 level_current;
__asm__(".extern D_001D545C, 16");
extern u8 phoenix_pulse_phase_class_1dee[4];
__asm__(".extern D_L03_001D6AB0, 4");
extern u8 phoenix_pulse_phase_class_1977;
__asm__(".extern D_L03_001D6AB4, 16");
extern u8 phoenix_pulse_phase_class_1766;
__asm__(".extern D_L03_001D6AB8, 16");

extern void cutscene_joint_scale_by_class();
extern void update_ship_moby();
extern void draw_callback3_add();
extern void draw_ship_glass();
extern void moby_colour_pulse(void *, void *, unsigned, unsigned, float);
extern void draw_callback2_add();
extern void moby_joint2_glow_draw();
extern void phoenix_scene_exhaust_pair_spawn();
extern void glow_emitter_flicker_update();
extern void cutscene_moby_squash();
extern void moby_joint_smoke_emit();
extern void func_L03_00411778();

/* Per-frame extras for the scenes on level 3: gives the scene's mobys their color pulses and
   draw callbacks by class, then, depending on the scene number and frame, clears a few bytes on
   some of them and runs the particle and squash effects. */
void phoenix_scene_update(void) {
    int i;
    CutsceneMoby *scene_moby;
    int j;
    cutscene_joint_scale_by_class();
    for (i = 0; i < phoenix_playing_scene.n; i++) {
        scene_moby = phoenix_playing_scene.list[i];
        if (scene_moby != 0 && scene_moby->id == 0xE29) scene_moby->flags |= 0x800;
        if (scene_moby->id == 0xD54) {
            scene_moby->b63 = 0;
            for (j = 0; D_L03_00238E70[j] != 0; j++) {
                if (D_L03_00238E70[j]->b63 != 0) D_L03_00238E70[j]->b63 = 1;
            }
            update_ship_moby(scene_moby, 0);
            draw_callback3_add(draw_ship_glass, scene_moby);
        }
        if (scene_moby != 0) {
            if (scene_moby->id == 0xFA0) {
                if (scene_moby->p68 != 0)
                    moby_colour_pulse(scene_moby, scene_moby->p68 + 12, 0x80AAAAD2, 0x80396464, 0.07330383f);
            } else if (scene_moby->id == 0x1DEE || scene_moby->id == 0x19BC) {
                moby_colour_pulse(scene_moby, phoenix_pulse_phase_class_1dee, 0x80505080, 0x80404038, 0.038397245f);
            } else if (scene_moby->id == 0x1977) {
                moby_colour_pulse(scene_moby, &phoenix_pulse_phase_class_1977, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (scene_moby->id == 0x1766) {
                moby_colour_pulse(scene_moby, &phoenix_pulse_phase_class_1766, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (scene_moby->id == 0x195B || scene_moby->id == 0x1B58 || scene_moby->id == 0x195C || scene_moby->id == 0x175A) {
                draw_callback2_add(moby_joint2_glow_draw, scene_moby);
            }
        }
    }
    if (level_current == 3) {
        PlayingScene *scene = &phoenix_playing_scene;
        CutsceneMoby *actor;
        if (scene->v30 == 0) {
            scene->list[2]->b6f = 0;
            scene->list[4]->b6f = 0;
            scene->list[5]->b6f = 0;
            scene->list[3]->b63 = 0;
            if (scene->v34 < 0xC0) phoenix_scene_exhaust_pair_spawn(3);
        } else if (scene->v30 == 0xB) {
            glow_emitter_flicker_update(scene->list[4], 0x96, 0x40400000, 0x40404040);
            glow_emitter_flicker_update(scene->list[5], 0xC8, 0x40400000, 0x40404040);
            cutscene_moby_squash(scene->list[4], 0xD56, 0xD5C);
            cutscene_moby_squash(scene->list[5], 0xD56, 0xD5C);
        } else if (scene->v30 == 0xC) {
            if (scene->v34 >= 0) {
                actor = scene->list[5];
                if (actor != 0) {
                    moby_joint_smoke_emit(actor, 0);
                    moby_joint_smoke_emit(actor, 1);
                }
            }
        } else if (scene->v30 == 0xD) {
            if (scene->v34 < 0x167) {
                actor = scene->list[5];
                if (actor != 0) {
                    moby_joint_smoke_emit(actor, 0);
                    moby_joint_smoke_emit(actor, 1);
                }
            }
        } else if (scene->v30 == 0x11) {
            func_L03_00411778(0xCAD, 0xD09);
            if (scene->v34 >= 0x7D0) {
                actor = scene->list[7];
                if (actor != 0) {
                    moby_joint_smoke_emit(actor, 0);
                    moby_joint_smoke_emit(actor, 1);
                }
            }
        }
    }
}
/* localdecomp:end func_L03_004121B8 */
