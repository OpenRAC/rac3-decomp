#include "structs/mp_voice_encoder.h"

/* --- declarations from other files (tools/split_text.py --refresh) --- */
/* --- end of declarations from other files --- */

/* localdecomp:start voice_create_synths */
/* FAKEMATCH: asm body: whole function (admin-approved last resort for PAL 100%). The C version
 * under #if 0 is at 111 diffs:
 * this C hoists the loop's 100.0f constant into $f21, which pushes 80.0f to $f22 and
 * shifts the rest; retail rebuilds 100.0f in the loop (lui/mtc1 to $f0). Hiding the constant
 * behind an asm barrier gives 142.
 * Retail's instructions, with symbol names. */
#if 0 /* C version (111 diffs) */
extern void *(*voice_allocate)(s32, s32);
extern void *func_0011C400(s32, s32);
extern void *func_00184F30(void *, s32, s32);
extern s32 voice_create_synth_phase(SynthPhase **);

/* voice_create_synths: Allocate three synthesizers in outA, outB and outC with one shared
 * workspace. Return 0 or 1 on invalid output or allocation failure. */
s32 voice_create_synths(VoiceSynth **outA, VoiceSynth **outB, VoiceSynth **outC)
{
    VoiceSynth *synthA;
    VoiceSynth *synthB;
    VoiceSynth *synthC;
    VoiceSynth *synth;
    u8 *work;
    s32 voiceIndex;
    f32 position;
    s32 first;
    f32 *window;
    f32 *previousLevel;
    f32 *previousPhase;
    f32 *phases;
    f32 *levels;
    s32 offset;

    if (!outA || !outB || !outC) {
        return 1;
    }
    *outA = 0;
    *outB = 0;
    *outC = 0;
    synthA = voice_allocate(1, sizeof(*synthA));
    if (!synthA) {
        return 1;
    }
    *outA = synthA;
    synthB = voice_allocate(1, sizeof(*synthB));
    if (!synthB) {
        return 1;
    }
    *outB = synthB;
    synthC = voice_allocate(1, sizeof(*synthC));
    if (!synthC) {
        return 1;
    }
    *outC = synthC;
    work = func_0011C400(16, 0x3210);
    if (!work) {
        return 1;
    }
    window = (f32 *)0x70000A10;
    previousLevel = (f32 *)0x70000B50;
    previousPhase = (f32 *)0x70000C60;
    phases = (f32 *)0x70000D70;
    levels = (f32 *)0x70000F10;
    offset = 0;
    position = 80.0f;
    first = 1;
    for (voiceIndex = 0; voiceIndex < 3; voiceIndex++) {
        synth = voiceIndex == 0 ? synthA : voiceIndex == 1 ? synthB : voiceIndex == 2 ? synthC : 0;
        /* Each voice occupies one third of the 0x3210-byte block. */
        synth->allocation = work + voiceIndex * 0x10B0;
        synth->window = window + voiceIndex * 0x42C;
        synth->previousLevel = previousLevel + voiceIndex * 0x42C;
        synth->previousPhase = previousPhase + voiceIndex * 0x42C;
        synth->phases = phases + voiceIndex * 0x42C;
        synth->levels = levels + voiceIndex * 0x42C;
        synth->work = (f32 *)(0x70000000 + offset);
        synth->base = synth->work;
        if (voice_create_synth_phase(&synth->phase)) {
            return 1;
        }
        synth->voice = voiceIndex;
        synth->gain = 1.0f;
        synth->lastPeriod = 100.0f;
        synth->pitchScale = 1.0f;
        synth->pitchBias = 0.0f;
        synth->stretch = 1.0f;
        synth->offset = 0;
        synth->start = 0;
        synth->rate = 1.0f;
        synth->voicing = 1.0f;
        synth->volume = 1.0f;
        synth->duration = 1.0f;
        synth->position = position;
        synth->counter = 0;
        synth->pad5E = 0;
        synth->limit = 100;
        synth->active = 1;
        synth->first = first;
        offset += 0x10B0;
    }
    func_00184F30(synthA->allocation, 0, 0x3210);
    return 0;
}
#endif
#if !defined(M2CTX) && !defined(PERMUTER)
__asm__(
    ".text\n"
    ".align 3\n"
    ".globl voice_create_synths\n"
    ".ent voice_create_synths\n"
    "voice_create_synths:\n"
    ".set noreorder\n"
    ".set noat\n"
    "	addiu $sp, $sp, -0xE0\n"
    ".word 0x7FB000C0 /* sq         $16, 0xC0($sp) */\n"
    ".word 0x7FB100B0 /* sq         $17, 0xB0($sp) */\n"
    "	daddu $16, $4, $0\n"
    ".word 0x7FB200A0 /* sq         $18, 0xA0($sp) */\n"
    "	daddu $17, $5, $0\n"
    ".word 0x7FB30090 /* sq         $19, 0x90($sp) */\n"
    "	daddu $18, $6, $0\n"
    ".word 0x7FB40080 /* sq         $20, 0x80($sp) */\n"
    ".word 0x7FB50070 /* sq         $21, 0x70($sp) */\n"
    ".word 0x7FB60060 /* sq         $22, 0x60($sp) */\n"
    ".word 0x7FB70050 /* sq         $23, 0x50($sp) */\n"
    ".word 0x7FBE0040 /* sq         $fp, 0x40($sp) */\n"
    "	sd $31, 0x30($sp)\n"
    "	swc1 $f21, 0xD8($sp)\n"
    "	beqz $16, .L0018D978\n"
    "	swc1 $f20, 0xD0($sp)\n"
    "	beqz $17, .L0018DB00\n"
    "	addiu $2, $0, 0x1\n"
    "	beqz $18, .L0018DB00\n"
    "	addiu $4, $0, 0x1\n"
    "	sw $0, 0x0($16)\n"
    "	sw $0, 0x0($17)\n"
    "	sw $0, 0x0($18)\n"
    "	lui $2, %hi(voice_allocate_short)\n"
    "	lw $2, %lo(voice_allocate_short)($2)\n"
    "	jalr $2\n"
    "	addiu $5, $0, 0x74\n"
    "	daddu $fp, $2, $0\n"
    "	beqz $fp, .L0018D978\n"
    "	addiu $4, $0, 0x1\n"
    "	sw $fp, 0x0($16)\n"
    "	lui $2, %hi(voice_allocate_short)\n"
    "	lw $2, %lo(voice_allocate_short)($2)\n"
    "	jalr $2\n"
    "	addiu $5, $0, 0x74\n"
    "	bnez $2, .L0018D980\n"
    "	sw $2, 0x0($sp)\n"
    ".L0018D978:\n"
    "	b .L0018DB00\n"
    "	addiu $2, $0, 0x1\n"
    ".L0018D980:\n"
    "	lw $2, 0x0($sp)\n"
    "	addiu $4, $0, 0x1\n"
    "	sw $2, 0x0($17)\n"
    "	lui $2, %hi(voice_allocate_short)\n"
    "	lw $2, %lo(voice_allocate_short)($2)\n"
    "	jalr $2\n"
    "	addiu $5, $0, 0x74\n"
    "	.word 0x1040FFF6\n" /* beqz $2, .L0018D978 -- raw so ee-as can't pad the short loop */
    "	sw $2, 0x4($sp)\n"
    "	lw $4, 0x4($sp)\n"
    "	addiu $5, $0, 0x3210\n"
    "	sw $4, 0x0($18)\n"
    "	jal func_0011C400\n"
    "	addiu $4, $0, 0x10\n"
    "	.word 0x1040FFEF\n" /* beqz $2, .L0018D978 -- raw so ee-as can't pad the short loop */
    "	lui $21, (0x70000F10 >> 16)\n"
    "	lui $20, (0x70000D70 >> 16)\n"
    "	lui $19, (0x70000C60 >> 16)\n"
    "	lui $18, (0x70000B50 >> 16)\n"
    "	lui $17, (0x70000A10 >> 16)\n"
    "	lui $at, (0x3F800000 >> 16)\n"
    "	mtc1 $at, $f20\n"
    "	lui $at, (0x42A00000 >> 16)\n"
    "	mtc1 $at, $f21\n"
    "	daddu $23, $2, $0\n"
    "	daddu $22, $0, $0\n"
    "	addiu $5, $0, 0x1\n"
    "	daddu $3, $0, $0\n"
    "	ori $21, $21, (0x70000F10 & 0xFFFF)\n"
    "	ori $20, $20, (0x70000D70 & 0xFFFF)\n"
    "	ori $19, $19, (0x70000C60 & 0xFFFF)\n"
    "	ori $18, $18, (0x70000B50 & 0xFFFF)\n"
    "	ori $17, $17, (0x70000A10 & 0xFFFF)\n"
    "	nop\n"
    ".L0018DA08:\n"
    "	beqz $22, .L0018DA28\n"
    "	daddu $16, $fp, $0\n"
    "	beq $22, $5, .L0018DA24\n"
    "	lw $16, 0x4($sp)\n"
    "	xori $2, $22, 0x2\n"
    "	b .L0018DA28\n"
    "	movn $16, $0, $2\n"
    ".L0018DA24:\n"
    "	lw $16, 0x0($sp)\n"
    ".L0018DA28:\n"
    "	lui $4, (0x70000000 >> 16)\n"
    "	sw $23, 0x4($16)\n"
    "	addu $2, $3, $4\n"
    "	sw $17, 0x10($16)\n"
    "	sw $18, 0x14($16)\n"
    "	daddu $4, $16, $0\n"
    "	sw $19, 0x18($16)\n"
    "	sw $20, 0x1C($16)\n"
    "	sw $21, 0x20($16)\n"
    "	sw $2, 0xC($16)\n"
    "	sw $2, 0x8($16)\n"
    ".word 0x7FA30010 /* sq         $3, 0x10($sp) */\n"
    "	jal voice_create_synth_phase\n"
    ".word 0x7FA50020 /* sq        $5, 0x20($sp) */\n"
    ".word 0x7BA30010 /* lq         $3, 0x10($sp) */\n"
    "	bnez $2, .L0018D978\n"
    ".word 0x7BA50020 /* lq        $5, 0x20($sp) */\n"
    "	addiu $4, $0, 0x1\n"
    "	sw $22, 0x68($16)\n"
    "	lui $at, (0x42C80000 >> 16)\n"
    "	mtc1 $at, $f0\n"
    "	addiu $22, $22, 0x1\n"
    "	sh $4, 0x5C($16)\n"
    "	addiu $23, $23, 0x10B0\n"
    "	addiu $4, $0, 0x64\n"
    "	swc1 $f20, 0x28($16)\n"
    "	addiu $21, $21, 0x10B0\n"
    "	swc1 $f0, 0x6C($16)\n"
    "	addiu $20, $20, 0x10B0\n"
    "	swc1 $f20, 0x2C($16)\n"
    "	addiu $19, $19, 0x10B0\n"
    "	sw $0, 0x30($16)\n"
    "	addiu $18, $18, 0x10B0\n"
    "	swc1 $f20, 0x34($16)\n"
    "	addiu $17, $17, 0x10B0\n"
    "	sh $0, 0x38($16)\n"
    "	addiu $3, $3, 0x10B0\n"
    "	sh $0, 0x3A($16)\n"
    "	slti $2, $22, 0x3\n"
    "	swc1 $f20, 0x3C($16)\n"
    "	swc1 $f20, 0x40($16)\n"
    "	swc1 $f20, 0x44($16)\n"
    "	swc1 $f20, 0x48($16)\n"
    "	swc1 $f21, 0x4C($16)\n"
    "	sw $0, 0x54($16)\n"
    "	sh $0, 0x5E($16)\n"
    "	sh $4, 0x60($16)\n"
    "	bnez $2, .L0018DA08\n"
    "	sw $5, 0x64($16)\n"
    "	lw $4, 0x4($fp)\n"
    "	daddu $5, $0, $0\n"
    "	jal func_00184F30\n"
    "	addiu $6, $0, 0x3210\n"
    "	daddu $2, $0, $0\n"
    ".L0018DB00:\n"
    ".word 0x7BB000C0 /* lq         $16, 0xC0($sp) */\n"
    ".word 0x7BB100B0 /* lq         $17, 0xB0($sp) */\n"
    ".word 0x7BB200A0 /* lq         $18, 0xA0($sp) */\n"
    ".word 0x7BB30090 /* lq         $19, 0x90($sp) */\n"
    ".word 0x7BB40080 /* lq         $20, 0x80($sp) */\n"
    ".word 0x7BB50070 /* lq         $21, 0x70($sp) */\n"
    ".word 0x7BB60060 /* lq         $22, 0x60($sp) */\n"
    ".word 0x7BB70050 /* lq         $23, 0x50($sp) */\n"
    ".word 0x7BBE0040 /* lq         $fp, 0x40($sp) */\n"
    "	ld $31, 0x30($sp)\n"
    "	lwc1 $f21, 0xD8($sp)\n"
    "	lwc1 $f20, 0xD0($sp)\n"
    "	jr $31\n"
    "	addiu $sp, $sp, 0xE0\n"
    ".set at\n"
    ".set reorder\n"
    ".end voice_create_synths\n"
);
#endif
/* localdecomp:end voice_create_synths */
