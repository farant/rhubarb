/*
 * corpora_articuli.h - articuli corporum: quae duo corpora coniungunt
 *
 * Articulus duo corpora coniungit, aut corpus unum mundo fixo. Genera:
 *   GLOBUS       punctum commune manet, rotatio libera (lucerna
 *                pendens, catena)
 *   INTERVALLUM  duo puncta semper aeque distant: virga sine pondere
 *   FERRUMEN     corpora ut unum manent
 *   CARDO        circa axem unum libere vertitur (porta, rota)
 *   SULCUS       secundum axem unum libere labitur, non vertitur
 *                (porta cadens)
 *
 * LOCI ET AXES in mundo dantur, ut corpora NUNC stant: ita manent.
 * In SULCO latus quod non est MOBILE semper a fit.
 *
 * RUPTURA: articulus cuius vis aut momentum per gradum finem datum
 * excedit rumpitur et abit; corpora_rupturae id nuntiat. Vis est
 * impulsus totius gradus per tempus gradus: ictus brevis ergo per
 * gradum totum dispergitur.
 *
 * COLLISIO: vocans eligit utrum duo corpora coniuncta se tangere
 * possint. Per articulum mundi cum solo semper se tangunt.
 *
 * QUIES: corpora coniuncta eiusdem insulae sunt; una dormiunt, una
 * excitantur. Corpore sublato articuli eius sine nuntio abeunt.
 *
 * CERTITUDO, SERVATIO: ut corpora.h. Articuli et impulsus eorum in
 * statu servato et in digesto sunt. Mundus sine articulis idem
 * digestum dat ac si haec non essent.
 *
 * FINES: rationem molis usque ad quam articulus tenet vide in
 * lib/corpora.worklog.md.
 *
 * REGIMEN (corpora_articulum_regere): quod articulus liberum relinquit
 * regitur. CURSUS est numerus qui id metitur:
 *   CARDO        angulus b circa axem, ad dexteram; 0 ut positus est
 *   GLOBUS       torsio b circa axem suum (cum_axe), 0 ut positus est
 *   SULCUS       via b secundum axem, metra; 0 ut positus est
 *   INTERVALLUM  distantia punctorum
 *   fines        cursus inter imum et summum manet; GLOBUS et conum
 *                habet. Finis motum sistit, non reicit. INTERVALLUM cum
 *                finibus non iam rigidum est: imum 0, funis
 *   elastrum     ad cursum petitum trahit (non GLOBUS). Rigor est
 *                frequentia qua corpora libera ibi oscillarent, non
 *                numerus newtoniorum: molem vocans nescire potest.
 *                Supra 10 per secundam paulo tardius est; tarditatem
 *                quoque sui gradus addit, circa 0.012 per unitatem
 *                frequentiae (gradibus ordinariis). Idem valet quantumvis
 *                longe corpus ab articulo iacet.
 *                INTERVALLUM cum elastro non iam rigidum est
 *   impulsor     velocitatem cursus tenet, vi non maiore quam data
 *                (CARDO, SULCUS). Velocitas 0: frictio. In fine cursus
 *                sistitur, non contra finem premit
 *
 * VIRES: elastrum, impulsor, finis per subgradum non plus dant quam
 * corpora duo a velocitate maxima unius in contrariam vertit; ita
 * omnia finita manent, quidquid regimen licitum petit. Vis maxima
 * impulsoris CORPORA_REGIMEN_VIS_MAXIMA est. In usu communi terminus hic
 * non tangitur.
 *
 * ELASTRA IN CATENA: quodque elastrum duo corpora sua sola novit. Ubi
 * complures articuli deinceps elastra habent, frequentia usque ad
 * decimam sextam partem subgraduum per secundam tuta est: XV, si gradus
 * ordinarii sunt; a XXX catena tremit. Plures subgradus plus sinunt.
 * Articulus solus usque ad maximam frequentiam quiescit.
 *
 * IMPULSOR IN CORPORE LEVI: corpus 100 kg in brachio metri unius tolli
 * vult. Si impulsor axem 1-3 kg vertit cui onus ferruminatum est, onus
 * nulla vi tollitur: ferrumen inter tam inaequalia molle est et metra
 * aperitur. Axis 10 kg tollit, sed ferrumen 20-30 cm cedit. Impulsorem
 * ergo inter mundum et ONUS IPSUM pone: tum 1200 N m satis sunt, et axis
 * quantuslibet levis esse potest.
 *
 * IMPULSOR CELER SINE FINIBUS articulum divellit: a centris longe
 * abit, et error anguli parvus ibi magnus fit. Apertura per quattuor
 * secundas mensa, duobus corporibus liberis similis molis:
 *   SULCUS  10 m/s: 1 cm; 100 m/s: 0.2-0.7 m; 1000 m/s: centena metra
 *           iam a 1.0e3 N
 *   CARDO   10 rad/s: 1 mm; 100 rad/s: 5 cm; 1000 rad/s: 0.1-1.2 m
 * Articulus ad mundum fixus minus: SULCUS 1000 m/s infra 1 mm. Velocem
 * ergo finibus cohibe.
 *
 * Anguli ultra semigyrum numerantur: porta quae bis vertit 4 pi habet.
 * Numerantur ex quo regimen datum est; regimen liberum numerum delet.
 *
 * RUPTURA ET REGIMEN: vis et momentum articuli summa sunt OMNIUM quae
 * is dat, etiam finium, elastri, impulsoris: in CARDINE et GLOBO
 * momento, in ceteris vi accedunt. Summa vectorum est: impulsor quem
 * finis tenet se cum eo tollit. Porta celeriter in finem impacta ergo
 * a cardine avelli potest.
 *
 * QUIES ET REGIMEN: impulsor qui corpora movet et elastrum quod nondum
 * pervenit vigilant, quamvis lenta sint; quae stant dormiunt.
 *
 * USUS:
 *   corpora_articulos_parare(mundus, piscina, LXIV);
 *   mores        = corpora_articulus_ordinarius(
 *                      CORPORA_ARTICULUS_CARDO);
 *   mores.b      = porta;      (a nullum: mundus fixus)
 *   mores.locus  = cardinis;
 *   mores.axis   = sursum;
 *   articulus    = corpora_articulum_addere(mundus, &mores);
 */

