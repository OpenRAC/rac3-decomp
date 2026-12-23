#include "common.h"
#include "names/us/levels/level_40.h"
#include "names/us/levels/shared.h"

typedef union Buf_003D5840 {
    u8 b[8];
    u32 w[2];
} Buf_003D5840;

extern void func_L39_0066DCC8(s32, s32, s32, s32);
extern u8 D_L40_003BFE20[];
extern s32 func_L39_0055DC90(u8 *);
typedef union ScrambledValue {
    u8 b[8];
    u32 w[2];
    u16 h[4];
} ScrambledValue;
typedef struct MpWeaponRow {
    u8 pad0[0x14];
    s16 h14;
    u8 pad16[0x1E - 0x16];
    s16 h1E;
    u8 pad20;
    s8 b21;
    u8 pad22[0x80 - 0x22];
} MpWeaponRow;
typedef struct Rec_003D59B0 {
    u8 pad0[0x1A52];
    u8 a1A52[1];
} Rec_003D59B0;
typedef struct AmmoPickupEventVars {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x10 - 8];
    s32 w10;
    u8 pad14[0x18 - 0x14];
    s32 w18;
    s32 w1C;
} AmmoPickupEventVars;
typedef struct MpNetworkState {
    u8 pad0[8];
    u32 w8;
    u8 padC[0x128 - 0xC];
    s32 w128;
} MpNetworkState;
extern MpNetworkState D_L40_001A5CD0;
extern u8 D_L40_003AA040[];
extern u8 D_L40_003AA041[];
extern u32 D_L40_00247EC8;
extern MpWeaponRow D_L40_003C2ED0[];
extern void func_L39_00662B18(void *, void *, s32);
extern u8 *func_L39_0061BFB0(u32);
extern void func_L39_005F3488(s32, s32, void *, s32);
extern s32 func_L01_0051D4A8(void *);
extern void func_L39_00673540(void *, s32, s32);
extern s32 func_L39_00648AE0(u8 *, s32);
extern s32 func_L39_00648840(void *, s32);
extern void func_L39_00648960(void *, s32);
extern void func_L01_00423000(s32, s32, s32, s32);
extern void func_L01_004450F0(void *, s32, s32);


/* localdecomp:start func_L40_003D5ED8 */
/* section(".sdata") on `mp_player_table_us`: gcc then emits the address as one `la` macro (lui+addiu into $s2), as retail has; the plain extern splits it and the lui lands in a delay slot. */
typedef struct {
    s32 a;
    u32 b;
    s32 pad[3];
    s32 t0;
    s32 t1;
} PickupCollectVars;
extern f32 vec_distance_squared(void *, void *);
extern s32 pickup_player_can_take(u8 *, u8 *);
extern void pickup_send_take_event(s32, s32);
extern s32 moby_has_guber_event1(s32);
extern s32 *mp_player_table_us[] __attribute__((section(".sdata")));
extern f32 pickup_collect_range_sq_l40_us;
extern s32 net_time_us[];
s32 pickup_check_collect(u8 *p, s32 a1) {
    PickupCollectVars *q = *(PickupCollectVars **)(p + 0x68);
    s32 *e;
    s32 i;

    if (a1 != 0) {
        q->a = -1;
        q->b = 0xFFFFFFFF;
        return 0;
    }
    switch (p[0x20]) {
    case 0:
        break;
    case 1:
    case 2:
        for (i = 0; i < 8; i++) {
            e = mp_player_table_us[i];
            if (e != 0 && vec_distance_squared((u8 *)e + 0xA0, p + 0x10) < pickup_collect_range_sq_l40_us && pickup_player_can_take((u8 *)e, p) != 0) {
                break;
            }
        }
        if (i < 8) {
            pickup_send_take_event((s32)p, *e);
        }
        break;
    case 3:
        if (q->t0 > 0 && q->t1 > 0) {
            if (q->t0 < net_time_us[0] - q->t1) {
                if (moby_has_guber_event1((s32)p) == 0) {
                    pickup_event_send_take((s32)p);
                }
            }
        }
        break;
    }
    return 0;
}
/* localdecomp:end func_L40_003D5ED8 */
