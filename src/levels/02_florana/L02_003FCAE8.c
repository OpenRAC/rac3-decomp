#include "common.h"
#include "vu0.h"

/* localdecomp:start func_L02_003FCAE8 */
typedef struct { u8 p0[0x30]; s32 kind; s32 scene_id; u8 p38[0xC]; s16 count; u8 p46[0x2A]; s32 f70; s32 f74; s32 f78; u8 p7C[0x124]; u8 *mobys[3]; u8 *f1AC; } S_3FCAE8;
extern S_3FCAE8 D_L02_001E5640;
extern u8 *D_L02_00237CB0[];
__asm__(".extern D_L02_001D6A90, 4");
extern f32 D_L02_001D6A90;
extern f32 D_L02_001D6A94;
extern f32 D_L02_001D6A98;
extern s32 D_001D545C;
extern u8 D_L02_001DE364;
extern u8 D_L02_001DE365;
extern u8 D_L02_001DE366;
extern void func_L01_00423AB8(void);
extern void func_003A58C0(u8 *, s32);
extern void func_003A7AF8(void);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00451DB8(u8 *, f32 *, s32, s32, f32);
extern void func_L01_00424168(void);
extern void func_L01_00404808(void *, void *);
extern void func_L02_003FBE40(void *, void *);
extern void func_0038CE20(void *, void *, f32);
extern void func_003C4C18(void *, f32);
extern void func_L01_004637C8(void *, void *, s32, s32, s32, s32, s32, s32);

/* Per-frame hook for Florana's cutscenes: applies class-specific effects to the scene's mobys
   (glow pulses, draw callbacks, hidden parts), and for particular scenes adds smoke puffs or
   sets a color (probably fog). */
void func_L02_003FCAE8(void) {
    s32 i;
    u8 *moby;
    s32 j;
    s16 oclass;

    func_L01_00423AB8();
    for (i = 0; i < D_L02_001E5640.count; i++) {
        moby = D_L02_001E5640.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) *(u16 *)(moby + 0x34) |= 0x800;
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L02_00237CB0[j] != 0; j++) {
                if (D_L02_00237CB0[j][0x63] != 0) D_L02_00237CB0[j][0x63] = 1;
            }
            func_003A58C0(moby, 0);
            func_L01_00404A10(func_003A7AF8, moby);
        }
        if (moby == 0) continue;
        oclass = *(s16 *)(moby + 0xAA);
        if (oclass == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                func_L01_00451DB8(moby, (f32 *)(*(u8 **)(moby + 0x68) + 0xC), 0x80AAAAD2, 0x80396464, 0.07330383f);
            }
        } else if (oclass == 0x1DEE || oclass == 0x19BC) {
            func_L01_00451DB8(moby, &D_L02_001D6A90, 0x80505080, 0x80404038, 0.038397245f);
        } else if (oclass == 0x1977) {
            func_L01_00451DB8(moby, &D_L02_001D6A94, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (oclass == 0x1766) {
            func_L01_00451DB8(moby, &D_L02_001D6A98, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (oclass == 0x195B || oclass == 0x1B58 || oclass == 0x195C || oclass == 0x175A) {
            func_L01_00404808(func_L01_00424168, moby);
        }
    }
    if (D_001D545C == 2) {
        S_3FCAE8 *scene = &D_L02_001E5640;
        if (scene->kind == 1) {
            if (scene->scene_id == 0x4AD) {
                vu0_v4 velocity, point, axes[3];
                u8 *actor = scene->mobys[0];
                func_L02_003FBE40(actor, axes);
                func_0038CE20(&point, axes, 0.2f);
                vec_add_ab(&point, actor + 0x10, &point);
                point.z += 1.1f;
                for (j = 0x18; j >= 0; j--) {
                    qzero(&velocity);
                    func_003C4C18(&velocity, 0.010000001f);
                    func_L01_004637C8(&point, &velocity, 0xC0507080, 0x253040, 0x43, 0x1E, 0x32, 0);
                }
            }
            return;
        } else if (scene->kind == 2) {
            if (scene->scene_id != 0x2CD) return;
        } else if (scene->kind == 3) {
            if (scene->scene_id != 1) return;
        } else {
            return;
        }
        D_L02_001DE364 = 0x9F;
        scene->f70 = 0x9F;
        D_L02_001DE365 = 0xAA;
        scene->f74 = 0xAA;
        D_L02_001DE366 = 0x77;
        scene->f78 = 0x77;
    }
}
/* localdecomp:end func_L02_003FCAE8 */
