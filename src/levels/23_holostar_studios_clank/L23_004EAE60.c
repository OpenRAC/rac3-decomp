#include "common.h"

/* localdecomp:start func_L23_004EAE60 */
/* func_L23_004EAE60 (Holostar Studios, Clank): the hero's per-frame state dispatcher,
 * func_L01_00507AF8 plus Clank's states 0x5A-0x62; a member of the 0x110 dispatcher family (docs/prep/FAMILIES.md; rac2 twin
 * func_L20_002DEBE0). Hero fields are read through the D_001A4BE0 array, which gives retail's
 * per-block `addiu $x,$s3,%lo(D_001A4BE0)`; the vector library's VU0 adds, quadword zero and
 * abs.s come from include/vu0.h, and qcopy is the library's plain quadword copy (its pointer
 * parameters are what keeps &v10 in a saved register across calls). D_001A4C60 (the hero's
 * position, +0x80) and D_L23_001DBDD4 are small-data symbols (docs/GLOBALS.md). The file needs
 * -mvu0-use-vf0-vf2 and @ps2as, and its div.s padding row (config/levels/divs_nops.txt). */
#include "vu0.h"
extern u8 *D_001D52FC;
extern u8 D_001425C0[];
extern u8 D_001A4BE0[];
extern u8 D_001A4C60[] __attribute__((section(".sdata")));
extern u8 D_001439F4[];
extern u8 D_00143A05[];
extern s32 D_L23_001D6740;
extern f32 D_L23_001DED30;
extern s32 D_L23_002D2730 __attribute__((section(".data")));
extern s32 D_L23_001DEC48;
extern u8 D_L23_002F5330[];
extern u8 D_L23_002F5540[];
extern u8 D_L23_002C6740[];
extern u8 D_L23_001E1A40[];
s32 func_0038CAD0(void *);
f32 func_0038CF00(void *, void *);
f32 func_0038DBA0(f32 a0, f32 a1);
void func_00393348(s32, s32, void *, void *, void *, s32, s32);
void func_00393BE8(u8 *object);
void func_00393C40(s8 *);
s32 func_00394620(s8 *);
void func_00394F48(void *a0);
void func_00394F90(u8 *object);
void func_00395478();
void func_003C3A10(u8 *object, s32 animation, s32 frame, s32 rate);
s32 func_00382498(s32 a0, s32 a1);
s32 func_003A3BB8(s32, s32);
void func_003E54E0(s32 argument);
void func_003E4D10(s32 argument);
s32 func_L01_003EB2D8(s32);
s32 func_L01_004606E8(s32, s32, void *, s32);
s32 func_L23_004C16D8(s32 arg);
u32 func_L01_004DFE80(u32 param_1);
void func_L01_004E11C0(s32 kind, s32 side, s32 play_sound, s32 duration);
void func_L01_004E1560(void);
s32 func_L01_004E9238(s32 index);
void func_L01_004EAA80(void);
s32 func_L01_004EDFC8(f32 x);
void func_L01_004EE850(s32, f32);
s32 func_L01_00504EC0(void);
s32 func_L01_005055A0(void);
s32 func_L01_00506298(s32 arg0, s32 arg1);
void func_L01_00506820(void);
s32 func_L01_00506888(s32 *selected);
void func_L01_00507380(void);
void func_L01_005075D8(void);
void func_L01_00507738(void);
void func_L01_0050F368(void);
void func_L01_0050FB40(s32 a0, s32 a1, f32 f12);
void func_L01_0050FED0(void);
s32 func_L01_00512DF8(s32);
s32 func_L23_004CFA98(s32);
s32 func_L23_004E3428(s32, s32);
void func_0038CB00(void *);
void func_L01_004EDE10(void);
s32 func_L01_004EDFA8(u8 *);
s32 func_L01_00513EF0(void);
void func_L23_004E8188(s32);
void func_L01_004EEBA8(void);
f32 func_L01_00510478(f32 time, f32 acceleration, f32 height);
void func_L01_004E5030(f32 arg0, f32 arg1, f32 arg2, f32 arg3);
s32 func_L01_00506E30(void);
void func_L01_0050FEE8(s32 value);
typedef struct { s32 w[11]; } Rec2C_4EAE60;
extern Rec2C_4EAE60 D_L23_002F72D0[];
extern s32 D_L23_001DBDF0[2];
__asm__(".extern D_L23_001DBDF0, 8");
s32 func_L01_005070E0(void);
f32 func_0038CED8(void *);
s32 func_L01_00507268(void);
void func_L01_005063E8(void);
void func_003C4BB0(f32 *, f32);
s32 func_L01_004F4E70(s32 index, s32 flags);
f32 func_0038CEA8(void *);
s32 func_L01_004E63F0(f32 *out, f32 scale, f32 amount);
void func_003C2F58(s8 *a0, s32 a1, s8 *a2);
void *func_L01_0046E078(s8 *object, void *position, f32 *velocity, s32 *config, s32 flag);
f32 func_0038CF38(void *, void *);
extern s32 D_L23_001DBC90[2];
__asm__(".extern D_L23_001DBC90, 8");
extern s32 D_L23_001DBCA0[2];
__asm__(".extern D_L23_001DBCA0, 8");
extern s32 D_L23_001D673C;
extern u8 D_001A30B0[];
void func_003A4F28(s32 a0);
void func_L01_00456230(u8 *entity, s32 enabled);
void func_0038D308(f32 *, f32 *);
void func_0038D000(f32 *, f32 *, f32 *);
s32 func_L01_003FB640(void *, s32, void *, f32);
f32 func_0038D098(f32);
f32 func_0038D0B0(f32);
s32 func_003D3CB0(void *, void *, s32, void *, s32);
void func_0038CF68(void *, void *, f32);
f32 func_L01_00447878(f32 *a, f32 *b, f32 *out, f32 d, f32 e);
f32 func_L01_00445EE0(f32 *a0, f32 *a1, s32 *a2, f32 factor);
f32 func_0038DAB8(f32 a0, f32 a1);
s32 func_L01_00476498(void *path, void *out, s32 *index, f32 *offset, s32 wrap, f32 step);
void func_0038CE20(void *, void *, f32);
s32 func_L01_004E8BC8(s8 *, void **, vu0_q *, void *, void *, s32 *, void *, s32, s32);
s32 func_L01_00476B98(void *, void *, void *, s32 *, f32 *, s32, f32, f32, f32);
f32 func_L01_005114B0(s8 *in);
f32 func_L01_00511748(f32 *a0, f32 *a1, s32 *out, f32 scale);
s32 func_L01_004EE7F8(f32);
extern s32 D_001D545C;
void func_L01_00337F38(void *, s32);
s32 func_L01_004E8318(s8 *, s8 *, s8 *);
void func_L01_004E1180(void);
void func_L01_00510CA0(s16, u8, u8, u8, f32, f32);
void func_L01_00511508(void *dst, void *src, f32 k);
extern u8 D_00142CA0[];
extern f32 D_L23_001DBDCC;
extern s32 D_L23_001DBDF4;
s32 func_L01_004FF5D8(void);
s32 func_L01_004FF610(void);
void func_L01_004F4ED0(s32);
void func_L01_004E5EB8(s32 dust, s32 debris, s32 model);
f32 func_003C4138(f32 *value, f32 target, f32 step);
void func_L01_00506BB0(void);
extern f32 D_L23_001DBDD4[2];
f32 func_003824E0(f32 a0, f32 a1);
void func_L01_004EC600(s32);
extern f32 D_L23_001DBD10;
__asm__(".extern D_L23_001DBD10, 4");
extern u8 D_L23_001D60F8;


s32 func_L01_00504FE0(void);
s32 func_L01_00504F70(void);

s32 func_L23_003099A8(void *);
s32 func_L01_00446780(void *, f32 *, s32, s32, s32, s32, f32, f32, f32);
extern f32 D_L23_001DBCCC;
__asm__(".extern D_L23_001DBCCC, 4");

/* Copies one quadword (a 16-byte vector) from src to dst. */
static __inline__ void qcopy_4EAE60(void *dst, void *src) {
    *(vu0_q *)dst = *(vu0_q *)src;
}

