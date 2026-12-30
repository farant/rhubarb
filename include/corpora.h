/*
 * corpora.h - corpora rigida: mundus qui ea movet
 *
 * Corpora cadunt, se tangunt, labuntur, volvuntur, resiliunt,
 * quiescunt. Formae et moles: corpora_forma.h. Vicinia et tactus
 * (corpora_index.h, corpora_tactus.h) intus adhibentur.
 *
 * MENSURAE: metra, chiliogrammata, secundae. Mores ordinarii pro
 * rebus ab 0.1 ad 10 metrorum electi sunt.
 *
 * GRADUS semper aeque longus (mores.tempus). Tempus verum ludi:
 * passus_fixus.h.
 *
 * GENERA: FIXUM numquam movetur; MOBILE vires et ictus patitur;
 * DUCTUM velocitate a ludo data movetur, nihil id repellit.
 *
 * MANUBRIUM corpus nominat. Corpore sublato manubrium eius vetus
 * nihil iam nominat, etsi locus corpori novo datur.
 *
 * QUIES: corpora se tangentia una quiescunt, cum omnia dimidiam
 * secundam vix mota sunt. Quiescentia fere nihil constant. Ictus,
 * impulsus, fulcrum sublatum ea excitant.
 *
 * LIMITES NOTI: non omnis acervus quiescit. Asser super duobus doliis
 * cum ollis in XIII positionibus e XXIV lente repit (circa 4 mm per
 * secundam). Res levis sub gravi in eam mergitur: pari pondere 29 mm,
 * si superior tricies gravior est 46 mm, centies 69 mm, trecenties
 * 132 mm; milies gravior totam transit, et acervus numquam quiescit. In
 * acervo ergo pondera ne ultra decuplum distent (vide
 * vorago_caverna.c). Sic quoque unus vel duo e centenis acervis
 * moventur: qui quietem poscit, tempus suum ponat neque
 * corpora_numeri solum exspectet. Mensurae:
 * lib/corpora_solutor.worklog.md.
 *
 * CERTITUDO: idem initium et eaedem vocationes eadem bita dant, in
 * omni machina, cum operariis quotlibet aut nullis. corpora_servare
 * totum statum octetis tradit.
 *
 * CAPACITATES certae: quod non capit, recusatur aut numeratur
 * (corpora_numeri). Gradus nihil allocat; cum operariis ordo operum
 * cuique operi piscinam suam creat (opifices.h R2).
 *
 * USUS:
 *   mundus = corpora_creare(piscina, NIHIL, NIHIL);
 *   solum  = corpora_addere(mundus, CORPORA_FIXUM, &situs_soli);
 *   corpora_formam_addere(mundus, solum, &tabula, NIHIL, NIHIL);
 *   saxum  = corpora_addere(mundus, CORPORA_MOBILE, &situs);
 *   corpora_formam_addere(mundus, saxum, &forma, NIHIL, NIHIL);
 *   quoque gradu:
 *     corpora_gradi(mundus, NIHIL);
 *     situs = corpora_situs(mundus, saxum);
 */

#ifndef CORPORA_H
#define CORPORA_H

/* <aedilis corpus="lib/corpora.c"/> */

#include "latina.h"
#include "corpora_clivus.h"
#include "corpora_forma.h"
#include "corpora_solum.h"
#include "opifices.h"
#include "piscina.h"
#include "stereometria.h"

nomen structura CorporaMundus CorporaMundus;

/* omnia ZEPHYRUM: manubrium nullum */
nomen structura {
    i32 index;
    i32 generatio;    /* corporis vivi numquam ZEPHYRUM */
} CorporaManubrium;

nomen enumeratio {
    CORPORA_FIXUM = ZEPHYRUM,
    CORPORA_MOBILE,
    CORPORA_DUCTUM
} CorporaCorporisGenus;

nomen structura {
    i32 corpora;
    i32 formae;
    i32 convexa;    /* solida diversa: paria semel servantur */
    i32 tactus;     /* paria formarum vicinarum */
    i32 eventus;    /* cuiusque generis, per gradum */
} CorporaCapacitas;

nomen structura {
    StereometriaVector gravitas;
                   f32 tempus;               /* gradus, secundae */
                   i32 subgradus;
                   f32 tactus_frequentia;    /* quam rigidus tactus */
                   f32 tactus_lentor;        /* I: sine resultu */
                   f32 velocitas_expellendi; /* penetratio quam cito
                                                solvatur */
                   f32 margo;                /* spatium quo tactus
                                                praeparatur */
                   f32 laxitas;              /* penetratio quae manet */
                   f32 limen_resultus;       /* lentius non resilit */
                   f32 limen_ictus;          /* lentius tacetur */
                   f32 quies_velocitas;
                   f32 quies_tempus;
                   f32 velocitas_maxima;
                   f32 limes_cadendi;        /* altitudo y infra quam
                                                corpus cecidisse
                                                nuntiatur */
} CorporaMores;