#ifndef CORPORA_ARTICULI_H
#define CORPORA_ARTICULI_H

/* <aedilis corpus="lib/corpora.c"/> */

#include "latina.h"
#include "corpora.h"
#include "piscina.h"
#include "stereometria.h"

nomen enumeratio {
    CORPORA_ARTICULUS_GLOBUS = ZEPHYRUM,
    CORPORA_ARTICULUS_INTERVALLUM,
    CORPORA_ARTICULUS_FERRUMEN,
    CORPORA_ARTICULUS_CARDO,
    CORPORA_ARTICULUS_SULCUS
} CorporaArticulusGenus;

#define CORPORA_ARTICULI_GENERA  V

/* omnia ZEPHYRUM: manubrium nullum */
nomen structura {
    i32 index;
    i32 generatio;
} CorporaArticulusManubrium;

nomen structura {
    CorporaArticulusGenus genus;
         CorporaManubrium a;          /* nullum: mundus fixus */
         CorporaManubrium b;
       StereometriaVector locus;      /* in mundo; INTERVALLUM: in a */
       StereometriaVector locus_b;    /* INTERVALLUM solum: in b */
       StereometriaVector axis;       /* CARDO, SULCUS; longitudo
                                         quaelibet non nulla */
                      b32 cum_axe;    /* GLOBUS: axis coni et torsionis
                                         datur; aliter z mundi */
                      f32 longitudo;  /* INTERVALLUM; 0: ut nunc est */
                      b32 collidunt;  /* corpora se tangere possunt */
                      f32 vis_maxima;         /* newtonia; 0: numquam
                                                 rumpitur */
                      f32 momentum_maximum;   /* N m; 0: numquam */
} CorporaArticulusMores;

/* omnia ZEPHYRUM: articulus liber. Anguli in radianis; vis impulsoris
 * CARDINIS est N m, SULCI N */
nomen structura {
    b32 cum_finibus;
    f32 imum;
    f32 summum;
    f32 conus;             /* GLOBUS: inter axes; 0: sine cono */
    f32 frequentia;        /* per secundam; 0: sine elastro */
    f32 tarditas;          /* 1: sine oscillatione pervenit; 0: diu
                              oscillat */
    f32 petitum;           /* cursus elastri */
    f32 vis_impulsoris;    /* maxima; 0: sine impulsore */
    f32 velocitas;         /* cursus per secundam; 0: frictio */
} CorporaArticulusRegimen;

