#include "common.h"
#include "cpu.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
extern int func_00121760();
/* --- end of declarations from other files --- */

/* declarations of 133BB8.c's earlier functions (tools/port_from_us.py) */
extern s32 func_00124920(void);
extern void func_00124970_00133BB8(void);
typedef struct {
    u8 pad0[0x12C];
    int f12C;
    u8 pad130[0x13C - 0x130];
    int f13C;
    u8 pad140[0x1C0 - 0x140];
    int f1C0;
    int f1C4;
    u8 pad1C8[0x878 - 0x1C8];
    int f878;
} S_133C58;
void func_00134D68(void *s);
void func_00134D60(void *s);
int func_00132970(void *s, int n);
int func_00132888_00133C58(void *s, int n);
void func_00134C00_00133C58(void *s, int n);
int func_00132428(void *s);
void func_0013A150(void *s, char *fmt, int x);
extern s32 func_0013A0F8();
extern char D_00151DF8[];
extern char D_00151E20[];
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    s32 fC;
    s32 f10;
    u8 pad14[0x68 - 0x14];
} Fb_133DF8;
typedef struct {
    u8 pad0[0x10C];
    u32 f10C;
    u32 f110;
    u32 f114;
    s32 f118[3];
    s32 f124;
    u8 pad128[0x134 - 0x128];
    s32 f134;
    s32 f138;
    s32 f13C;
    s32 f140;
    u8 pad144[0x14C - 0x144];
    s32 f14C;
    s32 f150;
    s32 f154;
    u8 pad158[0x184 - 0x158];
    s32 f184;
    s32 f188;
    s32 f18C;
    u8 pad190[0x198 - 0x190];
    s32 f198;
    u8 pad19C[0x1F8 - 0x19C];
    Fb_133DF8 fb[9];
    u8 pad5A0[0x858 - 0x5A0];
    s32 f858;
    u8 pad85C[0x87C - 0x85C];
    s32 f87C;
} S_133DF8;
typedef struct {
    s32 w;
    s32 h;
    u8 pad8[0x40 - 8];
    S_133DF8 *q;
} H_133DF8;
extern void func_00136000();
extern u32 func_00136010();
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    s32 f164;
    s32 f168;
    s32 f16C;
    s32 f170;
    u8 pad174[0x1BC - 0x174];
    s32 f1BC;
    u8 pad1C0[0x85C - 0x1C0];
    s32 f85C;
    s32 f860;
    s32 f864;
} S_134460;
extern u32 func_00132888();
extern void func_00134C00();
extern void func_001349F8();
typedef struct {
    u8 pad0[0x134];
    u32 f134;
    u32 f138;
    u8 pad13C[0x144 - 0x13C];
    int f144;
    int f148;
    int f14C;
    int f150;
    u8 pad154[0x858 - 0x154];
    int f858;
} S_1345A8;
extern char D_00151E60[];
extern char D_00151E88[];
int func_00132888_001345A8(void *s, int n);
extern s32 func_0013A0F8();
typedef struct {
    u8 pad0[0x828];
    s32 x828;           
    u32 x82C;           
    u8 pad830[0x850 - 0x830];
    u32 x850;           
    u32 x854;           
} S_1346E8;
extern u32 func_00132888();
extern void func_00134BC8(S_1346E8 *);
extern s32 func_0013A0F8();
extern char D_00151EA8[];
extern char D_00151ED0[];
typedef struct { u8 pad[0x878]; s32 x878; } S_1349F8;
typedef struct { void (*f[11])(S_1349F8 *); } T_1349F8;
extern void func_00134D68_001349F8(S_1349F8 *);
extern void func_00134D60_001349F8(S_1349F8 *);
extern void func_00134C00_001349F8(S_1349F8 *, s32);
extern s32 func_00132970_001349F8(S_1349F8 *, s32);
extern u32 func_00132888_001349F8(S_1349F8 *, s32);
extern u8 D_00151FB8[];
typedef struct {
    u8 pad0[0x160];
    s32 f160;
    u8 pad164[0x838 - 0x164];
    long f838;
    long f840;
    u8 pad848[0x868 - 0x848];
    s32 f868;
    u8 pad86C[0x878 - 0x86C];
    s32 f878;
} S_134C08;
typedef struct {
    s32 type;
    s32 pad4;
    long f8;
    long f10;
} Cb_134C08;
extern void func_00134D68_00134C08();
extern void func_00134C00();
extern s32 func_00132970_00134C08();
extern u32 func_00132888();
extern void func_00134110();
extern void func_001343C0();
extern void func_00134460();
extern s32 func_00135D50(s32, s32 *);
extern u32 func_00132888();
typedef struct {
    u8 pad[0x154];
    s32 f154;
    s32 f158;
    s32 f15C;
} S_134DB8;
typedef struct {
    u8 pad0[0x14C];
    s32 f14C;
    u8 pad150[0x184 - 0x150];
    s32 f184;
    s32 f188;
    u8 pad18C[0x194 - 0x18C];
    s32 f194;
    u8 pad198[0x19C - 0x198];
    s32 hoff[3];
    s32 voff[3];
} S_134EE0;
extern u32 func_00132888();
typedef struct {
    u8 pad0[0x68];
} Fb_1350A8;
typedef struct {
    Fb_1350A8 *a;
    Fb_1350A8 *b;
    s32 pad;
    Fb_1350A8 *c;
} G_1350A8;
typedef struct {
    u8 pad0[0xC];
    s32 fC;
    u8 pad10[0x18 - 0x10];
    s32 f18;
    u8 pad1C[0x24 - 0x1C];
    s32 (*f24)();
    u8 pad28[0x30 - 0x28];
    s32 (*f30)();
    u8 pad34[0x3C - 0x34];
    s32 f3C;
    u8 pad40[0x48 - 0x40];
    s32 f48;
    u8 pad4C[0x54 - 0x4C];
    s32 f54;
    u8 pad58[0x60 - 0x58];
    s32 f60;
    s32 f64;
    u8 pad68[0x8C - 0x68];
    s32 f8C;
    long f90;
    s32 f98;
    s32 f9C;
    long fA0;
    s32 fA8;
    s32 fAC;
    s32 fB0;
    u8 padB4[0xC0 - 0xB4];
    s32 fC0;
    s32 fC4;
    s32 fC8[14];
    long f100;
    s32 f108;
    s32 f10C;
    s32 f110;
    s32 f114;
    s32 f118[4];
    u8 pad128[0x1C8 - 0x128];
    G_1350A8 g[3];
    Fb_1350A8 fb[9];
    u8 pad5A0[0x85C - 0x5A0];
    s32 f85C;
    s32 f860;
    s32 f864;
    void *f868;
} D_1350A8;
typedef struct {
    s32 f0;
    s32 f4;
    s32 f8;
    u8 padC[0x10 - 0xC];
    long f10;
    long f18;
    long f20;
    long f28;
    long f30;
    long f38;
    D_1350A8 *f40;
} M_1350A8;
extern char D_00152058[];
extern char D_00152008[];
extern char D_00152030[];
extern s32 func_0011A264(s32, s32, s32);
extern s32 func_0013A0F8();
extern s32 func_0013A150_001350A8(void *, char *, ...);
extern void func_00135FD8();
extern u32 func_00136010();
extern void func_00134FD8();
extern s32 func_00135C60();
extern s32 func_00135E88();
extern s32 func_00135FF0();
extern s32 func_00136080();
extern s32 func_001360A8();

