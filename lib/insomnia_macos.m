/* insomnia_macos.m - insomnia per NSProcessInfo (vide insomnia.h):
 * actio ab usore incepta et morae impatiens, quae machinam otiosam
 * dormire sinit. Systema actionem cum processu solvit, etiam post
 * ruinam */

/* capita systematis ANTE latina.h (vide energia_macos.m) */
#include "postulata_macos.h"   /* PRIMUM: ante capita Apple */
#import <Foundation/Foundation.h>

#include "insomnia.h"

hic_manens id<NSObject> ACTIO = nil;

b32
insomnia_ponere (
    constans character* causa,
                   b32  teneatur)
{
    si (teneatur == (ACTIO != nil))
    {
        redde teneatur;
    }
    @autoreleasepool
    {
        si (teneatur)
        {
            NSString* textus = [NSString stringWithUTF8String:
                causa ? causa : "ludus"];

            ACTIO = [[NSProcessInfo processInfo]
                beginActivityWithOptions:
                    NSActivityUserInitiatedAllowingIdleSystemSleep
                    | NSActivityLatencyCritical
                reason:textus ? textus : @"ludus"];
#if !__has_feature(objc_arc)
            [ACTIO retain];
#endif
        }
        alioquin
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

b32
insomnia_tenetur (
    vacuum)
{
    redde ACTIO != nil;
}
