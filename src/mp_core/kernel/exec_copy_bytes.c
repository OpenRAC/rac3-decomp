#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern void runtime_exit(s32);
/* --- end of declarations from other files --- */

/* exec_copy_argument: Copy the specified number of bytes from source into the shared argument
 * area. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D1A8);

/* localdecomp:start exec_copy_bytes */
/* exec_copy_bytes: Copy exactly bytes from source to destination for argument storage and
 * return zero. */
s32 exec_copy_bytes(u8 *destination, u8 *source, u32 bytes) {
    u32 index = 0;
    u32 more;
    if (bytes != 0) {
        do {
            u8 byte = *source;
            index++;
            source++;
            more = index < bytes;
            *destination = byte;
            destination++;
        } while (more);
    }
    return 0;
}
/* localdecomp:end exec_copy_bytes */

/* exec_set_copy_entry: Install the numbered copy handler before filling the program argument
 * block. */
ASM_FUNC("asm/mp_core/handwritten", func_0012D1E8);

/* localdecomp:start exec_pack_arguments */
extern char *mp_exec_arguments;
extern int mp_exec_copy_entry[];
extern void func_0012D1E8(int a, int b);
extern void *func_0012D1A8(void *dst, void *src, int n);
extern int func_00120884();

/* exec_pack_arguments: Copy name and up to 15 entries of argv from the argc supplied. Return
 * the address of the stored program name. */
char *exec_pack_arguments(char *name, int argc, char **argv)
{
    char *pointerSlot;
    char *strings;
    char *path;
    int length;
    int index;

    pointerSlot = mp_exec_arguments;
    /* Reserve sixteen pointer slots before the strings. The first points to the program name. */
    strings = pointerSlot + 0x40;
    path = strings;
    func_0012D1E8(mp_exec_copy_entry[0], mp_exec_copy_entry[1]);
    if (argc >= 16) {
        argc = 15;
    }
    func_0012D1A8(pointerSlot, &strings, 4);
    pointerSlot += 4;
    length = func_00120884(name) + 1;
    func_0012D1A8(strings, name, length);
    strings += length;
    for (index = 0; index < argc; index++) {
        func_0012D1A8(pointerSlot, &strings, 4);
        pointerSlot += 4;
        length = func_00120884(argv[index]) + 1;
        func_0012D1A8(strings, argv[index], length);
        strings += length;
    }
    return path;
}
/* localdecomp:end exec_pack_arguments */

extern s32 runtime_init_tlb(void);

/* localdecomp:start exec_reset_translation */
/* exec_reset_translation: Reinitialize address translation before exit or loading another
 * program. */
void exec_reset_translation(void) {
    runtime_init_tlb();
}
/* localdecomp:end exec_reset_translation */

/* localdecomp:start load_exec */
extern char *exec_pack_arguments(char *, s32, char **);
extern char *mp_exec_arguments;
extern void func_00125EA0(char *p, s32 argc, char *s);
extern void exec_reset_translation();

/* load_exec: Pack name and the argc entries of argv, reset address translation and hand the
 * path and argument vector to the kernel. */
void load_exec(char *name, s32 argc, char **argv) {
    char *path;
    path = exec_pack_arguments(name, argc, argv);
    exec_reset_translation();
    func_00125EA0(path, argc, mp_exec_arguments + 4);
}
/* localdecomp:end load_exec */

/* localdecomp:start runtime_exit */
extern void exec_reset_translation(void);
extern void func_00125E80(s32);

/* runtime_exit: Reset address translation and pass status to the kernel exit call. */
void runtime_exit(s32 status) {
    exec_reset_translation();
    func_00125E80(status);
}
/* localdecomp:end runtime_exit */
