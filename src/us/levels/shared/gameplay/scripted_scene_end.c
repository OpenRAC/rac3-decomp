#include "names/us/levels/frontbin.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "common.h"
#include "vu0.h"
#include "structs/gameplay_types.h"
#include "structs/vehicles_types.h"
#include "structs/moby.h"
#include "structs/stream.h"
extern f32 D_L01_001DF9D0_004B6188[1];
extern s32 D_L01_001DF9D8_004B6188[1];
extern u8 D_L01_001DFA64_004B6188;
extern u8 D_L01_001DFA65_004B6188;
extern u8 D_L01_001DFA66_004B6188;
extern f32 D_L01_001DFA68_004B6188;
extern f32 D_L01_001DFA6C_004B6188;
extern f32 D_L01_001DFA70_004B6188;
extern s32 D_L01_001D6720_004B6188;
extern StreamState sound_stream_state_us;
extern s32 D_L01_001DF9DC_004B6188;
extern s32 D_L01_001DF9E0_004B6188;
extern void whip_rope_set_hidden(s32);

/* localdecomp:start func_L01_004B6188 */


typedef struct {
    u8 pad0[0x10];
    f32 position[2];
    f32 unk_18;
    u8 pad1C[4];
    f32 angles[4];
    u8 pad30[0x14];
    s16 unk_44;
    s16 unk_46;
    u8 pad48[0x28];
    s32 unk_70;
    s32 unk_74;
    s32 unk_78;
    u8 pad7C[4];
    f32 unk_80;
    f32 unk_84;
    f32 unk_88;
    f32 unk_8C;
    u8 pad90[0x110];
    struct Moby *unk_1A0[1];
} PlayingSceneState;


extern PlayingSceneState D_L01_001E6E00_004B6188;
extern struct Hero hero_us;
extern f32 D_L01_001DFA74_004B6188;
__asm__(".extern D_L01_001DFA74_004B6188, 4");
extern f32 D_L01_001E76B0_004B6188[];
extern u8 *D_L01_001DFC94_004B6188[] __attribute__((section(".sdata")));
extern SceneEndCallback D_L01_001D6724_004B6188;
__asm__(".extern D_L01_001D6724_004B6188, 16");
extern void *D_L01_001D6728_004B6188;
__asm__(".extern D_L01_001D6728_004B6188, 4");
extern s32 D_L01_001EA8A0_004B6188[];
extern s32 D_L01_001D6690_004B6188;
__asm__(".extern D_L01_001D6690_004B6188, 4");

extern void fade_to_black_us(s32);
extern void func_L01_0045CEB8(void);
extern void func_L01_0045CE70_004B6188(f32);
extern void packet_buffers_set_size_us(void);
extern void cutscene_classes_unload(void);
extern void screen_fade_in_start(s32, f32);
extern void fog_apply_us(s32);
extern void view_projection_setup_us(void);
extern void moby_remove_us(void *);
extern void func_L01_00500F10_004B6188(s32);
extern f32 raycast_down_height_us(f32 *, s32, s32, f32);
extern void hero_update_item_visibility(void);
extern void hero_teleport(f32 *, f32 *, s32, s32);
extern void talk_tree_step(void *, void *, s32);
extern void music_set_active_track_value(s32);
extern void sequence_ship_show(void);


/* Ends the in-engine scene: fades, restores the saved settings and camera, removes the scene's
   objects, puts the hero back on the ground and runs any pending completion callback. */
