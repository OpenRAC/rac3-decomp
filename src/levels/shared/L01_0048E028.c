#include "common.h"

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 w12;
} E_488750;
typedef struct VT_00489FA8 { u8 p0[12]; void (*f12)(void *); } VT_00489FA8;
typedef struct O_00489FA8 { u8 p0[4]; VT_00489FA8 *vt; } O_00489FA8;
typedef struct Obj_0048B530 Obj_0048B530;
typedef struct {
    void *pad0[3];
    void (*fn)(Obj_0048B530 *);
} ObjVtbl_0048B530;
struct Obj_0048B530 {
    s32 pad0;
    ObjVtbl_0048B530 *vtbl;
};
typedef struct {
    u8 pad0[0x4954];
    s32 f4954;
    u8 pad1[0x6F30 - 0x4958];
    u8 f6F30[1];
} S_48D030;
typedef struct Obj Obj;
typedef struct {
    s32 pad[3];
    void (*fn)(Obj *);
} ObjVt;
struct Obj {
    s32 pad;
    ObjVt *vt;
};
typedef struct {
    s32 w0;
    void (*fn)(u32);
    s32 w8;
} E_0048D0C8;
typedef struct { u8 b[16]; } V16_48DCD8;

/* declared by functions of L01_0048B738.c, which this file was cut from */
extern s32 D_L01_001D8C78;
extern s32 D_L01_001D8C7C;
extern s32 D_L01_001E0958[] __attribute__((section(".sdata")));
extern f32 D_L01_001D8CA0;
extern f32 D_L01_001D8CCC;

/* localdecomp:start func_L01_0048E028 */
__asm__(".extern D_L01_001D8CCC, 4");
__asm__(".extern D_L01_001D8CA0, 4");
__asm__(".extern D_L01_001D8C78, 4");
__asm__(".extern D_L01_001D8C7C, 4");
extern f32 D_L01_001D8CCC;
extern f32 D_L01_001D8CA0;
extern s32 D_L01_001E0958[] __attribute__((section(".sdata")));
extern s32 D_L01_001E0958_0048E028;
extern s32 D_L01_001D8C78;
extern s32 D_L01_001D8C7C;

/* When the scroll offset has passed one row, moves the first visible row by one, clamped to the
   list, and ends the scroll. */
void func_L01_0048E028(void) {
    s32 first_row;
    s32 clamped_row;

    if (D_L01_001D8CCC > D_L01_001D8CA0 || D_L01_001D8CCC < -D_L01_001D8CA0) {
        if (D_L01_001E0958_0048E028 == 1 || D_L01_001E0958_0048E028 == 3) {
            first_row = ++D_L01_001D8C7C;
        } else {
            first_row = --D_L01_001D8C7C;
        }
        clamped_row = (first_row > -1) ? first_row : 0;
        D_L01_001E0958[0] = 0;
        D_L01_001D8CCC = 0.0f;
        D_L01_001D8C7C = (clamped_row < D_L01_001D8C78) ? clamped_row : D_L01_001D8C78 - 1;
    }
}
/* localdecomp:end func_L01_0048E028 */