/* localdecomp:start func_001352E0 */
typedef struct {
    u8 pad0[0x1C0];
    s32 reset_dc;
    u8 pad1C4[0x828 - 0x1C4];
    s32 refill_needed;
} Ctx_1352E0;

/* Resets the decoder's IPU state and stops the IPU and scratchpad DMA channels. */
void func_001352E0(Ctx_1352E0 *dec)
{
    extern void func_0013A4B8();
    s32 interrupts_were_on;

    dec->refill_needed = 1;
    dec->reset_dc = 0;
    interrupts_were_on = func_00124920();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 = 0;
    *(volatile u32 *)0x1000B400 = 0;
    *(volatile u32 *)0x1000D400 = 0;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_on) {
        func_00124970_00133BB8();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    *(volatile u32 *)0x1000D420 = 0;
    *(volatile u32 *)0x10002010 = 0x40000000;
    func_0013A4B8(0, 0);
}
/* localdecomp:end func_001352E0 */

/* localdecomp:start func_001353A8 */
typedef struct {
    s32 end_of_sequence;
    u8 pad4[0xA8 - 4];
    s32 i_limit;
    s32 p_limit;
    s32 b_limit;
    s32 i_count;
    s32 p_count;
    s32 b_count;
    u8 padC0[0xE8 - 0xC0];
    s32 first_structure;
    u32 image_address;
    u8 padF0[0x184 - 0xF0];
    s32 picture_structure;
    u8 pad188[0x834 - 0x188];
    s32 f834;
    u8 pad838[0x858 - 0x838];
    s32 is_mpeg2;
    u8 pad85C[0x878 - 0x85C];
    s32 aborted;
} C_1353A8;
typedef struct {
    u8 pad0[0x40];
    C_1353A8 *x40;
} O_1353A8;
extern char D_00152080[];
extern char D_001520C0[];
extern char D_00152100[];

