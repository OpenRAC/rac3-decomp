#include "common.h"
#include "names/us/levels/shared.h"
#include "structs/shared_vehicles_records.h"

/* localdecomp:start func_L39_0066B708 */
extern u8 mp_network_state_us[];
extern u8 *mp_player_from_moby(s32);
extern s32 *vehicle_find_by_moby(s32);
extern s32 *unit_find_by_moby(s32);
extern s32 shot_event_add_us(s32, s32, s32, s32, s32, s32, s32, s32);

typedef struct {
    /* 0x0000 */ u8 pad_00[0x4];
    /* 0x0004 */ u8 *unk_04;
    /* 0x0008 */ u8 pad_08[0x30];
    /* 0x0038 */ s32 unk_38;
    /* 0x003C */ u8 pad_3C[0x251C];
    /* 0x2558 */ u8 *unk_2558;
} ShotEventSendData;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} VehicleType0DriveRemoteRecordUnk04;

typedef struct {
    /* 0x00 */ u8 pad_00[0x4];
    /* 0x04 */ u8 *unk_04;
} ShotEventSendDataUnk2558;

typedef struct {
    /* 0x00 */ u8 pad_00[0x38];
    /* 0x38 */ s32 unk_38;
} ShotEventSendDataUnk2558Unk04;





static __inline__ s32 PadWord(s32 off) {
    return *(s32 *)(mp_network_state_us + off);
}

/* Returns -1 when the global block's field 8 is negative or its field 0x170 is set; otherwise looks
 * up a key for the target (a3) through three lookups and returns `shot_event_add_us` with the
 * object's own key, that key, a1, a2 and a4. */
s32 shot_event_send_us(struct VehicleRecord *obj, s32 a1, s32 a2, s32 a3, s32 a4) {
    s32 key;
    ShotEventSendData *p;
    s32 *q;

    if (PadWord(8) < 0 || PadWord(0x170) != 0) {
        return -1;
    }
    key = 0;
    p = mp_player_from_moby(a3);
    if (p != 0) {
        key = ((ShotEventSendDataUnk2558Unk04 *)((ShotEventSendDataUnk2558 *)p->unk_2558)->unk_04)->unk_38;
    } else {
        q = vehicle_find_by_moby(a3);
        if (q != 0) {
            key = *q;
        } else {
            q = unit_find_by_moby(a3);
            if (q != 0) {
                key = *q;
            }
        }
    }
    return shot_event_add_us(((VehicleType0DriveRemoteRecordUnk04 *)((struct VehicleType0DriveRemoteRecord *)obj->unk_2558)->unk_04)->unk_38, key, a1, 1, 0, 0, a2, a4);
}
/* localdecomp:end func_L39_0066B708 */
