# Working on darling-corefoundation, Apple's CoreFoundation release with a GNUstep base layer

**[AGENTS.md](AGENTS.md) is the source of truth.** It carries the two rules checked in every
review here: the clean-room boundary (no disassembly, no decompilation, no reading machine code)
and the commit standard. Read it before changing anything.

Apple's CoreFoundation core with a GNUstep `base` Objective-C layer on top, built as the
`CoreFoundation` framework. Character data is linked in as blobs, not compiled from C.

The global guidance in `~/src/.claude/CLAUDE.md` also applies. This repository's own rules take
precedence where the two conflict.
