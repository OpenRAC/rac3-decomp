#include "common.h"
#include "names/us/levels/level_24.h"
#include "names/us/levels/shared.h"

/* NTSC-U counterpart of func_L24_003C4E38 (src/levels/24_insomniac_museum/L24_003C4E38.c): 0.1 -> 0.0833333 */
/* localdecomp:start func_L24_003C2FE8 */
typedef int u128_t __attribute__((mode(TI)));
typedef struct {
    u8 pad0[0x1E0];
    s16 h1E0;
    u8 pad1E2[0x25ED - 0x1E2];
    u8 b25ED;
    u8 pad25EE[0x27FC - 0x25EE];
    s32 w27FC;
} MuseumTeleporterHeroView;
extern MuseumTeleporterHeroView hero_us;
__asm__(".extern D_001A4BE0, 16");
extern u8 hero_position_us[];
extern u8 *hero_pad_us;
extern u8 *D_L24_001DF51C_003C2FE8;
extern f32 D_L24_001DEED0_003C2FE8;
__asm__(".extern D_L24_001DEED0_003C2FE8, 16");
extern u8 *D_L24_001DF600_003C2FE8;
__asm__(".extern D_L24_001DF600_003C2FE8, 16");
extern s32 D_L24_002CF570[];
extern void moby_set_state(void *, s32, s32);
extern f32 func_003BEBF8(void *, f32, f32);
extern void level_chunk_load(s32, s32);
extern void hero_teleport(void *, void *, s32, s32);
extern void draw_callback2_add(void *, void *);
extern void func_003C26C8(void *);
extern f32 func_00388800(void *, void *);
extern s32 message_slot_show(s32, s32, s32, s32, s32, s32, s32);
extern s32 message_slot_release(s32, s32);
extern void museum_teleporter_prompt_draw(void);

/* Steps a camera-link moby: in state 0 captures the linked moby's transform and sets state 1, later
 * eases a blend value to 1 in state 2 and sets hero and global fields. */
void museum_teleporter_update_us(u8 *a0) {
    u8 *p = *(u8 **)(a0 + 0x68);
    u8 st = a0[0x20];
    if (st == 0) {
        if (*(s32 *)(p + 0xC) != -1) {
            u8 *m = D_L24_001DF51C_003C2FE8 + (*(s32 *)(p + 0xC) << 8);
            *(u8 **)(p + 0x10) = m;
            *(u128_t *)(p + 0x20) = *(u128_t *)(m + 0x10);
            *(u128_t *)(p + 0x30) = *(u128_t *)(m + 0xF0);
        } else {
            *(u8 **)(p + 0x10) = 0;
        }
        *(s32 *)p = 0;
        a0[0x30] = 0xFF;
        *(f32 *)(p + 0x14) = 0.0f;
        moby_set_state(a0, 1, -1);
    } else {
        if (*(s32 *)(p + 0x4) == -1) {
            return;
        }
        if (*(s32 *)(p + 0x8) == -1) {
            return;
        }
        if (st == 2) {
            hero_us.h1E0 = 5;
            hero_us.b25ED = 1;
            func_003BEBF8(p + 0x14, 1.0f, 0.0833333358f);
            D_L24_001DEED0_003C2FE8 = *(f32 *)(p + 0x14);
            if (*(f32 *)(p + 0x14) != 1.0f) {
                return;
            }
            if (*(s32 *)p != 0) {
                hero_us.w27FC = 0;
                level_chunk_load(1, 0);
                hero_teleport(D_L24_001DF600_003C2FE8 + (*(s32 *)(p + 0x8) << 7) + 0x30, D_L24_001DF600_003C2FE8 + (*(s32 *)(p + 0x8) << 7) + 0x70, 0, 1);
            } else {
                hero_us.w27FC = 0;
                level_chunk_load(0, 0);
                hero_teleport(D_L24_001DF600_003C2FE8 + (*(s32 *)(p + 0x4) << 7) + 0x30, D_L24_001DF600_003C2FE8 + (*(s32 *)(p + 0x4) << 7) + 0x70, 0, 1);
            }
            moby_set_state(a0, 3, -1);
            return;
        }
        if (st == 3) {
            func_003BEBF8(p + 0x14, 0.0f, 0.0833333358f);
            D_L24_001DEED0_003C2FE8 = *(f32 *)(p + 0x14);
            if (*(f32 *)(p + 0x14) != 0.0f) {
                return;
            }
            moby_set_state(a0, 1, -1);
            return;
        }
    }
    if (*(s32 *)p != 0) {
        if (D_L24_002CF570[0] != 0) {
            return;
        }
        draw_callback2_add(museum_teleporter_prompt_draw, a0);
        if (!(*(u32 *)(hero_pad_us + 0x1A4) & 0x10)) {
            return;
        }
        if (*(u8 **)(p + 0x10) != 0) {
            *(u128_t *)(*(u8 **)(p + 0x10) + 0x10) = *(u128_t *)(p + 0x20);
            *(u128_t *)(*(u8 **)(p + 0x10) + 0xF0) = *(u128_t *)(p + 0x30);
            (*(u8 **)(p + 0x10))[0x20] = 0;
            func_003C26C8(*(u8 **)(p + 0x10));
        }
        *(s32 *)p = 0;
        moby_set_state(a0, 2, -1);
        return;
    }
    if (func_00388800(hero_position_us, a0 + 0x10) <= 6.0f) {
        message_slot_show(0, 4, 0x16B8, 1, 0, 0, 0);
        if (*(u32 *)(hero_pad_us + 0x1A4) & 0x10) {
            *(s32 *)p = 1;
            message_slot_release(0, 4);
            moby_set_state(a0, 2, -1);
        }
    }
}
/* localdecomp:end func_L24_003C2FE8 */
