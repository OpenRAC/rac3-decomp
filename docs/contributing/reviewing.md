# Reviewing a pull request

1. The pull request says which checks ran and what they printed. A match is a build that prints `MATCH`.
2. A new name has a row in `config/names.tsv` with evidence, and it says what the code does.
3. Comments follow [style.md](style.md): what it does, plain words, guesses marked `(assumed)`.
4. New raw offsets such as `*(s32 *)(p + 0x24)` use a field, or have a `KEPT` comment with the reason.
5. A type that two files use is in `include/`, once.
6. Odd behaviour is marked with `BUG:` and is in [original_bugs.md](../game/original_bugs.md), not repaired.
7. `FAKEMATCH` has a reason and a row in `config/fakematch.tsv`.
8. Credit and licence lines are unchanged.
9. Generated files were written by their tool. No game data, not even as text.
10. NTSC-U was built too, and the twins in `src/us/` got the same change.
