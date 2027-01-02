/* fenestra_ios.m - fenestra.h in iOS: scaena tota, strato Metal
 *
 * Una fenestra, tota area scaenae. Scaena et vita a lib/introitus_ios.m
 * veniunt (fenestra_ios.h). Coordinatae omnes in PUNCTIS, origo summa
 * sinistra; densitas pixelorum in contentsScale strati est (pictrix eam
 * legit), maxima FENESTRA_IOS_SCALA: III plena in telephono calorem
 * facit, oculus II vix distinguit.
 *
 * ANSA: ludus ansam suam tenet, ergo fenestra_perscrutari_eventus ansam
 * systematis breviter agit donec nihil restet. IN TERGO mandata
 * graphica vetita sunt (systema ea recusat, quod machinam amissam
 * simularet): pumpa tunc non redit donec scaena in frontem redeat.
 * Ante id ludus DEFOCUS semel accipit et quadrum unum agit: servare et
 * pausam ponere potest.
 *
 * TACTUS: digitus quisque mus cum botone sinistro est, 'indicator' I..X
 * (0 = mus verus), genus TACTUS. Tactus ABRUPTUS (nuntius systematis)
 * extra fenestram liberatur (-I, -I): bottones eum non accipiunt.
 */

#include "postulata_ios.h"   /* PRIMUM: ante capita UIKit */
#import <UIKit/UIKit.h>
#import <QuartzCore/CAMetalLayer.h>
#include <stdio.h>
#include <string.h>

#include "fenestra.h"
#include "fenestra_ios.h"
#include "eventus_cauda.h"

#define FENESTRA_IOS_SCALA    2.0
#define FENESTRA_IOS_DIGITI   X
#define FENESTRA_IOS_GYRI     CC      /* fontes per lectionem: finis */
#define FENESTRA_IOS_MOMENTUM 0.000002 /* non 0: observatores currant */
#define FENESTRA_IOS_TERGUM   0.25

@interface FenestraVisus : UIView
{
@public
    Fenestra* domina;
      vacuum* digiti[FENESTRA_IOS_DIGITI];   /* UITouch*, non retenti */
}
@end

@interface FenestraRector : UIViewController
@end

structura Fenestra {
      EventusCauda  cauda;
          UIWindow* fenestra_ui;
     FenestraVisus* visus;
    FenestraRector* rector;
               i32  latitudo;      /* puncta, ultima nuntiata */
               i32  altitudo;
               b32  visibilis;
};

/* status UNUS per processum: scaena una est (Info.plist) */
hic_manens UIWindowScene*  fenestra_scaena = nil;
hic_manens UIWindow*       fenestra_limen  = nil;
hic_manens FenestraIosVita fenestra_vita   = FENESTRA_IOS_INACTIVA;
hic_manens Fenestra*       fenestra_una    = NIHIL;

interior vacuum
_impellere (
           Fenestra* fenestra,
    constans Eventus* eventus)
{
    Eventus e = *eventus;

    si (e.tempus == ZEPHYRUM)
    {
        e.tempus = fenestra_tempus_ms();
    }
    si (e.genus == EVENTUS_MUS_MOTUS)
    {
        (vacuum)eventus_caudae_motum_impellere(&fenestra->cauda, &e);
    }
    alioquin
    {
        (vacuum)eventus_caudae_impellere(&fenestra->cauda, &e);
    }
}

interior vacuum
_genus_impellere (
           Fenestra* fenestra,
    eventus_genus_t  genus)
{
    Eventus eventus;

    memset(&eventus, ZEPHYRUM, magnitudo(eventus));
    eventus.genus = genus;
    _impellere(fenestra, &eventus);
}

@implementation FenestraVisus
+ (Class)layerClass {
    redde [CAMetalLayer class];
}

- (s32)digitum_quaerere:(vacuum*)tactus {
    s32 k;

    per (k = ZEPHYRUM; k < FENESTRA_IOS_DIGITI; k++)
    {
        si (digiti[k] == tactus)
        {
            redde k;
        }
    }
    redde -I;
}