void func_L23_004EAE60(void) {
    /* Scratch vectors; `point` is the v10 that the comment above the file's declarations
       mentions. */
    f32 point[4] __attribute__((aligned(16)));
    f32 point2[4] __attribute__((aligned(16)));
    f32 velocity[4] __attribute__((aligned(16)));
    f32 basis[4] __attribute__((aligned(16)));
    f32 basis_col1[4] __attribute__((aligned(16)));
    f32 basis_col2[4] __attribute__((aligned(16)));
    s32 fidget_index;
    s32 chain_press_age;
    s32 spline_segment;
    f32 spline_offset;
    void *rail_spline;
    s32 rail_segment;
    s32 rail_offset;
    s32 rail_kind;
    s32 grind_apex_ticks;
    s32 grind_leap_apex_ticks;
    s32 jump_apex_ticks;
    s32 jump_press_age;
    s32 apex_ticks_45;
    s32 apex_ticks_54;
    s32 apex_ticks_5f;
    u8 *hero_moby;
    s32 start_state_type;
    s32 start_substate;
    s32 start_sequence;

    hero_moby = (((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v);
    start_state_type = (((struct { u8 pad[0x25CC]; s32 v; } *)D_001A4BE0)->v);
    start_substate = (((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v);
    start_sequence = (((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v);
    if ((((struct { u8 pad[0x234]; s32 v; } *)D_001A4BE0)->v) != 0) {
        func_L23_004CFA98(0);
    } else if (func_L23_004CFA98(1) != 0) {
        goto end;
    }
    func_L01_00507380();
    if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0) || ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 2)) {
            func_L23_004E3428(0x39, 1);
            goto end;
        }
    }
    if (func_L01_005055A0() != 0) {
        goto end;
    }
    if (func_L01_00504FE0() != 0) {
        goto end;
    }
    if (func_L01_00504F70() != 0) {
        goto end;
    }
    if (func_L01_00504EC0() != 0) {
        goto end;
    }
    if ((((((struct { u8 pad[0x1A4]; s32 v; } *)D_001D52FC)->v) & 0x10) || ((((struct { u8 pad[0x1C4]; s32 v; } *)D_001D52FC)->v) & 0x10)) && ((((struct { u8 pad[0x121C]; u8 v; } *)D_001A4BE0)->v) != 2) && (D_L23_002D2730 == 0) && (D_00143A05[1] == 0) && (D_L23_001DEC48 >= 8) && ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0x58)) {
        if ((((((struct { u8 pad[0x25ED]; u8 v; } *)D_001A4BE0)->v) == 0) || ((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) == 1) || ((((struct { u8 pad[0x1D2]; s16 v; } *)D_001A4BE0)->v) != 0))
            && (((((struct { u8 pad[0x25E8]; u8 v; } *)D_001A4BE0)->v) == 0) || ((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) == 1) || ((((struct { u8 pad[0x1D2]; s16 v; } *)D_001A4BE0)->v) != 0))) {
            switch ((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v)) {
            case 0:
            case 3:
                if ((((struct { u8 pad[0x2882]; s16 v; } *)D_001A4BE0)->v) != 0) {
                    (((struct { u8 pad[0x287E]; s16 v; } *)D_001A4BE0)->v) = 0x16;
                } else {
                    (((struct { u8 pad[0x287E]; s16 v; } *)D_001A4BE0)->v) = 0xC;
                }
                func_00393348(0x23, 0, func_00393BE8, func_00393C40, func_00394620, 0, 0);
                func_003E4D10(0x12C);
                func_003E54E0(0x96);
                break;
            case 1:
                func_00393348(0x23, 0, func_00394F48, func_00394F90, func_00395478, 0, 0);
                break;
            }
        }
    }
    func_L01_005075D8();
    func_L01_00507738();
    if ((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) < D_L23_001DED30) {
        if (((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 2.0f) && ((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 2) && ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0x79)) {
            func_L23_004E3428(0x79, 1);
            goto end;
        }
    }
    switch ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v)) {
    case 0x0:
    {
        s32 not_strafing;
        s32 sequence;
        u8 *moby;
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_L01_00512DF8(func_003A3BB8(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) || (D_001439F4[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 0x6F))
            && (func_L01_003EB2D8(0) == 0)) {
            func_L23_004E3428(1, 1);
            break;
        }
        func_L01_0050FED0();
        if ((((struct { u8 pad[0x2877]; u8 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x87, 1);
            break;
        }
        not_strafing = (((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) == 0;
        {
        s32 one = 1;
        (((struct { u8 pad[0x1436]; s8 v; } *)D_001A4BE0)->v) = 0;
        if ((((struct { u8 pad[0x1314]; s32 v; } *)D_001A4BE0)->v) == 2) {
            moby = (((struct { u8 pad[0x12F0]; u8 * v; } *)D_001A4BE0)->v);
            if ((moby != 0) && ((((struct { u8 pad[0x60]; u8 v; } *)moby)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)moby)->v) != one)) {
                func_003C3A10(moby, one, 0, 6);
            }
            moby = (((struct { u8 pad[0x12F4]; u8 * v; } *)D_001A4BE0)->v);
            if ((moby != 0) && ((((struct { u8 pad[0x60]; u8 v; } *)moby)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)moby)->v) != 1)) {
                func_003C3A10(moby, 1, 0, 6);
            }
        }
        }
        if (((((struct { u8 pad[0x258]; f32 v; } *)D_L23_002F5540)->v) > 0.61086524f) || ((((struct { u8 pad[0x254]; f32 v; } *)D_L23_002F5540)->v) > 0.43633232f)) {
            moby = (((struct { u8 pad[0x12F0]; u8 * v; } *)D_001A4BE0)->v);
            if ((moby != 0) && ((((struct { u8 pad[0x43]; u8 v; } *)moby)->v) != 1)) {
                func_003C3A10(moby, 1, 0, 0xA);
            }
            moby = (((struct { u8 pad[0x12F4]; u8 * v; } *)D_001A4BE0)->v);
            if ((moby != 0) && ((((struct { u8 pad[0x43]; u8 v; } *)moby)->v) != 1)) {
                func_003C3A10(moby, 1, 0, 0xA);
            }
        }
        sequence = func_L01_004DFE80((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v));
        if ((sequence == func_L23_004C16D8(0)) && not_strafing && ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) != 0x12)) {
            if (func_L01_00506888(&fidget_index) != 0) {
                u8 *row;
                (((struct { u8 pad[0x27F8]; s32 v; } *)D_001A4BE0)->v) = fidget_index;
                (((struct { u8 pad[0x208]; s16 v; } *)D_001A4BE0)->v) = 0x64;
                row = D_L23_002F5330 + fidget_index * 0x70;
                (((struct { u8 pad[0x60]; s32 v; } *)row)->v) = (((struct { u8 pad[0x5C]; f32 v; } *)row)->v) * 50.0f;
                if ((((struct { u8 pad[0x44]; s32 v; } *)row)->v) != 0) {
                    func_L23_004E3428(0x3C, 1);
                } else {
                    func_L01_0050FB40((((struct { u8 pad[0x48]; s32 v; } *)row)->v), 0, 10.0f);
                }
            }
        } else if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            s32 keep = 0;
            if (((((struct { u8 pad[0x25E9]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x25EB]; u8 v; } *)D_001A4BE0)->v) != 0) && (((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == (((struct { u8 pad[0x2830]; s32 v; } *)D_001A4BE0)->v)) || ((((struct { u8 pad[0xE78]; s32 v; } *)D_001A4BE0)->v) != 0))) {
                keep = 1;
            }
            if (keep == 0) {
                (((struct { u8 pad[0x25E9]; s8 v; } *)D_001A4BE0)->v) = 0;
                if (func_L23_004C16D8(0) == 0x4A) {
                    func_L01_0050FB40(func_L23_004C16D8(0), 0, 15.0f);
                } else {
                    func_L01_0050FB40(func_L23_004C16D8(0), 0, -2.0f);
                }
            }
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 9) {
            u8 *back_clank = (((struct { u8 pad[0x12F4]; u8 * v; } *)D_001A4BE0)->v);
            if ((back_clank != 0) && ((((struct { u8 pad[0x43]; u8 v; } *)back_clank)->v) == 1) && (func_0038CAD0(D_001A4BE0 + 0x2870) != 0) && ((((struct { u8 pad[0x258]; f32 v; } *)D_L23_002F5540)->v) < 0.55850536f) && ((((struct { u8 pad[0x254]; f32 v; } *)D_L23_002F5540)->v) < 0.34906584f) && ((((struct { u8 pad[0x1314]; s32 v; } *)D_001A4BE0)->v) == 2)) {
                (((struct { u8 pad[0x2870]; s32 v; } *)D_001A4BE0)->v) = func_00382498(0x5C, 0xE1);
                func_L01_0050F368();
            }
        }
        if (((((struct { u8 pad[0x25E9]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x25EB]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x2874]; s16 v; } *)D_001A4BE0)->v) == 0)
            && ((D_001439F4[0] != 1) || (fabs_asm((((struct { u8 pad[0x15A0]; f32 v; } *)D_001A4BE0)->v)) < 0.17453292f))) {
            s32 slot = func_L01_004E9238(0);
            if (slot != (((struct { u8 pad[0x2834]; s32 v; } *)D_001A4BE0)->v)) {
                func_L01_004EAA80();
            } else {
                s32 wanted_sequence = (((struct { u8 pad[0x24]; s32 v; } *)(D_L23_002C6740 + D_001425C0[slot] * 0xF0))->v);
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != wanted_sequence) {
                    if ((((struct { u8 pad[0xE78]; s32 v; } *)D_001A4BE0)->v) != 0) {
                        (((struct { u8 pad[0xE84]; s32 v; } *)D_001A4BE0)->v) = 1;
                    }
                    (((struct { u8 pad[0x2830]; s32 v; } *)D_001A4BE0)->v) = wanted_sequence;
                    func_L01_0050FB40(wanted_sequence, 0, -4.0f);
                }
            }
        }
        func_L01_004EE850(0, 1.0f);
        if (((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x36C]; s16 v; } *)D_001A4BE0)->v) == 0)) {
            func_L23_004E3428(0x7B, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) >= 4) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 0.4f)) {
            if (((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) != 8) || ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xC)) {
                func_L23_004E3428(6, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) != 0) {
            break;
        }
        {
            s32 ok = 1;
            if (((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 1) || ((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 0x1D)) {
                if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) <= 3) {
                    ok = 0;
                }
            }
            if (ok && ((((struct { u8 pad[0x368]; s16 v; } *)D_001A4BE0)->v) != 1)) {
                if (func_L01_00506298(((((struct { u8 pad[0x1EE]; s16 v; } *)D_001A4BE0)->v) != 0) ? 1 : 6, 0) != 0) {
                    break;
                }
            }
        }
        if (((((struct { u8 pad[0x368]; s16 v; } *)D_001A4BE0)->v) == 1) && (D_L23_001D6740 == 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 6, 0, 0) != 0)) {
            func_L23_004E3428(0x73, 1);
            break;
        }
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0)) && ((((struct { u8 pad[0x360]; s32 v; } *)D_001A4BE0)->v) != 0)) {
            if (((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != 0x1A) || !((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) < 108.0f)) {
                func_L23_004E3428(4, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0x5DC]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x27, 1);
            break;
        }
        if (((((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x340]; f32 v; } *)D_001A4BE0)->v) > 0.08726646f)) {
            func_L23_004E3428(0x2E, 1);
            break;
        }
        {
            s32 go = 1;
            s32 turned;
            if ((((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 1) || ((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 0x1D)) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x14) && ((((struct { u8 pad[0x368]; s16 v; } *)D_001A4BE0)->v) != 1)) {
                func_L01_004EE850(0, 1.0f);
                if ((func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x18]; f32 v; } *)D_L23_001E1A40)->v)) > 1.2217305f) && (func_0038CF00(D_001A4BE0 + 0x80, D_L23_001E1A40) < 2.5f)) {
                    go = 0;
                }
            }
            turned = func_L01_004EDFC8(0.17453292f);
            if (go == 0) {
                break;
            }
            if ((turned != 0) || ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.22f)) {
                s32 side = (((struct { u8 pad[0x147F]; u8 v; } *)D_001A4BE0)->v);
                func_L01_004E11C0(side, 0, 0, 0x1E);
                func_L01_004E11C0(side, 1, 0, 0x1E);
                func_L23_004E3428(2, 1);
            }
        }
        break;
    }
    case 0x3C:
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_L01_00512DF8(func_003A3BB8(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) || (D_001439F4[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 0x6F))
            && (func_L01_003EB2D8(0) == 0)) {
            func_L23_004E3428(1, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) || ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(0x40, 0)) || ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
            func_L23_004E3428(0x3D, 1);
            break;
        }
        func_L01_004EEBA8();
        if ((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > 0.0f) {
            func_L23_004E3428(0x3D, 1);
            break;
        }
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L01_00506820();
            func_L23_004E3428(0, 1);
        }
        break;
    case 0x3D:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 8) {
            break;
        }
        func_L01_00506820();
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(6, 1);
            break;
        }
        if (func_L01_00506298(6, 0) != 0) {
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0)) {
            func_L23_004E3428(4, 1);
            break;
        }
        func_L01_004EEBA8();
        if ((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > 0.0f) {
            func_L23_004E3428(2, 1);
            break;
        }
        func_L23_004E3428(0, 1);
        break;
    case 0x39:
    case 0x43:
    case 0x56:
    case 0x63:
    case 0x6C:
    case 0x82:
    case 0x84:
    case 0x9F:
    case 0xA0:
        if (((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) || ((((struct { u8 pad[0x25F1]; u8 v; } *)D_001A4BE0)->v) != 0)) {
            if ((((struct { u8 pad[0x21E]; s16 v; } *)D_001A4BE0)->v) != 0) {
                (((struct { u8 pad[0x25F1]; u8 v; } *)D_001A4BE0)->v) = 1;
                (((struct { u8 pad[0xC00]; s32 v; } *)D_001A4BE0)->v) = 0;
                func_0038CB00(D_001A4BE0 + 0x21E);
                return;
            }
            if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xA0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x44)) {
                return;
            }
            func_L01_004EDE10();
            return;
        }
        if (func_0038CAD0(D_001A4BE0 + 0x23C) == 2) {
            func_L01_004EDE10();
        }
        break;
    case 0x81:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0xB8) {
            break;
        }
        func_L01_004EDE10();
        return;
    case 0x50:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0xB8) {
            break;
        }
        func_L01_004EDE10();
        return;
    case 0x32:
    case 0x34:
    {
        u32 hero_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
        if (hero_state == 0x32) {
            f32 h;
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) * 12.5f;
            if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.25f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.25f;
            }
            if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 0.75f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.75f;
            }
            if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == hero_state) && !((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & 0xC0) && ((h = (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) > 9.0f) && (h < 19.0f) && ((((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v) != 1) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.1f) && ((((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) < 0.040000003f)) {
                func_L23_004E3428(0x33, 1);
                break;
            }
        }
        if (((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & 0xA)) {
            if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x32) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x12)) {
                func_L23_004E3428(0x34, 1);
                break;
            }
        } else if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x34) {
            if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) {
                func_L23_004E3428(0x32, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x34) {
            s32 buttons = (((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v);
            if (!(buttons & 0xC0) && ((((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v) != 1) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.7f) && !(buttons & 0xA)) {
                func_L23_004E3428(0x33, 1);
            }
        }
        break;
    }
    case 0x33:
    {
        s32 buttons;
        if (((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != 0x37)) {
            func_L01_0050FB40(0x37, 0, 9.0f);
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.2f) || ((buttons = (((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v)) & 0xC0) || (((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) == 0) && (buttons & 0xA))) {
            if ((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x32, 1);
            } else if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & 0xA) {
                func_L23_004E3428(0x34, 1);
            } else {
                func_L23_004E3428(0x32, 1);
            }
        }
        break;
    }
    case 0x36:
        if (((((struct { u8 pad[0x1F8]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 9)) {
            func_L23_004E3428(0x12, 1);
            break;
        }
        (((struct { u8 pad[0x25E8]; u8 v; } *)D_001A4BE0)->v) = 1;
        if (((((struct { u8 pad[0x1FE]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x120]; s32 v; } *)((((struct { u8 pad[0x24]; u8 * v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v)))->v) != 0)) {
            if ((func_L01_004606E8(0x80, 6, 0, 0) != 0) || (((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(0xA, 6, 0, 0) != 0))) {
                if ((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) != 0) {
                    func_L23_004E3428(0x32, 1);
                } else if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & 0xA) {
                    func_L23_004E3428(0x34, 1);
                } else {
                    func_L23_004E3428(0x32, 1);
                }
                break;
            }
        }
        if (((((struct { u8 pad[0x25EA]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x2848]; f32 v; } *)D_001A4BE0)->v) < 0.4f) && (func_L23_004E3428(0, 0) != 0)) {
            func_L01_0050FB40(func_L23_004C16D8(0), 0, 15.0f);
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.2f) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 9)) {
            func_L23_004E3428(0x35, 1);
        }
        break;
    case 0x35:
        if (((((struct { u8 pad[0x1F8]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0)) {
            func_L23_004E3428(0x12, 1);
            break;
        }
        if (((((struct { u8 pad[0x1FE]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x120]; s32 v; } *)((((struct { u8 pad[0x24]; u8 * v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v)))->v) != 0) && (func_L01_004606E8(0x80, 6, 0, 0) != 0)) {
            if ((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x32, 1);
            } else if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & 0xA) {
                func_L23_004E3428(0x34, 1);
            } else {
                func_L23_004E3428(0x32, 1);
            }
            break;
        }
        if (((((struct { u8 pad[0x25EA]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x2848]; f32 v; } *)D_001A4BE0)->v) < 0.7f)) {
            func_L23_004E3428(0x75, 0);
            func_L01_0050FB40(((((struct { u8 pad[0x188]; s32 v; } *)((((struct { u8 pad[0x24]; u8 * v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v)))->v) == 0) ? 3 : 0x50, 0, 14.0f);
            (((struct { u8 pad[0xF8]; s32 v; } *)D_001A4BE0)->v) = 0;
            (((struct { u8 pad[0x118]; s32 v; } *)D_001A4BE0)->v) = 0;
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.1f) && ((((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) == 0.0f) && ((((struct { u8 pad[0x728]; s32 v; } *)D_001A4BE0)->v) == 0)) {
            func_L23_004E3428(0x36, 1);
        }
        break;
    case 0x78:
        if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
            func_L23_004E3428(0x6C, 1);
            func_L01_0050FB40(0x4F, 0x28, 15.0f);
        } else if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L23_004E3428(0x33, 1);
        } else if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x2B) {
            func_L23_004E3428(0x33, 0);
        }
        break;
    case 0x77:
        if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
            func_L23_004E3428(0x6C, 1);
            func_L01_0050FB40(0x4F, 0x25, 15.0f);
        } else if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x2B) {
            func_L23_004E3428(0x36, 0);
        }
        break;
    case 0x1:
    {
        u8 *p;
        s32 ok;
        s32 late;
        s32 sequence;
        if (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) == 0) && (((((struct { u8 pad[0x25EB]; u8 v; } *)D_001A4BE0)->v) == 0) || ((((struct { u8 pad[0x25E5]; u8 v; } *)D_001A4BE0)->v) != 0))) {
            if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0)) {
                func_L01_0050FB40(0xD, 0, 7.0f);
            } else {
                s32 a = func_L23_004C16D8(1);
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != a) {
                    func_L01_0050FB40(a, 0, 7.0f);
                }
            }
        }
        p = (((struct { u8 pad[0x1200]; u8 * v; } *)D_001A4BE0)->v);
        ok = 1;
        if ((p != 0) && (func_L01_004EDFA8(p) != 0)) {
            if ((((struct { u8 pad[0x20]; u8 v; } *)p)->v) != 0) {
                if (func_L01_00513EF0() == 0) {
                    ok = 0;
                }
            }
        }
        late = 0;
        if ((((struct { u8 pad[0x25E5]; u8 v; } *)D_001A4BE0)->v) == 0) {
            late = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x1A;
        }
        if ((!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(4, 0)) && ok) || late) {
            if ((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E8188(0);
            } else if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0)) {
                func_L23_004E3428(4, 1);
            } else {
                func_L23_004E3428(0, 0);
                sequence = func_L23_004C16D8(1);
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != sequence) {
                    func_L01_0050FB40(sequence, 0, 7.0f);
                }
            }
        }
        break;
    }
    case 0x2F:
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & (((struct { u8 pad[0x1210]; s32 v; } *)D_001A4BE0)->v)) && ((((struct { u8 pad[0x1EC]; s16 v; } *)D_001A4BE0)->v) == 0)) {
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x31) {
                func_L23_004E3428(0, 0);
            } else {
                func_L23_004E3428(0, 1);
            }
        }
        break;
    case 0x14:
    {
        u8 *row;
        s32 press_window;
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x14) {
            s32 n = func_L01_00510478(60.0f, 0.052f, -1.0f);
            f32 field_be0 = (((struct { u8 pad[0xBE0]; f32 v; } *)D_001A4BE0)->v);
            s32 top = 0x1A;
            if (field_be0 == 0.0f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.33f;
            } else if ((field_be0 != 0.0f) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) && (n != 0) && (((f32)top - (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) > 1.0f)) {
                func_L01_004E5030((f32)top, (f32)n, 0.5f, -1.0f);
                if (((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 0.7f) && ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.75f)) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.75f;
                }
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) < (f32)top)) {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 2.0f;
            } else {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.0f;
            }
        }
        row = (u8 *)&D_L23_002F72D0[(((struct { u8 pad[0xBDC]; s16 v; } *)D_001A4BE0)->v)];
        press_window = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0xC]; s32 v; } *)row)->v)) * 2;
        if ((f32)(((struct { u8 pad[0x14]; s32 v; } *)row)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) != 0) {
                break;
            }
            if (func_L01_004606E8(func_003A3BB8(0x40, 0), press_window, 0, 0) != 0) {
                if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
                    func_L23_004E3428(7, 1);
                    break;
                }
                if (func_L01_00506E30() != 0) {
                    break;
                }
            }
        }
        if (((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && ((f32)(((struct { u8 pad[0x18]; s32 v; } *)row)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v))) {
            func_L23_004E3428(0, 0);
        }
        break;
    }
    case 0x13:
    case 0x15:
    {
        u8 *row = (u8 *)&D_L23_002F72D0[(((struct { u8 pad[0xBDC]; s16 v; } *)D_001A4BE0)->v)];
        s32 press_window = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0xC]; s32 v; } *)row)->v)) * 2;
        u32 hero_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
        s32 lim;
        f32 h;
        if (hero_state == 0x15) {
            press_window = 7;
        }
        if ((f32)(((struct { u8 pad[0x14]; s32 v; } *)row)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) != 0) {
                goto tail13;
            }
            if ((hero_state != 0x15) || ((((struct { u8 pad[0x368]; s16 v; } *)D_001A4BE0)->v) != 1)) {
                if (func_L01_004606E8(func_003A3BB8(0x40, 0), press_window, 0, 0) != 0) {
                    if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
                        func_L23_004E3428(7, 1);
                        break;
                    }
                    if (func_L01_00506E30() != 0) {
                        break;
                    }
                }
            }
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) != 0) {
            goto tail13;
        }
        if (((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 34.0f) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.9f)) {
            func_L23_004E3428(2, 0);
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 2) {
                func_L01_0050FB40(3, D_L23_001DBDF0[(((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v)], 11.0f);
            }
            break;
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) != 0) {
            goto tail13;
        }
        lim = (((struct { u8 pad[0x18]; s32 v; } *)row)->v);
        h = (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v);
        if ((f32)lim < h) {
            if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.8f) {
                func_L23_004E3428(2, 1);
                break;
            }
            if ((f32)(lim + 5) < h) {
                func_L23_004E3428(0, 0);
                break;
            }
            if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
                func_L23_004E3428(0, 0);
            }
            break;
        }
    tail13:
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x15) && ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) != 9) && ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) != 0x7F)) {
            func_L23_004E3428(0, 1);
            break;
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x15) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x54) && ((((struct { u8 pad[0xC24]; s32 v; } *)D_001A4BE0)->v) < 0x1A)) {
            func_L01_0050FEE8(2);
            (((struct { u8 pad[0xC24]; s32 v; } *)D_001A4BE0)->v) = 0x1A;
        }
        break;
    }
    case 0x88:
        if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 37.0f) {
            if ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) != 0) {
                goto tail88;
            }
            if (func_L01_004606E8(func_003A3BB8(0x40, 0), 6, 0, 0) != 0) {
                if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
                    func_L23_004E3428(7, 1);
                    break;
                }
                if (func_L01_00506E30() != 0) {
                    break;
                }
            }
        }
        if (((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 37.0f)) {
            func_L23_004E3428(0, 0);
            func_L01_0050FB40(func_L23_004C16D8(0), 0, 12.0f);
            break;
        }
    tail88:
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x15) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x54) && ((((struct { u8 pad[0xC24]; s32 v; } *)D_001A4BE0)->v) < 0x1A)) {
            func_L01_0050FEE8(2);
            (((struct { u8 pad[0xC24]; s32 v; } *)D_001A4BE0)->v) = 0x1A;
        }
        break;
    case 0x7C:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L23_004E3428(0, 1);
        }
        break;
    case 0x2:
    case 0x2E:
    case 0x75:
    {
        s32 n;
        s32 turned;
        u32 hero_state;
        if (((((struct { u8 pad[0x3EE]; u8 v; } *)D_001A4BE0)->v) != 0) && (((((struct { u8 pad[0x44]; f32 v; } *)hero_moby)->v) > 0.9f) || ((((struct { u8 pad[0x42]; u8 v; } *)hero_moby)->v) != 0xFF))) {
            (((struct { u8 pad[0x3EE]; u8 v; } *)D_001A4BE0)->v) = 0;
        }
        if (((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x36C]; s16 v; } *)D_001A4BE0)->v) == 0)) {
            func_L23_004E3428(0x7B, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) >= 6) && (((((struct { u8 pad[0x25D4]; s32 v; } *)D_001A4BE0)->v) != 0x12) || ((((struct { u8 pad[0x25EA]; u8 v; } *)D_001A4BE0)->v) == 0)) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 1.35f) && (func_L01_005070E0() == 0)) {
            func_L23_004E3428(6, 1);
            break;
        }
        n = 7;
        if ((((struct { u8 pad[0x1EE]; s16 v; } *)D_001A4BE0)->v) != 0) {
            n = 1;
        }
        if ((func_L01_004606E8(func_003A3BB8(0x40, 0), n, 0, 0) != 0) && (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) < 7) || ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 0.5f) || ((((struct { u8 pad[0x202]; s16 v; } *)D_001A4BE0)->v) != 0))) {
            func_L01_004EE850(0, 1.0f);
            if (func_L01_00506298(n, 1) != 0) {
                break;
            }
            if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.85f) {
                if (((((struct { u8 pad[0x1434]; s16 v; } *)D_001A4BE0)->v) == 0) && (((((struct { u8 pad[0x16B0]; s32 v; } *)D_001A4BE0)->v) != 1) || (func_L01_004606E8(0x28, 2, 0, 0) == 0))) {
                    func_L23_004E3428(9, 1);
                } else {
                    func_L23_004E3428(7, 1);
                }
            } else {
                func_L23_004E3428(7, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) {
            break;
        }
        if ((((((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) == 0) || (((((struct { u8 pad[0x174]; f32 v; } *)D_001A4BE0)->v) < 0.040000003f) && ((((struct { u8 pad[0x340]; f32 v; } *)D_001A4BE0)->v) < 0.08726646f)))
            && ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_L01_00512DF8(func_003A3BB8(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) || (D_001439F4[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 0x6F))
            && (func_L01_003EB2D8(0) == 0)) {
            func_L23_004E3428(1, 1);
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0)) {
            func_L23_004E3428(4, 1);
            break;
        }
        if (((((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x2E)) {
            f32 speed = func_0038CED8(D_001A4BE0 + 0x110);
            s32 sequence;
            if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.17f) && (((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x32) || ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x7B) || (((sequence = (((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v)) == func_L23_004C16D8(0)) && ((((struct { u8 pad[0x340]; f32 v; } *)D_001A4BE0)->v) > 0.08726646f))) && ((((struct { u8 pad[0x1CC]; s32 v; } *)D_001A4BE0)->v) >= 8) && ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0)) {
                func_L01_0050FB40(0x54, 0, 12.0f);
            } else if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.3f) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != 0x32) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != 0x7B) && ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0)) {
                if ((((((struct { u8 pad[0x1434]; s16 v; } *)D_001A4BE0)->v) != 0) || (((((struct { u8 pad[0x16B0]; s32 v; } *)D_001A4BE0)->v) == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) && ((((struct { u8 pad[0x1436]; u8 v; } *)D_001A4BE0)->v) != 0)) {
                    func_L01_0050FB40(0x7B, 0, 12.0f);
                } else {
                    func_L01_0050FB40(0x32, 0, 12.0f);
                }
            } else if (((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x54) && ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.17f) && ((((struct { u8 pad[0x340]; f32 v; } *)D_001A4BE0)->v) < 0.08726646f) && (speed < 0.034f)) {
                func_L01_0050FB40(func_L23_004C16D8(0), 0, 17.0f);
            }
        }
        hero_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
        if ((hero_state == 2) || (hero_state == 0x80)) {
            if ((((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x2E, 1);
            }
        } else if (hero_state == 0x2E) {
            if ((((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) == 0) {
                func_L23_004E3428(2, 1);
            }
        }
        if ((((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) != 0) {
            if ((((((struct { u8 pad[0x1434]; s16 v; } *)D_001A4BE0)->v) != 0) || (((((struct { u8 pad[0x16B0]; s32 v; } *)D_001A4BE0)->v) == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) && ((((struct { u8 pad[0x1436]; u8 v; } *)D_001A4BE0)->v) != 0)) {
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x32) {
                    func_L01_0050FB40(0x7B, 0, 7.0f);
                }
            } else {
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x7B) {
                    func_L01_0050FB40(0x32, 0, 6.0f);
                }
            }
        }
        hero_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
        if (hero_state == 2) {
            if ((((struct { u8 pad[0x25EA]; u8 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x75, 1);
            }
        } else if (hero_state == 0x75) {
            if ((((struct { u8 pad[0x25EA]; u8 v; } *)D_001A4BE0)->v) == 0) {
                func_L23_004E3428(2, 1);
            }
        }
        if ((((struct { u8 pad[0x5DC]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x27, 1);
            break;
        }
        turned = func_L01_004EDFC8(0.034906585f);
        hero_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
        if (hero_state == 2) {
            if ((((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.17f) || ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) != 0)) && (turned == 0) && (((((struct { u8 pad[0x3F0]; s32 v; } *)D_001A4BE0)->v) == 0) || (fabs_asm((((struct { u8 pad[0x1A8]; f32 v; } *)D_001A4BE0)->v)) < 0.017453292f))) {
                s32 sequence;
                if (func_L01_00507268() != 0) {
                    break;
                }
                if (func_L23_004E3428(0, 0) != 0) {
                    func_003C4BB0((f32 *)(D_001A4BE0 + 0x160), 0.030000001f);
                    if ((((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) > 0.030000001f) {
                        (((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) = 0.030000001f;
                    }
                    sequence = func_L23_004C16D8(1);
                    if (sequence == 0x4A) {
                        func_L01_0050FB40(0x4A, 0, 12.0f);
                    } else {
                        func_L01_0050FB40(sequence, 0, -1.0f);
                    }
                }
            } else {
                func_L01_005063E8();
            }
        } else if (hero_state == 0x2E) {
            if (((((struct { u8 pad[0x1D4]; s32 v; } *)D_001D52FC)->v) != 0) && (func_0038CED8(D_001A4BE0 + 0xF0) < 0.001f) && ((((struct { u8 pad[0x340]; f32 v; } *)D_001A4BE0)->v) < 0.08726646f) && (func_L23_004E3428(0, 0) != 0)) {
                func_L01_0050FB40(func_L23_004C16D8(0), 0, 14.0f);
            }
            if (((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v) == 0x32) || ((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v) == 0x7B)) {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = (1.0f - (((struct { u8 pad[0x3E0]; f32 v; } *)D_001A4BE0)->v)) * 2.0f;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 1.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.7f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.75f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.75f;
                }
            } else if ((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v) == 0x54) {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) * 8.333333f;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 1.1f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.1f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.3f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.3f;
                }
            }
        } else if (hero_state == 0x75) {
            if (((((struct { u8 pad[0x1D4]; s32 v; } *)D_001D52FC)->v) != 0) && (func_0038CED8(D_001A4BE0 + 0xF0) < 0.064f) && (func_L23_004E3428(0, 0) != 0)) {
                func_L01_0050FB40(func_L23_004C16D8(0), 0, 14.0f);
            }
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) * 29.166666f;
            if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.6f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.6f;
            }
            if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 1.05f) {
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.05f;
            }
        }
        if (((((struct { u8 pad[0x368]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1278]; s32 v; } *)D_001A4BE0)->v) == 0xD) && ((((struct { u8 pad[0x2634]; s32 v; } *)D_001A4BE0)->v) != 0)) {
            (((struct { u8 pad[0x2650]; s32 v; } *)D_001A4BE0)->v) = 1;
        }
        break;
    }
    case 0x80:
    {
        s32 one = 1;
        s32 flag = 0;
        if ((((struct { u8 pad[0x368]; s16 v; } *)D_001A4BE0)->v) != 0) {
            flag = 1;
        }
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
            if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x33) {
                flag = one;
            }
        }
        if ((((struct { u8 pad[0x25E9]; u8 v; } *)D_001A4BE0)->v) != 0) {
            flag = one;
        }
        if (flag != 0) {
            if ((((struct { u8 pad[0x2634]; s32 v; } *)D_001A4BE0)->v) != 0) {
                (((struct { u8 pad[0x2650]; s32 v; } *)D_001A4BE0)->v) = one;
            }
            func_L01_004F4E70(9, 0);
            (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 0x19;
            func_L23_004E3428(3, 0);
            func_L01_0050FB40(6, 4, 9.0f);
        } else if ((((struct { u8 pad[0x984]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0, 0);
            func_L01_0050FB40(func_L23_004C16D8(0), 0, -2.0f);
        } else {
            if ((((struct { u8 pad[0x2A7]; u8 v; } *)D_001A4BE0)->v) != 0) {
                f32 a = func_0038CEA8(D_001A4BE0 + 0x110);
                if (a < func_0038CEA8(D_001A4BE0 + 0xF0) * 0.75f) {
                    func_L23_004E3428(0x7C, 1);
                    break;
                }
                if (func_L01_004E63F0(0, 1.0f, 1.25f) != 0) {
                    func_L23_004E3428(0x7C, 1);
                    break;
                }
            }
            *(vu0_q *)velocity = 0;
            velocity[0] = -0.10000001f;
            func_003C2F58((((struct { u8 pad[0x25C0]; s8 * v; } *)D_001A4BE0)->v), 0x16, (s8 *)point);
            func_003C2F58((((struct { u8 pad[0x25C0]; s8 * v; } *)D_001A4BE0)->v), 0x17, (s8 *)point2);
            func_L01_0046E078((((struct { u8 pad[0x25C0]; s8 * v; } *)D_001A4BE0)->v), point, velocity, (s32 *)D_L23_001DBC90, 1);
            func_L01_0046E078((((struct { u8 pad[0x25C0]; s8 * v; } *)D_001A4BE0)->v), point, velocity, (s32 *)D_L23_001DBCA0, 1);
            func_L01_0046E078((((struct { u8 pad[0x25C0]; s8 * v; } *)D_001A4BE0)->v), point2, velocity, (s32 *)D_L23_001DBC90, 1);
            func_L01_0046E078((((struct { u8 pad[0x25C0]; s8 * v; } *)D_001A4BE0)->v), point2, velocity, (s32 *)D_L23_001DBCA0, 1);
        }
        break;
    }
    case 0x66:
        if (D_L23_001D673C != 0) {
            if (func_0038CF00(D_001A4BE0 + 0x80, D_001A4BE0 + 0x1B40) < 0.4f) {
                if ((((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) < 0.054000005f) {
                    func_L23_004E3428(0x68, 1);
                    break;
                }
                if (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) >= 0.054000005f)) {
                    func_L23_004E3428(0x67, 1);
                }
                break;
            }
        } else {
            if (func_0038CF38(D_001A4BE0 + 0x80, D_001A4BE0 + 0x1B40) < 0.3f) {
                if (((((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) < 0.054000005f) && (func_0038DBA0((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x1B4C]; f32 v; } *)D_001A4BE0)->v)) < 0.034906585f)) {
                    func_L23_004E3428(0x68, 1);
                    break;
                }
                if (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) >= 0.054000005f)) {
                    func_L23_004E3428(0x67, 1);
                }
                break;
            }
        }
        func_L01_005063E8();
        break;
    case 0x67:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L23_004E3428(0x66, 1);
        }
        break;
    case 0x68:
        if (((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) || ((((struct { u8 pad[0x1B50]; s32 v; } *)D_001A4BE0)->v) != 0)) {
            func_L23_004E3428(0, 1);
        }
        if (D_L23_001D673C != 0) {
            if (func_0038CF00(D_001A4BE0 + 0x80, D_001A4BE0 + 0x1B40) > 0.4f) {
                func_L23_004E3428(0x66, 1);
            }
        } else {
            if (func_0038CF38(D_001A4BE0 + 0x80, D_001A4BE0 + 0x1B40) > 0.3f) {
                func_L23_004E3428(0x66, 1);
            }
        }
        break;
    case 0x6A:
    {
        s32 t = (((struct { u8 pad[0x1B70]; s32 v; } *)D_001A4BE0)->v);
        if ((t < 3) && (((t * 6) + 8) < (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v)) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 6, &chain_press_age, 0) != 0)) {
            func_L23_004E3428(0x6B, 1);
        }
        if ((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) < ((((struct { u8 pad[0x354]; f32 v; } *)D_001A4BE0)->v) - 1.2f)) {
            func_L01_004EDE10();
            return;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x8F) {
            break;
        }
        func_L01_004EDE10();
        return;
    }
    case 0x7D:
        if ((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) < ((((struct { u8 pad[0x354]; f32 v; } *)D_001A4BE0)->v) - 1.2f)) {
            func_L01_004EDE10();
            return;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x7E) {
            break;
        }
        func_L01_004EDE10();
        return;
    case 0x7E:
        if ((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) < ((((struct { u8 pad[0x354]; f32 v; } *)D_001A4BE0)->v) - 1.2f)) {
            func_L01_004EDE10();
            return;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x54) {
            break;
        }
        func_L01_004EDE10();
        return;
    case 0x7F:
        if ((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) < ((((struct { u8 pad[0x354]; f32 v; } *)D_001A4BE0)->v) - 0.8f)) {
            func_L01_004EDE10();
            return;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x7E) {
            break;
        }
        func_L01_004EDE10();
        return;
    case 0x72:
        if ((f32)D_L23_002F72D0[(((struct { u8 pad[0xBDC]; s16 v; } *)D_001A4BE0)->v)].w[6] < (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) {
            func_L23_004E3428(0, 1);
        }
        break;
    case 0x30:
        if ((((((struct { u8 pad[0x1475]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x200]; s16 v; } *)D_001A4BE0)->v) == 0)) || ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 1.0f)) {
            s32 slot = (((struct { u8 pad[0x2794]; s32 v; } *)D_001A4BE0)->v);
            if (slot != -1) {
                u8 *ent = D_001A30B0 + slot * 0x80;
                if (((((struct { u8 pad[0xDC]; s32 v; } *)ent)->v) == (((struct { u8 pad[0x25C0]; s32 v; } *)D_001A4BE0)->v)) && ((((struct { u8 pad[0xD0]; u8 v; } *)ent)->v) != 0)) {
                    func_003A4F28(slot);
                }
            }
            (((struct { u8 pad[0x2794]; s32 v; } *)D_001A4BE0)->v) = -1;
            if (func_L23_004E3428(0, 0) != 0) {
                func_L01_0050FB40(func_L23_004C16D8(0), 0, 14.0f);
                (((struct { u8 pad[0x160]; vu0_q v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x150]; vu0_q v; } *)D_001A4BE0)->v);
            }
        }
        break;
    case 0x3:
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_L01_00512DF8(func_003A3BB8(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) || (D_001439F4[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 0x6F))
            && (func_L01_003EB2D8(0) == 0)) {
            func_L23_004E3428(1, 1);
            break;
        }
        if (((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1A4]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(0x40, 0))) {
            func_L23_004E3428(7, 1);
            break;
        }
        if (((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
            func_L23_004E3428(4, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) >= 8) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 0.3f)) {
            func_L23_004E3428(6, 1);
            break;
        }
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L23_004E3428(0, 1);
            break;
        }
        if ((((struct { u8 pad[0x5DC]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x27, 1);
            break;
        }
        if (!((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.2f) || ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) != 0)) {
            break;
        }
        if (func_L23_004C16D8(0) != 0x4A) {
            if ((((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) == 0.0f) {
                func_L23_004E3428(0, 0);
                break;
            }
        } else if (((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 10.0f) && (func_L23_004E3428(0, 0) != 0)) {
            func_L01_0050FB40(func_L23_004C16D8(0), 0, 14.0f);
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) {
            func_L23_004E3428(2, 1);
        }
        break;
    case 0x4:
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_L01_00512DF8(func_003A3BB8(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) || (D_001439F4[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 0x6F))
            && (func_L01_003EB2D8(0) == 0)) {
            func_L23_004E3428(1, 1);
            break;
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xA) && !((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
            func_L23_004E3428(0, 0);
            func_L01_0050FB40(func_L23_004C16D8(0), 0, -2.0f);
            break;
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            if ((((struct { u8 pad[0x36C]; s16 v; } *)D_001A4BE0)->v) == 0) {
                func_L23_004E3428(0x7B, 1);
                break;
            }
        } else if (func_L01_00506E30() != 0) {
            break;
        }
        if ((func_L01_004606E8(0x80, 0xC, 0, 0) != 0) && ((((struct { u8 pad[0x121A]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 9)) {
            func_L23_004E3428(0x15, 1);
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) >= 8) {
            if (((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) != 8) || ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xC)) {
                func_L23_004E3428(6, 1);
            }
        }
        break;
    case 0x8F:
        if ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) != 0xB) {
            func_L23_004E3428(0, 1);
            break;
        }
        if ((((struct { u8 pad[0xA9C]; s32 v; } *)D_001A4BE0)->v) != 0) {
            u8 *moby = (((struct { u8 pad[0xA90]; u8 * v; } *)D_001A4BE0)->v);
            if (moby != 0) {
                func_L01_00456230(moby, 1);
            }
            func_L23_004E3428(0x90, 1);
        }
        break;
    case 0x90:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x4C) {
            func_L23_004E3428(0, 1);
        }
        break;
    case 0x23:
        if ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) != 0xB) {
            func_L23_004E3428(0, 1);
        }
        break;
    case 0x24:
    {
        s32 go;
        func_L01_004E5030(10.0f, (((struct { u8 pad[0xA2C]; f32 v; } *)D_001A4BE0)->v), 0.5f, -1.0f);
        if (((((struct { u8 pad[0xA2C]; f32 v; } *)D_001A4BE0)->v) < 18.0f) && ((((struct { u8 pad[0xA2C]; f32 v; } *)D_001A4BE0)->v) < 25.0f)) {
            func_L01_0050FB40(0xA, 0, 13.0f);
        }
        go = 0;
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & (((struct { u8 pad[0x1210]; s32 v; } *)D_001A4BE0)->v))) {
            if ((((struct { u8 pad[0xA2C]; f32 v; } *)D_001A4BE0)->v) > 21.0f) {
                (((struct { u8 pad[0xA48]; s32 v; } *)D_001A4BE0)->v) = 1;
            }
            go = 1;
        }
        if (((((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v) == 1) && ((((struct { u8 pad[0xA20]; f32 v; } *)D_001A4BE0)->v) < 0.080000006f)) {
            go = 1;
        }
        if (go != 0) {
            (((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0xA20]; f32 v; } *)D_001A4BE0)->v);
            if ((((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) > 0.14000002f) {
                (((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) = 0.14000002f;
            }
            if ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 0.3f) {
                func_L23_004E3428(0, 0);
                func_L01_0050FB40(func_L23_004C16D8(0), 0, 25.0f);
                break;
            }
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0xA) {
                func_L23_004E3428(6, 0);
            } else {
                func_L23_004E3428(6, 0);
                func_L01_0050FB40(0xA, 0, 14.0f);
            }
            (((struct { u8 pad[0xA04]; f32 v; } *)D_001A4BE0)->v) = 0.016800001f;
            (((struct { u8 pad[0xA00]; f32 v; } *)D_001A4BE0)->v) = 0.011600001f;
            (((struct { u8 pad[0x280C]; s32 v; } *)D_001A4BE0)->v) = 0;
        }
        break;
    }
    case 0x25:
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & (((struct { u8 pad[0x1210]; s32 v; } *)D_001A4BE0)->v))) {
            (((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0xA20]; f32 v; } *)D_001A4BE0)->v);
            if ((((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) > 0.14000002f) {
                (((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) = 0.14000002f;
            }
            if ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 0.4f) {
                func_L23_004E3428(0, 1);
            } else {
                func_L23_004E3428(6, 1);
                (((struct { u8 pad[0x280C]; s32 v; } *)D_001A4BE0)->v) = 0;
            }
        }
        break;
    case 0x2B:
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & (((struct { u8 pad[0x1210]; s32 v; } *)D_001A4BE0)->v))) {
            s32 t = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v);
            if (t >= 9) {
                if (t < 0x21) {
                    (((struct { u8 pad[0xA48]; s32 v; } *)D_001A4BE0)->v) = 1;
                }
                func_L23_004E3428(0x2C, 1);
                (((struct { u8 pad[0xA04]; f32 v; } *)D_001A4BE0)->v) = 0.0028000001f;
                (((struct { u8 pad[0xA00]; f32 v; } *)D_001A4BE0)->v) = 0.0108f;
            }
        }
        break;
    /* Grinding (0x27-0x2A, 0x3E): hit obstacles, jump, attack, search for another rail, or drop
       off. */
    case 0x27:
    case 0x28:
    case 0x29:
    case 0x2A:
    case 0x3E:
    {
        u32 hero_state;
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x3E) {
            (((struct { u8 pad[0x62E]; s16 v; } *)D_001A4BE0)->v) = 0;
        }
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x2A) {
            (((struct { u8 pad[0x1219]; s8 v; } *)D_001A4BE0)->v) = 2;
        }
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0x3E) {
            s32 hit = 0;
            if ((((struct { u8 pad[0x2A7]; u8 v; } *)D_001A4BE0)->v) != 0) {
                f32 half = 0.5f;
                f32 up = 0.02f;
                if ((u32)((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) - 0x28) < 2) {
                    up = 0.45f;
                }
                qzero(point);
                point[1] = -(((struct { u8 pad[0x5F0]; f32 v; } *)D_001A4BE0)->v);
                point[2] = (((struct { u8 pad[0x5EC]; f32 v; } *)D_001A4BE0)->v);
                func_0038D308(basis, point);
                *(vu0_q *)point2 = 0;
                point2[0] = 0.25f;
                point2[2] = up + half;
                func_0038D000(point2, point2, basis);
                vec_add_ba(point2, point2, D_001A4BE0 + 0x80);
                hit = func_L01_003FB640(point2, 2, 0, half) != 0;
            }
            if ((hit != 0) || ((((struct { u8 pad[0x62E]; s16 v; } *)D_001A4BE0)->v) != 0)) {
                s32 clear = 1;
                if ((((struct { u8 pad[0x2A7]; u8 v; } *)D_001A4BE0)->v) != 0) {
                    qcopy_4EAE60(point, D_001A4BE0 + 0x570);
                    point[2] += 1.5f;
                    point2[0] = func_0038D098((((struct { u8 pad[0x5EC]; f32 v; } *)D_001A4BE0)->v)) * 5.0f;
                    point2[1] = func_0038D0B0((((struct { u8 pad[0x5EC]; f32 v; } *)D_001A4BE0)->v)) * 5.0f;
                    point2[2] = 0.0f;
                    vec_add_ab(point2, point2, point);
                    if (func_003D3CB0(point, point2, 2, 0, 0) != 0) {
                        clear = 0;
                    }
                }
                (((struct { u8 pad[0x62E]; s16 v; } *)D_001A4BE0)->v) = 0;
                if (clear == 0) {
                    func_0038CF68(D_001A4BE0 + 0x120, D_001A4BE0 + 0x10, 0.26000002f);
                    (((struct { u8 pad[0x128]; f32 v; } *)D_001A4BE0)->v) = 0.20000002f;
                    func_L23_004E3428(0x16, 1);
                    (((struct { u8 pad[0x1F4]; s16 v; } *)D_001A4BE0)->v) = 0x3A;
                    (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 0x3A;
                } else {
                    func_L23_004E3428(0x3E, 1);
                }
                break;
            }
        }
        hero_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
        if (hero_state == 0x27) {
            s32 a;
            s32 b;
            if (func_L01_004606E8(func_003A3BB8(0x40, 0), 6, 0, 0) != 0) {
                if ((((struct { u8 pad[0x628]; s32 v; } *)D_001A4BE0)->v) != 0) {
                    (((struct { u8 pad[0x630]; s32 v; } *)D_001A4BE0)->v) = 1;
                } else {
                    func_L23_004E3428(0x28, 1);
                }
                break;
            }
            a = (((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v);
            if ((a >= 5) || ((b = (((struct { u8 pad[0x668]; s32 v; } *)D_001A4BE0)->v)) >= 5)) {
                if ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 8.0f) {
                    (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 0x3A;
                }
                (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 0x3A;
                func_L23_004E3428(6, 1);
                (((struct { u8 pad[0x1F4]; s16 v; } *)D_001A4BE0)->v) = 7;
                (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 0x3A;
                break;
            }
            if ((a == 0) && (b == 0) && (func_L01_004606E8(0x80, 8, 0, 0) != 0)) {
                func_L23_004E3428(0x2A, 1);
                break;
            }
            if ((((struct { u8 pad[0x61C]; s32 v; } *)D_001A4BE0)->v) == -1) {
                s32 sequence = (((struct { u8 pad[0x5FC]; s32 v; } *)D_001A4BE0)->v) + 0x2C;
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != sequence) {
                    func_L01_0050FB40(sequence, 0, 10.0f);
                }
            } else {
                s32 sequence = (((struct { u8 pad[0x61C]; s32 v; } *)D_001A4BE0)->v) + 0x42;
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != sequence) {
                    func_L01_0050FB40(sequence, 0, 10.0f);
                }
            }
            if (((((struct { u8 pad[0x62C]; s16 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x630]; s32 v; } *)D_001A4BE0)->v) != 0)) {
                f32 h;
                f32 t;
                func_L23_004E3428(0x28, 1);
                (((struct { u8 pad[0x634]; s32 v; } *)D_001A4BE0)->v) = 1;
                h = func_L01_00447878((f32 *)(D_001A4BE0 + 0x80), (f32 *)(D_001A4BE0 + 0x5C0), 0, (((struct { u8 pad[0x174]; f32 v; } *)D_001A4BE0)->v), -(((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v));
                *(vu0_q *)point2 = 0;
                point2[2] = h;
                *(vu0_q *)point = 0;
                t = func_L01_00445EE0(point, point2, 0, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v));
                (((struct { u8 pad[0x4D8]; f32 v; } *)D_001A4BE0)->v) = t;
                (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x638]; f32 v; } *)D_001A4BE0)->v);
                (((struct { u8 pad[0x478]; f32 v; } *)D_001A4BE0)->v) = t;
                (((struct { u8 pad[0x4DC]; f32 v; } *)D_001A4BE0)->v) = t + 0.05f;
            }
            (((struct { u8 pad[0x628]; s32 v; } *)D_001A4BE0)->v) = 0;
            (((struct { u8 pad[0x62C]; s16 v; } *)D_001A4BE0)->v) = 0;
        } else if (hero_state == 0x2A) {
            s32 top;
            if ((func_L01_004606E8(func_003A3BB8(0x40, 0), 4, 0, 0) != 0) && ((f32)D_L23_002F72D0[(((struct { u8 pad[0xBDC]; s16 v; } *)D_001A4BE0)->v)].w[5] <= (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v))) {
                func_L23_004E3428(0x28, 1);
                break;
            }
            top = 0xE;
            if ((((struct { u8 pad[0xBDC]; s16 v; } *)D_001A4BE0)->v) == 0) {
                top = 0x17;
            }
            if (((((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x668]; s32 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(0x80, 8, 0, 0) != 0)) {
                if ((f32)top < (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) {
                    func_L23_004E3428(0x2A, 1);
                }
                break;
            }
            if ((f32)D_L23_002F72D0[(((struct { u8 pad[0xBDC]; s16 v; } *)D_001A4BE0)->v)].w[6] < (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) {
                func_L23_004E3428(0x27, 1);
                break;
            }
            if (((((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v) >= 5) || ((((struct { u8 pad[0x668]; s32 v; } *)D_001A4BE0)->v) >= 5)) {
                func_L23_004E3428(6, 1);
                (((struct { u8 pad[0x1F4]; s16 v; } *)D_001A4BE0)->v) = 7;
                (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 0x3A;
            }
        } else if ((u32)(hero_state - 0x28) < 2) {
            s32 push_frames;
            s32 state_ticks;
            if ((((((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v) >= 5) || ((((struct { u8 pad[0x634]; s32 v; } *)D_001A4BE0)->v) != 0)) && ((((struct { u8 pad[0x5DC]; s32 v; } *)D_001A4BE0)->v) != 0) && (((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0x578]; f32 v; } *)D_001A4BE0)->v)) < 0.35f)) {
                func_L23_004E3428(0x27, 1);
                break;
            }
            if ((((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v) >= 5) {
                func_L23_004E3428(6, 1);
                break;
            }
            if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x28) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 8) && ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && ((((struct { u8 pad[0x600]; s32 v; } *)D_001A4BE0)->v) == 0)) {
                func_L01_004EE850(0, 1.0f);
                if (func_0038DBA0(func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x5EC]; f32 v; } *)D_001A4BE0)->v)), 1.5707964f) < 1.2217305f) {
                    f32 search_angle;
                    f32 distance;
                    f32 lim;
                    f32 *rail_point;
                    f32 *probe_point;
                    search_angle = func_0038DAB8((((struct { u8 pad[0x5EC]; f32 v; } *)D_001A4BE0)->v), 1.5707964f);
                    if (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), search_angle) > 1.5707964f) {
                        search_angle = func_0038DAB8((((struct { u8 pad[0x5EC]; f32 v; } *)D_001A4BE0)->v), -1.5707964f);
                    }
                    lim = 4.5f;
                    rail_point = point2;
                    probe_point = point;
                    for (distance = 2.0f; distance <= lim; distance += 0.75f) {
                        *(vu0_q *)point = (((struct { u8 pad[0x80]; vu0_q v; } *)D_001A4BE0)->v);
                        spline_segment = (((struct { u8 pad[0x5D4]; s32 v; } *)D_001A4BE0)->v);
                        spline_offset = (((struct { u8 pad[0x5D8]; f32 v; } *)D_001A4BE0)->v);
                        if (func_L01_00476498((((struct { u8 pad[0x5D0]; void * v; } *)D_001A4BE0)->v), probe_point, &spline_segment, &spline_offset, (((struct { u8 pad[0x5F4]; s32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) * 0.0f) != 0) {
                            func_0038CE20(rail_point, D_001A4BE0 + 0x110, 40.0f);
                            vec_add_ba(point, D_001A4BE0 + 0x80, point2);
                        }
                        point[0] += func_0038D098(search_angle) * distance;
                        point[1] += func_0038D0B0(search_angle) * distance;
                        if (func_L01_004E8BC8((s8 *)probe_point, &rail_spline, (vu0_q *)rail_point, &rail_segment, &rail_offset, &rail_kind, (((struct { u8 pad[0x5D0]; void * v; } *)D_001A4BE0)->v), 0, 1) != 0) {
                            (((struct { u8 pad[0x604]; void * v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x5D0]; void * v; } *)D_001A4BE0)->v);
                            (((struct { u8 pad[0x608]; s32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x5D4]; s32 v; } *)D_001A4BE0)->v);
                            (((struct { u8 pad[0x60C]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x5D8]; f32 v; } *)D_001A4BE0)->v);
                            (((struct { u8 pad[0x610]; s32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x5F4]; s32 v; } *)D_001A4BE0)->v);
                            (((struct { u8 pad[0x5B0]; vu0_q v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x570]; vu0_q v; } *)D_001A4BE0)->v);
                            (((struct { u8 pad[0x5D0]; void * v; } *)D_001A4BE0)->v) = rail_spline;
                            (((struct { u8 pad[0x5F4]; s32 v; } *)D_001A4BE0)->v) = rail_kind;
                            func_L01_00476B98(rail_spline, D_001A4C60, D_001A4BE0 + 0x570, (s32 *)(D_001A4BE0 + 0x5D4), (f32 *)(D_001A4BE0 + 0x5D8), rail_kind, 999.0f, 2.0f, 0.0f);
                            (((struct { u8 pad[0x600]; s32 v; } *)D_001A4BE0)->v) = 1;
                            (((struct { u8 pad[0x618]; s32 v; } *)D_001A4BE0)->v) = 0;
                            func_L23_004E3428(0x29, 1);
                            break;
                        }
                    }
                }
            }
            if (((((struct { u8 pad[0x47C]; s16 v; } *)D_001A4BE0)->v) < (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v)) && (func_L01_005114B0((s8 *)(D_001A4BE0 + 0xF0)) < 0.001f)) {
                (((struct { u8 pad[0x46E]; s8 v; } *)D_001A4BE0)->v) = 1;
            }
            push_frames = (((struct { u8 pad[0x47C]; s16 v; } *)D_001A4BE0)->v);
            state_ticks = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v);
            if ((state_ticks >= push_frames + 1) && (state_ticks < push_frames + 7) && ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0)) {
                func_L01_00511748((f32 *)(D_001A4BE0 + 0x80), (f32 *)(D_001A4BE0 + 0xF0), &grind_apex_ticks, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v));
                func_L01_004E5030((((struct { u8 pad[0x498]; f32 v; } *)D_001A4BE0)->v), (f32)grind_apex_ticks, 0.5f, 0.36f);
                if ((((struct { u8 pad[0x600]; s32 v; } *)D_001A4BE0)->v) != 0) {
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 2.0f) {
                        (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 2.0f;
                    }
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.5f) {
                        (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.5f;
                    }
                }
            } else if (((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) == 0)) {
                (((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) = 0x19;
                if ((((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v) == 0) {
                    (((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) = (s32)func_L01_00510478(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x578]; f32 v; } *)D_001A4BE0)->v));
                }
                if ((((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) != 0) {
                    func_L01_004E5030((((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v), 0.5f, 0.36f);
                }
                if ((((struct { u8 pad[0x600]; s32 v; } *)D_001A4BE0)->v) != 0) {
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 2.0f) {
                        (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 2.0f;
                    }
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.5f) {
                        (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.5f;
                    }
                }
                if (((((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x668]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 0.5f)) {
                    f32 y = (((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v);
                    f32 floor = (((struct { u8 pad[0x578]; f32 v; } *)D_001A4BE0)->v);
                    if (y + (((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) < floor) {
                        (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = 1;
                        (((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) = floor - y;
                        (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.0f;
                    }
                }
                if (((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0x578]; f32 v; } *)D_001A4BE0)->v)) < -2.5f) {
                    func_L23_004E3428(6, 1);
                    (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 0x3A;
                    (((struct { u8 pad[0x1F4]; s16 v; } *)D_001A4BE0)->v) = 7;
                    (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 0x3A;
                    break;
                }
            }
            if ((((struct { u8 pad[0x69C]; s32 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x76, 1);
                break;
            }
            if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) {
                if (++(((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) >= 3) {
                    (((struct { u8 pad[0x25C4]; s32 v; } *)D_001A4BE0)->v) = 0x27;
                    func_L01_0050FB40((((struct { u8 pad[0x5FC]; s32 v; } *)D_001A4BE0)->v) + 0x2C, 0, 6.0f);
                    break;
                }
            }
            if (((((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_L23_004E3428(0, 0) != 0)) {
                func_L01_0050FB40(0xC, 4, 5.0f);
            }
        } else if (hero_state == 0x3E) {
            if ((((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) > 0.0f) {
                func_L01_00511748((f32 *)(D_001A4BE0 + 0x80), (f32 *)(D_001A4BE0 + 0xF0), &grind_leap_apex_ticks, 0.0092f);
                func_L01_004E5030(9.0f, (f32)grind_leap_apex_ticks, 0.5f, -1.0f);
            }
            if (((((struct { u8 pad[0x5E0]; s32 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x360]; s32 v; } *)D_001A4BE0)->v) != 0)) {
                if (func_L23_004E3428(0, 0) != 0) {
                    func_L01_0050FB40(0xC, 4, 5.0f);
                }
                break;
            }
            if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
                func_L23_004E3428(0x27, 1);
                break;
            }
            if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 9) {
                break;
            }
            if (((((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) < 0.0f) && (fabs_asm((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0x578]; f32 v; } *)D_001A4BE0)->v)) < 0.3f)) {
                func_L23_004E3428(0x27, 1);
            }
        }
        break;
    }
    case 0x76:
        if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x5A) {
            if (func_L01_004EE7F8(11.0f) != 0) {
                if (D_001D545C != 2) {
                    func_L01_004F4E70(0xA, 0);
                } else {
                    func_L01_004F4E70(0x16, 0);
                }
                func_L01_00337F38(D_001A4BE0 + 0x670, 4);
            }
            if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
                func_L01_0050FB40(0x53, 0, 25.0f);
            }
        }
        if ((((struct { u8 pad[0x6A0]; s32 v; } *)D_001A4BE0)->v) >= 5) {
            func_L23_004E3428(6, 1);
            (((struct { u8 pad[0x204]; s16 v; } *)D_001A4BE0)->v) = 0x19;
        }
        break;
    case 0x17:
        if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 12.0f) {
            func_L23_004E3428(0x18, 0);
        }
        break;
    case 0x18:
        if (((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x20)) {
            func_L01_0050FB40(0x21, 0, 4.0f);
        }
        func_L01_004EE850(0, 1.0f);
        if (func_L01_004E8318((s8 *)(D_001A4BE0 + 0x80), (s8 *)(D_001A4BE0 + 0x90), 0) == 0) {
            func_L23_004E3428(6, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 8;
            break;
        }
        if ((((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) && (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) > 2.3561945f)) || ((((struct { u8 pad[0x1A4]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
            func_L23_004E3428(6, 1);
            (((struct { u8 pad[0x25F0]; s8 v; } *)D_001A4BE0)->v) = 1;
            (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 8;
            break;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 0xE, 0, 0) != 0) {
            func_L23_004E3428(0x1B, 1);
            break;
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) {
            if (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), 1.5707964f)) < 0.7853982f) {
                qcopy_4EAE60(point, D_001A4BE0 + 0x80);
                point[0] += func_0038D098(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), 1.5707964f)) * 0.3f;
                point[1] += func_0038D0B0(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), 1.5707964f)) * 0.3f;
                if (func_L01_004E8318((s8 *)point, (s8 *)(D_001A4BE0 + 0x90), 0) != 0) {
                    func_L23_004E3428(0x19, 1);
                }
                break;
            }
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) {
            if (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), -1.5707964f)) < 0.7853982f) {
                qcopy_4EAE60(point, D_001A4BE0 + 0x80);
                point[0] += func_0038D098(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), -1.5707964f)) * 0.3f;
                point[1] += func_0038D0B0(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), -1.5707964f)) * 0.3f;
                if (func_L01_004E8318((s8 *)point, (s8 *)(D_001A4BE0 + 0x90), 0) != 0) {
                    func_L23_004E3428(0x1A, 1);
                }
            }
        }
        break;
    case 0x19:
    case 0x1A:
    {
        f32 side;
        qcopy_4EAE60(point, D_001A4BE0 + 0x80);
        side = 1.5707964f;
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x1A) {
            side = -1.5707964f;
        }
        point[0] += func_0038D098(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), side)) * 0.3f;
        point[1] += func_0038D0B0(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), side)) * 0.3f;
        func_L01_004EE850(0, 1.0f);
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.5f) || (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), side)) > 0.7853982f) || (func_L01_004E8318((s8 *)point, (s8 *)(D_001A4BE0 + 0x90), 0) == 0)) {
            if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
                func_L23_004E3428(0x18, 1);
                break;
            }
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) && (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) > 2.3561945f)) {
            func_L23_004E3428(6, 1);
            (((struct { u8 pad[0x25F0]; s8 v; } *)D_001A4BE0)->v) = 1;
            (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 0x21;
            break;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) {
            func_L23_004E3428(0x1B, 1);
        }
        break;
    }
    case 0x7B:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xFB) {
            func_L01_004EDE10();
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) {
            if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(6, 1);
            } else {
                func_L23_004E3428(0, 1);
            }
        }
        break;
    /* Falling (6) and state 0x2C: land, die, glide or catch a ledge, rail or cable. */
    case 0x6:
    case 0x2C:
        if (((((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v) == 0) && (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xF) || ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 1.75f))) {
            func_L01_0050FB40(0xB, 0, 13.0f);
            (((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v) = 1;
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x2C) {
                (((struct { u8 pad[0x280C]; s32 v; } *)D_001A4BE0)->v) = 7;
            } else {
                (((struct { u8 pad[0x280C]; s32 v; } *)D_001A4BE0)->v) = 0;
            }
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) {
            func_L01_004E1180();
            if ((((struct { u8 pad[0x118]; f32 v; } *)D_001A4BE0)->v) < -0.18f) {
                (((struct { u8 pad[0x118]; f32 v; } *)D_001A4BE0)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) < -0.18f) {
                (((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                func_L23_004E3428(0x39, 1);
            } else {
                s32 one = 1;
                s32 low = (((struct { u8 pad[0x35C]; s32 v; } *)D_001A4BE0)->v) == 0;
                if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x4B) {
                    if (func_L23_004E3428(0, 0) != 0) {
                        func_L01_0050FB40(0xC, 4, 5.0f);
                    }
                    if (low != 0) {
                        (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 0x12;
                    }
                    func_L01_00510CA0(0xA, 4, 0, 1, 0.022f, 0.004f);
                } else if ((((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v) == one) {
                    if (func_L23_004E3428(0, 0) != 0) {
                        func_L01_0050FB40(0xC, 9, -1.0f);
                    }
                    func_L01_00511508(D_001A4BE0 + 0x160, D_001A4BE0 + 0x160, 0.0f);
                    func_003C4BB0((f32 *)(D_001A4BE0 + 0x160), 0.14000002f);
                    (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 6;
                    if ((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 0x2C) {
                        (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 8;
                    }
                    if ((low != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x2B)) {
                        (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 0xF;
                    }
                    func_L01_00510CA0(0xA, 2, 0, 1, 0.019f, 0.002f);
                } else if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0)) {
                    func_L23_004E3428(2, 1);
                    func_L01_00510CA0(7, 2, 0, 1, 0.016f, 0.002f);
                } else if ((((struct { u8 pad[0x174]; f32 v; } *)D_001A4BE0)->v) > 0.060000002f) {
                    if (func_L23_004E3428(3, 0) != 0) {
                        func_L01_0050FB40(6, 0, 10.0f);
                        func_003C4BB0((f32 *)(D_001A4BE0 + 0x160), 0.15400001f);
                    }
                } else {
                    func_L23_004E3428(0, 1);
                    func_L01_00510CA0(5, 2, 0, 1, 0.016f, 0.002f);
                }
            }
        } else if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) > 0) {
            if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(0x40, 0)) && (D_00142CA0[2] != 0) && (func_L01_004E9238(3) != 4) && ((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 0.6f)) {
                func_L23_004E3428(8, 1);
                break;
            }
            if (((((struct { u8 pad[0x202]; s16 v; } *)D_001A4BE0)->v) >= 0x22) && (func_L01_00506298(((((struct { u8 pad[0x1EE]; s16 v; } *)D_001A4BE0)->v) != 0) ? 1 : 5, 0) != 0)) {
                break;
            }
            if ((((struct { u8 pad[0x528]; s32 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x17, 1);
                break;
            }
            if ((((struct { u8 pad[0x5DC]; s32 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x27, 1);
                break;
            }
            if ((((struct { u8 pad[0x69C]; s32 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x76, 1);
                break;
            }
        }
        break;
    case 0x79:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x65) {
            break;
        }
        func_L01_004EDE10();
        return;
    case 0xB0:
        if ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 3.0f) {
            func_L23_004E3428(8, 1);
        }
        break;
    case 0x8:
        if (((((struct { u8 pad[0x1D4]; s32 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 7)) {
            s32 prev = (((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v);
            s32 ok = 0;
            if ((prev == 7) || (prev == 9) || (prev == 0xE) || (prev == 0x11)) {
                ok = 1;
            }
            if (ok != 0) {
                func_L23_004E3428(0x11, 1);
            }
            break;
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x1A) && ((((struct { u8 pad[0x22C]; s16 v; } *)D_001A4BE0)->v) == 0) && !((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(0x40, 0)) && !((((struct { u8 pad[0x1C0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(0x40, 0))) {
            func_L23_004E3428(6, 1);
            break;
        }
        if ((((struct { u8 pad[0x528]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x17, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) && !((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 0.4f)) {
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 8) {
            (((struct { u8 pad[0x1EE]; s16 v; } *)D_001A4BE0)->v) = 0xA - (((struct { u8 pad[0x1B8]; u16 v; } *)D_001A4BE0)->v);
        }
        func_L01_004EE850(0, 1.0f);
        if (((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 0x10) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 3)) {
            if (func_L23_004E3428(3, 0) != 0) {
                func_L01_0050FB40(5, 0, -1.0f);
                (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 0x1C;
            }
            break;
        }
        if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0)) {
            func_L23_004E3428(4, 1);
            func_L01_00510CA0(5, 2, 0, 1, 0.016f, 0.002f);
            break;
        }
        if ((D_L23_001DBDCC < (((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v)) && (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) < 1.5707964f)) {
            if (((((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) != 0) || ((((struct { u8 pad[0x25EA]; u8 v; } *)D_001A4BE0)->v) != 0)) {
                func_L23_004E3428(2, 1);
                break;
            }
            func_L23_004E3428(2, 0);
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 2) {
                (((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v) = 1;
                func_L01_0050FB40(4, 2, 7.0f);
                (((struct { u8 pad[0x3EE]; s8 v; } *)D_001A4BE0)->v) = 1;
            }
            func_L01_00510CA0(5, 2, 1, 0, 0.016f, 0.002f);
        } else if (D_L23_001DBDCC < (((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v)) {
            if (((((struct { u8 pad[0x1474]; u8 v; } *)D_001A4BE0)->v) != 0) || ((((struct { u8 pad[0x25EA]; u8 v; } *)D_001A4BE0)->v) != 0)) {
                func_L23_004E3428(2, 1);
                break;
            }
            func_L23_004E3428(2, 0);
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 2) {
                (((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v) = 1;
                func_L01_0050FB40(4, D_L23_001DBDF4, 10.0f);
            }
            func_L01_00510CA0(5, 2, 1, 0, 0.016f, 0.002f);
        } else if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) {
            if (func_L23_004E3428(0, 0) != 0) {
                func_L01_0050FB40(func_L23_004C16D8(0), 0, -2.0f);
                func_L01_00510CA0(5, 2, 0, 1, 0.016f, 0.002f);
            }
        } else if (func_L23_004E3428(0, 0) != 0) {
            func_L01_0050FB40(7, 0x17, 7.0f);
            func_L01_00510CA0(5, 2, 0, 1, 0.016f, 0.002f);
        }
        break;
    /* The jumps (and the states that share their arc): attacks and air moves, then the animation
       is paced to the apex and to the landing. */
    case 0x7:
    case 0x9:
    case 0xA:
    case 0xB:
    case 0xC:
    case 0xD:
    case 0xE:
    case 0xF:
    case 0x10:
    case 0x11:
    case 0x12:
    case 0x1B:
    case 0x38:
    case 0x6B:
    case 0x73:
    case 0x86:
    {
        s32 near;
        s16 push_frames;
        s32 state_ticks;
        u32 state_on_press;
        u32 timing_state;
        s32 lim;
        s32 press_window;
        if ((((struct { u8 pad[0x4FE]; u8 v; } *)D_001A4BE0)->v) != 0) {
            s32 n = func_L01_004FF5D8();
            if ((n > 0) && (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < n) || ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0)) && ((((struct { u8 pad[0x360]; s32 v; } *)D_001A4BE0)->v) != 0)) {
                if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0xB) || (func_L01_004606E8(func_003A3BB8(0x40, 0), 6, 0, 0) != 0)) {
                    s32 go = 1;
                    if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x1B) || ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0)) {
                        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 6, 0, 0) == 0) {
                            go = 0;
                        }
                    }
                    if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xB) {
                        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) == 0) {
                            go = 0;
                        }
                    }
                    if ((go != 0) && (func_L01_004606E8(0x1F000, 4, 0, 0) != 0) && ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
                        func_L23_004E3428(0xB, 1);
                        break;
                    }
                }
            }
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x1B) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xC) && ((((struct { u8 pad[0x298]; f32 v; } *)D_001A4BE0)->v) > 1.3f)) {
            (((struct { u8 pad[0x25F0]; s8 v; } *)D_001A4BE0)->v) = 0;
            (((struct { u8 pad[0x25ED]; s8 v; } *)D_001A4BE0)->v) = 0;
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 2) && (func_L01_004606E8(func_003A3BB8(8, 0), 2, 0, 0) != 0) && ((state_on_press = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v)) != 0x10) && (state_on_press != 0xA) && (state_on_press != 0x12) && (state_on_press != 0x38) && (state_on_press != 0x11) && (state_on_press != 0xE) && (state_on_press != 0x6B)) {
            if ((func_L01_004E9238(3) == 2) && (D_00142CA0[2] != 0) && ((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x178]; f32 v; } *)D_001A4BE0)->v) > 0.018000001f)) {
                func_L23_004E3428(0xA, 1);
            } else if ((func_L01_004E9238(3) == 3) && ((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x178]; f32 v; } *)D_001A4BE0)->v) > 0.018000001f) && ((((struct { u8 pad[0x1E4]; s16 v; } *)D_001A4BE0)->v) == 0)) {
                func_L23_004E3428(0x10, 1);
            }
        }
        if ((((struct { u8 pad[0x5DC]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x27, 1);
            break;
        }
        if ((((struct { u8 pad[0x69C]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x76, 1);
            break;
        }
        if ((((struct { u8 pad[0x4EA]; s16 v; } *)D_001A4BE0)->v) < (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v)) {
            if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) == 0) {
                func_L23_004E3428(6, 1);
                break;
            }
        } else if (((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) == 0) && (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xA) || ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x10)) && ((((struct { u8 pad[0x298]; f32 v; } *)D_001A4BE0)->v) < 0.9f) && ((((struct { u8 pad[0x2A7]; u8 v; } *)D_001A4BE0)->v) != 0) && (func_0038CEA8(D_001A4BE0 + 0xF0) > 0.14000002f)) {
            f32 a = func_0038CEA8(D_001A4BE0 + 0x110);
            if ((a < func_0038CEA8(D_001A4BE0 + 0xF0) * 0.5f) && ((((struct { u8 pad[0x528]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 2.0f)) {
                func_L01_004F4ED0(0x19);
                func_L23_004E3428(0x7C, 1);
                break;
            }
        }
        near = 0;
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xE) && ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) < 35.0f)) {
            near = 1;
        }
        push_frames = (((struct { u8 pad[0x47C]; s16 v; } *)D_001A4BE0)->v);
        state_ticks = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v);
        if (!(push_frames < state_ticks)) {
            break;
        }
        if (state_ticks == push_frames + 1) {
            if ((((struct { u8 pad[0x46D]; u8 v; } *)D_001A4BE0)->v) != 0) {
                f32 left = (f32)((((struct { u8 pad[0x400]; s32 v; } *)D_001A4BE0)->v) - state_ticks);
                if (left > 0.0f) {
                    func_L01_004E5030((((struct { u8 pad[0x408]; f32 v; } *)D_001A4BE0)->v), left, (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                }
            } else if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0xE) {
                func_L01_00511748((f32 *)(D_001A4BE0 + 0x80), (f32 *)(D_001A4BE0 + 0xF0), &jump_apex_ticks, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v));
                func_L01_004E5030((((struct { u8 pad[0x498]; f32 v; } *)D_001A4BE0)->v), (f32)jump_apex_ticks, (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 1.5f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.5f;
                }
            }
            break;
        }
        if (((((struct { u8 pad[0x46D]; u8 v; } *)D_001A4BE0)->v) != 0) && (state_ticks >= (((struct { u8 pad[0x400]; s32 v; } *)D_001A4BE0)->v)) && (state_ticks < (((struct { u8 pad[0x404]; s32 v; } *)D_001A4BE0)->v))) {
            f32 left = (f32)((((struct { u8 pad[0x410]; s32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0x400]; s32 v; } *)D_001A4BE0)->v));
            if (left > 0.0f) {
                func_L01_004E5030((((struct { u8 pad[0x498]; f32 v; } *)D_001A4BE0)->v), left, (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), -1.0f);
            }
            break;
        }
        if ((((struct { u8 pad[0x358]; s32 v; } *)D_001A4BE0)->v) == 1) {
            func_L01_004F4E70(0xC, 0);
            func_L01_004E5EB8(3, 0x18, 1);
        }
        {
            u8 landed_count = (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v);
            if (landed_count != 0) {
                (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = landed_count + 1;
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) && (near == 0)) {
                func_L01_004E1180();
                (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = 1;
                (((struct { u8 pad[0x285F]; s8 v; } *)D_001A4BE0)->v) = 0;
                if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.2f) && ((((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) > 0.050000004f)) {
                    (((struct { u8 pad[0x1B4]; f32 v; } *)D_001A4BE0)->v) = 0.050000004f;
                }
                func_L01_00510CA0(5, 2, 0, 1, 0.016f, 0.002f);
                if (near == 0) {
                    s32 start_keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v) + 2;
                    if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) < (((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v) - 1.5f) {
                        func_L01_0050FB40(func_L01_004DFE80((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v)), start_keyframe, 6.0f);
                    }
                }
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.0f;
        } else if ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) {
            u32 jump_state;
            if ((s32)(((struct { u8 pad[0x41]; u8 v; } *)hero_moby)->v) < (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v)) {
                if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xE) && ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) < 37.0f)) {
                    func_003C4138((f32 *)(D_001A4BE0 + 0xC00), 1.0f, 0.21600002f);
                } else {
                    (((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) = (s32)func_L01_00510478(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                    func_L01_004E5030((((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), 0.28800002f);
                }
                if (near == 0) {
                    s32 start_keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v) + 2;
                    if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 1.8f) {
                        func_L01_0050FB40(func_L01_004DFE80((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v)), start_keyframe, (f32)((((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) + 3));
                    }
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.2f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.2f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 2.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 2.7f;
                }
            }
            jump_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
            if ((jump_state == 9) && (((((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) > 6.0f) && ((func_L01_004DFE80((((struct { u8 pad[0x42]; u8 v; } *)hero_moby)->v)) == 8) || (func_L01_004DFE80((((struct { u8 pad[0x42]; u8 v; } *)hero_moby)->v)) == jump_state)) && ((((struct { u8 pad[0x42]; u8 v; } *)hero_moby)->v) == (((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v)) && ((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) < D_L23_001DBDD4[1] * 0.020000001f * 0.1f) && ((((struct { u8 pad[0x174]; f32 v; } *)D_001A4BE0)->v) < 0.050000004f)) {
                f32 rate = 7.0f / (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v);
                s32 start_frame;
                if (rate > 8.0f) {
                    rate = 8.0f;
                }
                start_frame = (s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) + 4;
                func_L01_0050FB40(7, start_frame / 2, rate);
                (((struct { u8 pad[0x25C4]; s32 v; } *)D_001A4BE0)->v) = 7;
            }
            if ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) == (s32)(((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v)) {
                (((struct { u8 pad[0xC00]; s32 v; } *)D_001A4BE0)->v) = 0;
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xA) {
                if (func_L23_004E3428(3, 0) != 0) {
                    func_L01_0050FB40(5, 0, -2.0f);
                    func_0038CE20(D_001A4BE0 + 0x160, D_001A4BE0 + 0x160, 0.8f);
                }
                break;
            }
            if (((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) < 7)) {
                if ((((((struct { u8 pad[0x1434]; s16 v; } *)D_001A4BE0)->v) != 0) || (((((struct { u8 pad[0x16B0]; s32 v; } *)D_001A4BE0)->v) == 1) && (func_L01_004606E8(0x28, 2, 0, 0) != 0))) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.9f) && (func_L01_004FF610() != 2)) {
                    func_L23_004E3428(0xB, 1);
                } else if (!((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > D_L23_001DBDCC)) {
                    func_L23_004E3428(7, 1);
                } else if (!(func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) < 1.0471976f)) {
                    func_L23_004E3428(7, 1);
                } else if (D_L23_001DBDD4[1] * 0.020000001f * 0.85f < (((struct { u8 pad[0x174]; f32 v; } *)D_001A4BE0)->v)) {
                    func_L23_004E3428(9, 1);
                } else {
                    func_L23_004E3428(7, 1);
                }
                break;
            }
        }
        if (((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) >= 2) && ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0xA)) {
            func_L01_00506BB0();
        } else if (((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= (((struct { u8 pad[0x4FA]; s16 v; } *)D_001A4BE0)->v)) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > (((struct { u8 pad[0x4E0]; f32 v; } *)D_001A4BE0)->v))) {
            func_L23_004E3428(6, 1);
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x10) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x33) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 1.5f)) {
            func_L23_004E3428(6, 1);
            break;
        }
        {
            u32 end_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
            s32 ok = 0;
            if ((end_state == 7) || (end_state == 9) || (end_state == 0x11)) {
                ok = 1;
            }
            if (((((struct { u8 pad[0x1D4]; s32 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) == 0) && (ok != 0) && (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0x11) || ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x16)) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 6, &jump_press_age, 0) != 0) && (jump_press_age < (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v))) {
                func_L23_004E3428(0x11, 1);
                break;
            }
        }
        if ((((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xA) || ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x10)) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x16) && ((((struct { u8 pad[0x36A]; s16 v; } *)D_001A4BE0)->v) != 0)) {
            (((struct { u8 pad[0x4F6]; s16 v; } *)D_001A4BE0)->v) = 0x11;
        }
        timing_state = (((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v);
        lim = 0x11;
        if (timing_state == 0x10) {
            lim = 7;
        }
        if ((timing_state == 0xE) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 4.0f)) {
            if (((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 1.3f)) {
                func_003C4138((f32 *)(D_001A4BE0 + 0xC00), 1.3f, 0.120000005f);
            }
            lim = 0xE;
            (((struct { u8 pad[0x4F6]; s16 v; } *)D_001A4BE0)->v) = lim;
        }
        press_window = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) - 4;
        if (press_window <= 1) {
            press_window = 2;
        }
        if (press_window >= 0x1A) {
            press_window = 0x19;
        }
        if (!((((struct { u8 pad[0x468]; long v; } *)D_001A4BE0)->v) & 0xFF0000FF00000000L)) {
            if ((func_L01_004606E8(func_003A3BB8(0x40, 0), press_window, 0, 0) != 0) || ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xE) || ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xF) || ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xD)) {
                if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0xE) && ((((struct { u8 pad[0x25E9]; u8 v; } *)D_001A4BE0)->v) == 0) && (((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) || !((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 0.4f)) && ((((struct { u8 pad[0x4FF]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xD) && (((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) == 0) || (((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 0.7f) && (fabs_asm(func_L01_005114B0((s8 *)(D_001A4BE0 + 0xF0))) < 0.11600001f)))) {
                    func_L23_004E3428(0xE, 1);
                } else if ((D_00142CA0[2] != 0) && (func_L01_004E9238(3) != 4) && ((((struct { u8 pad[0x2884]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(0x40, 0)) && (lim < (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v)) && ((((struct { u8 pad[0x4F6]; s16 v; } *)D_001A4BE0)->v) < (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v))) {
                    f32 min_height = 0.6f;
                    if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 9) || ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 7)) {
                        min_height = 1.0f;
                    }
                    if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0xE) {
                        min_height = 1.5f;
                    }
                    if (min_height < (((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v)) {
                        func_L23_004E3428(8, 1);
                    }
                }
            }
        }
        if (((((struct { u8 pad[0x528]; s32 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0xB)) {
            func_L23_004E3428(0x17, 1);
        }
        break;
    }
    case 0xB1:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x22) {
            break;
        }
        if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
            func_L23_004E3428(0x39, 1);
        } else {
            func_L23_004E3428(0, 1);
        }
        break;
    case 0x16:
        if (((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 12.5f) && ((((struct { u8 pad[0x2877]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 1.0f)) {
            if ((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 0xB0) {
                if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                    func_L23_004E3428(0x79, 1);
                } else {
                    func_L23_004E3428(0xB0, 0);
                    func_L01_0050FB40(0x7A, 0, 9.0f);
                }
            } else {
                func_L23_004E3428(6, 1);
            }
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x17) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                if ((((struct { u8 pad[0x1477]; u8 v; } *)D_001A4BE0)->v) != 0) {
                    func_L23_004E3428(0x7E, 1);
                } else if ((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 0xB0) {
                    func_L23_004E3428(0x79, 1);
                } else {
                    func_L23_004E3428(0x39, 1);
                }
            } else if ((((struct { u8 pad[0x2877]; u8 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x87, 1);
            } else if ((((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v) == 0xB0) {
                func_L23_004E3428(0xB0, 1);
            } else {
                func_L23_004E3428(0, 0);
            }
        }
        break;
    case 0x91:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L01_0050FB40(0x75, 0, 2.0f);
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x2B) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0)) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                func_L23_004E3428(0x39, 1);
            } else if (func_L23_004E3428(0, 0) != 0) {
                func_L01_0050FB40(func_L23_004C16D8(0), 0, 11.0f);
            }
        }
        break;
    case 0x3F:
    {
        s16 t = (((struct { u8 pad[0x28A8]; s16 v; } *)D_001A4BE0)->v);
        if (t >= 0x24) {
            func_L01_0050FB40(0x12, 0, 8.0f);
            break;
        }
        if ((t == 0) && ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2)) {
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != func_L23_004C16D8(0)) {
                func_L01_0050FB40(func_L23_004C16D8(0), 0, 10.0f);
            } else if (func_003824E0(0.0f, 1.0f) < 0.15f) {
                func_L01_0050FB40(0x15, 0, 7.0f);
            }
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x4E, 1);
            break;
        }
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_L01_00512DF8(func_003A3BB8(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) || (D_001439F4[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 0x6F))
            && (func_L01_003EB2D8(0) == 0)) {
            func_L23_004E3428(1, 1);
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x41, 1);
            break;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) {
            func_L23_004E3428(0x45, 1);
            break;
        }
        if (func_L01_004606E8(0x80, 7, 0, 0) != 0) {
            func_L23_004E3428(0x4D, 1);
            break;
        }
        func_L01_004EE850(0, 1.0f);
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.2f) && ((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > 0.0f)) {
            func_L23_004E3428(0x40, 1);
            break;
        }
        if (((((struct { u8 pad[0x28A8]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0x12)) {
            func_L01_0050FB40(func_L23_004C16D8(0), 0, 10.0f);
        }
        break;
    }
    case 0x4D:
    {
        u8 *row;
        s32 press_window;
        if ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x4E, 1);
            break;
        }
        row = (u8 *)&D_L23_002F72D0[(((struct { u8 pad[0xBDC]; s16 v; } *)D_001A4BE0)->v)];
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) {
            s32 busy;
            if ((f32)(((struct { u8 pad[0x18]; s32 v; } *)row)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) {
                func_L23_004E3428(0x3F, 0);
            }
            busy = (((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v);
            if ((busy == 0) && ((f32)(((struct { u8 pad[0x10]; s32 v; } *)row)->v) <= (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v))) {
                s32 n = (s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0xC]; s32 v; } *)row)->v);
                if (n < 1) {
                    n = 1;
                }
                if (func_L01_004606E8(0x80, (n < 0xD) ? n : 0xC, 0, 0) != 0) {
                    func_L23_004E3428(0x4D, 1);
                }
            }
        }
        press_window = ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0xC]; s32 v; } *)row)->v)) * 2;
        if (((f32)(((struct { u8 pad[0x14]; s32 v; } *)row)->v) < (((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v)) && ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), press_window, 0, 0) != 0)) {
            func_L23_004E3428(0x45, 1);
        }
        break;
    }
    case 0x45:
    case 0x48:
    {
        s16 push_frames = (((struct { u8 pad[0x47C]; s16 v; } *)D_001A4BE0)->v);
        s32 state_ticks = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v);
        if (!(push_frames < state_ticks)) {
            break;
        }
        if (state_ticks == push_frames + 1) {
            func_L01_00511748((f32 *)(D_001A4BE0 + 0x80), (f32 *)(D_001A4BE0 + 0xF0), &apex_ticks_45, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v));
            func_L01_004E5030((((struct { u8 pad[0x498]; f32 v; } *)D_001A4BE0)->v), (f32)apex_ticks_45, (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), 0.36f);
            break;
        }
        if (((((struct { u8 pad[0x46D]; u8 v; } *)D_001A4BE0)->v) != 0) && (state_ticks >= (((struct { u8 pad[0x400]; s32 v; } *)D_001A4BE0)->v)) && (state_ticks < (((struct { u8 pad[0x404]; s32 v; } *)D_001A4BE0)->v))) {
            f32 left = (f32)((((struct { u8 pad[0x410]; s32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0x400]; s32 v; } *)D_001A4BE0)->v));
            if (left > 0.0f) {
                func_L01_004E5030((((struct { u8 pad[0x498]; f32 v; } *)D_001A4BE0)->v), left, (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), -1.0f);
            }
            break;
        }
        {
            u8 landed_count = (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v);
            if (landed_count != 0) {
                (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = landed_count + 1;
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0)) {
                s32 start_keyframe;
                (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = 1;
                start_keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v) + 3;
                if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) < (((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v)) {
                    func_L01_0050FB40((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v), start_keyframe, 5.0f);
                }
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.0f;
        } else if ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) {
            if ((s32)(((struct { u8 pad[0x41]; u8 v; } *)hero_moby)->v) < (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v)) {
                s32 start_keyframe;
                (((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) = (s32)func_L01_00510478(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                func_L01_004E5030((((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                start_keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v) + 1;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 1.8f) {
                    func_L01_0050FB40((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v), start_keyframe, (f32)((((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) + 2));
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.2f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.2f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 2.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 2.7f;
                }
            }
            if ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) == (s32)(((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v)) {
                (((struct { u8 pad[0xC00]; s32 v; } *)D_001A4BE0)->v) = 0;
            }
        }
        if (((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 3, 0, 0) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) < 3)) {
            func_L01_004EE850(0, 1.0f);
            func_L23_004E3428(0x45, 1);
            break;
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) >= 2) {
            (((struct { u8 pad[0x280C]; s32 v; } *)D_001A4BE0)->v) = 0;
            func_L01_004EE850(0, 1.0f);
            if (((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > D_L23_001DBDCC) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) < 1.5707964f)) {
                func_L23_004E3428(0x40, 1);
            } else if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) >= 0xB) {
                func_L23_004E3428(0x3F, 1);
            }
        }
        if (((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 2.0f) && ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x22)) {
            func_L23_004E3428(0x41, 1);
            break;
        }
        if (((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) < 0.2f) && (func_L01_004606E8(0x80, 4, 0, 0) != 0)) {
            func_L23_004E3428(0x4D, 1);
            break;
        }
        if ((((struct { u8 pad[0x528]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x46, 1);
            break;
        }
        if (((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) != 0x48) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 4, 0, 0) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 0.55f)) {
            func_L23_004E3428(0x4B, 1);
        }
        break;
    }
    case 0x4B:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x1A) && !((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(0x40, 0))) {
            func_L23_004E3428(0x41, 1);
            break;
        }
        if ((((struct { u8 pad[0x528]; s32 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x46, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) && !(((((struct { u8 pad[0x88]; f32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0x338]; f32 v; } *)D_001A4BE0)->v)) < 0.0f)) {
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 8) {
            (((struct { u8 pad[0x1EE]; s16 v; } *)D_001A4BE0)->v) = 0xA - (((struct { u8 pad[0x1B8]; u16 v; } *)D_001A4BE0)->v);
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.3f) {
            func_L23_004E3428(0x40, 1);
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) {
            func_L23_004E3428(0x3F, 1);
        }
        break;
    case 0x4F:
        if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 23.0f) {
            func_L23_004E3428(0x3F, 0);
            func_L01_0050FB40(0x21, 7, 4.0f);
        }
        break;
    case 0x41:
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) {
            if ((((struct { u8 pad[0x118]; f32 v; } *)D_001A4BE0)->v) < -0.18f) {
                (((struct { u8 pad[0x118]; f32 v; } *)D_001A4BE0)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) < -0.18f) {
                (((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                func_L23_004E3428(0x43, 1);
            } else if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) {
                if ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) {
                    func_L23_004E3428(0x40, 1);
                } else {
                    func_L23_004E3428(0x3F, 1);
                }
            } else {
                func_L23_004E3428(0x3F, 1);
            }
        } else if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) > 0) {
            if ((((struct { u8 pad[0x528]; s32 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x46, 1);
                break;
            }
            if ((func_L01_004606E8(func_003A3BB8(0x40, 0), 4, 0, 0) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 0.6f)) {
                func_L23_004E3428(0x4B, 1);
            }
        }
        break;
    case 0x44:
        if (((((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) < 0.0f) && ((((struct { u8 pad[0x360]; s32 v; } *)D_001A4BE0)->v) != 0)) {
            func_L23_004E3428(0x3F, 1);
        }
        break;
    case 0x4E:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xFB) {
            func_L01_004EDE10();
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) {
            if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x41, 1);
            } else {
                func_L23_004E3428(0x3F, 1);
            }
        }
        break;
    case 0x40:
    {
        f32 speed;
        u8 *body_moby;
        s32 sequence;
        if ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x4E, 1);
            break;
        }
        if (((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) < 0.033000004f) && ((((struct { u8 pad[0x43]; u8 v; } *)(body_moby = (((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != 0x19)) {
            u8 *moby_class = (((struct { u8 pad[0x24]; u8 * v; } *)body_moby)->v);
            s32 n = (((struct { u8 pad[0x10]; u8 v; } *)((((struct { u8 pad[0xAC]; u8 * v; } *)moby_class)->v)))->v);
            func_L01_0050FB40(0x19, ((((struct { u8 pad[0x41]; u8 v; } *)body_moby)->v) * n / (((struct { u8 pad[0x10]; u8 v; } *)((((struct { u8 pad[0xB0]; u8 * v; } *)moby_class)->v)))->v) + 1) % n, 7.0f);
        } else if (((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) > 0.039600007f) && ((((struct { u8 pad[0x43]; u8 v; } *)(body_moby = (((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != 0x1A)) {
            u8 *moby_class = (((struct { u8 pad[0x24]; u8 * v; } *)body_moby)->v);
            s32 n = (((struct { u8 pad[0x10]; u8 v; } *)((((struct { u8 pad[0xB0]; u8 * v; } *)moby_class)->v)))->v);
            func_L01_0050FB40(0x1A, ((((struct { u8 pad[0x41]; u8 v; } *)body_moby)->v) * n / (((struct { u8 pad[0x10]; u8 v; } *)((((struct { u8 pad[0xAC]; u8 * v; } *)moby_class)->v)))->v) + 7) % n, 7.0f);
        }
        speed = (((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v);
        if ((((struct { u8 pad[0x3EF]; u8 v; } *)D_001A4BE0)->v) != 0) {
            speed = 0.06600001f;
        }
        sequence = (((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v);
        if (sequence == 0x19) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = speed * 75.0f;
        } else if (sequence == 0x1A) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = speed * 16.666666f;
        }
        if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.57f) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.57f;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) {
            func_L23_004E3428(0x45, 1);
            break;
        }
        if (func_L01_004606E8(0x80, 7, 0, 0) != 0) {
            func_L23_004E3428(0x4D, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) >= 4) && (((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 0.8f) || ((((struct { u8 pad[0x340]; f32 v; } *)D_001A4BE0)->v) > 0.87266463f))) {
            func_L23_004E3428(0x41, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.17f)) {
            func_L23_004E3428(0x3F, 1);
        }
        break;
    }
    case 0x42:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x1B) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 1.0f)) {
            func_L23_004E3428(0x41, 1);
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x16) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                func_L23_004E3428(0x43, 1);
            } else {
                func_L23_004E3428(0x3F, 0);
            }
        }
        break;
    case 0x46:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L23_004E3428(0x47, 1);
        }
        break;
    case 0x47:
        func_L01_004EE850(0, 1.0f);
        qcopy_4EAE60(point, D_001A4BE0 + 0x80);
        if (func_L01_004E8318((s8 *)point, (s8 *)(D_001A4BE0 + 0x90), 0) == 0) {
            func_L23_004E3428(0x41, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 8;
            break;
        }
        if ((((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) && (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) > 2.3561945f)) || ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0))) {
            func_L23_004E3428(0x41, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 8;
            break;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) {
            func_L23_004E3428(0x48, 1);
            break;
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) {
            if (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), 1.5707964f)) < 0.7853982f) {
                qcopy_4EAE60(point2, D_001A4BE0 + 0x80);
                point2[0] += func_0038D098(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), 1.5707964f)) * 0.3f;
                point2[1] += func_0038D0B0(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), 1.5707964f)) * 0.3f;
                if (func_L01_004E8318((s8 *)point2, (s8 *)(D_001A4BE0 + 0x90), 0) != 0) {
                    func_L23_004E3428(0x49, 1);
                }
                break;
            }
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) {
            if (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), -1.5707964f)) < 0.7853982f) {
                qcopy_4EAE60(point2, D_001A4BE0 + 0x80);
                point2[0] += func_0038D098(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), -1.5707964f)) * 0.3f;
                point2[1] += func_0038D0B0(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), -1.5707964f)) * 0.3f;
                if (func_L01_004E8318((s8 *)point2, (s8 *)(D_001A4BE0 + 0x90), 0) != 0) {
                    func_L23_004E3428(0x4A, 1);
                }
            }
        }
        break;
    case 0x49:
    case 0x4A:
    {
        f32 side;
        qcopy_4EAE60(point, D_001A4BE0 + 0x80);
        side = 1.5707964f;
        if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x4A) {
            side = -1.5707964f;
        }
        point[0] += func_0038D098(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), side)) * 0.3f;
        point[1] += func_0038D0B0(func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), side)) * 0.3f;
        func_L01_004EE850(0, 1.0f);
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.5f) || (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), func_0038DAB8((((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v), side)) > 0.7853982f) || (func_L01_004E8318((s8 *)point, (s8 *)(D_001A4BE0 + 0x90), 0) == 0)) {
            if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
                func_L23_004E3428(0x47, 1);
                break;
            }
        }
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) && (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) > 2.3561945f)) {
            func_L23_004E3428(0x41, 1);
            (((struct { u8 pad[0x1D0]; s16 v; } *)D_001A4BE0)->v) = 0x21;
            break;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) {
            func_L23_004E3428(0x48, 1);
        }
        break;
    }
    /* 0x5A-0x62 are Clank's own states. */
    case 0x5A:
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) != 0) {
            return;
        }
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != 0) {
                func_L01_0050FB40(0, 0, 10.0f);
            } else if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x2B) {
                f32 roll = func_003824E0(0.0f, 1.0f);
                if (roll < 0.1f) {
                    func_L01_0050FB40(1, 0, 7.0f);
                } else if (roll < 0.5f) {
                    func_L01_0050FB40(2, 0, 7.0f);
                }
            }
        }
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_L01_00512DF8(func_003A3BB8(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) || (D_001439F4[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 0x6F))
            && (func_L01_003EB2D8(0) == 0)) {
            func_L23_004E3428(1, 1);
            break;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 0xC, 0, 0) != 0) {
            func_L23_004E3428(0x5F, 1);
            break;
        }
        if (func_L01_004606E8(0x80, 0xC, 0, 0) != 0) {
            func_L23_004E3428(0x61, 1);
            break;
        }
        if ((func_L01_004606E8(0x10, 7, 0, 0) != 0) && ((((struct { u8 pad[0x1A98]; s32 v; } *)D_001A4BE0)->v) == 0) && (func_L23_003099A8((((struct { u8 pad[0x25C0]; void * v; } *)D_001A4BE0)->v)) == 0)) {
            func_L23_004E3428(0x62, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 2.0f)) {
            func_L23_004E3428(0x5C, 1);
            break;
        }
        func_L01_004EE850(0, 1.0f);
        if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.22f) && ((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > 0.0f)) {
            func_L23_004E3428(0x5B, 1);
        }
        break;
    case 0x5F:
    {
        s32 push_frames;
        s32 state_ticks;
        if ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) {
            qcopy_4EAE60(point, D_001A4BE0 + 0x80);
            point[2] -= D_L23_001DBCCC * 1.5f;
            func_L01_00446780((((struct { u8 pad[0x25C0]; void * v; } *)D_001A4BE0)->v), point, 0x90000, 0, 1, 0, D_L23_001DBCCC * 3.7f, 100.0f, 1.0f);
            if (((((struct { u8 pad[0x202]; s16 v; } *)D_001A4BE0)->v) != 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 8, 0, 0) != 0)) {
                func_L23_004E3428(0x5F, 1);
                break;
            }
        }
        push_frames = (((struct { u8 pad[0x47C]; s16 v; } *)D_001A4BE0)->v);
        state_ticks = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v);
        if (!(push_frames < state_ticks)) {
            break;
        }
        if ((state_ticks >= push_frames + 1) && ((((struct { u8 pad[0x180]; f32 v; } *)D_001A4BE0)->v) > 0.060000002f)) {
            func_L01_00511748((f32 *)(D_001A4BE0 + 0x80), (f32 *)(D_001A4BE0 + 0xF0), &apex_ticks_5f, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v));
            func_L01_004E5030((((struct { u8 pad[0x498]; f32 v; } *)D_001A4BE0)->v), (f32)apex_ticks_5f, (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), 0.36f);
            break;
        }
        {
            u8 landed_count = (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v);
            if (landed_count != 0) {
                (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = landed_count + 1;
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0)) {
                s32 start_keyframe;
                (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = 1;
                start_keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v) + 3;
                (((struct { u8 pad[0x20]; f32 v; } *)D_L23_001E1A40)->v) = 0.15f;
                (((struct { u8 pad[0x28]; s32 v; } *)D_L23_001E1A40)->v) = 0x19;
                (((struct { u8 pad[0x2C]; s32 v; } *)D_L23_001E1A40)->v) = 0;
                if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) < (((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v)) {
                    func_L01_0050FB40((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v), start_keyframe, 4.0f);
                }
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.0f;
        } else if ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) {
            if ((s32)(((struct { u8 pad[0x41]; u8 v; } *)hero_moby)->v) < (s32)(((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v)) {
                s32 start_keyframe;
                (((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) = (s32)func_L01_00510478(90.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                func_L01_004E5030((((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                start_keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v) + 1;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 1.8f) {
                    func_L01_0050FB40((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v), start_keyframe, (f32)((((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) + 2));
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.2f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.2f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 2.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 2.7f;
                }
            }
            if ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) == (s32)(((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v)) {
                (((struct { u8 pad[0xC00]; s32 v; } *)D_001A4BE0)->v) = 0;
            }
        }
        if (((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 3, 0, 0) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) < 0xC)) {
            func_L01_004EE850(0, 1.0f);
            func_L23_004E3428(0x5F, 1);
            break;
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) >= 9) {
            (((struct { u8 pad[0x280C]; s32 v; } *)D_001A4BE0)->v) = 0;
            func_L01_004EE850(0, 1.0f);
            if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
                func_L23_004E3428(0x5A, 1);
                break;
            }
            if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) >= 0xD) {
                func_L23_004E3428(0x5A, 1);
                break;
            }
            if (((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > D_L23_001DBDCC) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) < 1.5707964f)) {
                func_L23_004E3428(0x5B, 1);
            }
        }
        break;
    }
    case 0x5C:
        if ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) {
            qcopy_4EAE60(point, D_001A4BE0 + 0x80);
            point[2] -= D_L23_001DBCCC;
            func_L01_00446780((((struct { u8 pad[0x25C0]; void * v; } *)D_001A4BE0)->v), point, 0x30000, 0, 1, 0, D_L23_001DBCCC * 3.5f, 2.0f, 1.0f);
        }
        if (((((struct { u8 pad[0x202]; s16 v; } *)D_001A4BE0)->v) != 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 8, 0, 0) != 0)) {
            func_L23_004E3428(0x5F, 1);
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) {
            break;
        }
        if ((((struct { u8 pad[0x118]; f32 v; } *)D_001A4BE0)->v) < -0.18f) {
            (((struct { u8 pad[0x118]; f32 v; } *)D_001A4BE0)->v) = -0.18f;
        }
        if ((((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) < -0.18f) {
            (((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) = -0.18f;
        }
        (((struct { u8 pad[0x20]; f32 v; } *)D_L23_001E1A40)->v) = 0.15f;
        (((struct { u8 pad[0x28]; s32 v; } *)D_L23_001E1A40)->v) = 0x19;
        (((struct { u8 pad[0x2C]; s32 v; } *)D_L23_001E1A40)->v) = 0;
        if ((((struct { u8 pad[0x1A84]; s32 v; } *)D_001A4BE0)->v) <= 0) {
            func_L23_004E3428(0x63, 1);
            break;
        }
        if ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) {
            if ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) {
                func_L23_004E3428(0x5B, 1);
            } else {
                func_L23_004E3428(0x5A, 1);
            }
        } else {
            func_L23_004E3428(0x5A, 1);
        }
        break;
    case 0x61:
    {
        f32 top = 15.0f;
        if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) == 0xB) {
            top = 25.5f;
        }
        if (((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > top) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x12) && (func_L01_004606E8(0x80, 0xE, 0, 0) != 0)) {
            func_L23_004E3428(0x61, 1);
        }
        if ((((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 28.5f) && ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0)) || ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2)) {
            func_L23_004E3428(0x5A, 0);
            break;
        }
        if (((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 19.0f) && ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.75f)) {
            func_L23_004E3428(0x5B, 0);
            func_L01_0050FB40(3, 0x12, 9.0f);
        }
        break;
    }
    case 0x62:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L23_004E3428(0x5A, 1);
            break;
        }
        if ((((struct { u8 pad[0xC0C]; s32 v; } *)D_001A4BE0)->v) != 0) {
            break;
        }
        if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 32.0f) {
            func_L23_004E3428(0x5A, 1);
        }
        break;
    case 0x5B:
        (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) * 12.5f * D_L23_001DBCCC;
        if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.3f) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.3f;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 0xC, 0, 0) != 0) {
            func_L23_004E3428(0x5F, 1);
            break;
        }
        if (func_L01_004606E8(0x80, 7, 0, 0) != 0) {
            func_L23_004E3428(0x61, 1);
            break;
        }
        if ((func_L01_004606E8(0x10, 7, 0, 0) != 0) && ((((struct { u8 pad[0x1A98]; s32 v; } *)D_001A4BE0)->v) == 0)) {
            func_L23_004E3428(0x62, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) >= 4) && (D_L23_001DBCCC * 1.5f < (((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v)) && ((D_L23_001DBCCC * 1.5f < (((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v)) || ((((struct { u8 pad[0x340]; f32 v; } *)D_001A4BE0)->v) > 0.87266463f))) {
            func_L23_004E3428(0x5C, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.17f) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x12)) {
            func_L23_004E3428(0x5A, 1);
        }
        break;
    case 0x5D:
    case 0x5E:
    {
        s32 t;
        if (((((struct { u8 pad[0x202]; s16 v; } *)D_001A4BE0)->v) != 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 8, 0, 0) != 0)) {
            func_L23_004E3428(0x5F, 1);
            break;
        }
        t = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v);
        if (t >= 0x97) {
            func_L23_004E3428(0x5A, 1);
            break;
        }
        if (((((struct { u8 pad[0x360]; s32 v; } *)D_001A4BE0)->v) != 0) && (t >= 0x16)) {
            if ((((struct { u8 pad[0x1A84]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                func_L23_004E3428(0x63, 1);
            } else {
                func_L23_004E3428(0x5A, 0);
            }
            break;
        }
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x1A) || ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2)) {
            if ((((struct { u8 pad[0x1A84]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                func_L23_004E3428(0x63, 1);
            } else {
                func_L01_0050FB40(0xE, 0, 9.0f);
            }
        }
        break;
    }
    case 0x51:
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != 1) {
                func_L01_0050FB40(1, 0, 10.0f);
            } else if (func_003824E0(0.0f, 1.0f) < 0.5f) {
                func_L01_0050FB40(2, 0, 7.0f);
            }
        }
        if (((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_L01_00512DF8(func_003A3BB8(4, 0)))
            && (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) != 0) || (D_001439F4[0] != 2) || ((((struct { u8 pad[0x1228]; s32 v; } *)D_001A4BE0)->v) == 0x6F))
            && (func_L01_003EB2D8(0) == 0)) {
            func_L23_004E3428(1, 1);
            break;
        }
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x53, 1);
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) != 0) {
            break;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) {
            func_L23_004E3428(0x54, 1);
            break;
        }
        if ((((struct { u8 pad[0x1A4]; s32 v; } *)D_001D52FC)->v) & 0x20) {
            func_L23_004E3428(0x59, 1);
            break;
        }
        if (func_L01_004606E8(0x80, 6, 0, 0) != 0) {
            if ((((struct { u8 pad[0x288C]; s16 v; } *)D_001A4BE0)->v) == 0) {
                (((struct { u8 pad[0x2888]; s16 v; } *)D_001A4BE0)->v) = 1;
                (((struct { u8 pad[0x288C]; s16 v; } *)D_001A4BE0)->v) = 0x12;
                (((struct { u8 pad[0x288A]; s16 v; } *)D_001A4BE0)->v) = 1;
            }
            func_L01_004EC600(0);
            break;
        }
        func_L01_004EE850(0, 1.0f);
        if (!((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.22f)) {
            break;
        }
        if ((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > 0.0f) {
            func_L23_004E3428(0x52, 1);
        }
        break;
    case 0x57:
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0xFB) {
            func_L01_004EDE10();
        }
        if ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) {
            if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) {
                func_L23_004E3428(0x53, 1);
            } else {
                func_L23_004E3428(0x51, 1);
            }
        }
        break;
    case 0x59:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x26) && !((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & 0x20)) {
            func_L23_004E3428(0x51, 0);
            func_L01_0050FB40(1, 0, 17.0f);
            break;
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) {
            func_L23_004E3428(0x54, 1);
        }
        break;
    case 0x58:
        (((struct { u8 pad[0x25ED]; u8 v; } *)D_001A4BE0)->v) = 1;
        break;
    case 0x54:
    {
        s16 push_frames = (((struct { u8 pad[0x47C]; s16 v; } *)D_001A4BE0)->v);
        s32 state_ticks = (((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v);
        if (!(push_frames < state_ticks)) {
            break;
        }
        if (state_ticks == push_frames + 1) {
            func_L01_00511748((f32 *)(D_001A4BE0 + 0x80), (f32 *)(D_001A4BE0 + 0xF0), &apex_ticks_54, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v));
            func_L01_004E5030((((struct { u8 pad[0x498]; f32 v; } *)D_001A4BE0)->v), (f32)apex_ticks_54, (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), 0.36f);
            break;
        }
        if (((((struct { u8 pad[0x46D]; u8 v; } *)D_001A4BE0)->v) != 0) && (state_ticks >= (((struct { u8 pad[0x400]; s32 v; } *)D_001A4BE0)->v)) && (state_ticks < (((struct { u8 pad[0x404]; s32 v; } *)D_001A4BE0)->v))) {
            f32 left = (f32)((((struct { u8 pad[0x410]; s32 v; } *)D_001A4BE0)->v) - (((struct { u8 pad[0x400]; s32 v; } *)D_001A4BE0)->v));
            if (left > 0.0f) {
                func_L01_004E5030((((struct { u8 pad[0x498]; f32 v; } *)D_001A4BE0)->v), left, (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), -1.0f);
            }
            break;
        }
        {
            u8 landed_count = (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v);
            if (landed_count != 0) {
                (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = landed_count + 1;
            } else if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0)) {
                s32 start_keyframe;
                (((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) = 1;
                start_keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v) + 3;
                if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) < (((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v)) {
                    func_L01_0050FB40((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v), start_keyframe, 5.0f);
                }
            }
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.0f;
        } else if ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) {
            if ((s32)(((struct { u8 pad[0x41]; u8 v; } *)hero_moby)->v) < (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v)) {
                s32 start_keyframe;
                (((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) = (s32)func_L01_00510478(60.0f, (((struct { u8 pad[0x4F0]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                func_L01_004E5030((((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v), (f32)(((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x4E4]; f32 v; } *)D_001A4BE0)->v), -1.0f);
                start_keyframe = (s32)(((struct { u8 pad[0x4A0]; f32 v; } *)D_001A4BE0)->v) + 1;
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 1.8f) {
                    func_L01_0050FB40((((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v), start_keyframe, (f32)((((struct { u8 pad[0x47E]; s16 v; } *)D_001A4BE0)->v) + 2));
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 0.2f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.2f;
                }
                if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) > 2.7f) {
                    (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 2.7f;
                }
            }
            if ((s32)(((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) == (s32)(((struct { u8 pad[0x49C]; f32 v; } *)D_001A4BE0)->v)) {
                (((struct { u8 pad[0xC00]; s32 v; } *)D_001A4BE0)->v) = 0;
            }
        }
        if (((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) && (func_L01_004606E8(func_003A3BB8(0x40, 0), 3, 0, 0) != 0) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) < 3)) {
            func_L01_004EE850(0, 1.0f);
            func_L23_004E3428(0x54, 1);
            break;
        }
        if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) >= 2) {
            (((struct { u8 pad[0x280C]; s32 v; } *)D_001A4BE0)->v) = 0;
            func_L01_004EE850(0, 1.0f);
            if (((((struct { u8 pad[0x1B0]; f32 v; } *)D_001A4BE0)->v) > D_L23_001DBDCC) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && ((((struct { u8 pad[0x147C]; u8 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0) && (func_0038DBA0((((struct { u8 pad[0x1A0]; f32 v; } *)D_001A4BE0)->v), (((struct { u8 pad[0x98]; f32 v; } *)D_001A4BE0)->v)) < 1.5707964f)) {
                func_L23_004E3428(0x52, 1);
            } else if ((((struct { u8 pad[0x46C]; u8 v; } *)D_001A4BE0)->v) >= 0xB) {
                func_L23_004E3428(0x51, 1);
            }
        }
        if (((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 2.0f) && ((((struct { u8 pad[0x46E]; u8 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x22)) {
            func_L23_004E3428(0x53, 1);
        }
        break;
    }
    case 0x53:
        if ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) {
            if ((((struct { u8 pad[0x118]; f32 v; } *)D_001A4BE0)->v) < -0.18f) {
                (((struct { u8 pad[0x118]; f32 v; } *)D_001A4BE0)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) < -0.18f) {
                (((struct { u8 pad[0xF8]; f32 v; } *)D_001A4BE0)->v) = -0.18f;
            }
            if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                func_L23_004E3428(0x56, 1);
            } else if (((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) > 0.5f) && ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) < 0x21) && ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) == 0)) {
                func_L23_004E3428(0x52, 1);
            } else {
                func_L23_004E3428(0x51, 0);
                func_L01_0050FB40(0x16, 0, -1.0f);
                (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 0.35f;
                (((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) = 0x11;
            }
        }
        break;
    case 0x52:
        (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = (((struct { u8 pad[0x170]; f32 v; } *)D_001A4BE0)->v) * D_L23_001DBD10;
        if ((((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) < 1.0f) {
            (((struct { u8 pad[0xC00]; f32 v; } *)D_001A4BE0)->v) = 1.0f;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) >= 4) && (((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 0.8f) || ((((struct { u8 pad[0x340]; f32 v; } *)D_001A4BE0)->v) > 0.87266463f))) {
            func_L23_004E3428(0x53, 1);
            break;
        }
        if ((((struct { u8 pad[0x1E0]; s16 v; } *)D_001A4BE0)->v) != 0) {
            func_L23_004E3428(0x51, 1);
        }
        if (func_L01_004606E8(func_003A3BB8(0x40, 0), 7, 0, 0) != 0) {
            func_L23_004E3428(0x54, 1);
            break;
        }
        if (func_L01_004606E8(0x80, 6, 0, 0) != 0) {
            if ((((struct { u8 pad[0x288C]; s16 v; } *)D_001A4BE0)->v) == 0) {
                (((struct { u8 pad[0x2888]; s16 v; } *)D_001A4BE0)->v) = 1;
                (((struct { u8 pad[0x288C]; s16 v; } *)D_001A4BE0)->v) = 0x12;
                (((struct { u8 pad[0x288A]; s16 v; } *)D_001A4BE0)->v) = 1;
            }
            func_L01_004EC600(0);
            break;
        }
        if ((((struct { u8 pad[0x1A4]; s32 v; } *)D_001D52FC)->v) & 0x20) {
            func_L23_004E3428(0x59, 1);
            break;
        }
        if (((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) == 0) && ((((struct { u8 pad[0x2838]; f32 v; } *)D_001A4BE0)->v) < 0.17f)) {
            func_L23_004E3428(0x51, 1);
        }
        break;
    case 0x55:
        if (((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x1B) && ((((struct { u8 pad[0x36E]; s16 v; } *)D_001A4BE0)->v) != 0) && ((((struct { u8 pad[0x33C]; f32 v; } *)D_001A4BE0)->v) > 1.0f)) {
            func_L23_004E3428(0x53, 1);
            break;
        }
        if ((((struct { u8 pad[0xC08]; s32 v; } *)D_001A4BE0)->v) & 2) {
            func_L23_004E3428(0x51, 1);
            break;
        }
        if ((((struct { u8 pad[0x1B8]; s32 v; } *)D_001A4BE0)->v) >= 0x26) {
            if ((((struct { u8 pad[0x2850]; s32 v; } *)D_001A4BE0)->v) <= 0) {
                func_L23_004E3428(0x56, 1);
            } else {
                func_L23_004E3428(0x51, 0);
            }
        }
        break;
    case 0x1D:
        if (((((struct { u8 pad[0x25E4]; u8 v; } *)D_001A4BE0)->v) == 0) && (((((struct { u8 pad[0x25EB]; u8 v; } *)D_001A4BE0)->v) == 0) || ((((struct { u8 pad[0x25E5]; u8 v; } *)D_001A4BE0)->v) != 0))) {
            if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0)) {
                func_L01_0050FB40(0xD, 0, 7.0f);
            } else {
                func_L01_0050FB40(func_L23_004C16D8(1), 0, 7.0f);
            }
        }
        if (!((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(4, 0))) {
            if ((((struct { u8 pad[0x25C4]; u32 v; } *)D_001A4BE0)->v) == 0x1D) {
                s32 sequence;
                func_L23_004E3428(0, 0);
                sequence = func_L23_004C16D8(1);
                if ((((struct { u8 pad[0x43]; u8 v; } *)((((struct { u8 pad[0x25C0]; u8 * v; } *)D_001A4BE0)->v)))->v) != sequence) {
                    func_L01_0050FB40(sequence, 0, 7.0f);
                }
            }
            D_L23_001D60F8 = 0;
        }
        break;
    case 0x22:
        if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) > 19.0f) {
            if (func_L01_004606E8(func_003A3BB8(0x40, 0), 9, 0, 0) != 0) {
                if ((((struct { u8 pad[0x1A0]; s32 v; } *)D_001D52FC)->v) & func_003A3BB8(8, 0)) {
                    func_L01_00506E30();
                    break;
                }
                func_L23_004E3428(7, 1);
                break;
            }
        }
        if ((((struct { u8 pad[0xC18]; f32 v; } *)D_001A4BE0)->v) >= 21.0f) {
            func_L23_004E3428(0, 0);
        }
        break;
/*NEXT*/
    default:
        break;
    }
/* Tell the other systems what changed during this tick. */
end:
    if (start_state_type != (((struct { u8 pad[0x25CC]; s32 v; } *)D_001A4BE0)->v)) {
        func_L01_004E1560();
    }
    {
        s32 prev = (((struct { u8 pad[0x25D0]; s32 v; } *)D_001A4BE0)->v);
        if (((prev == 0x3C) && ((((struct { u8 pad[0x25C4]; s32 v; } *)D_001A4BE0)->v) != 0x3D)) || ((prev == 0x3D) && ((((struct { u8 pad[0x1A04]; s32 v; } *)D_001A4BE0)->v) != 0))) {
            func_L01_00506820();
        }
    }
    if (start_substate != (((struct { u8 pad[0x25C8]; s32 v; } *)D_001A4BE0)->v)) {
        (((struct { u8 pad[0x1C0]; s32 v; } *)D_001A4BE0)->v) = 0;
    }
    if (start_sequence != (((struct { u8 pad[0x43]; u8 v; } *)hero_moby)->v)) {
        (((struct { u8 pad[0x1C4]; s32 v; } *)D_001A4BE0)->v) = 0;
    }
}
/* localdecomp:end func_L23_004EAE60 */
