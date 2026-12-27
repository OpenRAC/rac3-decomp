#ifndef STRUCTS_LEVEL_FILE_H
#define STRUCTS_LEVEL_FILE_H

#include "common.h"

/* The index at the start of the core file of a level. An offset is from the start of the index when it goes to one of
   its lists, and from the start of the unpacked core data when the note says "data". Ratchet & Clank 1 has the same
   index up to 0xA4; the names come from there. */
struct LevelIndex {
    /* 0x00 */ s32 num_images; /* pictures that stay in the memory of the GS */
    /* 0x04 */ s32 images;
    /* 0x08 */ s32 tfrags; /* data */
    /* 0x0C */ s32 occlusion; /* data; 0: none */
    /* 0x10 */ s32 sky; /* data; 0: none */
    /* 0x14 */ s32 collision; /* data */
    /* 0x18 */ s32 num_moby_classes;
    /* 0x1C */ s32 moby_class_rows; /* rows of 0x20 bytes */
    /* 0x20 */ s32 num_tie_classes;
    /* 0x24 */ s32 tie_class_rows; /* rows of 0x20 bytes */
    /* 0x28 */ s32 num_shrub_classes;
    /* 0x2C */ s32 shrub_class_rows; /* rows of 0x30 bytes */
    /* 0x30 */ s32 num_tfrag_textures;
    /* 0x34 */ s32 tfrag_textures; /* rows of 0x10 bytes, as the next three */
    /* 0x38 */ s32 num_moby_textures;
    /* 0x3C */ s32 moby_textures;
    /* 0x40 */ s32 num_tie_textures;
    /* 0x44 */ s32 tie_textures;
    /* 0x48 */ s32 num_shrub_textures;
    /* 0x4C */ s32 shrub_textures;
    /* 0x50 */ s32 num_particle_textures;
    /* 0x54 */ s32 particle_textures;
    /* 0x58 */ s32 num_effect_textures;
    /* 0x5C */ s32 effect_textures;
    /* 0x60 */ s32 texture_data; /* data: the pixels of the texture rows */
    /* 0x64 */ s32 particle_texture_data; /* data */
    /* 0x68 */ s32 effect_texture_data; /* data */
    /* 0x6C */ s32 particle_definitions;
    /* 0x70 */ s32 sounds;
    /* 0x74 */ s32 unk_74;
    /* 0x78 */ s32 hero_sequences; /* an offset in the data for each animation of the hero */
    /* 0x7C */ s32 unk_7C;
    /* 0x80 */ s32 gadget_texture_index; /* the row of moby_textures that the gadget buffer uses */
    /* 0x84 */ s32 num_indexed_images;
    /* 0x88 */ s32 unk_88;
    /* 0x8C */ s32 unk_8C;
    /* 0x90 */ s32 mirror_image; /* places in the memory of the GS from the start of the textures on, as the next three */
    /* 0x94 */ s32 mirror_palette;
    /* 0x98 */ s32 mirror_2_image;
    /* 0x9C */ s32 mirror_2_palette;
    /* 0xA0 */ s32 unk_A0;
    /* 0xA4 */ s32 height_map; /* data; 0: none */
    /* 0xA8 */ s32 unk_A8; /* data; 0: none */
    /* 0xAC */ s32 flagged_classes; /* class numbers, ended by a negative one */
    /* 0xB0 */ s32 unk_B0; /* data; 0: none */
    /* 0xB4 */ s32 sound_volume_grids; /* data; 0: none */
    /* 0xB8 */ s32 unk_B8; /* data; 0: none */
};

#endif