- (void)tactus_impellere:(NSSet*)tactus genus:(eventus_genus_t)genus
    abrupti:(b32)abrupti {
    UITouch* unus;

    si (!domina)
    {
        redde;
    }
    per (unus in tactus)
    {
        Eventus eventus;
        CGPoint locus = [unus locationInView:self];
            s32 k     = [self digitum_quaerere:
                genus == EVENTUS_MUS_DEPRESSUS ? NIHIL : (vacuum*)unus];

        si (k < ZEPHYRUM)
        {
            perge;
        }
        digiti[k] = genus == EVENTUS_MUS_LIBERATUS ? NIHIL : (vacuum*)unus;
        memset(&eventus, ZEPHYRUM, magnitudo(eventus));
        eventus.genus = genus;
        eventus.datum.mus.x = abrupti ? -I : (s32)floor(locus.x);
        eventus.datum.mus.y = abrupti ? -I : (s32)floor(locus.y);
        eventus.datum.mus.botton          = MUS_SINISTER;
        eventus.datum.mus.indicator       = k + I;
        eventus.datum.mus.indicator_genus = EVENTUS_INDICATOR_TACTUS;
        eventus.datum.mus.pressio         = EVENTUS_PRESSIO_IGNOTA;
        _impellere(domina, &eventus);
    }
}

- (void)touchesBegan:(NSSet*)tactus withEvent:(UIEvent*)eventus_ui {
    (vacuum)eventus_ui;
    [self tactus_impellere:tactus genus:EVENTUS_MUS_DEPRESSUS
        abrupti:FALSUM];
}

- (void)touchesMoved:(NSSet*)tactus withEvent:(UIEvent*)eventus_ui {
    (vacuum)eventus_ui;
    [self tactus_impellere:tactus genus:EVENTUS_MUS_MOTUS abrupti:FALSUM];
}

- (void)touchesEnded:(NSSet*)tactus withEvent:(UIEvent*)eventus_ui {
    (vacuum)eventus_ui;
    [self tactus_impellere:tactus genus:EVENTUS_MUS_LIBERATUS
        abrupti:FALSUM];
}

- (void)touchesCancelled:(NSSet*)tactus withEvent:(UIEvent*)eventus_ui {
    (vacuum)eventus_ui;
    [self tactus_impellere:tactus genus:EVENTUS_MUS_LIBERATUS
        abrupti:VERUM];
}
@end

@implementation FenestraRector
- (BOOL)prefersStatusBarHidden {
    redde YES;
}

/* digitus prope marginem ludum regit, non systema: gestus systematis
 * bis poscitur */
- (UIRectEdge)preferredScreenEdgesDeferringSystemGestures {
    redde UIRectEdgeAll;
}
@end


    /* ==================================================
     * SCAENA (lib/introitus_ios.m)
     * ================================================== */

vacuum
fenestra_ios_scaenam_ponere (
    vacuum* scaena)
{
    fenestra_scaena = (UIWindowScene*)scaena;
}

vacuum
fenestra_ios_limen_ponere (
    vacuum)
{
    si (   !fenestra_scaena || fenestra_limen
        || ![[NSBundle mainBundle] pathForResource:@"Limen"
               ofType:@"storyboardc"])
    {
        redde;
    }
    fenestra_limen = [[UIWindow alloc]
        initWithWindowScene:fenestra_scaena];
    [fenestra_limen setWindowLevel:UIWindowLevelNormal + 1.0];
    [fenestra_limen setUserInteractionEnabled:NO];
    [fenestra_limen setRootViewController:[[UIStoryboard
        storyboardWithName:@"Limen" bundle:nil]
        instantiateInitialViewController]];
    [fenestra_limen setHidden:NO];
    [fenestra_limen layoutIfNeeded];
    /* ludus filum statim tenet: nunc mittitur, non in fine ansae */
    [CATransaction flush];
}

