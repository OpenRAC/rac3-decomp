#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern s32 (*D_002405E8[16])(void *, s32, s32, void *);
extern void func_00298F50(void);
extern void (*D_00246F00[])(s32);
extern void (*D_00247100[])(s32);
extern void func_00298F08(void);
extern void func_00298EA0(void);
/* --- end of declarations from other files --- */

/* localdecomp:start func_00298EA0 */
#include "vu0.h"
extern s32 D_002446B4;
extern s32 D_002446A0[];
extern s32 D_002446B0;
extern s32 D_00241D70;
extern s32 D_00241D74;
extern s32 D_002442F0;
extern s32 D_002442F4;
extern s32 D_002442F8;
void func_00298EA0(void) {
    u32 t = (D_002446A0[D_002446B4] + D_002446B0) & 0xFFFFE000;
    s32 a = t - D_00241D70;
    D_002442F4 = t - D_00241D74;
    D_002442F8 = a - 0x2000;
    D_002442F0 = a;
}
/* localdecomp:end func_00298EA0 */

/* localdecomp:start func_00298F08 */
typedef struct {
    u8 pad[0x84];
    s32 f84;
} Struct227600;
extern Struct227600 D_00247480;
extern s32 D_002446A0[];
extern u32 *D_002446A8_00298F08;
extern s32 D_002446B4_00298F08;
extern void func_00298EA0(void);
void func_00298F08(void) {
    u8 *p = (u8 *)&D_00247480;
    D_002446A0[0] = *(s32 *)(p + 0xC);
    D_002446A0[1] = *(s32 *)(p + 0x10);
    D_002446A8_00298F08 = *(u32 **)(p + 0xC);
    D_002446B4_00298F08 = 0;
    func_00298EA0();
}
/* localdecomp:end func_00298F08 */

/* localdecomp:start func_00298F50 */
extern s32 D_00241D70;
extern s32 D_00241D74;
extern s32 D_002442F0;
extern s32 D_002442F4;
extern s32 D_002442F8;
extern u8 D_002446A0_00298F50[];
extern s32 D_002446A8;
extern s32 D_002446B0;
extern s32 D_002446B4;

void func_00298F50(void) {
    s32 temp_a0;
    s32 temp_a2;
    s32 temp_t0;
    s32 temp_v1;

    temp_a2 = 1 - D_002446B4;
    temp_t0 = *(s32 *)(D_002446A0_00298F50 + (temp_a2 * 4));
    temp_v1 = (temp_t0 + D_002446B0) & 0xFFFFE000;
    D_002446B4 = temp_a2;
    temp_a0 = temp_v1 - D_00241D70;
    D_002446A8 = temp_t0;
    D_002442F4 = temp_v1 - D_00241D74;
    D_002442F8 = temp_a0 - 0x2000;
    D_002442F0 = temp_a0;
}
/* localdecomp:end func_00298F50 */
