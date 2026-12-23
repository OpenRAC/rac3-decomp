#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* declarations of 124988.c's earlier functions (tools/port_from_us.py) */
typedef struct { s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; void *f14; s32 f18; s32 f1c; s32 f20; s32 f24; s32 f28; s32 f2c; s32 f30; void *f34; } S_124988;
extern s32 D_0013E310[];
extern s32 D_0013E314[];
extern u8 D_00150DC0[];
extern u8 D_00150DD0[];
extern s32 func_0011EE20(void *);
extern u32 D_0013E300[4];
extern u32 D_0013E2F8;
extern void func_00124B80(u32, u32);
extern u32 func_00124A68(u32, u32, void *);
extern u32 *func_00124A28(void);
extern s32 func_001249F0(void);

/* localdecomp:start func_00124C50 */
extern void func_0011EED0(s32 *);
extern void func_0011EEC0(s32 *);
/* Returns whether the kernel needs patching: writes 1 into bits 13 to 15 of the system
   configuration word, reads it back and restores the original. A true result means the field did
   not keep the value. */
s32 func_00124C50(void) {
    s32 original_config;
    u32 test_config;
    func_0011EED0(&original_config);
    test_config = (original_config & 0xFFFF1FFF) | 0x2000;
    func_0011EEC0(&test_config);
    func_0011EED0(&test_config);
    func_0011EEC0(&original_config);
    return ((test_config >> 13) & 7) == 0;
}
/* localdecomp:end func_00124C50 */