nomen structura {
    f32 densitas;     /* chiliogrammata per metrum cubicum */
    f32 frictio;      /* paris: radix producti */
    f32 resultus;     /* 0 .. I; paris: maior */
    f32 volutatio;    /* resistentia volutationis, metra; paris:
                         maior */
} CorporaMateria;

nomen structura {
      CorporaManubrium a;            /* nullum: solum */
      CorporaManubrium b;
    StereometriaVector locus;
    StereometriaVector normalis;     /* ab a ad b */
                   f32 velocitas;    /* accessus ante ictum */
                   f32 impulsus;     /* summa gradus */
} CorporaIctus;

/* solum planum infinitum cum foramine: unum in mundo, corpus non est.
 * solum.foramen: initium, sine velocitate */
nomen structura {
      CorporaSolum solum;
    CorporaMateria materia;             /* densitas neglegitur */
               f32 frictio_parietis;    /* loco materiae frictionis */
               f32 celeritas_maxima;    /* foraminis */
               f32 accretio_maxima;     /* radii, per secundam */
} CorporaSoliMores;

/* solum inaequale: aut hoc aut planum. Genera superficiei
 * (corpora_clivus.h) materias nominant; genus ultra seriem: materia
 * prima. Densitas neglegitur */
nomen structura {
              CorporaClivus* clivus;       /* vocantis: mundo vivat */
    constans CorporaMateria* materiae;    /* copiantur; NIHIL: una
                                           * ordinaria */
                        i32 materiarum;   /* CORPORA_CLIVI_MATERIAE */
} CorporaCliviMores;

#define CORPORA_CLIVI_MATERIAE  XVI

/* cur foramen peti non possit */
nomen enumeratio {
    CORPORA_FORAMEN_LICET = ZEPHYRUM,
    CORPORA_FORAMEN_SINE_SOLO,
    CORPORA_FORAMEN_IN_CLIVO        /* ora solum planum poscit */
} CorporaForaminisCausa;

/* cur status reddi non possit */
nomen enumeratio {
    CORPORA_RESTITUTIO_LICET = ZEPHYRUM,
    CORPORA_RESTITUTIO_ALIENA,        /* magnitudo, versio, capacitas */
    CORPORA_RESTITUTIO_CORRUPTA,      /* summa probatoria */
    CORPORA_RESTITUTIO_SINE_CLIVO,    /* mundo clivus deest */
    CORPORA_RESTITUTIO_CLIVUS_ALIUS,  /* altitudines aliae */
    CORPORA_RESTITUTIO_EXACTI         /* locus exactis deest: vide
                                         corpora_articulos_exactos_parare
                                         */
} CorporaRestitutionisCausa;

/* gradus ultimus et status praesens */
nomen structura {
    i32 corpora;
    i32 vigilantia;            /* MOBILIA non quiescentia */
    i32 formae;
    i32 convexa;
    i32 paria;                 /* capsae vicinae */
    i32 tangentia;
    i32 insulae;               /* vigilantes */
    i32 insula_maxima;         /* corpora in ea */
    i32 paria_omissa;          /* capacitas tactuum defuit: ab initio */
    i32 eventus_omissi;        /* ab initio */
    i32 sistuntur;             /* celeria ante fixum retenta: ab
                                  initio */
    i32 gradus;
} CorporaNumeri;


/* ==================================================
 * MUNDUS
 * ================================================== */

CorporaCapacitas
corpora_capacitas_ordinaria (
    vacuum);

CorporaMores
corpora_mores_ordinarii (
    vacuum);

/* MUNDUS RERUM MINUTARUM: nummi, catini, pocula in mensa. Ut
 * ordinarii, sed laxitas 0.5 mm, tactus 120 Hz, subgradus XII.
 *
 * Quando: res tenues (infra 5 cm crassae) aut acervi earum. Moribus
 * ordinariis acervus talis in se subsidit: quinque nummi 12 x 2 cm
 * 35 mm, his moribus infra 5 mm (ad 1 mm per superficiem).
 * Pretium: gradus fere duplum temporis poscit (dormientes nihil).
 * XII, non VIII: cum VIII decem nummi numquam quiescunt et lente ad
 * latus repunt. Usque ad XV nummos probatum.
 * Fines: nummi veri (2 mm crassi) etiam sic nimis subsidunt: maiores
 * finge (2 cm), aut laxitas 0.2 mm, tactus 240 Hz, subgradus XVI.
 * Mundo toti dantur (corpora_creare), non singulis corporibus */
