#include "common.h"
#include "names/levels/frontbin.h"
#include "names/levels/level_39.h"
#include "names/levels/shared.h"

/* declared by functions of L39_00668620.c, which this file was cut from */
typedef struct { s32 id; u8 p4[0x2CC]; s32 w2D0; u8 p2D4[0x340 - 0x2D4]; } MpVehicleListEntry;
extern s32 mp_vehicle_count;
extern MpVehicleListEntry mp_vehicles[];

/* localdecomp:start func_L39_0066B6F8 */
/* Returns the word at +0x2D0 of the object, which for a vehicle is its moby. */
s32 vehicle_get_moby(void *vehicle) {
    return (*(s32 *)((u8 *)vehicle + 0x2D0));
}
/* localdecomp:end func_L39_0066B6F8 */

/* localdecomp:start func_L39_0066B700 */
typedef struct NetMsgNode { u8 p0[0x80]; struct NetMsgNode *prev; struct NetMsgNode *next; u8 p88[8]; } NetMsgNode;
extern NetMsgNode net_msg_in_pool[];
extern NetMsgNode net_msg_out_pool[];
extern NetMsgNode D_L39_0033C080[];
extern NetMsgNode D_L39_0033F8C0[];
extern NetMsgNode *net_in_free_list;
__asm__(".extern D_L39_0024CF60, 12");
__asm__(".extern D_L39_0024CF64, 12");
__asm__(".extern D_L39_0024CF68, 12");
extern NetMsgNode *net_out_free_list;
extern s32 net_in_pending_list;
extern s32 net_out_pending_list;
extern void func_L39_0066C420_0066B700(void);

/* Links the two pools of 100 network message nodes into free lists (received and outgoing) and
   empties both pending lists. */
void net_msg_pools_init(void) {
    s32 i;
    for (i = 0; i < 100; i++) {
        if (i == 0) {
            net_msg_in_pool[i].prev = 0;
            net_msg_out_pool[i].prev = 0;
        } else {
            net_msg_in_pool[i].prev = &D_L39_0033C080[i];
            net_msg_out_pool[i].prev = &D_L39_0033F8C0[i];
        }
        if (i == 99) {
            net_msg_in_pool[i].next = 0;
            net_msg_out_pool[i].next = 0;
        } else {
            net_msg_in_pool[i].next = &net_msg_in_pool[i + 1];
            net_msg_out_pool[i].next = &net_msg_out_pool[i + 1];
        }
    }
    net_in_free_list = net_msg_in_pool;
    net_out_free_list = net_msg_out_pool;
    net_in_pending_list = 0;
    net_out_pending_list = 0;
    func_L39_0066C420_0066B700();
}
/* localdecomp:end func_L39_0066B700 */

/* localdecomp:start func_L39_0066B7C8 */
typedef struct { s32 w0, w4, w8; } MpPlayerTrackerVars;
typedef struct { u8 p0[0x30]; u8 b30; u8 p31[0x68 - 0x31]; MpPlayerTrackerVars *w68; } MpPlayerTrackerMoby;
extern MpPlayerTrackerMoby *mp_player_tracker_mobys[8] __attribute__((section(".sdata")));
extern s32 *mp_player_objects[8] __attribute__((section(".sdata")));
extern MpPlayerTrackerMoby *moby_spawn(s32, s32);
extern void func_L39_0066C420_0066B7C8(void);

/* For each of the 8 players present, spawns a class 0x173D moby with 0x150 bytes of pvars that
   records the player and his UID. */
void mp_player_tracker_spawn(void) {
    s32 i;
    for (i = 0; i < 8; i++) {
        s32 *player = mp_player_objects[i];
        MpPlayerTrackerVars *pvars;
        if (player != 0) {
            mp_player_tracker_mobys[i] = moby_spawn(0x173D, 0x150);
            mp_player_tracker_mobys[i]->b30 = 0xFF;
            pvars = mp_player_tracker_mobys[i]->w68;
            pvars->w4 = *player;
            pvars->w8 = (s32)player;
            pvars->w0 = 0;
        }
    }
    func_L39_0066C420_0066B7C8();
}
/* localdecomp:end func_L39_0066B7C8 */

