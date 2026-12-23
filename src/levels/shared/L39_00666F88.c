#include "common.h"

typedef struct { u8 pad[0x2D8]; s32 x2D8; s32 x2DC; u8 pad2E0[0x2F8 - 0x2E0]; s32 x2F8; } X_006683F8;
typedef struct { u8 pad[0x2528]; X_006683F8 *x2528; u8 pad2[0x254C - 0x252C]; s32 x254C; } P_006683F8;

/* localdecomp:start func_L39_00666F88 */
extern s32 D_L39_002461F8;
extern char D_L39_00337700[];
/* Returns the vehicle at the given index in the vehicle table (0x340-byte records), or 0 when
   the index is past the vehicle count. */
char *func_L39_00666F88(s32 index) {
    char *vehicle = 0;
    if (index < D_L39_002461F8) vehicle = D_L39_00337700 + index * 832;
    return vehicle;
}
/* localdecomp:end func_L39_00666F88 */

/* localdecomp:start func_L39_00666FB8 */
#include "vu0.h"
typedef int Q_00666FB8 __attribute__((mode(TI)));
typedef struct {
    s32 uid;
    u8 pad4[0x10];
    void *w14;
    u8 pad18[8];
    Q_00666FB8 q20;
    u8 pad30[0x110 - 0x30];
    void *w110;
    u8 pad114[0x1F0 - 0x114];
    Q_00666FB8 q1F0, q200;
    u8 pad210[0x230 - 0x210];
    Q_00666FB8 q230, q240, q250, q260;
    u8 pad270[0x290 - 0x270];
    Q_00666FB8 q290, q2A0, q2B0, q2C0;
    s32 moby;
    u8 pad2D4[0x2E0 - 0x2D4];
    s32 last_send_time;
    u8 pad2E4[0x2F4 - 0x2E4];
    s32 respawn_frames, flags;
    s16 type;
    u8 pad2FE[0x304 - 0x2FE];
    s16 h304;
    u8 pad306[0x314 - 0x306];
    f32 f314;
    s32 w318;
    u8 pad31C[0x340 - 0x31C];
} O_00666FB8;
typedef struct { u8 pad[0x10]; Q_00666FB8 q10; u8 pad20[0xB2 - 0x20]; u16 hB2; u8 padB4[0xF0 - 0xB4]; Q_00666FB8 qF0; } A_00666FB8;
typedef struct { u8 pad[0x28]; } T_00666FB8;
typedef struct { u8 pad[0x128]; s32 w128; } G_00666FB8;
extern char D_L39_00246220[] __attribute__((section(".sdata")));
extern T_00666FB8 D_L39_0049C7C0[];
extern G_00666FB8 D_001A5CD0_00666FB8;
extern void func_L39_0061ECE0(void *, void *, s32);
/* Appends a vehicle of the given type for a moby: gives it a type-3 guber UID, records the
   moby's position and angles as current, target and home, and starts its network motion tracker.
   Returns the new record. */
O_00666FB8 *func_L39_00666FB8(s32 type, A_00666FB8 *moby, u32 a2, s32 respawn_frames, s32 flags, f32 ride_height)
{
  O_00666FB8 *vehicle;
  s32 count = D_L39_002461F8;
  s32 uid;
  vehicle = (O_00666FB8 *)(count * sizeof(O_00666FB8));
  vehicle = (O_00666FB8 *)((char *)vehicle + (u32)D_L39_00337700);
  vehicle->w14 = D_L39_00246220;
  vehicle->f314 = ride_height;
  vehicle->type = type;
  uid = count + 1;
  uid |= 0x3000000;
  vehicle->uid = uid;
  vehicle->moby = (s32) moby;
  vehicle->h304 = moby->hB2;
  vehicle->respawn_frames = respawn_frames;
  vehicle->flags = flags;
  vehicle->q290 = moby->q10;
  vehicle->q2A0 = moby->qF0;
  vehicle->q250 = moby->q10;
  vehicle->q260 = moby->qF0;
  vehicle->w110 = &D_L39_0049C7C0[type];
  vehicle->q1F0 = moby->q10;
  vehicle->q200 = moby->qF0;
  vehicle->q230 = moby->q10;
  vehicle->q240 = moby->qF0;
  vehicle->w318 = 0;
  qzero(&vehicle->q2B0);
  qzero(&vehicle->q2C0);
  vehicle->last_send_time = D_001A5CD0_00666FB8.w128;
  func_L39_0061ECE0(&vehicle->q20, &moby->q10, D_001A5CD0_00666FB8.w128);
  D_L39_002461F8 = D_L39_002461F8 + 1;
  return vehicle;
}
/* localdecomp:end func_L39_00666FB8 */

/* localdecomp:start func_L39_006670C0 */
typedef struct { f32 x, y, z; } V3_006670C0;
typedef struct {
    V3_006670C0 pos;
    V3_006670C0 angles;
    s32 time;
    s32 uid;
    u8 flags;
} Buf_006670C0;
typedef struct {
    u8 pad0[4];
    s32 w4;
    u8 pad8[0x168];
    s32 w170;
    u8 pad174[0x7D4 - 0x174];
    u8 b7D4;
} Hud_006670C0;
__asm__(".extern D_L39_002405B4, 16");
extern s32 D_L39_002405B4;
extern Hud_006670C0 D_001A5CD0;
extern void func_0038CB78(void *, s32, s32);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);

