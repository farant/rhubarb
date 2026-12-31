/*
 * schistus.h - familia schisti: copia parametrorum communis
 * (genitor.h: GenitorFamilia) et campus laminarum
 *
 * Schistus STRUES LAMINARUM est quae omnes eodem inclinantur; ea
 * inclinatio formam totam regit, ut spatia iuncturarum granitum
 * (granitum.h). Numeri documenti Frani "Schist asset generation":
 * 3.1.2 inclinatio, 3.1.4 fasciculus, 3.4 iuncturae.
 *
 * FASCICULUS laminae sunt quae simul haerent et simul franguntur:
 * is FORMA est; laminae singulae textura erunt (11.3.2).
 *
 * AXES petrae (dextrorsum, y sursum), e directione et inclinatione:
 *
 *     directio   iacens, secundum laminas (0 ad -z, dextrorsum
 *                crescit)
 *     ascensus   in lamina, recta sursum
 *     normalis   laminae perpendicularis, sursum versa; ad latus
 *                dextrum directionis nutat (illuc laminae descendunt)
 *
 * Fasciculus 'index' inter locos index et index + I secundum
 * normalem iacet. Loci ex ratione integra (fixus.h): idem campus
 * omni generi rerum huius petrae.
 */

#ifndef SCHISTUS_H
#define SCHISTUS_H

/* <aedilis corpus="lib/schistus.c"/> */

#include "latina.h"
#include "genitor.h"
#include "stereometria.h"

#define SCHISTUS_PEDES_PER_UNITATEM  2.0f

/* parametra familiae, ordine tabulae */
#define SCHISTUS_INCLINATIO     ZEPHYRUM  /* 3.1.2, gradus */
#define SCHISTUS_DIRECTIO       I         /* 3.1.1, gradus */
#define SCHISTUS_FASCICULUS     II        /* 3.1.4, pedes */
#define SCHISTUS_VARIATIO       III       /* 10.1.5 */
#define SCHISTUS_SPATIUM        IV        /* 3.4.2, pedes */
#define SCHISTUS_UNDA_ALTA      V         /* 3.1.5, pollices */
#define SCHISTUS_UNDA_LONGA     VI        /* 3.1.6, pedes */
#define SCHISTUS_TONUS          VII       /* 2.2, canus */
#define SCHISTUS_STRIAE         VIII      /* 8.1.2 */
#define SCHISTUS_STRIA_CRASSA   IX        /* pollices */
#define SCHISTUS_OBSCURITAS     X         /* 10.2.1 */
#define SCHISTUS_NITOR          XI        /* 8.1.1, 2.3.1 */
#define SCHISTUS_PARAMETRA      XII

/* derivata */
#define SCHISTUS_DERIVATUM_REGIMEN  ZEPHYRUM  /* 3.3: 0 planum, I
                                               * inclinatum, II
                                               * arduum */
#define SCHISTUS_DERIVATA           I

externus constans GenitorFamilia SCHISTUS_FAMILIA;

nomen structura {
    StereometriaVector directio;
    StereometriaVector ascensus;
    StereometriaVector normalis;
                   f32 sinus;       /* inclinationis */
                   f32 cosinus;
                   f32 fasciculus;  /* unitates mundi */
                   f32 spatium;     /* unitates mundi */
                   f32 variatio;    /* [0, 1] */
} SchistusCampus;

/* pedes documenti in unitates mundi */
f32
schistus_unitates (
    f32 pedes);

/* color canus petrae ex SCHISTUS_TONUS: sRGB 0 .. 255. Argumenta
 * NIHIL: nihil fit */
vacuum
schistus_color (
    constans f32* valores,
             f32  color[III]);

/*
 * schistus_campum_parare - campum ex parametris familiae
 *
 * @valores: SCHISTUS_PARAMETRA valores (extra fines coguntur)
 *
 * Redde: FALSUM si argumenta NIHIL
 */
b32
schistus_campum_parare (
      constans f32* valores,
    SchistusCampus* exitus);

/* locus fasciculi 'index' (faciei imae) secundum normalem, in
 * unitatibus mundi; cum indice semper crescit. NIHIL: 0 */
f32
schistus_fasciculi_locus (
    constans SchistusCampus* campus,
                        s32  index);

/*
 * schistus_iuncturae_locus - ubi iunctura 'index' fasciculum secet,
 * secundum directionem. Quisque fasciculus iuncturas SUAS habet
 * (3.4.3: iunctura in margine fasciculi desinit); cum indice
 * crescit. NIHIL: 0
 */
f32
schistus_iuncturae_locus (
    constans SchistusCampus* campus,
                        s32  fasciculus,
                        s32  index);

#endif /* SCHISTUS_H */
