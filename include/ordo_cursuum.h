/* ordo_cursuum.h - ORDO cursuum probationum per machinam: tesserae
 * numeratae, regula admissionis, pondus derivatum.
 *
 * Machina una, sessiones plures, arbores plures: cursus GRAVIS solus
 * currit, LEVES ad summum duo simul, ordine quo venerunt. Levis gravem
 * EXSPECTANTEM praevenire potest (TRANSITUS), sed gravem unam ad
 * summum ORDO_TRANSITUS_MAXIMI praeveniunt. Onus
 * machinae numquam metitur (mensura 2026-12-28 LXXXI per centum dixit
 * ubi XV ad XXX erant): pondus declaratur aut ex mandato derivatur.
 *
 * SEDES (ordinarie ~/.rhubarb/ordo):
 *   porta.sera          mutex brevis: omnis lectio et mutatio tabulae
 *   numerus             tessera ultima data
 *   viva/<n>            sera tesserae VIVAE: custos eam a nucleo tenet
 *                       donec exit. Sera libera = custos obiit; nullus
 *                       pid, nulla aetas.
 *   cursus/<n>/         tessera, status, ultimum, argumenta,
 *                       effusio.txt, erratum.txt, exitus
 *   ludus               ludus apertus qui ordinem tenet (OrdoLudus)
 *   ludus.observa       si adest, ludi quaeruntur (aliter non)
 *
 * Hic tabula et regulae solae; processus et serae in ordo_hospes.h,
 * ansae in tools/ordo.c, usus in tools/ordo.sh. */
#ifndef ORDO_CURSUUM_H
#define ORDO_CURSUUM_H

#include "latina.h"
#include "piscina.h"
#include "chorda.h"

/* <aedilis corpus="lib/ordo_cursuum.c"/> */

/* leves simul */
#define ORDO_LEVES_MAXIMI   II

/* leves quae gravem unam exspectantem praevenire possunt */
#define ORDO_TRANSITUS_MAXIMI III

/* secundae per quas gravis, cui iam licet, levi transeunti cedit */
#define ORDO_CESSIO_S       V

/* silentium cursus quod monitum meretur: terminus probationis unius in
 * tools/windows/probationes.sh. Monetur solum, nihil occiditur. */
#define ORDO_SILENTIUM_S    1800

/* OTIUM: ex quo arbor cursus vix processorem tetigit. Per fenestram
 * unam laborat si centesimas has nuclei unius consumpsit; minus est
 * exspectatio, etiam cum scriptum identidem aliquid rogat (ordo.sh
 * -quis et tasklist per V secundas: X centesimae, mensum). */
#define ORDO_OTIUM_S          600
#define ORDO_LABOR_FENESTRA_S LX
#define ORDO_LABOR_CENTESIMAE XX

/* cursus cum nominibus qui plures suitas tangit gravis est */
#define ORDO_SUITAE_LEVES   XX

/* cursus finiti qui servantur */
#define ORDO_FINITI_MAXIMI  C

/* exitus ordinis ipsius (cursus ipse suum reddit) */
#define ORDO_EXITUS_NIHIL    II      /* nihil cucurrit */
#define ORDO_EXITUS_TERMINUS CXXIV   /* terminus a vocante positus */
#define ORDO_EXITUS_OCCISUS  CXXXVII /* custos occisus */
#define ORDO_EXITUS_SUBLATUS CXLIII  /* ordo.sh -tolle */

nomen structura {
                    i32  numerus;
                    b32  gravis;
                    b32  currit;
                    s64  petita;      /* secundae ab epocha */
                    s64  coepta;      /* ZEPHYRUM dum exspectat */
                    s64  terminus;    /* secundae; ZEPHYRUM = nullus */
     constans character* arbor;
     constans character* scopus;      /* aut mandatum ipsum */
     constans character* fixae;       /* suitae quae "/tmp/" manu
                                      * scribunt: ' a b ' aut "" */
     constans character* causa;       /* cur exspectet */
                    b32  mensura;    /* tempora metitur: gravis, et
                                      * aedificationes ei cedunt
                                      * (ordo.sh -quies); programma
                                      * prius: FALSUM */
                    b32 transit;    /* custos eius transitum novit;
                                      * programma prius: FALSUM */
    constans character* petitum;    /* commissum cum petita est; "" =
                                      * ignotum */
     constans character* coeptum;    /* commissum cum coepit; "" */
                    i32  transitus;  /* quot posteriores iam coeperint
                                      * (ordo_transitus_numerare) */
} OrdoTessera;

nomen structura {
                    b32  gravis;
     constans character* arbor;
     constans character* fixae;
} OrdoPondus;

