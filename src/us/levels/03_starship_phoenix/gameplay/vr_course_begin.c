#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_0032CFE8 (src/levels/03_starship_phoenix/L03_0032CED0.c) */
extern void hero_teleport(void *a, void *b, s32 c, s32 d);
extern void vr_course_begin(void *a, s32 b);

/* localdecomp:start func_L03_0032C940 */
typedef struct VrCourseBeginMoby {
    char pad0[0x68];
    void *p68;
} VrCourseBeginMoby;
typedef struct S_0032CFE8_p {
    char pad[0xCC]; s32 fCC; char padD0[4]; s32 fD4; char padD8[0x14];
    s32 fEC; u8 fF0; u8 fF1; u16 fF2; u8 fF4; char padF5[3]; s32 fF8;
    char padFC[0x10]; u16 f10C;
} S_0032CFE8_p;
typedef struct VrCourseTableEntry { char pad[0x14]; s32 f14; s32 f18; char pad2[0xC]; } VrCourseTableEntry;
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
extern u8 hero_us[];
__asm__(".extern D_001A4BE0, 16");
void item_give(s32);
void teleport_exit_transform();
void checkpoint_save();
void hero_teleport();
void moby_set_state();
void shield_charger_clear();
void func_00399F90();
void hero_change_state_us();
void camera_end_current();
void items_refill_ammo();

/* Sets up a moby from choice b: for 0 gives items 11 and 20 when a flag is clear and sets state 1;
 * otherwise records the choice, updates flag bytes and hero state, resets its fields and sets state
 * 4. */
void vr_course_begin(void *arg0, s32 b) {
    VrCourseBeginMoby *a = arg0;
    char buf[0x20];
    S_0032CFE8_p *s;
    u16 *h;
    h = (u16 *)sound_stream_state_us;
    s = a->p68;
    if ((u16)(h[0x76/2] - 6) >= 2) h[0x76/2] = 5;
    if ((u16)(h[0x9E/2] - 6) >= 2) h[0x9E/2] = 5;
    if (b == 0) {
        if (item_owned_11[0] == 0) {
            item_give(11);
            item_give(20);
        }
        teleport_exit_transform(D_L03_001DFA1C_0032C940 + (s->fCC << 8), buf, buf + 16);
        checkpoint_save(buf, buf + 16);
        {
            char *t = D_L03_001DFB00_0032C940 + (s->fD4 << 7);
            hero_teleport(t + 0x30, t + 0x70, 0, 1);
        }
        moby_set_state(a, 1, -1);
    } else {
        s32 small;
        u8 *q;
        VrCourseTableEntry *e = &D_L03_002AE550_0032C940[b];
        s->fF1 = b;
        s->fEC = -1;
        if (e->f14 != -1) s->fEC = e->f14;
        small = b < 9;
        if (e->f18 != -1) {
            u8 *flags = item_owned_us;
            if (flags[0x16] != 0) {
                u8 c = item_ammo_us[0x58];
                *(s32 *)(item_ammo_us + 0x58) = 0;
                arena_stashed_item_ammo_us[0] = c + 1;
                shield_charger_clear();
            }
            if (!small && flags[e->f18] == 0) {
                flags[e->f18] = 1;
                item_new_us[e->f18] = 1;
                func_00399F90();
                vr_course_lent_item_us[0] = e->f18;
            }
        }
        {
            q = hero_us;
            *(s32 *)(q + 0x2850) = hero_max_health_us[0];
        }
        hero_change_state_us(0, 1);
        camera_end_current(0, 2);
        s->fF0 = 0; s->fF4 = 0; s->fF8 = 0; s->f10C = 0;
        if (small) checkpoint_save(q + 0x80, q + 0x90);
        items_refill_ammo();
        s->fF2 = 0x14;
        moby_set_state(a, 4, -1);
    }
}
/* localdecomp:end func_L03_0032C940 */
