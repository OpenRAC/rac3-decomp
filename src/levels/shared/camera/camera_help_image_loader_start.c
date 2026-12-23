#include "common.h"

typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x5628 - 0x4958];
    u8 fX[1];
} S_func_00496AB0;
typedef struct O_49A988 O_49A988;
typedef struct { u8 p0[0xC]; void (*fn)(O_49A988 *); } VT_49A988;
struct O_49A988 { s32 w0; VT_49A988 *vt; };
typedef struct {
    s32 x0;
    s32 x4;
    s32 x8;
} E_496DC0;
typedef struct {
    s32 id;
    s32 pad[3];
} Ent_497BC8;
typedef struct { s32 a; s32 b; s32 c; s32 d; } Ent_00497C30;

/* localdecomp:start func_L01_0049A2F0 */
extern S_func_00496AB0 D_00160C40[];
extern void *D_L01_001D92E0;
extern void *D_L01_001D92E4;
extern void *func_003BB3A8(s32);
extern void *func_003B42F8(s32);
extern s32 func_003B4528(void *, s32, s32, s32, s32);
/* Takes two pooled buffers and configures image loader 0 with them and the image table at
   D_00160C40 +0x5628. */
void func_L01_0049A2F0(void) {
    D_L01_001D92E0 = func_003BB3A8(0);
    D_L01_001D92E4 = func_003BB3A8(0);
    func_003B4528(func_003B42F8(0), (s32)D_L01_001D92E0, (s32)D_L01_001D92E4, D_00160C40->f4954, (s32)D_00160C40->fX);
}
/* localdecomp:end func_L01_0049A2F0 */