/* LUDUS APERTUS (Windows solum). Ordinarie NON observatur: onus
 * Francisco non obstat (2026-12-30). Ubi observatur: dum ludus domus
 * fenestram visibilem habet, cursus novus non incipit; qui currit
 * pergit. Ludus oblitus, qui
 * ORDO_LUDUS_OBLITUS_S in fronte non fuit, neminem tenet. */
#define ORDO_LUDUS_OBLITUS_S 900

/* ORDO_LUDUS=II: ludus apertus non omnes tenet, sed unum solum simul
 * currere sinit (tools/aedifica.sh) */
#define ORDO_LUDUS_UNUS II

/* secundae inter duas inspectiones */
#define ORDO_LUDUS_PAUSA_S  XV

/* post tot secundas sine inspectione ignoratur quid interim fuerit */
#define ORDO_LUDUS_LACUNA_S LX

/* sedes/ludus: quod custos ultimus vidit, omnibus commune */
nomen structura {
                    b32  apertus;
                    s64  ab;         /* ex quo apertus visus est */
                    s64  fronte;     /* novissime in fronte */
                    s64  visum;      /* inspectio ultima */
     constans character* programma;  /* "ambulator.exe" */
} OrdoLudus;

/* Licetne tesserae 'ego' (index) nunc incipere? tesserae: vivae omnes,
 * ordine quolibet. FALSUM: *obstat_out = index tesserae quae obstat.
 * Regulae: (I) nemo ante eam exspectat, nisi gravis quam transire
 * licet: ego levis est et transit, arbor alia, transitus gravis infra
 * ORDO_TRANSITUS_MAXIMI; (II) gravis sola; (III) leves ad summum
 * ORDO_LEVES_MAXIMI, numquam duae in arbore una, numquam duae quae
 * suitam eandem viarum fixarum habent.
 * Levis levem exspectantem praevenit solum si illa gravem anteriorem
 * transire numquam potest (programma prius, aut gravis arboris suae):
 * aliter una talis ceteras omnes teneret. Haec quoque a limite gravis
 * eiusdem terminatur, quam ego simul transeo. */
b32
ordo_licet (
    constans OrdoTessera* tesserae,
                     i32  numerus,
                     i32  ego,
                     i32* obstat_out);

/* Debetne gravis 'ego', cui iam licet, cedere? VERUM si levis
 * posterior quae transit NUNC incipere potest. Vocans non diutius quam
 * ORDO_CESSIO_S cedit: levis quae non incipit gravem non tenet. */
b32
ordo_cedit (
    constans OrdoTessera* tesserae,
                     i32  numerus,
                     i32  ego);

/* Pondus ex mandato. argumenta: mandatum; locus: directorium scripti
 * quod currit (absolutum, '/'); directorium: unde vocatur. Leve solum
 * si scriptum est cursor probationum notus, omnia post eum nomina
 * suitarum sunt, et nomina I ad ORDO_SUITAE_LEVES suitas tangunt.
 * Cetera gravia. arbor = parens proximus qui '.git' habet. */
OrdoPondus
ordo_pondus_derivare (
    constans character* constans* argumenta,
                             i32  numerus,
             constans character*  locus,
             constans character*  directorium,
                         Piscina* piscina);

/* Suitas communes habent? (formae OrdoTessera.fixae) */
b32
ordo_fixae_communes (
    constans character* a,
    constans character* b);

/* Plagula octetis ZEPHYRUM separata -> vector NIHIL-terminatus */
constans character**
ordo_argumenta_legere (
    constans character* via,
                   i32* numerus_out,
               Piscina* piscina);

/* sedes/pars/n[/titulus]; titulus NIHIL licet */
constans character*
ordo_via (
    constans character* sedes,
    constans character* pars,
                   i32  numerus,
    constans character* titulus,
               Piscina* piscina);

/* Scribere in temporarium et movere: lector plagulam totam aut nullam
 * videt. In Windows lector momento obstare potest: iteratur. */
b32
ordo_plagulam_scribere (
    constans character* via,
    constans character* textus,
               Piscina* piscina);

/* ---- sub porta.sera SOLUM -------------------------------------- */

/* Directoria sedis creare (0700). FALSUM si creari nequeunt. */
b32
ordo_sedem_parare (
    constans character* sedes,
               Piscina* piscina);

/* Numerum novum dare, cursus/<n> creare, tesseram scribere, finitos
 * veteres delere. ZEPHYRUM si defecit. Seram viva/<n> vocans capit,
 * porta nondum liberata. */
i32
ordo_tesseram_creare (
       constans character* sedes,
     constans OrdoTessera* forma,
                  Piscina* piscina);

