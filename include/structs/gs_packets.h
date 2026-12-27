#ifndef STRUCTS_GS_PACKETS_H
#define STRUCTS_GS_PACKETS_H

#include "common.h"

/* The first quadword of a DMA packet: the tag, and the two VIF codes that follow it. */
struct DmaPacketStart {
    /* 0x00 */ s32 tag;
    /* 0x04 */ s32 address;
    /* 0x08 */ s32 vif_code_0;
    /* 0x0C */ s32 vif_code_1;
};

/* The register values that draw a rectangle with a picture. A GIF tag comes before them. */
struct TexturedRectPacket {
    /* 0x00 */ long tex0;
    /* 0x08 */ long prim;
    /* 0x10 */ long colour;
    /* 0x18 */ long uv_top_left;
    /* 0x20 */ long xyz_top_left;
    /* 0x28 */ long uv_top_right;
    /* 0x30 */ long xyz_top_right;
    /* 0x38 */ long uv_bottom_left;
    /* 0x40 */ long xyz_bottom_left;
    /* 0x48 */ long uv_bottom_right;
    /* 0x50 */ long xyz_bottom_right;
    /* 0x58 */ long unk_58;
};

#endif
