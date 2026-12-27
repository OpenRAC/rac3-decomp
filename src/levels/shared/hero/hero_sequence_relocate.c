#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00426B60 */
typedef unsigned char BatchA_A02_u8;
typedef int BatchA_A02_s32;

typedef struct {
    /* 0x00 */ u8 pad_00[0x48];
    /* 0x48 */ void *header;
} HeroSequenceRelocateClassData;

typedef struct {
    /* 0x00 */ char unk_00[0x10];
    /* 0x10 */ BatchA_A02_u8 n;
    /* 0x11 */ char unk_11[3];
    /* 0x14 */ BatchA_A02_s32 off;
    /* 0x18 */ char unk_18[4];
    /* 0x1C */ BatchA_A02_s32 ent[1];
} BatchA_A02_Blk;

/* from rac2-decomp's func_00293260, renamed */
/* Relocates one animation sequence of the hero's class, which is kept outside the class data:
   its offsets count from the sequence's own start. */
void hero_sequence_relocate(int *class_data, int sequence){
  BatchA_A02_Blk *header;
  int i;
  class_data += sequence;
  header = (((HeroSequenceRelocateClassData *)class_data)->header);
  if (header->off) header->off = (int)header + header->off;
  for (i = 0; i < header->n; i++) header->ent[i] = (int)header + header->ent[i];
}
/* localdecomp:end func_L01_00426B60 */
