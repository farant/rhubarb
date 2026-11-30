/* auris.h - AURIS: sonum in numeros vertere ut Claudius eum legat
 * (spec project-specs/auris-spec.md IV, D10-D13; planum
 * project-specs/auris-plan.md T4, T6-T7).
 *
 * QUID: transitus UNUS super exempla (mono aut stereo, frequentia
 * qualibet) -> AurisAnalysis: summarium, series per tabulam
 * (AurisTabula), spectrogramma log-frequentiae, columnae undae, vitia,
 * initia. Relatio textus (auris_relatio.h) et pictura
 * (auris_pictura.h) ex eadem analysi legunt; latus vici postea quoque.
 *
 * TABULAE: fenestra Hann ~42.7 ms, passus ~10.7 ms (MMXLVIII / DXII ad
 * XLVIII milia, ad frequentiam scalata: potentia duorum proxima).
 * Tabula t in exemplo t * passus CENTRATA (fenestra ab t * passus -
 * longitudo/2, zephyra extra sonum): tempus tabulae = t * passus /
 * frequentia (s), et ictus in exemplo 0 in medio fenestrae iacet.
 * Tabulae ceil(quadra / passus); sonus fenestra brevior (baculum,
 * 0.033 s) paucas tabulas zephyris impletas habet - omnia finita.
 * Spectralia super medium (L+R)/2; stereo super L et R.
 *
 * UNITATES: tempora in s, frequentiae in Hz, gradus in dBFS (1.0 =
 * 0 dBFS, sinus plenae scalae apicem 0, rms -3.01 habet), sonoritas
 * in LUFS/LU (sonoritas.h), altitudo in Hz et ut nota (auris_nota:
 * "A4 +3", A4 = CDXL Hz). Silentium digitale = AURIS_FUNDUS_DBFS
 * (-120), numquam -inf/NaN. Banda supra Nyquist = AURIS_ABSENS (non 0
 * dB: absens, non tacita).
 *
 * MENSURAE (summarium; series ubi signatur):
 *   gradus     apex, rms, crista (apex/rms dB: ictus vs compressum)
 *   sonoritas  integrata, ambitus, maxima (sonoritas.h); series
 *   involucrum impetus (10% -> 90% apicis involucri), tempus apicis,
 *              lapsus ad -20 et -60 dB sub apice, longitudo sonans
 *              (supra -60 dBFS); involucrum = |x| maximum per I ms,
 *              retentum per X ms praecedentes (sine undulatione
 *              tonorum gravium), lapsus retentione correcti
 *   bandae     VII, dB per tabulam: infimum 20-60, grave 60-250,
 *              medium grave 250-500, medium 500-2k, medium acutum
 *              2k-4k, praesentia 4k-6k, splendor 6k-20k Hz
 *   forma      centrum (claritas, Hz), declinatio (85% energiae infra,
 *              Hz), planities (Wiener, in banda occupata 1%..99%
 *              energiae, lata saltem octava: 0 tonus .. ~0.56
 *              strepitus albus - periodogramma unius tabulae), fluxus
 *              (novitas spectri); series; spectrum sine continuo (DC)
 *   initia     tempora ubi aliquid novum incipit (fluxus supra medianam
 *              currentem, potentia nova >= 10% tabulae, potentia
 *              crescens, intra LX dB fluxus maximi); tempus in
 *              exemplis RECTIFICATUM (~5 ms), non medium tabulae;
 *              AurisTabula.initium tabulam signat
 *   altitudo   YIN (de Cheveigne et Kawahara 2002), 50 Hz - min(2000,
 *              Nyquist/4); fiducia 0..1; tabulae non vocales signatae;
 *              summarium = mediana vocalium
 *   partialia  apices spectri in tractu stabilissimo (fluxus minimus),
 *              Hz, dBFS, ratio ad fundamentalem (1, 2.00, 3.01 =
 *              chorda/vox; 1, 2.76, 5.40 = campana)
 *   chroma     energia per classem altitudinis (C .. B), per tabulam;
 *              summarium normatum (maximum 1)
 *   vitia      tonsura, continuum (DC), crepitus, silentium praevium et
 *              caudae, sutura (solum cum circulus), non finita
 *   stereo     correlatio L/R, latitudo = laterale/(medium+laterale)
 *              (0 mono, 1 phase opposita), aequilibrium
 *              (L - R dB, positivum = sinistrum fortius), iactura in
 *              mono; absens in mono
 *
 * DEFINITIONES COMMUNES cum auscultatio (D12): apex = |x| maximum,
 * tonsura = |x| > 1.0 (1.0 ipsum licitum), silentium = -60 dBFS
 * (AUSCULTATIO_TACITUM); eaedem summae, idem numerus.
 *
 * NON FINITA: NaN et +-inf numerantur (vitium AURIS_VITIUM_NON_FINITA)
 * et ut 0 tractantur in OMNIBUS mensuris.
 *
 * CIRCULUS (D13): sutura (saltus valoris et clivi ab exemplo ultimo ad
 * primum) solum mensuratur cum optiones->circulus - sonus semel
 * sonans (initium abruptum, cauda tacita) suturam falsam numquam
 * refert.
 *
 * SPECTROGRAMMA: ordo r (0 .. ordines-1) frequentiam centralem
 * infima * (suprema/infima)^((r + 0.5) / ordines) habet; valor =
 * amplitudo
 * maxima receptaculorum ordinis (aut interpolata ubi ordo receptaculo
 * angustior), dB (sinus plenae scalae 0).
 *
 * TONSURA (vitium): exempla > 1.0 (= tonsa) PLUS planities III+
 * exemplorum ad plenam scalam (codex extremus plagulae integrae 1.0
 * legitur, licitus - planities tonsuram prodit); tonsa ipsa definitio
 * auscultationis manet.
 *
 * MEMORIA (spec IV.6): exempla vocantis sunt. auris tenet per tabulam
 * AurisTabula, spectrogrammatis ordines (ordinarie CCLVI), columnas
 * undae - numquam spectrum lineare totum cuiusque tabulae. Omnia ex
 * piscina vocantis.
 *
 * USUS:
 *   AurisAnalysis* a = auris_metiri(x, quadra, II, XLVIII * M, NIHIL,
 *                                   piscina);
 *   si (a != NIHIL) ... a->centrum_medium, a->tabulae[t].altitudo ...
 */
