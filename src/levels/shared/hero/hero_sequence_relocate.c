#include "common.h"
#include "names/levels/shared.h"

/* localdecomp:start func_L01_00426B60 */
typedef unsigned char BatchA_A02_u8;
typedef int BatchA_A02_s32;
typedef struct { char _0[0x10]; BatchA_A02_u8 n; char _11[3]; BatchA_A02_s32 off; char _18[4]; BatchA_A02_s32 ent[1]; } BatchA_A02_Blk;

/* from rac2-decomp's func_00293260, renamed */
/* Relocates one animation sequence of the hero's class, which is kept outside the class data:
   its offsets count from the sequence's own start. */
void hero_sequence_relocate(int *class_data, int sequence){
  BatchA_A02_Blk *header;
  int i;
  class_data += sequence;
  header = *(BatchA_A02_Blk **)((char *)class_data + 0x48);
  if (header->off) header->off = (int)header + header->off;
  for (i = 0; i < header->n; i++) header->ent[i] = (int)header + header->ent[i];
}
/* localdecomp:end func_L01_00426B60 */
