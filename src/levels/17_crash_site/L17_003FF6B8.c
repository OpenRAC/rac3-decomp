#include "common.h"

/* localdecomp:start func_L17_003FF6B8 */
typedef struct { u8 p0[0x30]; s32 scene_num; s32 scene_frame; u8 p38[0xC]; s16 moby_count; u8 p46[0x15A]; u8 *mobys[3]; u8 *f1AC; } S_3FF6B8;
extern S_3FF6B8 D_L17_001E5CC0;
extern u8 *D_L17_00238330[];
__asm__(".extern D_L17_001D6A90, 4");
extern f32 D_L17_001D6A90;
extern f32 D_L17_001D6A94;
extern f32 D_L17_001D6A98;
extern s32 D_001D545C;
extern void func_L01_00423AB8(void);
extern void func_003A58C0(u8 *, s32);
extern void func_003A7AF8(void);
extern void func_L01_00404A10(void *, void *);
extern void func_L01_00451DB8(u8 *, f32 *, s32, s32, f32);
extern void func_L01_00424168(void);
extern void func_L01_00404808(void *, void *);
extern void func_L03_00411F50(u8 *, s32);

/* Per-frame update of the level 17 cutscenes: applies class-specific fix-ups to the playing
   scene's mobys (hidden parts, color pulses, draw callbacks) and, early in scene 2, adds smoke
   puffs to one of them. */
void func_L17_003FF6B8(void) {
    s32 i;
    u8 *moby;
    s32 j;
    s16 class_id;

    func_L01_00423AB8();
    for (i = 0; i < D_L17_001E5CC0.moby_count; i++) {
        moby = D_L17_001E5CC0.mobys[i];
        if (moby != 0 && *(s16 *)(moby + 0xAA) == 0xE29) *(u16 *)(moby + 0x34) |= 0x800;
        if (*(s16 *)(moby + 0xAA) == 0xD54) {
            moby[0x63] = 0;
            for (j = 0; D_L17_00238330[j] != 0; j++) {
                if (D_L17_00238330[j][0x63] != 0) D_L17_00238330[j][0x63] = 1;
            }
            func_003A58C0(moby, 0);
            func_L01_00404A10(func_003A7AF8, moby);
        }
        if (moby == 0) continue;
        class_id = *(s16 *)(moby + 0xAA);
        if (class_id == 0xFA0) {
            if (*(u8 **)(moby + 0x68) != 0) {
                func_L01_00451DB8(moby, (f32 *)(*(u8 **)(moby + 0x68) + 0xC), 0x80AAAAD2, 0x80396464, 0.07330383f);
            }
        } else if (class_id == 0x1DEE || class_id == 0x19BC) {
            func_L01_00451DB8(moby, &D_L17_001D6A90, 0x80505080, 0x80404038, 0.038397245f);
        } else if (class_id == 0x1977) {
            func_L01_00451DB8(moby, &D_L17_001D6A94, 0x8080AAAA, 0x80464646, 0.045378566f);
        } else if (class_id == 0x1766) {
            func_L01_00451DB8(moby, &D_L17_001D6A98, 0x80AAAAFF, 0x80646496, 0.13264504f);
        } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
            func_L01_00404808(func_L01_00424168, moby);
        }
    }
    if (D_001D545C == 0x11 && D_L17_001E5CC0.scene_num == 2 && D_L17_001E5CC0.scene_frame < 0x43C) {
        moby = D_L17_001E5CC0.f1AC;
        if (moby != 0) {
            func_L03_00411F50(moby, 0);
            func_L03_00411F50(moby, 1);
        }
    }
}
/* localdecomp:end func_L17_003FF6B8 */
