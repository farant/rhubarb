/* insomnia_macos.m - insomnia per NSProcessInfo (vide insomnia.h):
 * actio ab usore incepta et morae impatiens. LUDUS machinam otiosam
 * dormire sinit; SPECTACULUM schirmum accensum tenet. Systema actionem
 * cum processu solvit, etiam post ruinam */

/* capita systematis ANTE latina.h (vide energia_macos.m) */
#include "postulata_macos.h"   /* PRIMUM: ante capita Apple */
#import <Foundation/Foundation.h>

#include "insomnia.h"

hic_manens id<NSObject> ACTIO  = nil;
hic_manens i32          TENTUS = INSOMNIA_NULLA;

b32
insomnia_ponere (
    constans character* causa,
                   i32  gradus)
{
    si (gradus == TENTUS)
    {
        redde ACTIO != nil;
    }
    @autoreleasepool
    {
        id<NSObject> prior = ACTIO;

        ACTIO   = nil;
        TENTUS  = gradus;
        si (gradus != INSOMNIA_NULLA)
        {
            NSString* textus = [NSString stringWithUTF8String:
                causa ? causa : "ludus"];
            NSActivityOptions quae = gradus == INSOMNIA_SPECTACULUM
                ? (NSActivityUserInitiated | NSActivityLatencyCritical
                    | NSActivityIdleDisplaySleepDisabled)
                : (NSActivityUserInitiatedAllowingIdleSystemSleep
                    | NSActivityLatencyCritical);

            ACTIO = [[NSProcessInfo processInfo]
                beginActivityWithOptions:quae
                reason:textus ? textus : @"ludus"];
#if !__has_feature(objc_arc)
            [ACTIO retain];
#endif
        }
        si (prior)
        {
            [[NSProcessInfo processInfo] endActivity:prior];
#if !__has_feature(objc_arc)
            [prior release];
#endif
        }
    }
    redde ACTIO != nil;
}
