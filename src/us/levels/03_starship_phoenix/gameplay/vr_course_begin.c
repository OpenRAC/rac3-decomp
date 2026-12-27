#include "common.h"
#include "names/us/levels/frontbin.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"
#include "structs/hero.h"
#include "structs/shared_vehicles_records.h"
#include "structs/starship_phoenix_records.h"
#include "structs/gameplay_types.h"
#include "structs/moby.h"
#include "structs/globals_system.h"

extern void hero_teleport(void *a, void *b, s32 c, s32 d);
extern void vr_course_begin_us(void *a, s32 b);

/* localdecomp:start func_L03_0032C940 */
typedef struct VrCourseTableEntry {
    /* 0x00 */ char pad[0x14];
    /* 0x14 */ s32 unk_14;
    /* 0x18 */ s32 flag_index;
    /* 0x1C */ char pad2[0xC];
} VrCourseTableEntry;
extern u8 sound_stream_state_us[];
__asm__(".extern D_001CCFD0, 16");
extern u8 item_owned_11[];
extern char *D_L03_001DFB00_0032C940;
extern char *D_L03_001DFA1C_0032C940;
__asm__(".extern D_L03_001DFA1C_0032C940, 16");
__asm__(".extern D_L03_001DFB00_0032C940, 16");
extern VrCourseTableEntry D_L03_002AE550_0032C940[];
extern u8 item_owned_us[];
extern u8 item_ammo_us[];
extern u8 arena_stashed_item_ammo_us[];
extern u8 vr_course_lent_item_us[];
extern u8 item_new_us[];
extern s32 hero_max_health_us[];
extern struct Hero hero_us;


__asm__(".extern D_001A4BE0, 16");
void item_give(s32);
void teleport_exit_transform();
void checkpoint_save();
void hero_teleport();
void moby_set_state();
void shield_charger_clear();
void objectives_refresh_all_us();
void hero_change_state_us();
void camera_end_current();
void items_refill_ammo();

/* Sets up a moby from choice b: for 0 gives items 11 and 20 when a flag is clear and sets state 1;
 * otherwise records the choice, updates flag bytes and hero state, resets its fields and sets state
 * 4. */
void vr_course_begin_us(void *console, s32 b) {
    struct Moby *a = console;
    char buf[0x20];
    VrCourseReturnToStartView *s;
    struct StreamState *h;
    h = (struct StreamState *)sound_stream_state_us;
    s = a->pvar;
    if ((u16)(*(u16 *)&h->unk_76 - 6) >= 2) *(u16 *)&h->unk_76 = 5;
    if ((u16)(*(u16 *)&h->unk_9E - 6) >= 2) *(u16 *)&h->unk_9E = 5;
    if (b == 0) {
        if (item_owned_11[0] == 0) {
            item_give(11);
            item_give(20);
        }
        teleport_exit_transform(D_L03_001DFA1C_0032C940 + (s->moby_index << 8), buf, buf + 16);
        checkpoint_save(buf, buf + 16);
        {
            char *t = D_L03_001DFB00_0032C940 + (s->cuboid_index << 7);
            hero_teleport(t + 0x30, t + 0x70, 0, 1);
        }
        moby_set_state(a, 1, -1);
    } else {
        s32 small;
        struct Hero *q;
        VrCourseTableEntry *e = &D_L03_002AE550_0032C940[b];
        s->course_index = b;
        s->unk_EC = -1;
        if (e->unk_14 != -1) s->unk_EC = e->unk_14;
        small = b < 9;
        if (e->flag_index != -1) {
            struct ItemOwnedRecord *flags = item_owned_us;
            if (flags->unk_16 != 0) {
                u8 c = item_ammo_us[0x58];
                ((ItemAmmoData *)item_ammo_us)->unk_58 = 0;
                arena_stashed_item_ammo_us[0] = c + 1;
                shield_charger_clear();
            }
            if (!small && ((u8 *)flags)[e->flag_index] == 0) {
                ((u8 *)flags)[e->flag_index] = 1;
                item_new_us[e->flag_index] = 1;
                objectives_refresh_all_us();
                vr_course_lent_item_us[0] = e->flag_index;
            }
        }
        {
            q = &hero_us;
            q->health = hero_max_health_us[0];
        }
        hero_change_state_us(0, 1);
        camera_end_current(0, 2);
        s->unk_F0 = 0; s->unk_F4 = 0; s->unk_F8 = 0; s->unk_10C = 0;
        if (small) checkpoint_save(&q->pos, &q->rot);
        items_refill_ammo();
        s->unk_F2 = 0x14;
        moby_set_state(a, 4, -1);
    }
}
/* localdecomp:end func_L03_0032C940 */
