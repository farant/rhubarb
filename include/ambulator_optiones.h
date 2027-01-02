/* ambulator_optiones.h - OPTIONES AMBULATORIS: quid homo in linea
 * mandati dixerit, et quid inde sequatur
 *
 * Pars ludi quaeque structuram et tabulam suam habet
 * (ambulator_nexus_*.h); hic solum quod omnibus commune est: fenestra,
 * oculus, cursus probationum, plagulae. NOVA PARS: linea una in
 * structura Optiones, una in _partes (lib).
 *
 * Lector (optiones_ludi.h) valores ponit; quod ex pluribus partibus
 * simul sequitur functiones _passum, _electionem, _oppidum, _pictorem
 * deinde iudicant, HOC ORDINE.
 *
 * -fenestra      fenestra ordinaria; aliter schirmus totus
 * -schirmus      schirmus totus, etsi memoria -fenestra dicit
 * -occulta LxA   IMAGINES SINE FENESTRA VISA: fenestra creatur sed
 *                non monstratur, et pictor machinae picturam
 *                magnitudine L x A pixelorum verorum pingit (ut
 *                1920x1080; LXIV .. 8192), quantuscumque schirmus
 *                est. -fenestra et -machina secum fert. Cum -imago,
 *                -capturae aut rogatione 'imago' utendum.
 * -altitudo N    pixela nostra ab imo ad summum (ordinaria DXL)
 * -moderamen N   MODERAMEN VERUM (manubrium): I legitur, 0 numquam.
 *                Sine optione: I, sed 0 cum -occulta aut -ficta (homo
 *                fortasse eodem moderamine alibi ludit). Cum -passus
 *                numquam legitur
 * -liber         oculus liber ab initio (ut clavis v semel pressa):
 *                sic -machina sine clavibus per machinam pingit
 * -gyrus G       oculus liber initio G gradus spectat (0 .. 359);
 *                -inclinatio I: gradus (-80 .. 60). -minuta M: cum
 *                -hora, minutae horae (0 .. 59).
 * -specula N     oculus N unitatibus levatur et paulum deorsum
 *                spectat (pictor lucis; ad imagines terrae
 *                longinquae capiendas, non ad ludendum)
 * -secundae N    post N secundas finit
 * -fumus N       N quadra SINE fenestra: horologium fictum (XVI ms per
 *                quadrum), moderamen fictum in orbem ambulat
 * -ficta S       MODERAMEN FICTUM in fenestra (ad imagines sine
 *                manu capiendas): S est series segmentorum puncto
 *                et virgula divisorum, quodque "sx sy dx dy bullae
 *                secundae" - baculi in [-1, 1], bullae ut larva
 *                hexadecimalis (bit = ModeramenBulla), duratio.
 *                Post ultimum segmentum omnia solvuntur.
 *                "@VIA": ITINERARIUM ex plagula (itinerarium.h):
 *                stationes nominatae, gressus ad metam, exspectatio,
 *                iudicium; imagines in -acta aut build/ambulator. In
 *                fine ludus clauditur; statio fracta: exitus I
 * -passus MS     PASSUS FIXUS (passus_fixus.h; ad comparationes):
 *                quadrum quodque tempus ludi MS promovet (I .. C; 0:
 *                ordinarius XVI), quantumcumque temporis veri fluit,
 *                et semper pingitur; cursus iterum actus easdem
 *                picturas dat. Opera terrae et castellorum sine filis
 *                in quadro ipso fiunt; claves, mus, moderamen verum,
 *                sonus et portus rogationum tacent; fenestra focum
 *                non rapit. -ficta et -secundae tempore ludi currunt
 *                (cum XVI: secunda = LXII.V quadra)
 * -quadra N      (cum -passus) post quadrum N exit (primum est I);
 *                sine eo post capturam ultimam
 * -capturae S    (cum -passus) quadra, ut 30,60,120, quae in
 *                BASIS_NNNNNN.png scribuntur (-capturae-via BASIS;
 *                directorium iam adsit). Si qua deest, exitus I.
 * -signatura F   (cum -passus) status ludi friatus in plagulam F:
 *                linea quoque quadro LX et ultimo
 *                (ambulator_signatura.h). Duo cursus iidem easdem
 *                lineas dant; summa omnia quadra complectitur
 * -volumen V     loci et personae; solum legitur. Ordinarium:
 *                assets__ambulator/volumina/mundus.volumen in
 *                bibliotheca rerum (vide -res); si abest, ambulator
 *                recusat et viam nominat, volumen aliud non quaerit
 * -res V         bibliotheca rerum (statuae, soni): aliter variabilis
 *                RHUBARB_ASSETS, aliter ../rhubarb-assets iuxta
 *                arborem, postremo build/soni. Quid desit initio
 *                nominatur (vide bibliotheca_rerum.stml)
 * -additamentum VIA  plagulam additamenti (STML, constitutio_lectio.h)
 *                legere et activare; saepius dari potest (ad VIII).
 *                Exemplum: additamenta/procella.stml. Plagula mala:
 *                causae nominantur, exitus I
 * -editiones N   EDITIONES HOMINIS in tabula communi: I ex
 *                build/ambulator/editiones.volumen leguntur et ibi
 *                servantur; 0 nullae. Ordinarie I, sed 0 cum -passus
 *                (cursus certus quod homo edidit nescit)
 * -memora        ceteras optiones huius lineae meminisse et exire
 *                (ambulator_initium.h): postea bin/ambulator solum eas
 *                accipit, si homo ludit; optio scripta memoriam vincit.
 *                In editionibus huius arboris stat (-editiones 0 eam
 *                neglegit). Sola: memoria deletur
 *
 * USUS:
 *   si (!ambulator_optiones_legere(argc, argv, &optiones, &causa))
 *       causa.usus: auxilium petitum; aliter causa.textus
 *   si (!ambulator_optiones_passum(&optiones)) ...
 */
