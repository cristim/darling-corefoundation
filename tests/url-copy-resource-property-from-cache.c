// Run linked against the candidate CoreFoundation runtime.
// QUIRK test for _CFURLCopyResourcePropertyForKeyFromCache (see the QUIRK note at its definition in NSURL.m): per its
// open-source declaration (swift-corelibs-foundation CFURLPriv.h) it never does I/O; it returns false for a value that is
// not cached, and true with the value (Copy rule) once CFURLCopyResourcePropertyForKey has cached it, including a cached
// "not available" (true with NULL).
#include <CoreFoundation/CoreFoundation.h>
#include <assert.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

extern Boolean _CFURLCopyResourcePropertyForKeyFromCache(CFURLRef url, CFStringRef key, void *cfTypeRefValue);

int main(void) {
    char dir[] = "/tmp/cfurl-from-cache-XXXXXX";
    assert(mkdtemp(dir) != NULL);
    CFURLRef url = CFURLCreateFromFileSystemRepresentation(kCFAllocatorDefault, (const UInt8 *)dir, (CFIndex)strlen(dir), true);

    CFTypeRef value = (CFTypeRef)1;
    assert(!_CFURLCopyResourcePropertyForKeyFromCache(url, kCFURLIsDirectoryKey, &value));
    assert(value == NULL);

    CFTypeRef computed = NULL;
    assert(CFURLCopyResourcePropertyForKey(url, kCFURLIsDirectoryKey, &computed, NULL));
    assert(computed == kCFBooleanTrue);
    CFRelease(computed);

    // removing the directory must not change the cached answer: the call does no I/O
    assert(rmdir(dir) == 0);
    assert(_CFURLCopyResourcePropertyForKeyFromCache(url, kCFURLIsDirectoryKey, &value));
    assert(value == kCFBooleanTrue);
    CFRelease(value);

    // another key of the same URL is still not cached
    assert(!_CFURLCopyResourcePropertyForKeyFromCache(url, kCFURLFileSizeKey, &value));
    assert(value == NULL);

    // a NULL out pointer is allowed
    assert(_CFURLCopyResourcePropertyForKeyFromCache(url, kCFURLIsDirectoryKey, NULL));

    CFRelease(url);
    puts("PASS: _CFURLCopyResourcePropertyForKeyFromCache answers only from the URL's resource cache");
    return 0;
}
