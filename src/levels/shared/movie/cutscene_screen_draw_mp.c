#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/mp_core.h"
#include "names/levels/shared.h"
#include "names/variants/levels/shared/movie/cutscene_screen_draw_mp.h"

/* localdecomp:start func_L39_005885C8 */
typedef int u128_005885C8 __attribute__((mode(TI)));
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V_005885C8;
typedef struct { u8 pad[0x34]; u16 flags; } CutsceneScreenMobyMp;
typedef struct {
    u128_005885C8 camera_pos;
    f32 rx, ry, rz;
    u8 pad1C[4];
    u128_005885C8 *verts;
    f32 su, sv;
    s32 quad_count;
    s32 x30;
    u8 pad34[0xC];
    CutsceneScreenMobyMp *mobys[4];
} CutsceneScreenDataMp;
typedef struct { u8 pad[0x50]; CutsceneScreenDataMp *s; } CutsceneScreenOwnerMp;
typedef struct { u128_005885C8 q[4]; } CutsceneMatrixMp;
typedef struct { u128_005885C8 q; } M1_005885C8;
typedef struct { u128_005885C8 q; u8 pad[0x10]; CutsceneMatrixMp m; } CutsceneViewCameraMp;
typedef struct { u8 pad[0xB0]; f32 xB0; } F_005885C8;
typedef struct { u128_005885C8 pos[4]; s32 rgba[4]; f32 uv[4][2]; long a, tex, c, d; } CutsceneScreenQuadMp;
typedef struct { u8 b[0x100]; } CutsceneMobyCopyMp;
typedef struct { CutsceneMatrixMp m; u128_005885C8 q; } CutsceneSavedCameraMp;

extern CutsceneScreenOwnerMp scene_player_mp;
extern CutsceneViewCameraMp view_camera_mp;
extern F_005885C8 mp_view_context;
extern CutsceneMatrixMp D_L39_00266740;
extern long D_L39_00240380_005885C8;
extern void *mp_moby_instances;
__asm__(".extern D_001D6EB0_sda, 8");
__asm__(".extern D_001D6EC0_sda, 8");
__asm__(".extern D_001D6ED0_sda, 8");
__asm__(".extern D_001D6EE0_sda, 8");
__asm__(".extern D_001D6E88_sda, 8");
__asm__(".extern D_001D6E98_sda, 8");
extern u128_005885C8 D_001D6EB0_sda __attribute__((section(".sdata")));
extern u128_005885C8 D_001D6EC0_sda __attribute__((section(".sdata")));
extern u128_005885C8 D_001D6ED0_sda __attribute__((section(".sdata")));
extern u128_005885C8 D_001D6EE0_sda __attribute__((section(".sdata")));
extern f32 D_001D6E88_sda[4] __attribute__((section(".sdata")));
extern f32 D_001D6E98_sda[4] __attribute__((section(".sdata")));
__asm__(".extern D_001D6F00_sda, 4");
extern s32 D_001D6F00_sda;

extern void func_L01_003EA9B8_005885C8(void);
extern void camera_scripted_check(void);
extern void moby_draw_setup(void);
extern void moby_clear_scratch_table(void);
extern void moby_save_scratch_table(void);
extern void moby_restore_scratch_table(void);
extern void moby_draw_finish(void);
extern void moby_draw_all(void);
extern void moby_pack_render_fields(void *, s32, s32, s32, s32);
extern void func_L39_005ABFE8(void *, s32);
extern void copy_qwords(void *, void *, s32);
extern void begin_texture_render(s32, s32);
extern void func_0013D5C0(void *);
extern void mp_sce_vu0_rot_matrix_x(void *, void *, f32);
extern void func_0013D7B0(void *, void *, f32);
extern void mp_sce_vu0_rot_matrix_z(void *, void *, f32);
extern void view_matrices_update(void);
extern void func_L01_00423040_005885C8(void);
extern void view_projection_setup_mp(void);
extern void packet_set_gs_register(s32, unsigned long);
extern void func_L01_004C5D68(void);
extern void fx_quad_draw(void *, s32, s32);
extern void draw_screen_glint(CutsceneScreenDataMp *, u128_005885C8 *, long);

/* Draws a cutscene frame that has picture screens: the world with the screen's mobys hidden,
   then those mobys again from the screen's own camera, then textured quads for the screen
   surfaces. Probably an in-world monitor. Without screen data it takes the plain path. */
