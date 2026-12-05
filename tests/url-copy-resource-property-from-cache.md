# _CFURLCopyResourcePropertyForKeyFromCache

Build `url-copy-resource-property-from-cache.c` against CoreFoundation and run it under Darling. Per the function's
open-source declaration (swift-corelibs-foundation `CFURLPriv.h`) it never does I/O: a key that is not cached gives
false, and a key that `CFURLCopyResourcePropertyForKey` has read gives true and the same value, even after the file is gone.

Before the change the symbol is declared but not defined (the test does not link).
