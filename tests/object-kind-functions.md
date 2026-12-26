# Object kind functions

Build object-kind-functions.m against Foundation and run it under Darling. It also runs on macOS.

Other frameworks ask what kind an object is with `_NSIsNSNumber`, `_NSIsNSString` and eleven more functions that CoreFoundation exports. Each one returns what the object answers to its own `isNSNumber__`, `isNSString__` and so on, so a proxy can forward the question. `_NSIsNSAttributedString` uses `isKindOfClass:`.

The test calls every function with 27 kinds of objects and with nil, and compares the answers with those of macOS 26. Before the change the functions are missing; after it all checks pass.
