// Run linked against the candidate CoreFoundation runtime.
// QUIRK test for _CFStringCreateTaggedPointerString (see the QUIRK note at its definition in CFString.c): the open-source
// declaration (swift-corelibs-foundation CFString_Private.h) returns a CFStringRef or NULL for UTF-8 bytes. ASCII and
// multi-byte UTF-8 give an equal immutable string owned by the caller, empty input gives an empty string, and bytes that
// are not valid UTF-8 (or a negative length) give NULL.
#include <CoreFoundation/CoreFoundation.h>
#include <assert.h>
#include <stdio.h>
#include <string.h>

extern CFStringRef _CFStringCreateTaggedPointerString(const uint8_t *bytes, CFIndex numBytes);

static void expectEqual(const char *utf8)
{
    CFStringRef s = _CFStringCreateTaggedPointerString((const uint8_t *)utf8, (CFIndex)strlen(utf8));
    assert(s != NULL);
    CFStringRef expected = CFStringCreateWithCString(kCFAllocatorDefault, utf8, kCFStringEncodingUTF8);
    assert(CFEqual(s, expected));
    assert(CFGetRetainCount(s) >= 1);
    CFRelease(expected);
    CFRelease(s);
}

int main(void) {
    expectEqual("Domain");
    expectEqual("caf\xc3\xa9 \xe2\x82\xac \xf0\x9f\x98\x80");   // e-acute, euro sign, an emoji (4-byte sequence)

    CFStringRef empty = _CFStringCreateTaggedPointerString((const uint8_t *)"", 0);
    assert(empty != NULL && CFStringGetLength(empty) == 0);
    CFRelease(empty);

    static const uint8_t invalid[] = { 'a', 0xc3, 0x28, 'b' };   // a lead byte followed by a non-continuation byte
    assert(_CFStringCreateTaggedPointerString(invalid, sizeof(invalid)) == NULL);
    static const uint8_t truncated[] = { 0xe2, 0x82 };            // a 3-byte sequence cut short
    assert(_CFStringCreateTaggedPointerString(truncated, sizeof(truncated)) == NULL);
    assert(_CFStringCreateTaggedPointerString((const uint8_t *)"x", -1) == NULL);

    puts("PASS: _CFStringCreateTaggedPointerString returns an equal string, an empty string, or NULL for invalid UTF-8");
    return 0;
}
