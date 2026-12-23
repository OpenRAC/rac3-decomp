#include "common.h"
#include "names/us/levels/level_39.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L39_006C4308 (src/levels/39_multiplayer_menu/L39_006C40A8.c) */
/* localdecomp:start func_L39_006C17F0 */
__asm__(".extern D_L39_002407C0, 16");

typedef struct {
    char pad0[4];
    s32 w4;
    char pad8[0x164];
    s32 w16C;
} MpSlotRequestNetState;

typedef struct {
    s32 f0;
    u8 b4;
    u8 b5;
    u8 b6;
    char pad[0x11];
} StagingPlayerData;

extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern MpSlotRequestNetState mp_network_state_us;
extern s32 mp_slot_update_channel_us;

/* Stores a1 in the object's field at 0x2B8 and sends a small request record (with a2 as its first
 * word) through func_0014AD08 with global values. */
void mp_staging_request_slot_change_us(u8 *p, s32 a1, s32 a2) {
    StagingPlayerData s;

    *(s32 *)(p + 0x2B8) = a1;
    s.f0 = a2;
    s.b6 = 1;
    s.b5 = 0;
    s.b4 = 0;
    func_0014AD08(0x50, mp_network_state_us.w4, mp_network_state_us.w16C, mp_slot_update_channel_us, 0x20, &s);
}
/* localdecomp:end func_L39_006C17F0 */
