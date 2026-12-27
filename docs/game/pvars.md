# Pvars: the private data of mobys

`Moby.pvar` points to the data that only the class of the moby knows. A placed moby gets its pvars from the level data,
so they hold settings that the designers made: distances, numbers of cuboids and paths, flags, other mobys. The class then
uses the rest of it for what it must remember.

## Headers

Each class that this repository knows well enough has a struct in [`include/pvars/`](../../include/pvars), one header
for each folder of the code: `include/pvars/weapons.h` goes with `src/levels/shared/weapons/`, and
`include/pvars/koros.h` with `src/levels/14_koros/`. The struct is named after the update function: `crate_update` has
`struct CrateVars`.

A field whose meaning is not known is `unk_XX`, with its offset. A field is only named where the code shows what it is.

## Blocks that many classes share

When `mode_flags` has 0x20, the pvars start with a `struct EnemyBlocks`: pointers to blocks that lie further on in the
same pvars. Shared code can so find the health of any enemy without knowing its class. The structs are in
[`enemy.h`](../../include/structs/enemy.h). A block that a class does not have is 0.

| Pointer at | Block | What it is for |
|---|---|---|
| +0x00 | `DamageRecord` | health, and how much each kind of hit does |
| +0x08 | moving collision | how it moves what stands on it |
| +0x0C | `TargetInfo` | what the moby aims at, and where that was seen |
| +0x10 | `HitReaction` | how it is pushed and what it plays when it is hit |
| +0x1C | `WalkerRecord` | how it walks, and the ground below it |
| +0x20 | bangles | the parts that it can lose |

An enemy that looks for a way to a goal has a `NavGoal` too: its waypoint, its goal, and how long it has been stuck.

Joint layers (`JointLayer`, `SpringJointLayer`) lie in the pvars of their owner too.

## Multiplayer

In the multiplayer game a moby also has a guber ([network.md](network.md)). The part of its pvars that goes over the
network is one block that the class hands out with a function.

## When you add a struct

Prove each offset from the code of the class, not from another game. Rac2 and rac3 share many classes, but fields moved
([shared-with-rac2.md](../research/shared-with-rac2.md)). Then build, because a struct can change the code that the
compiler makes ([refactor.md](../contributing/refactor.md#types-and-structs)).