/* Decodes pictures until one is output or the sequence ends, decoding or skipping each according
   to the limit for its coding type. Returns 1 on success and -1 on a misaligned image buffer or
   abort. */
s32 func_001353A8(O_1353A8 *mpeg)
{
    extern s32 func_00134C08();
    extern s32 func_00135E40();
    extern s32 func_00136A40();
    C_1353A8 *dec;
    s32 decode_result;
    s32 coding_type;

    decode_result = 0;
    coding_type = 1;
    dec = mpeg->x40;
    dec->end_of_sequence = 0;
    if (dec->image_address & 0x3F) {
        func_0013A150(dec, D_00152080, dec->image_address);
        return -1;
    }
    if (dec->aborted) {
        func_00121760(D_001520C0);
        return -1;
    }
    dec->f834 = 0;
    do {
        if (decode_result != -1) {
            do {
                coding_type = func_00134C08(dec);
                if (coding_type < 0) {
                    return -1;
                }
                if (coding_type == 0) {
                    break;
                }
                if (dec->picture_structure == dec->first_structure) {
                    break;
                }
            } while (dec->is_mpeg2 != 0);
        }
        switch (coding_type) {
        case 0:
            func_00136A40(mpeg);
            dec->end_of_sequence = 1;
            break;
        case 1:
            dec->b_count = 0;
            dec->p_count = 0;
            dec->i_count = 0;
            decode_result = func_00135E40(mpeg, 0, dec->i_limit);
            dec->i_count++;
            break;
        case 2:
            decode_result = func_00135E40(mpeg, dec->p_count, dec->p_limit);
            dec->p_count++;
            break;
        case 3:
        case 4:
            decode_result = func_00135E40(mpeg, dec->b_count, dec->b_limit);
            dec->b_count++;
            break;
        }
        if (dec->aborted) {
            func_00121760(D_00152100);
            return -1;
        }
        if (dec->f834) {
            return 1;
        }
    } while (dec->end_of_sequence == 0);
    return 1;
}
/* localdecomp:end func_001353A8 */

/* localdecomp:start func_00135560 */
typedef struct Rec_00135560 {
    /* 0x00 */ u8 pad0[0x18];
    /* 0x18 */ long pts;
    /* 0x20 */ long dts;
    /* 0x28 */ s32 decoded;
    /* 0x2C */ s32 f2C;
    /* 0x30 */ s32 f30;
    /* 0x34 */ s32 f34;
    /* 0x38 */ s32 f38;
    /* 0x3C */ s32 f3C;
    /* 0x40 */ s32 f40;
    /* 0x44 */ s32 f44;
    /* 0x48 */ s32 f48;
    /* 0x4C */ s32 f4C;
    /* 0x50 */ s32 f50;
    /* 0x54 */ s32 f54;
    /* 0x58 */ s32 f58;
    /* 0x5C */ s32 f5C;
    /* 0x60 */ s32 f60;
} Rec_00135560;

