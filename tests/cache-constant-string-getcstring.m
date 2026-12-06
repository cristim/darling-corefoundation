// mg-product-type.m: calling the shared-cache MobileGestalt product-type query from a plain program must not raise. The
// library compiles its own CFSTR constants (class object from its own image) and passes them to CFStringGetCString; every CF
// string function must treat such a constant string as the CF string it is. Smoke test only: in a plain program this passes
// without the fix too; the failing case (NSInvalidArgumentException "-[__NSCFConstantString _getCString:maxLength:encoding:]:
// unrecognized selector") is the app launch path, where two CoreFoundations are bound in one process. MRC.
#import <Foundation/Foundation.h>
#include <dlfcn.h>
#include <stdio.h>
#define printf(...) fprintf(stderr, __VA_ARGS__)

int main(void) {
    @autoreleasepool {
        void *h = dlopen("/usr/lib/libMobileGestalt.dylib", RTLD_NOW);
        if (!h) { printf("FAIL dlopen: %s\n", dlerror()); return 1; }
        long (*productType)(void) = (long (*)(void))dlsym(h, "MGGetProductType");
        if (!productType) { printf("FAIL no MGGetProductType\n"); return 1; }
        int ok = 1;
        @try { long t = productType(); printf("MGGetProductType returned %ld\n", t); }
        @catch (NSException *e) { ok = 0; printf("FAIL raised %s: %s\n", [[e name] UTF8String], [[e reason] UTF8String]); }
        printf("%s\n", ok ? "PASSED" : "FAILED");
        return !ok;
    }
}