/* <aedilis corpus="lib/auris.c"/> */
#ifndef AURIS_H
#define AURIS_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "sonoritas.h"

#define AURIS_BANDAE             VII
#define AURIS_CHROMA             XII
#define AURIS_PARTIALIA_MAXIMA   XVI
#define AURIS_SILENTIUM_DBFS     (-60.0f)
#define AURIS_FUNDUS_DBFS        (-120.0f)
#define AURIS_ABSENS             (-999.0f)  /* banda supra Nyquist */
#define AURIS_ORDINES_ORDINARII  CCLVI      /* spectrogrammatis */


/* ==================================================
 * TABULA - series temporis, una per passum
 * ================================================== */

nomen structura {
    f32 tempus;                  /* s, medium fenestrae */
    f32 rms_dbfs;
    f32 apex_dbfs;
    f32 bandae[AURIS_BANDAE];    /* dB, aut AURIS_ABSENS */
    f32 centrum;                 /* Hz */
    f32 declinatio;              /* Hz, 85% energiae infra */
    f32 planities;               /* 0 .. ~0.56 (strepitus albus) */
    f32 fluxus;                  /* >= 0 */
    b32 initium;                 /* initium in hac tabula */
    f32 altitudo;                /* Hz; 0 si non vocalis */
    f32 fiducia;                 /* 0..1 */
    b32 vocalis;
    f32 chroma[AURIS_CHROMA];    /* C .. B, maximum tabulae 1 */
    f32 sonoritas_momentanea;    /* LUFS */
    f32 sonoritas_brevis;        /* LUFS */
} AurisTabula;


/* ==================================================
 * VITIA, PARTIALIA
 * ================================================== */

nomen enumeratio {
    AURIS_VITIUM_TONSURA = ZEPHYRUM,  /* |x| > 1.0; numerus = exempla */
    AURIS_VITIUM_CONTINUUM,           /* DC; valor = media */
    AURIS_VITIUM_CREPITUS,            /* saltus exempli singularis */
    AURIS_VITIUM_SILENTIUM_PRAEVIUM,  /* valor = s */
    AURIS_VITIUM_SILENTIUM_CAUDAE,    /* valor = s */
    AURIS_VITIUM_SUTURA,              /* solum cum circulus */
    AURIS_VITIUM_NON_FINITA           /* NaN/inf; numerus */
} AurisVitiumGenus;

nomen structura {
    AurisVitiumGenus genus;
                 f32 tempus;    /* s, prima sedes */
                 f32 valor;     /* pro genere (vide supra) */
                 i32 numerus;   /* sedes aut exempla */
} AurisVitium;