typedef struct Obj_00135560 {
    /* 0x000 */ u8 pad0[0xB4];
    /* 0x0B4 */ s32 i_count;
    /* 0x0B8 */ s32 p_count;
    /* 0x0BC */ u8 pad1[0xFC - 0xBC];
    /* 0x0FC */ s32 flagFC;
    /* 0x100 */ u8 pad2[0x14C - 0x100];
    /* 0x14C */ s32 f14C;
    /* 0x150 */ u8 pad3[0x158 - 0x150];
    /* 0x158 */ s32 f158;
    /* 0x15C */ s32 f15C;
    /* 0x160 */ s32 coding_type;
    /* 0x164 */ u8 pad4[0x184 - 0x164];
    /* 0x184 */ s32 picture_structure;
    /* 0x188 */ s32 f188;
    /* 0x18C */ u8 pad5[0x194 - 0x18C];
    /* 0x194 */ s32 f194;
    /* 0x198 */ s32 f198;
    /* 0x19C */ s32 f19C;
    /* 0x1A0 */ s32 f1A0;
    /* 0x1A4 */ s32 f1A4;
    /* 0x1A8 */ s32 f1A8;
    /* 0x1AC */ s32 f1AC;
    /* 0x1B0 */ s32 f1B0;
    /* 0x1B4 */ s32 flag1B4;
    /* 0x1B8 */ s32 flag1B8;
    /* 0x1BC */ u8 pad6[0x1C8 - 0x1BC];
    /* 0x1C8 */ Rec_00135560 *forward_frame;
    /* 0x1CC */ Rec_00135560 *backward_frame;
    /* 0x1D0 */ Rec_00135560 *current_frame;
    /* 0x1D4 */ Rec_00135560 *b_frame;
    /* 0x1D8 */ Rec_00135560 *forward_top;
    /* 0x1DC */ Rec_00135560 *backward_top;
    /* 0x1E0 */ Rec_00135560 *current_top;
    /* 0x1E4 */ Rec_00135560 *b_top;
    /* 0x1E8 */ Rec_00135560 *forward_bottom;
    /* 0x1EC */ Rec_00135560 *backward_bottom;
    /* 0x1F0 */ Rec_00135560 *current_bottom;
    /* 0x1F4 */ Rec_00135560 *b_bottom;
    /* 0x1F8 */ u8 pad7[0x838 - 0x1F8];
    /* 0x838 */ long pts;
    /* 0x840 */ long dts;
} Obj_00135560;

/* Rotates the reference pictures for the new picture, picks the record to decode into and stamps
   it with the header values. Returns 1 if the references it needs are available. second_field
   stops the references rotating again for a field pair. */
s32 func_00135560(Obj_00135560 *dec, s32 second_field) {
    Rec_00135560 *picture;
    s32 can_decode;
    s32 refs_needed;
    Rec_00135560 *tmp;
    Rec_00135560 *reference;
    s32 structure;
    s32 coding_type;

    picture = 0;
    can_decode = 0;
    structure = dec->picture_structure;
    coding_type = dec->coding_type;
    refs_needed = (structure == 3) ? 2 : 4;
    if (coding_type == 3) {
        dec->current_frame = dec->b_frame;
        dec->current_top = dec->b_top;
        dec->current_bottom = dec->b_bottom;
        if (dec->i_count + dec->p_count >= refs_needed) {
            dec->flagFC = 0;
            dec->flag1B8 = 0;
            dec->flag1B4 = 0;
        }
        if ((dec->flagFC != 0 || dec->flag1B8 != 0) && dec->flag1B4 == 0) {
            Rec_00135560 *ra = dec->forward_frame;
            Rec_00135560 *rb = dec->forward_top;
            Rec_00135560 *rc;
            ra->decoded = 0;
            rc = dec->forward_bottom;
            rb->decoded = 0;
            rc->decoded = 0;
            structure = dec->picture_structure;
        }
        dec->flagFC = 0;
        dec->flag1B8 = 0;
        if (structure == 3) {
            if (dec->forward_frame->decoded == 1 || dec->flag1B4 != 0) {
                if (dec->backward_frame->decoded == 1) {
                    can_decode = 1;
                }
            }
        } else {
            if ((dec->forward_top->decoded == 1 && dec->forward_bottom->decoded == 1) || dec->flag1B4 != 0) {
                if (dec->backward_top->decoded == 1) {
                    if (dec->backward_bottom->decoded == 1) {
                        can_decode = 1;
                    }
                }
            }
        }
    } else {
        if (second_field == 0) {
            tmp = dec->forward_frame;
            dec->forward_frame = dec->backward_frame;
            dec->backward_frame = tmp;
            tmp = dec->forward_top;
            dec->forward_top = dec->backward_top;
            dec->backward_top = tmp;
            tmp = dec->forward_bottom;
            dec->forward_bottom = dec->backward_bottom;
            dec->backward_bottom = tmp;
        }
        dec->current_frame = dec->backward_frame;
        dec->current_top = dec->backward_top;
        dec->current_bottom = dec->backward_bottom;
        if (structure == 3) {
            if (coding_type != 2 || dec->forward_frame->decoded == 1) {
                can_decode = 1;
            }
        } else {
            reference = (structure == 1) ? dec->current_bottom : dec->current_top;
            if (coding_type != 2 || (second_field != 0 && reference->decoded == 1) ||
                (dec->forward_top->decoded == 1 && dec->forward_bottom->decoded == 1)) {
                can_decode = 1;
            }
        }
    }
    switch (structure) {
    case 3:
        picture = dec->current_frame;
        break;
    case 1:
        picture = dec->current_top;
        break;
    case 2:
        picture = dec->current_bottom;
        break;
    }
    picture->decoded = 0;
    {
        long pts = dec->pts;
        s32 coding_type_value = dec->coding_type;
        picture->pts = pts;
        picture->f2C = coding_type_value;
    }
    {
        long dts = dec->dts;
        s32 structure_value = dec->picture_structure;
        picture->dts = dts;
        picture->f30 = structure_value;
    }
    picture->f34 = dec->f14C;
    picture->f38 = dec->f198;
    picture->f3C = dec->f188;
    picture->f40 = dec->f194;
    picture->f44 = dec->f19C;
    picture->f48 = dec->f1A0;
    picture->f4C = dec->f1A4;
    picture->f50 = dec->f1A8;
    picture->f54 = dec->f1AC;
    picture->f58 = dec->f1B0;
    picture->f5C = dec->f158;
    picture->f60 = dec->f15C;
    return can_decode;
}
/* localdecomp:end func_00135560 */