CorporaMores
corpora_mores_minuti (
    vacuum);

/* densitas M, frictio 0.6, sine resultu et resistentia */
CorporaMateria
corpora_materia_ordinaria (
    vacuum);

/*
 * corpora_creare - mundus vacuus
 *
 * @capacitas, @mores: NIHIL = ordinaria
 *
 * Redde: NIHIL si argumenta prava aut memoria deficit
 */
CorporaMundus*
corpora_creare (
                       Piscina* piscina,
     constans CorporaCapacitas* capacitas,
         constans CorporaMores* mores);

/* omnia tollere; manubria omnia vetera fiunt */
vacuum
corpora_vacare (
    CorporaMundus* mundus);

/*
 * corpora_gradi - gradus unus
 *
 * @opifices: NIHIL = in hoc filo solo. Aliter pars laboris operariis
 * datur; bita eadem. Ordo vacuus sit oportet et vocantis.
 */
vacuum
corpora_gradi (
    CorporaMundus* mundus,
         Opifices* opifices);

vacuum
corpora_numeri (
    constans CorporaMundus* mundus,
             CorporaNumeri* numeri);


/* ==================================================
 * CORPORA
 * ================================================== */

/*
 * corpora_addere - corpus sine forma
 *
 * @situs: ubi origo corporis (non centrum molis) sit
 *
 * Redde: manubrium nullum si mundus plenus aut situs non finitus
 */
CorporaManubrium
corpora_addere (
             CorporaMundus* mundus,
      CorporaCorporisGenus  genus,
     constans CorporaSitus* situs);

/*
 * corpora_formam_addere - forma corpori adiungitur
 *
 * @situs: formae in corpore; NIHIL = in origine
 * @materia: NIHIL = ordinaria
 *
 * Solidum convexum COPIATUR: vocans id statim abicere licet. Moles
 * corporis ex omnibus formis iterum computatur.
 *
 * Redde: FALSUM si manubrium vetus, argumenta prava, capacitas deest
 */
b32
corpora_formam_addere (
              CorporaMundus* mundus,
           CorporaManubrium  corpus,
      constans CorporaForma* forma,
      constans CorporaSitus* situs,
    constans CorporaMateria* materia);

/* FALSUM si manubrium vetus. Quae corpus tangebant excitantur */
b32
corpora_tollere (
       CorporaMundus* mundus,
    CorporaManubrium  corpus);

b32
corpora_vivit (
    constans CorporaMundus* mundus,
          CorporaManubrium  corpus);

/* ubi origo corporis sit; identitas si manubrium vetus */
CorporaSitus
corpora_situs (
    constans CorporaMundus* mundus,
          CorporaManubrium  corpus);

/* corpus transferre, non movere: velocitas manet, nihil percutitur */
b32
corpora_situm_ponere (
             CorporaMundus* mundus,
          CorporaManubrium  corpus,
     constans CorporaSitus* situs);

/* velocitas centri molis, et angularis (radiantes per secundam) */
StereometriaVector
corpora_velocitas (
    constans CorporaMundus* mundus,
          CorporaManubrium  corpus);

StereometriaVector
corpora_velocitas_angularis (
    constans CorporaMundus* mundus,
          CorporaManubrium  corpus);

/* MOBILE excitatur; DUCTUM sic movetur; FIXUM recusatur */
b32
corpora_velocitatem_ponere (
         CorporaMundus* mundus,
      CorporaManubrium  corpus,
    StereometriaVector  velocitas,
    StereometriaVector  angularis);

/* impulsus (N s) in puncto mundi; MOBILE solum */
b32
corpora_impellere (
         CorporaMundus* mundus,
      CorporaManubrium  corpus,
    StereometriaVector  impulsus,
    StereometriaVector  locus);

b32
corpora_excitare (
       CorporaMundus* mundus,
    CorporaManubrium  corpus);

b32
corpora_quiescit (
    constans CorporaMundus* mundus,
          CorporaManubrium  corpus);


/* ==================================================
 * SOLUM
 * ================================================== */

/* altitudo ZEPHYRUM, foramen clausum */
CorporaSoliMores
corpora_solum_ordinarium (
    vacuum);

/*
 * corpora_solum_ponere - solum mundo dare aut mutare
 *
 * @mores: NIHIL = solum tollere
 *
 * Foramen statim ibi est. MOBILIA omnia excitantur.
 *
 * Redde: FALSUM (nihil mutato) si argumenta prava aut mundus clivum
 * habet
 */