/* Copies a three-float vector from s to d. */
static __inline__ void cp_006670C0(V3_006670C0 *dst, V3_006670C0 *src) {
    dst->x = src->x;
    dst->y = src->y;
    dst->z = src->z;
}
/* Sends a vehicle state message of 0x24 bytes to the other consoles: position and angles, or
   only the aim vector at +0x210 when aim_only is set, with the time, the vehicle UID and flag
   bits for snap, blend and the byte at +0x300. Nothing is sent when the network state word
   +0x170 is set. */
void func_L39_006670C0(u8 *vehicle, s32 time, s32 snap, s32 blend, s32 aim_only) {
    Buf_006670C0 message;
    if (aim_only) {
        func_0038CB78(&message, 0, 12);
        cp_006670C0(&message.angles, (V3_006670C0 *)(vehicle + 0x210));
    } else {
        cp_006670C0(&message.pos, (V3_006670C0 *)(vehicle + 0x230));
        cp_006670C0(&message.angles, (V3_006670C0 *)(vehicle + 0x240));
    }
    message.uid = *(s32 *)vehicle;
    message.time = time;
    if (snap) {
        message.flags = 1;
    } else if (aim_only) {
        message.flags = 4;
    } else {
        message.flags = 0;
    }
    if (vehicle[0x300]) {
        message.flags |= 8;
    }
    if (blend) {
        message.flags |= 2;
    }
    if (D_001A5CD0.w170 == 0) {
        func_0014AD08(D_001A5CD0.b7D4 | 0x10, D_001A5CD0.w4, -1, D_L39_002405B4, 0x24, &message);
    }
}
/* localdecomp:end func_L39_006670C0 */

/* localdecomp:start func_L39_00667208 */
typedef struct { u8 pad[0x50]; s32 x50; } R_664930;
typedef struct { u8 pad[0x324]; s32 x324; u8 pad328[8]; s32 x330; } O_664930;
extern s32 func_L39_00662678(O_664930 *, s32, s32);
extern R_664930 *func_L39_006625A8(O_664930 *, s32, s32, s32);
extern void func_L39_00662AA0(R_664930 *, void *, s32);
/* Queues a guber event of the given type for a vehicle, with a 4-byte value and a destination
   word, unless one of that type is already pending. Types 6 and 14 are only ever sent once,
   until the flag at +0x324 is cleared. */
void func_L39_00667208(O_664930 *vehicle, s32 value, u16 type, s32 target) {
    s32 buf[4];
    R_664930 *event;
    if (type == 6 || type == 14) {
        if (vehicle->x324 != 0) {
            return;
        }
        vehicle->x324 = 1;
    }
    if (func_L39_00662678(vehicle, type, 0) != 0) {
        return;
    }
    event = func_L39_006625A8(vehicle, type, 0, -1);
    buf[0] = value;
    func_L39_00662AA0(event, buf, 4);
    event->x50 = target;
    vehicle->x330 = 0;
}
/* localdecomp:end func_L39_00667208 */

/* localdecomp:start func_L39_006672C0 */
struct Sub2D0_006672C0 {
    u8 padB8[0xB8];
    void *wB8;
    u8 padBC[2];
    u8 bBE;
};
struct Pl_006672C0;
struct Vt_006672C0 {
    u8 pad0[0x34];
    void (*fn34)(void *, s32, s32, s32, s32);
};
typedef struct Pl_006672C0 {
    u8 pad0[0x14];
    struct Vt_006672C0 *vt;
    u8 pad18[0x1A0A - 0x18];
    u8 b1A0A;
    u8 pad1A0B[0x2524 - 0x1A0B];
    struct { u8 pad98[0x98]; s32 w98; } *p2524;
    void *vehicle;
    s32 s252C;
    u8 pad2530[0x2534 - 0x2530];
    void *p2534;
    u8 pad2538[0x2548 - 0x2538];
    s32 team;
    s32 seat_state;
} Pl_006672C0;
typedef struct {
    u8 pad0[0x2D0];
    struct Sub2D0_006672C0 *moby;
    u8 pad2D4[0x2DC - 0x2D4];
    void *gunner;
    u8 pad2E0[0x2F8 - 0x2E0];
    u32 flags;
} Self_006672C0;
extern s32 func_L39_0061BF68(void *);
extern void func_L01_003F2278(s32, void *);

/* Seats a player in a vehicle's second (gunner) seat: links the two, puts the hero in state
   0x31, attaches the player's hero moby to the vehicle moby and sets the team bit on the vehicle
   moby. */
void func_L39_006672C0(Self_006672C0 *vehicle, Pl_006672C0 *player) {
    s32 local_index = func_L39_0061BF68(player);
    if (local_index >= 0) {
        func_L01_003F2278(0, player->p2534);
    }
    vehicle->gunner = player;
    player->seat_state = 6;
    player->vehicle = vehicle;
    player->s252C = 0;
    player->vt->fn34(player, 0x31, 1, 0, 1);
    vehicle->moby->wB8 = player->p2524;
    vehicle->flags &= 0xFFFFFBFF;
    if (player->team == 0) {
        vehicle->moby->bBE |= 0x10;
        vehicle->moby->bBE &= 0xF7;
    } else if (player->team == 1) {
        vehicle->moby->bBE |= 8;
        vehicle->moby->bBE &= 0xEF;
    }
    player->p2524->w98 = 0;
    if (local_index >= 0 || (vehicle->flags & 0x4000000) == 0) {
        player->b1A0A = 1;
    }
}
/* localdecomp:end func_L39_006672C0 */
