# _CFStringCreateTaggedPointerString

Build `string-create-tagged-pointer-string.c` against CoreFoundation and run it under Darling. It checks the function's
open-source contract (swift-corelibs-foundation `CFString_Private.h`): ASCII and multi-byte UTF-8 bytes give an equal
string owned by the caller, empty input gives an empty string, and invalid UTF-8 or a negative length gives NULL.

Before the change the symbol does not exist (the test does not link); the Swift runtime calls it when it bridges a
String to NSString.
