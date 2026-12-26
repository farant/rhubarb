/* ambulator - mundus ($world) ut programma proprium, schirmo toto,
 * moderamine ductus (project-specs/fenestra-windows-spec.md V.5;
 * issues/00634 res VII). Regulae in lib/ambulator.c et
 * lib/mundus_latus.c; hic fenestra, fons moderaminum, horologium et
 * argumenta sola.
 *
 * Usus:
 *
 *   ambulator [-volumen V] [-fenestra] [-altitudo N] [-secundae N]
 *             [-imago VIA] [-acta DIR] [-machina] [-machina-plana]
 *             [-sine-machina] [-liber]
 *             [-terrenum SEMEN [-plaga P] [-radius N]
 *              [-initium-x X] [-initium-z Z] [-vestita]
 *              [-operarii N] [-oves N] [-acies N] [-pulvis 0|1]
 *              [-cadentia 0|1] [-aura 0..4] [-nubes 0..100]
 *              [-rogationes 0|1]
 *              [-additamentum VIA]... [-editiones 0|1]
 *        ambulator -rogare VERBUM
 *              [-castellum SEMEN [-castelli-genus 0..4]
 *               [-castelli-aetas 0..16] [-castelli-lapis 0..2]
 *               [-castelli-textura 0|1]]
 *              [-gramen N] [-gramen-densitas N] [-ventus N] [-lactea N]
 *              [-longinqua N]
 *              [-tempus-anni 0..3] [-tempus-dies N]
 *              [-sonus 0..200] [-soni VIA] [-res VIA]
 *              [-limen PLAGULA] [-limen-imago PLAGULA]
 *              [-suspicere GRADUS] [-specula UNITATES]
 *              [-transitus UNITATES]]
 *             [-genitor TITULUS [-tempus T] [-semen N]
 *              [-mundus PLAGULA]]
 *             [-hora H] [-dies SECUNDAE]
 *             [-passus MS [-quadra N]
 *              [-capturae N,N,... -capturae-via BASIS]]
 *   ambulator -fumus N [-volumen V] [-altitudo N] [-imago VIA]
 *             [-acta DIR]
 *
 * -volumen V     loci et personae (ordinarium build/mundus.volumen,
 *                quod tools/mundus_volumen.sh struit); solum legitur
 * -res V         bibliotheca rerum (statuae, soni): aliter variabilis
 *                RHUBARB_ASSETS, aliter ../rhubarb-assets iuxta
 *                arborem, postremo build/soni. Quid desit initio
 *                nominatur (vide bibliotheca_rerum.stml)
 * -soni V        plagulae soni ex V SOLA
 * -fenestra      fenestra ordinaria; aliter schirmus totus
 * -altitudo N    pixela nostra ab imo ad summum (ordinaria DXL)
 * -secundae N    post N secundas finit
 * -fumus N       N quadra SINE fenestra: horologium fictum (XVI ms per
 *                quadrum), moderamen fictum in orbem ambulat
 * -imago VIA     quadrum ultimum ut PNG in fine scribitur
 * -acta DIR      DIR/ambulator.acta lineas accipit; dum currit, si
 *                DIR/petitio apparet, quadrum in DIR/ambulator.png
 *                scribitur et petitio deletur
 * -machina       pictor machinae graphicae cum luce ab initio (vide
 *                infra)
 * -machina-plana pictor machinae sine luce (pictura programmatis)
 * -sine-machina  machina graphica non creatur: via vetus tota
 * -terrenum N    SOLUM SINE FINE ex semine N (terrenum_tesserae.h):
 *                locus voluminis non legitur; tesserae circa personam
 *                struuntur (una per quadrum) et procul dimittuntur.
 *                Pictor machinae solus solum videt (-machina -liber).
 * -plaga P       pinetum (ordinarium) aut palus
 * -radius N      tesserae pictae in quamque partem (I .. V; V)
 * -hora H        DIES ET NOX (diurnum.h): hora diei initio (0 ..
 *                XXIII); sine -dies horologium stat. Pictor lucis
 *                solus diem et noctem videt. Claves t et T horam
 *                unam promovent et reducunt (et horologium, si non
 *                datum, a meridie incipiunt)
 *                Clavis n lucem SPECULAREM (nitor et metallum
 *                materiarum) tollit et reddit.
 *                Clavis m TABULAS materiarum (relevum,
 *                asperitas, occlusio) tollit et reddit.
 * -dies N        dies totus N secundas durat; sine -hora ab hora
 *                IX incipit
 * -ficta S       MODERAMEN FICTUM in fenestra (ad imagines sine
 *                manu capiendas): S est series segmentorum puncto
 *                et virgula divisorum, quodque "sx sy dx dy bullae
 *                secundae" - baculi in [-1, 1], bullae ut larva
 *                hexadecimalis (bit = ModeramenBulla), duratio.
 *                Post ultimum segmentum omnia solvuntur.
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
 * -castella 0|1  CASTELLA in terra infinita (castella-spec gradus VI;
 *                ordinarie 1): cellae situum, situs terrae aptati,
 *                formae humi et muri eorum (opus operarii per situm).
 *                -ad-castellum: initium iuxta situm proximum.
 * -castellum S   CASTELLUM RUINOSUM unum (castella-spec gradus IV),
 *                semine S, prope initium: forma humi
 *                eius in terram ponitur, muri pinguntur et ambulantur.
 *                -castelli-genus: 0 anulus, I promunturium, II rupes,
 *                III litus, IV specula (aliter e semine); -castelli-
 *                aetas: 0 novum .. XVI (ordinaria X); -castelli-lapis:
 *                0 granitum, I arenarius, II calcarius; -castelli-
 *                textura 0: colores plani sine tegulis. Initium XVI
 *                unitates ANTE PORTAM stat (sine porta: extra murum);
 *                -castelli-distantia N: centrum potius N unitates
 *                ante initium (-z)
 * -longinqua N   TERRA LONGINQUA (cum -terrenum, pictor lucis): anulus
 *                tesserarum latarum (CXXVIII unitates, solum solum)
 *                usque ad N tesseras latas circa focum; sub tesseris
 *                propinquis vivis non pingitur. 0 nulla; VIII
 *                ordinarium (circa M unitates)
 * -pulvis N      PULVIS SUB PEDIBUS: I (ordinarium) glebae parvae
 *                surgunt ubi persona ambulat, currit, descendit aut
 *                icit - pulvis coloris soli, nix hieme, guttae in
 *                vado; 0 nullus.
 * -cadentia N    RES CADENTES: I (ordinarium) nix hieme cadit et
 *                folia autumno ex arboribus latifoliis; in arca
 *                circa personam vivunt et eam sequuntur; 0 nullae.
 * -rogationes N  PORTUS ROGATIONUM: I (ordinarium) ambulator in
 *                127.0.0.1 audit et numerum portus in
 *                build/ambulator/portus.txt scribit. Verba: locus,
 *                status, castella, mandatum, imago NOMEN.png (in
 *                build/ambulator/), valores [PRAEFIXUM], valor
 *                NOMEN, explica NOMEN (tabula communis,
 *                ambulator_constitutio.h). Haec nihil in ludo mutant.
 *                'mandatum' optiones dat quibus ambulator alter
 *                eundem visum repetit. Si alius ambulator iam ex
 *                eodem directorio audit, hic id dicit et sine portu
 *                currit. 0: portus non aperitur.
 *                II: IUSSA quoque accipit, quae ludum currentem
 *                mutant (ambulator_iussum.h): i X Z, specta G [I],
 *                hora H, tempus-anni N, aura N [1], nubes N. Rogatio
 *                'status' dat 'saltus' (I dum saltus iussus
 *                pendet: tesserae circa metam per quadra struuntur)
 *                et quadra_quieta (tot quadra nihil structum est).
 * -occulta LxA   IMAGINES SINE FENESTRA VISA: fenestra creatur sed
 *                non monstratur, et pictor machinae picturam
 *                magnitudine L x A pixelorum verorum pingit (ut
 *                1920x1080; LXIV .. 8192), quantuscumque schirmus
 *                est. -fenestra et -machina secum fert. Cum -imago,
 *                -capturae aut rogatione 'imago' utendum.
 * -gyrus G       oculus liber initio G gradus spectat (0 .. 359);
 *                -inclinatio I: gradus (-5 .. 60). -minuta M: cum
 *                -hora, minutae horae (0 .. 59).
 * -rogare VERBUM  PARS ROGANTIS (solum argumentum): ambulatorem
 *                CURRENTEM rogat, responsum imprimit et exit; nulla
 *                fenestra aperitur. Ex radice repositorii vocandum.
 * -additamentum VIA  plagulam additamenti (STML, constitutio_lectio.h)
 *                legere et activare; saepius dari potest (ad VIII).
 *                Exemplum: additamenta/procella.stml. Plagula mala:
 *                causae nominantur, exitus I
 * -editiones N   EDITIONES HOMINIS in tabula communi: I ex
 *                build/ambulator/editiones.volumen leguntur et ibi
 *                servantur; 0 nullae. Ordinarie I, sed 0 cum -passus
 *                (cursus certus quod homo edidit nescit)
 * -aura N        AURA COACTA (terra infinita): 0 serena, I nubila,
 *                II pluvia, III imber, IV nix; statim plena et non
 *                mutatur. Sine optione aura ex semine, tempore anni
 *                et parte diei eligitur et lente mutatur: solem
 *                obscurat, caelum et nebulam griseat, ventum auget;
 *                nix cadit solum cum ningit.
 * -acies N       ACIES VISUS (pictor lucis): 0 nulla; I res procul
 *                hebetantur; II fascia media picturae sola acuta
 *                ("tilt-shift"); III (ordinarium) acies tenuis
 *                circa personam, ante et post eam hebes, ex
 *                profunditate vera (mundus ut exemplar parvum).
 *                In modis I et III, dum tormentum dirigitur, fascia.
 *                Clavis f modos in orbem commutat.
 * -specula N     oculus N unitatibus levatur et paulum deorsum
 *                spectat (pictor lucis; ad imagines terrae
 *                longinquae capiendas, non ad ludendum)
 * -transitus N   ORA inter terram propinquam et longinquam, N
 *                unitatum (ordinarius XXXII; 0: margo durus, ut
 *                ante gradum III): res propinquae per oram tremore
 *                pixelorum in longinquas transeunt, et ora super
 *                tesseras advenientes lente transit
 * -liber         oculus liber ab initio (ut clavis v semel pressa):
 *                sic -machina sine clavibus per machinam pingit
 *
 * PICTOR MACHINAE (project-specs/pictura-gpu-spec.md, gradus III): ubi
 * pictrix corpus habet (Windows, macOS), fenestra per eam
 * praesentatur, et visu libero mundus per machinam graphicam pingi
 * potest: clavis P pictores in orbem commutat (bulla B moderaminis
 * non iam: ea icit): programma, machina
 * cum luce (gradus IV et V: caelum, sol, umbrae, nebula, tonus),
 * machina plana (eadem
 * pictura ac programmatis). Visu fixo et intus pictor programmatus
 * manet. Alibi (pictrix_creare NIHIL) omnia ut antea.
 *
 * Machina cum luce: clavis O metam monstratam commutat (pictura
 * finalis, deinde quaeque meta ordinis: lux ante tonum, profunditas,
 * tabula umbrarum); claves 1 .. 5 transitus umbrarum, caeli, scaenae,
 * nebulae et toni exstinguunt et accendunt.
 *
 * INDEX PROIECTORUM: bulla selectionis moderaminis (sinistra duarum
 * mediarum) aut Tab, extra mundum probationis, indicem genitorum
 * aperit (crux aut sagittae eligunt, A aut Enter agit, B aut
 * Backspace redit, Esc claudit). Proiectum electum: 'parameters'
 * (mundus ordinarius et tabella), mundi probationis ex plagulis
 * genitores/TITULUS/mundi (.stml: vide genitor_scaena_plagula.h),
 * ELECTA ex genitores/TITULUS/electa (genitor_electa.h: electum
 * in tabellam sumitur), et reditus. Mundus probationis ex quovis
 * loco aperitur; 'back to the
 * world' in solum generatum (ubi persona stabat) aut in locum
 * voluminis reducit.
 *
 * TABELLA GENITORIS (in mundo probationis; -genitor eum ab initio
 * aperit): bulla selectionis aut Tab tabellam parametrorum aperit et
 * claudit; B (Esc) ex tabella ad indicem proiecti it. Aperta: crux
 * sursum et deorsum (sagittae) ordinem eligit,
 * sinistrorsum et dextrorsum valorem mutat (tenta iterat), trahente
 * sinistro tento dispersionem (claves [ et ]); X (r)
 * semen novum; Y (Backspace) ordinem restituit; umeri (virgula et
 * punctum) tempus anni movent; A (Enter) statum ut ELECTUM novum
 * servat (genitores/TITULUS/electa/electum_NNN.stml; nota in
 * angulo nomen dat). Persona stat dum tabella aperta est.
 * Quaeque mutatio scaenam statim restruit; persona locum
 * tenet (nisi res sub ea nascitur: tunc in locum proximum liberum
 * movetur). Plagula recusata causam in nota monstrat.
 * Status (valores, dispersiones, semen, tempus, locus, electum
 * ultimum) quaque
 * mutatione in build/genitor/status.txt scribitur; -resumere eum ab
 * initio relegit.
 *
 * Moderamen et claves: include/ambulator.h. Exitus: Esc, Menu
 * moderaminis, aut clausura fenestrae. Ex radice repositorii currendum
 * (manifestum apps/mundus/organum.stml).
 * Codex exitus: 0 bene; 1 fractum (causa nominata); 2 usus.
 *
 * Aedificatio: ./tools/ambulator_struere.sh, in Windows
 * ./tools/windows/instrumentum_struere.sh ambulator */
/* plagula provenientiae (fabrica T7): '-provenientia' respondetur */
/* <aedilis obiectum="build/fabrica/provenientia/ambulator.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "internamentum.h"
#include "filum.h"
#include "thema.h"
#include "volumen.h"
#include "fenestra.h"
#include "fenestra_tempus.h"
#include "delineare_mandata.h"
#include "ludus_fenestra.h"
#include "moderamen.h"
#include "moderamen_introitus.h"
#include "moderamen_fons.h"
#include "ambulator.h"
#include "lectiones.h"
#include "imago.h"
#include "imago_opus.h"
#include "dithering.h"
#include "imago_png.h"
#include "pictrix.h"
#include "statua_pictrix.h"
#include "terrenum.h"
#include "terrenum_tesserae.h"
#include "terrenum_longinqua.h"
#include "granitum_superficies.h"
#include "genitor.h"
#include "genitores.h"
#include "genitor_acer.h"
#include "genitor_conifera.h"
#include "genitor_scaena.h"
#include "genitor_tabella.h"
#include "genitor_index.h"
#include "genitor_scaena_plagula.h"
#include "genitor_electum.h"
#include "genitor_electa.h"
#include "iter_directoria.h"
#include "diurnum.h"
#include "provenientia.h"
#include "opifices.h"
#include "grex.h"
#include "castella_herbae.h"
#include "particulae.h"
#include "ambulator_constitutio.h"
#include "aura.h"
#include "auscultator.h"
#include "bibliotheca_rerum.h"
#include "ambulator_iussum.h"
#include "passus_fixus.h"
#include "statua_structor.h"
#include "mundus.h"
#include "castella_situs.h"
#include "castella_terra.h"
#include "castella_statua.h"
#include "gramen.h"
#include "mixtura.h"
#include "auditus.h"
#include "sonitus.h"
#include "sonus_loci.h"
#include "sonus_wav.h"
#include "sors.h"

#define SONUS_OVIUM_MAXIMA  XXIV
#define SONUS_SEGMENTA_MAXIMA  VIII  /* voces ex una plagula */
#include "statua_glb.h"
#include "statuae_repositorium.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define VOLUMEN_ORDINARIUM   "build/mundus.volumen"
#define ALTITUDO_ORDINARIA   540
#define ALTITUDO_MINIMA      64
#define ALTITUDO_MAXIMA      4320
#define MORA_QUADRI          XVI      /* ms */
#define VIA_MAXIMA           M
#define MENSURA_PISCINAE     (XVI * MXXIV * MXXIV)
#define FENESTRA_LATITUDO    960
#define FENESTRA_ALTITUDO    540
/* fumus: quadra per orbem ambulationis */
#define FUMI_ORBIS           CC
#define CIRCULUS             6.2831853f
/* partes (pictiones) per quadrum summum: locus circa MDC habet */
#define PICTIONES_MAXIMAE    16384
#define HOROLOGIUM_TABULAE   ZEPHYRUM
#define PICTOR_PROGRAMMA     ZEPHYRUM
#define PICTOR_LUCIS         I
#define PICTOR_PLANUS        II
#define TRANSITUS_LUCIS      VII   /* transitus viae lucis */
/* acies visus (clavis f, optio -acies): modi */
#define ACIES_NULLA          ZEPHYRUM
#define ACIES_PROFUNDA       I     /* procul hebes; tormentum
                                    * dirigens: fascia */
#define ACIES_FASCIA         II    /* semper fascia ("tilt-shift") */
#define ACIES_EXEMPLAR       III   /* acies tenuis circa personam:
                                    * ante ET post eam hebes (mundus
                                    * ut exemplar parvum, sed ex
                                    * profunditate vera) */
#define ACIES_MODI           IV
#define ACIES_LONGE_MORA     0.45f /* secundae: acies it et redit */
#define ACIES_LONGE_FINIS    2000000.0f /* ultra caelum umbratoris */
#define PICTORES             III
/* solum sine fine: ubi persona incipit; locatae summae quadri */
#define TERRENI_INITIUM      128.0f
#define INITIUM_MAXIMUM      100000
#define TERRENI_RADIUS       V
/* tesserae et moles earum, deinde corpora */
#define SAXA_LOCATA_MAXIMA   16384
#define ARBORES_LOCATAE_MAXIMAE  8192
#define BETULARUM_FORMAE     X
#define ACERUM_AETATES       VIII   /* per gradum aperturae */
#define ACERUM_GRADUS        II     /* silvae, campi */
/* pulvis sub pedibus: particulae vivae summae et genera (colores) */
#define PULVIS_MAXIMUS       DXII
#define PULVERIS_GENERA      V
/* ventus scaenae (flexio herbae) in celeritatem particularum */
#define VENTUS_PULVERIS      12.0f
/* res cadentes (nix, folia): particulae vivae summae, genera
 * (nix et quattuor colores foliorum), nix simul viva, dimidium latus
 * arcae circa personam */
#define CADENTIA_MAXIMA      2560
#define CADENTIA_GENERA      VI
#define CADENS_PLUVIA        V
/* guttae pluviae in imbre pleno; vita brevis, ergo multae quoque
 * quadro nascuntur */
#define PLUVIAE_NUMERUS      2400
#define PLUVIAE_CELERITAS    17.0f
#define PLUVIAE_VITA         1.5f
#define PLUVIAE_LATITUDO     0.03f
#define PLUVIAE_LONGITUDO    0.9f
/* arca pluviae minor quam nivis: guttae tenues procul non videntur,
 * ergo prope oculum densae sint */
#define PLUVIAE_ARCA         14.0f
/* celeritas lateralis guttae per unitatem venti */
#define VENTUS_PLUVIAE       14.0f
#define CADENS_NIX           ZEPHYRUM
#define CADENS_FOLIUM        I
#define NIVIS_NUMERUS        1800
/* quam umidus locus sit (aura): terra nondum loca umida et arida
 * distinguit, ergo ubique medius */
/* nubes: unitates per secundam pro vento I; mutatio formae per
 * secundam */
#define NUBIUM_CELERITAS 6.0f
#define NUBIUM_UMBRAE    0.7f   /* vis umbrarum nubium in terra */
#define NUBIUM_MUTATIO 0.004f
#define LOCUS_UMIDUS         0.5f
#define CADENTIUM_ARCA       26.0f
#define LOCATAE_MAXIMAE      (III * TERRENUM_TESSERAE_MAXIMAE + XXXII \
                              + PULVIS_MAXIMUS + CADENTIA_MAXIMA \
                              + CASTELLA_SITUS_LOCI \
                              + SAXA_LOCATA_MAXIMA \
                              + ARBORES_LOCATAE_MAXIMAE \
                              + GREX_ANIMALIA_MAXIMA \
                              + TERRENUM_TESSERAE_OPERA_MAXIMA \
                              + TERRENUM_LONGINQUA_MAXIMAE)
/* castellum (-castellum): initium tot unitates extra portam; sine
 * porta, tot extra murum extremum */
#define CASTELLI_ANTE_PORTAM 16.0f
/* oves: scala ad formam personae (alta II) relata; radius circa
 * personam intra quem greges vivunt */
#define OVIS_SCALA           0.55f
#define OVIUM_RADIUS         90.0f
/* formae saxorum graniti semel genitae pro saxis terreni */
#define SAXORUM_FORMAE       VIII
#define SCAENAE_PISCINA      (XLVIII * MXXIV * MXXIV)
/* tabella: margo; crux tenta post moram iterat (ms) */
#define TABELLAE_MARGO       VIII
#define TABELLAE_MORA        350
#define TABELLAE_ITERATIO    70
/* status tabellae: quaque mutatione scribitur (Claudius eum legit;
 * -resumere eum relegit) */
#define STATUS_DIRECTORIUM   "build/genitor"
#define STATUS_VIA           "build/genitor/status.txt"
/* ROGATIONES: ambulator currens in portu locali (127.0.0.1 tantum)
 * rogationes textuales audit (auscultator.h); numerus portus hic
 * scribitur. Imagines rogatae in directorium idem tantum eunt */
#define ROGATIONUM_DIRECTORIUM  "build/ambulator"
#define ROGATIONUM_VIA          "build/ambulator/portus.txt"
#define ROGATIONUM_RESPONSUM    4096

/* tabula communis: acta editionum, additamenta lineae mandati */
#define EDITIONUM_DIRECTORIUM   "build/ambulator"
#define EDITIONUM_VIA           "build/ambulator/editiones.volumen"
#define ADDITAMENTA_MAXIMA      VIII
/* -inclinatio non data */
#define INCLINATIO_NULLA        (-C)
#define STATUS_CAPACITAS     (XVI * MXXIV)
#define TRAHENS_TENTUS       C
#define MUNDI_MAXIMI         XVI
#define ELECTA_MAXIMA        XVI
/* nota (servatum, recusatum) tot ms manet */
#define NOTAE_MORA           6000
#define PLAGULAE_VIA_MAXIMA  CLX
#define PLAGULAE_PISCINA     (IV * MXXIV * MXXIV)
#define FORMAE_LUCI          GENITOR_SCAENA_FORMAE_MAXIMAE

nomen structura {
    constans character* via_voluminis;
    constans character* via_imaginis;
    constans character* acta;
                   s64  altitudo;
                   s64  secundae;
                   s64  fumus;
                   b32  in_fenestra;
                   b32  machina;
                   b32  machina_plana;
                   b32  sine_machina;
                   b32  vestita;    /* rupes vestitae in terreno */
                   /* fila operaria molibus rupium: -1 = quot nuclei
                    * minus unus; 0 = nulla (moles in quadro ipso) */
                   s64  operarii;
                   s64  iter;        /* -iter: unitates per secundam */
                   s64  acies;       /* -acies: ACIES_* */
                   s64  umbrae;      /* -umbrae: radius, 0 ordinarius */
    constans character* ficta;      /* -ficta: series aut NIHIL */
                   s64  castellum;   /* -castellum: semen; -I nullum */
                   s64  castelli_genus;  /* -I e semine, 0 .. IV */
                   s64  castelli_aetas;  /* 0 .. XVI */
                   s64  castelli_lapis;  /* 0 .. II */
                   s64  castelli_textura;    /* 0: colores plani */
                   s64  castella;    /* -castella: situs in terra */
                   b32  ad_castellum;  /* initium iuxta proximum */
                   s64  castelli_distantia; /* ab initio, -z */
                   s64  oves;        /* -oves: 0 nullae, I greges
                                     * ordinarii, II densi (mensura) */
                   s64 pulvis;      /* -pulvis: 0 nullus, I pulvis
                                     * sub pedibus */
                   s64 cadentia;    /* -cadentia: 0 nullae, I nix et
                                     * folia cadunt */
                   s64 rogationes;  /* -rogationes: 0 portus
                                     * rogationum non aperitur; II:
                                     * iussa quoque accipit */
                   s64 gyrus;       /* -gyrus: oculi gyrus in
                                     * gradibus; -I: non datus */
                   s64 inclinatio;  /* -inclinatio: gradus;
                                     * INCLINATIO_NULLA: non data */
                   s64 minuta;      /* -minuta: cum -hora */
                   s64 occulta_latitudo;  /* -occulta LxA: fenestra
                                     * occulta, pictura hac
                                     * magnitudine; 0: non */
                   s64   occulta_altitudo;
               integer   argumentorum;   /* linea mandati tota */
             character** argumenta;
                   s64   nubes;       /* -nubes: copia nubium coacta,
                                     * centesimae; -I ex aura */
                   s64 aura;        /* -aura: genus coactum; -I ex
                                     * semine */
                   s64 longinqua;   /* -longinqua: radius terrae
                                     * longinquae; 0 nulla */
                   s64 gramen;      /* -gramen: radius in tesseris,
                                     * 0 nullum */
                   s64 gramen_densitas; /* caespites per unitatem
                                     * quadratam; 0 ordinaria */
                   s64 ventus;      /* -ventus: vis venti in
                                     * centesimis unitatis, 0 nullus */
                   s64 lactea;      /* -lactea: vis viae lacteae in
                                     * centesimis, C ordinaria */
                   s64 tempus_anni; /* -tempus-anni: 0 ver, I aestas
                                     * (ordinarium), II autumnus,
                                     * III hiems */
    constans character* via_rerum;   /* -res: radix bibliothecae rerum;
                                      * NIHIL = RHUBARB_ASSETS aut
                                      * ../rhubarb-assets */
    constans character* via_sonorum; /* -soni: via plagularum soni
                                     * sola; NIHIL = bibliotheca */
    constans character* via_liminis; /* -limen: pictura dum mundus
                                     * paratur (PNG aut JPEG;
                                     * ordinaria
                                     * tools/ambulator_limen.png;
                                     * sine plagula fenestra nigra) */
    constans character* via_liminis_imaginis; /* -limen-imago:
                                     * limen ut monstratur in PNG
                                     * scribitur (inspectio) */
                   s64 sonus;       /* -sonus: volumen centesimis (0
                                     * tacet, ordinarium C, ad CC) */
                   s64 tempus_dies; /* -tempus-dies: dies per tempus
                                     * anni (ordinarius III; 0: solo
                                     * iussu mutatur) */
                   s64 transitus;   /* -transitus: ora foraminis in
                                     * unitatibus; 0: margo durus */
                   s64 specula;     /* -specula: unitates; oculus
                                     * tot unitatibus levatur et
                                     * paulum deorsum spectat
                                     * (imagines terrae longinquae);
                                     * 0: non */
                   s64 suspicere;   /* -suspicere: gradus; oculus
                                     * supra arbores levatur et
                                     * sursum spectat (imagines
                                     * caeli); 0: non */
                   b32 visus_liber;
                   s64 terrenum;        /* semen; -1 = nullum */
                   s64 radius;
                   s64 hora;       /* -I: non data */
                   s64 nix;        /* centesimae; -I: non data
                                     * (nix plagulae mundi valet) */
                   s64 dies;       /* secundae; 0: non datae */
                   i32 plaga;
                   s64 initium_x;  /* ubi persona in solo sine fine
                                     * incipit */
                   s64  initium_z;
    constans character* genitor;    /* scaena probationis; NIHIL:
                                     * nulla */
                   s64  tempus;     /* anni: 0 ver .. 3 hiems */
                   s64  semen;      /* rei primae */
                   b32  resumere;   /* statum tabellae ultimum */
    constans character* mundus;    /* cum -genitor: plagula
                                    * genitores/G/mundi/M.stml ab
                                    * initio; NIHIL: ordinarius */
           PassusFixus passus;    /* -passus; nullatus: tempus
                                    * verum */
    constans character* capturarum_basis;  /* -capturae-via */
    constans character* capturae;  /* -capturae: quadra */
                   s64  quadra;    /* -quadra: ultimum; 0 non datum */
    /* tabula communis (ambulator_constitutio.h) */
    constans character* additamenta[ADDITAMENTA_MAXIMA];
                   i32  additamentorum;
                   s64  editiones;  /* -editiones; -I ordinarie */
} Optiones;

nomen structura {
                Piscina* piscina;
    InternamentumChorda* intern;
                Volumen* volumen;
        TabulaPixelorum* tabula;
          LudusFenestra* ludus;
     constans character* acta;
                    s64  initium_ms;
                    s64  hora_ficta;
    /* passus fixus (-passus): tempus ludi ex quadris */
            PassusFixus  passus;
     constans character* capturarum_basis;
                    i32  capturae_scriptae;
                    s64  ludi_initium;    /* ms quibus ludus incipit */
                    b32  fumat;
              Ambulator  ambulator;
              Moderamen  moderamen;
                    i32  quadra;          /* picta */
                    s64  ms_pictionis;    /* pulsus, pictio,
                                           * praesentatio */
                    s64 ms_praesentationis;
                    s64 ms_maximum;
    /* machina graphica: NIHIL = via vetus */
                Pictrix* pictrix;
          StatuaPictrix* sp;
                    b32  machina;         /* pictor machinae electus */
                    i32  pictor;          /* PICTOR_* */
                    f64  ms_transituum[TRANSITUS_LUCIS];
                                          /* summae: umbrae, caelum,
                                           * scaena, nebula, tonus */
                    i32 generatio;       /* statuarum paratarum */
                    i32 quadra_machinae;
    StatuaPictrixNumeri numeri;          /* quadri ultimi */
                    f64 ms_machinae;     /* summa temporum machinae:
                                           * statuae */
                    f64  ms_tabulae;      /* tabula superposita */
                    i32  mensurae;        /* horologia lecta */
                     i8* relectum;        /* quadrum ex machina */
                    i32  relecti_capacitas;   /* pixela */
                    b32  imago_scripta;   /* -imago ex machina */
    /* solum sine fine (-terrenum): NIHIL = locus voluminis */
       TerrenumTesserae* tesserae;
      TerrenumLonginqua* longinqua;      /* aut NIHIL */
                    f32  foramen[IV];    /* ubi tesserae propinquae
                                          * omnes vivunt, LENE: ad
                                          * quadratum vivum passibus
                                          * it */
                    f32 transitus;      /* ora foraminis; 0 dura */
                    s64 foraminis_tempus;   /* ms lenitionis
                                              * ultimae */
                    s64 ms_longinquae;  /* curare: summa */
                    s64 ms_longinquae_maximum;
          TexturaGenita rupis_tabulae;   /* tegula rupium terreni */
                    f32 rupis_tegula;    /* latus eius in unitatibus;
                                           * ZEPHYRUM nondum genita */
        CastellaMateria  castelli_materia;    /* tegulae muri castelli */
        constans Statua* saxa[SAXORUM_FORMAE];  /* formae saxorum */
                    s64  ms_tesserarum;   /* summa structionum */
                    s64  ms_tesserae_maximum;
                    s64  ms_molium;
                    s64  iter;         /* centrum tesserarum orientem
                                        * versus it (mensura sola) */
                    s64  iter_initium; /* ms; 0 nondum */
               Opifices* opifices;   /* aut NIHIL: moles in quadro */
    /* castellum positum (castella_terra.h): NIHIL = nullum */
          CastellaTerra* castellum;
    /* SITUS CASTELLORUM terrae infinitae (-castella): index situum
     * prope ambulantem; formae humi eorum in omnes regiones
     * transcribuntur (tesserae, oves, sonus) */
     CastellaSitusIndex* situs;
    /* SITUS LONGINQUI (longinqua-spec gradus IV): index latior;
     * colles eorum in terram longinquam eunt, et quisque formam
     * simplicem murorum habet quae procul pingitur */
          CastellaSitusIndex* situs_longe;
    constans CastellaMateria* situs_texturae;  /* aut NIHIL */
                         i32  situs_longe_onusti;  /* mutationes */
                         i32  situs_longe_deleti;  /* cellae */
    /* formae betulae luteae grallatoriae in castellis positae:
     * positura et sphaerae per tempus anni, semel paratae */
        constans Statua* situs_betulae[IV][II];
     StereometriaMatrix* situs_betulae_matrices[IV][II];
          StatuaSphaera* situs_betulae_sphaerae[IV][II];
    /* pulvis sub pedibus (particulae.h): NIHIL = nullus */
             Particulae* pulvis;
        constans Statua* pulveris_statuae[PULVERIS_GENERA];
     StereometriaMatrix* pulveris_matrices[PULVERIS_GENERA];
          TerrenumRegio  pulveris_regio;     /* color soli */
                    b32  pulveris_regio_valet;
                    b32  pulveris_valet;     /* status prior notus */
                    f32  pulveris_x;         /* locus quadro priore */
                    f32  pulveris_z;
                    b32  pulveris_in_aere;
                    s32  pulveris_status;
                    f32  pulveris_casus;     /* celeritas y in aere
                                              * ultima */
                    f32 pulveris_via;       /* via a gressu ultimo */
                    i32 pulveris_picti;     /* quadro ultimo */
                    i32 pulveris_maximi;
    /* res cadentes (nix hieme, folia autumno): NIHIL = nullae */
             Particulae* cadentia;
        constans Statua* cadentium_statuae[CADENTIA_GENERA];
     StereometriaMatrix* cadentium_matrices[CADENTIA_GENERA];
                   Sors  cadentium_sors;
                    b32  nix_cadit;          /* quadro priore */
                   Aura  aura;               /* status caeli */
                    b32  aura_valet;         /* terra infinita */
                    b32  aura_coacta;        /* -aura: non mutatur */
                    i32  aurae_semen;
                    f32  ventus_basis;       /* ventus sine aura */
                    f32  nubium_locus[II];   /* motus strati nubium */
                    f32  nubium_phasis;      /* phasis formae */
            Auscultator* auscultator;        /* portus rogationum */
                    b32  iussa_licent;       /* -rogationes II */
                    b32  aura_fluit;         /* iussum: aura coacta
                                              * lente ad metam it */
                    i32 quadra_quieta;      /* quadra continua sine
                                              * opere structo */
                    b32 saltus_pendet;      /* iussum 'i': tesserae
                                              * circa metam struuntur */
                    b32 saltus_fractus;     /* saltus ultimus metam
                                              * non attigit */
                    f32  saltus_x;
                    f32  saltus_z;
                    s64  saltus_initium;     /* tempus ludi, ms */
                integer  argumentorum;       /* linea mandati */
              character** argumenta;
                    f32  nubes_coactae;      /* -nubes; infra 0: ex aura */
                 Statua* nivis_statua;       /* color mutatur */
                 Statua* pluviae_statua;     /* color mutatur */
                    b32  pluvia_cadit;       /* quadro priore */
                    f32  foliorum_debitum;   /* temptamina debita */
                    i32  cadentium_picta;    /* quadro ultimo */
                    i32  cadentium_maxima;
    /* oves (grex.h): NIHIL = nullae */
                   Grex* oves;
          TerrenumRegio  regio_ovium;
        constans Statua* ovis;
            MundusForma  ovis_forma;
     StereometriaMatrix* ovis_matrices;
                    s32  ovis_cycli[VI];   /* per GrexStatus */
                    s64  oves_mora;        /* ms ad curam proximam */
                    i32  oves_pictae;      /* quadro ultimo */
                    i32  oves_maximae;
                    s64  ms_molis_maximum;
                    i32  moles_structae;
                    i32  tesserae_in_quadro;  /* structae inter
                                               * quadra, non initio */
           StatuaLocata locatae[LOCATAE_MAXIMAE];
    /* dies et nox (-hora, -dies, claves t T): FALSUM = lux fixa */
                    b32 horologium;
    /* clavis n: lux specularis (materiae physicae) tollitur */
                    i32 acies;           /* ACIES_* (clavis f) */
                    f32 ventus;          /* vis venti, unitates */
                    f32 lactea;          /* vis viae lacteae */
    /* TEMPUS ANNI terrae infinitae (0 ver .. III hiems): formae
     * arborum quattuor temporum initio gignuntur; mutatio sub velo
     * nigro fit (bulla X, clavis k, aut dies numerati ante ortum) */
                    i32  tempus_anni;
                    i32  tempus_dies;     /* dies per tempus; 0 numquam */
            GramenMores  graminis_mores;
                    i32  graminis_radius;
                    i32  dies_acti;       /* in tempore praesenti */
                    f32  hora_prior;      /* negativa: nondum lecta */
                    i32  veli_status;     /* VELUM_* */
                    f32  velum;           /* 0 apertum .. 1 nigrum */
                    i32* veli_pixela;
         memoriae_index  veli_capacitas;
        TabulaPixelorum  veli_tabula;
               Fenestra* limen_fenestra;  /* NIHIL: limen non
                                           * monstratur */
        TabulaPixelorum limen_tabula;    /* pixela propria */
                    i32 bullae_temporis; /* bullae lectionis prioris */
   TerrenumArborisForma arborum_formae[IV][TERRENUM_ARBORES_NUMERUS]
                             [TERRENUM_TESSERAE_ARBORES_MAXIMAE];
                    i32 arborum_numeri[IV][TERRENUM_ARBORES_NUMERUS];
                    i32 arborum_gradus[TERRENUM_ARBORES_NUMERUS];
    /* via plagularum soni ("<via>/<fons>.wav") a -soni;
     * NIHIL: bibliotheca rerum, deinde build/soni */
       BibliothecaRerum  bibliotheca;
     constans character* sonus_via;
                    i32  sonus_plagulae;  /* plagulae lectae */
           constans f32* sonus_vocum_tabulae[SONUS_LOCI_STRATA_MAXIMA];
     SonusLociSegmentum  sonus_segmenta[SONUS_LOCI_STRATA_MAXIMA]
                             [SONUS_SEGMENTA_MAXIMA];
                    i32 sonus_segmentorum[SONUS_LOCI_STRATA_MAXIMA];
    /* balatus ovium: voces ex plagula "ovis" sectae; quae ovis
     * balet bibliotheca gregis dicit */
           constans f32* sonus_ovium_tabula;
     SonusLociSegmentum  sonus_ovium_segmenta[SONUS_OVIUM_MAXIMA];
                    i32  sonus_ovium_numerus;
                    i32  sonus_ovium_sonati;
                    i32  sonus_ovium_procul;  /* nimis longe: taciti */
                    i32  sonus_sors;
                    i32  sonus_sonatae;   /* voces singulae sonatae */
                    f32  sonus_aula_mora;
                    f32  sonus_aula_missa;
                    i32  sonus_frondium_vices;
    /* SONUS AMBIENS terrae infinitae: strata continua sonus_loci ut
     * voces iterantes mixturae; lucra quoque quadro ex loco */
                    b32  sonus_apertus;
                Mixtura* sonus_mixtura;
          MixturaRector* sonus_rector;
              SonusLoci  sonus_loci;
            MixturaAnsa  sonus_ansae[SONUS_LOCI_STRATA_MAXIMA];
                    f32  sonus_missa[SONUS_LOCI_STRATA_MAXIMA];
          TerrenumRegio  sonus_regio;
         SonusLociLocus  sonus_locus;
                    f32  sonus_volumen;   /* 0 .. 2 */
                    f32  sonus_tempus;    /* secundae ab initio */
                    f32  sonus_loci_mora; /* ad lectionem loci */
                    f32  sonus_iussi_mora;
                    i32  sonus_tempus_anni;
                    i32  sonus_voces;     /* strata sonantia */
                    i32  sonus_vocatae;   /* voces singulae omissae */
                    f32  sonus_census_mora;
                    f32  sonus_apex;      /* apex summae maximus */
                    i32  sonus_tarda;     /* iussa tarda (census) */
                    f32  suspicere;       /* gradus, 0: non */
                    f32  specula;         /* unitates, 0: non */
     constans character* ficta;          /* -ficta aut NIHIL */
                    b32  ficta_conexa;
                    s64  ficta_initium;  /* ms quadri primi */
    /* ACIES LONGE: trahens sinister tentus (aut clavis l) aciem ad
     * horizontem trahit - persona hebescit, prospectus acuitur */
                    b32 longe_tenta;     /* trahens nunc tentus */
                    b32 longe_clavis;    /* clavis l commutavit */
                    f32 longe;           /* 0 prope .. 1 longe */
                    s64 longe_ms;        /* quadrum prius */
    /* numeri indicis picturae (relatio exitus): maxima per quadrum */
                    f32 umbrarum_radius; /* -umbrae; 0 ordinarius */
                    i32 saxa_maxima;
                    i32 arbores_maximae;
                    b32 sine_nitore;
                    b32 sine_tabulis;
    /* -nix: nix coacta (0 .. 1); negativa: nix plagulae mundi */
                    f32 nix_coacta;
                    f32 hora;            /* 0 .. XXIV */
                    f32 dies_secundae;   /* 0: horologium stat */
                    f32 aquae_altitudo;  /* soli generati */
    /* scaena probationis (-genitor): NIHIL = nulla */
          GenitorScaena* scaena;
                Piscina* scaenae_piscina;
         GenitorTabella  tabella;
           GenitorIndex  index;
                    i32  indicis_gradus;    /* 0 projecta, I
                                             * projectum */
                    i32 indicis_projectum; /* in registro */
              character mundi_viae[MUNDI_MAXIMI]
                             [PLAGULAE_VIA_MAXIMA];
              character mundi_tituli[MUNDI_MAXIMI][XLVIII];
                    i32 mundorum;
    /* electa projecti in indice; nota in angulo; clavis electi
     * ultimo servati aut aperti */
 GenitorElectaIntroitus  electa[ELECTA_MAXIMA];
                    i32  electorum;
           GenitorIndex  nota;
                    s64  notae_ms;
              character  electum_recens[GENITOR_ELECTA_CLAVIS];
   GenitorScaenaPlagula  plagula;
                    b32  plagula_valet;
              character  plagulae_via[PLAGULAE_VIA_MAXIMA];
                 Statua* locus_vacuus;
                    f32  reditus_x;        /* in solo generato */
                    f32  reditus_z;
                    b32  reditus_valet;
                    i32  scaenae_versio;  /* tabellae, structa */
            MundusSolum  scaenae_solum;   /* locum tenet dum
                                           * scaenae mutantur */
                    i32 bullae_priores;  /* moderaminis */
                    s32 tabellae_gradus; /* crux tenta: -I 0 I */
                    s64 tabellae_ms;     /* mutatio ultima */
                    b32 tabellae_iterat; /* repetitio coepit */
                    b32 tabellae_dispersio; /* trahens sinister
                                              * tentus: crux
                                              * dispersionem mutat */
    /* tabula communis: mores modulorum et quae additamenta mutant */
    AmbulatorConstitutio constitutio;
                     b32 oves_plenae;     /* -oves 2: mensura */
} Cursus;

externus constans ProvenientiaRelatio provenientia_ambulator;

interior s32
usum_imprimere (vacuum)
{
    fprintf(stderr,
        "usus: ambulator [-volumen V] [-fenestra] [-altitudo N]\n"
        "                [-secundae N] [-imago VIA] [-acta DIR]\n"
        "                [-machina] [-machina-plana] [-sine-machina]\n"
        "                [-liber]\n"
        "                [-res VIA] [-soni VIA]\n"
        "                [-terrenum SEMEN [-plaga P] [-radius N]\n"
        "                 [-initium-x X] [-initium-z Z] [-vestita]\n"
        "                 [-operarii N] [-oves N] [-acies N]\n"
        "                 [-pulvis 0|1] [-cadentia 0|1]"
        " [-aura 0..4] [-nubes 0..100]\n"
        "                 [-rogationes 0|1|2] [-gyrus G]"
        " [-inclinatio I] [-minuta M]\n"
        "                 [-additamentum VIA]... [-editiones 0|1]\n"
        "                 [-occulta LxA]\n"
        "       ambulator -rogare VERBUM  (locus, status, castella,"
        " mandatum,\n"
        "                 'imago NOMEN.png', 'valores [PRAEFIXUM]',\n"
        "                 'valor NOMEN', 'explica NOMEN';\n"
        "                 cum -rogationes 2 iussa: 'i X Z',\n"
        "                 'specta G [I]', 'hora H', 'tempus-anni N',"
        " 'aura N [1]',\n"
        "                 'nubes N')\n"
        "                 [-castellum SEMEN [-castelli-genus 0..4]\n"
        "                  [-castelli-aetas 0..16]"
        " [-castelli-lapis 0..2]\n"
        "                  [-castelli-textura 0|1]]\n"
        "                 [-castella 0|1] [-ad-castellum]\n"
        "                 [-longinqua 0..8] [-specula N]"
        " [-transitus N]\n"
        "                 [-gramen N] [-gramen-densitas N]"
        " [-ventus N] [-lactea N]]\n"
        "                [-genitor TITULUS [-tempus T] [-semen N]\n"
        "                 [-resumere] [-mundus PLAGULA]]\n"
        "                [-hora H] [-dies SECUNDAE]\n"
        "                [-passus MS [-quadra N] [-capturae N,N,..\n"
        "                 -capturae-via BASIS]]\n"
        "      ambulator -fumus N [-volumen V] [-altitudo N]\n"
        "                [-imago VIA] [-acta DIR]\n");
    redde II;
}

interior s64
_nunc (
    vacuum* ctx)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->passus.activus)
    {
        redde cursus->passus.nunc;
    }
    redde cursus->fumat ? cursus->hora_ficta : fenestra_tempus_ms();
}

/* linea una: ms ab initio et nuntius */
interior vacuum
_notare (
                Cursus* cursus,
    constans character* nuntius)
{
    character via[VIA_MAXIMA];
    character linea[CCLVI];

    si (!cursus->acta)
    {
        redde;
    }
    sprintf(via, "%s/ambulator.acta", cursus->acta);
    sprintf(linea, "[%8lu] %.200s\n",
        (insignatus longus)(fenestra_tempus_ms() - cursus->initium_ms),
        nuntius);
    (vacuum)filum_appendere_literis(via, linea);
}

/* quadrum ultimum ut PNG: ex machina relectum si pictrix praesentat
 * (ANTE praesentationem vocandum), aliter tabula */
interior b32
_imaginem_scribere (
                Cursus* cursus,
    constans character* via)
{
    Imago imago;
      i32 latitudo = ZEPHYRUM;
      i32 altitudo = ZEPHYRUM;
      i32 capacitas;

    si (!cursus->pictrix)
    {
        redde ludus_fenestra_imaginem_scribere(cursus->ludus, via);
    }
    pictrix_magnitudo(cursus->pictrix, &latitudo, &altitudo);
    capacitas = latitudo * altitudo;
    memset(&imago, ZEPHYRUM, magnitudo(imago));
    si (capacitas > cursus->relecti_capacitas)
    {
        /* semel (aut cum fenestra crescit): in piscina manet */
        cursus->relectum = (i8*)piscina_allocare_ordinatum(
            cursus->piscina, (memoriae_index)capacitas
                * magnitudo(i32), VIII);
        cursus->relecti_capacitas = cursus->relectum ? capacitas
            : ZEPHYRUM;
    }
    imago.pixela = cursus->relectum;
    si (   !imago.pixela
        || !pictrix_quadrum_legere(cursus->pictrix,
               (i32*)(vacuum*)imago.pixela, capacitas, &latitudo,
               &altitudo))
    {
        redde FALSUM;
    }
    imago.latitudo = latitudo;
    imago.altitudo = altitudo;
    redde imago_png_scribere(&imago, via, cursus->piscina).successus;
}

interior vacuum
_petitioni_respondere (
    Cursus* cursus)
{
    character petitio[VIA_MAXIMA];
    character via[VIA_MAXIMA];

    si (!cursus->acta || cursus->quadra == ZEPHYRUM)
    {
        redde;
    }
    sprintf(petitio, "%s/petitio", cursus->acta);
    si (!filum_existit(petitio))
    {
        redde;
    }
    sprintf(via, "%s/ambulator.png", cursus->acta);
    _notare(cursus, _imaginem_scribere(cursus, via)
        ? "imago scripta" : "imago FRACTA");
    /* post imaginem: qui petitionem deletam videt imaginem habet */
    (vacuum)filum_delere(petitio);
}

/* quadrum praesens, si in indice capturarum est, in plagulam
 * scribere (ANTE praesentationem, si pictrix praesentat). Fractum
 * hic nominatur; cursus exitum fractum dabit (_capturas_iudicare) */
interior vacuum
_capturam_curare (
    Cursus* cursus)
{
    character via[VIA_MAXIMA];

    si (!passus_fixus_capiendum(&cursus->passus))
    {
        redde;
    }
    si (   passus_fixus_viam_scribere(&cursus->passus,
               cursus->capturarum_basis, via, magnitudo(via))
        && _imaginem_scribere(cursus, via))
    {
        cursus->capturae_scriptae++;
        redde;
    }
    fprintf(stderr, "ambulator: captura quadri %u scribi non potest"
        " (%s)\n", (insignatus integer)cursus->passus.quadrum,
        cursus->capturarum_basis);
}

/* post cursum: captae omnes quae petitae? */
interior b32
_capturas_iudicare (
    constans Cursus* cursus)
{
    si (!cursus->passus.activus)
    {
        redde VERUM;
    }
    imprimere("ambulator: passus fixus: quadra %u, tempus ludi %ld ms,"
        " capturae %u ex %u\n",
        (insignatus integer)cursus->passus.quadrum,
        (longus)(cursus->passus.nunc - cursus->ludi_initium),
        (insignatus integer)cursus->capturae_scriptae,
        (insignatus integer)cursus->passus.capturarum);
    redde cursus->capturae_scriptae == cursus->passus.capturarum;
}

interior vacuum
_pictorem_commutare (
    Cursus* cursus)
{
    si (!cursus->sp)
    {
        _notare(cursus, "pictor machinae hic deest");
        redde;
    }
    cursus->pictor   = (cursus->pictor + I) % PICTORES;
    cursus->machina  = cursus->pictor != PICTOR_PROGRAMMA;
    mundus_latus_machinam_ponere(&cursus->ambulator.latus,
        cursus->machina);
    _notare(cursus, cursus->pictor == PICTOR_LUCIS
        ? "pictor: machina cum luce"
        : cursus->pictor == PICTOR_PLANUS ? "pictor: machina plana"
        : "pictor: programma");
}

/* meta monstrata in orbem: pictura finalis, deinde quaeque meta
 * ordinis */
interior vacuum
_metam_commutare (
    Cursus* cursus)
{
            PictrixOrdo* ordo = statua_pictrix_ordo(cursus->sp);
     constans character* monstrata;
              character  linea[C];
                    i32  sequens;
                    i32  k;

    si (!ordo)
    {
        redde;
    }
    monstrata  = pictrix_ordo_monstrata(ordo);
    sequens    = ZEPHYRUM;
    per (k = ZEPHYRUM; monstrata && k < pictrix_ordo_metae(ordo); k++)
    {
        si (strcmp(monstrata, pictrix_ordo_metae_titulus(ordo, k))
            == ZEPHYRUM)
        {
            sequens = k + I;
        }
    }
    /* ultra ultimam: titulus NIHIL, pictura finalis */
    (vacuum)pictrix_ordo_monstrare(ordo,
        pictrix_ordo_metae_titulus(ordo, sequens));
    monstrata = pictrix_ordo_monstrata(ordo);
    sprintf(linea, "meta monstrata: %s", monstrata ? monstrata
        : "pictura finalis");
    _notare(cursus, linea);
}

interior vacuum
_transitum_commutare (
    Cursus* cursus,
       i32  index)
{
           PictrixOrdo* ordo = statua_pictrix_ordo(cursus->sp);
    constans character* titulus;
             character  linea[C];
                   b32  activus;

    titulus = pictrix_ordo_transitus_titulus(ordo, index);
    si (!titulus)
    {
        redde;
    }
    activus = !pictrix_ordo_transitus_activus(ordo, titulus);
    (vacuum)pictrix_ordo_transitum_ponere(ordo, titulus, activus);
    sprintf(linea, "transitus %s: %s", titulus, activus ? "accensus"
        : "exstinctus");
    _notare(cursus, linea);
}

interior vacuum
_arbores_temporis_ponere (
    Cursus* cursus);

interior vacuum
_gramen_temporis_ponere (
    Cursus* cursus);

interior vacuum
_situs_opera_dare (
    Cursus* cursus);

#define VELUM_NULLUM      ZEPHYRUM
#define VELUM_CLAUDITUR   I
#define VELUM_APERITUR    II
#define VELI_SECUNDAE     0.6f   /* in utramque partem */
#define TEMPORIS_HORA     5.0f   /* dies ante ortum numeratur */

/* tempus anni statim ponere: arbores, gramen et opera situum id
 * sequuntur. Velum transitus et iussum portus hinc */
interior vacuum
_tempus_anni_ponere (
    Cursus* cursus,
       i32  tempus_anni)
{
    cursus->tempus_anni  = tempus_anni % IV;
    cursus->dies_acti    = ZEPHYRUM;
    _arbores_temporis_ponere(cursus);
    _gramen_temporis_ponere(cursus);
    _situs_opera_dare(cursus);
}

/* mutatio temporis anni incipit: velum clauditur, sub nigro tempus
 * proximum venit, velum aperitur. Extra terram infinitam nihil */
interior vacuum
_tempus_mutare_incipere (
    Cursus* cursus)
{
    si (   !cursus->tesserae || cursus->scaena
        || cursus->veli_status != VELUM_NULLUM)
    {
        redde;
    }
    cursus->veli_status = VELUM_CLAUDITUR;
}

/* X in terra infinita: tempus anni proximum. Bulla ex notitia
 * tollitur (ambulatori non traditur: visum non mutat) */
interior vacuum
_bullam_temporis_capere (
              Cursus* cursus,
    ModeramenNotitia* notitia)
{
    i32 signum = (i32)I << MODERAMEN_BULLA_SINISTRA;

    si (   notitia->genus != MODERAMEN_NOTITIA_MUTATA
        || !cursus->tesserae || cursus->scaena)
    {
        redde;
    }
    si (   (notitia->lectio.bullae & signum)
        && !(cursus->bullae_temporis & signum))
    {
        _tempus_mutare_incipere(cursus);
    }
    cursus->bullae_temporis  = notitia->lectio.bullae;
    notitia->lectio.bullae   ^= notitia->lectio.bullae & signum;
}

/* velum et dies per 'ms' promovet. Redde: VERUM si quadrum denuo
 * pingendum */
interior b32
_tempus_curare (
    Cursus* cursus,
       s64  ms)
{
    hic_manens constans character* constans TITULI[IV] = {
        "ver", "aestas", "autumnus", "hiems"
    };
    f32 gradus = (f32)ms / 1000.0f / VELI_SECUNDAE;

    si (!cursus->tesserae || cursus->scaena)
    {
        redde FALSUM;
    }
    /* dies numerati: hora TEMPORIS_HORAM transit */
    si (cursus->horologium && cursus->dies_secundae > 0.0f)
    {
        si (   cursus->hora_prior >= 0.0f
            && cursus->hora_prior < TEMPORIS_HORA
            && cursus->hora       >= TEMPORIS_HORA
            && cursus->hora - cursus->hora_prior < 6.0f)
        {
            cursus->dies_acti++;
            si (   cursus->tempus_dies > ZEPHYRUM
                && cursus->dies_acti >= cursus->tempus_dies)
            {
                _tempus_mutare_incipere(cursus);
            }
        }
        cursus->hora_prior = cursus->hora;
    }
    si (cursus->veli_status == VELUM_NULLUM)
    {
        redde FALSUM;
    }
    si (gradus > 0.25f)
    {
        gradus = 0.25f;     /* mora longa velum non transilit */
    }
    si (cursus->veli_status == VELUM_CLAUDITUR)
    {
        cursus->velum += gradus;
        si (cursus->velum >= 1.0f)
        {
            character linea[LXXX];

            cursus->velum        = 1.0f;
            cursus->veli_status  = VELUM_APERITUR;
            _tempus_anni_ponere(cursus, cursus->tempus_anni + I);
            sprintf(linea, "tempus anni: %s",
                TITULI[cursus->tempus_anni]);
            _notare(cursus, linea);
        }
    }
    alioquin
    {
        cursus->velum -= gradus;
        si (cursus->velum <= 0.0f)
        {
            cursus->velum        = 0.0f;
            cursus->veli_status  = VELUM_NULLUM;
        }
    }
    redde VERUM;
}

/* clavis horae: horologium, si non currit, a meridie incipit */
interior vacuum
_horam_movere (
    Cursus* cursus,
       f32  horae)
{
    character linea[LXXX];

    si (!cursus->horologium)
    {
        cursus->horologium  = VERUM;
        cursus->hora        = 12.0f;
    }
    alioquin
    {
        cursus->hora = diurnum_promovere(cursus->hora + horae, 0.0f,
            0.0f);
    }
    sprintf(linea, "hora %.2f", (f64)cursus->hora);
    _notare(cursus, linea);
}

/* horam ponere: horologium currit (si non currebat, incipit).
 * Optio -hora et iussum portus hinc */
interior vacuum
_horam_ponere (
    Cursus* cursus,
       f32  hora)
{
    cursus->horologium  = VERUM;
    cursus->hora        = hora;
    /* saltus horae diem non numerat */
    cursus->hora_prior  = hora;
}

/* oculum liberum ponere: gyrus in [0, 360), inclinatio in limitibus
 * lateris (sine @inclinatam manet). Optiones -gyrus et -inclinatio
 * et iussum portus hinc */
interior vacuum
_oculum_ponere (
    Cursus* cursus,
       f32  gyrus,
       b32  inclinatam,
       f32  inclinatio)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    dum (gyrus >= 360.0f)
    {
        gyrus -= 360.0f;
    }
    dum (gyrus < 0.0f)
    {
        gyrus += 360.0f;
    }
    m->oculi_gyrus = gyrus;
    si (inclinatam)
    {
        m->oculi_inclinatio
            = inclinatio > MUNDUS_LATUS_OCULI_INCLINATIO_MAXIMA
            ? MUNDUS_LATUS_OCULI_INCLINATIO_MAXIMA
            : inclinatio < MUNDUS_LATUS_OCULI_INCLINATIO_MINIMA
            ? MUNDUS_LATUS_OCULI_INCLINATIO_MINIMA : inclinatio;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* horologium per 'ms' promovet. Redde: VERUM si lux mutata est
 * (quadrum denuo pingendum) */
interior b32
_horam_curare (
    Cursus* cursus,
       s64  ms)
{
    si (cursus->pictor != PICTOR_LUCIS)
    {
        redde FALSUM;
    }
    si (!cursus->horologium || cursus->dies_secundae <= 0.0f)
    {
        /* undae aquae moventur: quadrum quoque denuo */
        redde cursus->tesserae != NIHIL && !cursus->scaena;
    }
    cursus->hora = diurnum_promovere(cursus->hora,
        (f32)ms / 1000.0f, cursus->dies_secundae);
    redde VERUM;
}

/* claves pictoris machinae. Redde: VERUM si clavis consumpta */
interior b32
_clavem_pictoris (
    Cursus* cursus,
       i32  runa)
{
    si (runa == 'p' || runa == 'P')
    {
        _pictorem_commutare(cursus);
        redde VERUM;
    }
    si (cursus->pictor != PICTOR_LUCIS)
    {
        redde FALSUM;
    }
    si (runa == 't' || runa == 'T')
    {
        _horam_movere(cursus, runa == 't' ? 1.0f : -1.0f);
        redde VERUM;
    }
    si (runa == 'n' || runa == 'N')
    {
        cursus->sine_nitore = !cursus->sine_nitore;
        _notare(cursus, cursus->sine_nitore
            ? "nitor: nullus" : "nitor: plenus");
        redde VERUM;
    }
    si (runa == 'm' || runa == 'M')
    {
        cursus->sine_tabulis = !cursus->sine_tabulis;
        _notare(cursus, cursus->sine_tabulis
            ? "tabulae materiarum: nullae"
            : "tabulae materiarum: lectae");
        redde VERUM;
    }
    si (runa == 'o' || runa == 'O')
    {
        _metam_commutare(cursus);
        redde VERUM;
    }
    si (runa == 'k' || runa == 'K')
    {
        _tempus_mutare_incipere(cursus);
        redde VERUM;
    }
    si (runa == 'l' || runa == 'L')
    {
        cursus->longe_clavis = !cursus->longe_clavis;
        _notare(cursus, cursus->longe_clavis
            ? "acies visus: longe" : "acies visus: ad personam");
        redde VERUM;
    }
    si (runa == 'f' || runa == 'F')
    {
        cursus->acies = (cursus->acies + I) % ACIES_MODI;
        _notare(cursus, cursus->acies == ACIES_NULLA
            ? "acies visus: nulla"
            : cursus->acies == ACIES_PROFUNDA
            ? "acies visus: procul hebes"
            : cursus->acies == ACIES_FASCIA
            ? "acies visus: fascia"
            : "acies visus: exemplar (acies tenuis)");
        redde VERUM;
    }
    si (runa >= '1' && runa < '1' + TRANSITUS_LUCIS)
    {
        _transitum_commutare(cursus, runa - '1');
        redde VERUM;
    }
    redde FALSUM;
}

interior b32
_tabellam_moderari (
                       Cursus* cursus,
    constans ModeramenNotitia* notitia);

interior vacuum
_moderamina_haurire (
    Cursus* cursus)
{
    ModeramenNotitia notitia;

    dum (moderamen_anulus_haurire(&cursus->moderamen.anulus,
        &notitia))
    {
        si (_tabellam_moderari(cursus, &notitia))
        {
            /* tabella notitiam cepit: ambulator lectionem vacuam
             * videt (baculi quiescunt, bullae solutae) */
            memset(&notitia.lectio, ZEPHYRUM,
                magnitudo(notitia.lectio));
        }
        _bullam_temporis_capere(cursus, &notitia);
        cursus->longe_tenta
            = notitia.genus == MODERAMEN_NOTITIA_MUTATA
            && (notitia.lectio.trahens_sinister > TRAHENS_TENTUS
                || (notitia.lectio.bullae
                    & ((i32)I << MODERAMEN_BULLA_TRAHENS_SINISTER)));
        ambulator_notitiam_accipere(&cursus->ambulator, &notitia);
        si (notitia.genus != MODERAMEN_NOTITIA_MUTATA)
        {
            _notare(cursus, notitia.genus == MODERAMEN_NOTITIA_CONEXA
                ? "moderamen conexum" : "moderamen seiunctum");
        }
    }
}

interior vacuum
_finem_notare (
    Cursus* cursus)
{
                       character  linea[CC];
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
          constans LudusMensurae* n = &cursus->ludus->mensurae;
                          duplex  numerus = cursus->quadra > ZEPHYRUM
                              ? (duplex)cursus->quadra : 1.0;

    /* quadra picta ex pulsibus; medium = pulsus mundi + delineatio +
     * praesentatio */
    sprintf(linea, "finis: quadra %u ex %lu, quadrum medium %.2f ms"
        " (delineatio %.2f, praesentatio %.2f), maximum %lu ms,"
        " locus %.2f,%.2f%s",
        (insignatus integer)cursus->quadra,
        (insignatus longus)n->pulsus,
        (duplex)cursus->ms_pictionis / numerus,
        (duplex)(n->ms_compositionis + n->ms_pingendi
            + n->ms_delineandi) / numerus,
        (duplex)cursus->ms_praesentationis / numerus,
        (insignatus longus)cursus->ms_maximum,
        (duplex)m->corpus.x, (duplex)m->corpus.z,
        mundus_latus_intus(m) ? " intus" : "");
    _notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
}

interior vacuum
_machinam_notare (
    Cursus* cursus)
{
    character linea[D];

    {
        duplex lecta = cursus->mensurae > ZEPHYRUM
            ? (duplex)cursus->mensurae : 1.0;

        sprintf(linea, "pictrix: quadra machinae %u ex %u; quadrum"
            " ultimum partes %u in pictionibus %u, praeteritae %u,"
            " imparatae %u, nimiae %u; tempus machinae medium:"
            " statuae %.2f ms (umbrae %.2f, caelum %.2f, scaena"
            " %.2f, aqua %.2f, nebula %.2f, acies %.2f, tonus %.2f),"
            " tabula"
            " %.2f ms;"
            " umbrantes %u; monita %u, errores %u",
            (insignatus integer)cursus->quadra_machinae,
            (insignatus integer)cursus->quadra,
            (insignatus integer)cursus->numeri.pictiones,
            (insignatus integer)cursus->numeri.coacervatae,
            (insignatus integer)cursus->numeri.praeteritae,
            (insignatus integer)cursus->numeri.imparatae,
            (insignatus integer)cursus->numeri.nimiae,
            cursus->ms_machinae / lecta,
            cursus->ms_transituum[ZEPHYRUM] / lecta,
            cursus->ms_transituum[I] / lecta,
            cursus->ms_transituum[II] / lecta,
            cursus->ms_transituum[III] / lecta,
            cursus->ms_transituum[IV] / lecta,
            cursus->ms_transituum[V] / lecta,
            cursus->ms_transituum[VI] / lecta,
            cursus->ms_tabulae / lecta,
            (insignatus integer)cursus->numeri.umbrantes,
            (insignatus integer)pictrix_monita(cursus->pictrix),
            (insignatus integer)pictrix_errores(cursus->pictrix));
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
}

/* tessera dimittitur: res eius in machina solvuntur dum statua
 * adhuc vivit */
interior vacuum
_tessera_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->sp)
    {
        statua_pictrix_dimittere(cursus->sp, statua);
    }
}

/* solum sine fine parare: fenestra gressus prima statim struitur,
 * persona ponitur; reliquae tesserae per quadra sequuntur */
/* solum procul pro tormento: generator ubivis respondet */
interior b32
_solum_procul (
    vacuum* ctx,
       f32  x,
       f32  z,
       f32* y)
{
    redde terrenum_tesserae_descensus(
        (constans TerrenumTesserae*)ctx, x, z, y);
}

/* materia rupium terreni: tegula graniti ordinarii (genitor cautes),
 * SEMEL generata, in facies praeruptas omnium tesserarum proiecta.
 * Si deficit, rupes colore petrae uno manent. */
#define RUPIS_TEGULAE_LATUS  CXXVIII
#define RUPIS_MIXTIO         5.3f

/* tegulam graniti semel generare (rupes terreni et muri castelli
 * eam communicant). Redde: FALSUM si deficit */
interior b32
_rupis_tegulam_generare (
    Cursus* cursus)
{
              constans Genitor* g = genitores_invenire("cautes");
                GenitorPetitio  petitio;
    GranitumSuperficiesPetitio  superficies;

    si (cursus->rupis_tegula > 0.0f)
    {
        redde VERUM;
    }
    si (!g)
    {
        redde FALSUM;
    }
    genitor_petitio_ordinaria(g, &petitio);
    granitum_superficies_ordinaria(petitio.valores, &superficies);
    superficies.latus = RUPIS_TEGULAE_LATUS;
    si (!granitum_superficies_generare(&superficies, cursus->piscina,
        &cursus->rupis_tabulae))
    {
        redde FALSUM;
    }
    cursus->rupis_tegula = superficies.tegula / 24.0f;
    redde VERUM;
}

interior vacuum
_rupem_parare (
    Cursus* cursus)
{
    TerrenumRupesMateria rupes;

    si (!_rupis_tegulam_generare(cursus))
    {
        redde;
    }
    rupes.color     = &cursus->rupis_tabulae.color;
    rupes.normales  = &cursus->rupis_tabulae.normales;
    rupes.physica   = &cursus->rupis_tabulae.physica;
    rupes.tegula    = cursus->rupis_tegula;
    rupes.mixtio    = RUPIS_MIXTIO;
    terrenum_tesserae_rupem_ponere(cursus->tesserae, &rupes);
}

/* saxa terreni: formae saxorum graniti (genitor saxum) SEMEL
 * genitae, semine et parametris variatae; tesserae eas pro saxis
 * suis ponunt. Si nulla gignitur, saxa terreni ut antea manent. */
/* BETULAE: formae ex genitore betula semel initio, ORDINE AETATIS
 * (iuvenes humiles et tenues primum, veteres altae et crassae, pars
 * pluribus truncis); tesserae eas pro arbore lata ponunt */


/* ==================================================
 * SONUS AMBIENS
 * ================================================== */

#define SONUS_CIRCULI_SECUNDAE  IX     /* longitudo tabulae iterantis */
#define SONUS_IUNCTURA          SONUS_FREQUENTIA  /* I s mixta */
#define SONUS_CIRCULI_VIS       0.09f  /* vis tabulae iterantis, ut
                                        * auris pensat
                                        * (sonus_loci_vis) */
#define SONUS_OVIUM_PROPE       6.0f   /* intra: balatus plenus */
#define SONUS_OVIUM_PROCUL      70.0f  /* ultra: tacitus */
#define SONUS_OVIUM_LUCRUM      0.8f
#define SONUS_VOCIS_APEX        0.7f   /* apex plagulae vocum */
#define SONUS_CIRCULI_MAXIMA    XLV    /* s plagulae iterantis */
#define SONUS_VOCUM_MAXIMA      CXX    /* s plagulae vocum inspecta */
#define SONUS_AULAE_INTERVALLUM 0.5f   /* s inter iussa aulae */
#define SONUS_LOCI_INTERVALLUM  0.25f  /* s inter lectiones loci */
#define SONUS_IUSSI_INTERVALLUM 0.05f  /* s inter iussa lucri */
#define SONUS_RADIUS_LOCI       12.0f  /* unitates circa personam */

/* ubi plagula soni sit: -soni VIA solam illam quaerit; aliter
 * bibliotheca rerum, deinde build/soni. FALSUM: abest, et via locum
 * fert ubi esse debuit */
interior b32
_soni_viam_invenire (
       constans Cursus* cursus,
    constans character* fons,
             character* via,
                   i32  mensura)
{
    character propria[CXXVIII];
    character vetus[CXXVIII];

    via[ZEPHYRUM] = '\0';
    si (strlen(fons) > LXIV)
    {
        redde FALSUM;
    }
    si (cursus->sonus_via)
    {
        si (strlen(cursus->sonus_via) + strlen(fons) + VIII > mensura)
        {
            redde FALSUM;
        }
        sprintf(via, "%s/%s.wav", cursus->sonus_via, fons);
        redde filum_existit(via);
    }
    sprintf(propria, "soni/%s.wav", fons);
    sprintf(vetus, "build/soni/%s.wav", fons);
    redde bibliotheca_rerum_invenire(&cursus->bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, propria, vetus, via, mensura);
}

/* plagula "<via>/<fons>.wav" ut exempla mono SONUS_FREQUENTIAE in
 * piscina 'destinatio': ad 'secundae' prima tonsa, stereo in medium
 * plicata, frequentia aliena conversa. NIHIL: plagula abest aut forma
 * non accepta */
interior f32*
_sonum_ex_plagula (
                Cursus* cursus,
    constans character* fons,
                   i32  secundae,
               Piscina* destinatio,
                   i32* longitudo)
{
    character  via[DXII];
      Piscina* p;
     SonusWav  wav;
     SonusWav  simplex;
          f32* x = NIHIL;
          i32  k;

    si (!_soni_viam_invenire(cursus, fons, via, (i32)magnitudo(via)))
    {
        redde NIHIL;
    }
    p = piscina_generare_dynamicum("ambulator_sonus",
        (memoriae_index)(IV * M * M));
    si (!p)
    {
        redde NIHIL;
    }
    si (!sonus_wav_legere(via, p, &wav, NIHIL))
    {
        imprimere("ambulator: sonus: %s: forma non accepta\n", via);
        piscina_destruere(p);
        redde NIHIL;
    }
    simplex.quadra      = wav.quadra;
    simplex.canales     = I;
    simplex.frequentia  = wav.frequentia;
    si (simplex.quadra / wav.frequentia >= secundae)
    {
        simplex.quadra = secundae * wav.frequentia;
    }
    simplex.exempla = (f32*)piscina_allocare(p,
        (memoriae_index)(simplex.quadra + I) * magnitudo(f32));
    si (simplex.exempla)
    {
        per (k = ZEPHYRUM; k < simplex.quadra; k++)
        {
            simplex.exempla[k] = wav.canales == II
                ? 0.5f * (wav.exempla[II * k]
                    + wav.exempla[II * k + I])
                : wav.exempla[k];
        }
        si (   simplex.frequentia != SONUS_FREQUENTIA
            && !sonus_wav_frequentiam_convertere(&simplex,
                   SONUS_FREQUENTIA, p, &simplex))
        {
            imprimere("ambulator: sonus: %s: frequentia %u non"
                " conversa (omissa)\n", via,
                (insignatus integer)wav.frequentia);
        }
        alioquin
        {
            x = (f32*)piscina_allocare(destinatio,
                (memoriae_index)(simplex.quadra + I) * magnitudo(f32));
        }
    }
    si (x)
    {
        memcpy(x, simplex.exempla,
            (memoriae_index)simplex.quadra * magnitudo(f32));
        *longitudo = simplex.quadra;
        cursus->sonus_plagulae++;
    }
    piscina_destruere(p);
    redde x;
}

/* sonitus praeparatus sine involucro, IX secundae */
interior f32*
_sonum_generare (
                Cursus* cursus,
    constans character* fons,
                   i64  semen,
                   i32* longitudo)
{
    constans SonitusParametra* p = sonitus_praeparatum(fons);
             SonitusParametra  q;
                          f32* x;
                          i32  n;

    si (!p)
    {
        redde NIHIL;
    }
    q           = *p;
    q.impetus   = 0.0f;
    q.remissio  = 0.0f;
    q.ictus     = 0.0f;
    q.varietas  = 0.0f;
    q.mora      = (f32)SONUS_CIRCULI_SECUNDAE;
    n           = sonitus_longitudo(&q, semen);
    x           = (f32*)piscina_allocare(cursus->piscina,
        (memoriae_index)n * magnitudo(f32));
    si (!x)
    {
        redde NIHIL;
    }
    (vacuum)sonitus_reddere(&q, semen, x, n);
    *longitudo = n;
    redde x;
}


/* tabula iterans strati continui: plagula si adest, aliter sonitus
 * generatus; cauda (I s) in caput mixta (potentia aequa) ne iunctura
 * audiatur; vis aequata. Redde: exempla (longitudo in *longitudo)
 * aut NIHIL */
interior constans f32*
_sonum_circulare (
                Cursus* cursus,
    constans character* fons,
                   i64  semen,
                   i32* longitudo)
{
    f32* x;
    f32  factor;
    i32  n = ZEPHYRUM;
    i32  k;

    x = _sonum_ex_plagula(cursus, fons, SONUS_CIRCULI_MAXIMA,
        cursus->piscina, &n);
    si (!x)
    {
        x = _sonum_generare(cursus, fons, semen, &n);
    }
    si (!x && strncmp(fons, "ventus", VI) == ZEPHYRUM)
    {
        /* ventus sine plagula sua: sonitus generatus domus */
        x = _sonum_generare(cursus, "ventus", semen, &n);
    }
    si (!x || n <= IV * SONUS_IUNCTURA)
    {
        redde NIHIL;
    }
    n -= SONUS_IUNCTURA;
    per (k = ZEPHYRUM; k < SONUS_IUNCTURA; k++)
    {
        f64 pars = ((f64)k + 0.5) / (f64)SONUS_IUNCTURA
            * 1.5707963267948966;

        x[k] = (f32)((f64)x[k] * sin(pars)
            + (f64)x[n + k] * cos(pars));
    }
    factor = sonus_loci_aequare(x, n, SONUS_FREQUENTIA,
        SONUS_CIRCULI_VIS);
    imprimere("ambulator: sonus: %s: circulus %.1f s, factor %.2f, vis"
        " aurium %.4f\n", fons, (duplex)n / (duplex)SONUS_FREQUENTIA,
        (duplex)factor,
        (duplex)sonus_loci_vis(x, n, SONUS_FREQUENTIA));
    *longitudo = n;
    redde x;
}

/* plagulam 'fons' in voces secat et voces solas (apice aequatas, oris
 * lenitis) in piscina cursus servat. Redde: tabula vocum, NIHIL si
 * plagula deest aut tacet; segmenta in tabulam novam spectant */
interior constans f32*
_voces_ex_plagula (
                Cursus* cursus,
    constans character* fons,
    SonusLociSegmentum* s,
                   i32  maxima,
                   i32* numerus_vocum)
{
    Piscina* p;
        f32* x;
        f32* servata;
        f32  apex   = 0.0f;
        i32  ora    = SONUS_FREQUENTIA / XX;
        i32  n      = ZEPHYRUM;
        i32  summa  = ZEPHYRUM;
        i32  numerus;
        i32  j;
        i32  m;

    *numerus_vocum = ZEPHYRUM;
    p = piscina_generare_dynamicum("ambulator_voces",
        (memoriae_index)(IV * M * M));
    si (!p)
    {
        redde NIHIL;
    }
    x = _sonum_ex_plagula(cursus, fons, SONUS_VOCUM_MAXIMA, p, &n);
    per (j = ZEPHYRUM; x && j < n; j++)
    {
        f32 a = x[j] < 0.0f ? -x[j] : x[j];

        si (a > apex)
        {
            apex = a;
        }
    }
    si (!x || apex < 0.0001f)
    {
        piscina_destruere(p);
        redde NIHIL;
    }
    numerus = sonus_loci_voces_secare(x, n, SONUS_FREQUENTIA, s,
        maxima);
    si (numerus == ZEPHYRUM && n < V * SONUS_FREQUENTIA)
    {
        s[ZEPHYRUM].initium    = ZEPHYRUM;
        s[ZEPHYRUM].longitudo  = n;
        numerus                = I;
    }
    per (m = ZEPHYRUM; m < numerus; m++)
    {
        summa += s[m].longitudo;
    }
    servata = numerus ? (f32*)piscina_allocare(cursus->piscina,
        (memoriae_index)summa * magnitudo(f32)) : NIHIL;
    si (!servata)
    {
        piscina_destruere(p);
        redde NIHIL;
    }
    summa = ZEPHYRUM;
    per (m = ZEPHYRUM; m < numerus; m++)
    {
        f32* v = servata + summa;

        per (j = ZEPHYRUM; j < s[m].longitudo; j++)
        {
            v[j] = x[s[m].initium + j] * (SONUS_VOCIS_APEX / apex);
        }
        per (j = ZEPHYRUM; j < ora && j < s[m].longitudo / II; j++)
        {
            f32 pars = (f32)j / (f32)ora;

            v[j]                       *= pars;
            v[s[m].longitudo - I - j]  *= pars;
        }
        s[m].initium  = summa;
        summa         += s[m].longitudo;
    }
    piscina_destruere(p);
    *numerus_vocum = numerus;
    imprimere("ambulator: sonus: %s: voces %u ex plagula (%.1f s)\n",
        fons, (insignatus integer)numerus,
        (duplex)summa / (duplex)SONUS_FREQUENTIA);
    redde servata;
}

/* voces singulae strati k ex plagula: apex ad SONUS_VOCIS_APICEM,
 * in voces secta (plagula brevis sine solo: tota vox una), quaeque
 * ora leniter (L ms) intrat et exit. Solae voces in piscina cursus
 * manent, non plagula tota. Stratum prius eiusdem fontis voces suas
 * communicat */
interior vacuum
_sonum_voces_parare (
                       Cursus* cursus,
                          i32  k,
    constans SonusLociStratum* strata)
{
    constans character* fons  = strata[k].fons;
    SonusLociSegmentum* s     = cursus->sonus_segmenta[k];
                   i32  m;

    per (m = ZEPHYRUM; m < k; m++)
    {
        si (   strcmp(strata[m].fons, fons) == ZEPHYRUM
            && cursus->sonus_segmentorum[m] > ZEPHYRUM)
        {
            memcpy(s, cursus->sonus_segmenta[m],
                magnitudo(cursus->sonus_segmenta[m]));
            cursus->sonus_segmentorum[k]    =
                cursus->sonus_segmentorum[m];
            cursus->sonus_vocum_tabulae[k]  =
                cursus->sonus_vocum_tabulae[m];
            redde;
        }
    }
    cursus->sonus_vocum_tabulae[k] = _voces_ex_plagula(cursus, fons, s,
        SONUS_SEGMENTA_MAXIMA, &cursus->sonus_segmentorum[k]);
}

/* ovis balat: vox fortuita ex plagula "ovis", lucrum et positio ex
 * loco ovis ad personam et oculum. FALSUM si nimis longe aut vox
 * sonari non potuit */
interior b32
_sonum_ovem_sonare (
              Cursus* cursus,
    constans GrexVox* vox)
{
    constans MundusLatusMontatio* m       = &cursus->ambulator.latus;
                   MixturaIussum  iussum;
                             f32  gyrus    = MUNDUS_GYRUS;
                             f32  lucrum   = 0.0f;
                             f32  positio  = 0.0f;
                             i32  q;

    si (mundus_latus_visus_liber(m))
    {
        gyrus = m->oculi_gyrus;
    }
    gyrus *= STEREOMETRIA_PI / 180.0f;
    sonus_loci_fontem_locare(vox->x - m->corpus.x,
        vox->z - m->corpus.z, (f32)sin((f64)gyrus),
        -(f32)cos((f64)gyrus), SONUS_OVIUM_PROPE, SONUS_OVIUM_PROCUL,
        &lucrum, &positio);
    si (lucrum < 0.02f || cursus->sonus_ovium_numerus == ZEPHYRUM)
    {
        cursus->sonus_ovium_procul++;
        redde FALSUM;
    }
    cursus->sonus_sors = cursus->sonus_sors * 1664525u + 1013904223u;
    q = (cursus->sonus_sors >> XVI) % cursus->sonus_ovium_numerus;
    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
        auditus_momentum() + (s64)auditus_mora());
    iussum.ansa = mixtura_rector_capere(cursus->sonus_rector, IV);
    si (mixtura_ansa_nulla(iussum.ansa))
    {
        redde FALSUM;
    }
    cursus->sonus_sors = cursus->sonus_sors * 1664525u + 1013904223u;
    iussum.exempla    = cursus->sonus_ovium_tabula
        + cursus->sonus_ovium_segmenta[q].initium;
    iussum.longitudo  = cursus->sonus_ovium_segmenta[q].longitudo;
    iussum.lucrum     = lucrum * SONUS_OVIUM_LUCRUM
        * cursus->sonus_volumen
        * (0.7f + 0.3f * (f32)((cursus->sonus_sors >> XVI) & 255u)
        / 255.0f);
    iussum.positio  = positio;
    iussum.missio   = cursus->sonus_loci.aula.missio;
    si (!auditus_iubere(&iussum))
    {
        mixtura_rector_dimittere(cursus->sonus_rector, iussum.ansa);
        redde FALSUM;
    }
    cursus->sonus_ovium_sonati++;
    redde VERUM;
}

/* vocem singulam strati sonare (segmentum fortuitum); FALSUM si
 * stratum voces non habet aut sedes deest */
interior b32
_sonum_vocem_sonare (
                   Cursus* cursus,
    constans SonusLociVox* vox)
{
    MixturaIussum iussum;
              i32 k = vox->stratum;
              i32 m;

    si (   k                            >= SONUS_LOCI_STRATA_MAXIMA
        || cursus->sonus_segmentorum[k] == ZEPHYRUM)
    {
        redde FALSUM;
    }
    cursus->sonus_sors = cursus->sonus_sors * 1664525u + 1013904223u;
    m = (cursus->sonus_sors >> XVI) % cursus->sonus_segmentorum[k];
    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
        auditus_momentum() + (s64)auditus_mora());
    iussum.ansa = mixtura_rector_capere(cursus->sonus_rector, V);
    si (mixtura_ansa_nulla(iussum.ansa))
    {
        redde FALSUM;
    }
    iussum.exempla    = cursus->sonus_vocum_tabulae[k]
        + cursus->sonus_segmenta[k][m].initium;
    iussum.longitudo  = cursus->sonus_segmenta[k][m].longitudo;
    iussum.lucrum     = vox->lucrum * cursus->sonus_volumen;
    iussum.positio    = vox->positio;
    iussum.missio     = cursus->sonus_loci.aula.missio;
    si (!auditus_iubere(&iussum))
    {
        mixtura_rector_dimittere(cursus->sonus_rector, iussum.ansa);
        redde FALSUM;
    }
    cursus->sonus_sonatae++;
    redde VERUM;
}

/* exitum soni aperire et strata continua quae fontem generatum habent
 * ut voces iterantes incipere (lucrum 0). Sine exitu (suggestus sine
 * sono, instrumentum nullum): linea una, ludus tacitus pergit */
interior vacuum
_sonum_parare (
                    Cursus* cursus,
         constans Optiones* optiones,
    constans TerrenumRegio* regio)
{
                 MixturaForma  forma_mixturae;
                 AuditusForma  forma;
    constans SonusLociStratum* strata;
                          s64  momentum;
                          i32  n;
                          i32  k;

    /* passus fixus tacet: exitus soni tempore vero currit */
    si (   optiones->sonus == ZEPHYRUM || cursus->fumat
        || cursus->passus.activus)
    {
        redde;
    }
    forma_mixturae.voces   = XXXII;
    forma_mixturae.iussa   = CXXVIII;
    forma_mixturae.nuntii  = CXXVIII;
    forma.iussa            = CXXVIII;
    forma.nuntii           = CXXVIII;
    strata                 = sonus_loci_strata_ordinaria(&n);
    cursus->sonus_mixtura  = mixtura_creare(cursus->piscina,
        &forma_mixturae);
    cursus->sonus_rector   = mixtura_rectorem_creare(cursus->piscina,
        forma_mixturae.voces);
    si (   !cursus->sonus_mixtura || !cursus->sonus_rector
        || !sonus_loci_parare(&cursus->sonus_loci, strata, n,
               (i64)optiones->terrenum)
        || !auditus_aperire(cursus->sonus_mixtura, &forma,
               cursus->piscina))
    {
        imprimere("ambulator: sonus: exitus non apertus (tacet)\n");
        redde;
    }
    cursus->sonus_apertus      = VERUM;
    cursus->sonus_sors         = (i32)optiones->terrenum + XVII;
    cursus->sonus_aula_missa   = -1.0f;
    cursus->sonus_regio        = *regio;
    cursus->sonus_volumen      = (f32)optiones->sonus / 100.0f;
    cursus->sonus_tempus_anni  = cursus->tempus_anni;
    per (k = ZEPHYRUM; k < n; k++)
    {
         MixturaIussum  iussum;
          constans f32* exempla;
                   i32  longitudo = ZEPHYRUM;

        cursus->sonus_missa[k] = -1.0f;
        si (k == ZEPHYRUM)
        {
            cursus->sonus_ovium_tabula = _voces_ex_plagula(cursus,
                "ovis", cursus->sonus_ovium_segmenta,
                SONUS_OVIUM_MAXIMA, &cursus->sonus_ovium_numerus);
        }
        si (strata[k].genus != SONUS_LOCI_CONTINUUM)
        {
            _sonum_voces_parare(cursus, k, strata);
            perge;
        }
        exempla = _sonum_circulare(cursus, strata[k].fons,
            (i64)(k + I), &longitudo);
        si (!exempla)
        {
            perge;      /* fons sine sono: stratum tacet */
        }
        /* momentum POST lectionem plagulae: lectio longa est et
         * iussum aliter tardum veniret */
        momentum = auditus_momentum() + (s64)auditus_mora()
            + SONUS_FREQUENTIA / X;
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
            momentum);
        iussum.ansa = mixtura_rector_capere(cursus->sonus_rector, X);
        si (mixtura_ansa_nulla(iussum.ansa))
        {
            perge;
        }
        iussum.exempla    = exempla;
        iussum.longitudo  = longitudo;
        iussum.iterans    = VERUM;
        iussum.lucrum     = 0.0f;
        /* strata alternis paulum sinistra et dextra */
        iussum.positio    = (k % II) ? 0.3f : -0.3f;
        si (!auditus_iubere(&iussum))
        {
            mixtura_rector_dimittere(cursus->sonus_rector,
                iussum.ansa);
            perge;
        }
        cursus->sonus_ansae[k] = iussum.ansa;
        cursus->sonus_voces++;
    }
    imprimere("ambulator: sonus: apertus, mora %u quadra, strata"
        " sonantia %u ex %u, plagulae %u\n",
        (insignatus integer)auditus_mora(),
        (insignatus integer)cursus->sonus_voces,
        (insignatus integer)n,
        (insignatus integer)cursus->sonus_plagulae);
}

/* factores loci circa personam ex terra legere */
interior vacuum
_sonum_locum_legere (
    Cursus* cursus)
{
    hic_manens constans f32 PUNCTA[V][II] = {
        { 0.0f, 0.0f }, { 1.0f, 0.0f }, { -1.0f, 0.0f },
        { 0.0f, 1.0f }, { 0.0f, -1.0f }
    };
    hic_manens constans f32  RADII[III] = { 6.0f, 14.0f, 24.0f };
     constans TerrenumRegio* r = &cursus->sonus_regio;
             SonusLociLocus* l = &cursus->sonus_locus;
                        f32  x = cursus->ambulator.latus.corpus.x;
                        f32  z = cursus->ambulator.latus.corpus.z;
                        f32  silva = 0.0f;
                        f32  saxa = 0.0f;
                        f32  aqua = 0.0f;
                        i32  j;
                        i32  k;

    /* pars arborum latifoliarum: cellae circa personam (quaque
     * altera, radio XV unitatum), semel in secunda */
    si (cursus->sonus_frondium_vices % IV == ZEPHYRUM)
    {
        s32 cx       = (s32)floor((f64)(x / TERRENUM_CELLA));
        s32 c_z      = (s32)floor((f64)(z / TERRENUM_CELLA));
        i32 arbores  = ZEPHYRUM;
        i32 latae    = ZEPHYRUM;
        s32 a;
        s32 b;

        per (a = -VI; a <= VI; a += II)
        {
            per (b = -VI; b <= VI; b += II)
            {
                TerrenumRes res;

                si (   terrenum_res_cellae(r, cx + a, c_z + b, &res)
                    && res.genus == TERRENUM_RES_ARBOR)
                {
                    arbores++;
                    si (TERRENUM_ARBOR_EST_LATA(res.arbor))
                    {
                        latae++;
                    }
                }
            }
        }
        l->factores[SONUS_LOCI_FRONDES] = arbores
            ? (f32)latae / (f32)arbores : 0.0f;
    }
    cursus->sonus_frondium_vices++;
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 punctum_x = x + PUNCTA[k][ZEPHYRUM] * SONUS_RADIUS_LOCI;
        f32 punctum_z = z + PUNCTA[k][I] * SONUS_RADIUS_LOCI;

        silva  += terrenum_silva(r, punctum_x, punctum_z) * 0.2f;
        saxa   += terrenum_saxetum(r, punctum_x, punctum_z) * 0.2f;
    }
    /* aqua: anulus proximus in quo solum sub aqua est (VIII
     * directiones); in aqua ipsa plena */
    si (terrenum_altitudo(r, x, z) < r->aqua)
    {
        aqua = 1.0f;
    }
    per (j = ZEPHYRUM; j < III && aqua == 0.0f; j++)
    {
        per (k = ZEPHYRUM; k < VIII; k++)
        {
            f64 angulus    = (f64)k * 0.7853981633974483;
            f32 punctum_x  = x + RADII[j] * (f32)cos(angulus);
            f32 punctum_z  = z + RADII[j] * (f32)sin(angulus);

            si (terrenum_altitudo(r, punctum_x, punctum_z) < r->aqua)
            {
                aqua = 1.0f - RADII[j] / 30.0f;
                frange;
            }
        }
    }
    l->tempus_anni  = cursus->tempus_anni;
    l->hora         = cursus->hora;
    /* ventus ambulatoris flexio est in unitatibus: 0.4 ventus plenus */
    l->factores[SONUS_LOCI_VENTUS]   = cursus->ventus / 0.4f;
    l->factores[SONUS_LOCI_SILVA]    = silva;
    l->factores[SONUS_LOCI_AQUA]     = aqua;
    l->factores[SONUS_LOCI_SAXETUM]  = saxa;
    l->factores[SONUS_LOCI_PLUVIA]   = cursus->aura_valet
        ? aura_effectus(&cursus->aura).pluvia : 0.0f;
}

/* quoque quadro: nuntii mixturae, locus, lucra stratorum in voces */
interior vacuum
_sonum_curare (
    Cursus* cursus,
       s64  ms)
{
    MixturaNuntius nuntius;
      SonusLociVox vox;
               f32 secundae = (f32)ms / 1000.0f;
               f32 flatus;
               s64 momentum;
               i32 k;

    si (!cursus->sonus_apertus || !(secundae > 0.0f))
    {
        redde;
    }
    dum (auditus_nuntium_legere(&nuntius))
    {
        si (nuntius.genus == MIXTURA_NUNTIUS_CENSUS)
        {
            si (nuntius.census.apex > cursus->sonus_apex)
            {
                cursus->sonus_apex = nuntius.census.apex;
            }
            cursus->sonus_tarda = nuntius.census.iussa_tarda;
        }
        mixtura_rector_tractare(cursus->sonus_rector, &nuntius);
    }
    /* census semel in secunda: apex summae in relatione exitus (an
     * sonus vere fluat, sine auribus) */
    cursus->sonus_census_mora -= secundae;
    si (cursus->sonus_census_mora <= 0.0f)
    {
        MixturaIussum iussum;

        cursus->sonus_census_mora = 1.0f;
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_CENSUM_PETERE,
            auditus_momentum() + (s64)auditus_mora());
        (vacuum)auditus_iubere(&iussum);
    }
    si (secundae > 0.5f)
    {
        secundae = 0.5f;
    }
    cursus->sonus_tempus     += secundae;
    cursus->sonus_loci_mora  -= secundae;
    si (cursus->sonus_loci_mora <= 0.0f)
    {
        cursus->sonus_loci_mora = SONUS_LOCI_INTERVALLUM;
        _sonum_locum_legere(cursus);
    }
    cursus->sonus_locus.tempus_anni  = cursus->tempus_anni;
    cursus->sonus_locus.hora         = cursus->hora;
    si (cursus->tempus_anni != cursus->sonus_tempus_anni)
    {
        /* tempus anni sub velo mutatum: sine lenitione */
        cursus->sonus_tempus_anni = cursus->tempus_anni;
        sonus_loci_statim(&cursus->sonus_loci, &cursus->sonus_locus);
    }
    alioquin
    {
        sonus_loci_promovere(&cursus->sonus_loci, &cursus->sonus_locus,
            secundae);
    }
    /* voces singulae: stratum sine plagula omittitur */
    dum (sonus_loci_vocem_haurire(&cursus->sonus_loci, &vox))
    {
        si (!_sonum_vocem_sonare(cursus, &vox))
        {
            cursus->sonus_vocatae++;
        }
    }
    /* balatus: quae ovis et ubi, bibliotheca gregis dicit */
    si (cursus->oves)
    {
        GrexVox balatus[IV];
            i32 n = grex_voces_haurire(cursus->oves, balatus, IV);

        per (k = ZEPHYRUM; k < n; k++)
        {
            (vacuum)_sonum_ovem_sonare(cursus, &balatus[k]);
        }
    }
    /* aula loci in reverberationem mixturae, si mutata */
    cursus->sonus_aula_mora -= secundae;
    si (cursus->sonus_aula_mora <= 0.0f)
    {
        constans SonusLociAula* aula = &cursus->sonus_loci.aula;

        cursus->sonus_aula_mora = SONUS_AULAE_INTERVALLUM;
        si (fabs((f64)(aula->aula - cursus->sonus_aula_missa)) > 0.02)
        {
            MixturaIussum iussum;

            mixtura_iussum_parare(&iussum,
                MIXTURA_IUSSUM_REVERBERATIONEM_PONERE,
                auditus_momentum() + (s64)auditus_mora());
            iussum.lucrum                  = 0.8f;
            iussum.reverberatio.aula       = aula->aula;
            iussum.reverberatio.mollities  = aula->mollities;
            iussum.reverberatio.latitudo   = 1.0f;
            si (auditus_iubere(&iussum))
            {
                cursus->sonus_aula_missa = aula->aula;
            }
        }
    }
    cursus->sonus_iussi_mora -= secundae;
    si (cursus->sonus_iussi_mora > 0.0f)
    {
        redde;
    }
    cursus->sonus_iussi_mora = SONUS_IUSSI_INTERVALLUM;
    /* flatus: ventus lente tumet et residit (duae undae) */
    flatus = 0.78f + 0.22f * (f32)(
        0.6 * sin((f64)cursus->sonus_tempus * 0.31)
        + 0.4 * sin((f64)cursus->sonus_tempus * 0.83 + 1.3));
    momentum = auditus_momentum() + (s64)auditus_mora();
    per (k = ZEPHYRUM; k < cursus->sonus_loci.numerus; k++)
    {
        MixturaIussum iussum;
                  f32 lucrum;

        si (mixtura_ansa_nulla(cursus->sonus_ansae[k]))
        {
            perge;
        }
        lucrum = sonus_loci_lucrum(&cursus->sonus_loci, k)
            * cursus->sonus_volumen;
        si (strcmp(cursus->sonus_loci.strata[k].fons, "ventus")
            == ZEPHYRUM)
        {
            lucrum *= flatus;
        }
        si (fabs((f64)(lucrum - cursus->sonus_missa[k])) < 0.001)
        {
            perge;
        }
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_VOCEM_PONERE,
            momentum);
        iussum.ansa     = cursus->sonus_ansae[k];
        iussum.lucrum   = lucrum;
        iussum.positio  = (k % II) ? 0.3f : -0.3f;
        iussum.clivus   = SONUS_FREQUENTIA / X;
        si (auditus_iubere(&iussum))
        {
            cursus->sonus_missa[k] = lucrum;
        }
    }
}

interior vacuum
_sonum_claudere (
    Cursus* cursus)
{
    si (cursus->sonus_apertus)
    {
        auditus_claudere();
        cursus->sonus_apertus = FALSUM;
    }
}

/* formas generis in tempore anni servare (tesseris nondum datae) */
interior vacuum
_formas_servare (
                           Cursus* cursus,
                              i32  tempus,
                              i32  genus,
    constans TerrenumArborisForma* formae,
                              i32  numerus,
                              i32  gradus)
{
    i32 k;

    si (tempus >= IV || genus >= TERRENUM_ARBORES_NUMERUS)
    {
        redde;
    }
    si (numerus > TERRENUM_TESSERAE_ARBORES_MAXIMAE)
    {
        numerus = TERRENUM_TESSERAE_ARBORES_MAXIMAE;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        cursus->arborum_formae[tempus][genus][k] = formae[k];
    }
    cursus->arborum_numeri[tempus][genus]  = numerus;
    cursus->arborum_gradus[genus]          = gradus;
}

/* color herbae per tempus anni (StatuaPictrixLux.herbae: linearis,
 * claritatis fere unius) et vis: ver flavovirens, aestas ut picta
 * est, autumnus aureus aridus, hiems stramen (stipulae; solum sub
 * nive) */
hic_manens constans f32 HERBAE_TEMPORIS[IV][IV] = {
    { 0.85f, 1.12f, 0.25f, 0.60f },
    { 1.00f, 1.00f, 1.00f, 0.00f },
    { 1.55f, 0.88f, 0.35f, 0.60f },
    { 1.60f, 0.86f, 0.55f, 0.90f }
};

/* gramen temporis anni: hieme STIPULAE (rarae, breves, paucarum
 * laminarum) e nive exstant; aliter ut optiones dicunt */
interior vacuum
_gramen_temporis_ponere (
    Cursus* cursus)
{
    si (!cursus->tesserae)
    {
        redde;
    }
    si (cursus->graminis_radius == ZEPHYRUM)
    {
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->tesserae,
            NIHIL, ZEPHYRUM);
    }
    alioquin si (cursus->tempus_anni == III)
    {
        GramenMores stipulae = cursus->graminis_mores;

        stipulae.densitas  *= 0.35f;
        si (stipulae.densitas < GRAMEN_DENSITAS_MINIMA)
        {
            stipulae.densitas = GRAMEN_DENSITAS_MINIMA;
        }
        stipulae.altitudo  *= 0.45f;
        si (stipulae.laminae > III)
        {
            stipulae.laminae = III;
        }
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->tesserae,
            &stipulae, cursus->graminis_radius);
    }
    alioquin
    {
        (vacuum)terrenum_tesserae_gramen_ponere(cursus->tesserae,
            &cursus->graminis_mores, cursus->graminis_radius);
    }
}

/* ARBORES LONGINQUAE (longinqua-spec gradus II): summum in tessera
 * longinqua una */
#define ARBORES_LONGINQUAE_MAXIMAE  DC
/* coma: triangula supra hanc partem altitudinis */
#define COMAE_LIMEN  0.35f
/* foramen lene: unitates in secunda quibus latus ad metam it */
#define FORAMINIS_CELERITAS  48.0f

/* -specula: oculus tot gradibus deorsum spectat */
#define SPECULAE_INCLINATIO  8.0f
/* radius comae ad altitudinem: infra hoc arbor longinqua conus */
#define ARBORIS_CONICAE_RATIO  0.14f

/* color medius linearis texturae (per alpha); FALSUM si vacua */
interior b32
_texturae_color_medius (
    constans Imago* imago,
               f32  color[III])
{
    f64 summa[III];
    f64 pondus = 0.0;
    i32 n;
    i32 k;

    si (!imago || !imago->pixela)
    {
        redde FALSUM;
    }
    summa[ZEPHYRUM]  = summa[I] = summa[II] = 0.0;
    n                = imago->latitudo * imago->altitudo;
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans i8* p = &imago->pixela[(memoriae_index)k * IV];
                f64  a = (f64)p[III] / 255.0;

        summa[ZEPHYRUM]  += a * pow((f64)p[ZEPHYRUM] / 255.0, 2.2);
        summa[I]         += a * pow((f64)p[I] / 255.0, 2.2);
        summa[II]        += a * pow((f64)p[II] / 255.0, 2.2);
        pondus           += a;
    }
    si (!(pondus > 0.0))
    {
        redde FALSUM;
    }
    color[ZEPHYRUM]  = (f32)(summa[ZEPHYRUM] / pondus);
    color[I]         = (f32)(summa[I] / pondus);
    color[II]        = (f32)(summa[II] / pondus);
    redde VERUM;
}

/* formam arboris veram metiri: altitudo, radius comae (radix media
 * quadrata distantiae ab axe per aream, aucta ad marginem) et color
 * comae medius linearis (materia per texturam). FALSUM si vacua */
interior b32
_formam_metiri (
    constans Statua* s,
                f32* altitudo,
                f32* radius,
                f32  color[III])
{
    f64 summa[III];
    f64 foliorum[III];
    f64 area_tota      = 0.0;
    f64 area_foliorum  = 0.0;
    f64 quadrata       = 0.0;
    f32 summum         = 0.0f;
    i32 p;
    i32 k;

    si (!s || s->verticum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 y = s->positiones[(memoriae_index)k * III + I];

        si (y > summum)
        {
            summum = y;
        }
    }
    si (!(summum > 0.0f))
    {
        redde FALSUM;
    }
    summa[ZEPHYRUM]     = summa[I] = summa[II] = 0.0;
    foliorum[ZEPHYRUM]  = foliorum[I] = foliorum[II] = 0.0;
    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        constans StatuaPars* pars = &s->partes[p];
                        f32  tinctura[III];
                        /* folia tremunt (StatuaMateria.tremula),
                         * lignum non */
                        b32 folium = pars->materia >= ZEPHYRUM
                            && s->materiae[pars->materia].tremula
                                > 0.0f;

        tinctura[ZEPHYRUM] = tinctura[I] = tinctura[II] = 1.0f;
        si (pars->materia >= ZEPHYRUM)
        {
            constans StatuaMateria* m = &s->materiae[pars->materia];
                               f32  t[III];

            tinctura[ZEPHYRUM]  = m->color[ZEPHYRUM];
            tinctura[I]         = m->color[I];
            tinctura[II]        = m->color[II];
            si (   m->textura >= ZEPHYRUM
                && _texturae_color_medius(&s->texturae[m->textura],
                       t))
            {
                tinctura[ZEPHYRUM]  *= t[ZEPHYRUM];
                tinctura[I]         *= t[I];
                tinctura[II]        *= t[II];
            }
        }
        per (k = ZEPHYRUM; k + II < pars->indicum; k += III)
        {
            constans i32* ix = &s->indices[pars->index_primus + k];
            constans f32* a  = &s->positiones[
                (memoriae_index)ix[ZEPHYRUM] * III];
            constans f32* b  = &s->positiones[
                (memoriae_index)ix[I] * III];
            constans f32* c  = &s->positiones[
                (memoriae_index)ix[II] * III];
                     f64 u_x  = (f64)(b[ZEPHYRUM] - a[ZEPHYRUM]);
                     f64 u_y  = (f64)(b[I] - a[I]);
                     f64 u_z  = (f64)(b[II] - a[II]);
                     f64 v_x  = (f64)(c[ZEPHYRUM] - a[ZEPHYRUM]);
                     f64 v_y  = (f64)(c[I] - a[I]);
                     f64 v_z  = (f64)(c[II] - a[II]);
                     f64 nx   = u_y * v_z - u_z * v_y;
                     f64 ny   = u_z * v_x - u_x * v_z;
                     f64 n_z  = u_x * v_y - u_y * v_x;
                     f64 area = 0.5 * sqrt(nx * nx + ny * ny
                         + n_z * n_z);
                     f64 mx = (f64)(a[ZEPHYRUM] + b[ZEPHYRUM]
                         + c[ZEPHYRUM]) / 3.0;
                     f64 my   = (f64)(a[I] + b[I] + c[I]) / 3.0;
                     f64 m_z  = (f64)(a[II] + b[II] + c[II]) / 3.0;

            si (my < (f64)(COMAE_LIMEN * summum))
            {
                perge;
            }
            area_tota        += area;
            quadrata         += area * (mx * mx + m_z * m_z);
            summa[ZEPHYRUM]  += area * (f64)tinctura[ZEPHYRUM];
            summa[I]         += area * (f64)tinctura[I];
            summa[II]        += area * (f64)tinctura[II];
            si (folium)
            {
                area_foliorum       += area;
                foliorum[ZEPHYRUM]  += area * (f64)tinctura[ZEPHYRUM];
                foliorum[I]         += area * (f64)tinctura[I];
                foliorum[II]        += area * (f64)tinctura[II];
            }
        }
    }
    si (!(area_tota > 0.0))
    {
        redde FALSUM;
    }
    *altitudo        = summum;
    *radius          = (f32)(1.3 * sqrt(quadrata / area_tota));
    color[ZEPHYRUM]  = (f32)(summa[ZEPHYRUM] / area_tota);
    color[I]         = (f32)(summa[I] / area_tota);
    color[II]        = (f32)(summa[II] / area_tota);
    /* coma foliata: color foliorum solorum (lignum intus latet) */
    si (area_foliorum > 0.0)
    {
        color[ZEPHYRUM]  = (f32)(foliorum[ZEPHYRUM] / area_foliorum);
        color[I]         = (f32)(foliorum[I] / area_foliorum);
        color[II]        = (f32)(foliorum[II] / area_foliorum);
    }
    redde VERUM;
}

/* tabulam arborum longinquarum ex formis veris ponere: mensurae ex
 * formis AESTATIS (ne tesserae longinquae cum tempore anni
 * restruantur), color ex forma vetere temporis praesentis. Arbor
 * lata hieme nuda: rami tenues procul vix apparent, ergo forma eius
 * non pingitur */
interior vacuum
_arbores_longinquas_ponere (
    Cursus* cursus)
{
    TerrenumArboresLonginquae tabula;
                          i32 genus;

    si (!cursus->longinqua || cursus->tempus_anni >= IV)
    {
        redde;
    }
    memset(&tabula, ZEPHYRUM, magnitudo(tabula));
    tabula.maximae = ARBORES_LONGINQUAE_MAXIMAE;
    per (genus = ZEPHYRUM; genus < TERRENUM_ARBORES_NUMERUS; genus++)
    {
        TerrenumArborLonginqua* a = &tabula.genera[genus];
                           i32  gradus
                               = cursus->arborum_gradus[genus] > I
                               ? cursus->arborum_gradus[genus] : I;
                           i32 aestate
                               = cursus->arborum_numeri[I][genus]
                                   / gradus;
                           i32 nunc
                               =
                               cursus->arborum_numeri[cursus->tempus_anni][genus]
                               / gradus;
                           f32 color[III];
                           f32 ignotum;

        si (   aestate == ZEPHYRUM || nunc == ZEPHYRUM
            || !_formam_metiri(
                   cursus->arborum_formae[I][genus][ZEPHYRUM].statua,
                   &a->altitudo[ZEPHYRUM], &a->latitudo[ZEPHYRUM],
                   color)
            || !_formam_metiri(
                   cursus->arborum_formae[I][genus][aestate - I]
                       .statua,
                   &a->altitudo[I], &a->latitudo[I], color)
            || !_formam_metiri(
                   cursus->arborum_formae[cursus->tempus_anni][genus]
                       [nunc - I].statua,
                   &ignotum, &ignotum, a->color))
        {
            perge;
        }
        a->adest    = VERUM;
        a->nivalis  = !TERRENUM_ARBOR_EST_LATA(genus);
        /* arbor angusta (picea) conus; ceterae glebae */
        a->conica   = a->latitudo[I]
            < ARBORIS_CONICAE_RATIO * a->altitudo[I];
        si (   cursus->tempus_anni == III
            && TERRENUM_ARBOR_EST_LATA(genus))
        {
            a->nuda = VERUM;
        }
        alioquin si (cursus->tempus_anni == III)
        {
            /* conifera hieme nive onusta (formae verae nivem in
             * ramis ferunt; conus latera ardua habet) */
            a->color[ZEPHYRUM]  = 0.25f * a->color[ZEPHYRUM] + 0.60f;
            a->color[I]         = 0.25f * a->color[I] + 0.63f;
            a->color[II]        = 0.25f * a->color[II] + 0.66f;
        }
        fprintf(stderr, "ambulator: arbor longinqua %u: altitudo"
            " %.1f .. %.1f, coma %.1f .. %.1f, color %.3f %.3f"
            " %.3f\n", (insignatus integer)genus,
            (f64)a->altitudo[ZEPHYRUM], (f64)a->altitudo[I],
            (f64)a->latitudo[ZEPHYRUM], (f64)a->latitudo[I],
            (f64)a->color[ZEPHYRUM], (f64)a->color[I],
            (f64)a->color[II]);
    }
    terrenum_longinqua_arbores_ponere(cursus->longinqua, &tabula);
}

/* formas temporis anni praesentis tesseris dare: tesserae arbores
 * per indicem formae tenent, ergo arbores stantes formam novam
 * statim induunt (numerus formarum per tempora idem) */
interior vacuum
_arbores_temporis_ponere (
    Cursus* cursus)
{
    i32 genus;

    si (!cursus->tesserae || cursus->tempus_anni >= IV)
    {
        redde;
    }
    per (genus = ZEPHYRUM; genus < TERRENUM_ARBORES_NUMERUS; genus++)
    {
        i32 numerus
            = cursus->arborum_numeri[cursus->tempus_anni][genus];

        si (numerus == ZEPHYRUM)
        {
            perge;
        }
        (vacuum)terrenum_tesserae_arbores_ponere(cursus->tesserae,
            genus, cursus->arborum_formae[cursus->tempus_anni][genus],
            numerus);
        si (cursus->arborum_gradus[genus] > I)
        {
            (vacuum)terrenum_tesserae_arborum_gradus_ponere(
                cursus->tesserae, genus,
                cursus->arborum_gradus[genus]);
        }
    }
    _arbores_longinquas_ponere(cursus);
}

#define FORMA_IN_SAXO    VII      /* inter BETULARUM_FORMAE */
#define SAXI_OBSTACULUM  0.95f    /* radius saxi cum radicibus */

/* betulae: alba ("betula", TERRENUM_ARBOR_LATA) et lutea
 * ("betula_lutea", TERRENUM_ARBOR_LUTEA: altior, crassior, furcata) */
interior vacuum
_betulas_parare (
                Cursus* cursus,
                   i32  tempus,
    constans character* titulus,
                   i32  genus,
                   b32  lutea)
{
        constans Genitor* solitus = genitores_invenire(titulus);
        constans Genitor* in_saxo  = lutea
            ? genitores_invenire("betula_in_saxo") : NIHIL;
    TerrenumArborisForma formae[BETULARUM_FORMAE];
                     s64 ante     = fenestra_tempus_ms();
                     i32 numerus  = ZEPHYRUM;
                     i32 k;

    si (!solitus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < BETULARUM_FORMAE; k++)
    {
        /* forma una luteae (aetate provecta) SUPER SAXUM nata est:
         * genitor alter, claves eaedem */
        constans Genitor* g = (in_saxo && k == FORMA_IN_SAXO)
            ? in_saxo : solitus;
        GenitorPetitio  petitio;
                Statua* statua;
                   f32  aetas = (f32)k / (f32)(BETULARUM_FORMAE - I);
                   f32  crassitudo = lutea
                       ? 0.14f + 0.34f * aetas * aetas + 0.05f * aetas
                       : 0.10f + 0.28f * aetas * aetas
                           + 0.04f * aetas;

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen        = k * XLI + VII;
        petitio.tempus_anni  = (f32)tempus;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "altitudo"),
            lutea ? 6.0f + 11.5f * aetas : 5.0f + 10.5f * aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "crassitudo"), crassitudo);
        /* veteres interdum pluribus truncis */
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "trunci"),
            lutea ? (k % V == IV ? 2.0f : 1.0f)
                : (k % IV == III ? 2.0f + (f32)(k / VII) : 1.0f));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "inclinatio"),
            2.0f + (f32)((k * VII) % XI));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "curvatura"),
            0.15f + 0.07f * (f32)((k * III) % VII));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "rami"),
            6.0f + 13.0f * aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "coma_initium"),
            0.26f + 0.22f * aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "folia_densitas"),
            2.0f + (lutea ? 1.0f : 2.0f) * aetas);
        si (lutea)
        {
            /* iuvenes minus furcantur */
            (vacuum)genitor_valorem_ponere(g, &petitio,
                genitor_parametrum_invenire(g, "furcae"),
                0.35f + 0.5f * aetas);
            /* tertia quaeque in radicibus grallatoriis stat */
            si (k % III == II)
            {
                f32 radicum_altitudo = 0.5f + 0.9f * aetas;

                (vacuum)genitor_valorem_ponere(g, &petitio,
                    genitor_parametrum_invenire(g, "grallae"),
                    radicum_altitudo);
                crassitudo += 0.35f * radicum_altitudo;
            }
        }
        si (g == in_saxo)
        {
            /* obstaculum: saxum totum, cylindrus unus */
            crassitudo = SAXI_OBSTACULUM;
        }
        statua = genitor_gignere(g, &petitio, cursus->piscina);
        si (statua)
        {
            formae[numerus].statua   = statua;
            formae[numerus].truncus  = crassitudo;
            numerus++;
        }
    }
    _formas_servare(cursus, tempus, genus, formae, numerus, I);
    si (tempus == cursus->tempus_anni)
    {
        imprimere("ambulator: %s: formae %u, %ld ms\n", titulus,
            (insignatus integer)numerus,
            (longus)(fenestra_tempus_ms() - ante));
    }
}

/* coniferae terrae infinitae (picea rubens, pinus strobus): ut
 * acera, duo gradus aperturae, in quoque formae ordine aetatis */
interior vacuum
_coniferas_parare (
                Cursus* cursus,
                   i32  tempus,
    constans character* titulus,
                   i32  genus,
                vacuum (*mensor) (
                    constans GenitorPetitio*,
                    GenitorConiferaMensurae*))
{
        constans Genitor* g = genitores_invenire(titulus);
    TerrenumArborisForma  formae[ACERUM_AETATES * ACERUM_GRADUS];
                     s64  ante     = fenestra_tempus_ms();
                     i32  numerus  = ZEPHYRUM;
                     i32  k;

    si (!g)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < ACERUM_AETATES * ACERUM_GRADUS; k++)
    {
        GenitorConiferaMensurae  mensurae;
                 GenitorPetitio  petitio;
                         Statua* statua;
                            f32  aetas = (f32)(k % ACERUM_AETATES)
                                / (f32)(ACERUM_AETATES - I);

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen        = k * XLIII + genus * CI + XIII;
        petitio.tempus_anni  = (f32)tempus;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "aetas"), aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "apertura"),
            k < ACERUM_AETATES ? 0.15f : 0.9f);
        statua = genitor_gignere(g, &petitio, cursus->piscina);
        mensor(&petitio, &mensurae);
        si (!statua)
        {
            /* forma deest: gradus non iam dividerentur */
            numerus = ZEPHYRUM;
            frange;
        }
        formae[numerus].statua   = statua;
        formae[numerus].truncus  = mensurae.radius_trunci;
        numerus++;
    }
    _formas_servare(cursus, tempus, genus, formae, numerus,
        ACERUM_GRADUS);
    si (tempus == cursus->tempus_anni)
    {
        imprimere("ambulator: %s: formae %u, %ld ms\n", titulus,
            (insignatus integer)numerus,
            (longus)(fenestra_tempus_ms() - ante));
    }
}

/* acera sacchara terrae infinitae: duo gradus aperturae (arbor
 * silvae alta et angusta; arbor campi lata, rami humiles), in quoque
 * formae ordine aetatis. Radius trunci ex mensuris genitoris. */
interior vacuum
_acera_parare (
    Cursus* cursus,
       i32  tempus)
{
        constans Genitor* g = genitores_invenire("acer");
    TerrenumArborisForma  formae[ACERUM_AETATES * ACERUM_GRADUS];
                     s64  ante     = fenestra_tempus_ms();
                     i32  numerus  = ZEPHYRUM;
                     i32  k;

    si (!g)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < ACERUM_AETATES * ACERUM_GRADUS; k++)
    {
        GenitorAcerMensurae  mensurae;
             GenitorPetitio  petitio;
                     Statua* statua;
                        f32  aetas = (f32)(k % ACERUM_AETATES)
                            / (f32)(ACERUM_AETATES - I);
                        f32 apertura = k < ACERUM_AETATES
                            ? 0.15f : 0.9f;

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen        = k * XXXVII + XI;
        petitio.tempus_anni  = (f32)tempus;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "aetas"), aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "apertura"), apertura);
        statua = genitor_gignere(g, &petitio, cursus->piscina);
        genitor_acer_mensurae(&petitio, &mensurae);
        si (!statua)
        {
            /* forma deest: gradus non iam dividerentur */
            numerus = ZEPHYRUM;
            frange;
        }
        formae[numerus].statua   = statua;
        formae[numerus].truncus  = mensurae.radius_trunci;
        numerus++;
    }
    _formas_servare(cursus, tempus, TERRENUM_ARBOR_ACER, formae,
        numerus, ACERUM_GRADUS);
    si (tempus == cursus->tempus_anni)
    {
        imprimere("ambulator: acera: formae %u, %ld ms\n",
            (insignatus integer)numerus,
            (longus)(fenestra_tempus_ms() - ante));
    }
}

interior vacuum
_saxa_parare (
    Cursus* cursus)
{
    constans Genitor* g        = genitores_invenire("saxum");
                 s64  ante     = fenestra_tempus_ms();
                 i32  numerus  = ZEPHYRUM;
                 i32  k;

    si (!g)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < SAXORUM_FORMAE; k++)
    {
        GenitorPetitio  petitio;
                Statua* statua;

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen = k * XXXVII + XI;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "rotunditas"),
            0.25f + 0.05f * (f32)(k % VIII));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "facies"),
            6.0f + (f32)((k * V) % VII));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "fracturae"),
            (f32)(k % III));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "cella_prima"),
            (f32)(k % V) - 2.0f);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "tabula"), 2.0f);
        statua = genitor_gignere(g, &petitio, cursus->piscina);
        si (statua)
        {
            cursus->saxa[numerus++] = statua;
        }
    }
    numerus = terrenum_tesserae_saxa_ponere(cursus->tesserae,
        cursus->saxa, numerus);
    imprimere("ambulator: saxa graniti: formae %u, %ld ms\n",
        (insignatus integer)numerus,
        (longus)(fenestra_tempus_ms() - ante));
}


/* ============================================================
 * OVES (grex.h): greges in terra infinita
 * ============================================================ */

interior s32
_ovis_cyclus (
                Cursus* cursus,
    constans character* titulus)
{
    chorda t = chorda_ex_literis(titulus, cursus->piscina);
       i32 k;

    per (k = ZEPHYRUM; k < cursus->ovis->cyclorum; k++)
    {
        si (chorda_aequalis(cursus->ovis->cycli[k].titulus, t))
        {
            redde (s32)k;
        }
    }
    redde -I;
}

/* grex domum habet in campo: non in aqua, non in silva densa, non
 * in clivo arduo aut saxeto */
interior b32
_locus_ovibus_aptus (
    vacuum* contextus,
       f32  x,
       f32  z)
{
           constans Cursus* cursus  = (constans Cursus*)contextus;
    constans TerrenumRegio* r       = &cursus->regio_ovium;

    redde terrenum_altitudo(r, x, z) > r->aqua + 0.6f
        && terrenum_silva(r, x, z) < 0.35f
        && terrenum_saxetum(r, x, z) < 0.5f
        && terrenum_clivus(r, x, z) < 0.45f;
}

/* mores ex tabula communi; MENSURA (-oves 2): grex plenus in omni
 * cella parva */
interior GrexMores
_mores_ovium (
    constans Cursus* cursus)
{
    GrexMores mores = cursus->constitutio.oves;

    si (cursus->oves_plenae)
    {
        mores.frequentia     = 1.0f;
        mores.spatium_sedis  = 30.0f;
        mores.minima         = XII;
        mores.maxima         = XII;
    }
    redde mores;
}

/* statua "sheep" ex volumine et copia gregum. Sine statua: nullae
 * oves (nihil monetur praeter lineam unam) */
interior vacuum
_oves_parare (
                   Cursus* cursus,
        constans Optiones* optiones,
    constans TerrenumRegio* regio)
{
       GrexMores mores;
          chorda titulus = chorda_ex_literis("sheep",
              cursus->piscina);
          chorda  octeti;
   StatuaFructus  f;
             Xar* index;
             b32  inventum = FALSUM;
             i32  k;

    si (optiones->oves <= ZEPHYRUM || !cursus->volumen)
    {
        redde;
    }
    index = statuae_enumerare(cursus->volumen, cursus->piscina);
    per (k = ZEPHYRUM; index && k < xar_numerus(index); k++)
    {
        StatuaeInscriptio* x = (StatuaeInscriptio*)xar_obtinere(index,
            k);

        si (!chorda_aequalis(x->titulus, titulus))
        {
            perge;
        }
        octeti = volumen_massam_promere(cursus->volumen,
            x->sigillum_hex, cursus->piscina, &inventum);
        si (!inventum)
        {
            frange;
        }
        f = statua_glb_legere(octeti, cursus->piscina);
        si (f.successus)
        {
            cursus->ovis = f.statua;
        }
        frange;
    }
    si (!cursus->ovis)
    {
        imprimere("ambulator: oves: statua 'sheep' in volumine"
            " deest\n");
        redde;
    }
    cursus->ovis_forma = mundus_forma(cursus->ovis, cursus->piscina);
    cursus->ovis_matrices = (StereometriaMatrix*)piscina_allocare(
        cursus->piscina, (memoriae_index)GREX_ANIMALIA_MAXIMA
            * ((memoriae_index)cursus->ovis->nodorum + I)
            * magnitudo(StereometriaMatrix));
    cursus->ovis_cycli[GREX_LATET]     = -I;
    cursus->ovis_cycli[GREX_STAT]      = _ovis_cyclus(cursus, "idle");
    cursus->ovis_cycli[GREX_PASCITUR]  = _ovis_cyclus(cursus, "graze");
    cursus->ovis_cycli[GREX_AMBULAT]   = _ovis_cyclus(cursus, "walk");
    cursus->ovis_cycli[GREX_BIBIT]     = _ovis_cyclus(cursus, "graze");
    cursus->ovis_cycli[GREX_FUGIT]     = _ovis_cyclus(cursus, "run");

    cursus->oves_plenae  = optiones->oves >= II;
    mores                = _mores_ovium(cursus);
    cursus->regio_ovium  = *regio;
    cursus->oves         = grex_creare(cursus->piscina,
        (i32)optiones->terrenum, &mores);
}


/* ====================================================
 * PULVIS SUB PEDIBUS (particulae.h): glebae parvae quae crescunt et
 * evanescunt. Quaeque particula statua parva locata est (materia
 * plana, sine mixtione): partes eiusdem generis una pictio fiunt
 * ==================================================== */

/* colores generum (sRGB): terra, harena, saxum, nix, aqua. Herba
 * genus non habet: color soli herbosi viridis est, pulvis non */
hic_manens constans f32 PULVERIS_COLORES[PULVERIS_GENERA][III] = {
    { 196.0f, 176.0f, 146.0f },
    { 226.0f, 212.0f, 176.0f },
    { 190.0f, 188.0f, 182.0f },
    { 240.0f, 244.0f, 250.0f },
    { 206.0f, 228.0f, 240.0f }
};

#define PULVIS_NIX   III
#define PULVIS_AQUA  IV

interior vacuum
_pulverem_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    i32 k;

    si (optiones->pulvis <= ZEPHYRUM || !cursus->sp)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < PULVERIS_GENERA; k++)
    {
        StatuaStructor* structor = statua_structor_creare(
            cursus->piscina);
                   s32  materia;
                Statua* statua;

        si (!structor)
        {
            redde;
        }
        materia = statua_structor_materia(structor,
            PULVERIS_COLORES[k][ZEPHYRUM], PULVERIS_COLORES[k][I],
            PULVERIS_COLORES[k][II], FALSUM);
        (vacuum)statua_structor_materia_nivalis(structor, materia,
            FALSUM);
        /* gleba diametri I: mensura particulae diameter est */
        statua_structor_gleba(structor, materia,
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_vector(0.5f, 0.42f, 0.5f), 0.25f,
            (i32)(XI + k));
        statua = statua_structor_finire(structor);
        si (!statua)
        {
            redde;
        }
        cursus->pulveris_matrices[k] = (StereometriaMatrix*)
            piscina_conari_allocare(cursus->piscina,
                ((memoriae_index)statua->nodorum + I)
                    * magnitudo(StereometriaMatrix));
        si (!cursus->pulveris_matrices[k])
        {
            redde;
        }
        statua_positura(statua, -I, 0.0f, cursus->pulveris_matrices[k]);
        cursus->pulveris_statuae[k] = statua;
    }
    cursus->pulvis = particulae_creare(cursus->piscina, PULVIS_MAXIMUS,
        (i64)MCMXCIX);
}

/* VERUM si scaena nunc nivalis est (-nix coacta, scaena praevia
 * nivalis, aut hiems in terra) */
interior b32
_nix_adest (
    constans Cursus* cursus)
{
    redde    cursus->nix_coacta > 0.5f
          || (cursus->nix_coacta < 0.0f && cursus->scaena
              && cursus->plagula_valet
              && cursus->plagula.descriptio.nix > 0.5f)
          || (cursus->nix_coacta < 0.0f && cursus->tesserae
              && !cursus->scaena && cursus->tempus_anni == III);
}

/* nix CADIT: in terra infinita solum cum aura ningit; alibi ubi nix
 * adest */
interior f32
_nix_cadens (
    constans Cursus* cursus)
{
    si (cursus->aura_valet)
    {
        f32 vis = aura_effectus(&cursus->aura).nix / 0.6f;

        redde vis > 1.0f ? 1.0f : vis;
    }
    redde _nix_adest(cursus) ? 1.0f : 0.0f;
}

/* quae pars diei nunc est (aura per partem manet) */
interior i32
_aurae_pars (
    constans Cursus* cursus)
{
    i32 pars = (i32)(cursus->hora * (f32)AURA_PARTES_DIEI / 24.0f);

    redde pars >= AURA_PARTES_DIEI ? AURA_PARTES_DIEI - I : pars;
}

/* quoque quadro: aura terrae infinitae. Genus ex semine, tempore
 * anni, die et parte diei (nisi coacta); status lente sequitur;
 * ventus cursus ex vento basis et factore aurae */
/* auram cogere (genus infra 0: aura ex semine redit et lente
 * sequitur). @statim: status statim plenus; aliter aura coacta
 * lente ad metam it. Optio -aura (statim) et iussum portus hinc */
interior vacuum
_auram_cogere (
    Cursus* cursus,
       s32  genus,
       b32  statim)
{
    si (genus < ZEPHYRUM)
    {
        cursus->aura_coacta  = FALSUM;
        cursus->aura_fluit   = FALSUM;
        redde;
    }
    cursus->aura_coacta = VERUM;
    si (statim)
    {
        aura_initiare_morum(&cursus->aura,
            &cursus->constitutio.aura, genus);
        cursus->aura_fluit = FALSUM;
    }
    alioquin
    {
        aura_metam_ponere(&cursus->aura, genus);
        cursus->aura_fluit = VERUM;
    }
}

interior vacuum
_auram_curare (
    Cursus* cursus,
       s64  ms)
{
    b32 valet = cursus->tesserae != NIHIL && !cursus->scaena;

    si (!valet)
    {
        cursus->aura_valet  = FALSUM;
        cursus->ventus      = cursus->ventus_basis;
        redde;
    }
    si (!cursus->aura_coacta)
    {
               s32 genus;
        AuraNumeri meta = aura_meta_partis_morum(
            &cursus->constitutio.aura, cursus->aurae_semen,
            (s32)cursus->tempus_anni, LOCUS_UMIDUS,
            cursus->dies_acti, _aurae_pars(cursus), &genus);

        si (!cursus->aura_valet)
        {
            /* initium: aura diei statim plena */
            aura_initiare_morum(&cursus->aura,
                &cursus->constitutio.aura, genus);
            aura_metam_propriam_ponere(&cursus->aura, genus, meta);
            cursus->aura.status = cursus->aura.meta;
        }
        alioquin
        {
            /* pars nova metam suam fert (dies serenus alius
             * aliam copiam nubium habet) */
            aura_metam_propriam_ponere(&cursus->aura, genus, meta);
        }
        aura_gradi(&cursus->aura, (f32)ms / 1000.0f);
    }
    alioquin si (cursus->aura_fluit)
    {
        /* iussum portus: aura coacta lente ad metam it */
        aura_gradi(&cursus->aura, (f32)ms / 1000.0f);
    }
    cursus->aura_valet  = VERUM;
    cursus->ventus      = cursus->ventus_basis
        * aura_effectus(&cursus->aura).ventus;
    /* nubes vento feruntur (directio venti 0.8, 0.6) et formam
     * lente mutant; locus strati contra ventum it */
    cursus->nubium_locus[ZEPHYRUM] -= 0.8f * NUBIUM_CELERITAS
        * cursus->ventus * (f32)ms / 1000.0f;
    cursus->nubium_locus[I] -= 0.6f * NUBIUM_CELERITAS
        * cursus->ventus * (f32)ms / 1000.0f;
    cursus->nubium_phasis += NUBIUM_MUTATIO * (f32)ms / 1000.0f;
}

/* semel per quadrum, ante passum: valores tabulae communis mutati in
 * mores modulorum. Aura coacta metam statim tenet; quae iussu portus
 * lente fluit, ad metam novam pergit */
interior vacuum
_constitutionem_curare (
    Cursus* cursus)
{
    (vacuum)ambulator_constitutionem_applicare(&cursus->constitutio);
    si (cursus->constitutio.oves_mutatae && cursus->oves)
    {
        GrexMores mores = _mores_ovium(cursus);

        grex_mores_ponere(cursus->oves, &mores);
        cursus->oves_mora = ZEPHYRUM;
    }
    si (cursus->constitutio.aura_mutata && cursus->aura_coacta)
    {
        si (cursus->aura_fluit)
        {
            aura_metam_ponere(&cursus->aura, cursus->aura.genus);
        }
        alioquin
        {
            aura_initiare_morum(&cursus->aura,
                &cursus->constitutio.aura, cursus->aura.genus);
        }
    }
}

/* color ad griseum claritatis suae, parte data */
interior vacuum
_colorem_hebetare (
    f32* color,
    f32  pars)
{
    f32 g = 0.30f * color[ZEPHYRUM] + 0.59f * color[I]
        + 0.11f * color[II];
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        color[k] += (g - color[k]) * pars;
    }
}

/* aura in lucem quadri: sol et lux caeli obscurantur, caelum pictum
 * et nebula griseantur et aequantur, nebula densatur, discus et
 * stellae teguntur */
interior vacuum
_auram_in_lucem (
     constans Cursus* cursus,
    StatuaPictrixLux* lux)
{
    AuraEffectus e;
             i32 k;

    si (!cursus->aura_valet)
    {
        redde;
    }
    e = aura_effectus(&cursus->aura);
    _colorem_hebetare(lux->zenith, 0.85f * e.griseum);
    _colorem_hebetare(lux->horizon, 0.85f * e.griseum);
    _colorem_hebetare(lux->nebula, 0.85f * e.griseum);
    per (k = ZEPHYRUM; k < III; k++)
    {
        lux->sol[k]     *= e.sol;
        lux->caelum[k]  *= e.caelum;
        lux->humus[k]   *= e.caelum;
        /* caelum tectum aequale est: zenith ad horizontem */
        lux->zenith[k]  += (lux->horizon[k] - lux->zenith[k])
            * 0.7f * e.griseum;
        lux->zenith[k]   *= e.pictum;
        lux->horizon[k]  *= e.pictum;
        lux->nebula[k]   *= e.pictum;
        lux->discus[k]   *= e.discus;
    }
    lux->nebulae_densitas  *= e.nebula;
    lux->stellae           *= e.discus;
    lux->via_lactea        *= e.discus;
    lux->umor              = e.umor;
    lux->nubium_umbrae     = NUBIUM_UMBRAE;
    lux->nubes              = cursus->nubes_coactae >= 0.0f
        ? cursus->nubes_coactae : cursus->aura.status.nubes;
    lux->nubium_locus[ZEPHYRUM]  = cursus->nubium_locus[ZEPHYRUM];
    lux->nubium_locus[I]         = cursus->nubium_locus[I];
    lux->nubium_phasis           = cursus->nubium_phasis;
    lux->nubium_obscuritas       = cursus->aura.status.praecipitatio;
}

/* genus pulveris sub persona: nix si scaena nivalis, aqua si pedes
 * sub aqua, aliter color soli proximus */
interior s32
_pulveris_genus (
    constans Cursus* cursus,
                f32  x,
                f32  y,
                f32  z)
{
    f32 rgb[III];
    f32 optima  = 1e18f;
    s32 genus   = ZEPHYRUM;
    s32 k;

    si (   cursus->tesserae && !cursus->scaena
        && y < cursus->aquae_altitudo - 0.05f)
    {
        redde PULVIS_AQUA;
    }
    si (_nix_adest(cursus))
    {
        redde PULVIS_NIX;
    }
    si (   !cursus->tesserae || cursus->scaena
        || !cursus->pulveris_regio_valet)
    {
        redde ZEPHYRUM;
    }
    terrenum_color_soli(&cursus->pulveris_regio, x, z, rgb);
    per (k = ZEPHYRUM; k < PULVIS_NIX; k++)
    {
        f32 d_r  = rgb[ZEPHYRUM] - PULVERIS_COLORES[k][ZEPHYRUM];
        f32 d_g  = rgb[I] - PULVERIS_COLORES[k][I];
        f32 d_b  = rgb[II] - PULVERIS_COLORES[k][II];
        f32 d    = d_r * d_r + d_g * d_g + d_b * d_b;

        si (d < optima)
        {
            optima  = d;
            genus   = k;
        }
    }
    redde genus;
}

/* receptum pulveris: @vis I gressus ambulantis; maior plus et
 * latius */
interior ParticulaeRecepta
_pulveris_receptum (
    s32 genus,
    f32 vis)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus              = genus;
    r.dispersio          = 0.9f;
    r.radius             = 0.18f;
    r.mensurae_varietas  = 0.35f;
    r.gyrus              = 120.0f;
    r.summum             = 0.3f;
    r.mensura_fine       = 0.0f;
    si (genus == PULVIS_AQUA)
    {
        /* guttae: sursum iactae cadunt */
        r.vita_minima       = 0.35f;
        r.vita_maxima       = 0.6f;
        r.celeritas_minima  = 1.6f * vis;
        r.celeritas_maxima  = 3.2f * vis;
        r.dispersio         = 0.6f;
        r.gravitas          = 11.0f;
        r.resistentia       = 0.4f;
        r.mensura_initio    = 0.07f;
        r.mensura_summa     = 0.11f;
    }
    alioquin si (genus == PULVIS_NIX)
    {
        /* nix: iacta recidit */
        r.vita_minima       = 0.4f;
        r.vita_maxima       = 0.75f;
        r.celeritas_minima  = 0.9f * vis;
        r.celeritas_maxima  = 2.0f * vis;
        r.gravitas          = 5.0f;
        r.resistentia       = 1.2f;
        r.venti_pondus      = 0.6f;
        r.mensura_initio    = 0.08f;
        r.mensura_summa     = 0.15f + 0.04f * vis;
    }
    alioquin
    {
        /* pulvis: lente surgit et vento fertur */
        r.vita_minima       = 0.5f;
        r.vita_maxima       = 1.0f;
        r.celeritas_minima  = 0.3f * vis;
        r.celeritas_maxima  = 0.9f * vis;
        r.gravitas          = -0.25f;
        r.resistentia       = 2.6f;
        r.venti_pondus      = 1.2f;
        r.mensura_initio    = 0.08f;
        r.mensura_summa     = 0.24f + 0.10f * vis;
    }
    redde r;
}

/* quoque quadro: pulvis ex motu personae gradu ultimo, deinde tempus
 * promotum. VERUM si particulae vivunt (quadrum denuo pingendum) */
interior b32
_pulverem_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
           constans MundusCorpus* q = &m->corpus;
                             f32  ventus[II];
                             f32  d_x;
                             f32  d_z;
                             f32  via;
                             b32  in_solo;

    si (!cursus->pulvis)
    {
        redde FALSUM;
    }
    si (!m->positum || mundus_latus_intus(m))
    {
        cursus->pulveris_valet = FALSUM;
        particulae_gradi(cursus->pulvis, (f32)ms / 1000.0f, NIHIL,
            NIHIL, NIHIL);
        redde particulae_numerus(cursus->pulvis) > ZEPHYRUM;
    }
    d_x = q->x - cursus->pulveris_x;
    d_z = q->z - cursus->pulveris_z;
    via = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    in_solo = !q->in_aere && !q->fertur
        && (   q->status == MUNDUS_STATUS_QUIES
            || q->status == MUNDUS_STATUS_AMBULAT
            || q->status == MUNDUS_STATUS_CURRIT
            || q->status == MUNDUS_STATUS_DESCENDIT
            || q->status == MUNDUS_STATUS_ICIT);
    /* saltus loci (tormentum, persona mutata): nihil emittitur */
    si (cursus->pulveris_valet && via < 4.0f)
    {
        s32 genus = _pulveris_genus(cursus, q->x, q->y, q->z);
        f32 pes   = genus == PULVIS_AQUA ? cursus->aquae_altitudo
            : q->y + 0.06f;
        f32 impetus[III];

        impetus[ZEPHYRUM]  = 0.0f;
        impetus[I]         = 0.0f;
        impetus[II]        = 0.0f;
        si (ms > ZEPHYRUM)
        {
            /* pars motus retro: pulvis post pedes manet */
            impetus[ZEPHYRUM]  = -0.12f * d_x * 1000.0f / (f32)ms;
            impetus[II]        = -0.12f * d_z * 1000.0f / (f32)ms;
        }
        si (in_solo && cursus->pulveris_in_aere)
        {
            /* descensus: anulus, eo maior quo altior casus */
            f32 vis = 1.2f + 0.08f * -cursus->pulveris_casus;
            ParticulaeRecepta r;

            si (vis > 2.4f)
            {
                vis = 2.4f;
            }
            r                   = _pulveris_receptum(genus, vis);
            r.radius            = 0.45f;
            r.dispersio         = 2.2f;
            r.mensura_summa     *= 0.65f;
            r.celeritas_minima  *= 1.6f;
            r.celeritas_maxima  *= 1.6f;
            (vacuum)particulae_emittere(cursus->pulvis, &r, q->x, pes,
                q->z, (i32)(VI + (s32)(vis * 5.0f)), NIHIL);
            cursus->pulveris_via = 0.0f;
        }
        alioquin si (   q->status               == MUNDUS_STATUS_ICIT
                     && cursus->pulveris_status != MUNDUS_STATUS_ICIT
                     && !q->in_aere)
        {
            ParticulaeRecepta r = _pulveris_receptum(genus, 1.8f);

            (vacuum)particulae_emittere(cursus->pulvis, &r, q->x, pes,
                q->z, X, impetus);
        }
        alioquin si (   in_solo
                     && (   q->status == MUNDUS_STATUS_AMBULAT
                         || q->status == MUNDUS_STATUS_CURRIT))
        {
            b32 currit = q->status == MUNDUS_STATUS_CURRIT;
            f32 passus = currit ? 1.25f : 0.95f;

            cursus->pulveris_via += via;
            dum (cursus->pulveris_via >= passus)
            {
                ParticulaeRecepta r = _pulveris_receptum(genus,
                    currit ? 1.5f : 1.0f);

                (vacuum)particulae_emittere(cursus->pulvis, &r, q->x,
                    pes, q->z, currit ? IV : II, impetus);
                cursus->pulveris_via -= passus;
            }
        }
        alioquin si (   genus                     == PULVIS_AQUA
                     && (   q->status == MUNDUS_STATUS_NATAT
                         || q->status == MUNDUS_STATUS_CADIT)
                     && !cursus->pulveris_in_aere == !q->in_aere)
        {
            /* natans: guttae rarae */
            cursus->pulveris_via += via;
            dum (cursus->pulveris_via >= 1.6f)
            {
                ParticulaeRecepta r = _pulveris_receptum(genus, 0.7f);

                (vacuum)particulae_emittere(cursus->pulvis, &r, q->x,
                    pes, q->z, II, impetus);
                cursus->pulveris_via -= 1.6f;
            }
        }
    }
    cursus->pulveris_x        = q->x;
    cursus->pulveris_z        = q->z;
    cursus->pulveris_in_aere  = q->in_aere;
    cursus->pulveris_status   = q->status;
    si (q->in_aere)
    {
        cursus->pulveris_casus = q->celeritas_y;
    }
    cursus->pulveris_valet = VERUM;
    /* ventus scaenae flexio herbae est (0.15 aura): hic celeritas */
    ventus[ZEPHYRUM]  = 0.8f * cursus->ventus * VENTUS_PULVERIS;
    ventus[I]         = 0.6f * cursus->ventus * VENTUS_PULVERIS;
    particulae_gradi(cursus->pulvis, (f32)ms / 1000.0f, ventus, NIHIL,
        NIHIL);
    redde particulae_numerus(cursus->pulvis) > ZEPHYRUM;
}

/* particulae vivae ut locatae. Redde: numerus scriptarum */
interior i32
_pulverem_locare (
          Cursus* cursus,
    StatuaLocata* locatae,
             i32  capacitas)
{
    i32 numerus  = particulae_numerus(cursus->pulvis);
    i32 n        = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
                ParticulaVisa v;
        StereometriaQuaternio rotatio;
                          f32 dimidium;

        si (   !particulae_legere(cursus->pulvis, k, &v)
            || v.genus < ZEPHYRUM || v.genus >= PULVERIS_GENERA
            || !cursus->pulveris_statuae[v.genus]
            || v.mensura <= 0.004f)
        {
            perge;
        }
        dimidium             = v.angulus * STEREOMETRIA_PI / 360.0f;
        rotatio.x            = 0.0f;
        rotatio.y            = (f32)sin((f64)dimidium);
        rotatio.z            = 0.0f;
        rotatio.w            = (f32)cos((f64)dimidium);
        locatae[n].statua    = cursus->pulveris_statuae[v.genus];
        locatae[n].matrices  = cursus->pulveris_matrices[v.genus];
        locatae[n].sphaerae  = NIHIL;
        locatae[n].locatio   = stereometria_ex_trs(
            stereometria_vector(v.x, v.y, v.z), rotatio,
            stereometria_vector(v.mensura, v.mensura, v.mensura));
        n++;
    }
    cursus->pulveris_picti = n;
    si (n > cursus->pulveris_maximi)
    {
        cursus->pulveris_maximi = n;
    }
    redde n;
}


/* ====================================================
 * RES CADENTES (particulae.h): nix hieme, folia autumno. In arca
 * circa personam vivunt quae eam sequitur (quae per latus exit per
 * oppositum redit). Quaeque statua parva locata est, ut pulvis;
 * umbram non iaciunt
 * ==================================================== */

/* colores (sRGB): nix; folia betulae, betulae luteae, aceris (bis);
 * gutta pluviae */
/* color guttae (linearis, per lucem caeli multiplicatur) */
hic_manens constans f32 PLUVIAE_COLOR[III] = { 0.62f, 0.70f, 0.82f };

hic_manens constans f32 CADENTIUM_COLORES[CADENTIA_GENERA][III] = {
    { 250.0f, 252.0f, 255.0f },
    { 228.0f, 192.0f, 62.0f },
    { 214.0f, 160.0f, 48.0f },
    { 224.0f, 122.0f, 44.0f },
    { 198.0f, 66.0f, 40.0f },
    { 196.0f, 208.0f, 226.0f }
};

interior vacuum
_cadentia_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    i32 k;

    si (optiones->cadentia <= ZEPHYRUM || !cursus->sp)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < CADENTIA_GENERA; k++)
    {
        StatuaStructor* structor = statua_structor_creare(
            cursus->piscina);
                   s32  materia;
                Statua* statua;
                   i32  j;

        si (!structor)
        {
            redde;
        }
        materia = statua_structor_materia(structor,
            CADENTIUM_COLORES[k][ZEPHYRUM], CADENTIUM_COLORES[k][I],
            CADENTIUM_COLORES[k][II], k != CADENS_NIX);
        (vacuum)statua_structor_materia_nivalis(structor, materia,
            FALSUM);
        si (k == CADENS_NIX || k == CADENS_PLUVIA)
        {
            /* floccus: gleba diametri I. Gutta eadem gleba est,
             * in locatione in lineam tenuem extensa */
            statua_structor_gleba(structor, materia,
                stereometria_vector(0.0f, 0.0f, 0.0f),
                stereometria_vector(0.5f, 0.5f, 0.5f), 0.2f, XXIX);
        }
        alioquin
        {
            /* folium longitudinis I: duo triangula circa nervum
             * medium paulum plicata */
            StereometriaVector pes     = stereometria_vector(0.0f,
                0.0f, -0.5f);
            StereometriaVector apex    = stereometria_vector(0.0f,
                0.0f, 0.5f);
            StereometriaVector laevum  = stereometria_vector(-0.3f,
                0.09f, 0.06f);
            StereometriaVector dextrum = stereometria_vector(0.3f,
                0.09f, 0.06f);
            StereometriaVector infra   = stereometria_vector(0.0f,
                -4.0f, 0.0f);

            statua_structor_triangulum(structor, materia, pes, apex,
                laevum, infra, NIHIL);
            statua_structor_triangulum(structor, materia, pes,
                dextrum, apex, infra, NIHIL);
        }
        statua = statua_structor_finire(structor);
        si (!statua)
        {
            redde;
        }
        per (j = ZEPHYRUM; j < statua->materiarum; j++)
        {
            statua->materiae[j].sine_umbra = VERUM;
            /* floccus lucem non accipit (gleba illuminata lapillus
             * griseus videtur): albus est, et claritas eius quoque
             * quadro lucem diei sequitur (_cadentia_locare) */
            statua->materiae[j].emissiva = k == CADENS_NIX
                || k == CADENS_PLUVIA;
        }
        si (k == CADENS_NIX)
        {
            cursus->nivis_statua = statua;
        }
        si (k == CADENS_PLUVIA)
        {
            cursus->pluviae_statua = statua;
        }
        cursus->cadentium_matrices[k] = (StereometriaMatrix*)
            piscina_conari_allocare(cursus->piscina,
                ((memoriae_index)statua->nodorum + I)
                    * magnitudo(StereometriaMatrix));
        si (!cursus->cadentium_matrices[k])
        {
            redde;
        }
        statua_positura(statua, -I, 0.0f,
            cursus->cadentium_matrices[k]);
        cursus->cadentium_statuae[k] = statua;
    }
    sors_seminare(&cursus->cadentium_sors, (i64)MMXXVI, ZEPHYRUM);
    cursus->cadentia = particulae_creare(cursus->piscina,
        CADENTIA_MAXIMA, (i64)MMXXVII);
}

/* solum sub folio cadente: tabula gressus, aut aqua; ubi neutrum
 * notum est folium per vitam suam cadit */
interior f32
_cadentium_solum (
    vacuum* datum,
       f32  x,
       f32  z)
{
    constans Cursus* cursus = (constans Cursus*)datum;
                f32  y;

    si (!cursus->tesserae || cursus->scaena)
    {
        redde -1e9f;
    }
    si (mundus_solum_altitudo(
            terrenum_tesserae_solum(cursus->tesserae), x, z, &y))
    {
        y += 0.1f;
        redde y > cursus->aquae_altitudo ? y : cursus->aquae_altitudo;
    }
    redde cursus->aquae_altitudo;
}

interior ParticulaeRecepta
_nivis_receptum (
    vacuum)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus             = CADENS_NIX;
    r.vita_minima       = 11.0f;
    r.vita_maxima       = 14.0f;
    r.directio[I]       = -1.0f;
    r.dispersio         = 0.3f;
    r.celeritas_minima  = 1.2f;
    r.celeritas_maxima  = 1.8f;
    r.radius            = CADENTIUM_ARCA;
    r.quadrata          = VERUM;
    r.spatium_altum     = 2.0f;
    /* celeritas ultima = gravitas / resistentia = 1.5 */
    r.gravitas           = 2.4f;
    r.resistentia        = 1.6f;
    r.venti_pondus       = 1.5f;
    r.mensura_initio     = 0.0f;
    r.mensura_summa      = 0.085f;
    r.mensura_fine       = 0.05f;
    r.summum             = 0.04f;
    r.mensurae_varietas  = 0.4f;
    r.fluctus            = 0.5f;
    r.fluctus_tempus     = 2.6f;
    r.arca               = CADENTIUM_ARCA;
    redde r;
}

/* gutta: recta et celeriter cadit, vento inclinata (directio a
 * vocante), sine fluctu; per solum transit et sub eo latet */
interior ParticulaeRecepta
_pluviae_receptum (
    constans f32* ventus)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus               = CADENS_PLUVIA;
    r.vita_minima         = PLUVIAE_VITA;
    r.vita_maxima         = PLUVIAE_VITA;
    r.directio[ZEPHYRUM]  = ventus[ZEPHYRUM] / PLUVIAE_CELERITAS;
    r.directio[I]         = -1.0f;
    r.directio[II]        = ventus[I] / PLUVIAE_CELERITAS;
    r.dispersio           = 0.0f;
    r.celeritas_minima    = PLUVIAE_CELERITAS * 0.9f;
    r.celeritas_maxima    = PLUVIAE_CELERITAS * 1.1f;
    r.radius              = PLUVIAE_ARCA;
    r.quadrata            = VERUM;
    r.spatium_altum       = 3.0f;
    r.gravitas            = 0.0f;
    r.resistentia         = 0.0f;
    r.venti_pondus        = 0.0f;
    r.mensura_initio      = 1.0f;
    r.mensura_summa       = 1.0f;
    r.mensura_fine        = 1.0f;
    r.mensurae_varietas   = 0.35f;
    r.arca                = PLUVIAE_ARCA;
    redde r;
}

interior ParticulaeRecepta
_folii_receptum (
    s32 genus,
    f32 radius)
{
    ParticulaeRecepta r = particulae_recepta_ordinaria();

    r.genus             = genus;
    r.vita_minima       = 12.0f;
    r.vita_maxima       = 17.0f;
    r.directio[I]       = -1.0f;
    r.dispersio         = 0.8f;
    r.celeritas_minima  = 0.2f;
    r.celeritas_maxima  = 0.8f;
    r.radius            = radius;
    /* celeritas ultima 1.1 */
    r.gravitas           = 2.2f;
    r.resistentia        = 2.0f;
    r.venti_pondus       = 1.2f;
    r.mensura_initio     = 0.5f;
    r.mensura_summa      = 0.5f;
    r.mensura_fine       = 0.0f;
    r.summum             = 0.85f;
    r.mensurae_varietas  = 0.3f;
    r.gyrus              = 260.0f;
    r.fluctus            = 1.3f;
    r.fluctus_tempus     = 1.7f;
    r.humus              = PARTICULAE_HUMUS_SISTIT;
    r.arca               = CADENTIUM_ARCA + 4.0f;
    redde r;
}

/* quoque quadro: nix et folia circa personam. VERUM si particulae
 * vivunt (quadrum denuo pingendum) */
interior b32
_cadentia_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m   = &cursus->ambulator.latus;
           constans MundusCorpus* q   = &m->corpus;
                             f32  dt  = (f32)ms / 1000.0f;
                             f32  ventus[II];
                             b32  nix;
                             i32  nivis;

    si (!cursus->cadentia)
    {
        redde FALSUM;
    }
    ventus[ZEPHYRUM]  = 0.8f * cursus->ventus * VENTUS_PULVERIS;
    ventus[I]         = 0.6f * cursus->ventus * VENTUS_PULVERIS;
    si (!m->positum || mundus_latus_intus(m))
    {
        cursus->nix_cadit = FALSUM;
        particulae_gradi(cursus->cadentia, dt, ventus, NIHIL, NIHIL);
        redde particulae_numerus(cursus->cadentia) > ZEPHYRUM;
    }
    particulae_centrum_ponere(cursus->cadentia, q->x, q->z);
    /* numerus floccorum vim nivis sequitur: nix incipiens rara */
    nivis  = (i32)((f32)NIVIS_NUMERUS * _nix_cadens(cursus));
    nix    = nivis > XX;
    si (nix)
    {
        ParticulaeRecepta r = _nivis_receptum();

        si (!cursus->nix_cadit)
        {
            /* initium: arca tota statim plena, vitis variis ne
             * omnes simul pereant */
            r.vita_minima    = 1.0f;
            r.spatium_altum  = 18.0f;
            (vacuum)particulae_emittere(cursus->cadentia, &r, q->x,
                q->y - 4.0f, q->z, nivis, NIHIL);
        }
        alioquin
        {
            i32 vivae = particulae_numerus_generis(cursus->cadentia,
                CADENS_NIX);

            si (vivae < nivis)
            {
                i32 numerus = nivis - vivae;

                (vacuum)particulae_emittere(cursus->cadentia, &r,
                    q->x, q->y + 12.0f, q->z,
                    numerus > XL ? XL : numerus, NIHIL);
            }
        }
    }
    cursus->nix_cadit = nix;
    {
        /* pluvia: numerus guttarum vim pluviae sequitur; ventus
         * guttas inclinat */
        f32 trahit[II];
        i32 guttae = cursus->aura_valet
            ? (i32)((f32)PLUVIAE_NUMERUS
                * aura_effectus(&cursus->aura).pluvia)
            : ZEPHYRUM;
        b32 pluit  = guttae > XX;

        trahit[ZEPHYRUM]  = 0.8f * cursus->ventus * VENTUS_PLUVIAE;
        trahit[I]         = 0.6f * cursus->ventus * VENTUS_PLUVIAE;
        si (pluit)
        {
            ParticulaeRecepta r = _pluviae_receptum(trahit);

            si (!cursus->pluvia_cadit)
            {
                /* initium: columna tota statim plena */
                r.vita_minima    = 0.1f;
                r.spatium_altum  = PLUVIAE_CELERITAS * PLUVIAE_VITA;
                (vacuum)particulae_emittere(cursus->cadentia, &r,
                    q->x, q->y - 12.0f, q->z, guttae, NIHIL);
            }
            alioquin
            {
                i32 vivae = particulae_numerus_generis(
                    cursus->cadentia, CADENS_PLUVIA);

                si (vivae < guttae)
                {
                    i32 numerus = guttae - vivae;

                    (vacuum)particulae_emittere(cursus->cadentia,
                        &r, q->x, q->y + 13.0f, q->z,
                        numerus > CC ? CC : numerus, NIHIL);
                }
            }
        }
        cursus->pluvia_cadit = pluit;
    }
    si (   !nix && cursus->tesserae && !cursus->scaena
        && cursus->pulveris_regio_valet && cursus->tempus_anni == II)
    {
        /* folia: cellae fortuitae circa personam temptantur; quae
         * arborem latifoliam habet folium unum ex corona demittit.
         * Ventus plura excutit */
        s32 cx   = (s32)floor((f64)(q->x / TERRENUM_CELLA));
        s32 c_z  = (s32)floor((f64)(q->z / TERRENUM_CELLA));

        cursus->foliorum_debitum += dt * 420.0f
            * (1.0f + 6.0f * cursus->ventus);
        si (cursus->foliorum_debitum > 20.0f)
        {
            cursus->foliorum_debitum = 20.0f;
        }
        dum (cursus->foliorum_debitum >= 1.0f)
        {
            TerrenumRes res;
                    s32 a = sors_inter(&cursus->cadentium_sors, -IX,
                        IX);
                    s32 b = sors_inter(&cursus->cadentium_sors, -IX,
                        IX);

            cursus->foliorum_debitum -= 1.0f;
            si (   terrenum_res_cellae(&cursus->pulveris_regio,
                       cx + a, c_z + b, &res)
                && res.genus == TERRENUM_RES_ARBOR
                && TERRENUM_ARBOR_EST_LATA(res.arbor))
            {
                ParticulaeRecepta r;
                              s32 genus  = CADENS_FOLIUM;
                              f32 basis  = terrenum_altitudo(
                                  &cursus->pulveris_regio, res.x,
                                  res.z);
                              f32 altum  = (3.0f + 6.0f * sors_f32(
                                  &cursus->cadentium_sors)) * res.scala;

                si (res.arbor == TERRENUM_ARBOR_LUTEA)
                {
                    genus = CADENS_FOLIUM + I;
                }
                alioquin si (res.arbor == TERRENUM_ARBOR_ACER)
                {
                    genus = CADENS_FOLIUM + II + (sors_casu(
                        &cursus->cadentium_sors, I, II) ? I : ZEPHYRUM);
                }
                r = _folii_receptum(genus, 1.8f * res.scala);
                (vacuum)particulae_emittere(cursus->cadentia, &r,
                    res.x, basis + altum, res.z, I, NIHIL);
            }
        }
    }
    particulae_gradi(cursus->cadentia, dt, ventus, _cadentium_solum,
        cursus);
    redde particulae_numerus(cursus->cadentia) > ZEPHYRUM;
}

/* res cadentes vivae ut locatae. Redde: numerus scriptarum */
interior i32
_cadentia_locare (
          Cursus* cursus,
    StatuaLocata* locatae,
             i32  capacitas)
{
    StereometriaQuaternio guttae_rotatio;
                      i32 numerus;
                      i32 n = ZEPHYRUM;
                      i32 k;

    si (!cursus->cadentia)
    {
        redde ZEPHYRUM;
    }
    si (cursus->nivis_statua && cursus->nivis_statua->materiarum)
    {
        /* claritas flocci: lux caeli et solis nunc (nocte obscurus,
         * ne luceat) */
        StatuaPictrixLux lux = cursus->horologium
            ? diurnum_status(cursus->hora).lux
            : statua_pictrix_lux_ordinaria();
                     f32 claritas;

        /* color lucis quoque: nocte caeruleus ut nix iacens */
        per (k = ZEPHYRUM; k < III; k++)
        {
            claritas = lux.caelum[k] + 0.35f * lux.sol[k];
            si (lux.emissio > 0.0f)
            {
                claritas /= lux.emissio;
            }
            claritas = claritas > 1.0f ? 1.0f : claritas;
            claritas = claritas < 0.04f ? 0.04f : claritas;
            cursus->nivis_statua->materiae[ZEPHYRUM].color[k]
                = claritas;
        }
    }
    si (cursus->pluviae_statua && cursus->pluviae_statua->materiarum)
    {
        /* gutta: lux caeli sub nubibus (aura), caerulea et obscurior
         * quam nix ne lineae albae sint */
        StatuaPictrixLux lux = cursus->horologium
            ? diurnum_status(cursus->hora).lux
            : statua_pictrix_lux_ordinaria();
                     f32 claritas;

        _auram_in_lucem(cursus, &lux);
        per (k = ZEPHYRUM; k < III; k++)
        {
            claritas = lux.caelum[k] + 0.35f * lux.sol[k];
            si (lux.emissio > 0.0f)
            {
                claritas /= lux.emissio;
            }
            claritas = claritas > 1.0f ? 1.0f : claritas;
            claritas = claritas < 0.04f ? 0.04f : claritas;
            cursus->pluviae_statua->materiae[ZEPHYRUM].color[k]
                = claritas * PLUVIAE_COLOR[k];
        }
    }
    {
        /* guttae omnes eadem inclinatio: axis y in directionem
         * casus (deorsum et cum vento) */
        f32 latus_x = 0.8f * cursus->ventus * VENTUS_PLUVIAE
            / PLUVIAE_CELERITAS;
        f32 latus_z = 0.6f * cursus->ventus * VENTUS_PLUVIAE
            / PLUVIAE_CELERITAS;
        f32 longitudo = (f32)sqrt((f64)(latus_x * latus_x + 1.0f
            + latus_z * latus_z));
        f32 norma;

        /* casus (latus_x, -1, latus_z); linea symmetrica, ergo axis sursum
         * (-latus_x, 1, -latus_z) idem valet */
        latus_x           = -latus_x / longitudo;
        latus_z           = -latus_z / longitudo;
        guttae_rotatio.x  = latus_z;
        guttae_rotatio.y  = 0.0f;
        guttae_rotatio.z  = -latus_x;
        guttae_rotatio.w  = 1.0f + 1.0f / longitudo;
        norma = (f32)sqrt((f64)(guttae_rotatio.x * guttae_rotatio.x
            + guttae_rotatio.z * guttae_rotatio.z
            + guttae_rotatio.w * guttae_rotatio.w));
        guttae_rotatio.x /= norma;
        guttae_rotatio.z /= norma;
        guttae_rotatio.w /= norma;
    }
    numerus = particulae_numerus(cursus->cadentia);
    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
                ParticulaVisa v;
        StereometriaQuaternio rotatio;
                          f32 dimidium;

        si (   !particulae_legere(cursus->cadentia, k, &v)
            || v.genus < ZEPHYRUM || v.genus >= CADENTIA_GENERA
            || !cursus->cadentium_statuae[v.genus]
            || v.mensura <= 0.004f)
        {
            perge;
        }
        si (v.genus == CADENS_PLUVIA)
        {
            locatae[n].statua    = cursus->cadentium_statuae[v.genus];
            locatae[n].matrices  = cursus->cadentium_matrices[v.genus];
            locatae[n].sphaerae  = NIHIL;
            locatae[n].locatio   = stereometria_ex_trs(
                stereometria_vector(v.x, v.y, v.z), guttae_rotatio,
                stereometria_vector(PLUVIAE_LATITUDO,
                    PLUVIAE_LONGITUDO * v.mensura,
                    PLUVIAE_LATITUDO));
            n++;
            perge;
        }
        dimidium = v.angulus * STEREOMETRIA_PI / 360.0f;
        si (v.genus == CADENS_NIX || v.iacet)
        {
            /* floccus, aut folium iacens planum: circa y solum */
            rotatio.x = 0.0f;
            rotatio.y = (f32)sin((f64)dimidium);
            rotatio.z = 0.0f;
            rotatio.w = (f32)cos((f64)dimidium);
        }
        alioquin
        {
            /* folium cadens volvitur circa axem suum inclinatum */
            f32 axis  = (f32)(v.signum & MXXIII) * (6.2831853f
                / 1024.0f);
            f32 sinus = (f32)sin((f64)(dimidium * 2.0f));

            rotatio.x = 0.8f * (f32)cos((f64)axis) * sinus;
            rotatio.y = 0.6f * sinus;
            rotatio.z = 0.8f * (f32)sin((f64)axis) * sinus;
            rotatio.w = (f32)cos((f64)(dimidium * 2.0f));
        }
        locatae[n].statua    = cursus->cadentium_statuae[v.genus];
        locatae[n].matrices  = cursus->cadentium_matrices[v.genus];
        locatae[n].sphaerae  = NIHIL;
        locatae[n].locatio   = stereometria_ex_trs(
            stereometria_vector(v.x, v.y, v.z), rotatio,
            stereometria_vector(v.mensura, v.mensura, v.mensura));
        n++;
    }
    cursus->cadentium_picta = n;
    si (n > cursus->cadentium_maxima)
    {
        cursus->cadentium_maxima = n;
    }
    redde n;
}

/* quoque quadro: greges circa personam, tempus promotum. VERUM si
 * animalia adsunt (quadrum denuo pingendum) */
interior b32
_oves_curare (
    Cursus* cursus,
       s64  ms)
{
    constans MundusLatusMontatio* m        = &cursus->ambulator.latus;
                             i32  numerus  = ZEPHYRUM;

    si (!cursus->oves || !cursus->tesserae || cursus->scaena)
    {
        redde FALSUM;
    }
    cursus->oves_mora -= ms;
    si (cursus->oves_mora <= ZEPHYRUM)
    {
        (vacuum)grex_curare(cursus->oves, m->corpus.x, m->corpus.z,
            OVIUM_RADIUS, _locus_ovibus_aptus, cursus);
        cursus->oves_mora = M;
    }
    grex_gradus(cursus->oves,
        terrenum_tesserae_solum(cursus->tesserae),
        (f32)ms / 1000.0f, VERUM, m->corpus.x, m->corpus.z,
        cursus->horologium ? cursus->hora : -1.0f);
    (vacuum)grex_animalia(cursus->oves, &numerus);
    redde numerus > ZEPHYRUM;
}

/* oves visae ut locatae. Redde: numerus scriptarum */
interior i32
_oves_locare (
          Cursus* cursus,
    StatuaLocata* locatae,
             i32  capacitas)
{
    constans GrexAnimal* a;
                    i32  numerus  = ZEPHYRUM;
                    i32  n        = ZEPHYRUM;
                    i32  k;
                    f32  scala;

    si (!cursus->oves)
    {
        redde ZEPHYRUM;
    }
    a      = grex_animalia(cursus->oves, &numerus);
    scala  = cursus->ovis_forma.scala * OVIS_SCALA;
    per (k = ZEPHYRUM; k < numerus && n < capacitas; k++)
    {
        StereometriaMatrix* matrices;
     StereometriaQuaternio  rotatio;
                       f32  dimidium;

        si (a[k].status == GREX_LATET)
        {
            perge;
        }
        matrices = cursus->ovis_matrices + (memoriae_index)n
            * ((memoriae_index)cursus->ovis->nodorum + I);
        /* quaeque ovis in cyclo suo alibi est */
        statua_positura(cursus->ovis,
            cursus->ovis_cycli[a[k].status],
            a[k].tempus + (f32)(a[k].index * VII + a[k].grex * III)
                * 0.37f, matrices);
        dimidium             = a[k].gyrus * STEREOMETRIA_PI / 360.0f;
        rotatio.x            = 0.0f;
        rotatio.y            = (f32)sin((f64)dimidium);
        rotatio.z            = 0.0f;
        rotatio.w            = (f32)cos((f64)dimidium);
        locatae[n].statua    = cursus->ovis;
        locatae[n].matrices  = matrices;
        locatae[n].sphaerae  = NIHIL;
        locatae[n].locatio   = stereometria_multiplicare(
            stereometria_ex_trs(
                stereometria_vector(a[k].x, a[k].y, a[k].z), rotatio,
                stereometria_vector(scala, scala, scala)),
            stereometria_translatio(stereometria_vector(
                -cursus->ovis_forma.medium_x, -cursus->ovis_forma.imum,
                -cursus->ovis_forma.medium_z)));
        n++;
    }
    cursus->oves_pictae = n;
    si (n > cursus->oves_maximae)
    {
        cursus->oves_maximae = n;
    }
    redde n;
}

/* linea imaginis (ordo y, aut columna x si columna) fere tota alba:
 * margo chartae, non pictura */
interior b32
_limen_linea_alba (
    constans Imago* imago,
               i32  index,
               b32  columna)
{
    i32 n      = columna ? imago->altitudo : imago->latitudo;
    i32 albae  = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans i8* p = imago->pixela + ((memoriae_index)(columna
            ? k : index) * imago->latitudo + (columna ? index : k))
            * IV;

        si (p[ZEPHYRUM] >= 240 && p[I] >= 240 && p[II] >= 240)
        {
            albae++;
        }
    }
    redde albae * XX >= n * XIX;
}

/* LIMEN: pictura dum mundus paratur (pro fenestra nigra). Plagula
 * (-limen) in medio secatur ut formam tabulae habeat, ad tabulam
 * scalatur, deinde Atkinson in XVI colores domus tremulatur et
 * statim monstratur. Pixela propria tenet: tabulam ludi non tangit.
 * Sine plagula aut lectione fracta nihil fit */
interior vacuum
_limen_parare (
               Cursus* cursus,
             Fenestra* fenestra,
    constans Optiones* optiones)
{
    constans TabulaPixelorum* t = cursus->tabula;
                     Piscina* p;
                ImagoFructus  lecta;
                       Imago  aptata;
            DitheringFructus  tremula;
                         b32  activi[XVI];
                         i32* pixela;
                       Imago  monstrata;
                         i32  latitudo;
                         i32  altitudo;
                         i32  partis_latitudo;
                         i32  partis_altitudo;
                         i32  margo_x;
                         i32  margo_y;
                         i32  sinistra;
                         i32  dextra;
                         i32  supra;
                         i32  infra;
                       Imago  secta;
                         i32  x;
                         i32  y;
                         i32  k;

    si (   !t || !fenestra || !optiones->via_liminis
        || t->latitudo < I || t->altitudo < I
        || !filum_existit(optiones->via_liminis))
    {
        redde;
    }
    p = piscina_generare_dynamicum("limen", 16U * 1024U * 1024U);
    si (!p)
    {
        redde;
    }
    lecta = imago_caricare_ex_file(optiones->via_liminis, p);
    si (   !lecta.successus || !lecta.imago.pixela
        || lecta.imago.latitudo < I || lecta.imago.altitudo < I)
    {
        fprintf(stderr, "ambulator: limen legi non potest: %s\n",
            optiones->via_liminis);
        piscina_destruere(p);
        redde;
    }
    /* margo albus chartae (si quis) tollitur, ad decimam partem
     * cuiusque lateris */
    sinistra  = ZEPHYRUM;
    dextra    = ZEPHYRUM;
    supra     = ZEPHYRUM;
    infra     = ZEPHYRUM;
    dum (   sinistra < lecta.imago.latitudo / X
         && _limen_linea_alba(&lecta.imago, sinistra, VERUM))
    {
        sinistra++;
    }
    dum (   dextra < lecta.imago.latitudo / X
         && _limen_linea_alba(&lecta.imago,
                lecta.imago.latitudo - I - dextra, VERUM))
    {
        dextra++;
    }
    dum (   supra < lecta.imago.altitudo / X
         && _limen_linea_alba(&lecta.imago, supra, FALSUM))
    {
        supra++;
    }
    dum (   infra < lecta.imago.altitudo / X
         && _limen_linea_alba(&lecta.imago,
                lecta.imago.altitudo - I - infra, FALSUM))
    {
        infra++;
    }
    latitudo = lecta.imago.latitudo - sinistra - dextra;
    altitudo = lecta.imago.altitudo - supra - infra;
    /* pars media formae tabulae: tota tabula impletur, quod superest
     * supra et infra (aut a lateribus) aequaliter secatur */
    si ((f64)latitudo * (f64)t->altitudo
        > (f64)altitudo * (f64)t->latitudo)
    {
        partis_altitudo  = altitudo;
        partis_latitudo  = (i32)((f64)altitudo * (f64)t->latitudo
            / (f64)t->altitudo);
    }
    alioquin
    {
        partis_latitudo  = latitudo;
        partis_altitudo  = (i32)((f64)latitudo * (f64)t->altitudo
            / (f64)t->latitudo);
    }
    si (partis_latitudo < I)
    {
        partis_latitudo = I;
    }
    si (partis_altitudo < I)
    {
        partis_altitudo = I;
    }
    /* pars sine scalatione extrahitur, deinde ad tabulam EXACTAM
     * scalatur (extrahere_et_scalare pixelo brevior reddere solet) */
    secta = imago_extrahere_et_scalare(&lecta.imago,
        sinistra + (latitudo - partis_latitudo) / II,
        supra + (altitudo - partis_altitudo) / II,
        partis_latitudo, partis_altitudo, partis_latitudo,
        partis_altitudo, IMAGO_SCALA_PROXIMUS, p);
    memset(&aptata, ZEPHYRUM, magnitudo(aptata));
    si (secta.pixela && secta.latitudo >= I && secta.altitudo >= I)
    {
        aptata = imago_scalare(&secta, t->latitudo, t->altitudo,
            secta.latitudo >= t->latitudo ? IMAGO_SCALA_AREA
            : IMAGO_SCALA_BILINEARIS, p);
    }
    si (   !aptata.pixela || aptata.latitudo < I || aptata.altitudo < I
        || aptata.latitudo > t->latitudo
        || aptata.altitudo > t->altitudo)
    {
        piscina_destruere(p);
        redde;
    }
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        activi[k] = VERUM;
    }
    tremula = dithering_atkinson_colorum(aptata.pixela,
        aptata.latitudo, aptata.altitudo, activi, p);
    pixela = (i32*)piscina_allocare(cursus->piscina,
        (memoriae_index)t->latitudo * t->altitudo * magnitudo(i32));
    monstrata.latitudo = t->latitudo;
    monstrata.altitudo = t->altitudo;
    monstrata.pixela    = (i8*)piscina_allocare(p,
        (memoriae_index)t->latitudo * t->altitudo * IV);
    si (   !tremula.successus || !tremula.indices || !pixela
        || !monstrata.pixela)
    {
        piscina_destruere(p);
        redde;
    }
    /* scalatio una pixelo brevior esse potest: margo niger */
    margo_x = (t->latitudo - aptata.latitudo) / II;
    margo_y = (t->altitudo - aptata.altitudo) / II;
    per (y = ZEPHYRUM; y < t->altitudo; y++)
    {
        per (x = ZEPHYRUM; x < t->latitudo; x++)
        {
            i32 index = ZEPHYRUM;

            si (   x >= margo_x && x < margo_x + aptata.latitudo
                && y >= margo_y && y < margo_y + aptata.altitudo)
            {
                index = tremula.indices[(memoriae_index)(y - margo_y)
                    * aptata.latitudo + (x - margo_x)] & 0xFU;
            }
            pixela[(memoriae_index)y * t->latitudo + x]
                = color_ad_pixelum(color_ex_rgb(
                    AQUINAS_PALETTE[index][ZEPHYRUM],
                    AQUINAS_PALETTE[index][I],
                    AQUINAS_PALETTE[index][II]));
            per (k = ZEPHYRUM; k < IV; k++)
            {
                monstrata.pixela[((memoriae_index)y * t->latitudo
                    + x) * IV + k] = k < III
                    ? AQUINAS_PALETTE[index][k] : (i8)0xFF;
            }
        }
    }
    si (   optiones->via_liminis_imaginis
        && !imago_png_scribere(&monstrata,
               optiones->via_liminis_imaginis, p).successus)
    {
        fprintf(stderr, "ambulator: limen scribi non potest: %s\n",
            optiones->via_liminis_imaginis);
    }
    piscina_destruere(p);
    cursus->limen_tabula         = *t;
    cursus->limen_tabula.pixela  = pixela;
    cursus->limen_fenestra       = fenestra;
    fenestra_praesentare_pixela(fenestra, &cursus->limen_tabula);
}

/* inter gradus parationis: eventa fenestrae leguntur (ne systema
 * fenestram "non respondentem" habeat) et limen iterum monstratur */
interior vacuum
_limen_spirare (
    Cursus* cursus)
{
    si (!cursus->limen_fenestra)
    {
        redde;
    }
    fenestra_perscrutari_eventus(cursus->limen_fenestra);
    fenestra_praesentare_pixela(cursus->limen_fenestra,
        &cursus->limen_tabula);
}

/* CASTELLUM UNUM (castella-spec gradus IV): ante initium ponitur;
 * regio formam humi eius accipit ANTEQUAM copiatur (tesserae, oves,
 * sonus), ut omnes eandem altitudinem videant. Sine opere
 * operariorum: initium tardius fit. */
interior vacuum
_castellum_ponere (
               Cursus* cursus,
    constans Optiones* optiones,
        TerrenumRegio* regio)
{
    CastellaTerraPraecepta p = castella_terra_praecepta_ordinaria();
                       i32 triangula = ZEPHYRUM;
                       s32 k;
                       f32 c_x;
                       f32 c_z;

    si (optiones->castellum < ZEPHYRUM)
    {
        redde;
    }
    p.praecepta.semen  = (i32)optiones->castellum;
    p.praecepta.genus  = (s32)optiones->castelli_genus;
    p.aetas            = (s32)optiones->castelli_aetas;
    p.lapis            = (s32)optiones->castelli_lapis;
    si (p.lapis == CASTELLA_LAPIS_ARENARIUS)
    {
        p.praecepta.muri.lapis = muri_lapis_arenarius();
    }
    alioquin si (p.lapis == CASTELLA_LAPIS_CALCARIUS)
    {
        p.praecepta.muri.lapis = muri_lapis_calcarius();
    }
    c_x = (f32)optiones->initium_x;
    c_z = (f32)optiones->initium_z - (f32)optiones->castelli_distantia;
    si (optiones->castelli_distantia < ZEPHYRUM)
    {
        /* initium ANTE PORTAM: castellum semel in piscina temporaria
         * struitur ut porta eius discatur */
          Piscina* labor = piscina_generare_dynamicum(
              "ambulator_castellum", 1048576);
        Castellum* c = labor
            ? castella_struere(labor, &p.praecepta) : NIHIL;
              f64 o_x    = 0.0;
              f64 o_z    = 1.0;
              f64 longe  = 0.0;
              s32 i;

        si (c && c->porta)
        {
            longe = sqrt(c->porta_x * c->porta_x
                + c->porta_z * c->porta_z);
            si (longe > 1.0e-6)
            {
                o_x = c->porta_x / longe;
                o_z = c->porta_z / longe;
            }
        }
        alioquin si (c)
        {
            per (i = ZEPHYRUM; i < c->opera[ZEPHYRUM].murus->loci; i++)
            {
                constans MuriLocus* l
                    = &c->opera[ZEPHYRUM].murus->locus[ZEPHYRUM][i];
                               f64 d = sqrt(l->x * l->x + l->z * l->z);

                longe = d > longe ? d : longe;
            }
        }
        longe  += (f64)CASTELLI_ANTE_PORTAM;
        c_x    = (f32)((f64)optiones->initium_x - o_x * longe);
        c_z    = (f32)((f64)optiones->initium_z - o_z * longe);
        si (labor)
        {
            piscina_destruere(labor);
        }
    }
    /* opus lapideum ex petra loci: tegulae semel genitae, omnibus
     * muris communes. Si deficiunt, colores plani manent */
    si (   optiones->castelli_textura
        && castella_materia_generare(cursus->piscina,
            _rupis_tegulam_generare(cursus)
                ? &cursus->rupis_tabulae.color : NIHIL,
            cursus->rupis_tegula, (i32)optiones->castellum,
            &cursus->castelli_materia))
    {
        p.texturae = &cursus->castelli_materia;
    }
    cursus->castellum = castella_terra_ponere(cursus->piscina, &p,
        regio, c_x, c_z);
    si (!cursus->castellum)
    {
        fprintf(stderr, "ambulator: castellum poni non potest\n");
        redde;
    }
    per (k = ZEPHYRUM; k < cursus->castellum->numerus; k++)
    {
        si (cursus->castellum->picturae[k])
        {
            triangula += cursus->castellum->picturae[k]->indicum / III;
        }
    }
    imprimere("ambulator: castellum: genus %s, semen %d, aetas %d,"
        " opera %d, triangula %u, centrum %.0f,%.0f, basis %.1f,"
        " radius %.0f\n",
        castella_genus_titulus(cursus->castellum->castellum->genus),
        (integer)optiones->castellum, (integer)p.aetas,
        (integer)cursus->castellum->numerus,
        (insignatus integer)triangula,
        (duplex)cursus->castellum->x, (duplex)cursus->castellum->z,
        (duplex)cursus->castellum->basis,
        (duplex)cursus->castellum->radius);
}

/* muri castelli ut opera posita: picti et ambulati */
interior vacuum
_castellum_tesseris_dare (
    Cursus* cursus)
{
    TerrenumTesseraeOpus opera[CASTELLA_OPERA_MAXIMA];
                     s32 k;

    si (!cursus->castellum)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < cursus->castellum->numerus; k++)
    {
        opera[k].pictura = cursus->castellum->picturae[k];
        opera[k].gressus = cursus->castellum->gressus[k];
        opera[k].locatio = cursus->castellum->locatio;
    }
    (vacuum)terrenum_tesserae_opera_ponere(cursus->tesserae, opera,
        (i32)cursus->castellum->numerus);
}

/* formae betulae luteae cum radicibus grallatoriis (k % III == II in
 * _betulas_parare): iuvenis et adulta; scala ut arbor mensurae I
 * circa 1.5 unitates alta sit (forma k alta 6 + 11.5 k / IX) */
hic_manens constans i32 SITUS_BETULAE_FORMA[II] = { II, V };
hic_manens constans f32 SITUS_BETULAE_SCALA[II] = { 0.175f, 0.121f };

/* formam q temporis praesentis parare (positura, sphaerae); FALSUM si
 * forma nondum genita aut memoria deficit */
interior b32
_situs_betulam_parare (
    Cursus* cursus,
       s32  q)
{
                i32  tempus  = cursus->tempus_anni;
                i32  forma   = SITUS_BETULAE_FORMA[q];
    constans Statua* statua;

    si (   tempus >= IV
        || cursus->arborum_numeri[tempus][TERRENUM_ARBOR_LUTEA]
            <= forma)
    {
        redde FALSUM;
    }
    statua = cursus->arborum_formae[tempus][TERRENUM_ARBOR_LUTEA]
        [forma].statua;
    si (!statua)
    {
        redde FALSUM;
    }
    si (cursus->situs_betulae[tempus][q] != statua)
    {
        StereometriaMatrix* matrices = (StereometriaMatrix*)
            piscina_conari_allocare(cursus->piscina,
                ((memoriae_index)statua->nodorum + I)
                    * magnitudo(StereometriaMatrix));
             StatuaSphaera* sphaerae = statua_sphaerae_partium(statua,
                 cursus->piscina);

        si (!matrices || !sphaerae)
        {
            redde FALSUM;
        }
        statua_positura(statua, -I, 0.0f, matrices);
        cursus->situs_betulae[tempus][q]           = statua;
        cursus->situs_betulae_matrices[tempus][q]  = matrices;
        cursus->situs_betulae_sphaerae[tempus][q]  = sphaerae;
    }
    redde VERUM;
}

/* statuas situum praesentium tesseris dare: picturae pinguntur,
 * superficies ambulandae in tabulam gressus tesserarum POSTEA
 * structarum eunt */
interior vacuum
_situs_opera_dare (
    Cursus* cursus)
{
       StatuaLocata  picturae[TERRENUM_TESSERAE_OPERA_MAXIMA];
    constans Statua* gressus[TERRENUM_TESSERAE_OPERA_MAXIMA];
                s32  n = castella_situs_index_numerus(cursus->situs);
                s32  numerus = ZEPHYRUM;
                s32  k;

    si (!cursus->situs || !cursus->tesserae)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans CastellaSitusStatuae* s = castella_situs_index_locus(
            cursus->situs, k)->statuae;
                                  s32 i;

        per (i = ZEPHYRUM; s && i < s->numerus
            && numerus < TERRENUM_TESSERAE_OPERA_MAXIMA; i++)
        {
            si (!s->picturae[i] && !s->gressus[i])
            {
                perge;
            }
            /* plantae castelli tempus anni sequuntur; scandentes
             * hieme nudae non pinguntur */
            si (s->genera[i] == CASTELLA_SITUS_GENUS_HERBAE)
            {
                (vacuum)castella_herbae_tempus(s->picturae[i],
                    (s32)cursus->tempus_anni);
            }
            alioquin si (s->genera[i] == CASTELLA_SITUS_GENUS_DUMI)
            {
                (vacuum)castella_herbae_dumorum_tempus(s->picturae[i],
                    (s32)cursus->tempus_anni);
            }
            alioquin si (   s->genera[i]
                         == CASTELLA_SITUS_GENUS_SCANDENTES
                         && !castella_herbae_scandentium_tempus(
                         s->picturae[i], (s32)cursus->tempus_anni))
            {
                perge;
            }
            picturae[numerus].statua    = s->picturae[i];
            picturae[numerus].matrices  = s->matrices[i];
            picturae[numerus].locatio   = s->locatio;
            picturae[numerus].sphaerae  = s->sphaerae[i];
            gressus[numerus]            = s->gressus[i];
            numerus++;
        }
        /* betulae luteae in muris et acervis: formae grallatoriae
         * terrae (tempus anni iam ferunt), minutae */
        per (i = ZEPHYRUM; s && i < s->arborum_numerus
            && numerus < TERRENUM_TESSERAE_OPERA_MAXIMA; i++)
        {
            constans CastellaHerbaeArbor* a = &s->arbores[i];
                                     s32  q = (s32)(a->sors & I);
                                     f32  angulus = (f32)(
                                         (a->sors >> VIII) & 0xff)
                                         * 0.0246f;
                   StereometriaQuaternio conversio;

            si (!_situs_betulam_parare(cursus, q))
            {
                perge;
            }
            conversio.x = 0.0f;
            conversio.y = (f32)sin((f64)angulus * 0.5);
            conversio.z = 0.0f;
            conversio.w = (f32)cos((f64)angulus * 0.5);
            picturae[numerus].statua
                = cursus->situs_betulae[cursus->tempus_anni][q];
            picturae[numerus].matrices
                =
                cursus->situs_betulae_matrices[cursus->tempus_anni][q];
            picturae[numerus].sphaerae
                =
                cursus->situs_betulae_sphaerae[cursus->tempus_anni][q];
            picturae[numerus].locatio = stereometria_multiplicare(
                s->locatio, stereometria_ex_trs(
                    stereometria_vector(a->x, a->y, a->z), conversio,
                    stereometria_vector(
                        a->mensura * SITUS_BETULAE_SCALA[q],
                        a->mensura * SITUS_BETULAE_SCALA[q],
                        a->mensura * SITUS_BETULAE_SCALA[q])));
            gressus[numerus] = NIHIL;
            numerus++;
        }
    }
    (vacuum)terrenum_tesserae_opera_mutare(cursus->tesserae, picturae,
        gressus, (i32)numerus);
}

/* statua situs deletur: res eius in machina solvuntur */
interior vacuum
_situs_statua_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->sp)
    {
        statua_pictrix_dimittere(cursus->sp, statua);
    }
}

/* situs praesentes nuntiare */
interior vacuum
_situs_nuntiare (
    constans Cursus* cursus)
{
    s32 n = castella_situs_index_numerus(cursus->situs);
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans CastellaSitusLocus* l = castella_situs_index_locus(
            cursus->situs, k);

        imprimere("ambulator: castella: situs %s, centrum %.0f,%.0f,"
            " basis %.1f, radius %.0f, aetas %d, discrepantia %.2f%s\n",
            castella_genus_titulus(l->situs.genus), (f64)l->situs.x,
            (f64)l->situs.z, (f64)l->situs.basis,
            (f64)l->forma.radius, l->situs.aetas,
            (f64)l->situs.discrepantia,
            l->statuae ? ", muri adsunt" : "");
    }
}

/* SITUS LONGINQUI (longinqua-spec gradus IV) */

/* formas positas situum longinquorum terrae longinquae dare */
interior vacuum
_situs_longe_formas (
    Cursus* cursus)
{
    TerrenumForma formae[TERRENUM_LONGINQUA_FORMAE];
              s32 n = castella_situs_index_formas_omnes(
                  cursus->situs_longe, formae,
                  TERRENUM_LONGINQUA_FORMAE);

    terrenum_longinqua_formas_ponere(cursus->longinqua, formae,
        (i32)n);
}

/* fila operaria operibus situum: unum; passus fixus nulla - opus in
 * mittendo ipso perficitur (opifices.h R7), ergo semper eodem quadro
 * adest */
interior s32
_operarii_situum (
    constans Cursus* cursus)
{
    redde cursus->passus.activus ? ZEPHYRUM : I;
}

/* index longinquus: fenestra anulum terrae longinquae et tesseram
 * unam ultra tenet (colles ANTE tesseras suas noti sint); cella una
 * nova per quadrum; forma simplex murorum in opere operarii */
interior vacuum
_situs_longe_parare (
                 Cursus* cursus,
      constans Optiones* optiones,
 constans TerrenumRegio* regio)
{
           CastellaSitusPraecepta lp;
    CastellaSitusStatuaePraecepta sl;
                              f32 x = (f32)optiones->initium_x;
                              f32 z = (f32)optiones->initium_z;

    si (!cursus->situs || !cursus->longinqua)
    {
        redde;
    }
    lp = castella_situs_praecepta_ordinaria();
    lp.fenestra = ((f32)optiones->longinqua + 1.5f)
        * TERRENUM_LONGINQUA_LATUS;
    si (lp.fenestra > CASTELLA_SITUS_FENESTRA_MAXIMA)
    {
        lp.fenestra = CASTELLA_SITUS_FENESTRA_MAXIMA;
    }
    lp.novae_maximae = I;
    cursus->situs_longe = castella_situs_index_creare(cursus->piscina,
        regio, &lp);
    si (!cursus->situs_longe)
    {
        redde;
    }
    memset(&sl, ZEPHYRUM, magnitudo(sl));
    sl.lapis      = CASTELLA_LAPIS_GRANITUM;
    sl.rudera     = LV;
    sl.texturae   = cursus->situs_texturae;
    sl.longinqua  = VERUM;
    (vacuum)castella_situs_index_statuas_parare(cursus->situs_longe,
        &sl, _operarii_situum(cursus), cursus->piscina);
    castella_situs_index_dimissionem_ponere(cursus->situs_longe,
        _situs_statua_dimissa, cursus);
    /* initio cellae omnes statim */
    fac
    {
        (vacuum)castella_situs_index_curare(cursus->situs_longe, x, z,
            x, z);
    }
    dum (castella_situs_index_absentes(cursus->situs_longe)
        > ZEPHYRUM);
    _situs_longe_formas(cursus);
    imprimere("ambulator: castella longinqua: situs %d\n",
        castella_situs_index_numerus(cursus->situs_longe));
}

/* quoque quadro: cellae novae (una), formae si mutatae, statuae
 * finitae; cellae dimissae delentur cum nullum opus terrae
 * longinquae formam earum tenere potest */
interior vacuum
_situs_longe_curare (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    TerrenumLonginquaNumeri numeri;
                        b32 quietum = VERUM;

    si (!cursus->situs_longe)
    {
        redde;
    }
    si (castella_situs_index_curare(cursus->situs_longe, x, z, x, z))
    {
        _situs_longe_formas(cursus);
        cursus->situs_longe_onusti++;
    }
    (vacuum)castella_situs_index_metere(cursus->situs_longe);
    terrenum_longinqua_numeri(cursus->longinqua, &numeri);
    si (cursus->opifices)
    {
        OpificesNumeri operum;

        /* opus abiectum currens formam adhuc legere potest */
        opifices_numeri(cursus->opifices, &operum);
        quietum = operum.exspectantia == ZEPHYRUM
            && operum.laborantia == ZEPHYRUM;
    }
    si (numeri.pendentes == ZEPHYRUM && quietum)
    {
        cursus->situs_longe_deleti += (i32)
            castella_situs_index_purgare(cursus->situs_longe);
    }
}

/* formae simplices situum longinquorum ut locatae */
interior i32
_situs_longe_locare (
    constans Cursus* cursus,
       StatuaLocata* locatae,
                i32  capacitas)
{
    s32 n        = castella_situs_index_numerus(cursus->situs_longe);
    i32 numerus  = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < n && numerus < capacitas; k++)
    {
        constans CastellaSitusStatuae* s = castella_situs_index_locus(
            cursus->situs_longe, k)->statuae;

        si (!s || s->numerus < I || !s->picturae[ZEPHYRUM])
        {
            perge;
        }
        locatae[numerus].statua    = s->picturae[ZEPHYRUM];
        locatae[numerus].matrices  = s->matrices[ZEPHYRUM];
        locatae[numerus].locatio   = s->locatio;
        locatae[numerus].sphaerae  = s->sphaerae[ZEPHYRUM];
        numerus++;
    }
    redde numerus;
}

/* tesserae fenestrae non ultra hoc a puncto (radius V: 192) */
#define SITUS_PROPE  200.0f

/* SITUS CURARE (castella-spec C16): cellae prope focum et personam;
 * si copia formarum mutata est, omnes regiones eam accipiunt -
 * tesserae (structae non mutantur: situs cellam suam non excedit et
 * fenestra cella minor est, ergo forma ante tesseram suam adest),
 * oves, sonus. Cellae dimissae delentur cum nullum opus pendet (opera
 * regionem priorem transcriptam tenent) */
interior vacuum
_situs_curare (
    Cursus* cursus,
       f32  x,
       f32  z,
       f32  alter_x,
       f32  alter_z)
{
    TerrenumTesseraeNumeri numeri;
                       s64 ante;
                       b32 nova;

    si (!cursus->situs)
    {
        redde;
    }
    ante = fenestra_tempus_ms();
    si (castella_situs_index_curare(cursus->situs, x, z, alter_x,
        alter_z))
    {
        _situs_opera_dare(cursus);
        (vacuum)castella_situs_index_formas(cursus->situs,
            &cursus->regio_ovium);
        (vacuum)castella_situs_index_formas(cursus->situs,
            &cursus->sonus_regio);
        terrenum_tesserae_formas_ponere(cursus->tesserae,
            &cursus->regio_ovium);
        imprimere("ambulator: castella: situs mutati (%ld ms)\n",
            (longus)(fenestra_tempus_ms() - ante));
        _situs_nuntiare(cursus);
    }
    /* MURI ANTE TESSERAS: situs cuius tesserae mox struentur statuas
     * suas habeat (opus eius exspectatur si nondum finitum) */
    ante = fenestra_tempus_ms();
    nova = castella_situs_index_metere(cursus->situs);
    nova  = castella_situs_index_exspectare(cursus->situs, x, z,
        SITUS_PROPE) || nova;
    nova  = castella_situs_index_exspectare(cursus->situs, alter_x,
        alter_z, SITUS_PROPE) || nova;
    si (nova)
    {
        _situs_opera_dare(cursus);
        imprimere("ambulator: castella: muri accepti (%ld ms)\n",
            (longus)(fenestra_tempus_ms() - ante));
    }
    terrenum_tesserae_numeri(cursus->tesserae, &numeri);
    si (   numeri.pendentes          == ZEPHYRUM
        && numeri.soli_pendentes     == ZEPHYRUM
        && numeri.graminis_pendentes == ZEPHYRUM)
    {
        (vacuum)castella_situs_index_purgare(cursus->situs);
    }
}

interior b32
_terrenum_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    TerrenumRegio regio = terrenum_regio((i32)optiones->terrenum,
        optiones->plaga);
    MundusSolum* solum;
            i32  k;

    /* pictor lucis aquam ipse pingit (fundus videtur): tesserae
     * planum aquae non ferunt. Pictor planus ergo lacus siccos
     * monstrat */
    regio.sine_plano_aquae        = VERUM;
    cursus->aquae_altitudo        = regio.aqua;
    cursus->pulveris_regio        = regio;
    cursus->pulveris_regio_valet  = VERUM;
    _castellum_ponere(cursus, optiones, &regio);
    si (optiones->castella && optiones->castellum < ZEPHYRUM)
    {
        /* situs prope initium ANTE copias regionis (tesserae, oves,
         * sonus) */
        CastellaSitusStatuaePraecepta sp;

        cursus->situs = castella_situs_index_creare(cursus->piscina,
            &regio, NIHIL);
        /* muri: granitum loci, tegulae semel genitae (si deficiunt,
         * colores plani); opus unum per situm, operarius unus */
        memset(&sp, ZEPHYRUM, magnitudo(sp));
        sp.lapis   = CASTELLA_LAPIS_GRANITUM;
        sp.rudera  = LV;
        si (   optiones->castelli_textura
            && castella_materia_generare(cursus->piscina,
                _rupis_tegulam_generare(cursus)
                    ? &cursus->rupis_tabulae.color : NIHIL,
                cursus->rupis_tegula, (i32)optiones->terrenum,
                &cursus->castelli_materia))
        {
            sp.texturae = &cursus->castelli_materia;
        }
        cursus->situs_texturae = sp.texturae;
        (vacuum)castella_situs_index_statuas_parare(cursus->situs, &sp,
            _operarii_situum(cursus), cursus->piscina);
        castella_situs_index_dimissionem_ponere(cursus->situs,
            _situs_statua_dimissa, cursus);
        (vacuum)castella_situs_index_curare(cursus->situs,
            (f32)optiones->initium_x, (f32)optiones->initium_z,
            (f32)optiones->initium_x, (f32)optiones->initium_z);
        (vacuum)castella_situs_index_exspectare(cursus->situs,
            (f32)optiones->initium_x, (f32)optiones->initium_z,
            SITUS_PROPE);
        (vacuum)castella_situs_index_formas(cursus->situs, &regio);
        _situs_nuntiare(cursus);
    }

    cursus->tesserae = terrenum_tesserae_creare(&regio,
        (i32)optiones->radius, I, cursus->piscina);
    si (!cursus->tesserae)
    {
        redde FALSUM;
    }
    _castellum_tesseris_dare(cursus);
    _situs_opera_dare(cursus);
    terrenum_tesserae_dimissionem_ponere(cursus->tesserae,
        _tessera_dimissa, cursus);
    si (optiones->longinqua > ZEPHYRUM)
    {
        /* terra longinqua: anulus tesserarum latarum (longinqua-spec
         * gradus I); deest: ambulator sine ea pergit */
        cursus->longinqua = terrenum_longinqua_creare(&regio,
            (i32)optiones->longinqua, cursus->piscina);
        terrenum_longinqua_dimissionem_ponere(cursus->longinqua,
            _tessera_dimissa, cursus);
        _situs_longe_parare(cursus, optiones, &regio);
    }
    _rupem_parare(cursus);
    _limen_spirare(cursus);
    _saxa_parare(cursus);
    _limen_spirare(cursus);
    cursus->tempus_anni = (i32)optiones->tempus_anni;
    cursus->tempus_dies = (i32)optiones->tempus_dies;
    /* plantae castellorum iam acceptorum tempus anni discant */
    _situs_opera_dare(cursus);
    cursus->hora_prior   = -1.0f;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _betulas_parare(cursus, k, "betula", TERRENUM_ARBOR_LATA,
            FALSUM);
        _betulas_parare(cursus, k, "betula_lutea",
            TERRENUM_ARBOR_LUTEA, VERUM);
        _acera_parare(cursus, k);
        _coniferas_parare(cursus, k, "picea", TERRENUM_ARBOR_PICEA,
            genitor_picea_mensurae);
        _coniferas_parare(cursus, k, "pinus", TERRENUM_ARBOR_PINUS,
            genitor_pinus_mensurae);
        _limen_spirare(cursus);
    }
    _arbores_temporis_ponere(cursus);
    /* formae arborum nunc adsunt: betulae castellorum poni possunt */
    _situs_opera_dare(cursus);
    _oves_parare(cursus, optiones, &regio);
    terrenum_tesserae_vestitum_ponere(cursus->tesserae,
        optiones->vestita);
    cursus->graminis_mores   = gramen_mores_ordinarii();
    cursus->graminis_radius  = (i32)optiones->gramen;
    si (optiones->gramen_densitas > ZEPHYRUM)
    {
        cursus->graminis_mores.densitas
            = (f32)optiones->gramen_densitas;
    }
    _gramen_temporis_ponere(cursus);
    _limen_spirare(cursus);
    _sonum_parare(cursus, optiones, &regio);
    _limen_spirare(cursus);
    (vacuum)terrenum_tesserae_curare(cursus->tesserae,
        (f32)optiones->initium_x, (f32)optiones->initium_z, IX);
    _limen_spirare(cursus);
    solum = terrenum_tesserae_solum(cursus->tesserae);
    /* rupes vestitae: fenestra gressus moles tesserarum suarum
     * exspectat (una per vocatum) */
    per (k = ZEPHYRUM; !solum && k < XXXII; k++)
    {
        (vacuum)terrenum_tesserae_curare(cursus->tesserae,
            (f32)optiones->initium_x, (f32)optiones->initium_z, I);
        solum = terrenum_tesserae_solum(cursus->tesserae);
    }
    /* post initium (in vocatu ipso structum): solum, gramen et moles
     * tesserarum per ordinem
     * operum, in filis operariis (opifices.h) */
    cursus->iter = optiones->iter;
    si (optiones->operarii != ZEPHYRUM)
    {
        /* passus fixus: ordo idem, fila nulla (vide
         * _operarii_situum) */
        cursus->opifices = opifices_creare(cursus->passus.activus
            ? ZEPHYRUM : (s32)optiones->operarii, cursus->piscina);
        si (cursus->opifices)
        {
            OpificesNumeri operum;

            opifices_numeri(cursus->opifices, &operum);
            terrenum_tesserae_opifices_ponere(cursus->tesserae,
                cursus->opifices);
            terrenum_longinqua_opifices_ponere(cursus->longinqua,
                cursus->opifices);
            imprimere("ambulator: operarii: %u\n",
                (insignatus integer)operum.operarii);
        }
    }
    /* meta tormenti extra fenestram gressus iacere potest */
    mundus_latus_solum_procul_ponere(&cursus->ambulator.latus,
        _solum_procul, cursus->tesserae);
    si (   !solum || !mundus_latus_locum_dare(&cursus->ambulator.latus,
        terrenum_tesserae_locus_vacuus(cursus->tesserae), solum,
        (f32)optiones->initium_x, (f32)optiones->initium_z))
    {
        redde FALSUM;
    }
    si (cursus->castellum)
    {
        /* oculus ad castellum spectat */
        f32 facies = (f32)(atan2(
            (f64)cursus->castellum->x - (f64)optiones->initium_x,
            (f64)cursus->castellum->z - (f64)optiones->initium_z)
            * 180.0 / (f64)STEREOMETRIA_PI);

        cursus->ambulator.latus.oculi_gyrus = mundus_oculi_gyrus_post(
            facies < 0.0f ? facies + 360.0f : facies);
    }
    redde VERUM;
}

/* pictor_superior lateris: tabella et index in angulo dextro superiore
 * picturae */
interior vacuum
_tabellam_pingere (
    vacuum* ctx,
    vacuum* mandata,
       s32  x,
       s32  y,
       s32  latitudo,
       s32  altitudo)
{
    Cursus* cursus  = (Cursus*)ctx;
       s32  lata    = ZEPHYRUM;
       s32  alta    = ZEPHYRUM;
       i32  tabellae;
       i32  scala;

    /* ante tabellam primam (genitor nullus) tabella genitoris primi
     * mensuram dat, ne index postea magnitudinem mutet */
    si (   cursus->tabella.genitor == NIHIL
        && genitores_numerus() > ZEPHYRUM)
    {
        GenitorTabella prima;

        genitor_tabella_initiare(&prima, genitores_index(ZEPHYRUM),
            NIHIL);
        tabellae = genitor_tabella_scala(&prima, altitudo,
            TABELLAE_MARGO);
    }
    alioquin
    {
        tabellae = genitor_tabella_scala(&cursus->tabella, altitudo,
            TABELLAE_MARGO);
    }
    genitor_tabella_mensura(&cursus->tabella, tabellae, &lata, NIHIL);
    genitor_tabella_pingere(&cursus->tabella, (Mandata*)mandata,
        x + latitudo - lata - TABELLAE_MARGO, y + TABELLAE_MARGO,
        tabellae);
    /* index eadem scala ac tabella pingitur, nisi ipse non capitur */
    scala = genitor_index_scala(&cursus->index, altitudo,
        TABELLAE_MARGO);
    scala = scala > tabellae ? tabellae : scala;
    genitor_index_mensura(&cursus->index, scala, &lata, NIHIL);
    genitor_index_pingere(&cursus->index, (Mandata*)mandata,
        x + latitudo - lata - TABELLAE_MARGO, y + TABELLAE_MARGO,
        scala);
    /* nota in angulo sinistro inferiore, eadem scala */
    scala = tabellae;
    genitor_index_mensura(&cursus->nota, scala, NIHIL, &alta);
    genitor_index_pingere(&cursus->nota, (Mandata*)mandata,
        x + TABELLAE_MARGO, y + altitudo - alta - TABELLAE_MARGO,
        scala);
}

/* notam brevem monstrare (NOTAE_MORA manet): titulus et lineae duae
 * fractae. @alter NIHIL licet */
interior vacuum
_notam_monstrare (
                Cursus* cursus,
    constans character* titulus,
    constans character* textus,
    constans character* alter)
{
    genitor_index_vacare(&cursus->nota, titulus);
    (vacuum)genitor_index_textum_addere(&cursus->nota, textus);
    (vacuum)genitor_index_textum_addere(&cursus->nota, alter);
    cursus->nota.electus             = -I;
    cursus->nota.auxilium[ZEPHYRUM]  = '\0';
    cursus->nota.apertus             = VERUM;
    cursus->notae_ms                 = _nunc(cursus);
    ambulator_pingendum_ponere(&cursus->ambulator);
}

/* descriptio scaenae ex statu tabellae: res una exacta, lucus cum
 * dispersionibus et formis quam plurimis */
interior vacuum
_scaenam_describere (
                     Cursus* cursus,
    GenitorScaenaDescriptio* d)
{
    constans GenitorTabella* t = &cursus->tabella;

    si (cursus->plagula_valet)
    {
        genitor_scaena_plagula_applicare(&cursus->plagula, t->genitor,
            &t->petitio, t->dispersiones, d);
        redde;
    }
    genitor_scaena_descriptio_ordinaria(t->genitor, &t->petitio, d);
    memcpy(d->regulae[I].dispersiones, t->dispersiones,
        magnitudo(t->dispersiones));
    d->regulae[I].formae = FORMAE_LUCI;
}

interior b32
_per_machinam_pingere (
    Cursus* cursus);

/* nomen imaginis rogatae: litterae, numeri, _ - . tantum (nulla
 * via: imago in ROGATIONUM_DIRECTORIUM semper it), ".png" in fine */
interior b32
_imaginis_titulus_valet (
    constans character* titulus)
{
    memoriae_index n = strlen(titulus);
    memoriae_index k;

    si (   n < V || n > LXIV
        || strcmp(titulus + n - IV, ".png") != ZEPHYRUM
        || titulus[ZEPHYRUM]                == '.')
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        character c = titulus[k];

        si (   !(c >= 'a' && c <= 'z') && !(c >= 'A' && c <= 'Z')
            && !(c >= '0' && c <= '9') && c != '_' && c != '-'
            && c != '.')
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* personam in solo sine fine ad locum ponere: tesserae circa locum
 * struuntur et solum gressus datur. Reditus ex mundo probationis et
 * iussum portus hinc. FALSUM: persona nusquam ibi stare potest
 * (latus tunc sine loco manet: vocans alio ponat) */
interior b32
_ad_locum_ponere (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    MundusSolum* solum;
            i32  k;

    (vacuum)terrenum_tesserae_curare(cursus->tesserae, x, z, IX);
    solum = terrenum_tesserae_solum(cursus->tesserae);
    /* rupes vestitae: fenestra gressus moles tesserarum suarum
     * exspectat (una per vocatum) */
    per (k = ZEPHYRUM; !solum && k < XXXII; k++)
    {
        (vacuum)terrenum_tesserae_curare(cursus->tesserae, x, z, I);
        solum = terrenum_tesserae_solum(cursus->tesserae);
    }
    mundus_latus_solum_procul_ponere(&cursus->ambulator.latus,
        _solum_procul, cursus->tesserae);
    redde solum && mundus_latus_locum_dare(&cursus->ambulator.latus,
        terrenum_tesserae_locus_vacuus(cursus->tesserae), solum, x, z);
}

/* opera filorum operariorum nondum messa */
interior i32
_opera_pendentia (
    constans Cursus* cursus)
{
    OpificesNumeri n;

    si (!cursus->opifices)
    {
        redde ZEPHYRUM;
    }
    opifices_numeri(cursus->opifices, &n);
    redde n.exspectantia + n.laborantia + n.parata;
}

/* quadra QUIETA numerare: nulla tessera hoc quadro structa et nullum
 * opus pendet. Rogatio 'status' numerum dat: qui imaginem post
 * saltum vult, quietem exspectat */
interior vacuum
_quietem_numerare (
    Cursus* cursus,
       b32  structum)
{
    si (structum || _opera_pendentia(cursus) > ZEPHYRUM)
    {
        cursus->quadra_quieta = ZEPHYRUM;
    }
    alioquin si (cursus->quadra_quieta < 1000000)
    {
        cursus->quadra_quieta++;
    }
}

#define SALTUS_MORA_MAXIMA   30000   /* ms: deinde saltus cadit */

/* saltus iussus (iussum 'i') quoque quadro: cum fenestra gressus
 * metam tegit, persona ibi ponitur (oculus ut erat spectat). Si
 * tesserae metae intra SALTUS_MORA_MAXIMA non adsunt, saltus cadit
 * et persona manet ubi est */
interior vacuum
_saltum_curare (
    Cursus* cursus)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;
            MundusSolum* solum;

    si (!cursus->saltus_pendet)
    {
        redde;
    }
    cursus->quadra_quieta = ZEPHYRUM;
    solum = cursus->tesserae && !cursus->scaena
        ? terrenum_tesserae_solum(cursus->tesserae) : NIHIL;
    si (   solum
        && mundus_solum_genus(solum, cursus->saltus_x,
               cursus->saltus_z) != MUNDUS_SOLUM_NIHIL)
    {
        f32 gyrus       = m->oculi_gyrus;
        f32 inclinatio  = m->oculi_inclinatio;

        cursus->saltus_fractus = !mundus_latus_locum_dare(m,
            terrenum_tesserae_locus_vacuus(cursus->tesserae), solum,
            cursus->saltus_x, cursus->saltus_z);
        _oculum_ponere(cursus, gyrus, VERUM, inclinatio);
        cursus->saltus_pendet = FALSUM;
        redde;
    }
    si (   !solum
        || _nunc(cursus) - cursus->saltus_initium > SALTUS_MORA_MAXIMA)
    {
        cursus->saltus_pendet   = FALSUM;
        cursus->saltus_fractus  = VERUM;
    }
}

/* IUSSUM portus perficere (-rogationes II): ludum currentem mutat,
 * per positores eosdem quibus optiones initii utuntur. Responsum
 * (aut causa recusationis) in @r */
interior vacuum
_iussum_perficere (
                      Cursus* cursus,
    constans AmbulatorIussum* iussum,
                   character* r)
{
    MundusLatusMontatio* m = &cursus->ambulator.latus;

    si (iussum->error)
    {
        strcpy(r, iussum->error);
        redde;
    }
    si (!cursus->iussa_licent)
    {
        strcpy(r, "error: iussa non licent (ambulator cum"
            " -rogationes 2 incipiendus)\n");
        redde;
    }
    si (!cursus->tesserae || cursus->scaena || mundus_latus_intus(m))
    {
        strcpy(r, "error: iussa in solo sine fine tantum valent\n");
        redde;
    }
    commutatio (iussum->genus)
    {
    casus AMBULATOR_IUSSUM_IRE:
        /* tesserae circa metam per quadra struuntur (opera
         * operariorum): persona ponitur cum adsunt. Rogatio 'status'
         * 'saltus 0' dat cum factum est */
        cursus->saltus_x        = iussum->numeri[ZEPHYRUM];
        cursus->saltus_z        = iussum->numeri[I];
        cursus->saltus_initium  = _nunc(cursus);
        cursus->saltus_pendet   = VERUM;
        cursus->saltus_fractus  = FALSUM;
        cursus->quadra_quieta   = ZEPHYRUM;
        sprintf(r, "saltus ad %.2f %.2f coeptus\n",
            (duplex)cursus->saltus_x, (duplex)cursus->saltus_z);
        frange;
    casus AMBULATOR_IUSSUM_SPECTARE:
        _oculum_ponere(cursus, iussum->numeri[ZEPHYRUM],
            iussum->numerorum > I, iussum->numeri[I]);
        sprintf(r, "gyrus_oculi %.3f\ninclinatio_oculi %.3f\n",
            (duplex)m->oculi_gyrus, (duplex)m->oculi_inclinatio);
        frange;
    casus AMBULATOR_IUSSUM_HORA:
        _horam_ponere(cursus, iussum->numeri[ZEPHYRUM]);
        ambulator_pingendum_ponere(&cursus->ambulator);
        sprintf(r, "hora %.2f\n", (duplex)cursus->hora);
        frange;
    casus AMBULATOR_IUSSUM_TEMPUS_ANNI:
        _tempus_anni_ponere(cursus, (i32)iussum->numeri[ZEPHYRUM]);
        cursus->quadra_quieta = ZEPHYRUM;
        ambulator_pingendum_ponere(&cursus->ambulator);
        sprintf(r, "tempus_anni %u\n",
            (insignatus integer)cursus->tempus_anni);
        frange;
    casus AMBULATOR_IUSSUM_AURA:
        _auram_cogere(cursus, (s32)iussum->numeri[ZEPHYRUM],
            iussum->numerorum > I && iussum->numeri[I] > 0.5f);
        sprintf(r, "aura %s%s\n", cursus->aura_coacta
            ? aura_generis_titulus((s32)iussum->numeri[ZEPHYRUM])
            : "ex semine", cursus->aura_coacta
            ? (cursus->aura_fluit ? " (lente)" : " (statim)") : "");
        frange;
    casus AMBULATOR_IUSSUM_NUBES:
        cursus->nubes_coactae = iussum->numeri[ZEPHYRUM] < 0.0f
            ? -1.0f : iussum->numeri[ZEPHYRUM] / 100.0f;
        ambulator_pingendum_ponere(&cursus->ambulator);
        sprintf(r, "nubes_coactae %.2f\n",
            (duplex)cursus->nubes_coactae);
        frange;
    ordinarius:
        strcpy(r, "error: iussum ignotum\n");
        frange;
    }
}

/* visus praesens ut optiones initii (rogatio 'mandatum'): linea
 * 'initium' mandatum est quo hic ambulator coepit, linea 'visus'
 * optiones quae locum, oculum, horam, tempus anni et auram praesentem
 * reddunt. Posteriores priores vincunt: ambulator alter cum
 * utrisque, visu post initium, idem videt */
interior vacuum
_mandatum_scribere (
    constans Cursus* cursus,
          character* r)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
                  AmbulatorVisus  v;
                             s32  usus;
                         integer  k;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.semen        = (s64)cursus->aurae_semen;
    v.x            = m->corpus.x;
    v.z            = m->corpus.z;
    v.gyrus        = m->oculi_gyrus;
    v.inclinatio   = m->oculi_inclinatio;
    v.horologium   = cursus->horologium;
    v.hora         = cursus->hora;
    v.tempus_anni  = (s32)cursus->tempus_anni;
    v.aura_valet   = cursus->aura_valet;
    v.aura         = cursus->aura.genus;
    v.nubes        = cursus->nubes_coactae >= 0.0f
        ? cursus->nubes_coactae : cursus->aura.status.nubes;
    usus = sprintf(r, "initium:");
    per (k = I; k < cursus->argumentorum
        && usus < ROGATIONUM_RESPONSUM - DCC; k++)
    {
        /* argumentum cum spatio (-ficta) inter signa citationis */
        usus += sprintf(r + usus, strchr(cursus->argumenta[k], ' ')
            ? " \"%.300s\"" : " %.300s", cursus->argumenta[k]);
    }
    usus += sprintf(r + usus, "\nvisus: ");
    usus += ambulator_visus_scribere(&v, r + usus,
        ROGATIONUM_RESPONSUM - usus - II);
    strcpy(r + usus, "\n");
}

/* ROGATIONES: semel per quadrum; si alius processus lineam misit,
 * responsum textuale datur. Verba rogantia LEGUNT tantum (imago
 * plagulam scribit, ludum non mutat); IUSSA (ambulator_iussum.h)
 * ludum mutant et solum cum -rogationes II accipiuntur */
interior vacuum
_rogationes_curare (
    Cursus* cursus)
{
    hic_manens constans character* constans TEMPORA[IV] = {
        "ver", "aestas", "autumnus", "hiems" };
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
                       character  linea[AUSCULTATOR_LINEA_MAXIMA];
                       character  r[ROGATIONUM_RESPONSUM];
                 AmbulatorIussum  iussum;
                             s32  usus = ZEPHYRUM;

    si (   !cursus->auscultator
        || !auscultator_rogatum(cursus->auscultator, linea,
               AUSCULTATOR_LINEA_MAXIMA))
    {
        redde;
    }
    r[ZEPHYRUM] = '\0';
    si (ambulator_iussum_legere(linea, &iussum))
    {
        _iussum_perficere(cursus, &iussum, r);
    }
    alioquin si (strcmp(linea, "locus") == ZEPHYRUM)
    {
        sprintf(r, "locus %.2f %.2f %.2f\ngyrus_oculi %.3f\n"
            "inclinatio_oculi %.3f\n",
            (duplex)m->corpus.x, (duplex)m->corpus.y,
            (duplex)m->corpus.z, (duplex)m->oculi_gyrus,
            (duplex)m->oculi_inclinatio);
    }
    alioquin si (strcmp(linea, "mandatum") == ZEPHYRUM)
    {
        si (!cursus->tesserae || cursus->scaena)
        {
            sprintf(r, "error: mandatum in solo sine fine tantum"
                " valet\n");
        }
        alioquin
        {
            _mandatum_scribere(cursus, r);
        }
    }
    alioquin si (strcmp(linea, "status") == ZEPHYRUM)
    {
        duplex numerus = cursus->quadra > ZEPHYRUM
            ? (duplex)cursus->quadra : 1.0;

        /* sine horologio lux ordinaria est: hora nihil valet */
        usus = sprintf(r, "horologium %d\nhora %.2f\ndies %d\n"
            "tempus_anni %u %s\nquadra %u\nquadrum_medium_ms %.2f\n",
            cursus->horologium ? I : ZEPHYRUM,
            (duplex)cursus->hora, (integer)cursus->dies_acti,
            (insignatus integer)cursus->tempus_anni,
            TEMPORA[cursus->tempus_anni % IV],
            (insignatus integer)cursus->quadra,
            (duplex)cursus->ms_pictionis / numerus);
        usus += sprintf(r + usus, "iussa %d\nopera_pendentia %d\n"
            "quadra_quieta %u\nsaltus %d\nsaltus_fractus %d\n",
            cursus->iussa_licent ? I : ZEPHYRUM,
            (integer)_opera_pendentia(cursus),
            (insignatus integer)cursus->quadra_quieta,
            cursus->saltus_pendet ? I : ZEPHYRUM,
            cursus->saltus_fractus ? I : ZEPHYRUM);
        si (cursus->aura_valet)
        {
            sprintf(r + usus,
                "aura %s\nnubes %.2f\npraecipitatio %.2f\n"
                "umor %.2f\nventus_factor %.2f\n",
                aura_generis_titulus(cursus->aura.genus),
                (duplex)cursus->aura.status.nubes,
                (duplex)cursus->aura.status.praecipitatio,
                (duplex)cursus->aura.status.umor,
                (duplex)cursus->aura.status.ventus);
        }
    }
    alioquin si (strcmp(linea, "castella") == ZEPHYRUM)
    {
        s32 n = cursus->situs
            ? castella_situs_index_numerus(cursus->situs) : ZEPHYRUM;
        s32 k;

        usus = sprintf(r, "situs %d\n", (integer)n);
        per (k = ZEPHYRUM; k < n
            && usus < ROGATIONUM_RESPONSUM - CCLVI; k++)
        {
            constans CastellaSitusLocus* l =
                castella_situs_index_locus(cursus->situs, k);
            duplex d_x = (duplex)m->corpus.x - (duplex)l->situs.x;
            duplex d_z = (duplex)m->corpus.z - (duplex)l->situs.z;
            duplex distantia = sqrt(d_x * d_x + d_z * d_z);

            usus += sprintf(r + usus, "situs %s centrum %.0f %.0f"
                " radius %.0f aetas %d distantia %.0f%s%s\n",
                castella_genus_titulus(l->situs.genus),
                (duplex)l->situs.x, (duplex)l->situs.z,
                (duplex)l->forma.radius, (integer)l->situs.aetas,
                distantia, l->statuae ? " muri" : "",
                distantia <= (duplex)l->forma.radius ? " HIC" : "");
        }
    }
    alioquin si (strncmp(linea, "imago ", VI) == ZEPHYRUM)
    {
        character via[CXXVIII];

        si (!_imaginis_titulus_valet(linea + VI))
        {
            sprintf(r, "error: nomen imaginis (litterae, numeri, _ - ."
                " tantum; .png in fine)\n");
        }
        alioquin
        {
            sprintf(via, "%s/%s", ROGATIONUM_DIRECTORIUM, linea + VI);
            (vacuum)filum_directorium_creare_si_necesse(
                ROGATIONUM_DIRECTORIUM);
            /* quadrum denuo sine praesentatione, ut ad finem cursus */
            si (   (!cursus->pictrix || _per_machinam_pingere(cursus))
                && _imaginem_scribere(cursus, via))
            {
                sprintf(r, "imago %s\n", via);
            }
            alioquin
            {
                sprintf(r, "error: imago scribi non potuit\n");
            }
        }
    }
    alioquin si (!ambulator_constitutionem_rogare(
                     &cursus->constitutio, linea, r,
                     ROGATIONUM_RESPONSUM))
    {
        sprintf(r, "error: verbum ignotum\nverba: locus, status,"
            " castella, mandatum, imago NOMEN.png, valores"
            " [PRAEFIXUM], valor NOMEN, explica NOMEN\niussa (cum"
            " -rogationes 2): i X Z, specta G [I], hora H,"
            " tempus-anni N, aura N [1], nubes N\n");
    }
    auscultator_respondere(cursus->auscultator, r);
}

/* status tabellae et locus personae in plagulam */
interior vacuum
_statum_scribere (
    Cursus* cursus)
{
    character textus[STATUS_CAPACITAS];
          i32 n = genitor_tabella_scribere(&cursus->tabella, textus,
              STATUS_CAPACITAS - C);

    si (n == ZEPHYRUM)
    {
        redde;
    }
    sprintf(textus + n,
        "mundus %.200s\nlocus %.2f %.2f\nelectum %.47s\n",
        cursus->plagula_valet ? cursus->plagulae_via : "(ordinarius)",
        (duplex)cursus->ambulator.latus.corpus.x,
        (duplex)cursus->ambulator.latus.corpus.z,
        cursus->electum_recens[ZEPHYRUM] ? cursus->electum_recens
            : "(nullum)");
    (vacuum)filum_directorium_creare_si_necesse(STATUS_DIRECTORIUM);
    (vacuum)filum_scribere_literis(STATUS_VIA, textus);
}

/* statuae scaenae ex machina solvere et scaenam delere */
interior vacuum
_scaenam_solvere (
    Cursus* cursus)
{
    constans Statua* statuae[GENITOR_SCAENA_REGULAE_MAXIMAE
        * GENITOR_SCAENA_FORMAE_MAXIMAE + I];
                i32 n;
                i32 k;

    si (!cursus->scaena)
    {
        redde;
    }
    n = genitor_scaena_statuas(cursus->scaena, statuae,
        GENITOR_SCAENA_REGULAE_MAXIMAE * GENITOR_SCAENA_FORMAE_MAXIMAE
            + I);
    per (k = ZEPHYRUM; k < n && cursus->sp; k++)
    {
        statua_pictrix_dimittere(cursus->sp, statuae[k]);
    }
    piscina_destruere(cursus->scaenae_piscina);
    cursus->scaenae_piscina  = NIHIL;
    cursus->scaena           = NIHIL;
}

/*
 * mundum probationis aperire: genitoris @g, ex plagula @via (NIHIL:
 * dispositio ordinaria). Persona in loco libero eius ponitur. Ex solo
 * generato veniens locum suum servat (_scaenam_relinquere eo redit).
 * FALSUM: nihil mutatum (causa notata)
 */
interior b32
_scaenam_aperire (
                Cursus* cursus,
      constans Genitor* g,
    constans character* via)
{
    GenitorScaenaDescriptio  d;
                    Piscina* piscina;
              GenitorScaena* nova;
                MundusSolum  solum;
                        b32  ex_plagula = FALSUM;

    si (!g)
    {
        redde FALSUM;
    }
    si (via)
    {
        GenitorScaenaPlagula  lecta;
                     Piscina* lectionis = piscina_generare_dynamicum(
                         "ambulator_plagula",
                         (memoriae_index)PLAGULAE_PISCINA);
                         b32 bene = FALSUM;

        si (lectionis)
        {
            bene = genitor_scaena_plagula_legere(filum_legere_totum(
                via, lectionis), lectionis, genitor_electa_quaerere,
                NIHIL, &lecta);
            piscina_destruere(lectionis);
        }
        si (!bene)
        {
            character linea[CD];

            sprintf(linea, "plagula recusata: %.120s: %.200s", via,
                lectionis ? lecta.causa : "memoria");
            _notare(cursus, linea);
            fprintf(stderr, "ambulator: %s\n", linea);
            _notam_monstrare(cursus, "recipe refused",
                strrchr(via, '/') ? strrchr(via, '/') + I : via,
                lectionis ? lecta.causa : "no memory");
            redde FALSUM;
        }
        cursus->plagula  = lecta;
        ex_plagula       = VERUM;
    }
    si (cursus->tabella.genitor != g)
    {
        genitor_tabella_initiare(&cursus->tabella, g, NIHIL);
    }
    cursus->plagula_valet = ex_plagula;
    sprintf(cursus->plagulae_via, "%.*s", PLAGULAE_VIA_MAXIMA - I,
        via ? via : "");
    si (ex_plagula)
    {
        /* tempus anni plagulae tabellam init; lusor inde mutat */
        cursus->tabella.petitio.tempus_anni
            = cursus->plagula.descriptio.tempus_anni;
    }
    cursus->tabella.versio++;
    _scaenam_describere(cursus, &d);
    piscina = piscina_generare_dynamicum("ambulator_scaena",
        (memoriae_index)SCAENAE_PISCINA);
    nova = piscina ? genitor_scaena_struere(&d, piscina) : NIHIL;
    memset(&solum, ZEPHYRUM, magnitudo(solum));
    si (   !nova
        || !genitor_scaena_solum_transcribere(nova, &solum,
            cursus->piscina))
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde FALSUM;
    }
    si (!cursus->scaena && cursus->tesserae)
    {
        cursus->reditus_x      = cursus->ambulator.latus.corpus.x;
        cursus->reditus_z      = cursus->ambulator.latus.corpus.z;
        cursus->reditus_valet  = cursus->ambulator.latus.positum;
    }
    _scaenam_solvere(cursus);
    cursus->scaenae_piscina  = piscina;
    cursus->scaena           = nova;
    cursus->scaenae_versio   = cursus->tabella.versio;
    /* latus tabulam gressus STABILEM et locum vacuum tenet: scaena
     * ipsa cum parametris mutatis denuo struitur */
    cursus->scaenae_solum    = solum;
    si (!cursus->locus_vacuus)
    {
        cursus->locus_vacuus = genitor_scaena_locus_vacuus(
            cursus->piscina);
    }
    mundus_latus_pictorem_superiorem_ponere(&cursus->ambulator.latus,
        _tabellam_pingere, cursus);
    mundus_latus_solum_procul_ponere(&cursus->ambulator.latus, NIHIL,
        NIHIL);
    si (!mundus_latus_locum_dare(&cursus->ambulator.latus,
        cursus->locus_vacuus, &cursus->scaenae_solum, d.vacuum_x,
        d.vacuum_z))
    {
        redde FALSUM;
    }
    _statum_scribere(cursus);
    redde VERUM;
}

/* ex mundo probationis in mundum redire: solum generatum (in loco
 * unde ventum est) aut locus voluminis */
interior vacuum
_scaenam_relinquere (
    Cursus* cursus)
{
    si (!cursus->scaena)
    {
        redde;
    }
    _scaenam_solvere(cursus);
    genitor_tabella_initiare(&cursus->tabella, NIHIL, NIHIL);
    cursus->plagula_valet = FALSUM;
    si (cursus->tesserae)
    {
        f32 x = cursus->reditus_valet ? cursus->reditus_x
            : TERRENI_INITIUM;
        f32 z = cursus->reditus_valet ? cursus->reditus_z
            : TERRENI_INITIUM;

        (vacuum)_ad_locum_ponere(cursus, x, z);
        redde;
    }
    mundus_latus_locum_reddere(&cursus->ambulator.latus);
}

/* scaena probationis ab initio (-genitor): tabella ex optionibus (et
 * ex statu ultimo si -resumere), dispositio ordinaria */
interior b32
_scaenam_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    constans Genitor* g = genitores_invenire(optiones->genitor);
      GenitorPetitio  petitio;

    si (!g)
    {
        fprintf(stderr, "ambulator: genitor ignotus: %s\n",
            optiones->genitor);
        redde FALSUM;
    }
    genitor_petitio_ordinaria(g, &petitio);
    petitio.semen        = (i32)optiones->semen;
    petitio.tempus_anni  = (f32)optiones->tempus;
    genitor_tabella_initiare(&cursus->tabella, g, &petitio);
    si (optiones->resumere)
    {
        chorda status = filum_legere_totum(STATUS_VIA, cursus->piscina);

        si (status.mensura > ZEPHYRUM)
        {
            (vacuum)genitor_tabella_legere(&cursus->tabella,
                chorda_ut_cstr(status, cursus->piscina));
        }
    }
    si (optiones->mundus)
    {
        character via[PLAGULAE_VIA_MAXIMA];

        sprintf(via, "genitores/%.40s/mundi/%.60s.stml", g->titulus,
            optiones->mundus);
        redde _scaenam_aperire(cursus, g, via);
    }
    redde _scaenam_aperire(cursus, g, NIHIL);
}

/* plagulae projecti (genitores/TITULUS/mundi, .stml) ordine tituli
 * fili; titulus cuiusque ex plagula ipsa */
interior vacuum
_mundos_legere (
             Cursus* cursus,
    constans Genitor* g)
{
                 Piscina* piscina = piscina_generare_dynamicum(
                     "ambulator_mundi",
                     (memoriae_index)PLAGULAE_PISCINA);
     DirectoriumIterator* iter;
    DirectoriumIntroitus* introitus;
               character  directorium[PLAGULAE_VIA_MAXIMA];
                     i32  k;
                     i32  j;

    cursus->mundorum = ZEPHYRUM;
    si (!piscina)
    {
        redde;
    }
    sprintf(directorium, "genitores/%.40s/mundi", g->titulus);
    iter = directorium_iterator_aperire(directorium, piscina);
    dum (   iter && (introitus = directorium_iterator_proximum(iter))
        != NIHIL)
    {
        chorda t = introitus->titulus;

        si (   cursus->mundorum >= MUNDI_MAXIMI
            || introitus->genus != INTROITUS_FILUM
            || t.mensura < VI || t.mensura > LX
            || memcmp(t.datum + t.mensura - V, ".stml", V) != ZEPHYRUM)
        {
            perge;
        }
        sprintf(cursus->mundi_viae[cursus->mundorum++], "%s/%.*s",
            directorium, (integer)t.mensura,
            (constans character*)t.datum);
    }
    si (iter)
    {
        directorium_iterator_claudere(iter);
    }
    /* ordo stabilis (iterator ordinem non promittit) */
    per (k = I; k < cursus->mundorum; k++)
    {
        per (j = k; j > ZEPHYRUM && strcmp(cursus->mundi_viae[j - I],
            cursus->mundi_viae[j]) > ZEPHYRUM; j--)
        {
            character via[PLAGULAE_VIA_MAXIMA];

            strcpy(via, cursus->mundi_viae[j]);
            strcpy(cursus->mundi_viae[j], cursus->mundi_viae[j - I]);
            strcpy(cursus->mundi_viae[j - I], via);
        }
    }
    per (k = ZEPHYRUM; k < cursus->mundorum; k++)
    {
        GenitorScaenaPlagula p;

        si (genitor_scaena_plagula_legere(filum_legere_totum(
            cursus->mundi_viae[k], piscina), piscina,
            genitor_electa_quaerere, NIHIL, &p))
        {
            sprintf(cursus->mundi_tituli[k], "%.36s", p.titulus);
        }
        alioquin
        {
            sprintf(cursus->mundi_tituli[k], "(unreadable) %.22s",
                strrchr(cursus->mundi_viae[k], '/') + I);
        }
    }
    piscina_destruere(piscina);
}

/* indicem gradus dati implere: 0 projecta, I projectum electum */
interior vacuum
_indicem_implere (
    Cursus* cursus,
       i32  gradus)
{
    character linea[LXXX];
          i32 k;

    cursus->indicis_gradus = gradus;
    si (gradus == ZEPHYRUM)
    {
        genitor_index_vacare(&cursus->index, "projects");
        per (k = ZEPHYRUM; k < genitores_numerus(); k++)
        {
            (vacuum)genitor_index_addere(&cursus->index,
                genitores_index(k)->descriptio);
        }
        si (cursus->scaena)
        {
            (vacuum)genitor_index_addere(&cursus->index,
                "back to the world");
        }
        redde;
    }
    {
        constans Genitor* g =
            genitores_index(cursus->indicis_projectum);

        genitor_index_vacare(&cursus->index, g->descriptio);
        (vacuum)genitor_index_addere(&cursus->index, "parameters");
        _mundos_legere(cursus, g);
        per (k = ZEPHYRUM; k < cursus->mundorum; k++)
        {
            sprintf(linea, "world: %.36s", cursus->mundi_tituli[k]);
            (vacuum)genitor_index_addere(&cursus->index, linea);
        }
        cursus->electorum = genitor_electa_enumerare(NIHIL, g,
            cursus->electa, ELECTA_MAXIMA);
        si (cursus->electorum > GENITOR_INDEX_ORDINES - III
            - cursus->mundorum)
        {
            cursus->electorum = GENITOR_INDEX_ORDINES - III
                - cursus->mundorum;
        }
        per (k = ZEPHYRUM; k < cursus->electorum; k++)
        {
            sprintf(linea, cursus->electa[k].valet
                ? "favourite: %.28s" : "(unreadable) %.26s",
                cursus->electa[k].valet ? cursus->electa[k].titulus
                    : cursus->electa[k].clavis);
            (vacuum)genitor_index_addere(&cursus->index, linea);
        }
        (vacuum)genitor_index_addere(&cursus->index, "back");
        si (cursus->scaena)
        {
            (vacuum)genitor_index_addere(&cursus->index,
                "back to the world");
        }
    }
}

/* index genitoris in registro, aut 0 */
interior i32
_projectum_genitoris (
    constans Genitor* g)
{
    i32 k;

    per (k = ZEPHYRUM; k < genitores_numerus(); k++)
    {
        si (genitores_index(k) == g)
        {
            redde k;
        }
    }
    redde ZEPHYRUM;
}

/* ordo indicis electus actus */
/* statum tabellae ut electum novum servare, et notam monstrare */
interior vacuum
_electum_servare (
    Cursus* cursus)
{
    constans GenitorTabella* t = &cursus->tabella;
             GenitorElectum  e;
                  character  clavis[GENITOR_ELECTA_CLAVIS];
                  character  linea[CLX];

    si (   !genitor_electum_componere(&e, "", t->genitor, &t->petitio,
            t->dispersiones)
        || !genitor_electa_servare(NIHIL, &e, clavis))
    {
        _notam_monstrare(cursus, "not saved",
            "could not write the favourite file", NIHIL);
        redde;
    }
    strcpy(cursus->electum_recens, clavis);
    sprintf(linea, "genitores/%.40s/electa/%.47s.stml",
        t->genitor->titulus, clavis);
    _notam_monstrare(cursus, "saved", e.titulus, linea);
    _statum_scribere(cursus);
}

/* electum in tabellam sumere; mundus projecti aperitur si nondum
 * apertus (mundus apertus eiusdem genitoris manet) */
interior vacuum
_electum_aperire (
                Cursus* cursus,
      constans Genitor* g,
    constans character* clavis)
{
    GenitorElectum e;
         character causa[GENITOR_LECTIO_CAUSA];

    si (!genitor_electa_legere(NIHIL, g, clavis, &e, causa))
    {
        _notam_monstrare(cursus, "favourite refused", clavis, causa);
        redde;
    }
    si (   !(cursus->scaena && cursus->tabella.genitor == g)
        && !_scaenam_aperire(cursus, g, NIHIL))
    {
        redde;
    }
    (vacuum)genitor_tabella_statum_ponere(&cursus->tabella, &e.petitio,
        e.dispersiones);
    strcpy(cursus->electum_recens, clavis);
    cursus->index.apertus   = FALSUM;
    cursus->tabella.aperta  = VERUM;
}

interior vacuum
_indicem_agere (
    Cursus* cursus)
{
    s32 ordo = cursus->index.electus;

    si (cursus->indicis_gradus == ZEPHYRUM)
    {
        si (ordo < (s32)genitores_numerus())
        {
            cursus->indicis_projectum = (i32)ordo;
            _indicem_implere(cursus, I);
            redde;
        }
        _scaenam_relinquere(cursus);
        cursus->index.apertus = FALSUM;
        redde;
    }
    {
        constans Genitor* g =
            genitores_index(cursus->indicis_projectum);

        si (ordo == ZEPHYRUM)
        {
            /* parametra: mundus projecti, si nondum apertus */
            si (   (cursus->scaena && cursus->tabella.genitor == g)
                || _scaenam_aperire(cursus, g, NIHIL))
            {
                cursus->index.apertus   = FALSUM;
                cursus->tabella.aperta  = VERUM;
            }
            redde;
        }
        si (ordo <= (s32)cursus->mundorum)
        {
            si (_scaenam_aperire(cursus, g,
                cursus->mundi_viae[ordo - I]))
            {
                cursus->index.apertus = FALSUM;
            }
            redde;
        }
        si (ordo <= (s32)(cursus->mundorum + cursus->electorum))
        {
            _electum_aperire(cursus, g,
                cursus->electa[ordo - I
                    - (s32)cursus->mundorum].clavis);
            redde;
        }
        si (ordo == (s32)(cursus->mundorum + cursus->electorum) + I)
        {
            _indicem_implere(cursus, ZEPHYRUM);
            redde;
        }
        /* ultimus: ex mundo probationis in mundum redit */
        _scaenam_relinquere(cursus);
        cursus->index.apertus = FALSUM;
    }
}

/* bulla selectionis aut Tab: quod apertum est claudit; aliter
 * tabellam (in mundo probationis) aut indicem projectorum aperit */
interior vacuum
_tabulas_commutare (
    Cursus* cursus)
{
    cursus->tabellae_gradus = ZEPHYRUM;
    si (cursus->tabella.aperta || cursus->index.apertus)
    {
        cursus->tabella.aperta  = FALSUM;
        cursus->index.apertus   = FALSUM;
        redde;
    }
    si (cursus->scaena)
    {
        cursus->tabella.aperta = VERUM;
        redde;
    }
    cursus->index.apertus = VERUM;
    _indicem_implere(cursus, ZEPHYRUM);
}

/* B aut Backspace in indice: gradus prior, aut clausura */
interior vacuum
_indicem_redire (
    Cursus* cursus)
{
    si (cursus->indicis_gradus > ZEPHYRUM)
    {
        _indicem_implere(cursus, ZEPHYRUM);
        redde;
    }
    cursus->index.apertus = FALSUM;
}

/* B in tabella: ad indicem projecti eius */
interior vacuum
_tabellam_relinquere (
    Cursus* cursus)
{
    cursus->tabella.aperta   = FALSUM;
    cursus->tabellae_gradus  = ZEPHYRUM;
    cursus->indicis_projectum  = _projectum_genitoris(
        cursus->tabella.genitor);
    cursus->index.apertus      = VERUM;
    _indicem_implere(cursus, I);
}

/* scaena restructa rem sub persona ponere potest: persona tunc in
 * locum proximum ubi stare licet movetur */
interior vacuum
_personam_liberare (
    Cursus* cursus)
{
    MundusLatusMontatio* m       = &cursus->ambulator.latus;
                    f32  x       = m->corpus.x;
                    f32  z       = m->corpus.z;
                    f32  radius  = m->corpus.radius;
                    i32  anulus;
                    i32  k;

    si (   !m->positum
        || mundus_solum_stare(&cursus->scaenae_solum, x, z, radius))
    {
        redde;
    }
    per (anulus = I; anulus <= XVI; anulus++)
    {
        per (k = ZEPHYRUM; k < XVI; k++)
        {
            f32 angulus = (f32)k * (6.2831853f / 16.0f);
            f32 novus_x = x
                + (f32)cos((duplex)angulus) * (f32)anulus * 0.75f;
            f32 novus_z = z
                + (f32)sin((duplex)angulus) * (f32)anulus * 0.75f;

            si (mundus_solum_stare(&cursus->scaenae_solum, novus_x,
                novus_z, radius))
            {
                (vacuum)mundus_latus_locum_dare(m, cursus->locus_vacuus,
                    &cursus->scaenae_solum, novus_x, novus_z);
                redde;
            }
        }
    }
}

/* petitio tabellae mutata: scaena nova in piscina nova; vetus ex
 * machina solvitur et perit. VERUM si restructa */
interior b32
_scaenam_denuo_struere (
    Cursus* cursus)
{
    GenitorScaenaDescriptio  d;
            constans Statua* statuae[GENITOR_SCAENA_REGULAE_MAXIMAE
                * GENITOR_SCAENA_FORMAE_MAXIMAE + I];
                    Piscina* piscina;
              GenitorScaena* nova;
                        i32  n;
                        i32  k;

    si (   !cursus->scaena
        || cursus->tabella.versio == cursus->scaenae_versio)
    {
        redde FALSUM;
    }
    cursus->scaenae_versio = cursus->tabella.versio;
    _scaenam_describere(cursus, &d);
    piscina = piscina_generare_dynamicum("ambulator_scaena",
        (memoriae_index)SCAENAE_PISCINA);
    nova = piscina ? genitor_scaena_struere(&d, piscina) : NIHIL;
    si (   !nova
        || !genitor_scaena_solum_transcribere(nova,
            &cursus->scaenae_solum, NIHIL))
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde FALSUM;
    }
    n = genitor_scaena_statuas(cursus->scaena, statuae,
        GENITOR_SCAENA_REGULAE_MAXIMAE * GENITOR_SCAENA_FORMAE_MAXIMAE
            + I);
    per (k = ZEPHYRUM; k < n && cursus->sp; k++)
    {
        statua_pictrix_dimittere(cursus->sp, statuae[k]);
    }
    piscina_destruere(cursus->scaenae_piscina);
    cursus->scaenae_piscina  = piscina;
    cursus->scaena           = nova;
    _personam_liberare(cursus);
    _statum_scribere(cursus);
    redde VERUM;
}

/* quoque quadro: crux tenta valorem iterat; petitio mutata scaenam
 * restruit. VERUM si quid pingendum */
interior b32
_tabellam_curare (
    Cursus* cursus)
{
    s64 nunc    = _nunc(cursus);
    b32 mutata  = FALSUM;

    si (   cursus->nota.apertus
        && nunc - cursus->notae_ms >= (s64)NOTAE_MORA)
    {
        cursus->nota.apertus = FALSUM;
        ambulator_pingendum_ponere(&cursus->ambulator);
        mutata = VERUM;
    }
    si (!cursus->scaena)
    {
        redde mutata;
    }
    si (   cursus->tabella.aperta && cursus->tabellae_gradus != ZEPHYRUM
        && nunc - cursus->tabellae_ms
            >= (cursus->tabellae_iterat ? (s64)TABELLAE_ITERATIO
                : (s64)TABELLAE_MORA))
    {
        cursus->tabellae_iterat  = VERUM;
        cursus->tabellae_ms      = nunc;
        si (cursus->tabellae_dispersio
            ? genitor_tabella_dispersionem_mutare(&cursus->tabella,
                cursus->tabellae_gradus)
            : genitor_tabella_mutare(&cursus->tabella,
                cursus->tabellae_gradus))
        {
            ambulator_pingendum_ponere(&cursus->ambulator);
        }
    }
    redde _scaenam_denuo_struere(cursus) || mutata;
}

/* bullae modo pressae dum tabella aperta est; aut bulla selectionis
 * quae eam aperit et claudit. VERUM: notitia consumpta (ambulator
 * eam vacuam accipit: persona stat) */
interior b32
_tabellam_moderari (
                       Cursus* cursus,
    constans ModeramenNotitia* notitia)
{
    GenitorTabella* t = &cursus->tabella;
               i32  bullae;
               i32  pressae;

    si (notitia->genus != MODERAMEN_NOTITIA_MUTATA)
    {
        redde FALSUM;
    }
    bullae                  = notitia->lectio.bullae;
    pressae                 = bullae & ~cursus->bullae_priores;
    cursus->bullae_priores  = bullae;
    si (pressae & ((i32)I << MODERAMEN_BULLA_SELECTIO))
    {
        _tabulas_commutare(cursus);
        ambulator_pingendum_ponere(&cursus->ambulator);
        redde VERUM;
    }
    si (cursus->index.apertus)
    {
        si (pressae & ((i32)I << MODERAMEN_BULLA_CRUX_SURSUM))
        {
            genitor_index_movere(&cursus->index, -I);
        }
        si (pressae & ((i32)I << MODERAMEN_BULLA_CRUX_DEORSUM))
        {
            genitor_index_movere(&cursus->index, I);
        }
        si (pressae & ((i32)I << MODERAMEN_BULLA_INFERA))
        {
            _indicem_agere(cursus);
        }
        alioquin si (pressae & ((i32)I << MODERAMEN_BULLA_DEXTRA))
        {
            _indicem_redire(cursus);
        }
        ambulator_pingendum_ponere(&cursus->ambulator);
        redde VERUM;
    }
    si (!t->aperta)
    {
        redde FALSUM;
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_DEXTRA))
    {
        _tabellam_relinquere(cursus);
        ambulator_pingendum_ponere(&cursus->ambulator);
        redde VERUM;
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_CRUX_SURSUM))
    {
        genitor_tabella_movere(t, -I);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_CRUX_DEORSUM))
    {
        genitor_tabella_movere(t, I);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_INFERA))
    {
        _electum_servare(cursus);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_SINISTRA))
    {
        (vacuum)genitor_tabella_semen_novare(t);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_SUPERA))
    {
        (vacuum)genitor_tabella_restituere(t);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_UMERUS_SINISTER))
    {
        si (!genitor_tabella_coetum_movere(t, -I))
        {
            (vacuum)genitor_tabella_tempus_movere(t, -I);
        }
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_UMERUS_DEXTER))
    {
        si (!genitor_tabella_coetum_movere(t, I))
        {
            (vacuum)genitor_tabella_tempus_movere(t, I);
        }
    }
    /* crux sinistra et dextra: semel statim, deinde tenta iterat */
    {
        s32 gradus = (bullae & ((i32)I << MODERAMEN_BULLA_CRUX_DEXTRA))
            ? I
            : (bullae & ((i32)I << MODERAMEN_BULLA_CRUX_SINISTRA))
                ? -I : ZEPHYRUM;

        si (gradus != cursus->tabellae_gradus)
        {
            cursus->tabellae_gradus  = gradus;
            cursus->tabellae_iterat  = FALSUM;
            cursus->tabellae_ms      = _nunc(cursus);
            cursus->tabellae_dispersio
                = notitia->lectio.trahens_sinister > TRAHENS_TENTUS;
            si (cursus->tabellae_dispersio)
            {
                (vacuum)genitor_tabella_dispersionem_mutare(t, gradus);
            }
            alioquin
            {
                (vacuum)genitor_tabella_mutare(t, gradus);
            }
        }
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* claves tabellae: Tab aperit et claudit; aperta sagittas, r,
 * Backspace, virgulam et punctum capit. VERUM si consumpta */
interior b32
_tabellam_clavis (
              Cursus* cursus,
    constans Eventus* e)
{
    GenitorTabella* t      = &cursus->tabella;
               s32  codex  = (s32)e->datum.clavis.codex;

    si (e->genus != EVENTUS_CLAVIS_DEPRESSUS)
    {
        redde FALSUM;
    }
    si (codex == EVENTUS_CODEX_TABULA)
    {
        _tabulas_commutare(cursus);
    }
    alioquin si (cursus->index.apertus)
    {
        si (codex == EVENTUS_CODEX_SAGITTA_SURSUM)
        {
            genitor_index_movere(&cursus->index, -I);
        }
        alioquin si (codex == EVENTUS_CODEX_SAGITTA_DEORSUM)
        {
            genitor_index_movere(&cursus->index, I);
        }
        alioquin si (codex == EVENTUS_CODEX_REDITUS)
        {
            _indicem_agere(cursus);
        }
        alioquin si (codex == EVENTUS_CODEX_RETRORSUM)
        {
            _indicem_redire(cursus);
        }
        alioquin si (codex == EVENTUS_CODEX_EFFUGIUM)
        {
            cursus->index.apertus = FALSUM;
        }
        /* index apertus claves omnes capit (persona stat) */
    }
    alioquin si (!t->aperta)
    {
        redde FALSUM;
    }
    alioquin si (codex == EVENTUS_CODEX_SAGITTA_SURSUM)
    {
        genitor_tabella_movere(t, -I);
    }
    alioquin si (codex == EVENTUS_CODEX_SAGITTA_DEORSUM)
    {
        genitor_tabella_movere(t, I);
    }
    alioquin si (codex == EVENTUS_CODEX_SAGITTA_SINISTRA)
    {
        (vacuum)genitor_tabella_mutare(t, -I);
    }
    alioquin si (codex == EVENTUS_CODEX_SAGITTA_DEXTRA)
    {
        (vacuum)genitor_tabella_mutare(t, I);
    }
    alioquin si (codex == EVENTUS_CODEX_UNCUS_SINISTER)
    {
        (vacuum)genitor_tabella_dispersionem_mutare(t, -I);
    }
    alioquin si (codex == EVENTUS_CODEX_UNCUS_DEXTER)
    {
        (vacuum)genitor_tabella_dispersionem_mutare(t, I);
    }
    alioquin si (codex == EVENTUS_CODEX_REDITUS)
    {
        _electum_servare(cursus);
    }
    alioquin si (codex == EVENTUS_CODEX_RETRORSUM)
    {
        (vacuum)genitor_tabella_restituere(t);
    }
    alioquin si (codex == EVENTUS_CODEX_EFFUGIUM)
    {
        _tabellam_relinquere(cursus);
    }
    alioquin si (codex == EVENTUS_CODEX_VIRGULA)
    {
        si (!genitor_tabella_coetum_movere(t, -I))
        {
            (vacuum)genitor_tabella_tempus_movere(t, -I);
        }
    }
    alioquin si (codex == EVENTUS_CODEX_PUNCTUM)
    {
        si (!genitor_tabella_coetum_movere(t, I))
        {
            (vacuum)genitor_tabella_tempus_movere(t, I);
        }
    }
    alioquin si (codex == EVENTUS_CODEX_LITTERAE + XVII)
    {
        /* r: semen novum */
        (vacuum)genitor_tabella_semen_novare(t);
    }
    alioquin
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(&cursus->ambulator);
    redde VERUM;
}

/* quoque quadro: tesserae circa personam; una summum struitur.
 * VERUM si qua structa (quadrum denuo pingendum) */
interior b32
_terrenum_curare (
    Cursus* cursus)
{
    constans MundusLatusMontatio* m = &cursus->ambulator.latus;
          TerrenumTesseraeNumeri  numeri;
                             i32  vestitae;
                             s64  nunc   = _nunc(cursus);
                             s64  ante;
                             s64  ms;
                             f32  x      = 0.0f;
                             f32  z      = 0.0f;
                             f32  motus  = 0.0f;
                             f32  gressus_x;
                             f32  gressus_z;

    si (   !cursus->tesserae || cursus->scaena
        || !mundus_latus_focus(m, &x, &z))
    {
        redde FALSUM;
    }
    terrenum_tesserae_numeri(cursus->tesserae, &numeri);
    vestitae  = numeri.vestitae;
    ante      = fenestra_tempus_ms();
    si (cursus->iter > ZEPHYRUM)
    {
        /* MENSURA: centrum tesserarum sine clavibus orientem versus
         * it; persona loco manet (tesserae struuntur, parantur,
         * pinguntur et dimittuntur ut in itinere vero) */
        si (cursus->iter_initium == ZEPHYRUM)
        {
            cursus->iter_initium = nunc;
        }
        motus = (f32)cursus->iter
            * (f32)(nunc - cursus->iter_initium) / 1000.0f;
        x += motus;
    }
    gressus_x = m->corpus.x + motus;
    gressus_z = m->corpus.z;
    si (cursus->saltus_pendet)
    {
        /* saltus iussus: omnia circa METAM struuntur; fenestra
         * gressus eo transit cum tesserae eius adsunt
         * (_saltum_curare personam tunc ponit) */
        x          = cursus->saltus_x;
        z          = cursus->saltus_z;
        gressus_x  = x;
        gressus_z  = z;
    }
    _situs_curare(cursus, x, z, gressus_x, gressus_z);
    si (cursus->longinqua)
    {
        /* terra longinqua circa focum; foramen eius: quadratum ubi
         * tesserae propinquae OMNES vivunt, una facie lata
         * contractum (ibi utraque pinguntur: nullus hiatus) */
        f32 ora = TERRENUM_LONGINQUA_LATUS
            / (f32)TERRENUM_LONGINQUA_FACIES;
        f32 meta[IV];
        s64 ms_l;

        _situs_longe_curare(cursus, x, z);
        (vacuum)terrenum_longinqua_curare(cursus->longinqua, x, z);
        memset(meta, ZEPHYRUM, magnitudo(meta));
        si (terrenum_tesserae_quadratum_vivum(cursus->tesserae, x, z,
            &meta[ZEPHYRUM], &meta[I], &meta[II], &meta[III]))
        {
            meta[ZEPHYRUM]  += ora;
            meta[I]         += ora;
            meta[II]        -= ora;
            meta[III]       -= ora;
        }
        si (cursus->transitus > 0.0f)
        {
            /* foramen lene: latera ad metam FORAMINIS_CELERITAS
             * unitatibus in secunda eunt; extra metam minus quam
             * tessera una (anulus servatus) manere licet */
            f32 secundae = (f32)(nunc - cursus->foraminis_tempus)
                / 1000.0f;

            si (secundae < 0.0f || secundae > 0.25f)
            {
                secundae = 0.25f;
            }
            terrenum_longinqua_foramen_lenire(cursus->foramen, meta,
                FORAMINIS_CELERITAS * secundae,
                TERRENUM_TESSERAE_LATUS - ora - 1.0f);
            cursus->foraminis_tempus = nunc;
        }
        alioquin
        {
            memcpy(cursus->foramen, meta, magnitudo(meta));
        }
        ms_l                   = fenestra_tempus_ms() - ante;
        cursus->ms_longinquae  += ms_l;
        si (ms_l > cursus->ms_longinquae_maximum)
        {
            cursus->ms_longinquae_maximum = ms_l;
        }
        ante = fenestra_tempus_ms();
    }
    /* pictura circa focum (tormentum: medium iactus), gressus circa
     * personam */
    si (terrenum_tesserae_curare_circa(cursus->tesserae, x, z,
        gressus_x, gressus_z, I) == ZEPHYRUM)
    {
        /* nulla tessera soli structa: fortasse moles rupis una */
        ms = fenestra_tempus_ms() - ante;
        terrenum_tesserae_numeri(cursus->tesserae, &numeri);
        si (numeri.vestitae == vestitae)
        {
            redde FALSUM;
        }
        cursus->ms_molium += ms;
        cursus->moles_structae++;
        si (ms > cursus->ms_molis_maximum)
        {
            cursus->ms_molis_maximum = ms;
        }
        redde VERUM;
    }
    ms                     = fenestra_tempus_ms() - ante;
    cursus->ms_tesserarum  += ms;
    cursus->tesserae_in_quadro++;
    si (ms > cursus->ms_tesserae_maximum)
    {
        cursus->ms_tesserae_maximum = ms;
    }
    redde VERUM;
}

interior vacuum
_terrenum_notare (
    Cursus* cursus)
{
    TerrenumTesseraeNumeri n;
                 character linea[CC];

    si (!cursus->tesserae)
    {
        redde;
    }
    terrenum_tesserae_numeri(cursus->tesserae, &n);
    sprintf(linea, "terrenum: tesserae vivae %u, structae %u,"
        " dimissae %u, fenestrae %u; structio inter quadra: %u,"
        " media %.2f ms, maxima %lu ms",
        (insignatus integer)n.vivae, (insignatus integer)n.structae,
        (insignatus integer)n.dimissae,
        (insignatus integer)n.fenestrae,
        (insignatus integer)cursus->tesserae_in_quadro,
        cursus->tesserae_in_quadro > ZEPHYRUM
            ? (duplex)cursus->ms_tesserarum
                / (duplex)cursus->tesserae_in_quadro : 0.0,
        (insignatus longus)cursus->ms_tesserae_maximum);
    _notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
    si (cursus->aura_valet)
    {
        imprimere("ambulator: aura: %s (%s), nubes %.2f,"
            " praecipitatio %.2f%s, umor %.2f, ventus x %.2f\n",
            aura_generis_titulus(cursus->aura.genus),
            cursus->aura_coacta ? "coacta" : "ex semine",
            (duplex)cursus->aura.status.nubes,
            (duplex)cursus->aura.status.praecipitatio,
            cursus->aura.nivalis ? " (nix)" : "",
            (duplex)cursus->aura.status.umor,
            (duplex)cursus->aura.status.ventus);
    }
    si (cursus->cadentia)
    {
        imprimere("ambulator: cadentia: nix %u, pluvia %u, folia %u,"
            " picta"
            " quadro ultimo %u, maxime %u ex %u, omissae %u\n",
            (insignatus integer)particulae_numerus_generis(
                cursus->cadentia, CADENS_NIX),
            (insignatus integer)particulae_numerus_generis(
                cursus->cadentia, CADENS_PLUVIA),
            (insignatus integer)(particulae_numerus(cursus->cadentia)
                - particulae_numerus_generis(cursus->cadentia,
                    CADENS_NIX)
                - particulae_numerus_generis(cursus->cadentia,
                    CADENS_PLUVIA)),
            (insignatus integer)cursus->cadentium_picta,
            (insignatus integer)cursus->cadentium_maxima,
            (insignatus integer)CADENTIA_MAXIMA,
            (insignatus integer)particulae_omissae(cursus->cadentia));
    }
    si (cursus->pulvis)
    {
        imprimere("ambulator: pulvis: particulae quadro ultimo %u,"
            " maxime %u ex %u, omissae %u\n",
            (insignatus integer)cursus->pulveris_picti,
            (insignatus integer)cursus->pulveris_maximi,
            (insignatus integer)PULVIS_MAXIMUS,
            (insignatus integer)particulae_omissae(cursus->pulvis));
    }
    si (cursus->oves)
    {
        i32 numerus = ZEPHYRUM;

        (vacuum)grex_animalia(cursus->oves, &numerus);
        imprimere("ambulator: oves: greges %u, animalia %u, picta"
            " quadro ultimo %u, maxime %u\n",
            (insignatus integer)grex_greges(cursus->oves),
            (insignatus integer)numerus,
            (insignatus integer)cursus->oves_pictae,
            (insignatus integer)cursus->oves_maximae);
        per (numerus = ZEPHYRUM;
            numerus < grex_greges(cursus->oves); numerus++)
        {
            f32 x = 0.0f;
            f32 z = 0.0f;

            (vacuum)grex_centrum(cursus->oves, numerus, &x, &z, NIHIL,
                NIHIL);
            imprimere("ambulator: oves: grex %u circa %.0f,%.0f\n",
                (insignatus integer)numerus, (f64)x, (f64)z);
        }
    }
    si (cursus->tesserae)
    {
        sprintf(linea, "index picturae: saxa maxime %u ex %u (tesserae"
            " plenae omiserunt %u), arbores maxime %u ex %u,"
            " pictiones ex %u",
            (insignatus integer)cursus->saxa_maxima,
            (insignatus integer)SAXA_LOCATA_MAXIMA,
            (insignatus integer)n.saxa_omissa,
            (insignatus integer)cursus->arbores_maximae,
            (insignatus integer)ARBORES_LOCATAE_MAXIMAE,
            (insignatus integer)PICTIONES_MAXIMAE);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
    si (cursus->tesserae)
    {
        sprintf(linea, "tempus anni: %u (0 ver .. 3 hiems), dies in"
            " eo %u ex %u", (insignatus integer)cursus->tempus_anni,
            (insignatus integer)cursus->dies_acti,
            (insignatus integer)cursus->tempus_dies);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
    si (cursus->sonus_apertus)
    {
        constans SonusLociLocus* l = &cursus->sonus_locus;
                            i32  k;

        imprimere("ambulator: sonus: locus ventus %.2f silva %.2f aqua"
            " %.2f saxetum %.2f frondes %.2f; voces singulae sonatae"
            " %u, omissae %u; apex"
            " summae %.3f, iussa tarda %u\n",
            (duplex)l->factores[SONUS_LOCI_VENTUS],
            (duplex)l->factores[SONUS_LOCI_SILVA],
            (duplex)l->factores[SONUS_LOCI_AQUA],
            (duplex)l->factores[SONUS_LOCI_SAXETUM],
            (duplex)l->factores[SONUS_LOCI_FRONDES],
            (insignatus integer)cursus->sonus_sonatae,
            (insignatus integer)cursus->sonus_vocatae,
            (duplex)cursus->sonus_apex,
            (insignatus integer)cursus->sonus_tarda);
        imprimere("ambulator: sonus: oves: voces %u in plagula; balatus"
            " sonati %u, procul aut taciti %u\n",
            (insignatus integer)cursus->sonus_ovium_numerus,
            (insignatus integer)cursus->sonus_ovium_sonati,
            (insignatus integer)cursus->sonus_ovium_procul);
        per (k = ZEPHYRUM; k < cursus->sonus_loci.numerus; k++)
        {
            si (!mixtura_ansa_nulla(cursus->sonus_ansae[k]))
            {
                imprimere("ambulator: sonus: %s lucrum %.3f (missum"
                    " %.3f)\n", cursus->sonus_loci.strata[k].titulus,
                    (duplex)sonus_loci_lucrum(&cursus->sonus_loci, k),
                    (duplex)cursus->sonus_missa[k]);
            }
        }
    }
    si (cursus->tesserae && n.herbosae > ZEPHYRUM)
    {
        sprintf(linea, "gramen: tesserae herbosae %u, triangula %u",
            (insignatus integer)n.herbosae,
            (insignatus integer)n.graminis_triangula);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
    si (cursus->longinqua)
    {
        TerrenumLonginquaNumeri l;

        terrenum_longinqua_numeri(cursus->longinqua, &l);
        sprintf(linea, "terra longinqua: tesserae vivae %u, structae"
            " %u, dimissae %u, pendentes %u, defectae %u; cura summa"
            " %lu ms, maxima %lu ms",
            (insignatus integer)l.vivae,
            (insignatus integer)l.structae,
            (insignatus integer)l.dimissae,
            (insignatus integer)l.pendentes,
            (insignatus integer)l.defectae,
            (insignatus longus)cursus->ms_longinquae,
            (insignatus longus)cursus->ms_longinquae_maximum);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
        si (cursus->situs_longe)
        {
            sprintf(linea, "castella longinqua: situs %d, absentes"
                " %d, opera pendentia %d, cellae onustae %u,"
                " deletae %u",
                castella_situs_index_numerus(cursus->situs_longe),
                castella_situs_index_absentes(cursus->situs_longe),
                castella_situs_index_pendentia(cursus->situs_longe),
                (insignatus integer)cursus->situs_longe_onusti,
                (insignatus integer)cursus->situs_longe_deleti);
            _notare(cursus, linea);
            imprimere("ambulator: %s\n", linea);
        }
    }
    si (cursus->moles_structae > ZEPHYRUM)
    {
        sprintf(linea, "rupes vestitae: tesserae cum mole %u; moles"
            " inter quadra structae %u, media %.0f ms, maxima %lu ms",
            (insignatus integer)n.vestitae,
            (insignatus integer)cursus->moles_structae,
            (duplex)cursus->ms_molium
                / (duplex)cursus->moles_structae,
            (insignatus longus)cursus->ms_molis_maximum);
        _notare(cursus, linea);
        imprimere("ambulator: %s\n", linea);
    }
}

/* ludum et ambulatorem super tabulam iam factam struere */
interior b32
_aedificare (
    Cursus* cursus)
{
    MundusLatusPorta porta;

    porta.nunc  = _nunc;
    porta.ctx   = cursus;
    si (!ambulator_aedificare(&cursus->ambulator, cursus->piscina,
        cursus->intern, cursus->volumen, &porta,
        cursus->tabula->latitudo, cursus->tabula->altitudo))
    {
        fprintf(stderr, "ambulator: latus mundi parari non potest"
            " (apps/mundus/organum.stml ex radice repositorii"
            " legitur)\n");
        redde FALSUM;
    }
    cursus->ludus = ludus_fenestra_creare(cursus->piscina,
        cursus->ambulator.d, cursus->ambulator.latus.figurae, ZEPHYRUM,
        mundus_latus_imago_fons, &cursus->ambulator.latus,
        cursus->tabula);
    si (!cursus->ludus)
    {
        ambulator_dimittere(&cursus->ambulator);
        fprintf(stderr, "ambulator: memoria deest\n");
        redde FALSUM;
    }
    ludus_fenestra_pulsum_ponere(cursus->ludus, ambulator_pulsare,
        &cursus->ambulator);
    redde VERUM;
}

interior f32
_aciem_longe_movere (
    Cursus* cursus);

/* scaena lateris, si quadrum machinae est, in rectangulum picturae;
 * statuae ante paratae (iam paratae: nihil fit). Generatio mutata:
 * statuae priores mortuae sunt, omnes dimittuntur */
interior vacuum
_scaenam_pingere (
    Cursus* cursus)
{
    MundusLatusScaenaMachinae scaena;
                          i32 x         = ZEPHYRUM;
                          i32 y         = ZEPHYRUM;
                          i32 latitudo  = ZEPHYRUM;
                          i32 altitudo  = ZEPHYRUM;
                          i32 k;

    si (   !cursus->machina
        || !mundus_latus_scaena_machinae(&cursus->ambulator.latus,
               &scaena)
        || !pictrix_tabulae_locus(cursus->pictrix, cursus->tabula,
               (i32)scaena.pictura.x, (i32)scaena.pictura.y,
               (i32)scaena.pictura.latitudo,
               (i32)scaena.pictura.altitudo, &x, &y, &latitudo,
               &altitudo))
    {
        redde;
    }
    si (scaena.generatio != cursus->generatio)
    {
        statua_pictrix_omnes_dimittere(cursus->sp);
        cursus->generatio = scaena.generatio;
    }
    si (cursus->tesserae && !cursus->scaena)
    {
        /* solum tesserae ferunt; locatae[0] lateris (locus vacuus)
         * omittitur, corpora sequuntur */
        i32 n = terrenum_tesserae_locatas(cursus->tesserae,
            cursus->locatae, TERRENUM_TESSERAE_MAXIMAE);

        n += terrenum_tesserae_moles_locatas(cursus->tesserae,
            cursus->locatae + n, TERRENUM_TESSERAE_MAXIMAE);
        n += terrenum_tesserae_gramen_locatas(cursus->tesserae,
            cursus->locatae + n, TERRENUM_TESSERAE_MAXIMAE);
        k = terrenum_tesserae_saxa_locatas(cursus->tesserae,
            cursus->locatae + n, SAXA_LOCATA_MAXIMA);
        n += k;
        si (k > cursus->saxa_maxima)
        {
            cursus->saxa_maxima = k;
        }
        k = terrenum_tesserae_arbores_locatas(cursus->tesserae,
            cursus->locatae + n, ARBORES_LOCATAE_MAXIMAE);
        n += k;
        si (k > cursus->arbores_maximae)
        {
            cursus->arbores_maximae = k;
        }
        n += _oves_locare(cursus, cursus->locatae + n,
            GREX_ANIMALIA_MAXIMA);
        n += terrenum_tesserae_opera_locatas(cursus->tesserae,
            cursus->locatae + n, TERRENUM_TESSERAE_OPERA_MAXIMA);
        n += terrenum_longinqua_locatas(cursus->longinqua,
            cursus->locatae + n, TERRENUM_LONGINQUA_MAXIMAE);
        n += _situs_longe_locare(cursus, cursus->locatae + n,
            CASTELLA_SITUS_LOCI);
        n += _pulverem_locare(cursus, cursus->locatae + n,
            PULVIS_MAXIMUS);
        n += _cadentia_locare(cursus, cursus->locatae + n,
            CADENTIA_MAXIMA);

        per (k = I; k < scaena.numerus && n < LOCATAE_MAXIMAE; k++)
        {
            cursus->locatae[n++] = scaena.locatae[k];
        }
        scaena.locatae = cursus->locatae;
        scaena.numerus = n;
    }
    alioquin si (cursus->scaena)
    {
        /* humus et res scaenae; locatae[0] lateris (humus eadem)
         * omittitur, corpora sequuntur */
        i32 n = genitor_scaena_locatas(cursus->scaena,
            cursus->locatae, LOCATAE_MAXIMAE - XVI - PULVIS_MAXIMUS
                - CADENTIA_MAXIMA);

        n += _pulverem_locare(cursus, cursus->locatae + n,
            PULVIS_MAXIMUS);
        n += _cadentia_locare(cursus, cursus->locatae + n,
            CADENTIA_MAXIMA);

        per (k = I; k < scaena.numerus && n < LOCATAE_MAXIMAE; k++)
        {
            cursus->locatae[n++] = scaena.locatae[k];
        }
        scaena.locatae = cursus->locatae;
        scaena.numerus = n;
    }
    per (k = ZEPHYRUM; k < scaena.numerus; k++)
    {
        (vacuum)statua_pictrix_parare(cursus->sp,
            scaena.locatae[k].statua);
    }
    si (cursus->pictor == PICTOR_LUCIS)
    {
        StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();

        si (cursus->horologium)
        {
            DiurnumStatus dies = diurnum_status(cursus->hora);

            lux                = dies.lux;
            scaena.oculus.lux  = dies.ad_lucem;
        }
        _auram_in_lucem(cursus, &lux);
        si (cursus->sine_nitore)
        {
            lux.nitor = 0.0f;
        }
        lux.sine_tabulis = cursus->sine_tabulis;
        si (cursus->nix_coacta >= 0.0f)
        {
            lux.nix = cursus->nix_coacta;
        }
        alioquin si (cursus->scaena && cursus->plagula_valet)
        {
            lux.nix = cursus->plagula.descriptio.nix;
        }
        alioquin si (   cursus->tesserae && !cursus->scaena
                     && cursus->tempus_anni == III)
        {
            /* hiems terrae infinitae: nix plena */
            lux.nix = 1.0f;
        }
        si (   cursus->tesserae && !cursus->scaena
            && cursus->tempus_anni < IV)
        {
            constans f32* h = HERBAE_TEMPORIS[cursus->tempus_anni];

            lux.herbae[ZEPHYRUM]  = h[ZEPHYRUM];
            lux.herbae[I]         = h[I];
            lux.herbae[II]        = h[II];
            lux.herbae_vis        = h[III];
        }
        si (cursus->umbrarum_radius > 0.0f)
        {
            lux.umbrarum_distantia = cursus->umbrarum_radius;
        }
        si (cursus->longinqua && !cursus->scaena)
        {
            memcpy(lux.foramen, cursus->foramen,
                magnitudo(lux.foramen));
            lux.foraminis_ora = cursus->transitus;
        }
        si (cursus->acies != ACIES_NULLA)
        {
            constans MundusLatusMontatio* m = &cursus->ambulator.latus;
            f32 via_x = m->corpus.x - scaena.oculus.locus.x;
            f32 via_y = m->corpus.y + 1.0f - scaena.oculus.locus.y;
            f32 via_z = m->corpus.z - scaena.oculus.locus.z;
            f32 ad_personam = (f32)sqrt((f64)(via_x * via_x
                + via_y * via_y + via_z * via_z));
            b32 dirigit = m->tormentum.status == TORMENTUM_DIRIGIT
                || m->tormentum.status == TORMENTUM_NUMERAT;

            /* omnia ab oculo usque ad duplum distantiae personae
             * acuta; ultra, hebetudo lente crescit */
            lux.acies_distantia  = ad_personam;
            lux.acies_zona       = ad_personam;
            lux.acies_transitus  = 40.0f + 3.0f * ad_personam;
            lux.acies_radius     = 0.007f;
            /* tormentum dirigens: oculus altus et obliquus, ubi
             * fascia optime legitur et profunditas fere una est */
            si (cursus->acies == ACIES_EXEMPLAR && !dirigit)
            {
                /* zona acuta [citra, ultra]. Longe tenta: citra ad
                 * 2.5 distantias it; ultra per LOGARITHMUM ad finem
                 * (unda aciei foras currit, caelum ultimum acuitur) */
                f32 p      = _aciem_longe_movere(cursus);
                f32 citra  = (0.82f + 1.68f * p) * ad_personam;
                f32 ultra  = 1.18f * ad_personam;

                si (p > 0.0f)
                {
                    ultra = (f32)((f64)ultra * exp((f64)p
                        * log((f64)(ACIES_LONGE_FINIS / ultra))));
                }
                lux.acies_distantia  = 0.5f * (citra + ultra);
                lux.acies_zona       = 0.5f * (ultra - citra);
                lux.acies_transitus  = (1.1f + 0.9f * p) * ad_personam;
                lux.acies_radius     = 0.012f;
                /* prospectus: margines leniter obscurantur */
                lux.marginum_umbra   = 0.55f * p;
            }
            alioquin si (cursus->acies == ACIES_FASCIA || dirigit)
            {
                lux.acies_fascia             = 1.0f;
                lux.acies_fasciae_centrum    = 0.5f;
                lux.acies_fasciae_latitudo   = 0.14f;
                lux.acies_fasciae_transitus  = 0.30f;
                lux.acies_radius             = 0.012f;
            }
        }
        si (cursus->tesserae && !cursus->scaena)
        {
            lux.aqua            = 1.0f;
            lux.aquae_altitudo  = cursus->aquae_altitudo;
            lux.tempus          = (f32)((f64)(_nunc(cursus)
                - cursus->ludi_initium) / 1000.0);
            /* ventus ab occidente et paulum a septentrione, idem
             * ubique (postea: ex tempestate) */
            lux.ventus[0]   = 0.8f * cursus->ventus;
            lux.ventus[1]   = 0.6f * cursus->ventus;
            lux.via_lactea  *= cursus->lactea;
        }
        si (cursus->suspicere > 0.0f)
        {
            scaena.oculus.locus.y     += 30.0f;
            scaena.oculus.inclinatio  = -cursus->suspicere;
        }
        si (cursus->specula > 0.0f)
        {
            scaena.oculus.locus.y     += cursus->specula;
            scaena.oculus.inclinatio  = SPECULAE_INCLINATIO;
        }
        si (statua_pictrix_scaenam_pingere(cursus->sp, scaena.locatae,
            scaena.numerus, &scaena.oculus, x, y, latitudo, altitudo,
            &lux, &cursus->numeri))
        {
            cursus->quadra_machinae++;
        }
        redde;
    }
    pictrix_visum_ponere(cursus->pictrix, x, y, latitudo, altitudo);
    si (statua_pictrix_pingere(cursus->sp, scaena.locatae,
        scaena.numerus, &scaena.oculus, latitudo, altitudo,
        &cursus->numeri))
    {
        cursus->quadra_machinae++;
    }
}

interior b32
_petitio_adest (
    constans Cursus* cursus)
{
    character petitio[VIA_MAXIMA];

    si (!cursus->acta)
    {
        redde FALSUM;
    }
    sprintf(petitio, "%s/petitio", cursus->acta);
    redde filum_existit(petitio);
}

/* VELUM: tabula nigra super omnia (scaenam, personam, signa), alpha
 * = velum lene; sub eo tempus anni mutatur */
interior vacuum
_velum_pingere (
    Cursus* cursus)
{
    constans TabulaPixelorum* t = cursus->tabula;
              memoriae_index  n;
              memoriae_index  k;
                         f32  v = cursus->velum;
                         i32  pixelum;

    si (!t || !(v > 0.0f))
    {
        redde;
    }
    n = (memoriae_index)t->latitudo * t->altitudo;
    si (n == ZEPHYRUM)
    {
        redde;
    }
    si (cursus->veli_capacitas < n)
    {
        i32* pixela = (i32*)piscina_allocare(cursus->piscina,
            n * magnitudo(i32));

        si (!pixela)
        {
            redde;
        }
        cursus->veli_pixela     = pixela;
        cursus->veli_capacitas  = n;
    }
    si (v > 1.0f)
    {
        v = 1.0f;
    }
    v                           = v * v * (3.0f - 2.0f * v);
    pixelum                     = (i32)(v * 255.0f + 0.5f) << XXIV;
    cursus->veli_tabula         = *t;
    cursus->veli_tabula.pixela  = cursus->veli_pixela;
    per (k = ZEPHYRUM; k < n; k++)
    {
        cursus->veli_pixela[k] = pixelum;
    }
    pictrix_tabulam_pingere(cursus->pictrix, &cursus->veli_tabula,
        VERUM);
}

/* quadrum per machinam, sine praesentatione: fundus, scaena (si
 * pictor machinae), tabula superposita cum mixtione */
interior b32
_per_machinam_pingere (
    Cursus* cursus)
{
    si (!pictrix_quadrum_incipere(cursus->pictrix, color_ad_pixelum(
        thema_color(COLOR_BACKGROUND))))
    {
        redde FALSUM;
    }
    _scaenam_pingere(cursus);
    pictrix_horologium_incipere(cursus->pictrix, HOROLOGIUM_TABULAE);
    pictrix_tabulam_pingere(cursus->pictrix, cursus->tabula, VERUM);
    _velum_pingere(cursus);
    pictrix_horologium_finire(cursus->pictrix, HOROLOGIUM_TABULAE);
    redde VERUM;
}

/* quadrum per machinam et praesentatio. Petitio imaginis hic
 * respondetur, ANTE praesentationem */
interior vacuum
_per_machinam_praesentare (
    Cursus* cursus)
{
    f64 ms;

    si (!_per_machinam_pingere(cursus))
    {
        redde;
    }
    cursus->quadra++;       /* petitio quadrum hoc poscit */
    _petitioni_respondere(cursus);
    _capturam_curare(cursus);
    cursus->quadra--;
    (vacuum)pictrix_praesentare(cursus->pictrix);
    ms = pictrix_horologium_ms(cursus->pictrix, HOROLOGIUM_TABULAE);
    si (ms >= 0.0)
    {
        cursus->ms_tabulae += ms;
        si (cursus->pictor == PICTOR_LUCIS)
        {
            PictrixOrdo* ordo = statua_pictrix_ordo(cursus->sp);
                    i32  k;

            per (k = ZEPHYRUM; k < TRANSITUS_LUCIS; k++)
            {
                ms = pictrix_ordo_transitus_ms(ordo, k);
                ms = ms > 0.0 ? ms : 0.0;
                cursus->ms_transituum[k] += ms;
                cursus->ms_machinae += ms;
            }
        }
        alioquin
        {
            ms = pictrix_horologium_ms(cursus->pictrix,
                STATUA_PICTRIX_HOROLOGIUM);
            cursus->ms_machinae += ms > 0.0 ? ms : 0.0;
        }
        cursus->mensurae++;
    }
}

/* quadrum unum, si quid mutatum: pulsus, pictio, praesentatio
 * (fenestra NIHIL = nulla) */
interior vacuum
_quadrum (
      Cursus* cursus,
    Fenestra* fenestra,
         b32  eventa)
{
    s64 ante = fenestra_tempus_ms();
    s64 nunc = _nunc(cursus);
    s64 ms;

    si (!ludus_fenestra_pingendum(cursus->ludus, eventa, nunc))
    {
        redde;
    }
    ludus_quadrum(cursus->ludus, nunc);
    si (fenestra && cursus->pictrix)
    {
        s64 t = fenestra_tempus_ms();

        _per_machinam_praesentare(cursus);
        cursus->ms_praesentationis += fenestra_tempus_ms() - t;
    }
    alioquin si (fenestra)
    {
        s64 t = fenestra_tempus_ms();

        fenestra_praesentare_pixela(fenestra, cursus->tabula);
        cursus->ms_praesentationis += fenestra_tempus_ms() - t;
    }
    ms                    = fenestra_tempus_ms() - ante;
    cursus->ms_pictionis  += ms;
    cursus->ms_maximum     = ms > cursus->ms_maximum
        ? ms : cursus->ms_maximum;
    cursus->quadra++;
}

/* baculus fictus: conexio, deinde inclinatio plena quae in orbem it */
interior vacuum
_ficte_movere (
    Cursus* cursus)
{
    ModeramenNotitia n;
                 f32 angulus = (f32)(cursus->quadra % FUMI_ORBIS)
                             * CIRCULUS / (f32)FUMI_ORBIS;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus = cursus->quadra == ZEPHYRUM ? MODERAMEN_NOTITIA_CONEXA
                                         : MODERAMEN_NOTITIA_MUTATA;
    n.lectio.sinister_x = (s16)(32000.0 * cos((f64)angulus));
    n.lectio.sinister_y = (s16)(32000.0 * sin((f64)angulus));
    ambulator_notitiam_accipere(&cursus->ambulator, &n);
}

/* acies longe: valor 0 .. 1 tempore quadri ad metam movetur, deinde
 * lenitur (initium et finis molles) */
interior f32
_aciem_longe_movere (
    Cursus* cursus)
{
    s64 nunc   = _nunc(cursus);
    f32 gradus = cursus->longe_ms
        ? (f32)(nunc - cursus->longe_ms) / 1000.0f / ACIES_LONGE_MORA
        : 0.0f;
    b32 petita = cursus->longe_tenta || cursus->longe_clavis;
    f32 p;

    cursus->longe_ms = nunc;
    si (gradus > 1.0f)
    {
        gradus = 1.0f;
    }
    cursus->longe += petita ? gradus : -gradus;
    si (cursus->longe > 1.0f)
    {
        cursus->longe = 1.0f;
    }
    si (cursus->longe < 0.0f)
    {
        cursus->longe = 0.0f;
    }
    p = cursus->longe;
    redde p * p * (3.0f - 2.0f * p);
}

/* moderamen fictum ex serie -ficta: segmentum quod tempus tenet
 * ut notitia datur (omni quadro; lusor mutationes solas sentit) */
interior vacuum
_fictam_agere (
    Cursus* cursus)
{
       ModeramenNotitia  n;
     constans character* p = cursus->ficta;
                    f64  t;
                    f64  finis = 0.0;

    si (!p)
    {
        redde;
    }
    si (!cursus->ficta_conexa)
    {
        cursus->ficta_initium = _nunc(cursus);
    }
    t = (f64)(_nunc(cursus) - cursus->ficta_initium) / 1000.0;
    memset(&n, ZEPHYRUM, magnitudo(n));
    n.genus = cursus->ficta_conexa ? MODERAMEN_NOTITIA_MUTATA
        : MODERAMEN_NOTITIA_CONEXA;
    cursus->ficta_conexa = VERUM;
    dum (*p)
    {
                    duplex sx        = 0.0;
                    duplex sy        = 0.0;
                    duplex dx        = 0.0;
                    duplex dy        = 0.0;
                    duplex secundae  = 0.0;
        insignatus integer bullae    = ZEPHYRUM;

        si (sscanf(p, "%lf %lf %lf %lf %x %lf", &sx, &sy, &dx, &dy,
            &bullae, &secundae) != VI)
        {
            frange;
        }
        finis += secundae;
        si (t < finis)
        {
            n.lectio.sinister_x  = (s16)(32000.0 * sx);
            n.lectio.sinister_y  = (s16)(32000.0 * sy);
            n.lectio.dexter_x    = (s16)(32000.0 * dx);
            n.lectio.dexter_y    = (s16)(32000.0 * dy);
            n.lectio.bullae      = (i32)bullae;
            frange;
        }
        p = strchr(p, ';');
        si (!p)
        {
            frange;
        }
        p++;
    }
    cursus->longe_tenta = (n.lectio.bullae
        & ((i32)I << MODERAMEN_BULLA_TRAHENS_SINISTER)) != ZEPHYRUM;
    _bullam_temporis_capere(cursus, &n);
    ambulator_notitiam_accipere(&cursus->ambulator, &n);
}

interior b32
_fumare (
    Cursus* cursus,
       s64  quadra,
       i32  altitudo)
{
    s64 k;

    cursus->fumat       = VERUM;
    cursus->hora_ficta  = M;
    cursus->tabula      = tabula_pixelorum_creare_nuda(cursus->piscina,
        altitudo * XVI / IX, altitudo);
    si (!cursus->tabula || !_aedificare(cursus))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        _ficte_movere(cursus);
        cursus->hora_ficta += MORA_QUADRI;
        _quadrum(cursus, NIHIL, VERUM);
        _petitioni_respondere(cursus);
    }
    redde VERUM;
}

/* Redde: VERUM si quid acceptum est */
interior b32
_eventa_tractare (
      Cursus* cursus,
    Fenestra* fenestra)
{
    Eventus e;
        b32 eventa = FALSUM;

    dum (fenestra_obtinere_eventus(fenestra, &e))
    {
        eventa = VERUM;
        si (e.genus == EVENTUS_CLAUDERE)
        {
            cursus->ambulator.exeundum = VERUM;
            perge;
        }
        si (_tabellam_clavis(cursus, &e))
        {
            perge;
        }
        si (   e.genus == EVENTUS_CLAVIS_DEPRESSUS
            && _clavem_pictoris(cursus, (i32)e.datum.clavis.runa))
        {
            perge;
        }
        si (!ambulator_eventum_accipere(&cursus->ambulator, &e))
        {
            ludus_fenestra_tractare(cursus->ludus, &e,
                _nunc(cursus));
        }
    }
    redde eventa;
}

/* passus fixus: claves, mus et focus NEGLEGUNTUR (homo machina
 * interim uti potest); fenestra solum claudi et mensuram suam
 * nuntiare potest, tempore ludi stampata */
interior vacuum
_eventa_fixa_tractare (
      Cursus* cursus,
    Fenestra* fenestra)
{
    Eventus e;

    fenestra_perscrutari_eventus(fenestra);
    dum (fenestra_obtinere_eventus(fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            cursus->ambulator.exeundum = VERUM;
        }
        alioquin si (e.genus == EVENTUS_MUTARE_MAGNITUDINEM)
        {
            e.tempus = _nunc(cursus);
            ludus_fenestra_tractare(cursus->ludus, &e, e.tempus);
        }
    }
}

/* @retro (passus fixus): fenestra focum non rapit nec magnitudinem
 * mutari sinit */
interior Fenestra*
_fenestram_aperire (
     Piscina* piscina,
         b32  in_fenestra,
         b32  retro,
         b32  occulta)
{
    FenestraConfiguratio configuratio;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    configuratio.titulus   = "ambulator";
    configuratio.latitudo  = FENESTRA_LATITUDO;
    configuratio.altitudo  = FENESTRA_ALTITUDO;
    configuratio.vexilla   = FENESTRA_ORDINARIA | FENESTRA_CENTRATA;
    si (retro)
    {
        configuratio.vexilla = FENESTRA_CLAUDIBILIS | FENESTRA_CENTRATA
            | FENESTRA_RETRO;
    }
    si (!in_fenestra)
    {
        configuratio.vexilla |= FENESTRA_PLENA_VISIO;
    }
    si (occulta)
    {
        /* -occulta: fenestra numquam monstratur; pictrix cum meta
         * fixa in eam pingit et quadrum relegitur */
        configuratio.vexilla = FENESTRA_CLAUDIBILIS | FENESTRA_CENTRATA
            | FENESTRA_RETRO | FENESTRA_OCCULTA;
    }
    redde fenestra_creare(piscina, &configuratio);
}

interior b32
_vivere (
               Cursus* cursus,
    constans Optiones* optiones)
{
         Fenestra* fenestra;
    ModeramenFons* fons;
              s64  prius;
              s64  finis;
              b32  eventa = FALSUM;

    fenestra = _fenestram_aperire(cursus->piscina,
        optiones->in_fenestra, cursus->passus.activus,
        optiones->occulta_latitudo > ZEPHYRUM);
    si (!fenestra)
    {
        fprintf(stderr, "ambulator: fenestra aperiri non potest\n");
        redde FALSUM;
    }
    fenestra_perscrutari_eventus(fenestra);
    /* -occulta: tabula proportionem PICTURAE habet, non fenestrae */
    cursus->tabula = optiones->occulta_latitudo > ZEPHYRUM
        ? tabula_pixelorum_creare_nuda(cursus->piscina,
              (i32)(optiones->altitudo * optiones->occulta_latitudo
                  / optiones->occulta_altitudo),
              (i32)optiones->altitudo)
        : fenestra_creare_tabulam_pixelorum(cursus->piscina,
              fenestra, (i32)optiones->altitudo);
    si (cursus->tabula)
    {
        _limen_parare(cursus, fenestra, optiones);
    }
    si (!cursus->tabula || !_aedificare(cursus))
    {
        fenestra_destruere(fenestra);
        redde FALSUM;
    }
    _limen_spirare(cursus);
    cursus->acies         = (i32)optiones->acies;
    cursus->ventus        = (f32)optiones->ventus / 100.0f;
    cursus->ventus_basis  = cursus->ventus;
    cursus->aura_coacta   = optiones->aura >= ZEPHYRUM;
    cursus->nubes_coactae = optiones->nubes >= ZEPHYRUM
        ? (f32)optiones->nubes / 100.0f : -1.0f;
    cursus->aurae_semen      = optiones->terrenum >= ZEPHYRUM
        ? (i32)optiones->terrenum : ZEPHYRUM;
    aura_initiare_morum(&cursus->aura, &cursus->constitutio.aura,
        AURA_SERENA);
    si (optiones->aura >= ZEPHYRUM)
    {
        _auram_cogere(cursus, (s32)optiones->aura, VERUM);
    }
    cursus->iussa_licent     = optiones->rogationes >= II;
    cursus->argumentorum     = optiones->argumentorum;
    cursus->argumenta        = optiones->argumenta;
    cursus->lactea           = (f32)optiones->lactea / 100.0f;
    cursus->suspicere        = (f32)optiones->suspicere;
    cursus->specula          = (f32)optiones->specula;
    cursus->transitus        = (f32)optiones->transitus;
    cursus->umbrarum_radius  = (f32)optiones->umbrae;
    cursus->ficta            = optiones->ficta;
    cursus->nix_coacta = optiones->nix >= ZEPHYRUM
        ? (f32)optiones->nix / 100.0f : -1.0f;
    si (optiones->hora >= ZEPHYRUM || optiones->dies > ZEPHYRUM)
    {
        _horam_ponere(cursus, optiones->hora >= ZEPHYRUM
            ? (f32)optiones->hora + (f32)optiones->minuta / 60.0f
            : 9.0f);
        cursus->dies_secundae  = (f32)optiones->dies;
    }
    si (   optiones->terrenum >= ZEPHYRUM
        && !_terrenum_parare(cursus, optiones))
    {
        fprintf(stderr, "ambulator: solum generatum parari non"
            " potest\n");
        fenestra_destruere(fenestra);
        redde FALSUM;
    }
    si (   optiones->gyrus      >= ZEPHYRUM
        || optiones->inclinatio != INCLINATIO_NULLA)
    {
        _oculum_ponere(cursus, optiones->gyrus >= ZEPHYRUM
            ? (f32)optiones->gyrus
            : cursus->ambulator.latus.oculi_gyrus,
            optiones->inclinatio != INCLINATIO_NULLA,
            (f32)optiones->inclinatio);
    }
    /* tabella et index projectorum super picturam: semper */
    mundus_latus_pictorem_superiorem_ponere(&cursus->ambulator.latus,
        _tabellam_pingere, cursus);
    si (optiones->genitor && !_scaenam_parare(cursus, optiones))
    {
        fprintf(stderr, "ambulator: scaena probationis parari non"
            " potest\n");
        fenestra_destruere(fenestra);
        redde FALSUM;
    }
    /* terra infinita visu libero (picto per machinam) incipit: bulla X
     * ibi tempus anni mutat, ergo moderamen visum non iam commutat
     * (clavis v adhuc). Scaena probationis item: sine visu libero
     * persona sola in tabula vacua videtur */
    si (   optiones->visus_liber || cursus->tesserae
        || optiones->genitor)
    {
        Eventus e;

        memset(&e, ZEPHYRUM, magnitudo(e));
        e.genus                  = EVENTUS_CLAVIS_DEPRESSUS;
        e.datum.clavis.producta  = (s32)'v';
        e.datum.clavis.clavis    = 'v';
        e.datum.clavis.runa      = (s32)'v';
        e.datum.clavis.codex     = EVENTUS_CODEX_LITTERAE + XXI;
        /* via eadem ac clavis ex fenestra (_eventa_tractare) */
        si (!ambulator_eventum_accipere(&cursus->ambulator, &e))
        {
            ludus_fenestra_tractare(cursus->ludus, &e,
                _nunc(cursus));
        }
    }
    si (!optiones->sine_machina)
    {
        /* NIHIL: platforma sine pictrice; via vetus manet */
        PictrixOptiones pictricis;

        memset(&pictricis, ZEPHYRUM, magnitudo(pictricis));
        pictricis.latitudo = (i32)optiones->occulta_latitudo;
        pictricis.altitudo = (i32)optiones->occulta_altitudo;
        cursus->pictrix = pictrix_creare(cursus->piscina, fenestra,
            &pictricis);
        si (!cursus->pictrix && optiones->occulta_latitudo > ZEPHYRUM)
        {
            fprintf(stderr, "ambulator: -occulta pictricem poscit,"
                " quae hic creari non potest\n");
            fenestra_destruere(fenestra);
            redde FALSUM;
        }
        cursus->sp = cursus->pictrix ? statua_pictrix_creare(
            cursus->piscina, cursus->pictrix, PICTIONES_MAXIMAE)
            : NIHIL;
        _pulverem_parare(cursus, optiones);
        _cadentia_parare(cursus, optiones);
        _notare(cursus, !cursus->pictrix ? "pictrix: deest"
            : cursus->sp ? "pictrix: parata"
            : "pictrix: sine statuis");
        si (optiones->machina || optiones->machina_plana)
        {
            _pictorem_commutare(cursus);
        }
        si (optiones->machina_plana && cursus->sp)
        {
            _pictorem_commutare(cursus);
        }
    }
    /* mundus paratus: limen non iam monstratur */
    cursus->limen_fenestra = NIHIL;
    si (   !cursus->passus.activus
        && optiones->occulta_latitudo == ZEPHYRUM)
    {
        fenestra_focus(fenestra);
    }
    si (!optiones->in_fenestra && !cursus->passus.activus)
    {
        fenestra_occultare_cursorem(fenestra);
    }
    /* NIHIL: platforma sine fonte; claves manent. Passus fixus
     * moderamen verum non legit */
    fons   = cursus->passus.activus ? NIHIL
        : moderamen_fons_aperire(&cursus->moderamen,
              cursus->piscina, FALSUM);
    si (optiones->rogationes > ZEPHYRUM && !cursus->passus.activus)
    {
        s32 tenens = auscultator_tenens(ROGATIONUM_VIA);

        si (tenens != ZEPHYRUM)
        {
            /* prior rogationes suas servat; hic sine portu currit */
            fprintf(stderr, "ambulator: alius ambulator (processus %ld)"
                " iam ex hoc directorio currit; rogationes ei manent,"
                " huic nullae\n", (longus)tenens);
        }
        alioquin
        {
            /* deest: ambulator sine portu currit */
            cursus->auscultator = auscultator_creare(ROGATIONUM_VIA);
        }
    }
    prius = cursus->passus.activus ? _nunc(cursus)
        : fenestra_tempus_ms() - MORA_QUADRI;
    finis = prius + optiones->secundae * (s64)M;
    dum (!cursus->ambulator.exeundum)
    {
        s64 nunc = _nunc(cursus);

        si (   (optiones->secundae > ZEPHYRUM && nunc >= finis)
            || passus_fixus_finitum(&cursus->passus))
        {
            frange;
        }
        si (cursus->passus.activus)
        {
            /* quadrum quodque pingitur et passum unum addit */
            _eventa_fixa_tractare(cursus, fenestra);
            (vacuum)passus_fixus_promovere(&cursus->passus);
            nunc    = _nunc(cursus);
            eventa  = VERUM;
        }
        alioquin
        {
            /* eventus expergefacit, sed quadrum suum tempus
             * exspectat */
            fenestra_expectare_eventus(fenestra, nunc - prius
                >= (s64)MORA_QUADRI ? (Mora)ZEPHYRUM
                : (Mora)MORA_QUADRI - (nunc - prius));
            eventa  = _eventa_tractare(cursus, fenestra) || eventa;
            nunc    = fenestra_tempus_ms();
            si (nunc - prius < (s64)MORA_QUADRI)
            {
                perge;
            }
        }
        eventa = _horam_curare(cursus, nunc - prius) || eventa;
        eventa = _tempus_curare(cursus, nunc - prius) || eventa;
        eventa = _oves_curare(cursus, nunc - prius) || eventa;
        eventa = _pulverem_curare(cursus, nunc - prius) || eventa;
        _constitutionem_curare(cursus);
        _auram_curare(cursus, nunc - prius);
        eventa = _cadentia_curare(cursus, nunc - prius) || eventa;
        _sonum_curare(cursus, nunc - prius);
        prius   = nunc;
        si (fons)
        {
            moderamen_fons_colligere(fons);
            _moderamina_haurire(cursus);
        }
        si (cursus->ficta)
        {
            _fictam_agere(cursus);
            eventa = VERUM;
        }
        {
            b32 structum = _terrenum_curare(cursus);

            _quietem_numerare(cursus, structum);
            _saltum_curare(cursus);
            eventa = structum || eventa;
        }
        eventa = _tabellam_curare(cursus) || eventa;
        _quadrum(cursus, fenestra, eventa);
        eventa = FALSUM;
        _rogationes_curare(cursus);
        si (!cursus->pictrix)
        {
            _petitioni_respondere(cursus);
            _capturam_curare(cursus);
        }
        alioquin si (_petitio_adest(cursus))
        {
            /* nihil mutatum, sed imago petita: quadrum denuo */
            _per_machinam_praesentare(cursus);
        }
    }
    si (fons)
    {
        moderamen_fons_claudere(fons);
        _moderamina_haurire(cursus);
    }
    auscultator_destruere(cursus->auscultator);
    cursus->auscultator = NIHIL;
    si (cursus->pictrix)
    {
        i32 relictae;

        si (optiones->via_imaginis)
        {
            /* quadrum ultimum denuo, sine praesentatione */
            cursus->imago_scripta = _per_machinam_pingere(cursus)
                && _imaginem_scribere(cursus, optiones->via_imaginis);
        }
        _machinam_notare(cursus);
        _terrenum_notare(cursus);
        terrenum_longinqua_destruere(cursus->longinqua);
        cursus->longinqua = NIHIL;
        terrenum_tesserae_destruere(cursus->tesserae);
        /* copia prius (opera pendentia abicit), deinde ordo */
        opifices_destruere(cursus->opifices);
        cursus->opifices = NIHIL;
        statua_pictrix_destruere(cursus->sp);
        relictae         = pictrix_destruere(cursus->pictrix);
        cursus->pictrix  = NIHIL;
        cursus->sp       = NIHIL;
        si (relictae > ZEPHYRUM)
        {
            fprintf(stderr, "ambulator: res machinae relictae: %u\n",
                (insignatus integer)relictae);
        }
    }
    /* sine machina: tesserae hic solvuntur (iam solutae: nihil) */
    terrenum_longinqua_destruere(cursus->longinqua);
    cursus->longinqua = NIHIL;
    terrenum_tesserae_destruere(cursus->tesserae);
    opifices_destruere(cursus->opifices);
    cursus->opifices = NIHIL;
    si (cursus->scaenae_piscina)
    {
        /* statuae scaenae: machina iam destructa */
        piscina_destruere(cursus->scaenae_piscina);
        cursus->scaenae_piscina  = NIHIL;
        cursus->scaena           = NIHIL;
    }
    _sonum_claudere(cursus);
    fenestra_destruere(fenestra);
    redde VERUM;
}

/* numerus positivus intra fines; aliter FALSUM */
interior b32
_numerum_legere (
    constans character* textus,
                   s64  minimum,
                   s64  maximum,
                   s64* valor)
{
    character* finis;

    *valor = (s64)strtol(textus, &finis, X);
    redde finis != textus && *finis == '\0' && *valor >= minimum
        && *valor <= maximum;
}

/* magnitudo "LxA" (ut 1920x1080), utrumque LXIV ..
 * PICTRIX_META_FIXA_MAXIMA */
interior b32
_magnitudinem_legere (
    constans character* textus,
                   s64* latitudo,
                   s64* altitudo)
{
    character* finis;

    *latitudo = (s64)strtol(textus, &finis, X);
    si (finis == textus || *finis != 'x')
    {
        redde FALSUM;
    }
    textus     = finis + I;
    *altitudo  = (s64)strtol(textus, &finis, X);
    redde finis != textus && *finis == '\0'
        && *latitudo >= LXIV && *altitudo >= LXIV
        && *latitudo <= PICTRIX_META_FIXA_MAXIMA
        && *altitudo <= PICTRIX_META_FIXA_MAXIMA;
}

/* optiones passus fixi inter se: sine -passus ceterae nihil valent,
 * et quae tempus verum aut fila poscunt cum eo recusantur (causa
 * nominatur). VERUM si concordant */
interior b32
_passum_iudicare (
    Optiones* optiones)
{
    constans character* causa = NIHIL;

    si (!optiones->passus.activus)
    {
        si (   optiones->capturae || optiones->capturarum_basis
            || optiones->quadra > ZEPHYRUM)
        {
            causa = "-capturae, -capturae-via et -quadra -passus"
                " poscunt";
        }
    }
    alioquin si (optiones->fumus > ZEPHYRUM)
    {
        causa = "-fumus et -passus simul non dantur";
    }
    alioquin si (optiones->operarii > ZEPHYRUM)
    {
        causa = "-passus sine filis currit: -operarii N recusatur";
    }
    alioquin si ((optiones->capturae != NIHIL)
                 != (optiones->capturarum_basis != NIHIL))
    {
        causa = "-capturae et -capturae-via simul dentur";
    }
    alioquin si (   optiones->capturae
                 && !passus_fixus_capturas_legere(&optiones->passus,
                        optiones->capturae))
    {
        causa = "-capturae: quadra crescentia, ut 30,60,120";
    }
    alioquin si (   optiones->quadra > ZEPHYRUM
                 && !passus_fixus_finem_ponere(&optiones->passus,
                        optiones->quadra))
    {
        causa = "-quadra: ante capturam ultimam";
    }
    si (causa)
    {
        fprintf(stderr, "ambulator: %s\n", causa);
    }
    redde causa == NIHIL;
}

/* -ad-castellum: initium ad oram situs proximi (cellae in anulis
 * crescentibus circa initium datum quaeruntur) */
interior vacuum
_initium_ad_castellum (
    Optiones* optiones)
{
    TerrenumRegio regio = terrenum_regio((i32)optiones->terrenum,
        optiones->plaga);
              s32 media_x;
              s32 media_z;
              s32 anulus;

    castella_situs_cellam((f32)optiones->initium_x,
        (f32)optiones->initium_z, &media_x, &media_z);
    per (anulus = ZEPHYRUM; anulus <= VI; anulus++)
    {
        s32 a;
        s32 b;

        per (b = -anulus; b <= anulus; b++)
        {
            per (a = -anulus; a <= anulus; a++)
            {
                           Piscina* labor;
                CastellaSitusLocus  l;

                si (   (a != -anulus && a != anulus)
                    && (b != -anulus && b != anulus))
                {
                    perge;
                }
                labor = piscina_generare_dynamicum(
                    "ambulator_situs", 1048576);
                si (!labor)
                {
                    redde;
                }
                si (castella_situs_struere(labor, &regio, NIHIL,
                    media_x + a, media_z + b, &l))
                {
                    optiones->initium_x = (s64)l.situs.x;
                    optiones->initium_z = (s64)(l.situs.z
                        + l.forma.radius + 8.0f);
                    piscina_destruere(labor);
                    redde;
                }
                piscina_destruere(labor);
            }
        }
    }
    fprintf(stderr, "ambulator: -ad-castellum: nullus situs prope\n");
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  optiones)
{
    integer k;

    memset(optiones, ZEPHYRUM, magnitudo(*optiones));
    optiones->altitudo            = ALTITUDO_ORDINARIA;
    optiones->via_voluminis       = VOLUMEN_ORDINARIUM;
    optiones->terrenum            = -I;
    optiones->tempus              = I;
    optiones->hora                = -I;
    optiones->gyrus               = -I;
    optiones->inclinatio          = INCLINATIO_NULLA;
    optiones->argumentorum        = argc;
    optiones->argumenta           = argv;
    optiones->nix                 = -I;
    optiones->radius              = TERRENI_RADIUS;
    optiones->operarii            = -I;
    optiones->oves                = I;
    optiones->pulvis              = I;
    optiones->cadentia            = I;
    optiones->rogationes          = I;
    optiones->editiones           = -I;
    optiones->aura                = -I;
    optiones->nubes               = -I;
    optiones->castellum           = -I;
    optiones->castelli_genus      = -I;
    optiones->castelli_aetas      = X;
    optiones->castelli_lapis      = ZEPHYRUM;
    optiones->castelli_textura    = I;
    optiones->castella            = I;
    optiones->castelli_distantia  = -I;
    optiones->gramen              = II;
    optiones->longinqua           = TERRENUM_LONGINQUA_RADIUS_MAXIMUS;
    optiones->transitus           = XXXII;
    optiones->ventus              = XVI;
    optiones->lactea              = C;
    optiones->tempus_anni         = I;
    optiones->tempus_dies         = III;
    optiones->sonus               = C;
    optiones->via_sonorum         = NIHIL;
    optiones->via_liminis         = "tools/ambulator_limen.png";
    optiones->acies               = ACIES_EXEMPLAR;
    optiones->plaga               = TERRENUM_PLAGA_PINETUM;
    optiones->initium_x           = (s64)TERRENI_INITIUM;
    optiones->initium_z           = (s64)TERRENI_INITIUM;
    per (k = I; k < argc; k++)
    {
        constans character* valor  = k + I < argc ? argv[k + I] : NIHIL;
                       b32  bene   = FALSUM;

        si (strcmp(argv[k], "-fenestra") == ZEPHYRUM)
        {
            optiones->in_fenestra = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-machina") == ZEPHYRUM)
        {
            optiones->machina = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-machina-plana") == ZEPHYRUM)
        {
            optiones->machina_plana = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-sine-machina") == ZEPHYRUM)
        {
            optiones->sine_machina = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-vestita") == ZEPHYRUM)
        {
            optiones->vestita = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-ad-castellum") == ZEPHYRUM)
        {
            optiones->ad_castellum  = VERUM;
            optiones->castella      = I;
            perge;
        }
        si (strcmp(argv[k], "-liber") == ZEPHYRUM)
        {
            optiones->visus_liber = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-resumere") == ZEPHYRUM)
        {
            optiones->resumere = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-altitudo") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ALTITUDO_MINIMA,
                ALTITUDO_MAXIMA, &optiones->altitudo);
        }
        alioquin si (strcmp(argv[k], "-secundae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->secundae);
        }
        alioquin si (strcmp(argv[k], "-passus") == ZEPHYRUM)
        {
            s64 ms = ZEPHYRUM;

            bene = _numerum_legere(valor, ZEPHYRUM,
                    PASSUS_FIXUS_MAXIMUS, &ms)
                && passus_fixus_initiare(&optiones->passus,
                    ms > ZEPHYRUM ? ms : PASSUS_FIXUS_ORDINARIUS);
        }
        alioquin si (strcmp(argv[k], "-capturae") == ZEPHYRUM)
        {
            optiones->capturae  = valor;
            bene                = VERUM;
        }
        alioquin si (strcmp(argv[k], "-capturae-via") == ZEPHYRUM)
        {
            optiones->capturarum_basis = valor;
            bene = strlen(valor) < VIA_MAXIMA - XXXII;
        }
        alioquin si (strcmp(argv[k], "-quadra") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I,
                PASSUS_FIXUS_QUADRUM_MAXIMUM, &optiones->quadra);
        }
        alioquin si (strcmp(argv[k], "-fumus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->fumus);
        }
        alioquin si (strcmp(argv[k], "-terrenum") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 2000000000,
                &optiones->terrenum);
        }
        alioquin si (strcmp(argv[k], "-genitor") == ZEPHYRUM)
        {
            bene               = VERUM;
            optiones->genitor  = valor;
        }
        alioquin si (strcmp(argv[k], "-mundus") == ZEPHYRUM)
        {
            bene              = VERUM;
            optiones->mundus  = valor;
        }
        alioquin si (strcmp(argv[k], "-tempus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, III,
                &optiones->tempus);
        }
        alioquin si (strcmp(argv[k], "-semen") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM,
                GENITOR_SEMEN_MAXIMUM, &optiones->semen);
        }
        alioquin si (strcmp(argv[k], "-nix") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->nix);
        }
        alioquin si (strcmp(argv[k], "-hora") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XXIII,
                &optiones->hora);
        }
        alioquin si (strcmp(argv[k], "-dies") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I, 1000000,
                &optiones->dies);
        }
        alioquin si (strcmp(argv[k], "-iter") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, M, &optiones->iter);
        }
        alioquin si (strcmp(argv[k], "-ficta") == ZEPHYRUM)
        {
            optiones->ficta  = valor;
            bene             = valor != NIHIL;
        }
        alioquin si (strcmp(argv[k], "-longinqua") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM,
                TERRENUM_LONGINQUA_RADIUS_MAXIMUS,
                &optiones->longinqua);
        }
        alioquin si (strcmp(argv[k], "-umbrae") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, M,
                &optiones->umbrae);
        }
        alioquin si (strcmp(argv[k], "-acies") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, ACIES_MODI - I,
                &optiones->acies);
        }
        alioquin si (strcmp(argv[k], "-gramen") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, V,
                &optiones->gramen);
        }
        alioquin si (strcmp(argv[k], "-transitus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, CXXVIII,
                &optiones->transitus);
        }
        alioquin si (strcmp(argv[k], "-specula") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, D,
                &optiones->specula);
        }
        alioquin si (strcmp(argv[k], "-suspicere") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XC,
                &optiones->suspicere);
        }
        alioquin si (strcmp(argv[k], "-tempus-anni") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, III,
                &optiones->tempus_anni);
        }
        alioquin si (strcmp(argv[k], "-sonus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, CC,
                &optiones->sonus);
        }
        alioquin si (strcmp(argv[k], "-tempus-dies") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, M,
                &optiones->tempus_dies);
        }
        alioquin si (strcmp(argv[k], "-lactea") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, M,
                &optiones->lactea);
        }
        alioquin si (strcmp(argv[k], "-ventus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->ventus);
        }
        alioquin si (strcmp(argv[k], "-gramen-densitas") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XVI,
                &optiones->gramen_densitas);
        }
        alioquin si (strcmp(argv[k], "-castellum") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 2000000000,
                &optiones->castellum);
        }
        alioquin si (strcmp(argv[k], "-castelli-genus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, IV,
                &optiones->castelli_genus);
        }
        alioquin si (strcmp(argv[k], "-castelli-aetas") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, XVI,
                &optiones->castelli_aetas);
        }
        alioquin si (strcmp(argv[k], "-castelli-distantia")
                     == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, 2000,
                &optiones->castelli_distantia);
        }
        alioquin si (strcmp(argv[k], "-castelli-lapis") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, II,
                &optiones->castelli_lapis);
        }
        alioquin si (strcmp(argv[k], "-castella") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->castella);
        }
        alioquin si (strcmp(argv[k], "-castelli-textura") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->castelli_textura);
        }
        alioquin si (strcmp(argv[k], "-pulvis") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->pulvis);
        }
        alioquin si (strcmp(argv[k], "-aura") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, AURA_GENERA - I,
                &optiones->aura);
        }
        alioquin si (strcmp(argv[k], "-nubes") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, C,
                &optiones->nubes);
        }
        alioquin si (strcmp(argv[k], "-cadentia") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->cadentia);
        }
        alioquin si (strcmp(argv[k], "-additamentum") == ZEPHYRUM)
        {
            bene = valor
                && optiones->additamentorum < ADDITAMENTA_MAXIMA;
            si (bene)
            {
                optiones->additamenta[optiones->additamentorum++] =
                    valor;
            }
        }
        alioquin si (strcmp(argv[k], "-editiones") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, I,
                &optiones->editiones);
        }
        alioquin si (strcmp(argv[k], "-rogationes") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, II,
                &optiones->rogationes);
        }
        alioquin si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
        {
            /* pictura per machinam in fenestra quae non monstratur */
            bene = _magnitudinem_legere(valor,
                &optiones->occulta_latitudo,
                &optiones->occulta_altitudo);
            optiones->in_fenestra  = VERUM;
            optiones->machina      = VERUM;
        }
        alioquin si (strcmp(argv[k], "-gyrus") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, CCCLIX,
                &optiones->gyrus);
        }
        alioquin si (strcmp(argv[k], "-inclinatio") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, -V, LX,
                &optiones->inclinatio);
        }
        alioquin si (strcmp(argv[k], "-minuta") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, LIX,
                &optiones->minuta);
        }
        alioquin si (strcmp(argv[k], "-oves") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, ZEPHYRUM, II,
                &optiones->oves);
        }
        alioquin si (strcmp(argv[k], "-operarii") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, -I, OPIFICES_OPERARII_MAXIMI,
                &optiones->operarii);
        }
        alioquin si (strcmp(argv[k], "-radius") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, I,
                TERRENUM_TESSERAE_RADIUS_MAXIMUS, &optiones->radius);
        }
        alioquin si (strcmp(argv[k], "-plaga") == ZEPHYRUM)
        {
            bene = VERUM;
            si (strcmp(valor, "palus") == ZEPHYRUM)
            {
                optiones->plaga = TERRENUM_PLAGA_PALUS;
            }
            alioquin si (strcmp(valor, "pinetum") == ZEPHYRUM)
            {
                optiones->plaga = TERRENUM_PLAGA_PINETUM;
            }
            alioquin
            {
                bene = FALSUM;
            }
        }
        alioquin si (strcmp(argv[k], "-volumen") == ZEPHYRUM)
        {
            optiones->via_voluminis  = valor;
            bene                     = VERUM;
        }
        alioquin si (strcmp(argv[k], "-res") == ZEPHYRUM)
        {
            optiones->via_rerum  = valor;
            bene                 = VERUM;
        }
        alioquin si (strcmp(argv[k], "-soni") == ZEPHYRUM)
        {
            optiones->via_sonorum  = valor;
            bene                   = VERUM;
        }
        alioquin si (strcmp(argv[k], "-limen-imago") == ZEPHYRUM)
        {
            optiones->via_liminis_imaginis  = valor;
            bene                            = VERUM;
        }
        alioquin si (strcmp(argv[k], "-limen") == ZEPHYRUM)
        {
            optiones->via_liminis  = valor;
            bene                   = VERUM;
        }
        alioquin si (strcmp(argv[k], "-imago") == ZEPHYRUM)
        {
            optiones->via_imaginis  = valor;
            bene                    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-initium-x") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, -INITIUM_MAXIMUM,
                INITIUM_MAXIMUM, &optiones->initium_x);
        }
        alioquin si (strcmp(argv[k], "-initium-z") == ZEPHYRUM)
        {
            bene = _numerum_legere(valor, -INITIUM_MAXIMUM,
                INITIUM_MAXIMUM, &optiones->initium_z);
        }
        alioquin si (strcmp(argv[k], "-acta") == ZEPHYRUM)
        {
            optiones->acta  = valor;
            bene            = strlen(valor) < VIA_MAXIMA - XXXII;
        }
        si (!bene)
        {
            redde FALSUM;
        }
        k++;
    }
    redde VERUM;
}

/* RES ABSENTES statim initio nominantur (etiam ubi sonus tacet): soni
 * quorum plagula deest et personae quae in volumine desunt. Ludus
 * pergit. Cum omnia adsunt linea una est */
interior vacuum
_res_nuntiare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    /* personae domus: index bibliotheca_rerum.stml */
    hic_manens constans character* constans PERSONAE[] = {
        "mushroom", "child-aviator", "dragon-giraffe", "fox-tinkerer",
        "rabbit-seamstress", "raccoon-wizard", "sheep", "stone-golem"
    };
    constans SonusLociStratum* strata;
                          Xar* inscriptae;
                    character  via[DXII];
                          i32  soni    = ZEPHYRUM;
                          i32  desunt  = ZEPHYRUM;
                          i32  n;
                          i32  k;
                          i32  m;

    si (   cursus->bibliotheca.origo != BIBLIOTHECA_RERUM_NULLA
        && !cursus->bibliotheca.adest)
    {
        imprimere("ambulator: res: BIBLIOTHECA ABEST: %s (%s)\n",
            cursus->bibliotheca.radix,
            bibliotheca_rerum_originis_titulus(
                cursus->bibliotheca.origo));
    }
    strata = sonus_loci_strata_ordinaria(&n);
    per (k = ZEPHYRUM; k <= n; k++)
    {
        constans character* fons = k < n ? strata[k].fons : "ovis";

        /* fons idem in stratis pluribus semel numeratur */
        per (m = ZEPHYRUM; m < k; m++)
        {
            si (strcmp(strata[m].fons, fons) == ZEPHYRUM)
            {
                frange;
            }
        }
        si (m < k)
        {
            perge;
        }
        soni++;
        si (!_soni_viam_invenire(cursus, fons, via,
                (i32)magnitudo(via)))
        {
            desunt++;
            imprimere("ambulator: res: SONUS DEEST: %s (%s)\n", fons,
                via);
        }
    }
    imprimere("ambulator: res: soni %u ex %u, bibliotheca %s%s%s\n",
        (insignatus integer)(soni - desunt), (insignatus integer)soni,
        bibliotheca_rerum_originis_titulus(cursus->bibliotheca.origo),
        cursus->bibliotheca.adest ? " " : "",
        cursus->bibliotheca.adest ? cursus->bibliotheca.radix : "");
    inscriptae  = statuae_enumerare(cursus->volumen, cursus->piscina);
    desunt      = ZEPHYRUM;
    n           = (i32)(magnitudo(PERSONAE) / magnitudo(PERSONAE[0]));
    per (k = ZEPHYRUM; k < n; k++)
    {
        b32 adest = FALSUM;

        per (m = ZEPHYRUM; inscriptae && m < xar_numerus(inscriptae);
            m++)
        {
            constans StatuaeInscriptio* x = (constans
                StatuaeInscriptio*)xar_obtinere(inscriptae, m);

            si (   x->genus == STATUAE_GENUS_STATUA
                && chorda_aequalis_literis(x->titulus, PERSONAE[k]))
            {
                adest = VERUM;
                frange;
            }
        }
        si (!adest)
        {
            desunt++;
            imprimere("ambulator: res: PERSONA DEEST: %s\n",
                PERSONAE[k]);
        }
    }
    imprimere("ambulator: res: personae %u ex %u in %s\n",
        (insignatus integer)(n - desunt), (insignatus integer)n,
        optiones->via_voluminis);
    si (desunt > ZEPHYRUM)
    {
        imprimere("ambulator: res: volumen plenum strue:"
            " ./tools/ambulator_volumen.sh VIA, deinde -volumen VIA\n");
    }
}

interior b32
_currere (
               Cursus* cursus,
    constans Optiones* optiones)
{
    b32 bene;

    cursus->volumen = filum_existit(optiones->via_voluminis)
        ? volumen_aperire(cursus->piscina, optiones->via_voluminis)
        : NIHIL;
    si (!cursus->volumen)
    {
        fprintf(stderr, "ambulator: volumen '%s' aperiri non potest;"
            " strue: ./tools/mundus_volumen.sh\n",
            optiones->via_voluminis);
        redde FALSUM;
    }
    cursus->sonus_via = optiones->via_sonorum;
    (vacuum)bibliotheca_rerum_aperire(&cursus->bibliotheca,
        optiones->via_rerum,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    _res_nuntiare(cursus, optiones);
    thema_initiare();
    moderamen_initiare(&cursus->moderamen);
    _notare(cursus, "initium");
    bene = optiones->fumus > ZEPHYRUM
        ? _fumare(cursus, optiones->fumus, (i32)optiones->altitudo)
        : _vivere(cursus, optiones);
    si (bene)
    {
        _finem_notare(cursus);
    }
    bene = _capturas_iudicare(cursus) && bene;
    si (   bene && optiones->via_imaginis && !cursus->imago_scripta
        && !ludus_fenestra_imaginem_scribere(cursus->ludus,
               optiones->via_imaginis))
    {
        fprintf(stderr, "ambulator: imago '%s' scribi non potest\n",
            optiones->via_imaginis);
        bene = FALSUM;
    }
    si (cursus->ludus)
    {
        ambulator_dimittere(&cursus->ambulator);
    }
    volumen_claudere(cursus->volumen);
    redde bene;
}

/* tabula communis cum additamentis et editionibus. Vitia nominantur;
 * FALSUM si modulus aut additamentum recusatur */
interior b32
_constitutionem_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    AmbulatorConstitutioOptiones  o;
                             Xar* vitia;
                             b32  bene;
                             b32  editiones;
                             i32  i;

    editiones = optiones->editiones >= ZEPHYRUM
        ? optiones->editiones > ZEPHYRUM
        : !cursus->passus.activus && !cursus->fumat
            && optiones->fumus == ZEPHYRUM;
    o.viae    = optiones->additamenta;
    o.viarum  = optiones->additamentorum;
    o.via_editionum  = editiones
        && filum_directorium_creare_si_necesse(EDITIONUM_DIRECTORIUM)
        ? EDITIONUM_VIA : NIHIL;
    bene = ambulator_constitutionem_creare(&cursus->constitutio, &o,
        cursus->piscina, &vitia);
    per (i = ZEPHYRUM; i < xar_numerus(vitia); i++)
    {
        chorda* v = (chorda*)xar_obtinere(vitia, i);

        fprintf(stderr, "ambulator: %.*s\n", (integer)v->mensura,
            (character*)v->datum);
    }
    redde bene;
}

/* -rogare: ambulatorem currentem rogare et responsum imprimere */
interior integer
_rogare (
    constans character* verbum)
{
    hic_manens character responsum[ROGATIONUM_RESPONSUM * II];

    si (auscultator_rogare(ROGATIONUM_VIA, verbum, responsum,
            ROGATIONUM_RESPONSUM * II) < ZEPHYRUM)
    {
        fprintf(stderr, "ambulator: nullus ambulator respondet (%s)\n",
            ROGATIONUM_VIA);
        redde I;
    }
    imprimere("%s", responsum);
    redde ZEPHYRUM;
}

s32
principale (
      integer   argc,
    character** argv)
{
    Optiones  optiones;
     Piscina* piscina;
      Cursus* cursus;
         b32  bene;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_ambulator))
    {
        redde ZEPHYRUM;
    }
    si (argc == III && strcmp(argv[I], "-rogare") == ZEPHYRUM)
    {
        redde _rogare(argv[II]);
    }
    si (   !_optiones_legere(argc, argv, &optiones)
        || !_passum_iudicare(&optiones))
    {
        redde usum_imprimere();
    }
    si (optiones.ad_castellum && optiones.terrenum >= ZEPHYRUM)
    {
        _initium_ad_castellum(&optiones);
    }
    si (   optiones.acta
        && !filum_directorium_creare_si_necesse(optiones.acta))
    {
        fprintf(stderr, "ambulator: directorium '%s' creari non"
            " potest\n", optiones.acta);
        redde I;
    }
    piscina = piscina_generare_dynamicum("ambulator",
        MENSURA_PISCINAE);
    cursus = piscina ? (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(Cursus), VIII) : NIHIL;
    si (!cursus)
    {
        fprintf(stderr, "ambulator: memoria deest\n");
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina           = piscina;
    cursus->intern            = internamentum_creare(piscina);
    cursus->acta              = optiones.acta;
    cursus->initium_ms        = fenestra_tempus_ms();
    cursus->capturarum_basis  = optiones.capturarum_basis;
    cursus->passus            = optiones.passus;
    cursus->ludi_initium = cursus->passus.activus
        ? cursus->passus.nunc : cursus->initium_ms;
    bene = _constitutionem_parare(cursus, &optiones)
        && _currere(cursus, &optiones);
    ambulator_constitutionem_destruere(&cursus->constitutio);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
