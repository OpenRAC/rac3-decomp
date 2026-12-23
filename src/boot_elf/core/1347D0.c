#include "common.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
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

/* localdecomp:start func_001347D0 */
extern u8 D_00151F00[];
/* Reports that the sequence scalable extension is not implemented. */
void func_001347D0(s32 dec) {
    func_0013A0F8(dec, D_00151F00);
}
/* localdecomp:end func_001347D0 */

/* localdecomp:start func_001347E0 */
extern u8 D_00151F30[];
/* Reports an unknown extension. */
void func_001347E0(s32 dec) {
    func_0013A0F8(dec, D_00151F30);
}
/* localdecomp:end func_001347E0 */

/* localdecomp:start func_001347F0 */
typedef struct {
    u8 pad0[0xE8];
    s32 first_structure;
    u8 padEC[0x174 - 0xEC];
    s32 f174;
    s32 f178;
    s32 f17C;
    s32 f180;
    s32 picture_structure;
    s32 top_field_first;
    s32 frame_pred_frame_dct;
    s32 concealment_vectors;
    s32 repeat_first_field;
    s32 progressive_frame;
} C_1347F0;

/* Parses the MPEG-2 picture coding extension: the four f_codes, picture structure and frame
   flags, passing DC precision and the quantizer scale, VLC format and scan choices to the IPU
   control register. */
void func_001347F0(C_1347F0 *dec)
{
    s32 bits;
    s32 composite;
    u8 v_axis, field_sequence, sub_carrier, burst_amplitude, sub_carrier_phase;

    dec->f174 = func_00132888(dec, 4);
    dec->f178 = func_00132888(dec, 4);
    dec->f17C = func_00132888(dec, 4);
    dec->f180 = func_00132888(dec, 4);
    bits = func_00132888(dec, 2);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFFCFFFF) | (bits << 16);
    bits = func_00132888(dec, 2);
    dec->picture_structure = bits;
    if (dec->first_structure == 0) {
        dec->first_structure = bits;
    }
    dec->top_field_first = func_00132888(dec, 1);
    dec->frame_pred_frame_dct = func_00132888(dec, 1);
    dec->concealment_vectors = func_00132888(dec, 1);
    bits = func_00132888(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFBFFFFF) | (bits << 22);
    bits = func_00132888(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFDFFFFF) | (bits << 21);
    bits = func_00132888(dec, 1);
    *(volatile u32 *)0x10002010 = (*(u32 *)0x10002010 & 0xFFEFFFFF) | (bits << 20);
    dec->repeat_first_field = func_00132888(dec, 1);
    func_00132888(dec, 1);
    dec->progressive_frame = func_00132888(dec, 1);
    composite = func_00132888(dec, 1);
    if (composite) {
        v_axis = func_00132888(dec, 1);
        field_sequence = func_00132888(dec, 3);
        sub_carrier = func_00132888(dec, 1);
        burst_amplitude = func_00132888(dec, 7);
        sub_carrier_phase = func_00132888(dec, 8);
    }
}
/* localdecomp:end func_001347F0 */

/* localdecomp:start func_001349D8 */
extern u8 D_00151F48[];
/* Reports that the picture spatial scalable extension is not supported. */
void func_001349D8(s32 dec) {
    func_0013A0F8(dec, D_00151F48);
}
/* localdecomp:end func_001349D8 */

/* localdecomp:start func_001349E8 */
extern u8 D_00151F80[];
/* Reports that the picture temporal scalable extension is not supported. */
void func_001349E8(s32 dec) {
    func_0013A0F8(dec, D_00151F80);
}
/* localdecomp:end func_001349E8 */