nomen structura {
    f32 frequentia;   /* Hz */
    f32 dbfs;
    f32 ratio;        /* frequentia / fundamentalis */
} AurisPartiale;


/* ==================================================
 * ANALYSIS
 * ================================================== */

nomen structura {
    /* fons */
    i32 quadra;
    i32 canales;
    i32 frequentia;
    f32 duratio;                       /* s */
    b32 silentium;                     /* totum infra -60 aut vacuum */
    i32 longitudo_tabulae;             /* exempla fenestrae */
    i32 passus;                        /* exempla inter tabulas */

    /* gradus */
    f32 apex_dbfs;
    i32 tonsa;                         /* exempla |x| > 1.0 */
    f32 rms_dbfs;
    f32 crista_db;

    /* sonoritas (sonoritas.h) */
    SonoritasSummarium sonoritas;

    /* involucrum (s; -1 si non attingitur) */
    f32 impetus;
    f32 tempus_apicis;
    f32 lapsus_viginti;
    f32 lapsus_sexaginta;
    f32 longitudo_sonans;

    /* forma */
    f32 centrum_medium;                /* Hz, ponderatum energia */
    f32 declinatio_media;
    f32 planities_media;
    i32 banda_dominans;                /* 0 .. AURIS_BANDAE - 1 */

    /* altitudo */
    f32 altitudo_media;                /* Hz, mediana vocalium; 0 */
    f32 fiducia_media;
    f32 vocalium_pars;                 /* 0..1 tabularum */

    /* partialia, chroma */
    AurisPartiale partialia[AURIS_PARTIALIA_MAXIMA];
              i32 partialium_numerus;
              f32 chroma[AURIS_CHROMA];          /* maximum 1 */
              f32 continuum;                     /* media exemplorum */

    /* stereo (stereo FALSUM in mono) */
    b32 stereo;
    f32 correlatio;                    /* -1 .. 1 */
    f32 latitudo;                      /* lat. / (media + lat.) */
    f32 aequilibrium_db;               /* L - R */
    f32 iactura_mono_db;               /* (L+R)/2 contra L, R */

    /* sutura (D13): solum cum optiones->circulus, aliter AURIS_ABSENS;
     * vitium SUTURA cum sutura > sutura_limes */
    f32 sutura;                        /* saltus ultimo -> primo contra
                                          praedictionem clivi */
    f32 sutura_limes;                  /* max(X x clivi mutatio media,
                                          0.001) */

    /* catalogi */
    AurisVitium* vitia;
            i32  vitiorum_numerus;
            f32* initia;                        /* s, rectificata */
            i32  initiorum_numerus;
    AurisTabula* tabulae;
            i32  tabularum_numerus;

    /* pictura: spectrogramma [tabula * ordines + ordo] dB, ordo 0 =
     * frequentia_infima; columnae undae per passum */
    f32* spectrogramma;
    i32  ordines;
    f32  frequentia_infima;                /* XX Hz */
    f32  frequentia_suprema;              /* min(XX milia, Nyquist) */
    f32* unda_minima;                   /* [tabularum_numerus] */
    f32* unda_maxima;
} AurisAnalysis;

nomen structura {
    b32 circulus;   /* sonus in circulo sonat: sutura mensuratur */
    i32 ordines;    /* spectrogrammatis; 0 = AURIS_ORDINES_ORDINARII */
} AurisOptiones;


/* ==================================================
 * FUNCTIONES
 * ================================================== */

/* exempla intercalata, canales I aut II, frequentia > 0 (aliter NIHIL);
 * quadra 0 licet (silentium). optiones NIHIL = ordinariae. NIHIL solum
 * si memoria deest aut argumenta mala - numquam ob contentum. */
AurisAnalysis*
auris_metiri (
              constans f32* exempla,
                       i32  quadra,
                       i32  canales,
                       i32  frequentia,
    constans AurisOptiones* optiones,
                   Piscina* piscina);

/* "tonsura", "continuum", ... (pro relatione) */
constans character*
auris_vitii_titulus (
    AurisVitiumGenus genus);

/* banda 0..VI: titulus ("infimum" .. "splendor") et fines Hz */
constans character*
auris_bandae_titulus (
    i32 banda);

vacuum
auris_bandae_fines (
     i32  banda,
     f32* infima,
     f32* suprema);

/* Hz -> "A4 +3" (cents rotundati, signum semper; A4 = CDXL Hz);
 * frequentia <= 0 -> "-" */
chorda
auris_nota (
         f32  frequentia,
     Piscina* piscina);

#endif /* AURIS_H */