void cutscene_screen_draw_mp(void) {
    CutsceneMobyCopyMp moby_copies[4];
    CutsceneSavedCameraMp saved_camera;
    CutsceneMatrixMp rotation;
    CutsceneScreenQuadMp quad;
    CutsceneScreenDataMp *screen;
    CutsceneScreenMobyMp *moby;
    CutsceneMobyCopyMp *copy;
    f32 saved_fov;
    s32 moby_count;
    s32 i;
    s32 k;
    s32 first_vertex;
    s32 quad_index;
    s32 q;

    func_L01_003EA9B8_005885C8();
    screen = scene_player_mp.s;
    if (screen != 0) {
        moby_count = 0;
        moby_draw_setup();
        moby_clear_scratch_table();
        moby_save_scratch_table();
        for (i = 0; i < 4; i++) {
            moby = screen->mobys[i];
            if (moby != 0) {
                moby_pack_render_fields(moby, 0x404040, 14, 0, 0);
                moby_count++;
                moby->flags |= 1;
            } else {
                break;
            }
        }
        func_L39_005ABFE8(mp_moby_instances, -1);
        for (i = 0; i < 4; i++) {
            moby = screen->mobys[i];
            if (moby != 0) {
                moby->flags &= ~1;
            } else {
                break;
            }
        }
        copy_qwords(&saved_camera.m, &view_camera_mp.m, 0x40);
        saved_camera.q = view_camera_mp.q;
        saved_fov = mp_view_context.xB0;
        ((void (*)(s32, s32, f32))begin_texture_render)(8, 8, 1.0f);
        func_0013D5C0(&rotation);
        mp_sce_vu0_rot_matrix_x(&rotation, &rotation, screen->rx);
        func_0013D7B0(&rotation, &rotation, screen->ry);
        mp_sce_vu0_rot_matrix_z(&rotation, &rotation, screen->rz);
        copy_qwords(&view_camera_mp.m, &rotation, 0x40);
        view_camera_mp.q = screen->camera_pos;
        view_matrices_update();
        D_L39_00266740.q[0] = D_001D6EB0_sda;
        D_L39_00266740.q[2] = D_001D6EC0_sda;
        D_L39_00266740.q[1] = D_001D6ED0_sda;
        D_L39_00266740.q[3] = D_001D6EE0_sda;
        if (moby_count == 1) {
            func_L39_005ABFE8(screen->mobys[0], 1);
        } else {
            copy = moby_copies;
            for (i = 0; i < 4; i++) {
                moby = screen->mobys[i];
                if (moby != 0) {
                    copy_qwords(copy, moby, 0x100);
                    copy++;
                }
            }
            func_L39_005ABFE8(moby_copies, moby_count);
        }
        func_L01_00423040_005885C8();
        mp_view_context.xB0 = saved_fov;
        view_projection_setup_mp();
        copy_qwords(&view_camera_mp.m, &saved_camera.m, 0x40);
        view_camera_mp.q = saved_camera.q;
        view_matrices_update();
        packet_set_gs_register(0x42, 0x8000000044UL);
        packet_set_gs_register(8, 5);
        func_L01_004C5D68();
        moby_restore_scratch_table();
        moby_draw_finish();
        quad_index = 0;
        first_vertex = 0;
        if (scene_player_mp.s->quad_count > 0) {
            do {
                quad.c = 0xFF9000000260UL;
                quad.tex = D_L39_00240380_005885C8;
                quad.a = 5;
                quad.d = 0x8000000044UL;
                quad.rgba[3] = D_001D6F00_sda;
                quad.rgba[2] = D_001D6F00_sda;
                quad.rgba[1] = D_001D6F00_sda;
                quad.rgba[0] = D_001D6F00_sda;
                for (k = 0, q = 0; k < 4; k++, q++) {
                    quad.uv[k][0] = screen->su * D_001D6E88_sda[k] + 0.5f;
                    quad.uv[k][1] = screen->sv * D_001D6E98_sda[k] + 0.5f;
                    *(quad.pos + k) = screen->verts[first_vertex + q];
                }
                fx_quad_draw(&quad, 0, 0);
                if (screen->x30 != 0) {
                    draw_screen_glint(screen, &screen->verts[first_vertex], D_L39_00240380_005885C8);
                }
                quad_index++;
                first_vertex += 4;
            } while (quad_index < scene_player_mp.s->quad_count);
        }
    } else {
        moby_draw_all();
    }
    camera_scripted_check();
}
/* localdecomp:end func_L39_005885C8 */
