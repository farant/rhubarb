/* umbrator_iudex.h - iudex linguae umbratorum: typi, functiones
 * insitae, regulae linguae quas arbor non tenet, et quibus rebus
 * (truncis, texturis, captoribus) quaeque functio utatur
 * (project-specs/umbrator-spec.md par. III, IV; U4)
 *
 * INGRESSUS: tabula fontium (via + textus) et via plagulae radicis.
 * 'includere "x"' in tabula per viam EXACTAM quaeritur; plagula
 * semel tantum declaratur, ubi primum includitur.
 *
 * EXITUS: UmbratorIudicium - culpae cum loco (plagula, octetus,
 * linea, columna) et declarationes coctae ordine fontis (trunci,
 * structurae, res, functiones) quas emissores gradus IV et VI legunt.
 *
 * SYNTAXIS PRIOR: si plagula ulla sana non est (mala aut absentiae
 * aedificatoris), culpae SYNTAXIS referuntur et regulae linguae NON
 * probantur - iudex arborem sanam solam ambulat.
 *
 * REGULAE (quaeque culpa sua; vide UmbratorCulpaCodex):
 *   - nomen ante usum declaratur; functio post corpus suum nota fit,
 *     ergo recursio fieri nequit (vocatio sui RECURSIO est);
 *   - nomen unum per unitatem: typi, insitae, structurae, trunci,
 *     sedes adhibitae, res, functiones, locales visibiles - nihil
 *     aliud obumbrat;
 *   - declarationes in clauso primae; 'per' forma stricta
 *     (i = A; i < B aut i <= B; i++) cum i locali i32 et A, B numeris
 *     scriptis, ad summum MXXIV gradus, i in corpore non mutatur;
 *   - assignatio et '++' '--' sententiae solae sunt, numquam pars
 *     expressionis; scopus localis, membrum structurae aut permutatio
 *     sine littera iterata;
 *   - nulla conversio implicita praeter numerum integrum SCRIPTUM ubi
 *     f32 requiritur; vector cum scalari eiusdem basis dilatatur;
 *     m4 * f4 solum productum matricis;
 *   - functio non vacua per omnem viam reddit ('excide' non reddit);
 *   - 'excide', 'lege', 'derivata_x/y' pixeli solius sunt: functio
 *     quae iis utitur (etiam per vocationes) ex 'vertex' vocari nequit;
 *   - 'vertex': parametra numerica (attributa), fructus structura cum
 *     membro 'positio'; 'pixelum': parametrum unum structura, fructus
 *     f4 aut vacuum; ingressus vocari nequit.
 *
 * NON PROBATUR (2026-12-18): variabilis ante assignationem lecta;
 * par vertex/pixelum congruens (gradus IV, ubi instrumento par
 * dicitur); nomina membrorum contra nomina linguarum scopi (emissor
 * praefigit).
 */

#ifndef UMBRATOR_IUDEX_H
#define UMBRATOR_IUDEX_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "materia_nodus.h"
#include "umbrator_arbor.h"
#include "umbrator_typi.h"