b32
corpora_solum_ponere (
                CorporaMundus* mundus,
    constans CorporaSoliMores* mores);

/*
 * corpora_foramen_petere - quo foramen eat et quantum fiat
 *
 * Quoque gradu eo progreditur, non celerius quam mores sinunt; manet
 * dum aliud petitur. Clausum (radius ZEPHYRUM) statim transfertur.
 * Sola corpora quae foramen attingit excitantur.
 *
 * Redde: FALSUM si solum deest, si inaequale est, aut argumenta prava
 * (corpora_foramen_causa)
 */
b32
corpora_foramen_petere (
    CorporaMundus* mundus,
              f32  x,
              f32  z,
              f32  radius);

CorporaForaminisCausa
corpora_foramen_causa (
    constans CorporaMundus* mundus);

/*
 * corpora_clivum_ponere - solum inaequale mundo dare aut mutare
 *
 * @mores: NIHIL = tollere
 *
 * MOBILIA omnia excitantur. Clivus in statu servato NON est, sed ex
 * altitudinibus iterum struitur: corpora_restituere mundum poscit cui
 * clivus iam datus est, et tum eadem bita sequuntur.
 *
 * Redde: FALSUM (nihil mutato) si argumenta prava aut mundus solum
 * planum habet
 */
b32
corpora_clivum_ponere (
                 CorporaMundus* mundus,
    constans CorporaCliviMores* mores);

/* genus superficiei in loco (ictus->locus, ex.gr.); solum planum aut
 * nullum: ZEPHYRUM */
i32
corpora_superficies (
    constans CorporaMundus* mundus,
        StereometriaVector  locus);

/* foramen nunc; velocitates gradus ultimi. Nullum si solum deest */
CorporaForamen
corpora_foramen (
    constans CorporaMundus* mundus);

/* moles; inertia circa centrum axibus corporis. Nullata nisi MOBILE */
CorporaMoles
corpora_moles (
    constans CorporaMundus* mundus,
          CorporaManubrium  corpus);


/* ==================================================
 * EVENTUS gradus ultimi (ante gradum proximum legendi)
 * ================================================== */

/* ictus tactuum novorum; ordo certus */
constans CorporaIctus*
corpora_ictus (
    constans CorporaMundus* mundus,
                       i32* numerus);

/* quae in gradu ultimo quiescere coeperunt */
constans CorporaManubrium*
corpora_sopita (
    constans CorporaMundus* mundus,
                       i32* numerus);

/* quae infra limitem cadendi venerunt: semel quodque */
constans CorporaManubrium*
corpora_lapsa (
    constans CorporaMundus* mundus,
                       i32* numerus);


/* ==================================================
 * SERVARE
 * ================================================== */

/* octeti quos status occupat: idem quamdiu mundus vivit */
memoriae_index
corpora_status_magnitudo (
    constans CorporaMundus* mundus);

/* Redde: FALSUM si @octeti minores magnitudine */
b32
corpora_servare (
    constans CorporaMundus* mundus,
                    vacuum* status,
            memoriae_index  octeti);

/*
 * corpora_restituere - statum servatum reddere
 *
 * Mundus eiusdem capacitatis esse debet; mores servati redeunt.
 *
 * CLIVUS: status servatus summam altitudinum tenet, et mundus cuius
 * clivus alius est recusatur. Probatur
 *   tabula       tota, cum generibus
 *   functio      cella sub quoque corpore, et locus reticuli. Quod
 *                procul a corporibus differt NON invenitur
 *   utraque      materiae clivi
 * Functio quae in alia machina alia bita dat (vide corpora_clivus.h)
 * ibi ergo recusatur: talis altitudines suas ut tabulam servet.
 * Status ante hanc probationem servati sine ea accipiuntur.
 *
 * Redde: FALSUM (mundo intacto) si magnitudo, versio, capacitas,
 * summa probatoria aut clivus non convenit
 */
b32
corpora_restituere (
      CorporaMundus* mundus,
    constans vacuum* status,
     memoriae_index  octeti);

/* quid corpora_restituere de hoc statu iudicet; nihil mutat */
CorporaRestitutionisCausa
corpora_restitutionis_causa (
    constans CorporaMundus* mundus,
           constans vacuum* status,
            memoriae_index  octeti);

/* digestum status totius: duo mundi pares idem dant */
i32
corpora_digestum (
    constans CorporaMundus* mundus);

/* status intus consentit? (indices, ordines, numeri): probationibus */
b32
corpora_sani (
    constans CorporaMundus* mundus);

#endif /* CORPORA_H */