/* localdecomp:start func_L39_0066B870 */
typedef struct { s32 id; u8 pad[44]; } UnitGroup;
extern UnitGroup unit_groups[];

/* Returns the index of the unit group with the given ID among the 40 entries, or -1. */
s32 unit_group_find(s32 group_id) {
    s32 i;
    for (i = 0; i < 40; i++) {
        if (unit_groups[i].id == group_id) {
            return i;
        }
    }
    return -1;
}
/* localdecomp:end func_L39_0066B870 */

/* localdecomp:start func_L39_0066B8A8 */
extern UnitGroup unit_groups[];
extern u8 *guber_find_unit(s32);

/* Walks a unit group's member UIDs from *cursor and returns the next one that is still an active
   unit, advancing *cursor past dead entries; 0 at the end. ia is the group index. */
u8 *unit_group_next(u8 *group_index, s32 *cursor) {
    s32 i = (s32)group_index;
    u8 *b = (u8 *)unit_groups;
    u8 *b4 = b + 4;
    while (*cursor < *(s32 *)(b4 + i * 48)) {
        s32 off = *cursor * 4 + i * 48;
        u8 *b8 = (u8 *)&unit_groups[0].pad[4];
        u8 *unit = guber_find_unit(*(s32 *)(off + b8));
        if (unit != 0) {
            return unit;
        }
        (*cursor)++;
    }
    return 0;
}
/* localdecomp:end func_L39_0066B8A8 */

/* localdecomp:start func_L39_0066B958 */
typedef struct { s32 a, b, c; } TurretLink;
extern s32 D_001DAB38_sda;
extern TurretLink turret_link_table[];
/* On first use, fills all three words of the 30 entries of `turret_link_table` with -1. */
void turret_link_table_init(void) {
    s32 i;
    if (D_001DAB38_sda == 0) {
        for (i = 0; i < 30; i++) {
            turret_link_table[i].a = -1;
            turret_link_table[i].b = -1;
            turret_link_table[i].c = -1;
        }
        D_001DAB38_sda = 1;
    }
}
/* localdecomp:end func_L39_0066B958 */

/* localdecomp:start func_L39_0066B9A0 */
extern void turret_link_table_init(void);

/* Unless an entry of `turret_link_table` already has b as its third word, stores a in the first word
   and b in the third word of the first entry whose first two words are both -1. */
void turret_link_add_base_light(s32 a, s32 b) {
    s32 i;
    turret_link_table_init();
    for (i = 0; i < 30; i++) {
        if (turret_link_table[i].c == b) {
            return;
        }
        if (turret_link_table[i].a == -1 && turret_link_table[i].b == -1) {
            break;
        }
    }
    if (i != 30) {
        turret_link_table[i].a = a;
        turret_link_table[i].c = b;
    }
}
/* localdecomp:end func_L39_0066B9A0 */

/* localdecomp:start func_L39_0066BA78 */
extern void turret_link_table_init(void);

/* Unless an entry of `turret_link_table` already has a as its second word, stores a in the second
   word and b in the third word of the first entry whose first two words are both -1. */
void turret_link_add_siege_node(s32 a, s32 b) {
    s32 i;
    turret_link_table_init();
    for (i = 0; i < 30; i++) {
        if (turret_link_table[i].b == a) {
            return;
        }
        if (turret_link_table[i].a == -1 && turret_link_table[i].b == -1) {
            break;
        }
    }
    if (i != 30) {
        turret_link_table[i].b = a;
        turret_link_table[i].c = b;
    }
}
/* localdecomp:end func_L39_0066BA78 */