vacuum
fenestra_ios_limen_tollere (
    vacuum)
{
    si (!fenestra_limen)
    {
        redde;
    }
    [fenestra_limen setHidden:YES];
    [fenestra_limen release];
    fenestra_limen = nil;
}

vacuum
fenestra_ios_vitam_ponere (
    FenestraIosVita vita)
{
    b32 habuit = fenestra_vita == FENESTRA_IOS_ACTIVA;
    b32 habet  = vita == FENESTRA_IOS_ACTIVA;

    fenestra_vita = vita;
    si (fenestra_una && habuit != habet)
    {
        _genus_impellere(fenestra_una,
            habet ? EVENTUS_FOCUS : EVENTUS_DEFOCUS);
    }
}


    /* ==================================================
     * CREATIO
     * ================================================== */

interior vacuum
_mensuram_legere (
    constans Fenestra* fenestra,
                  i32* latitudo,
                  i32* altitudo)
{
    CGRect area = [fenestra->visus bounds];

    *latitudo  = (i32)(area.size.width + 0.5);
    *altitudo  = (i32)(area.size.height + 0.5);
}

Fenestra*
fenestra_creare (
                          Piscina* piscina,
    constans FenestraConfiguratio* configuratio)
{
    Fenestra* fenestra;
     CGFloat  scala;

    si (!piscina || !configuratio || !fenestra_scaena || fenestra_una)
    {
        redde NIHIL;
    }
    fenestra = (Fenestra*)piscina_allocare_ordinatum(piscina,
        magnitudo(Fenestra), VIII);
    si (!fenestra)
    {
        redde NIHIL;
    }
    memset(fenestra, ZEPHYRUM, magnitudo(Fenestra));
    eventus_caudam_initiare(&fenestra->cauda);
    @autoreleasepool {
        fenestra->fenestra_ui = [[UIWindow alloc]
            initWithWindowScene:fenestra_scaena];
        fenestra->rector  = [[FenestraRector alloc] init];
        fenestra->visus   = [[FenestraVisus alloc]
            initWithFrame:[fenestra->fenestra_ui bounds]];
        scala = [[fenestra_scaena screen] nativeScale];
        si (scala > FENESTRA_IOS_SCALA)
        {
            scala = FENESTRA_IOS_SCALA;
        }
        fenestra->visus->domina = fenestra;
        [fenestra->visus setMultipleTouchEnabled:YES];
        [fenestra->visus setBackgroundColor:[UIColor blackColor]];
        [fenestra->visus setContentScaleFactor:scala];
        [fenestra->rector setView:fenestra->visus];
        [fenestra->fenestra_ui setRootViewController:fenestra->rector];
        [fenestra->fenestra_ui setBackgroundColor:[UIColor blackColor]];
        [fenestra->fenestra_ui makeKeyAndVisible];
        [fenestra->fenestra_ui layoutIfNeeded];
    }
    fenestra->visibilis  = VERUM;
    fenestra_una         = fenestra;
    _mensuram_legere(fenestra, &fenestra->latitudo, &fenestra->altitudo);
    si (fenestra_vita == FENESTRA_IOS_ACTIVA)
    {
        _genus_impellere(fenestra, EVENTUS_FOCUS);
    }
    redde fenestra;
}

vacuum
fenestra_destruere (
    Fenestra* fenestra)
{
    si (!fenestra || !fenestra->fenestra_ui)
    {
        redde;
    }
    @autoreleasepool {
        fenestra->visus->domina = NIHIL;
        [fenestra->fenestra_ui setHidden:YES];
        [fenestra->fenestra_ui setRootViewController:nil];
        [fenestra->fenestra_ui release];
        [fenestra->rector release];
        [fenestra->visus release];
    }
    fenestra->fenestra_ui  = nil;
    fenestra->rector       = nil;
    fenestra->visus        = nil;
    fenestra->visibilis    = FALSUM;
    si (fenestra_una == fenestra)
    {
        fenestra_una = NIHIL;
    }
}


    /* ==================================================
     * EVENTUS
     * ================================================== */

