# Pull requests

> **PAL repository.** These pages come from rac3-uya-decomp, the US project this repository was made
> from (CREDITS.md). The workflow and the matching patterns apply unchanged; function addresses in
> examples are mostly the US ones, and flags here are per source file, never per function
> (docs/build/build-fidelity.md). The level code and the self-hosted progress job are not part of this
> repository yet.

## Batch your matches

Maintainers merge pull requests and refresh the reports by hand, once per round, so every extra
pull request costs real time and adds conflicts in the generated files. For match work, every
contributor and every agent follows these rules:

- **One open match pull request per contributor at a time.** While you work, keep adding commits to
  it instead of opening a new pull request for each small set of matches. Open a separate one only
  for unrelated work (a tool or docs change) or an urgent fix to a broken build.
- **Clustered commits.** Make one commit per cluster of related matches: a family of twins across
  levels, one source file, one level or one subsystem. For NTSC-U, aim for **10 or more functions
  per commit**, and gather small leftovers into one commit rather than committing them one at a
  time; a commit with a single function is right only when the function is large (1 KB or more)
  or needed a structural change, such as a file cut or a header change, that deserves its own
  review. For PAL, a commit with a single function is fine.
- **Prioritise clusters of 10+ in NTSC-U.** When choosing what to match next, prefer families and
  files where 10 or more functions can land together over scattered one-offs.
- **Ready for review: one PAL match, or about 20 NTSC-U functions.** About 100 PAL functions are
  left (2026-12-06), so a PAL pull request with a single checked match is fine. An NTSC-U pull
  request is ready at about 20 functions or more; a smaller one is fine when it finishes a family
  or a file, or fixes something.
- **Generated files once, in the last commit.** Regenerate the reports and maps in the pull
  request's final commit, not in every commit; they are where pull requests conflict most.
- Every commit still leaves the build and the checks green. The description lists the functions,
  grouped by commit.

## Before you open one

1. Fork the repo and work on a branch (`match/func_0039BEC0` or `match/vtable-isa-family`), not `master`. Start it from the current `master`.
   - The sources are `src/frontbin/*.c`. A branch that still edits `src/text.c` is from before the 2026-10-03 split and can't be merged as it is; see `docs/source_files.md` ("Migration notes") to carry it over.
   - `main`'s history was rewritten on 2026-10-03 (commit messages only). If your clone or fork is older, `git fetch` and `git reset --hard origin/main` (or re-clone) before branching, and rebase open branches onto the new `main`.
2. Run `python tests/check_repository.py` (every program, plus the no-game-data check) and `python tools/pr_check.py --target <program>` (it also compiles every file and slice). Both must pass.
3. Run the full build (`make.exe`, or `python3 tools/build.py`). It must end with `MATCH`.
4. Check `git status` for anything that shouldn't be there (below).

## What a PR contains

Usually just:

- `src/frontbin/*.c`: the new blocks, each replacing its `INCLUDE_ASM` line, inside `localdecomp:start/end` markers, in the file whose address range (`config/frontbin/src_files.txt`) contains the function. If a new block uses another file's prototype, run `python tools/split_text.py --refresh` (localdecomp does this when it saves); the changed "declarations from other files" section belongs in the PR too.
- `config/frontbin/text_parts.txt`: single-function overrides, only if a function needs non-default flags.
- `config/<program>/symbol_addrs_resolved.txt`: addresses for any new aliases.

Sometimes: tool fixes, docs, or new symbol names. Keep those in separate PRs from matches when they're large.

## Never include

- `frontbin.elf`, level overlays, disc images, or anything extracted or generated from them (level target objects, `frontbin_data.o`, `.bin` files).
- `build/`, `.localdecomp_work/`, scratch `.c` files, editor settings.
- Local path changes to the `Makefile` (your `TOOLBIN`).
- `Co-authored-by:` trailers for AI tools in commit messages. Remove them (`git commit --amend`, or an interactive rebase for older commits) before you push.

If you added one by accident, `git rm --cached <file>` and amend. If it was pushed, tell a maintainer: it has to be removed from history, not just deleted.

## PR description

The template asks for:

- Which functions are matched (names). All of them are plain C.
- Any flag overrides and why (for example "mixed gp/lui access, needs @ps2as").
- New aliases or typedef names.
- Patterns you discovered that others can reuse. If one is new, add it to [Matching patterns](Matching-Patterns) (`docs/wiki/Matching-Patterns.md` in the repo) in the same PR.

## Review checklist

Reviewers build every PR locally, since CI doesn't run on forks.

- [ ] `pr_check.py` prints `OK`; full build prints `MATCH`.
- [ ] No retail or generated files in the diff.
- [ ] Every new block is inside `localdecomp:start/end` markers, in the right file for its address, and its `INCLUDE_ASM` line is gone.
- [ ] The PR is based on the current `master` and doesn't touch `src/text.c`.
- [ ] No variable definitions: every global is `extern`.
- [ ] Typedefs and aliases have unique names; aliases are in `config/<program>/symbol_addrs_resolved.txt`.
- [ ] Flag overrides are single-function (two lines) and restore the range's flags after.
- [ ] No inline asm (except `.extern` size hints), `volatile`, `$gp` hacks, hand-written `#define` aliases or hardcoded addresses (`volatile` only on named hardware memory, or at the literal address of an EE hardware register `0x1000xxxx` or the scratchpad `0x70000000`: AGENTS.md).
- [ ] Code reads like source: sensible types, struct fields over raw offsets where the struct is known, no leftover debugging comments.

## Merging

Squash-merge, and check the squashed commit message before confirming: delete any `Co-authored-by:` lines for AI tools that GitHub copied from the branch's commits. A plain merge commit brings every branch commit, and its message, into `main`. Each merge to `main` triggers CI, which rebuilds with the maintainer's retail files and publishes the progress report.

## Updating the wiki

The wiki is generated from `docs/wiki/` in the repo, so doc changes go through PRs like code. Edit the page there. After merge, the wiki sync workflow (or a maintainer) copies it to the GitHub wiki.