nomen enumeratio {
    UMBRATOR_CULPA_NULLA = 0,

    /* plagulae */
    UMBRATOR_CULPA_SYNTAXIS,
    UMBRATOR_CULPA_PLAGULA_IGNOTA,
    UMBRATOR_CULPA_INCLUSIO_IGNOTA,
    UMBRATOR_CULPA_INCLUSIO_CIRCULARIS,

    /* nomina et typi */
    UMBRATOR_CULPA_NOMEN_OCCUPATUM,
    UMBRATOR_CULPA_NOMEN_IGNOTUM,
    UMBRATOR_CULPA_NOMEN_NON_VALOR,
    UMBRATOR_CULPA_TYPUS_IGNOTUS,
    UMBRATOR_CULPA_TYPUS_NON_LICET,

    /* trunci, structurae, res */
    UMBRATOR_CULPA_SEDES_IGNOTA,
    UMBRATOR_CULPA_SEDES_OCCUPATA,
    UMBRATOR_CULPA_CORPUS_VACUUM,
    UMBRATOR_CULPA_MEMBRUM_DUPLEX,
    UMBRATOR_CULPA_TRUNCI_MEMBRUM,
    UMBRATOR_CULPA_STRUCTURAE_MEMBRUM,
    UMBRATOR_CULPA_SENSUS_IGNOTUS,
    UMBRATOR_CULPA_SENSUS_NON_LICET,
    UMBRATOR_CULPA_RES_TYPUS,
    UMBRATOR_CULPA_RES_INDEX,
    UMBRATOR_CULPA_RES_INDEX_OCCUPATUS,

    /* ingressus (vertex, pixelum) */
    UMBRATOR_CULPA_INGRESSUS_PARAMETRUM,
    UMBRATOR_CULPA_INGRESSUS_FRUCTUS,
    UMBRATOR_CULPA_EXCIDE_IN_VERTICE,
    UMBRATOR_CULPA_PIXELI_SOLIUS,

    /* sententiae */
    UMBRATOR_CULPA_DECLARATIO_SERA,
    UMBRATOR_CULPA_INITIUM_TYPUS,
    UMBRATOR_CULPA_SENTENTIA_INANIS,
    UMBRATOR_CULPA_ASSIGNATIO_INTUS,
    UMBRATOR_CULPA_ASSIGNATIO_SCOPUS,
    UMBRATOR_CULPA_ASSIGNATIO_TYPUS,
    UMBRATOR_CULPA_INCREMENTUM,
    UMBRATOR_CULPA_CONDITIO_TYPUS,
    UMBRATOR_CULPA_PER_FORMA,
    UMBRATOR_CULPA_PER_LONGUS,
    UMBRATOR_CULPA_REDDE_TYPUS,
    UMBRATOR_CULPA_REDDE_SINE_VALORE,
    UMBRATOR_CULPA_REDDE_IN_VACUO,
    UMBRATOR_CULPA_REDDE_DEEST,

    /* expressiones */
    UMBRATOR_CULPA_NON_VALOR,
    UMBRATOR_CULPA_VALOR_VACUUS,
    UMBRATOR_CULPA_NUMERUS_NIMIUS,
    UMBRATOR_CULPA_OPERANDI,
    UMBRATOR_CULPA_TERNARIUM,
    UMBRATOR_CULPA_ACCESSUS,
    UMBRATOR_CULPA_MEMBRUM_IGNOTUM,
    UMBRATOR_CULPA_PERMUTATIO,
    UMBRATOR_CULPA_SERIES_LONGITUDO,
    UMBRATOR_CULPA_SERIES_LOCUS,
    UMBRATOR_CULPA_INDICATIO,
    UMBRATOR_CULPA_INDEX_TYPUS,
    UMBRATOR_CULPA_INDEX_EXTRA,

    /* vocationes */
    UMBRATOR_CULPA_VOCATIO_NON_NOMINIS,
    UMBRATOR_CULPA_FUNCTIO_IGNOTA,
    UMBRATOR_CULPA_RECURSIO,
    UMBRATOR_CULPA_VOCATIO_INGRESSUS,
    UMBRATOR_CULPA_ARGUMENTA_NUMERUS,
    UMBRATOR_CULPA_ARGUMENTUM_TYPUS,
    UMBRATOR_CULPA_CONSTRUCTOR,

    /* limites iudicis */
    UMBRATOR_CULPA_NIMIS_MULTA,

    /* nomen quod HLSL aut Metal sibi reservat */
    UMBRATOR_CULPA_NOMEN_RESERVATUM,

    UMBRATOR_CULPA_NUMERUS_CODICUM
} UmbratorCulpaCodex;

nomen structura {
    i32 codex;        /* UmbratorCulpaCodex */
    s32 plagula;      /* index in iudicium->plagulae; -I = nulla */
    s32 offset;       /* octetus primus; -I = sine loco */
    i32 mensura;      /* octeti lexematis ubi culpa iacet */
    i32 linea;        /* I-basata */
    i32 columna;      /* I-basata, octetis */
} UmbratorCulpa;

nomen structura {
    constans character* via;
    constans character* textus;
                   s32  mensura;
} UmbratorFons;

