#include "common.h"
#include "names/us/levels/level_03.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L03_003A2398 (src/levels/03_starship_phoenix/L03_003A2398.c) */
void moby_set_state(s32, s32, s32);

/* localdecomp:start func_L03_003A0B78 */
/* localdecomp:start func_L03_003A0B78 */
typedef struct T_003A2398 {
    char pad0[0x35C];
    void *owner;
    s32 flag;
    char pad1[0x25C0 - 0x364];
    char *cur;
} T_003A2398;
extern T_003A2398 D_001A4BE0_003A0B78;
extern s32 hero_volume_table_us[];
extern s32 message_slot0_owner_us[];
extern s32 hero_moby[];
extern s32 D_001DFA1C_sda;
extern s32 D_001DE430_sda; __asm__(".extern D_001DE430_sda, 4");
extern char *hero_pad_us;
extern u8 D_00142765[];
extern u32 D_00142C1C[];

extern s32 func_003883C8(void *);
extern f32 func_00388978(f32);
extern s32 func_003894A0(s32, s32, f32);
extern void moby_volume_table_build(void *, void *);
extern s32 game_mode_in_cutscene(void);
extern void message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern void func_00399F90(void);
extern void moby_set_triggered(void *, s32);
extern void func_0039FE80(s32, s32, void *);
extern f32 func_0037E2A8(void);
extern void hero_move_to(void *, s32, f32);
extern void ball_damage_pushed(u8 *, u8 *, s32, s32, s32, s32, f32, f32, f32);
extern void func_L03_003A1370(void *);
extern void hero_alpha_step(s32);
extern void teleport_hero_sparks(void *, void *);
extern s32 hero_move_to_status(void);
extern void hero_change_state_us(s32, s32);
extern void teleport_hero_to(void *, int);
extern s32 class_sound_play(s32, s32, s32, s32);

void teleporter_pad_update(char *arg0) {
    char *p = *(char **)(arg0 + 0x68);
    f32 f;
    if (func_003883C8(p + 0x24) != 0) {
        *(s16 *)(p + 0x24) = 60;
    }
    f = func_00388978((f32)*(s16 *)(p + 0x24) * 6.2831855f / 60.0f);
    *(s32 *)(arg0 + 0x78) = func_003894A0(0x80B0B0B0, 0x80505050, f * 0.5f + 0.5f);
    switch (*(u8 *)(arg0 + 0x20)) {
    case 0:
        moby_volume_table_build((void *)hero_moby[0], hero_volume_table_us);
        moby_set_state((s32)arg0, 2, -1);
        break;
    case 1:
        break;
    case 2:
        if (D_001A4BE0_003A0B78.flag != 0 && D_001A4BE0_003A0B78.owner == arg0) {
            if (game_mode_in_cutscene() == 0) {
                moby_set_state((s32)arg0, 3, -1);
            }
        }
        break;
    case 3:
        message_slot_show(0, 12, 0xA27, 1, 0, 0, 0);
        if (D_001A4BE0_003A0B78.flag == 0 || D_001A4BE0_003A0B78.owner != arg0) {
            moby_set_state((s32)arg0, 2, -1);
        }
        if (message_slot0_owner_us[0] == 12) {
            char *s = hero_pad_us;
            if (*(s32 *)(s + 0x1A4) & 0x10) {
                D_00142765[0] = 1;
                func_00399F90();
                if ((D_00142C1C[0] & 0x40000000) == 0) {
                    char *r = (char *)D_001DFA1C_sda + (*(s32 *)(p + 8) << 8);
                    moby_set_triggered(r, 1);
                    *(u8 *)(r + 0x30) = 0xFF;
                    (*(void (**)(char *))(r + 0x64))(r);
                    moby_set_state((s32)arg0, 2, -1);
                } else {
                    f32 g;
                    f32 one = 1.0f;
                    func_0039FE80(0, 0, arg0);
                    *(u16 *)(D_001A4BE0_003A0B78.cur + 0x34) |= 0x2000;
                    g = func_0037E2A8();
                    *(f32 *)(p + 0x18) = g;
                    *(f32 *)(p + 0x14) = 0.0290888231248f;
                    *(f32 *)(p + 0x1C) = 0.8f;
                    *(f32 *)(p + 0x20) = 0.8f;
                    *(f32 *)(p + 0xC) = one;
                    *(f32 *)(p + 0x10) = 0.3f;
                    hero_move_to(arg0 + 0x10, 0, *(f32 *)(arg0 + 0xF8));
                    ball_damage_pushed((u8 *)arg0, (u8 *)arg0 + 0x10, 0x10000, 0, 1, 0, 1.5f, 20.0f, one);
                    moby_set_state((s32)arg0, 4, -1);
                }
            }
        }
        break;
    case 4:
        func_L03_003A1370(arg0);
        hero_alpha_step(-1);
        teleport_hero_sparks(arg0, &D_001DE430_sda);
        *(u16 *)(arg0 + 0x34) &= 0xFFBE;
        *(u16 *)(arg0 + 0x34) |= *(u16 *)(*(char **)(arg0 + 0x24) + 0x44) & 0x1000;
        *(s32 *)(arg0 + 0x98) = *(s32 *)(*(char **)(arg0 + 0x24) + 0x10);
        if (hero_move_to_status() == 2) {
            hero_change_state_us(0x74, 1);
            moby_set_state((s32)arg0, 5, -1);
        }
        break;
    case 5: {
        char *q;
        *(u16 *)(arg0 + 0x34) &= 0xFFBE;
        *(u16 *)(arg0 + 0x34) |= *(u16 *)(*(char **)(arg0 + 0x24) + 0x44) & 0x1000;
        *(s32 *)(arg0 + 0x98) = *(s32 *)(*(char **)(arg0 + 0x24) + 0x10);
        q = D_001A4BE0_003A0B78.cur;
        if ((u8)q[0x23] >= 0xD) {
            hero_alpha_step(-1);
            teleport_hero_sparks(arg0, &D_001DE430_sda);
            func_L03_003A1370(arg0);
        } else {
            char *w;
            *((u8 *)&D_001A4BE0_003A0B78 + 0x25E5) = 1;
            w = (char *)D_001DFA1C_sda + (*(s32 *)p << 8);
            teleport_hero_to(w, 1);
            class_sound_play(1, 0, (s32)w, 0x19CD);
            moby_set_state((s32)arg0, 2, -1);
        }
        break;
    }
    }
}
/* localdecomp:end func_L03_003A0B78 */
