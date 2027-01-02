/* terrenum_petra.h - QUAE PETRA ubique iacet: granitum aut schistus
 *
 * Functio pura loci mundi (ut terrenum.h): tesserae vicinae eandem
 * petram vident. In quoque puncto petra UNA est, numquam mixta
 * (documentum Frani 9.2.1): confinium linea acuta est. Prope
 * confinium VENAE graniti schistum secant, tenuiores quo longius a
 * granito (9.2.2).
 *
 * Schistus unam INCLINATIONEM per totam regionem habet: rupes ergo
 * vultum suum ex eo accipit quo spectat (planum leve, gradus, striae
 * obliquae), sine ullo iudicio proprio.
 */
/* <aedilis corpus="lib/terrenum_petra.c"/> */
#ifndef TERRENUM_PETRA_H
#define TERRENUM_PETRA_H

#include "latina.h"
#include "granitum_iuncturae.h"
#include "stereometria.h"
#include "terrenum.h"

nomen structura {
    i32 semen;
    f32 inclinatio;   /* gradus, 5 .. 85 */
    f32 directio;     /* gradus: quo laminae cadunt, 0 = +x, 90 = +z */
    f32 schistus;     /* 0 .. 1: quota pars terrae schistus sit */
    f32 unda;         /* latitudo arearum petrae, in unitatibus */
    f32 venae;        /* 0 .. 1: densitas venarum prope confinium */
    f32 zona;         /* quousque venae a granito perveniant */
    /* TABULA petrae alibi facta (ut insula, orbis_insula.h): distantia
     * signata in unitatibus, supra 0 schistus. Pro formula TOTA valet
     * (schistus, unda, altitudo puncti neglegitur); NIHIL: formula.
     * Pura sit, datum vivat et maneat dum regio vivit */
    TerrenumFormaAltitudo  tabula;
          constans vacuum* tabulae_datum;
    /* cum tabula: PETRA ALIENA super schistum (tofus), distantia
     * signata ut supra. Venae e granito veniunt: ubi aliena propior
     * est quam granitum, nullae sunt. NIHIL: aliena nulla */
    TerrenumFormaAltitudo  aliena;
          constans vacuum* alienae_datum;
    /* fontes schisti petram obscurant et lacuna librata est
     * (terrenum_umor.h). FALSUM: filum et lacuna clara, ut in mundis
     * probationis; insula VERUM ponit (orbis_terrenum_saxa_dare) */
    b32 fontes_obscuri;
    /* solum leniter in rupem transit
     * (terrenum_statuam_lenis_struere). FALSUM: facies quaeque aut
     * solum aut rupes; insula VERUM ponit */
    b32 rupes_lenes;
} TerrenumPetrae;

/* inclinatio et directio ex semine, dimidia pars schistus */
TerrenumPetrae
terrenum_petrae_ordinariae (
    i32 semen);

/* distantia fere a confinio, in unitatibus: supra 0 schistus (sine
 * venis), infra 0 granitum */
f32
terrenum_petrae_confinium (
    constans TerrenumPetrae* petrae,
         StereometriaVector  punctum);

/* distantia a vena proxima: infra 0 intra venam graniti. Continua:
 * linea ubi 0 est inter puncta vicina interpolari potest. Extra zonam
 * et in granito nulla vena est (numerus magnus) */
f32
terrenum_petrae_venae (
    constans TerrenumPetrae* petrae,
         StereometriaVector  punctum);

/* campus iuncturarum schisti: ordo 0 per directionem, ordo I
 * secundum lapsum, ordo II laminae inclinatae (11.3.1) */
vacuum
terrenum_petrae_iuncturae (
    constans TerrenumPetrae* petrae,
          GranitumIuncturae* exitus);

#define TERRENUM_PETRAE_LAMINA    ZEPHYRUM
#define TERRENUM_PETRAE_FRACTURA  I
#define TERRENUM_PETRAE_DELAPSA   II

/*
 * terrenum_petrae_coordinatas - s et t trium angulorum, in unitatibus
 *
 * @facies: TERRENUM_PETRAE_*. Planum laminae: s secundum directionem,
 * t secundum ascensum. Margo fractus: s secundum faciem,
 * t NORMALEM laminarum - striae ergo laminas sequuntur, non axes
 * mundi (11.3.3).
 * Tabula delapsa: t altitudo ipsa (laminae eius fere libratae).
 */
vacuum
terrenum_petrae_coordinatas (
        constans TerrenumPetrae* petrae,
                             i8  facies,
    constans StereometriaVector* anguli,
                            f32  coordinatae[VI]);

/*
 * terrenum_petrae_quota - petra sub SOLO: 0 granitum .. 1 schistus
 *
 * @datum: constans TerrenumPetrae*
 *
 * Forma TerrenumPetraQuota (terrenum.h): regula eadem quae rupes
 * partitur plantas regit. Petra ipsa acute mutatur, solum supra eam
 * leniter (TERRENUM_PETRAE_SOLUM unitates utrimque).
 */
#define TERRENUM_PETRAE_SOLUM  12.0f

f32
terrenum_petrae_quota (
    constans vacuum* datum,
                f32  x,
                f32  y,
                f32  z);

/*
 * terrenum_petrae_regioni_dare - petra plantas REGIONIS regere incipit
 *
 * Species quaeque in schisto et in granito alia copia crescit
 * (TerrenumSpecies.in_schisto); silva in schisto vetustior et
 * laxior est. Petrae vivae et immutatae maneant dum regio (aut transcriptio
 * eius) vivit. NIHIL: petra nihil mutat, ut initio.
 */
vacuum
terrenum_petrae_regioni_dare (
    constans TerrenumPetrae* petrae,
              TerrenumRegio* regio);

#endif /* TERRENUM_PETRA_H */