#ifndef AMBULATOR_OPTIONES_H
#define AMBULATOR_OPTIONES_H

/* <aedilis corpus="lib/ambulator_optiones.c"/> */

#include "latina.h"
#include "ambulator_nexus_aliger.h"
#include "ambulator_nexus_alites.h"
#include "ambulator_nexus_antra.h"
#include "ambulator_nexus_aura.h"
#include "ambulator_nexus_castella.h"
#include "ambulator_nexus_castra.h"
#include "ambulator_nexus_charta.h"
#include "ambulator_nexus_conclavia.h"
#include "ambulator_nexus_electio.h"
#include "ambulator_nexus_officina.h"
#include "ambulator_nexus_oppidum.h"
#include "ambulator_nexus_oves.h"
#include "ambulator_nexus_persona.h"
#include "ambulator_nexus_pictura.h"
#include "ambulator_nexus_pugna.h"
#include "ambulator_nexus_relatio.h"
#include "ambulator_nexus_rogationes.h"
#include "ambulator_nexus_scansio.h"
#include "ambulator_nexus_servata.h"
#include "ambulator_nexus_sonus.h"
#include "ambulator_nexus_stelae.h"
#include "ambulator_nexus_tactus.h"
#include "ambulator_nexus_tempus.h"
#include "ambulator_nexus_terrenum.h"
#include "ambulator_nexus_unda.h"
#include "ambulator_nexus_viae.h"
#include "chorda.h"
#include "optiones_ludi.h"
#include "passus_fixus.h"
#include "piscina.h"

#define AMBULATOR_ADDITAMENTA_MAXIMA  VIII
#define AMBULATOR_INCLINATIO_NULLA    (-C)   /* -inclinatio non data */

nomen structura {
                   b32  in_fenestra;
                   i32  occulta[II];  /* magnitudo picturae; 0: non */
                   s64  altitudo;
                   s64  moderamen;  /* -I: I nisi occulta aut ficta */
    constans character* via_liminis;  /* sine plagula fenestra nigra */
    constans character* via_liminis_imaginis;  /* inspectio */
} OptionesFenestrae;

nomen structura {
    b32 liber;
    s64 gyrus;  /* -I: non datus */
    s64 inclinatio;  /* AMBULATOR_INCLINATIO_NULLA: non data */
    s64 suspicere;  /* imagines caeli; 0: non */
    s64 specula;  /* imagines terrae longinquae; 0: non */
} OptionesOculi;

nomen structura {
                   s64  secundae;
                   s64  fumus;
                   s64  iter;
    constans character* ficta;
                   s64  passus_ms;  /* -I: tempus verum */
                   s64  quadra;  /* 0 non datum */
    constans character* capturae;
    constans character* capturarum_basis;
    constans character* via_signaturae;
           PassusFixus  passus;  /* nullatus: tempus verum */
} OptionesCursus;

nomen structura {
    constans character* via_voluminis;  /* NIHIL: ordinarium */
    constans character* via_rerum;  /* NIHIL: RHUBARB_ASSETS */
        OptionumSeries  additamenta;
                   s64  editiones;  /* -I ordinarie */
                   b32  memoranda;
} OptionesConstitutionis;

nomen structura Optiones {
        constans character*  programma;     /* argv[0] */
                   integer   argumentorum;  /* linea mandati tota */
                 character** argumenta;
         OptionesFenestrae   fenestra;
             OptionesOculi   oculus;
            OptionesCursus   cursus;
    OptionesConstitutionis   constitutio;
        OptionesElectionis   electio;
        OptionesServatorum   servata;
           OptionesTerreni   terrenum;
       OptionesCastellorum   castella;
          OptionesAntrorum   antra;
         OptionesCastrorum   castra;
          OptionesStelarum   stelae;
            OptionesOppidi   oppidum;
        OptionesConclavium   conclavia;
            OptionesViarum   viae;
            OptionesAlitum   alites;
             OptionesOvium   oves;
            OptionesPugnae   pugna;
           OptionesAligeri   aliger;
        OptionesScansionis   scansio;
             OptionesUndae   unda;
           OptionesChartae   charta;
            OptionesTactus   tactus;
          OptionesPersonae   persona;
          OptionesTemporis   tempus;
             OptionesAurae   aura;
              OptionesSoni   sonus;
          OptionesPicturae   pictura;
        OptionesRelationis   relatio;
        OptionesRogationum   rogationes;
         OptionesOfficinae   officina;
} Optiones;

/* FALSUM: @causa errorem nominat, aut auxilium petitum est */
b32
ambulator_optiones_legere (
          integer   argc,
        character** argv,
         Optiones*  optiones,
    OptionesCausa*  causa);

/* auxilium: optiones omnes per partes */
chorda
ambulator_optiones_usus (
    Piscina* piscina);

/* homo ad fenestram sedet: nec occulta, nec ficta, nec fixa */
b32
ambulator_optiones_homo (
    constans Optiones* optiones);

/* homo aut mandatum mundum ipse nominat? -insula sola non nominat */
b32
ambulator_optiones_mundus_dictus (
    constans Optiones* optiones);

/* FALSUM: optiones inter se pugnant; causa in stderr nominata */
b32
ambulator_optiones_passum (
    Optiones* optiones);

vacuum
ambulator_optiones_electionem (
    Optiones* optiones);

vacuum
ambulator_optiones_oppidum (
    Optiones* optiones);

vacuum
ambulator_optiones_pictorem (
    Optiones* optiones);

#endif /* AMBULATOR_OPTIONES_H */
