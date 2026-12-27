#include "common.h"
#include "names/us/boot_elf.h"

/*
 * NTSC-U version of `draw_ship_glass` in src/boot_elf/text/movie/update_cutscene.c: (boot_elf): 50
 * -> 60; 50 -> 60; 50 -> 60.
 */
#include "common.h"


#define QZERO(p) __asm__ __volatile__("sq $0,0x0(%0)" : : "r"(p))
extern void func_U_0038D148_003A6C90(void *, void *, f32);
#include "vu0.h"
#include "structs/hero.h"
#include "structs/moby.h"
#include "structs/movie_types.h"
extern void draw_ship_glass();
extern s32 game_mode_us;
/* localdecomp:start func_U_003A7DB0 */
#include "vu0.h"
typedef struct {
    /* 0x000 */ u8 pad[0x140];
    /* 0x140 */ f32 x, y;
} ShipGlassCamera;
__asm__(".extern D_U_001D5B94_003A7EF8, 16");
extern s32 D_U_001D5B94_003A7EF8;
__asm__(".extern D_U_001D6EE0, 4");
extern s32 D_U_001D6EE0;
__asm__(".extern D_U_001D6EE4, 4");
extern s32 D_U_001D6EE4;
__asm__(".extern D_U_001D6EE8, 4");
extern s32 D_U_001D6EE8;
extern s16 ship_sequence_mode_us[];
extern ShipGlassCamera D_U_00222340_003A7EF8;
extern vu0_v4 D_U_00222480_003A7EF8;
extern ShipGlassVertex D_U_0022DA40[];
extern ShipGlassUv D_U_0022DCF0[];
extern ShipGlassUv D_U_0022DE48[];
extern vu0_v4 D_U_00334450[];
extern vu0_v4 D_U_00334960[];
extern ShipGlassIndex D_U_00334700[][4];
extern long fx_tex0(s32);
extern void moby_joint_matrix(u8 *, s32, u8 *);
extern s32 timer_tick(void *);
extern void vec4_transform(void *, void *, void *);
extern void vec_set_length(void *, void *, f32);
extern f32 vec3_dot(void *, void *);
extern void fx_quad_draw(void *, s32, s32);
/* Draw callback for the ship: draws a translucent 38-quad mesh over it with environment-mapped
   texture coordinates, giving a reflective sheen (probably the cockpit glass). When the ship is
   far from the camera the reflection freezes, and it blends back over 60 frames. */
void draw_ship_glass(struct Moby *arg) {
    ShipGlassQuad q;
    vu0_v4 mtx[4];
    vu0_v4 nrm_w;
    vu0_v4 ref;
    vu0_v4 eye;
    vu0_v4 *verts;
    vu0_v4 *norms;
    ShipGlassIndex (*quads)[4];
    s32 nverts;
    s32 nquads;
    s32 col;
    s32 show;
    s32 i;
    s32 j;
    f32 blend;
    f32 m;
    f32 u;
    long tex;

    nverts = 43;
    nquads = 38;
    verts = D_U_00334450;
    norms = D_U_00334960;
    quads = D_U_00334700;
    tex = fx_tex0(0x15);
    col = 0x3CA5A281;
    if (D_U_001D5B94_003A7EF8 == 2) col = 0x28A5A281;
    q.unk_80 = 0xFF9000000260UL;
    q.tex = tex;
    q.unk_88 = 0x8000000044UL;
    q.unk_70 = 0;
    q.col[3] = col;
    q.col[2] = col;
    q.col[1] = col;
    q.col[0] = col;
    moby_joint_matrix(arg, 0, (u8 *)mtx);
    show = 0;
    if (D_U_001D5B94_003A7EF8 == 0 || D_U_001D5B94_003A7EF8 == 2) {
        if (fabs_asm(D_U_00222340_003A7EF8.x - arg->position.x) < 16.0f
            && fabs_asm(D_U_00222340_003A7EF8.y - arg->position.y) < 16.0f) show = 1;
    } else {
        show = 1;
    }
    if (game_mode_us == 6 && ship_sequence_mode_us[0] == 2) show = 0;
    if (show || D_U_001D6EE0 == 1) {
        D_U_001D6EE4 = 1;
        timer_tick(&D_U_001D6EE8);
        blend = (f32)D_U_001D6EE8 / 60.0f;
        for (i = 0; i < nverts; i++) {
            vec4_transform(&D_U_0022DA40[i], &verts[i], mtx);
            vec_sub_ab(&eye, &D_U_0022DA40[i], &D_U_00222480_003A7EF8);
            vec_set_length(&eye, &eye, 1.0f);
            vec4_transform(&nrm_w, &norms[i], mtx);
            vec_set_length(&nrm_w, &nrm_w, 0.1f);
            func_U_0038D148_003A6C90(&ref, &nrm_w, vec3_dot(&nrm_w, &eye) * 2.0f);
            vec_sub_ab(&ref, &eye, &ref);
            vec_set_length(&ref, &ref, 1.0f);
            ref.z += 1.0f;
            m = sqrt_asm(ref.z + ref.z) * 2.0f;
            if (D_U_001D6EE0 == 1 || D_U_001D6EE8 == 0) {
                D_U_0022DCF0[i].u = ref.x / m + 0.5f;
                D_U_0022DCF0[i].v = ref.y / m + 0.5f;
            } else {
                u = ref.x / m + 0.5f;
                D_U_0022DCF0[i].u = u + (D_U_0022DE48[i].u - u) * blend;
                u = ref.y / m + 0.5f;
                D_U_0022DCF0[i].v = u + (D_U_0022DE48[i].v - u) * blend;
            }
        }
        if (D_U_001D6EE0 == 1) D_U_001D6EE0 = 2;
    } else {
        if (D_U_001D6EE4 == 1) {
            D_U_001D6EE4 = 0;
            for (i = 0; i < nverts; i++) {
                D_U_0022DE48[i].u = D_U_0022DCF0[i].u;
                D_U_0022DE48[i].v = D_U_0022DCF0[i].v;
                vec4_transform(&D_U_0022DA40[i], &verts[i], mtx);
            }
        } else {
            for (i = 0; i < nverts; i++) {
                vec4_transform(&D_U_0022DA40[i], &verts[i], mtx);
            }
        }
        D_U_001D6EE8 = 60;
    }
    for (i = 0; i < nquads; i++) {
        for (j = 0; j < 4; j++) {
            s32 k = quads[i][j].i;
            q.v[j].q = D_U_0022DA40[k].q;
            q.uv[j][0] = D_U_0022DCF0[k].u;
            q.uv[j][1] = D_U_0022DCF0[k].v;
        }
        fx_quad_draw(&q, 0, 0);
    }
}
/* localdecomp:end func_U_003A7DB0 */
