#include "common.h"

typedef struct S_Foo_0032D228 {
    u8 pad0[0xF2];
    u16 f2;
    u8 f4;
    u8 pad1[0x108 - 0xF5];
    s32 f108;
} S_Foo_0032D228;

typedef struct S_0032D598 {
    u8 pad[0xB4];
    s32 cnt[16];
} S_0032D598;

typedef struct { u8 pad0[0x30]; u8 b30[0x40]; u8 b70[0x10]; } Ent_32CF78;
typedef struct { u8 pad0[0x68]; struct { u8 pad[0xD0]; s32 idx; } *p68; } Obj_32CF78;


/* localdecomp:start func_L03_0032C870 */
extern s32 D_001DD118_sda;
__asm__(".extern D_001DD118_sda, 4");
/* When the second argument is 0, stores 16 through the third and returns the address of
   D_001DD118; otherwise returns 0. */
s32 *func_L03_0032C870(void *unused, s32 index, s32 *count) {
    if (index == 0) {
        *count = 16;
        return &D_001DD118_sda;
    }
    return 0;
}
/* localdecomp:end func_L03_0032C870 */

/* localdecomp:start func_L03_0032C890 */
extern u8 D_001DD10A_sda;
__asm__(".extern D_001DD10A_sda, 1");
extern void *D_001DD104_sda;
__asm__(".extern D_001DD104_sda, 4");
extern u32 D_001A7F70[];
__asm__(".extern D_001A7F70, 16");
extern u32 D_001D545C;
__asm__(".extern D_001D545C, 16");
s32 func_L01_0041A5B0(s32 a, s32 b);
void func_L03_0032CF78_0032C890(void *a, s32 b);

/* Starts the course for the given item: records whether to reopen the menu afterwards, shows a
   help message once per level for item 0x7F, then moves the hero in and begins. */
void func_L03_0032C890(s32 item, u8 reopen_menu) {
    D_001DD10A_sda = reopen_menu;
    if (item == 0x7F) {
        if ((D_001A7F70[0] & (1 << D_001D545C)) == 0) {
            func_L01_0041A5B0(0xB79, 0x1C);
        }
    }
    func_L03_0032CF78_0032C890(D_001DD104_sda, item);
}
/* localdecomp:end func_L03_0032C890 */

/* localdecomp:start func_L03_0032C8F8 */
extern u8 D_L03_001DD10A;

/* Returns 1 and clears the flag D_L03_001DD10A if it was set, else returns 0. */
s32 func_L03_0032C8F8(void) {
    if (D_L03_001DD10A != 0) {
        D_L03_001DD10A = 0;
        return 1;
    }
    return 0;
}
/* localdecomp:end func_L03_0032C8F8 */