b32
fenestra_debet_claudere (
    constans Fenestra* fenestra)
{
    (vacuum)fenestra;
    redde FALSUM;       /* iOS applicationem ipsum claudit */
}

/* Ansa systematis: fontes parati omnes. Redit statim cum scaena
 * activa esse desinit, ut ludus DEFOCUS videat antequam dormit. */
interior vacuum
_ansam_agere (
    Fenestra* fenestra,
         f64  mora)
{
    FenestraIosVita ante = fenestra_vita;
                i32 k;

    @autoreleasepool {
        per (k = ZEPHYRUM; k < FENESTRA_IOS_GYRI; k++)
        {
            si (CFRunLoopRunInMode(kCFRunLoopDefaultMode,
                    k == ZEPHYRUM ? mora : FENESTRA_IOS_MOMENTUM, true)
                != kCFRunLoopRunHandledSource)
            {
                frange;
            }
            si (ante == FENESTRA_IOS_ACTIVA && fenestra_vita != ante)
            {
                redde;
            }
        }
    }
    dum (fenestra_vita == FENESTRA_IOS_IN_TERGO)
    {
        @autoreleasepool {
            (vacuum)CFRunLoopRunInMode(kCFRunLoopDefaultMode,
                FENESTRA_IOS_TERGUM, true);
        }
    }
    (vacuum)fenestra;
}

interior vacuum
_pumpare (
    Fenestra* fenestra,
         f64  mora)
{
    i32 latitudo;
    i32 altitudo;

    si (!fenestra || !fenestra->visus)
    {
        redde;
    }
    eventus_cauda_lectio_incipit(&fenestra->cauda);
    _ansam_agere(fenestra, mora);
    _mensuram_legere(fenestra, &latitudo, &altitudo);
    si (latitudo != fenestra->latitudo || altitudo != fenestra->altitudo)
    {
        Eventus eventus;

        memset(&eventus, ZEPHYRUM, magnitudo(eventus));
        eventus.genus = EVENTUS_MUTARE_MAGNITUDINEM;
        eventus.datum.mutare_magnitudinem.latitudo  = latitudo;
        eventus.datum.mutare_magnitudinem.altitudo  = altitudo;
        _impellere(fenestra, &eventus);
        fenestra->latitudo  = latitudo;
        fenestra->altitudo  = altitudo;
    }
}

vacuum
fenestra_perscrutari_eventus (
    Fenestra* fenestra)
{
    _pumpare(fenestra, FENESTRA_IOS_MOMENTUM);
}

vacuum
fenestra_expectare_eventus (
    Fenestra* fenestra,
        Mora  ms_maximae)
{
    f64 mora = ms_maximae > ZEPHYRUM ? (f64)ms_maximae / 1000.0
        : FENESTRA_IOS_MOMENTUM;

    si (!fenestra)
    {
        (vacuum)CFRunLoopRunInMode(kCFRunLoopDefaultMode, mora, true);
        redde;
    }
    si (fenestra->cauda.numerus > ZEPHYRUM)
    {
        mora = FENESTRA_IOS_MOMENTUM;
    }
    _pumpare(fenestra, mora);
}

b32
fenestra_fossas_ponere (
    constans FenestraFossa* fossae,
                       i32  numerus)
{
    (vacuum)fossae;
    redde numerus == ZEPHYRUM;       /* fossae in iOS nondum sustinentur */
}

b32
fenestra_obtinere_eventus (
    Fenestra* fenestra,
     Eventus* eventus)
{
    redde fenestra && eventus
        && eventus_caudae_extrahere(&fenestra->cauda, eventus);
}


    /* ==================================================
     * PROPRIETATES: fenestra semper scaena tota est
     * ================================================== */

vacuum
fenestra_ponere_titulum (
              Fenestra* fenestra,
    constans character* titulus)
{
    (vacuum)fenestra;
    (vacuum)titulus;
}

