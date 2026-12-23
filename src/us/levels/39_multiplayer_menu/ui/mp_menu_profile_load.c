#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_00686048 (src/levels/39_multiplayer_menu/L39_00686048.c) */
typedef struct MpMenuManagerMethods {
    u8 pad0[8];
    void (*f8)(void *, s32);
} MpMenuManagerMethods;
typedef struct MpMenuManagerObject {
    u8 pad0[0x60];
    MpMenuManagerMethods *f60;
} MpMenuManagerObject;
extern MpMenuManagerObject *D_001DC1E4_sda;

/* localdecomp:start func_L39_00683528 */
__asm__(".extern D_001DC1E4_sda, 4");
extern u8 *D_L39_0024D860_00683528;
extern u8 mp_network_state_us[];
extern void func_001206F4(void *, void *);
extern s32 mp_player_record_is_valid(void *);
extern void mp_session_prepare_us(void *);

/* Copies player settings from the global block `mp_network_state_us` into the menu's three sub-records (name
 * strings, ids and bytes), calls `mp_session_prepare_us` if `mp_player_record_is_valid` accepts the first, then
 * sets two flags on a menu object. */
void mp_menu_profile_load(void) {
    u8 *g = D_L39_0024D860_00683528;
    u8 *d = mp_network_state_us;
    u8 *a;
    u8 *b;
    u8 *c;
    s32 t;
    u8 x, y;

    *(s32 *)(g + 0x14) = 0;
    *(s32 *)(g + 0x10) = 0;
    a = *(u8 **)(g + 0x50);
    x = d[0x180];
    y = d[0x2E5];
    t = *(s32 *)(d + 0x2C4);
    c = *(u8 **)(g + 0x38);
    b = *(u8 **)(g + 0x30);
    a[0x9D] = y;
    a[0x98] = x;
    func_001206F4(a + 0x11, d + 0x182);
    *(s32 *)(a + 0x94) = t;
    if (mp_player_record_is_valid(a)) {
        mp_session_prepare_us(a);
    }

    *(s32 *)b = *(s32 *)(d + 0x34);
    func_001206F4(b + 4, d + 0x5E);
    *(s32 *)(b + 0x28) = *(s32 *)(d + 0x70);
    b[0x2C] = d[0x74];

    *(s32 *)c = *(s32 *)(d + 0x38);
    c[0x34] = d[0x5D];
    func_001206F4(c + 4, d + 0x3C);

    {
        u8 *p = *(u8 **)((u8 *)D_001DC1E4_sda + 0x64);
        p[0x2B8] = 1;
        p[0x2B9] = 1;
    }
}
/* localdecomp:end func_L39_00683528 */
