/* fourier.h - TRANSFORMATIO FOURIER: spectrum exemplorum realium
 * (spec project-specs/auris-spec.md II, D5; planum
 * project-specs/auris-plan.md T1-T2).
 *
 * QUID: transformatio velox (FFT) exemplorum REALIUM longitudinis
 * potentiae duorum, fenestrae, et cursus brevis temporis (STFT) super
 * exempla intercalata. Prima domus transformatio; auris (analysis
 * soni) eam consumit, postea cola, altitudo, officina soni.
 *
 * CUR REALIS: sonus realis est. Spectrum signi realis symmetricum est
 * (X[N-k] = X[k] coniugatum), ergo N exempla realia N/2+1 receptacula
 * (bins) dant - dimidium laboris transformationis complexae.
 *
 * UNITATES: receptacula et exempla, NON Hz. Receptaculum k frequentiam
 * k * frequentia / N habet - conversio in auris vivit, non hic.
 * Bibliotheca de sono nihil scit.
 *
 * CONSILIUM: tabula rotationum (twiddles) et ordo bitorum semel per
 * longitudinem computantur (fourier_consilium_creare, ex piscina),
 * deinde transformationes quotlibet sine allocatione. Status
 * universalis nullus.
 *
 * MENSURA (scala): fourier_directa NON scalat - X[k] = summa
 * x[n] e^(-2 pi i k n / N), lex mathematica. fourier_inversa per 1/N
 * scalat, ergo inversa(directa(x)) = x. CURSUS autem amplitudines
 * scalat ut sinus plenae scalae (amplitudo 1.0) in medio receptaculi
 * 1.0 legatur SUB QUALIBET FENESTRA: x 2/(N lucrum_coherens), DC et
 * Nyquist x 1/(N lucrum_coherens). Sic 0 dBFS = 0 dB, fenestra non
 * refert - auris dBFS veros scribit.
 *
 * FENESTRA: RECTA (pondera 1) et HANN (periodica: 0.5 - 0.5
 * cos(2 pi n / N)). Lucrum coherens = media ponderum (Hann 0.5);
 * latitudo strepitus in receptaculis = N summa w^2 / (summa w)^2
 * (Hann 1.5) - auris eam ad energiam strepitus per bandam adhibet.
 *
 * CURSUS: tabulae longitudinis N passu P super exempla. Tabula t ab
 * exemplo t*P incipit (prima ab 0); tabulae fiunt dum initium <
 * quadra, cauda zephyris impletur. Tabula = MEDIA canalium (stereo:
 * (L+R)/2), fenestrata. Allocatio tota in fourier_cursum_parare;
 * fourier_cursus_proximus nihil allocat.
 *
 * USUS:
 *   FourierConsilium* c = fourier_consilium_creare(MMXLVIII, piscina);
 *   fourier_directa(c, x, re, im);          re, im: N/2+1 f32
 *
 *   FourierCursus k;
 *   constans f32* a;
 *   s32 initium;
 *   si (fourier_cursum_parare(&k, exempla, quadra, II, MMXLVIII, DXII,
 *                             FOURIER_FENESTRA_HANN, piscina))
 *       dum (fourier_cursus_proximus(&k, &a, &initium))
 *           ... a[0..N/2] amplitudines, 1.0 = plena scala ...
 */
/* <aedilis corpus="lib/fourier.c"/> */
#ifndef FOURIER_H
#define FOURIER_H

#include "latina.h"
#include "piscina.h"

/* longitudo transformationis: potentia duorum intra hos fines */
#define FOURIER_LONGITUDO_MINIMA  II
#define FOURIER_LONGITUDO_MAXIMA  65536


/* ==================================================
 * CONSILIUM - transformatio unius longitudinis
 * ================================================== */

nomen structura FourierConsilium FourierConsilium;

/* longitudo N potentia duorum, FOURIER_LONGITUDO_MINIMA..MAXIMA;
 * aliter (aut memoria deest) NIHIL */
FourierConsilium*
fourier_consilium_creare (
         i32  longitudo,
     Piscina* piscina);

i32
fourier_longitudo (
    constans FourierConsilium* consilium);

/* x[0..N-1] realia -> re, im [0..N/2] (N/2+1 receptacula), sine
 * scala. x, re, im non superponuntur. */
vacuum
fourier_directa (
    constans FourierConsilium* consilium,
                 constans f32* x,
                          f32* re,
                          f32* im);

/* re, im [0..N/2] -> x[0..N-1], scala 1/N (iter rotundum exactum);
 * im[0] et im[N/2] neglecta (signum reale) */
vacuum
fourier_inversa (
    constans FourierConsilium* consilium,
                 constans f32* re,
                 constans f32* im,
                          f32* x);


/* ==================================================
 * FENESTRA
 * ================================================== */

nomen enumeratio {
    FOURIER_FENESTRA_RECTA = ZEPHYRUM,  /* pondera 1 */
    FOURIER_FENESTRA_HANN               /* periodica, ordinaria */
} FourierFenestraGenus;

nomen structura {
    FourierFenestraGenus  genus;
                     f32* pondera;             /* [0..N-1] */
                     i32  longitudo;
                     f32  lucrum_coherens;     /* media ponderum */
                     f32  latitudo_strepitus;  /* in receptaculis */
} FourierFenestra;

/* FALSUM: longitudo 0 aut memoria deest */
b32
fourier_fenestram_parare (
         FourierFenestra* fenestra,
    FourierFenestraGenus  genus,
                     i32  longitudo,
                 Piscina* piscina);


/* ==================================================
 * CURSUS - transformatio brevis temporis super exempla intercalata
 * ================================================== */

/* Structura publica (vocans eam tenet), campi soli lectioni; per
 * fourier_cursum_parare impletur. */
nomen structura {
    constans FourierConsilium* consilium;
              FourierFenestra  fenestra;
                 constans f32* exempla;      /* intercalata */
                          i32  quadra;       /* exempla per canalem */
                          i32  canales;
                          i32  passus;
                          i32  numerus;      /* tabulae omnes */
                          i32  proxima;      /* index proximae */
                          f32* tabula;       /* [N] media fenestrata */
                          f32* re;           /* [N/2+1] */
                          f32* im;           /* [N/2+1] */
                          f32* amplitudines; /* [N/2+1] scalatae */
} FourierCursus;

/* longitudo potentia duorum (ut consilium), passus >= 1, canales >= 1.
 * quadra 0 licet (numerus 0). FALSUM: argumenta mala aut memoria
 * deest. */
b32
fourier_cursum_parare (
           FourierCursus* cursus,
            constans f32* exempla,
                     i32  quadra,
                     i32  canales,
                     i32  longitudo,
                     i32  passus,
    FourierFenestraGenus  genus,
                 Piscina* piscina);

/* tabula proxima: *amplitudines = cursus->amplitudines (N/2+1,
 * plena scala = 1.0), *initium = exemplum primum tabulae. FALSUM
 * cum tabulae desunt (nihil scriptum). */
b32
fourier_cursus_proximus (
     FourierCursus*  cursus,
      constans f32** amplitudines,
               s32*  initium);

/* tabulae quas cursus dabit: ceil(quadra / passus); 0 si quadra 0 */
i32
fourier_cursus_numerus (
    constans FourierCursus* cursus);

#endif /* FOURIER_H */