vacuum
fenestra_obtinere_magnitudinem (
    constans Fenestra* fenestra,
                  i32* latitudo,
                  i32* altitudo)
{
    i32 l = ZEPHYRUM;
    i32 a = ZEPHYRUM;

    si (fenestra && fenestra->visus)
    {
        _mensuram_legere(fenestra, &l, &a);
    }
    si (latitudo) { *latitudo = l; }
    si (altitudo) { *altitudo = a; }
}

vacuum
fenestra_ponere_magnitudinem (
    Fenestra* fenestra,
         i32  latitudo,
         i32  altitudo)
{
    (vacuum)fenestra;
    (vacuum)latitudo;
    (vacuum)altitudo;
}

vacuum
fenestra_obtinere_positum (
    constans Fenestra* fenestra,
                  i32* x,
                  i32* y)
{
    (vacuum)fenestra;
    si (x) { *x = ZEPHYRUM; }
    si (y) { *y = ZEPHYRUM; }
}

vacuum
fenestra_ponere_positum (
    Fenestra* fenestra,
         i32  x,
         i32  y)
{
    (vacuum)fenestra;
    (vacuum)x;
    (vacuum)y;
}

vacuum
fenestra_monstrare (
    Fenestra* fenestra)
{
    si (fenestra && fenestra->fenestra_ui)
    {
        [fenestra->fenestra_ui setHidden:NO];
        fenestra->visibilis = VERUM;
    }
}

vacuum
fenestra_celare (
    Fenestra* fenestra)
{
    si (fenestra && fenestra->fenestra_ui)
    {
        [fenestra->fenestra_ui setHidden:YES];
        fenestra->visibilis = FALSUM;
    }
}

