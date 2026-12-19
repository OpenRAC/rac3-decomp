#ifndef ASSERT_H
#define ASSERT_H

/* The PAL assert is a break 1 followed by a nop. The level 39 use
 * (func_L39_0067BCA8) also has this shape from loop alignment alone.
 * The decompressed multiplayer program disambiguates it. All five of its
 * break 1 sites have the same second word, including the aligned address
 * 0x00198640 in the DME allocator. The assembler must keep the pair
 * together even when the next instruction is a return.
 *
 * Keep the do/while form for the conditional assert in level 39. Use
 * ASSERT only where the original code contains this trap. */
#define ASSERT(c) do { if (!(c)) __asm__ __volatile__(".set push\n\t.set noreorder\n\tbreak 1\n\tnop\n\t.set pop"); } while (0)

#endif
