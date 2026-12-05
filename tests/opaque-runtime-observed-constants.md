# Opaque run-time-observed constants

Build `opaque-runtime-observed-constants.c` against CoreFoundation and run it under Darling. The string constants at the end
of `CFURLConstants.c` (inference tier: names only, observed as shared-cache exports at run time) exist, are non-empty and
are distinct. Before the change the symbols do not exist (the test does not link).