vacuum
fenestra_focus (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

b32
fenestra_est_visibilis (
    constans Fenestra* fenestra)
{
    redde fenestra && fenestra->visibilis;
}

b32
fenestra_habet_focus (
    constans Fenestra* fenestra)
{
    redde fenestra && fenestra->visibilis
        && fenestra_vita == FENESTRA_IOS_ACTIVA;
}

vacuum
fenestra_centrare (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

vacuum
fenestra_maximizare (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

b32
fenestra_spatium_utile (
    i32* x,
    i32* y,
    i32* latitudo,
    i32* altitudo)
{
    si (!fenestra_spatium_schirmi(latitudo, altitudo))
    {
        redde FALSUM;
    }
    si (x) { *x = ZEPHYRUM; }
    si (y) { *y = ZEPHYRUM; }
    redde VERUM;
}

b32
fenestra_spatium_schirmi (
    i32* latitudo,
    i32* altitudo)
{
    CGRect area;

    si (!fenestra_scaena)
    {
        redde FALSUM;
    }
    area = [[fenestra_scaena coordinateSpace] bounds];
    si (latitudo) { *latitudo = (i32)(area.size.width + 0.5); }
    si (altitudo) { *altitudo = (i32)(area.size.height + 0.5); }
    redde VERUM;
}

vacuum
fenestra_minuere (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

vacuum
fenestra_restituere (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

vacuum
fenestra_commutare_plenam_visionem (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

b32
fenestra_est_plena_visio (
    constans Fenestra* fenestra)
{
    redde fenestra != NIHIL;
}

vacuum
fenestra_occultare_cursorem (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

vacuum
fenestra_ostendere_cursorem (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

/* UIView* cuius stratum CAMetalLayer est */
vacuum*
fenestra_obtinere_tractationem_nativam (
    Fenestra* fenestra)
{
    redde fenestra ? (vacuum*)fenestra->visus : NIHIL;
}

i32
fenestra_numerus_nativus (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
    redde ZEPHYRUM;
}


    /* ==================================================
     * AGITATIO ET MENU: in iOS recusantur (FALSUM, non tacite)
     * ================================================== */

b32
fenestra_clavem_immittere (
              Fenestra* fenestra,
                   i32  codex,
                   i32  modificatores,
    constans character* characteres,
                   b32  depressa)
{
    (vacuum)fenestra;
    (vacuum)codex;
    (vacuum)modificatores;
    (vacuum)characteres;
    (vacuum)depressa;
    redde FALSUM;
}

vacuum
fenestra_clavem_capere (
    Fenestra* fenestra)
{
    (vacuum)fenestra;
}

b32
fenestra_claviarius (
                vacuum* datum,
    constans character* clavis)
{
    (vacuum)datum;
    (vacuum)clavis;
    redde FALSUM;
}

b32
fenestra_murem_immittere (
            Fenestra* fenestra,
    FenestraMusGenus  genus,
                 i32  x,
                 i32  y,
                 i32  modificatores)
{
    (vacuum)fenestra;
    (vacuum)genus;
    (vacuum)x;
    (vacuum)y;
    (vacuum)modificatores;
    redde FALSUM;
}

b32
fenestra_musarius (
                vacuum* datum,
    constans character* genus,
                   i32  x,
                   i32  y)
{
    (vacuum)datum;
    (vacuum)genus;
    (vacuum)x;
    (vacuum)y;
    redde FALSUM;
}

b32
fenestra_magnitudinator (
    vacuum* datum,
       i32  latitudo,
       i32  altitudo,
       i32* latitudo_facta,
       i32* altitudo_facta)
{
    (vacuum)latitudo;
    (vacuum)altitudo;
    fenestra_obtinere_magnitudinem((constans Fenestra*)datum,
        latitudo_facta, altitudo_facta);
    redde FALSUM;
}

b32
fenestra_menu_addere (
               Fenestra* fenestra,
     constans character* titulus,
     constans character* clavis,
                    i32  signum)
{
    (vacuum)fenestra;
    (vacuum)titulus;
    (vacuum)clavis;
    (vacuum)signum;
    redde FALSUM;
}

/* tabula datur quia ludus in ea scribit et per pictricem pingit; haec
 * fenestra ipsa pixela non praesentat */
TabulaPixelorum*
fenestra_creare_tabulam_pixelorum (
     Piscina* piscina,
    Fenestra* fenestra,
         i32  altitudo_fixa)
{
    TabulaPixelorum* tabula;
                i32  latitudo  = ZEPHYRUM;
                i32  altitudo  = ZEPHYRUM;

    fenestra_obtinere_magnitudinem(fenestra, &latitudo, &altitudo);
    si (altitudo == ZEPHYRUM || altitudo_fixa == ZEPHYRUM)
    {
        redde NIHIL;
    }
    tabula = (TabulaPixelorum*)piscina_allocare(piscina,
        magnitudo(TabulaPixelorum));
    si (!tabula)
    {
        redde NIHIL;
    }
    memset(tabula, ZEPHYRUM, magnitudo(*tabula));
    tabula->latitudo           = latitudo * altitudo_fixa / altitudo;
    tabula->altitudo           = altitudo_fixa;
    tabula->fenestra_latitudo  = latitudo;
    tabula->fenestra_altitudo  = altitudo;
    tabula->scala              = (f32)altitudo / (f32)altitudo_fixa;
    tabula->capacitas          = tabula->latitudo * tabula->altitudo;
    tabula->pixela             = (i32*)piscina_allocare(piscina,
        tabula->capacitas * magnitudo(i32));
    si (!tabula->pixela)
    {
        redde NIHIL;
    }
    memset(tabula->pixela, ZEPHYRUM, tabula->capacitas * magnitudo(i32));
    redde tabula;
}

vacuum
fenestra_praesentare_pixela (
           Fenestra* fenestra,
    TabulaPixelorum* tabula)
{
    (vacuum)fenestra;
    (vacuum)tabula;
}

vacuum
fenestra_nuntium_monstrare (
    constans character* titulus,
    constans character* textus)
{
    fprintf(stderr, "%s: %s\n", titulus ? titulus : "",
        textus ? textus : "");
}
