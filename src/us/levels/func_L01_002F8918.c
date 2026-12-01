/* NTSC-U counterpart of func_L01_002F88E0 (src/levels/shared/L01_002F7800.c). */
#include "common.h"
#include "vu0.h"
typedef struct {
    float scale;
    float f4;
    float f8;
    float pitch;
    float f;
    float speed;
    s32 bolts;
} Src_002F7888;
extern const Src_002F7888 D_L01_002BE748[];
extern u8 *D_L01_001E00A0;

/* localdecomp:start func_L01_002F8918 */
extern s32 D_00142660[];
extern s32 D_L01_001D6714;
extern u8 *D_L01_001E00A0;
__asm__(".extern D_001D545C_sda, 4");
extern s32 D_001D545C_sda;
extern s32 D_001A9280[];
typedef struct { u8 pad[24]; s32 val; } Row_88E0;
typedef struct { Row_88E0 arr[10]; } Tbl_88E0;
typedef struct {
    u8 pad[0xAA];
    u16 f_AA;
} S_002F94F8;
void func_L01_002F8918(u8 *m) {
    extern s32 func_L01_002F9520(S_002F94F8 *);
    extern void func_003886E8(f32 *, f32 *, f32);
    extern f32 func_0037E250(f32, f32);
    extern s32 func_0037E1D8(s32);
    extern void func_003DFF90(s32);
    extern void func_L01_00440A88(f32 *, f32, f32);
    extern void func_L01_00467DA8(f32 *, s32, s32, s32, s32, f32 *, s32, f32, f32, f32);
    f32 direction[4] __attribute__((aligned(16)));
    f32 position[4] __attribute__((aligned(16)));
    Tbl_88E0 *t = (Tbl_88E0 *)D_L01_002BE748;
    u8 *vars = *(u8 **)(m + 0x68);
    s32 n;
    s32 increment;
    f32 scale;
    increment = t->arr[func_L01_002F9520((void *)m)].val;
    D_00142660[0] += increment;
    if ((vars[0x6D] & 2) || (D_L01_001D6714 && m < D_L01_001E00A0)) {
        D_001A9280[D_001D545C_sda] += increment;
    }
    func_003DFF90(180);
    func_L01_00440A88(direction, 0.0116666667f, 0.0166666675f);
    func_003886E8(position, direction, 10.0f);
    vec_add_ba(position, position, m + 0x10);
    n = func_0037E1D8(2);
    if (n == 0) n--;
    scale = func_0037E250(0.4f, 0.5f);
    func_L01_00467DA8(position, 25, 0x7F207F7F, 0, n, direction, 0, scale * 0.2f, scale, 0.0f);
    func_L01_00467DA8(position, 25, 0x7F7F7F7F, 1, -n, direction, 0, scale * 0.14f, scale * 0.7f, 0.0f);
}
/* localdecomp:end func_L01_002F8918 */