void scripted_scene_end_us(void) {
    s32 i;

    if (D_L01_001DF9D0_004B6188[0] < 0.5f) {
        fade_to_black_us(8);
    } else {
        fade_to_black_us(2);
    }
    if (sound_stream_state_us.channels[1].state != 6 && sound_stream_state_us.channels[1].state != 7) {
        sound_stream_state_us.channels[1].state = 5;
    }
    if (sound_stream_state_us.channels[2].state != 6 && sound_stream_state_us.channels[2].state != 7) {
        sound_stream_state_us.channels[2].state = 5;
    }
    func_L01_0045CEB8();
    func_L01_0045CE70_004B6188(1.0f);
    packet_buffers_set_size_us();
    cutscene_classes_unload();
    D_L01_001DF9DC_004B6188 = 0;
    D_L01_001DF9E0_004B6188 = 0;
    D_L01_001DF9D8_004B6188[0] = 0;
    D_L01_001D6720_004B6188 = 0;
    screen_fade_in_start(0, 15.0f);
    front_reset_frame_draw_counts_us();
    D_L01_001DFA64_004B6188 = D_L01_001E6E00_004B6188.unk_70;
    D_L01_001DFA65_004B6188 = D_L01_001E6E00_004B6188.unk_74;
    D_L01_001DFA66_004B6188 = D_L01_001E6E00_004B6188.unk_78;
    D_L01_001DFA68_004B6188 = D_L01_001E6E00_004B6188.unk_80;
    D_L01_001DFA6C_004B6188 = D_L01_001E6E00_004B6188.unk_84;
    D_L01_001DFA70_004B6188 = D_L01_001E6E00_004B6188.unk_88;
    D_L01_001DFA74_004B6188 = D_L01_001E6E00_004B6188.unk_8C;
    fog_apply_us(0);
    D_L01_001E76B0_004B6188[0] = 0.62f;
    view_projection_setup_us();
    for (i = 0; i < D_L01_001E6E00_004B6188.unk_44; i++) {
        struct Moby *e = D_L01_001E6E00_004B6188.unk_1A0[i];
        if (e != 0) {
            (*(SceneEndMobyClass **)&e->pclass)->timer--;
            (*(SceneEndMobyClass **)&e->pclass)->unk_48[(*(SceneEndMobyClass **)&e->pclass)->timer] = 0;
            *(s32 *)&e->pvar = 0;
            moby_remove_us(e);
            D_L01_001E6E00_004B6188.unk_1A0[i] = 0;
        }
    }
    whip_rope_set_hidden(0);
    if (hero_us.body_moby != 0) {
        func_L01_00500F10_004B6188(1);
        {
            f32 f = raycast_down_height_us(&hero_us.pos.x, 0, 0, 0.5f);
            if (f > 2.0f && fabsf(hero_us.pos.z - f) < 4.5f) {
                hero_us.pos.z = f;
            }
        }
        hero_us.look_cam_ready = 0;
        hero_update_item_visibility();
        if (D_L01_001E6E00_004B6188.unk_46 != 0) {
            f32 g = raycast_down_height_us(D_L01_001E6E00_004B6188.position, 0, 0, 0.5f);
            if (g > 2.0f && fabsf(D_L01_001E6E00_004B6188.unk_18 - g) < 2.0f) {
                D_L01_001E6E00_004B6188.unk_18 = g;
            }
            hero_teleport(D_L01_001E6E00_004B6188.position, D_L01_001E6E00_004B6188.angles, 0, 1);
        }
    }
    if (D_L01_001DFC94_004B6188[1] != 0) {
        ((DataView *)D_L01_001DFC94_004B6188[1])->unk_34 &= 0xFFFE;
        if (D_L01_001DFC94_004B6188[1] != 0) {
            u8 *p = D_L01_001DFC94_004B6188[1];
            void *q = D_L01_001DFC94_004B6188[2];
            D_L01_001DFC94_004B6188[1] = 0;
            D_L01_001DFC94_004B6188[2] = 0;
            talk_tree_step(p, q, 1);
        }
    }
    music_set_active_track_value(0x1e);
    if (D_L01_001D6724_004B6188.fn != 0 && D_L01_001EA8A0_004B6188[0] == 0 && D_L01_001D6690_004B6188 != 2 &&
        D_L01_001D6690_004B6188 != 1) {
        D_L01_001D6724_004B6188.fn(D_L01_001D6728_004B6188);
        D_L01_001D6724_004B6188.fn = 0;
        D_L01_001D6724_004B6188.arg = 0;
    }
    sequence_ship_show();
}
/* localdecomp:end func_L01_004B6188 */
