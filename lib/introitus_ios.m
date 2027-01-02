/* introitus_ios.m - introitus ludi in iOS (vide introitus.h)
 *
 * Ludus in filo PRINCIPALI currit, intra revocationem horologii ansae
 * systematis: fenestra_perscrutari_eventus ansam iterum breviter agit.
 * Filum alterum vitatur: UIKit filum principale poscit, et ludus seris
 * non eget. Functio per performSelector vocatur, non per caudam
 * principalem: intra hanc cauda ipsa non exhauriretur.
 */

#include "postulata_ios.h"   /* PRIMUM: ante capita UIKit */
#import <UIKit/UIKit.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "introitus.h"
#include "bibliotheca_rerum.h"
#include "fenestra_ios.h"

hic_manens IntroitusFunctio introitus_functio = NIHIL;
hic_manens integer          introitus_argc    = ZEPHYRUM;
hic_manens character**      introitus_argv    = NIHIL;
hic_manens b32              introitus_coepit  = FALSUM;

/* directorium systematis, creatum si deest; nil si non potest */
interior NSString*
_sedem_parare (
    NSSearchPathDirectory genus)
{
    NSString* via = [NSSearchPathForDirectoriesInDomains(genus,
        NSUserDomainMask, YES) firstObject];

    si (!via || ![[NSFileManager defaultManager]
        createDirectoryAtPath:via withIntermediateDirectories:YES
        attributes:nil error:NULL])
    {
        redde nil;
    }
    redde via;
}

/* res quas ludus ipsas aperit ut scribat (volumen SQLite acta iuxta se
 * ponit): in telephono applicatio ipsa SOLUM LEGITUR. Ergo "copia" in
 * Caches/res exscribitur, collectiones ceterae ex "res" ibi per nexum
 * apparent; collectio una aut tota in "copia" est aut tota in "res".
 * Simulator hoc vitium non ostendit: applicatio ibi scribi potest.
 * Redde: radicem rerum; nil si exscribi non potest */
interior NSString*
_copiam_ponere (
    NSString* fasces,
    NSString* res)
{
    NSFileManager* plagulae  = [NSFileManager defaultManager];
         NSString* copia     = [fasces
        stringByAppendingPathComponent:@"copia"];
     NSDictionary* potestates;
         NSString* radix;
         NSString* titulus;

    si (![plagulae fileExistsAtPath:copia])
    {
        redde res;
    }
    radix = [_sedem_parare(NSCachesDirectory)
        stringByAppendingPathComponent:@"res"];
    si (!radix)
    {
        redde nil;
    }
    (vacuum)[plagulae removeItemAtPath:radix error:NULL];
    si (![plagulae copyItemAtPath:copia toPath:radix error:NULL])
    {
        redde nil;
    }
    /* potestates fontis cum copia veniunt */
    potestates = [NSDictionary dictionaryWithObject:
        [NSNumber numberWithInt:0755] forKey:NSFilePosixPermissions];
    (vacuum)[plagulae setAttributes:potestates ofItemAtPath:radix
        error:NULL];
    per (titulus in [plagulae subpathsAtPath:radix])
    {
        (vacuum)[plagulae setAttributes:potestates
            ofItemAtPath:[radix stringByAppendingPathComponent:titulus]
            error:NULL];
    }
    per (titulus in [plagulae contentsOfDirectoryAtPath:res error:NULL])
    {
        si (![plagulae createSymbolicLinkAtPath:[radix
                stringByAppendingPathComponent:titulus]
            withDestinationPath:[res
                stringByAppendingPathComponent:titulus] error:NULL])
        {
            redde nil;
        }
    }
    redde radix;
}

/* res in applicatione (tools/ios/ludi): "res" radix bibliothecae rerum
 * est; quidquid in "radix" iacet per nexum in directorio currente
 * apparet. Nexus quoque initio renovatur: via applicationis cum
 * institutione nova mutatur */
