// QUIRK test (inference tier) for -[NSCache setMinimumObjectCount:] (see the QUIRK note in NSCache.m): the value is stored and
// read back, and trimming by the count limit is unchanged by it. MRC.
#import <Foundation/Foundation.h>
#include <stdio.h>
#define printf(...) fprintf(stderr, __VA_ARGS__)

@interface NSCache (B13Min)
- (void)setMinimumObjectCount:(NSUInteger)count;
- (NSUInteger)minimumObjectCount;
@end

static int fails;
#define CHECK(c, ...) do { if (!(c)) { fails++; printf("FAIL line %d: ", __LINE__); printf(__VA_ARGS__); printf("\n"); } } while (0)

static int present(NSCache *c, int n) {
    int k = 0;
    for (int i = 0; i < n; i++) if ([c objectForKey:@(i)] != nil) k++;
    return k;
}

int main(void) {
    @autoreleasepool {
        NSCache *c = [[NSCache alloc] init];
        CHECK([c respondsToSelector:@selector(setMinimumObjectCount:)], "setMinimumObjectCount: missing");
        CHECK([c minimumObjectCount] == 0, "default minimum");
        [c setCountLimit:2];
        for (int i = 0; i < 10; i++) [c setObject:[NSString stringWithFormat:@"v%d", i] forKey:@(i)];
        int without = present(c, 10);
        CHECK(without <= 2, "default: %d objects remain with countLimit 2", without);
        [c removeAllObjects];

        [c setMinimumObjectCount:5];
        CHECK([c minimumObjectCount] == 5, "minimum stored");
        [c setMinimumObjectCount:0];
        CHECK([c minimumObjectCount] == 0, "minimum reset");
        [c setMinimumObjectCount:5];
        // stored only: trimming by the count limit is unchanged
        for (int i = 0; i < 10; i++) [c setObject:[NSString stringWithFormat:@"v%d", i] forKey:@(i)];
        int with = present(c, 10);
        CHECK(with <= 2, "trimming is unchanged by the stored minimum: %d objects remain with countLimit 2", with);
        [c release];
    }
    printf("%s fails=%d\n", fails ? "FAILED" : "PASSED", fails);
    return fails != 0;
}