/* quae regimen accipit */
#define CORPORA_REGIMEN_FREQUENTIA_MINIMA   0.001f
#define CORPORA_REGIMEN_FREQUENTIA_MAXIMA   1000.0f
#define CORPORA_REGIMEN_TARDITAS_MAXIMA     100.0f
#define CORPORA_REGIMEN_CONUS_MINIMUS       0.02f
#define CORPORA_REGIMEN_CURSUS_MAXIMUS      10000.0f
/* impulsoris: newtonia, aut N m */
#define CORPORA_REGIMEN_VIS_MAXIMA          1.0e9f

/* articulus nunc, vires gradus ultimi */
nomen structura {
    CorporaArticulusGenus genus;
         CorporaManubrium a;
         CorporaManubrium b;
       StereometriaVector locus_a;    /* in mundo; pares nisi
                                         INTERVALLUM aut SULCUS */
       StereometriaVector locus_b;
       StereometriaVector axis;       /* in a, in mundo */
                      f32 vis;
                      f32 momentum;
                      f32 cursus;            /* vide REGIMEN */
                      f32 velocitas;         /* cursus */
                      f32 conus;             /* GLOBUS: inter axes */
                      f32 vis_impulsoris;    /* cum signo, N aut N m */
} CorporaArticulusStatus;

nomen structura {
                          i32 gradus;       /* numeri.gradus */
    CorporaArticulusManubrium articulus;    /* iam vetus */
             CorporaManubrium a;
             CorporaManubrium b;
           StereometriaVector locus;
                          f32 vis;          /* qua ruptus est */
                          f32 momentum;
} CorporaRuptura;

nomen structura {
    i32 capacitas;
    i32 articuli;    /* vivi */
    i32 recusati;    /* capacitas defuit: ab initio */
    i32 rupti;       /* ab initio */
} CorporaArticulorumNumeri;


/*
 * corpora_articulos_parare - mundo locum articulis dare
 *
 * Semel, post corpora_creare: capacitas deinde certa est. Magnitudo
 * status servati hic mutatur.
 *
 * Redde: FALSUM si iam datus est, argumenta prava, memoria deficit
 */
b32
corpora_articulos_parare (
    CorporaMundus* mundus,
          Piscina* piscina,
              i32  capacitas);

/* numquam rumpitur, corpora coniuncta se non tangunt, axis y */
CorporaArticulusMores
corpora_articulus_ordinarius (
    CorporaArticulusGenus genus);

/*
 * corpora_articulum_addere
 *
 * Corpora excitantur.
 *
 * Redde: manubrium nullum si plenum est (numeratur), si argumenta
 * prava sunt, si neutrum corpus MOBILE est aut idem bis datur
 */
CorporaArticulusManubrium
corpora_articulum_addere (
                     CorporaMundus* mundus,
    constans CorporaArticulusMores* mores);

/* FALSUM si manubrium vetus. Corpora excitantur */
b32
corpora_articulum_tollere (
                CorporaMundus* mundus,
    CorporaArticulusManubrium  articulus);

/* FALSUM si manubrium vetus */
b32
corpora_articulum_legere (
       constans CorporaMundus* mundus,
    CorporaArticulusManubrium  articulus,
       CorporaArticulusStatus* status);

/*
 * corpora_articulum_regere - fines, elastrum, impulsorem ponere
 *
 * Quovis tempore inter gradus; regimen totum novum est. Corpora
 * excitantur, nisi idem iam valet: ergo singulis gradibus vocari licet.
 * Si cursus iam extra fines est, sine saltu in eos redit.
 *
 * Redde: FALSUM, et nihil mutatur, si manubrium vetus, si numeri extra
 * CORPORA_REGIMEN_ fines aut imum supra summum, si genus id non habet
 * (FERRUMEN nihil; conus GLOBI solius)
 */
b32
corpora_articulum_regere (
                       CorporaMundus* mundus,
           CorporaArticulusManubrium  articulus,
    constans CorporaArticulusRegimen* regimen);

/* FALSUM si manubrium vetus */
b32
corpora_articuli_regimen (
       constans CorporaMundus* mundus,
    CorporaArticulusManubrium  articulus,
      CorporaArticulusRegimen* regimen);

/* rupturae gradus ultimi, ordine certo; ante gradum sequentem lege */
constans CorporaRuptura*
corpora_rupturae (
    constans CorporaMundus* mundus,
                       i32* numerus);

vacuum
corpora_articulorum_numeri (
        constans CorporaMundus* mundus,
      CorporaArticulorumNumeri* numeri);

#endif /* CORPORA_ARTICULI_H */