/* Tessera una; FALSUM si non legitur */
b32
ordo_tesseram_legere (
    constans character* sedes,
                   i32  numerus,
           OrdoTessera* tessera,
               Piscina* piscina);

/* Vivae omnes, numero crescente. Tessera cuius sera libera est: exitus
 * OCCISUS ei scribitur (nisi iam adest) et e vivis tollitur. ego: seram
 * propriam vocans ipse tenet, non temptatur (ZEPHYRUM = nulla). */
OrdoTessera*
ordo_vivas_legere (
    constans character* sedes,
                   i32  ego,
                   i32* numerus_out,
               Piscina* piscina);

/* transitus cuiusque gravis exspectantis implere: cursus numeri
 * maioris qui iam coeperunt (currentes et finiti). Ex tabula sola
 * numerantur, ergo programmata diversa idem vident. */
vacuum
ordo_transitus_numerare (
    constans character* sedes,
           OrdoTessera* tesserae,
                   i32  numerus,
               Piscina* piscina);

/* ---- sine porta ------------------------------------------------- */

b32
ordo_statum_scribere (
    constans character* sedes,
                   i32  numerus,
                   s64  coepta,      /* ZEPHYRUM = exspectat */
    constans character* causa,
               Piscina* piscina);

b32
ordo_exitum_scribere (
    constans character* sedes,
                   i32  numerus,
                   i32  codex,
    constans character* causa,
               Piscina* piscina);

/* FALSUM dum exitus nondum scriptus est */
b32
ordo_exitum_legere (
     constans character*  sedes,
                    i32   numerus,
                    i32*  codex_out,
     constans character** causa_out,
                Piscina*  piscina);

/* Quid probetur: "abc"; "abc, petitum xyz" si inter petitionem et
 * initium mutatum est; "" si ignotum. "abc+N": mutationes nondum
 * commissae erant. */
constans character*
ordo_commissum_scribere (
    constans OrdoTessera* tessera,
                 Piscina* piscina);

/* secundae ex quo cursus currens novissime aliquid scripsit; ZEPHYRUM
 * si non currit */
s64
ordo_silentium (
      constans character* sedes,
    constans OrdoTessera* tessera,
                     s64  nunc,
                 Piscina* piscina);

/* secundae ex quo cursus currens novissime laboravit (cursus/n/labor);
 * ZEPHYRUM si non currit aut ignotum (custos prior, POSIX) */
s64
ordo_otium (
      constans character* sedes,
    constans OrdoTessera* tessera,
                     s64  nunc,
                 Piscina* piscina);

/* Quid de cursu currente monendum sit; "" = nihil. Solum monetur,
 * nihil occiditur. limes_silentii, limes_otii: secundae.
 *   otium ultra limitem     exspectat aut pendet, locum tenens
 *   silentium ultra limitem et labor notus   laborat sed nihil scribit
 *   silentium, labor ignotus                 fortasse pendet */
constans character*
ordo_monitum (
      constans character* sedes,
    constans OrdoTessera* tessera,
                     s64  nunc,
                     s64  limes_silentii,
                     s64  limes_otii,
                 Piscina* piscina);

/* Mora hominibus: "3h04m", "4m09s", "12s" */
constans character*
ordo_mora_scribere (
        s64  secundae,
    Piscina* piscina);

/* ---- ludus apertus ---------------------------------------------- */

/* Status novus ex priore et ex eo quod NUNC videtur. Ludus primum visus
 * (aut post lacunam, nisi iam oblitus erat) pro in fronte habetur:
 * aliter nesciremus, et ludentem turbare peius est quam exspectare. */
OrdoLudus
ordo_ludum_promovere (
      constans OrdoLudus* prior,
                     b32  apertus,
                     b32  in_fronte,
      constans character* programma,
                     s64  nunc,
                     s64  oblitus);

/* Tenetne ludus cursus novos? */
b32
ordo_ludus_tenet (
    constans OrdoLudus* ludus,
                   s64  nunc,
                   s64  oblitus);

/* sedes/ludus; plagula absens = nullus ludus */
vacuum
ordo_ludum_legere (
    constans character* sedes,
             OrdoLudus* ludus,
               Piscina* piscina);

b32
ordo_ludum_scribere (
    constans character* sedes,
    constans OrdoLudus* ludus,
               Piscina* piscina);

/* Plagula sedes/ludus.observa adest? Aliter ludi non quaeruntur. */
b32
ordo_ludus_observatur (
    constans character* sedes,
               Piscina* piscina);

#endif /* ORDO_CURSUUM_H */
