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
extern void func_0011EED0(s32 *);
extern void func_0011EEC0(s32 *);

/* localdecomp:start func_00124DB8 */
extern char *D_0013E020;
extern int D_0013EAD8[];
extern void func_00124DA8(int a, int b);
extern void *func_00124D68(void *dst, void *src, int n);
extern int func_0011B868();

/* Copies the program name and up to 15 arguments into the kernel argument area at D_0013E020: a
   table of string pointers, then the strings from offset 0x40. Returns the copy of name. */
char *func_00124DB8(char *name, int argc, char **argv)
{
    char *pointer_slot;
    char *string_cursor;
    char *name_copy;
    int length;
    int i;

    pointer_slot = D_0013E020;
    string_cursor = pointer_slot + 0x40;
    name_copy = string_cursor;
    func_00124DA8(D_0013EAD8[0], D_0013EAD8[1]);
    if (argc >= 16) {
        argc = 15;
    }
    func_00124D68(pointer_slot, &string_cursor, 4);
    pointer_slot += 4;
    length = func_0011B868(name) + 1;
    func_00124D68(string_cursor, name, length);
    string_cursor += length;
    for (i = 0; i < argc; i++) {
        func_00124D68(pointer_slot, &string_cursor, 4);
        pointer_slot += 4;
        length = func_0011B868(argv[i]) + 1;
        func_00124D68(string_cursor, argv[i], length);
        string_cursor += length;
    }
    return name_copy;
}
/* localdecomp:end func_00124DB8 */
