#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations carried from the file this was cut from */
extern void (*D_001D9A40[2])(s32);
extern void (*D_001D9A40_00382B20[1])(s32);
extern void (*D_00226800[])(s32);
extern void (*D_00226C00[])(s32);
extern void (*D_00226E00[])(s32);
extern void (*D_00226A00[])(s32);


/* localdecomp:start func_003BD648 */
typedef int u128_3B8168 __attribute__((mode(TI)));
typedef struct { u8 p0[0x38]; s32 idx; u8 p1[0x28]; u8 *tab; } S_3B8168;
extern S_3B8168 D_00225700_003BD648;
extern f32 D_002259B0[];
typedef struct { u8 p0[0x140]; u128_3B8168 q; u8 p1[0x10]; f32 m[3][4]; } D_3BD648;
extern u8 D_002222C0[];
extern void func_003873C0();
extern void func_12FF40(f32 *);
extern void func_130088(f32 *, f32 *, f32);
extern void func_130130(f32 *, f32 *, f32);
extern void func_12FFE0(f32 *, f32 *, f32);
/* Sets the camera from the current scene's camera track: copies the position of the 32-byte key
   selected by the scene frame, builds the orientation from its three angles and stores the key's
   fourth float (probably the field of view). Returns whether the key's byte at 0xC is set. */
s32 func_003BD648(void) {
    f32 rotation[16];
    D_3BD648 *camera;
    S_3B8168 *scene = &D_00225700_003BD648;
    u8 *key = scene->tab + scene->idx * 32;
    f32 *angles = (f32 *)(key + 0x10);
    s32 key_flag = key[0xC] != 0;
    D_002259B0[0] = angles[3];
    func_003873C0();
    *(u128_3B8168 *)(D_002222C0 + 0x140) = *(u128_3B8168 *)key;
    func_12FF40(rotation);
    func_130088(rotation, rotation, *(f32 *)(key + 0x10));
    func_130130(rotation, rotation, angles[1]);
    func_12FFE0(rotation, rotation, angles[2]);
    camera = (D_3BD648 *)D_002222C0;
    camera->m[0][0] = -rotation[8];
    camera->m[1][0] = -rotation[0];
    camera->m[2][0] = rotation[4];
    camera->m[0][1] = -rotation[9];
    camera->m[1][1] = -rotation[1];
    camera->m[2][1] = rotation[5];
    camera->m[0][2] = -rotation[10];
    camera->m[1][2] = -rotation[2];
    camera->m[2][2] = rotation[6];
    return key_flag;
}
/* localdecomp:end func_003BD648 */
