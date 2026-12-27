#include "common.h"
#include "names/boot_elf.h"
#include "structs/boot_elf_records.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */


/* localdecomp:start func_00130398 */
typedef struct {
    u8 pad0[0x12C];
    s32 n;              /* 0x12C: motion requests queued */
    u8 pad130[0x140 - 0x130];
} MpegMacroblock;

typedef struct {
    u8 pad0[0x130];
    s32 unk_130;
    u8 pad134[0x160 - 0x134];
    s32 unk_160;
    u8 pad164[0x184 - 0x164];
    s32 unk_184;
    u8 pad188[0x1C8 - 0x188];
    s32 unk_1C8;
    s32 unk_1CC;
    u8 pad1D0[0x1D8 - 0x1D0];
    s32 unk_1D8;
    s32 unk_1DC;
    u8 pad1E0[0x1E8 - 0x1E0];
    s32 unk_1E8;
    s32 unk_1EC;
    u8 pad1F0[0x5A0 - 0x1F0];
    MpegMacroblock blk[2];  /* 0x5A0, 0x140 each */
    s32 unk_820;
} MpegDecoder;

/* libmpeg form_predictions (MSSG recon.c shape); 2.9-ee-991111 */
void _getAllRefs(MpegDecoder *g, s32 bx, s32 by, s32 mbt, s32 mt, struct GetAllRefsPmv *pmv, struct GetAllRefsSel *sel, s32 *dmvec) {
    extern void mpeg_setup_prediction();
    extern void dualPrimeVector();
    extern void mpeg_error_format(void *s, char *fmt, int x);
    extern char mpeg_frame_motion_type_message[];
    extern char mpeg_field_motion_type_message[];
    extern char mpeg_backward_motion_type_message[];
    s32 done;
    s32 dmv[4];
    s32 ref[2][2];
    s32 cur;
    s32 sw;     /* 1: field flag of the frame-picture field calls; field pictures: which reference frame */

    done = 0;
    sw = 1;
    g->blk[g->unk_820].n = 0;
    if ((mbt & 8) || g->unk_160 == 2) {
        if (g->unk_184 == 3) {
            if (mt == 2 || !(mbt & 8)) {
                mpeg_setup_prediction(g, g->unk_1C8, 0, 0, 0, 0x10, bx, by, pmv->mv_x_0, pmv->mv_y_4, 0, 0);
            } else if (mt == 1) {
                mpeg_setup_prediction(g, g->unk_1C8, sel->src_field_0, 0, 0, 8, bx, by, pmv->mv_x_0, pmv->mv_y_4 >> 1, 1, 0);
                mpeg_setup_prediction(g, g->unk_1C8, sel->src_field_8, 1, 0, 8, bx, by, pmv->mv_x_10, pmv->mv_y_14 >> 1, 1, 0);
            } else if (mt == 3) {
                dualPrimeVector(g, dmv, dmvec, pmv->mv_x_0, pmv->mv_y_4 >> 1);
                mpeg_setup_prediction(g, g->unk_1C8, 0, 0, 0, 8, bx, by, pmv->mv_x_0, pmv->mv_y_4 >> 1, sw, 0);
                mpeg_setup_prediction(g, g->unk_1C8, 1, 0, 0, 8, bx, by, dmv[0], dmv[1], sw, sw);
                mpeg_setup_prediction(g, g->unk_1C8, 1, 1, 0, 8, bx, by, pmv->mv_x_0, pmv->mv_y_4 >> 1, sw, 0);
                mpeg_setup_prediction(g, g->unk_1C8, 0, 1, 0, 8, bx, by, dmv[2], dmv[3], sw, sw);
            } else {
                mpeg_error_format(g, mpeg_frame_motion_type_message, mt);
            }
        } else {
            ref[0][0] = g->unk_1D8;
            ref[0][1] = g->unk_1E8;
            ref[1][0] = g->unk_1DC;
            ref[1][1] = g->unk_1EC;
            cur = g->unk_184 == 2;
            if (g->unk_160 == 2 && g->unk_130 != 0 && cur != sel->src_field_0) {
                sw = 1;
            } else {
                sw = 0;
            }
            if (mt == 1 || !(mbt & 8)) {
                mpeg_setup_prediction(g, ref[sw][sel->src_field_0], 0, 0, 0, 0x10, bx, by, pmv->mv_x_0, pmv->mv_y_4, 0, 0);
            } else if (mt == 2) {
                mpeg_setup_prediction(g, ref[sw][sel->src_field_0], 0, 0, 0, 8, bx, by, pmv->mv_x_0, pmv->mv_y_4, 0, 0);
                sw = 0;
                if (g->unk_160 == mt && g->unk_130 != 0 && cur != sel->src_field_8) {
                    sw = 1;
                }
                mpeg_setup_prediction(g, ref[sw][sel->src_field_8], 0, 0, 8, 8, bx, by, pmv->mv_x_10, pmv->mv_y_14, 0, 0);
            } else if (mt == 3) {
                sw = 0;
                if (g->unk_130 != 0) {
                    sw = 1;
                }
                dualPrimeVector(g, dmv, dmvec, pmv->mv_x_0, pmv->mv_y_4);
                mpeg_setup_prediction(g, ref[0][cur], 0, 0, 0, 0x10, bx, by, pmv->mv_x_0, pmv->mv_y_4, 0, 0);
                mpeg_setup_prediction(g, ref[sw][cur ? 0 : 1], 0, 0, 0, 0x10, bx, by, dmv[0], dmv[1], 0, 1);
            } else {
                mpeg_error_format(g, mpeg_field_motion_type_message, mt);
            }
        }
        done = 1;
    }
    if (mbt & 4) {
        if (g->unk_184 == 3) {
            sw = 1;
            if (mt == 2) {
                mpeg_setup_prediction(g, g->unk_1CC, 0, 0, 0, 0x10, bx, by, pmv->mv_x_8, pmv->mv_y_C, 0, done);
            } else {
                mpeg_setup_prediction(g, g->unk_1CC, sel->src_field_4, 0, 0, 8, bx, by, pmv->mv_x_8, pmv->mv_y_C >> 1, sw, done);
                mpeg_setup_prediction(g, g->unk_1CC, sel->src_field_C, 1, 0, 8, bx, by, pmv->mv_x_18, pmv->mv_y_1C >> 1, sw, done);
            }
        } else if (mt == 1) {
            mpeg_setup_prediction(g, sel->src_field_4 ? g->unk_1EC : g->unk_1DC, 0, 0, 0, 0x10, bx, by, pmv->mv_x_8, pmv->mv_y_C, 0, done);
        } else if (mt == 2) {
            mpeg_setup_prediction(g, sel->src_field_4 ? g->unk_1EC : g->unk_1DC, 0, 0, 0, 8, bx, by, pmv->mv_x_8, pmv->mv_y_C, 0, done);
            mpeg_setup_prediction(g, sel->src_field_C ? g->unk_1EC : g->unk_1DC, 0, 0, 8, 8, bx, by, pmv->mv_x_18, pmv->mv_y_1C, 0, done);
        } else {
            mpeg_error_format(g, mpeg_backward_motion_type_message, mt);
        }
    }
}
/* localdecomp:end func_00130398 */