interior b32
_res_ponere (
    NSString* sedes)
{
    NSFileManager* plagulae  = [NSFileManager defaultManager];
         NSString* fasces    = [[NSBundle mainBundle] resourcePath];
         NSString* res       = [fasces
        stringByAppendingPathComponent:@"res"];
         NSString* radix     = [fasces
        stringByAppendingPathComponent:@"radix"];
         NSString* titulus;

    res = _copiam_ponere(fasces, res);
    si (!res)
    {
        redde FALSUM;
    }
    si (   [plagulae fileExistsAtPath:res]
        && setenv(BIBLIOTHECA_RERUM_AMBITUS,
            [res fileSystemRepresentation], ZEPHYRUM) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (titulus in [plagulae contentsOfDirectoryAtPath:radix
        error:NULL])
    {
        NSString* nexus = [sedes
            stringByAppendingPathComponent:titulus];

        /* unlink directorium verum numquam delet */
        (vacuum)unlink([nexus fileSystemRepresentation]);
        si (![plagulae createSymbolicLinkAtPath:nexus
            withDestinationPath:[radix
                stringByAppendingPathComponent:titulus] error:NULL])
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* applicatio tacta terminale non habet: causa exitus in plagula manet */
interior vacuum
_errores_dirigere (
    vacuum)
{
    si (introitus_argv && !isatty(STDERR_FILENO)
        && freopen("nuntii.txt", "w", stderr))
    {
        (vacuum)setvbuf(stderr, NIHIL, _IONBF, ZEPHYRUM);
    }
}

interior b32
_sedes_ponere (
    vacuum)
{
    NSString* servata = _sedem_parare(NSApplicationSupportDirectory);

    redde servata
        && setenv("HOME", [servata fileSystemRepresentation], I)
            == ZEPHYRUM
        && chdir([servata fileSystemRepresentation]) == ZEPHYRUM
        && _res_ponere(servata);
}

/* applicatio tacta argumenta nulla habet: ea quae Info.plist dat */
interior vacuum
_argumenta_ponere (
      integer   argc,
    character** argv)
{
       NSArray* data = [[NSBundle mainBundle]
        objectForInfoDictionaryKey:@"IntroitusArgumenta"];
    NSUInteger  k;

    introitus_argc  = argc;
    introitus_argv  = argv;
    si (argc > I || [data count] == ZEPHYRUM)
    {
        redde;
    }
    introitus_argv = (character**)calloc((size_t)[data count] + II,
        magnitudo(character*));
    si (!introitus_argv)
    {
        introitus_argv = argv;
        redde;
    }
    introitus_argv[ZEPHYRUM] = argv[ZEPHYRUM];
    per (k = ZEPHYRUM; k < [data count]; k++)
    {
        introitus_argv[k + I] = strdup([[data objectAtIndex:k]
            UTF8String]);
    }
    introitus_argc = (integer)[data count] + I;
}

@interface IntroitusScaena : UIResponder <UIWindowSceneDelegate>
@property (retain, nonatomic) UIWindow* window;
@end

@implementation IntroitusScaena
@synthesize window;

- (void)ludum_currere {
    integer exitus;

    exitus = introitus_functio(introitus_argc, introitus_argv);
    (vacuum)fflush(stdout);
    (vacuum)fflush(stderr);
    exit(exitus);
}

- (void)scene:(UIScene*)scaena
    willConnectToSession:(UISceneSession*)sessio
                 options:(UISceneConnectionOptions*)optiones {
    (vacuum)sessio;
    (vacuum)optiones;
    si ([scaena isKindOfClass:[UIWindowScene class]])
    {
        fenestra_ios_scaenam_ponere((vacuum*)scaena);
        si (!introitus_coepit)
        {
            fenestra_ios_limen_ponere();
        }
    }
}

/* scaena activa prima: mensura fenestrae iam nota est */
- (void)sceneDidBecomeActive:(UIScene*)scaena {
    (vacuum)scaena;
    fenestra_ios_vitam_ponere(FENESTRA_IOS_ACTIVA);
    si (!introitus_coepit)
    {
        introitus_coepit = VERUM;
        [self performSelector:@selector(ludum_currere) withObject:nil
            afterDelay:0.0];
    }
}

- (void)sceneWillResignActive:(UIScene*)scaena {
    (vacuum)scaena;
    fenestra_ios_vitam_ponere(FENESTRA_IOS_INACTIVA);
}

- (void)sceneDidEnterBackground:(UIScene*)scaena {
    (vacuum)scaena;
    fenestra_ios_vitam_ponere(FENESTRA_IOS_IN_TERGO);
}

- (void)sceneWillEnterForeground:(UIScene*)scaena {
    (vacuum)scaena;
    fenestra_ios_vitam_ponere(FENESTRA_IOS_INACTIVA);
}

- (void)sceneDidDisconnect:(UIScene*)scaena {
    (vacuum)scaena;
    fenestra_ios_scaenam_ponere(NIHIL);
}
@end

@interface IntroitusDelegatus : UIResponder <UIApplicationDelegate>
@end

@implementation IntroitusDelegatus
- (BOOL)application:(UIApplication*)applicatio
    didFinishLaunchingWithOptions:(NSDictionary*)optiones {
    (vacuum)applicatio;
    (vacuum)optiones;
    redde YES;
}
@end

integer
introitus_currere (
             integer   argc,
           character** argv,
    IntroitusFunctio   functio)
{
    (vacuum)setvbuf(stdout, NIHIL, _IOLBF, BUFSIZ);
    introitus_functio = functio;
    @autoreleasepool {
        _argumenta_ponere(argc, argv);
        si (!_sedes_ponere())
        {
            fprintf(stderr, "introitus: sedes applicationis desunt\n");
            redde I;
        }
        si (argc == I)
        {
            _errores_dirigere();
        }
        redde UIApplicationMain(argc, argv, nil,
            NSStringFromClass([IntroitusDelegatus class]));
    }
}