/* localdecomp:start func_00135818 */
typedef struct Ctx_135818 {
    u8 pad0[4];
    s32 f4;
    s32 started;
    u8 padC[0x18 - 0xC];
    s32 (*nodata_callback)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 frame_base;
    u8 padC4[0x128 - 0xC4];
    s32 frame_index;
    s32 pad12C;
    s32 second_field;
    u8 pad134[0x184 - 0x134];
    s32 picture_structure;
    u8 pad188[0x878 - 0x188];
    s32 aborted;
} Ctx_135818;
typedef struct S_135818 {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40 - 0xC];
    Ctx_135818 *ctx;
} S_135818;

/* Handles a frame picture: decodes it while count is below limit (or limit is -1), otherwise
   skips it and calls callback 1, then outputs the next frame. Returns whether the picture was
   decoded or, when skipped, could have been. */
s32 func_00135818(S_135818 *mpeg, s32 count, s32 limit) {
    extern s32 func_00135F08(Ctx_135818 *);
    extern void func_00136B00(Ctx_135818 *, s32, s32);
    Ctx_135818 *dec = mpeg->ctx;
    s32 skipped = 0;
    s32 result;
    s32 event[8];

    if (limit == -1 || count < limit) {
        if (dec->started == 0) {
            mpeg->f8 = 0;
            dec->started = 1;
        }
        {
            s32 v;
            s32 t = func_00135560((Obj_00135560 *)dec, 0);
            v = 0;
            if (t != 0) {
                v = func_00135F08(dec) != 0;
            }
            result = v;
        }
    } else {
        result = func_00135560((Obj_00135560 *)dec, 0);
        event[0] = 1;
        if (mpeg != 0) {
            Ctx_135818 *t = mpeg->ctx;
            if (t != 0) {
                s32 (*fn)(void *, s32 *, s32) = t->nodata_callback;
                if (fn != 0) {
                    s32 old;
                    s32 cur;
                    s32 r;
                    old = (s32)CpuSwapGp((void *)t->gp);
                    r = fn(mpeg, event, *(s32 *)((u8 *)t + event[0] * 12 + 0x10));
                    cur = (s32)CpuSwapGp((void *)old);
                }
            }
        }
        skipped = 1;
    }
    if (dec->aborted != 0) {
        return 0;
    }
    func_00136B00(dec, dec->frame_index, dec->f4);
    if (dec->picture_structure != 3 && skipped == 0) {
        dec->second_field = dec->second_field == 0;
    }
    mpeg->f8 = dec->frame_index - dec->frame_base;
    if (dec->second_field == 0) {
        dec->frame_index += 1;
        dec->f4 += 1;
    }
    return result;
}
/* localdecomp:end func_00135818 */

