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

/* localdecomp:start func_00124A80 */
extern u32 D_0013E300[4];
extern u32 D_0013E2F8;
extern void func_00124B80(u32, u32);
extern u32 func_00124A68(u32, u32, void *);
extern u32 *func_00124A28(void);
extern s32 func_001249F0(void);

/* Finds the address of the kernel's system call table and stores it in D_0013E2F8. It registers
   two helpers as system calls, searches kernel memory for each handler address, and advances
   whichever hit is lower until both imply the same table start. */
void func_00124A80(void) {
    u32 find_hit;
    u32 copy_hit;
    u32 table_from_find;
    u32 table_from_copy;

    func_00124B80(D_0013E300[0], D_0013E300[1]);
    func_00124B80(D_0013E300[2], D_0013E300[3]);
    find_hit = func_00124A68(0x80000000, 0x80080000, func_00124A28);
    copy_hit = func_00124A68(0x80000000, 0x80080000, func_001249F0);
    table_from_find = find_hit - 0x20C;
    table_from_copy = copy_hit - 0x168;
    while (table_from_find != table_from_copy) {
        if (table_from_find < table_from_copy) {
            find_hit = func_00124A68(find_hit + 4, 0x80080000, func_00124A28);
            table_from_find = find_hit - 0x20C;
        } else {
            copy_hit = func_00124A68(copy_hit + 4, 0x80080000, func_001249F0);
            table_from_copy = copy_hit - 0x168;
        }
    }
    D_0013E2F8 = table_from_find;
}
/* localdecomp:end func_00124A80 */