nomen structura {
                chorda  via;
    constans character* textus;
                   s32  mensura;
          MateriaNodus* radix;
       UmbratorParsura  parsura;
                   i32  status;      /* iudicis: 0 nova, I in onere,
                                      * II onerata, III declarata */
} UmbratorPlagula;

nomen enumeratio {
    UMBRATOR_SENSUS_NULLUS = 0,
    UMBRATOR_SENSUS_POSITIO,
    UMBRATOR_SENSUS_INDEX_VERTICIS
} UmbratorSensus;

/* membrum trunci aut structurae, aut parametrum functionis */
nomen structura {
                   chorda  titulus;
                      i32  typus;
                      i32  sensus;    /* UmbratorSensus */
                      i32  series;    /* elementa; ZEPHYRUM: series
                                       * non est. Typus elementi est */
    constans MateriaNodus* nodus;
} UmbratorMembrum;

nomen structura {
                   chorda  titulus;
                      i32  sedes;     /* 0..III */
                      Xar* membra;    /* UmbratorMembrum */
    constans MateriaNodus* nodus;
                      s32  plagula;
} UmbratorTruncus;

nomen structura {
                   chorda  titulus;
                      Xar* membra;    /* UmbratorMembrum */
                      s32  positio;   /* index membri 'positio'; -I */
    constans MateriaNodus* nodus;
                      s32  plagula;
} UmbratorStructura;

nomen structura {
                   chorda  titulus;
                      i32  typus;     /* TEXTURA2 aut CAPTOR */
                      i32  index;
    constans MateriaNodus* nodus;
                      s32  plagula;
} UmbratorRes;

nomen enumeratio {
    UMBRATOR_GRADUS_NULLUS = 0,
    UMBRATOR_GRADUS_VERTEX,
    UMBRATOR_GRADUS_PIXELUM
} UmbratorGradus;

nomen structura {
                   chorda  titulus;
                      i32  gradus;       /* UmbratorGradus */
                      i32  typus;        /* fructus */
                      Xar* parametra;    /* UmbratorMembrum */
    constans MateriaNodus* nodus;
                      s32  plagula;
    /* usus, per vocationes CLAUSUS (functio + omnes quas vocat):
     * bitus k = sedes k, textura indicis k, captor indicis k */
                      i32 trunci;
                      i32 texturae;
                      i32 captores;
                      b32 pixeli_solius;   /* excide, lege, derivata */
                      b32 excidit;         /* ipsa aut vocata */
} UmbratorFunctio;

nomen structura {
     b32  sanum;          /* culpae nullae */
     Xar* culpae;         /* UmbratorCulpa, ordine inventionis */
     Xar* plagulae;       /* UmbratorPlagula, ordine oneris */
     Xar* trunci;         /* UmbratorTruncus */
     Xar* structurae;     /* UmbratorStructura; typus = STRUCTURA + k */
     Xar* res;            /* UmbratorRes */
     Xar* functiones;     /* UmbratorFunctio, ordine declarationis */
    /* typi expressionum (umbrator_iudicium_typus); opaca */
    vacuum* typi;
       i32  typi_numerus;
} UmbratorIudicium;

/* NIHIL = memoria deficit aut argumenta NIHIL. Fontes NON copiantur
 * (lexemata in eos monstrant). */
UmbratorIudicium*
umbrator_iudicare (
                  Piscina* piscina,
    constans UmbratorFons* fontes,
                      i32  numerus,
       constans character* via_radicis);

/* typus expressionis quam iudex vidit; NULLUS = nodus expressio
 * probata non est. Numerus scriptus qui f32 factus est F32 reddit. */
i32
umbrator_iudicium_typus (
    constans UmbratorIudicium* iudicium,
        constans MateriaNodus* expressio);

/* nuntius culpae (Latine, sine loco) */
constans character*
umbrator_culpa_nuntius (
    i32 codex);

/* nomen stabile codicis ("redde-deest") */
constans character*
umbrator_culpa_titulus (
    i32 codex);

#endif /* UMBRATOR_IUDEX_H */