/* localdecomp:start func_00135988 */
typedef struct Ctx_135988 {
    s32 end_of_sequence;
    s32 f4;
    s32 started;
    u8 padC[0x18 - 0xC];
    s32 (*nodata_callback)(void *, s32 *, s32);
    s32 pad1C;
    s32 gp;
    u8 pad24[0xC0 - 0x24];
    s32 frame_base;
    u8 padC4[0xE8 - 0xC4];
    s32 first_structure;
    u8 padEC[0x128 - 0xEC];
    s32 frame_index;
    s32 pad12C;
    s32 second_field;
    u8 pad134[0x184 - 0x134];
    s32 picture_structure;
    u8 pad188[0x878 - 0x188];
    s32 aborted;
} Ctx_135988;
typedef struct S_135988 {
    u8 pad0[8];
    s32 f8;
    u8 padC[0x40 - 0xC];
    Ctx_135988 *ctx;
} S_135988;

/* Handles a field picture pair: decodes or skips the first field, parses the second field's
   header, checks it has the opposite parity, does the same for it and outputs the frame. Returns
   -1 on a parity mismatch, otherwise whether the second field was decoded. */
s32 func_00135988(S_135988 *mpeg, s32 count, s32 limit) {
    extern s32 func_00135F08(Ctx_135988 *);
    extern s32 func_00134C08(Ctx_135988 *);
    extern s32 func_00136A40(S_135988 *);
    extern void func_00136B00(Ctx_135988 *, s32, s32);
    Ctx_135988 *dec = mpeg->ctx;
    s32 decode = 0;
    s32 result;
    s32 expected_structure;
    s32 event[8];

    dec->second_field = 0;
    if (limit == -1 || count < limit) {
        decode = 1;
    }
    if (dec->started == 0) {
        mpeg->f8 = 0;
        dec->started = 1;
    }
    if (func_00135560((Obj_00135560 *)dec, 0) != 0 && decode != 0) {
        func_00135F08(dec);
    }
    if (dec->aborted != 0) {
        return 0;
    }
    dec->second_field = 1;
    if (func_00134C08(dec) == 0) {
        func_00136A40(mpeg);
        dec->end_of_sequence = 1;
        return 0;
    }
    expected_structure = (dec->first_structure ^ 1) != 0 ? 1 : 2;
    if (dec->picture_structure != expected_structure) {
        return -1;
    }
    {
        s32 t = 0;
        if (func_00135560((Obj_00135560 *)dec, 1) != 0) {
            t = 1;
        }
        result = 0;
        if (t != 0 && decode != 0) {
            if (func_00135F08(dec) != 0) {
                result = 1;
            }
        }
    }
    if (dec->aborted != 0) {
        return 0;
    }
    func_00136B00(dec, dec->frame_index, dec->f4);
    dec->second_field = 0;
    mpeg->f8 = dec->frame_index - dec->frame_base;
    dec->frame_index += 1;
    dec->f4 += 1;
    if (decode == 0) {
        event[0] = 1;
        if (mpeg != 0) {
            Ctx_135988 *t = mpeg->ctx;
            if (t != 0) {
                s32 (*fn)(void *, s32 *, s32) = t->nodata_callback;
                if (fn != 0) {
                    s32 old;
                    s32 cur;
                    s32 r;
                    old = (s32)CpuSwapGp((void *)t->gp);
                    r = fn(mpeg, event, *(s32 *)((u8 *)t + event[0] * 12 + 0x10));
                    cur = (s32)CpuSwapGp((void *)old);
                }
            }
        }
    }
    return result;
}
/* localdecomp:end func_00135988 */

/* localdecomp:start func_00135B50 */
extern s32 func_00124970(void);
extern void func_0013A598(void);
/* Stops both IPU DMA channels and initializes the IPU. Always returns 1. */
s32 func_00135B50(void) {
    s32 interrupts_were_on = func_00124920();
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 | 0x10000;
    *(volatile u32 *)0x1000B000 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000B400 &= 0xFFFFFEFF;
    *(volatile u32 *)0x1000F590 = *(volatile u32 *)0x1000F520 & 0xFFFEFFFF;
    if (interrupts_were_on) {
        func_00124970();
    }
    *(volatile u32 *)0x1000B020 = 0;
    *(volatile u32 *)0x1000B420 = 0;
    func_0013A598();
    return 1;
}
/* localdecomp:end func_00135B50 */

/* localdecomp:start func_00135C00 */
/* Returns 1. */
s32 func_00135C00(void) {
    return 1;
}
/* localdecomp:end func_00135C00 */

LINKER_REMNANT("asm/boot_elf/remnants", func_00135C08);
