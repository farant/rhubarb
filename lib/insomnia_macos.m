/* insomnia_macos.m - insomnia per NSProcessInfo (vide insomnia.h):
 * actio ab usore incepta et morae impatiens; machinam ipsam dormire
 * adhuc licet cum usor iubet */

/* capita systematis ANTE latina.h (vide energia_macos.m) */
#include "postulata_macos.h"   /* PRIMUM: ante capita Apple */
#import <Foundation/Foundation.h>

#include "insomnia.h"

hic_manens id<NSObject> ACTIO = nil;

b32
insomnia_ponere (
    constans character* causa,
                   b32  tenenda)
{
    @autoreleasepool
    {
        si (tenenda && !ACTIO)
        {
            NSString* textus = [NSString stringWithUTF8String:
                causa ? causa : "ludus"];

            ACTIO = [[NSProcessInfo processInfo]
                beginActivityWithOptions:
                    (NSActivityUserInitiatedAllowingIdleSystemSleep
                        | NSActivityLatencyCritical)
                reason:textus ? textus : @"ludus"];
#if !__has_feature(objc_arc)
            [ACTIO retain];
#endif
        }
        alioquin si (!tenenda && ACTIO)
        {
            [[NSProcessInfo processInfo] endActivity:ACTIO];
#if !__has_feature(objc_arc)
            [ACTIO release];
#endif
            ACTIO = nil;
        }
    }
    redde ACTIO != nil;
}
