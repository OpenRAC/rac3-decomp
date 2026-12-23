#include "common.h"

/* localdecomp:start func_L41_00414548 */
#include "vu0.h"
typedef struct { u8 p0[0x20]; u8 b20; u8 p21[0xF]; u8 b30; u8 p31[3]; u16 h34; u8 p36[0x32]; s32 *vars; u8 p6C[0x3C]; u8 bA8; } M_414548;
typedef struct { s32 explode_time; u8 p4[4]; s32 parts[4]; s32 part_count; } V_414548;
typedef struct { s32 w0; s32 w4; u8 p8[2]; u8 bA; u8 bB; } ES_414548;
typedef struct { u8 p0[0xA]; u16 hA; u8 p0C[0x14]; ES_414548 s20; } E_414548;
typedef struct { u8 b[8]; } B8_414548;
typedef struct { u32 q[8]; } __attribute__((aligned(16))) Q_414548;
extern const Q_414548 D_L41_00247590;
extern B8_414548 D_L41_00247578[];
extern B8_414548 D_L41_00247580[];
extern u8 *D_L41_0024865C;
__asm__(".extern D_L41_0024865C, 16");
extern u8 D_001A5CD0[];
extern s32 D_L41_00247550;
extern s32 D_002405D4;
extern s32 D_001A5DF8[];
extern s32 D_001D5BCC_sda;
extern f32 D_L41_00247554, D_L41_00247558, D_L41_0024755C, D_L41_00247568, D_L41_00247570, D_L41_00247574;
extern s32 D_L41_00247560, D_L41_00247564, D_L41_0024756C;
extern u8 D_L41_00243F20[8];
extern u8 *D_L41_00248700;
__asm__(".extern D_L41_00248700, 16");
__asm__(".extern D_L41_00247550, 4");
__asm__(".extern D_L41_00247554, 4");
__asm__(".extern D_L41_00247558, 4");
__asm__(".extern D_L41_0024755C, 4");
__asm__(".extern D_L41_00247560, 4");
__asm__(".extern D_L41_00247564, 4");
__asm__(".extern D_L41_00247568, 4");
__asm__(".extern D_L41_0024756C, 4");
__asm__(".extern D_L41_00247570, 4");
__asm__(".extern D_L41_00247574, 4");
extern s32 func_L01_00447490(void *, s32, s32);
extern void func_0014AD08(s32, s32, s32, s32, s32, void *);
extern void func_L40_004C5C78(s32, s32, void *, s32);
extern void func_0038CE20(void *, void *, f32);
extern s32 func_L39_005B43C8(s32, s32);
extern f32 func_L39_005B4410(f32, f32);
extern void func_0038D000(void *, void *, void *);
extern u8 *func_L01_004669B0(void *, f32, f32, f32, f32, s32, void *, u32, s32);
extern void func_L41_00491978(void *, void *, void *, void *, s32, s32, s32, s32, s32, s32, s32);
extern void func_003C2880(void *);

/* delayed_blast_prop_update: update of a prop that blows up after being hit: state 0 counts its linked parts (pVar +0x8, four entries); a first hit sets a timer (pVar +0x0 = net time + D_L41_00247550) and sends it to the other consoles with dme_send_app (channel 0x40 | id).
 * When the timer runs out it plays the level's explosion sounds, throws puffs of smoke from its parts and debris (func_L41_00491978), and removes itself.
 * @param moby the prop */
void func_L41_00414548(M_414548 *moby) {
    V_414548 *prop_vars = (V_414548 *)moby->vars;
    B8_414548 life_range = D_L41_00247578[0];
    B8_414548 size_range = D_L41_00247580[0];
    Q_414548 speed_range = D_L41_00247590;
    s32 i;
    s32 part_slot;
    if (moby->b20 == 0) {
        prop_vars->explode_time = -1;
        moby->b20 = 1;
        moby->b30 = 0xFF;
        moby->h34 |= 0x4000;
        prop_vars->part_count = 0;
        for (i = 0; i < 4; i++) {
            if (prop_vars->parts[i] > 0) {
                prop_vars->part_count++;
            }
        }
    }
    if (prop_vars->explode_time == -1) {
        if (func_L01_00447490(moby, -1, 0)) {
            u8 *net_state = D_001A5CD0;
            s32 payload[2];
            prop_vars->explode_time = *(s32 *)(net_state + 0x128) + D_L41_00247550;
            payload[0] = ((u8 *)moby - D_L41_0024865C) >> 8 & 0xFF;
            payload[1] = prop_vars->explode_time;
            if (*(s32 *)(net_state + 0x170) == 0) {
                func_0014AD08(net_state[0x7D4] | 0x40, *(s32 *)(net_state + 4), -1, D_002405D4, 8, payload);
            }
            moby->bA8 = 0xFF;
        }
    }
    if (prop_vars->explode_time >= 0 && prop_vars->explode_time < D_001A5DF8[0]) {
        vu0_v4 spawn_pos;
        vu0_v4 smoke_velocity;
        vu0_v4 random_offset;
        if (D_001D5BCC_sda == 0x29) {
            func_L40_004C5C78(0x13, 0, moby, 0);
            func_L40_004C5C78(0x14, 0, moby, 0);
        }
        if (prop_vars->part_count > 0) {
            func_0038CE20(&smoke_velocity, D_L41_00243F20, D_L41_00247570 * 0.020000001f);
            i = 0;
            part_slot = 0;
            while ((f32)i < D_L41_00247574) {
                u8 *part_matrix = D_L41_00248700 + (prop_vars->parts[part_slot] << 7);
                s32 r = func_L39_005B43C8(D_L41_00247560, D_L41_00247564);
                E_414548 *puff;
                random_offset.x = func_L39_005B4410(-1.0f, 1.0f);
                random_offset.y = func_L39_005B4410(-1.0f, 1.0f);
                random_offset.z = func_L39_005B4410(-1.0f, 1.0f);
                func_0038D000(&spawn_pos, &random_offset, part_matrix);
                vec_add_ba(&spawn_pos, &spawn_pos, part_matrix + 0x30);
                puff = (E_414548 *)func_L01_004669B0(&spawn_pos, D_L41_00247554, D_L41_00247558, D_L41_0024755C, D_L41_00247568 * 210000.0f, r, &smoke_velocity, D_L41_0024756C, 0);
                if (puff) {
                    ES_414548 *puff_data = &puff->s20;
                    puff->hA = 0x4B;
                    puff_data->w4 = 2;
                    puff_data->bA = 0x80;
                    puff_data->bB = puff->hA;
                }
                i++;
                part_slot++;
                if (!(part_slot < prop_vars->part_count)) {
                    part_slot = 0;
                }
            }
        }
        func_L41_00491978(moby, &speed_range, &size_range, &life_range, 0xFFFF, -1, -1, 1, 0xFFFF, 0xFF, 0);
        func_003C2880(moby);
    }
}
/* localdecomp:end func_L41_00414548 */
