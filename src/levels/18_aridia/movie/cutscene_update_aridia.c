#include "common.h"

/* localdecomp:start func_L18_00436E90 */
typedef struct { u8 p0[0x34]; u16 mode_flags; u8 p36[0x2D]; u8 b63; u8 p64[4]; u8 *pvars; u8 p6C[0x3E]; s16 class_id; } M_436E90;
typedef struct { u8 p0[0x30]; s32 scene_num; s32 scene_frame; u8 p38[0xC]; s16 moby_count; u8 p46[0x15A]; M_436E90 *mobys[1]; } S_436E90;
typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) V4_436E90;
typedef int q_436E90 __attribute__((mode(TI)));
extern S_436E90 D_L18_001E6E00;
extern M_436E90 *D_L18_0023ACF0[];
extern u8 D_L18_001D6AE0[4];
__asm__(".extern D_L18_001D6AE0, 4");
extern u8 D_L18_001D6AE4[4];
extern u8 D_L18_001D6AE8[4];
extern s32 D_001D545C;
extern void func_L01_00423AB8(void);
extern void func_003A58C0(void *, s32);
extern void func_L01_00404A10(void *, void *);
extern void func_003A7AF8(void *);
extern void func_L01_00451DB8(void *, void *, s32, s32, f32);
extern void func_L01_00404808(void *, void *);
extern void func_L01_00424168(void *);
extern void func_L08_004070C0(s32, void *, s32, s32, s32, s32, s32, s32, f32, f32, s32);
/* Per-frame update of the Aridia cutscenes: applies class-specific fix-ups to the playing
   scene's mobys (hidden parts, color pulses, draw callbacks) and triggers a burst effect on two
   frames of scene 0. */
void func_L18_00436E90(void) {
    s32 i;
    func_L01_00423AB8();
    for (i = 0; i < D_L18_001E6E00.moby_count; ) {
        s32 ship_class = 0xD54;
        M_436E90 *moby = D_L18_001E6E00.mobys[i];
        s32 next;
        if (moby != 0 && moby->class_id == 0xE29) moby->mode_flags |= 0x800;
        next = i + 1;
        if (moby->class_id == ship_class) {
            moby->b63 = 0;
            {
                s32 k;
                for (k = 0; D_L18_0023ACF0[k] != 0; k++) {
                    if (D_L18_0023ACF0[k]->b63 != 0) D_L18_0023ACF0[k]->b63 = 1;
                }
            }
            func_003A58C0(moby, 0);
            func_L01_00404A10(func_003A7AF8, moby);
        }
        if (moby != 0) {
            s32 class_id = moby->class_id;
            if (class_id == 0xFA0) {
                if (moby->pvars != 0) func_L01_00451DB8(moby, moby->pvars + 0xC, 0x80AAAAD2, 0x80396464, 0.07330383f);
            } else if (class_id == 0x1DEE || class_id == 0x19BC) {
                func_L01_00451DB8(moby, D_L18_001D6AE0, 0x80505080, 0x80404038, 0.038397245f);
            } else if (class_id == 0x1977) {
                func_L01_00451DB8(moby, D_L18_001D6AE4, 0x8080AAAA, 0x80464646, 0.045378566f);
            } else if (class_id == 0x1766) {
                func_L01_00451DB8(moby, D_L18_001D6AE8, 0x80AAAAFF, 0x80646496, 0.13264504f);
            } else if (class_id == 0x195B || class_id == 0x1B58 || class_id == 0x195C || class_id == 0x175A) {
                func_L01_00404808(func_L01_00424168, moby);
            }
        }
        i = next;
    }
    if (D_001D545C == 0x12 && D_L18_001E6E00.scene_num == 0 && (D_L18_001E6E00.scene_frame == 0x63 || D_L18_001E6E00.scene_frame == 0x8A)) {
        V4_436E90 offset;
        *(q_436E90 *)&offset = 0;
        offset.z = 1.0f;
        func_L08_004070C0(1, &offset, 0x19, 0x19, 0x96, 0x64, 0x50204080, 0x50204080, 1.0f, 1.0f, 0x50204080);
    }
}
/* localdecomp:end func_L18_00436E90 */
