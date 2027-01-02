/* tools/harena.c - HARENA: conclave certaminis
 *
 * Ludus parvus machinae Ginger Ale: conclave unum, oculus fixus
 * obliquus, athleta unus, limaces quae in duas partiuntur. Certamen
 * ipsum in lib/pugna.c est (sine pictura); hic main, ansa, scriptura.
 *
 * Usus:
 *   bin/harena [-persona TITULUS] [-magnitudo LxA] [-res RADIX]
 *              [-numeri VIA] [-acta VIA] [-inscribe VIA] [-semen N]
 *              [-automaton] [-fixus] [-occulta] [-quadra N]
 *              [-capturae A,B,C] [-basis VIA] [-rogationes 0|1|VIA]
 *              [-volume 0..100] [-hypogeum | -gigas |
 *              -truces 1..3] [-saltus]
 *              [-circus] [-vorago] [-alchemista] [-ludicrum] [-bellum]
 *              [-bellum-altum] [-turba]
 *              [-duo] [-qualitas S] [-charta N]
 *   bin/harena -rogare VERBA   ludum currentem rogare aut mutare
 *
 * Claves: sagittae aut WASD; J aut X ferit; spatium salit (et in aere
 * J: impressio); K aut C fugit; F personam mutat; Tab numeros aperit; P
 * aut Esc pausa; R iterum; Q in pausa exit. Moderamen: baculus, X
 * ferit, A salit, B fugit, Y et umeri persona, view numeri, menu pausa.
 *
 * -hypogeum: non conclave cum undis, sed sola generata sub castello:
 * clavem quaere, portam aperi, scala descende ad solum inferius.
 * -solum N a profunditate N, in solo eodem quod descendens invenit
 * (fortasse a latere, voragine, bello); cum -cubiculum: hypogeum
 * solitum. -cubiculum ROOM in cubiculo tali incipit
 * (pillars narrow ledges bridges hall barrels shrine treasure jumps
 * boss gate key hoist stairs camp): semen proximum quod tale habet.
 * Creaturae victae glandes spargunt; mercator in castris res tres
 * vendit (lib/harena_merces.c). -glandes N: cum N glandibus incipit,
 * -asseclae N: cum N bestiolis, -formae: variis.
 * Leges in lib/harena_hypogeum.c, pictura in harena_hypogeum_pictura.
 *
 * GLANS IACTA (lib/harena_iactus.c), in hypogeo solo: mus petit et
 * bulla eius iacit; L aut V hostem proximum petit; moderamen: baculus
 * dexter petit, bullae trahendae iaciunt. Modi in tabella (Tab), aut
 * -modi split,bounce,big,sprout,frost,fire,electric (quotlibet): quasi
 * in tabella accensi;
 * ARTES (T): arbor in qua lusor modos punctis emit, lib/artes.c;
 * -fauces N: cum re "Hungry hole" N vicibus empta incipit: H aut
 * baculus sinister pressus lusorem N vicibus per solum foramen facit
 * (lib/harena_fauces.c);
 * -artes N: lusor primus vexilla N (iactus.h) habet, lima non tangitur;
 * -pagina 1|2|3: tabella eius patet (arbor, servatae, liber);
 * tum -automaton quoque iacit.
 *
 * SOLA A LATERE: ex solis hypogei quaedam (numerus harena.saltus.per)
 * sicut saltator luduntur (lib/harena_saltus.c). -saltus: hypogeum
 * statim a tali solo incipit (cum -solum N: profunditate N).
 * -carrus: item, sed in carro fossorio (lib/harena_carrus.c).
 * -semitae: ut -carrus, sed statim ante viam triplicem quae a tergo
 * spectatur (lib/harena_semitae.c). -flexae, -fractae, -divisae: ante
 * partem eius quae flectitur, cui semitae desunt, quae dividitur.
 * -circus: item, sed certamen vehiculorum (lib/harena_circus.c; numerus
 * harena.circus.per; ipsa vehicula: vehiculum.*).
 * -vorago: item, sed lusor foramen est quod mensam, deinde cameram
 * et aulam gigantis devorat (lib/harena_vorago.c; numerus
 * harena.vorago.per). -alchemista: vorago in officina alchemistae.
 * -ludicrum: vorago in castello ligneo (numerus harena.ludicrum.per).
 * Quale solum quodque sit cum descenditur: lib/harena_ordo.c.
 * -bellum: item, sed campus belli: flumen hostium, turres sociae,
 * signum defendendum (lib/harena_bellum.c; numerus
 * harena.bellum.per).
 * -turba: item, sed campus turbae: hostes undique per minutas quinque
 * (lib/harena_turba.c; numeri harena.turba.per, harena.turba.puncta).
 *
 * -gigas: hostis unus ingens in conclavi suo (lib/gigas.c, pictura in
 * harena_gigas_pictura): saxa vita, undas transsili, fessum feri.
 * -truces N: truces unus ad tres ibidem (lib/gigantes.c)
 *
 * -insidiae: aula latior; lusor evanescit, saxa, dolia, funes ponit et
 * catena una omnes hostes tollit (lib/harena_insidiae.c)
 * -furtum: lusor rapulum est et corvo tres res a monstris furatur
 * (lib/harena_furtum.c)
 *
 * NUMERI certaminis dum luditur mutantur: in tabella (Tab) aut per
 *   bin/harena -rogare "pone pugna.limax.vita 6"
 * Mutata in build/harena/numeri.volumen manent (-numeri VIA: alibi).
 * Cursus certi (-fixus, -acta, -automaton cum -quadra) ea non tangunt.
 *
 * -inscribe acta scribit quae cursum eundem ad bitum iterant, cum
 * semine et numeris mutatis.
 * Exitus: 0 | 1 fractum | 2 usus pravus.
 */

/* <aedilis obiectum="build/fabrica/provenientia/harena.c"/> */

#include "latina.h"
#include "auscultator.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "chorda.h"
#include "constitutio.h"
#include "constitutio_acta.h"
#include "ambulator_defectus.h"
#include "ambulator_electio_scaena.h"
#include "artes.h"
#include "constitutio_tabella.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "harena_acta.h"
#include "harena_apparatus.h"
#include "harena_arbor.h"
#include "harena_artes.h"
#include "harena_conclave.h"
#include "harena_fenestra.h"
#include "harena_lumen.h"
#include "gigantes.h"
#include "gigas.h"
#include "harena_gigas_pictura.h"
#include "harena_furti_pictura.h"
#include "harena_furtum.h"
#include "harena_insidiae.h"
#include "harena_insidiae_pictura.h"
#include "harena_descensus.h"
#include "harena_descensus_pictura.h"
#include "harena_scriptura.h"
#include "harena_mores.h"
#include "personae_ludi.h"
#include "harena_pictura.h"
#include "harena_musica.h"
#include "harena_reditus.h"
#include "harena_sonus.h"
#include "harena_electio.h"
#include "harena_personae.h"
#include "harena_tactus.h"
#include "harena_tactus_descensus.h"
#include "hora_hybrida.h"
#include "horologium_ludi.h"
#include "hypogeum_constitutio.h"
#include "introitus.h"
#include "lectiones.h"
#include "moderamen_tactile_pictura.h"
#include "opifices.h"
#include "pictura_constitutio.h"
#include "pictura_qualitas.h"
#include "piscina.h"
#include "provenientia.h"
#include "pugna.h"
#include "pugna_automaton.h"
#include "pugna_constitutio.h"
#include "rogationes.h"
#include "statua_glb.h"
#include "vehiculum_constitutio.h"
#include "volumen.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_harena;

#define DIRECTORIUM           "build/harena"
#define ROGATIONUM_VIA        "build/harena/portus.txt"
#define NUMERORUM_VIA         "build/harena/numeri.volumen"
/* -mensura: celeritas in machina ubi nemo terminale videt */
#define MENSURAE_VIA          "build/harena/mensura.txt"
#define MENSURAE_SPATIUM      20000    /* ms */
#define MENSURAE_LINEAE       CC
#define DEFECTUUM_VIA         "build/harena/defectus.acta"
#define PERSONAE_QUADRA       CL
#define GRADUS_PER_SECUNDAM   LX
#define GRADUS_PER_QUADRUM    V
#define TABELLAE_LINEAE       XIII

/* quae lusor in tabella Anglice legit */
hic_manens constans TabellaInscriptio INSCRIPTIONES[] = {
    { PICTURA_TUBERIS_VALOR, "Picture", "full", "potato" },
    { PICTURA_ACUMINIS_VALOR, "Sharpness", NIHIL, NIHIL }
};
#define IUSSUM_MAXIMUM        CC
/* nota acuminis in schirmate */
#define ACUMINIS_QUADRA       CXX
/* post finem: tot gradus antequam bulla iterum incipiat */
#define FINIS_GRADUS          XLV
/* mus tot gradus immotus: via glandis evanescit */
#define MURIS_GRADUS          CL
/* clavis tenta in tabella: post moram repetit */
#define REPETITIO_MORA        XX
#define REPETITIO_GRADUS      III
/* sola latiora quam conclave: plus videtur */
#define HYPOGEI_PROSPECTUS    1.2f
#define GIGANTIS_PROSPECTUS   1.4f
#define INSIDIARUM_PROSPECTUS 1.35f
#define CATENAE_RECESSUS      0.75f      /* catena tota videtur */

nomen structura {
    constans character* persona;
    constans character* res;
    constans character* numeri;
    constans character* acta;
    constans character* inscribe;
    constans character* rogare;
    constans character* portus;            /* rogationum */
    constans character* capturae;
    constans character* basis;
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;
                   i32  semen;         /* 0: ex tempore */
                   f32  volumen;
                   b32  automaton;
                   b32  tactus;
                   b32  pergere;
                   b32  mensura;
                   b32  electio;       /* index personarum */
                   b32  fixus;
                   b32  occulta;
                   b32  rogationes;
                   b32  hypogeum;
                   b32  saltus;
                   b32  carrus;
                   b32  semitae;
                   i32  semitarum_genus;
                   b32  circus;
                   b32  vorago;
                   b32  officina;
                   b32  ludicra;
                   b32  bellum;
                   b32  bellum_altum;
                   b32  turba;
                   b32  gigas;
                   i32  trucum;         /* 0: gigas lapideus */
                   b32  insidiae;
                   b32  furtum;
                   b32  duo;
                   s32  solum;          /* profunditas initii */
                   s32  glandes;
                   s32  asseclae;
                   s32  fauces;
                   b32  formae;
    constans character* cubiculum;     /* ubi incipiendum; NIHIL */
    constans character* modi;          /* iactus */
    constans character* qualitas;      /* pictura_qualitas.h */
                   s32  lumen;         /* 0: solitum; 1 .. 5: verum,
                                        * claritate crescente; -I:
                                        * "pictura.lumen" valet, nisi
                                        * cursus certus est */
                   i32 charta;        /* graphica; 0: ordinaria */
                   i32 pannus;        /* 0: laxa nisi -fixus; I laxa;
                                        * II rigida */
                   i32 artes;         /* vexilla; 0: nullae */
                   i32 arcus;         /* idem, arcus */
                   b32 cum_arcu;      /* arcus in manu */
                   i32 ictus;         /* idem, ictuum */
                   i32 pagina;        /* tabellae artium patentis */
} Optiones;

nomen structura {
               Piscina* piscina;
                 Pugna  pugna;
                 Pugna  prior;
            PugnaMores  mores;
           HarenaMores  visus;
          PicturaMores  picturae;
                   b32  tuber;           /* pictura simplex valet */
                   f32  scala;           /* quae in pictrice valet */
                   i32  acuminis_quadra; /* nota clavis F9 manet */
                   b32  qualitas_data;   /* -qualitas vincit */
         HypogeumMores  incolarum;
                   b32  in_hypogeo;     /* pro conclavi */
       HarenaDescensus  descensus;
HarenaDescensusPictura  descensus_pictura;
                   b32  ab_saltu;       /* ludus a solo a latere
                                         * incipit */
                    s32  saltus_primus;  /* profunditas eius */
                    b32  ab_carro;       /* item in carro */
                    b32  ab_semitis;     /* ... ante viam triplicem */
                    i32  semitarum_genus;   /* ... ante partem eius */
                    b32  ab_circo;       /* item in circo */
                    b32  ab_furto;
                    b32  ab_voragine;    /* item foramine */
                    b32  ludicra;        /* cum castellis ligneis */
                    b32  ab_bello;       /* item in campo belli */
                    b32  altum;          /* cum ducibus */
                    b32  ab_turba;       /* item in campo turbae */
                    b32  in_gigante;     /* pro conclavi */
               Gigantes  gigantes;
             GigasMores  gigantis;
             GigasMores  truces;
                    i32  trucum;         /* 0: gigas lapideus */
     HarenaGigasPictura* gigantis_pictura;
                    b32  in_insidiis;    /* pro conclavi */
         HarenaInsidiae  insidiae;
HarenaInsidiarumPictura* insidiarum_pictura;
                    b32  in_furto;       /* lusor rapulum est */
           HarenaFurtum  furtum;
     HarenaFurtiPictura* furti_pictura;
                    i32  genera_petita;  /* genus in manu: tot gradus
                                          * adhuc promovendum */
        HarenaScriptura  scriptor;
ModeramenTactilePictura  tactus;       /* bullae in vitro */
      HarenaMercesMores  mercium;
      HarenaFaucesMores  faucium;
          VehiculiMores  vehiculorum;
                    s32  glandes;        /* initio ludi */
                    s32  asseclae;       /* item */
                    s32  usus_faucium;   /* item: quotiens foramen */
                    b32  formae;         /* item: variae */
                    i32  athletarum;
                    b32  socius_abest;   /* moderamen eius seiunctum */
                    f32  recessus;       /* oculi, cum duo distant */
            Constitutio* tabula;
        ConstitutioActa* numeri;
                    /* umbrae focorum omnium quadrorum */
                    f64  facies_focorum;
                    f64  trianguli_focorum;
                Volumen* volumen;
     ConstitutioTabella  tabella;
         HarenaFenestra  fenestra;
      AmbulatorDefectus  defectus;
                    i32  nimiae_dictae;    /* plurimae nuntiatae */
                    i32  omissae_dictae;
                    i32  omissae_priores;  /* summa quadri prioris */
          HarenaPictura* pictura;
            HarenaLumen* lumen;          /* NIHIL: sine -lumen */
                    f64  machinae_ms[PICTRIX_HOROLOGIA];
                    i32  machinae_lecta;
               Opifices* opifices;
            HarenaSonus  sonus;
               ActaLudi  acta;
                    b32  acta_dantur;
               ActaLudi  inscripta;
                    b32  inscribitur;
         HorologiumLudi  tempus;
         QuadrorumCauda  cauda;
            PassusFixus  passus;        /* indices capturarum */
                Captura  captura;
             Rogationes  rogationes;
              character  petita[CAPTURA_TITULUS_MAXIMUS];
        TabulaPixelorum* scriptura;
        QuadrorumCensus  census;
                    b32  automaton;
                    b32  automaton_iacit;
                    b32  pausa;
                    b32  tabella_patet;
                    i32  tenta_gradus;  /* clavis tabellae */
                  Artes  artes;
            HarenaArtes  liber;
            HarenaArbor  arbor;
       ExperientiaMores  artium;
       ExperientiaVisus  experientia;
                    b32  artes_manent;  /* in lima servantur */
                    b32  artes_omnes;   /* puncta omnia: -artes, acta */
      HarenaIactusMores  iactuum;
    HarenaElementaMores  elementorum;
                    i32  mus_gradus;    /* mus adhuc petit; 0: non */
                    i32  persona[PUGNA_ATHLETAE];
                    i32  persona_quadra;  /* titulus adhuc monstratur */
                    i32  persona_mutata;  /* cuius titulus */
                    i32  semen;
                    b32  semen_datum;
                    i32  mensurae;      /* lineae adhuc licitae; 0: non
                                         * metitur */
                    s64  mensurae_ms;
                    s64  mensurae_pessimum;
                    i32  mensurae_quadra;
                    b32  iterum_petitur; /* digitus "New run" semel
                                         * tetigit */
                    b32  cursus_manet;  /* -pergere: solum quodque novum
                                         * in viae.cursus */
                    i32  finis_gradus;  /* post exitum pugnae */
     HarenaPersonaeViae  viae;          /* artes et cursus lusoris */
          HarenaElectio  electio;
 AmbulatorElectioScaena* electionis_scaena;  /* NIHIL: sine indice */
                    f32  electionis_mundi;
                    i32  locus;         /* persona quae luditur;
                                         * HARENA_PERSONARUM_LOCULI:
                                         * nulla */
                    b32  abeundum;      /* ad indicem personarum */
                    i32  victoriae;
                    b32  exeundum;
                    b32  fractum;
                    i32  quadra;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: harena [-persona NAME] [-magnitudo WxH]\n"
        "              [-res DIR] [-numeri FILE] [-acta FILE]\n"
        "              [-inscribe FILE] [-semen N] [-automaton]\n"
        "              [-fixus] [-occulta] [-tactus] [-pergere] [-mensura]\n"
        "              [-electio (start with the list of characters)]\n"
        "              [-quadra N]\n"
        "              [-capturae A,B,C] [-basis PATH]\n"
        "              [-rogationes 0|1|FILE] [-volume 0..100]\n");
    fprintf(stderr,
        "              [-hypogeum [-duo] [-solum N]\n"
        "               [-cubiculum ROOM | -saltus | -carrus | -semitae"
        " | -flexae | -fractae | -divisae"
        " | -circus | -vorago | -alchemista | -ludicrum | -bellum"
        " | -bellum-altum"
        " | -turba]\n"
        "               [-fauces N (H: be a hole, N times a floor)]\n");
    fprintf(stderr,
        "               [-glandes N] [-modi split,bounce,big,sprout,\n"
        "                frost,fire,electric,frost-barrels]\n"
        "               [-artes SKILLS] [-arcus SKILLS]\n"
        "               [-ictus SKILLS] [-pagina 1|2|3|4|5]\n"
        "               [-asseclae N [-formae]]"
        " [-lumen 0..5 (0 old, else real light; F7 F8 F9)]]\n");
    fprintf(stderr,
        "              [-gigas [-duo]] [-truces 1..3 [-duo]]"
        " [-insidiae] [-furtum]\n"
        "              [-pannus 0|1: stiff or loose jackets; loose unless"
        " -fixus]\n"
        "       harena -rogare WORDS\n"
        "characters: fox rabbit golem raccoon giraffe mushroom aviator"
        " meerkat salamander arctic-fox dragon-wizard unicorn\n");
    redde II;
}

interior b32
_textus_optionis (
               Optiones* o,
     constans character* titulus,
     constans character* valor)
{
                   structura {
        constans character*  titulus;
        constans character** locus;
    } tabula[XI];
    i32 k;

    tabula[ZEPHYRUM].titulus  = "-persona";
    tabula[ZEPHYRUM].locus    = &o->persona;
    tabula[I].titulus         = "-res";
    tabula[I].locus           = &o->res;
    tabula[II].titulus        = "-numeri";
    tabula[II].locus          = &o->numeri;
    tabula[III].titulus       = "-acta";
    tabula[III].locus         = &o->acta;
    tabula[IV].titulus        = "-inscribe";
    tabula[IV].locus          = &o->inscribe;
    tabula[V].titulus         = "-rogare";
    tabula[V].locus           = &o->rogare;
    tabula[VI].titulus        = "-capturae";
    tabula[VI].locus          = &o->capturae;
    tabula[VII].titulus       = "-basis";
    tabula[VII].locus         = &o->basis;
    tabula[VIII].titulus      = "-cubiculum";
    tabula[VIII].locus        = &o->cubiculum;
    tabula[IX].titulus        = "-modi";
    tabula[IX].locus          = &o->modi;
    tabula[X].titulus         = "-qualitas";
    tabula[X].locus           = &o->qualitas;
    per (k = ZEPHYRUM; k < XI; k++)
    {
        si (strcmp(titulus, tabula[k].titulus) == ZEPHYRUM)
        {
            *tabula[k].locus = valor;
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_numerus_optionis (
               Optiones* o,
     constans character* titulus,
     constans character* valor)
{
    integer a = atoi(valor);
    integer b;

    si (strcmp(titulus, "-magnitudo") == ZEPHYRUM)
    {
        si (   sscanf(valor, "%dx%d", &a, &b) != II || a < 160
            || b < 90
            || a > 7680 || b > 4320)
        {
            redde FALSUM;
        }
        o->latitudo = (i32)a;
        o->altitudo = (i32)b;
        redde VERUM;
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        o->quadra = (i32)a;
        redde a > ZEPHYRUM;
    }
    si (strcmp(titulus, "-pannus") == ZEPHYRUM)
    {
        o->pannus = a ? I : II;
        redde a == ZEPHYRUM || a == I;
    }
    si (strcmp(titulus, "-charta") == ZEPHYRUM)
    {
        o->charta = (i32)a;
        redde a >= ZEPHYRUM && a < XVI;
    }
    si (strcmp(titulus, "-semen") == ZEPHYRUM)
    {
        o->semen = (i32)a;
        redde a > ZEPHYRUM;
    }
    si (strcmp(titulus, "-artes") == ZEPHYRUM)
    {
        o->artes = (i32)a;
        redde a > ZEPHYRUM;
    }
    si (strcmp(titulus, "-arcus") == ZEPHYRUM)
    {
        o->arcus     = (i32)a;
        o->cum_arcu  = VERUM;
        redde a >= ZEPHYRUM;
    }
    si (strcmp(titulus, "-ictus") == ZEPHYRUM)
    {
        o->ictus = (i32)a;
        redde a > ZEPHYRUM;
    }
    si (strcmp(titulus, "-lumen") == ZEPHYRUM)
    {
        o->lumen = (s32)a;
        redde a >= ZEPHYRUM && a <= V;
    }
    si (strcmp(titulus, "-pagina") == ZEPHYRUM)
    {
        o->pagina = (i32)a;
        redde a > ZEPHYRUM && a <= (integer)ARTES_PAGINAE;
    }
    si (strcmp(titulus, "-solum") == ZEPHYRUM)
    {
        o->solum = (s32)a;
        redde a > ZEPHYRUM && a <= M;
    }
    si (strcmp(titulus, "-asseclae") == ZEPHYRUM)
    {
        o->asseclae = (s32)a;
        redde a >= ZEPHYRUM && a <= (integer)ASSECLAE_MAXIMUS;
    }
    si (strcmp(titulus, "-fauces") == ZEPHYRUM)
    {
        o->fauces = (s32)a;
        redde a >= ZEPHYRUM && a <= XCIX;
    }
    si (strcmp(titulus, "-glandes") == ZEPHYRUM)
    {
        o->glandes = (s32)a;
        redde a >= ZEPHYRUM && a <= PECULIUM_SUMMA;
    }
    si (strcmp(titulus, "-volume") == ZEPHYRUM)
    {
        o->volumen = (f32)atof(valor) / 100.0f;
        redde o->volumen >= 0.0f && o->volumen <= 1.0f;
    }
    si (strcmp(titulus, "-rogationes") == ZEPHYRUM)
    {
        /* via propria: ludus alius apertus non turbatur */
        o->rogationes  = strcmp(valor, "0") != ZEPHYRUM;
        o->portus      = strcmp(valor, "0") == ZEPHYRUM
            || strcmp(valor, "1") == ZEPHYRUM ? ROGATIONUM_VIA : valor;
        redde VERUM;
    }
    redde FALSUM;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->persona     = "fox";
    o->basis       = DIRECTORIUM "/quadrum";
    o->latitudo    = 1280u;
    o->altitudo    = 720u;
    o->rogationes  = VERUM;
    o->portus      = ROGATIONUM_VIA;
    o->volumen     = 0.6f;
    o->lumen       = -I;
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-fixus") == ZEPHYRUM)
        {
            o->fixus = VERUM;
        }
        alioquin si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
        {
            o->occulta = VERUM;
        }
        alioquin si (strcmp(argv[k], "-automaton") == ZEPHYRUM)
        {
            o->automaton = VERUM;
        }
        alioquin si (strcmp(argv[k], "-tactus") == ZEPHYRUM)
        {
            o->tactus = VERUM;
        }
        alioquin si (strcmp(argv[k], "-mensura") == ZEPHYRUM)
        {
            o->mensura = VERUM;
        }
        alioquin si (strcmp(argv[k], "-electio") == ZEPHYRUM)
        {
            o->electio = VERUM;
        }
        alioquin si (strcmp(argv[k], "-pergere") == ZEPHYRUM)
        {
            o->pergere = VERUM;
        }
        alioquin si (strcmp(argv[k], "-hypogeum") == ZEPHYRUM)
        {
            o->hypogeum = VERUM;
        }
        alioquin si (strcmp(argv[k], "-formae") == ZEPHYRUM)
        {
            o->formae    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-saltus") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->saltus    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-carrus") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->carrus    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-semitae") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->carrus    = VERUM;
            o->semitae   = VERUM;
        }
        alioquin si (   strcmp(argv[k], "-flexae")  == ZEPHYRUM
                     || strcmp(argv[k], "-fractae") == ZEPHYRUM
                     || strcmp(argv[k], "-divisae") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->carrus    = VERUM;
            o->semitae   = VERUM;
            o->semitarum_genus  = argv[k][I] == 'd'
                ? (i32)HARENA_SEMITAE_DIVISAE : argv[k][II] == 'l'
                ? (i32)HARENA_SEMITAE_FLEXAE
                : (i32)HARENA_SEMITAE_FRACTAE;
        }
        alioquin si (strcmp(argv[k], "-circus") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->circus    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-bellum") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->bellum    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-bellum-altum") == ZEPHYRUM)
        {
            o->hypogeum      = VERUM;
            o->bellum        = VERUM;
            o->bellum_altum  = VERUM;
        }
        alioquin si (strcmp(argv[k], "-turba") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->turba     = VERUM;
        }
        alioquin si (strcmp(argv[k], "-vorago") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->vorago    = VERUM;
        }
        alioquin si (strcmp(argv[k], "-alchemista") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->vorago    = VERUM;
            o->officina  = VERUM;
        }
        alioquin si (strcmp(argv[k], "-ludicrum") == ZEPHYRUM)
        {
            o->hypogeum  = VERUM;
            o->vorago    = VERUM;
            o->ludicra   = VERUM;
        }
        alioquin si (strcmp(argv[k], "-gigas") == ZEPHYRUM)
        {
            o->gigas = VERUM;
        }
        alioquin si (strcmp(argv[k], "-truces") == ZEPHYRUM)
        {
            o->gigas   = VERUM;
            o->trucum  = I;
            si (   k + I < argc && argv[k + I][ZEPHYRUM] >= '1'
                && argv[k + I][ZEPHYRUM] <= '3'
                && argv[k + I][I]        == '\0')
            {
                o->trucum = (i32)(argv[k + I][ZEPHYRUM] - '0');
                k++;
            }
        }
        alioquin si (strcmp(argv[k], "-insidiae") == ZEPHYRUM)
        {
            o->insidiae = VERUM;
        }
        alioquin si (strcmp(argv[k], "-furtum") == ZEPHYRUM)
        {
            o->furtum = VERUM;
        }
        alioquin si (strcmp(argv[k], "-duo") == ZEPHYRUM)
        {
            o->duo = VERUM;
        }
        alioquin si (   k + I < argc
                     && (_textus_optionis(o, argv[k], argv[k + I])
                     || _numerus_optionis(o, argv[k], argv[k + I])))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "harena: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    si (   (o->solum || o->cubiculum || o->glandes || o->asseclae
        || o->fauces)
        && (!o->hypogeum || o->inscribe))
    {
        fprintf(stderr, "harena: -solum, -cubiculum, -glandes, -fauces"
            " and -asseclae need -hypogeum and cannot be recorded\n");
        redde FALSUM;
    }
    si (o->gigas && o->hypogeum)
    {
        fprintf(stderr, "harena: -gigas, -truces or -hypogeum, not"
            " two of them\n");
        redde FALSUM;
    }
    si (   o->furtum && (o->insidiae || o->gigas || o->hypogeum
        || o->duo))
    {
        fprintf(stderr, "harena: -furtum stands alone, for one"
            " player\n");
        redde FALSUM;
    }
    si (o->insidiae && (o->gigas || o->hypogeum || o->duo))
    {
        fprintf(stderr, "harena: -insidiae stands alone, for one"
            " player\n");
        redde FALSUM;
    }
    si (personam_ludi_invenire(o->persona) >= PERSONAE_LUDI)
    {
        fprintf(stderr, "harena: no character %s\n", o->persona);
        redde FALSUM;
    }
    redde VERUM;
}


/* ==================================================
 * Numeri
 * ================================================== */

interior s64
_nunc (vacuum)
{
    redde (s64)hora_hybrida_physica();
}

interior b32
_tabulam_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    ConstitutioCausa causa;

    causa.textus[ZEPHYRUM]  = '\0';
    cursus->mores           = pugna_mores_ordinarii();
    cursus->visus           = harena_mores_ordinarii();
    cursus->picturae        = pictura_mores_ordinarii();
    cursus->incolarum       = hypogeum_mores_ordinarii();
    cursus->in_hypogeo      = o->hypogeum;
    cursus->gigantis        = gigas_mores_ordinarii();
    cursus->truces          = trux_mores_ordinarii();
    cursus->trucum          = o->trucum;
    cursus->in_gigante      = o->gigas;
    cursus->in_insidiis     = o->insidiae;
    cursus->in_furto        = o->furtum;
    cursus->mercium         = harena_merces_mores_ordinarii();
    cursus->iactuum         = harena_iactus_mores_ordinarii();
    cursus->faucium         = harena_fauces_mores_ordinarii();
    vehiculi_mores_ordinarii(&cursus->vehiculorum);
    cursus->elementorum   = harena_elementa_mores_ordinarii();
    cursus->artium        = experientia_mores_ordinarii();
    cursus->glandes       = o->glandes;
    cursus->asseclae      = o->asseclae;
    cursus->usus_faucium  = o->fauces;
    cursus->formae        = o->formae;
    cursus->tabula        = constitutio_creare(cursus->piscina);
    si (   !cursus->tabula
        /* prima: ordine declarationis in tabella stant */
        || !pictura_constitutio_instituere(cursus->tabula,
            &cursus->picturae, &causa)
        || !experientia_mores_instituere(cursus->tabula,
        &cursus->artium,
            &causa)
        || !harena_iactus_mores_instituere(cursus->tabula,
            &cursus->iactuum, &causa)
        || !harena_elementa_mores_instituere(cursus->tabula,
            &cursus->elementorum, &causa)
        || !pugna_constitutio_instituere(cursus->tabula, &cursus->mores,
            &causa)
        || !harena_mores_instituere(cursus->tabula, &cursus->visus,
            &causa)
        || !hypogeum_constitutio_instituere(cursus->tabula,
            &cursus->incolarum, &causa)
        || !gigas_mores_instituere(cursus->tabula, &cursus->gigantis,
            &causa)
        || !trux_mores_instituere(cursus->tabula, &cursus->truces,
            &causa)
        || !harena_merces_mores_instituere(cursus->tabula,
            &cursus->mercium, &causa)
        || !vehiculum_constitutio_instituere(cursus->tabula,
            &cursus->vehiculorum, &causa)
        || !constitutio_tabella_initiare(&cursus->tabella,
            cursus->tabula, o->circus ? "pictura vehiculum harena"
            : o->hypogeum
            ? "pictura artes iactus elementa pugna harena hypogeum"
              " merces"
            : (o->trucum ? "pictura trux pugna harena" : o->gigas
            ? "pictura gigas pugna harena" : "pictura pugna harena")))

    {
        fprintf(stderr, "harena: %s\n", causa.textus);
        redde FALSUM;
    }
    constitutio_tabella_inscribere(&cursus->tabella, INSCRIPTIONES,
        (i32)(magnitudo(INSCRIPTIONES)
            / magnitudo(INSCRIPTIONES[ZEPHYRUM])));
    (vacuum)constitutio_ligata_scribere(cursus->tabula, VERUM);
    redde VERUM;
}

/* numeri antea mutati redeunt; sine plagula ludus ordinariis pergit */
interior vacuum
_numeros_aperire (
               Cursus* cursus,
    constans Optiones* o)
{
    ConstitutioCausa causa;

    si (o->fixus || o->acta || (o->occulta && !o->numeri))
    {
        redde;
    }
    causa.textus[ZEPHYRUM] = '\0';
    cursus->volumen = volumen_aperire_aut_creare(cursus->piscina,
        o->numeri ? o->numeri : NUMERORUM_VIA);
    si (cursus->volumen)
    {
        cursus->numeri = constitutio_acta_aperire(cursus->tabula,
            CONSTITUTIO_MANUS, cursus->volumen, NIHIL, cursus->piscina,
            &causa);
    }
    si (!cursus->numeri)
    {
        imprimere("harena: changed numbers will not be kept: %s\n",
            causa.textus);
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, VERUM);
}

interior vacuum
_iussum_inscribere (
                 Cursus* cursus,
     constans character* linea)
{
    si (   cursus->inscribitur && !acta_ludi_iussum_addere(
        &cursus->inscripta, linea))
    {
        fprintf(stderr, "harena: recording is full\n");
        cursus->inscribitur = FALSUM;
    }
}

/* arbor lusoris in actis est: quid glans faciat ex ea pendet */
interior vacuum
_artes_inscribere (
    Cursus* cursus,
       i32  lusor)
{
    character linea[IUSSUM_MAXIMUM];

    sprintf(linea, "artes %u %u", lusor, cursus->artes.nodi[lusor]);
    _iussum_inscribere(cursus, linea);
}

interior vacuum
_artes_servare (
    Cursus* cursus)
{
    character linea[ARTES_LINEA_MAXIMA];
    character arcus[ARTES_LINEA_MAXIMA];
    character ictus[ARTES_LINEA_MAXIMA];
    character experientia[XXXII];

    si (!cursus->artes_manent)
    {
        redde;
    }
    artes_scribere(&cursus->artes, linea);
    artes_arcum_scribere(&cursus->artes, arcus);
    artes_ictus_scribere(&cursus->artes, ictus);
    sprintf(experientia, "%d", (integer)cursus->artes.experientia);
    si (   !harena_plagulam_substituere(cursus->viae.artes, linea, cursus->piscina)
        || !harena_plagulam_substituere(cursus->viae.arcus, arcus, cursus->piscina)
        || !harena_plagulam_substituere(cursus->viae.ictus, ictus, cursus->piscina)
        || !harena_plagulam_substituere(cursus->viae.experientia, experientia,
            cursus->piscina))
    {
        fprintf(stderr, "harena: cannot write %s\n", cursus->viae.artes);
        cursus->artes_manent = FALSUM;
    }
}

/* puncta gratis ex tabula; pauciora facta nodos adimere possunt */
interior vacuum
_initium_artium_curare (
    Cursus* cursus)
{
    i32 k;

    si (   cursus->artes_omnes
        || !artes_initium_ponere(&cursus->artes,
            cursus->artium.initium))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < ARTES_ARBORES; k++)
    {
        _artes_inscribere(cursus, k);
    }
    _artes_servare(cursus);
}

interior vacuum
_artes_aperire (
               Cursus* cursus,
    constans Optiones* o)
{
    artes_incipere(&cursus->artes);
    harena_artes_incipere(&cursus->liber);
    cursus->artes_manent = !o->fixus && !o->acta && !o->occulta;
    si (cursus->artes_manent && filum_existit(cursus->viae.artes))
    {
        chorda t = filum_legere_totum(cursus->viae.artes, cursus->piscina);

        si (!artes_legere(&cursus->artes, chorda_ut_cstr(t,
            cursus->piscina)))
        {
            fprintf(stderr, "harena: %s: not readable, starting with"
                " a new skill tree; the file stays as it is and skills"
                " are not saved in this run\n", cursus->viae.artes);
            cursus->artes_manent = FALSUM;
        }
    }
    si (cursus->artes_manent && filum_existit(cursus->viae.arcus))
    {
        chorda t = filum_legere_totum(cursus->viae.arcus, cursus->piscina);

        si (!artes_arcum_legere(&cursus->artes, chorda_ut_cstr(t,
            cursus->piscina)))
        {
            fprintf(stderr, "harena: %s: not readable, the bow starts"
                " without skills; the file stays as it is and skills"
                " are not saved in this run\n", cursus->viae.arcus);
            cursus->artes_manent = FALSUM;
        }
    }
    si (cursus->artes_manent && filum_existit(cursus->viae.ictus))
    {
        chorda t = filum_legere_totum(cursus->viae.ictus, cursus->piscina);

        si (!artes_ictus_legere(&cursus->artes, chorda_ut_cstr(t,
            cursus->piscina)))
        {
            fprintf(stderr, "harena: %s: not readable, melee starts"
                " without skills; the file stays as it is and skills"
                " are not saved in this run\n", cursus->viae.ictus);
            cursus->artes_manent = FALSUM;
        }
    }
    si (cursus->artes_manent && filum_existit(cursus->viae.experientia))
    {
        integer numerus = atoi(chorda_ut_cstr(filum_legere_totum(
            cursus->viae.experientia, cursus->piscina), cursus->piscina));

        cursus->artes.experientia = numerus > ZEPHYRUM ? (s32)numerus
            : ZEPHYRUM;
    }
    si (artes_conciliare(&cursus->artes))
    {
        _artes_servare(cursus);
    }
    si (o->artes || o->cum_arcu || o->ictus)
    {
        cursus->artes_manent   = FALSUM;
        cursus->artes_omnes    = VERUM;
        cursus->artes.initium  = (s32)ARTES_PUNCTA_SUMMA;
        (vacuum)artes_ponere(&cursus->artes, ZEPHYRUM, o->artes);
        (vacuum)artes_ponere(&cursus->artes, ARTES_ARCUS(ZEPHYRUM),
            o->arcus);
        (vacuum)artes_ponere(&cursus->artes, ARTES_ICTUS(ZEPHYRUM),
            o->ictus);
        cursus->artes.tela[ZEPHYRUM] = o->cum_arcu ? (i32)TELUM_ARCUS
            : (i32)TELUM_GLANS;
    }
    si (o->pagina)
    {
        harena_arborem_aperire(&cursus->arbor,
            &cursus->fenestra.ligamina, ZEPHYRUM);
        cursus->arbor.tabella.pagina = (ArtesPagina)(o->pagina - I);
    }
}

/* "pone NOMEN VALOR"; valor "ordinarius": editio tollitur */
interior b32
_ponere (
                 Cursus* cursus,
     constans character* linea,
       ConstitutioCausa* causa)
{
  ConstitutioAuctor  auctor;
    ConstitutioGrex* grex;
          character  titulus[C];
          character  valor[C];
                b32  bene;

    si (sscanf(linea, "pone %99s %99s", titulus, valor) != II)
    {
        sprintf(causa->textus, "pone NAME VALUE");
        redde FALSUM;
    }
    memset(&auctor, ZEPHYRUM, magnitudo(auctor));
    auctor.auctor = chorda_ex_literis("iussum", cursus->piscina);
    auctor.tempus = _nunc();
    grex = constitutio_gregem_incipere(cursus->tabula,
        CONSTITUTIO_MANUS, &auctor, cursus->piscina);
    si (!grex)
    {
        sprintf(causa->textus, "out of memory");
        redde FALSUM;
    }
    si (strcmp(valor, "ordinarius") == ZEPHYRUM)
    {
        constitutio_grex_tollere(grex, titulus);
    }
    alioquin
    {
        constitutio_grex_ponere(grex, titulus, constitutio_valor_crudus(
            chorda_ex_literis(valor, cursus->piscina)));
    }
    bene = constitutio_gregem_committere(grex, causa);
    si (bene)
    {
        _iussum_inscribere(cursus, linea);
    }
    redde bene;
}


/* ==================================================
 * Initium
 * ================================================== */

/* "split,big": quasi in tabella accensi */
interior b32
_modos_ponere (
                 Cursus* cursus,
     constans character* modi)
{
    hic_manens constans structura {
        constans character* titulus;
        constans character* iussum;
    } MODI[] = {
        { "split", "pone iactus.finde verum" },
        { "bounce", "pone iactus.resili verum" },
        { "big", "pone iactus.auge verum" },
        { "sprout", "pone iactus.germina verum" },
        { "frost", "pone iactus.frigida verum" },
        { "fire", "pone iactus.ignea verum" },
        { "electric", "pone iactus.fulgens verum" },
        { "frost-barrels", "pone elementa.dolia verum" }
    };
    constans i32 numerus = (i32)(magnitudo(MODI)
        / magnitudo(MODI[ZEPHYRUM]));
    ConstitutioCausa causa;
                 i32 k;

    dum (*modi)
    {
        memoriae_index longitudo = strcspn(modi, ",");

        per (k = ZEPHYRUM; k < numerus; k++)
        {
            si (   strlen(MODI[k].titulus) == longitudo
                && !strncmp(modi, MODI[k].titulus, longitudo))
            {
                frange;
            }
        }
        causa.textus[ZEPHYRUM] = '\0';
        si (   k == numerus || !_ponere(cursus, MODI[k].iussum,
            &causa))
        {
            fprintf(stderr, "harena: -modi %s? %s\n", modi,
                causa.textus);
            redde FALSUM;
        }
        modi += longitudo;
        modi += *modi == ',' ? I : ZEPHYRUM;
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, VERUM);
    redde VERUM;
}

interior b32
_acta_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    chorda textus;

    si (!o->acta)
    {
        redde VERUM;
    }
    textus = filum_legere_totum(o->acta, cursus->piscina);
    si (   !harena_acta_legere(&cursus->acta, textus, cursus->piscina)
        || cursus->acta.gradus == ZEPHYRUM)
    {
        fprintf(stderr, "harena: %s: not a readable run\n", o->acta);
        redde FALSUM;
    }
    cursus->acta_dantur = VERUM;
    redde VERUM;
}

/* oculus in solis lusorem ipsum sequitur */
/* lusor rapulum est, non persona: ludus suus aut solum hypogei */
interior b32
_rapulum_est (
    constans Cursus* cursus)
{
    redde cursus->in_furto || (cursus->in_hypogeo
        && cursus->descensus.in_furto);
}

interior HarenaMores
_visus (
    constans Cursus* cursus)
{
    HarenaMores v = cursus->visus;

    si (cursus->in_hypogeo)
    {
        v.oculi_sequela   = 1.0f;
        v.oculi_altitudo  *= HYPOGEI_PROSPECTUS * (1.0f
            + cursus->recessus);
    }
    si (cursus->in_gigante)
    {
        v.oculi_sequela   = 0.9f;
        v.oculi_altitudo  *= GIGANTIS_PROSPECTUS * (1.0f
            + cursus->recessus);
    }
    si (cursus->in_insidiis)
    {
        v.oculi_sequela   = 0.9f;
        v.oculi_altitudo  *= INSIDIARUM_PROSPECTUS * (1.0f
            + CATENAE_RECESSUS * cursus->insidiae.prospectus);
    }
    si (cursus->in_furto)
    {
        v.oculi_sequela   = 1.0f;
        v.oculi_altitudo  *= HARENA_FURTI_PROSPECTUS;
    }
    redde v;
}

/* gigantis aut trucum in conclavi suo */
interior constans GigasMores*
_mores_gigantis (
    constans Cursus* cursus)
{
    redde cursus->trucum ? &cursus->truces : &cursus->gigantis;
}

interior HarenaDescensusMores
_mores_descensus (
    constans Cursus* cursus)
{
    HarenaDescensusMores m;

    m.pugnae     = &cursus->mores;
    m.incolarum  = &cursus->incolarum;
    m.gigantis   = &cursus->gigantis;
    m.truces     = &cursus->truces;
    m.mercium    = &cursus->mercium;
    m.iactus     = &cursus->iactuum;
    m.elementa   = &cursus->elementorum;
    m.fauces     = &cursus->faucium;

    m.vehiculorum = &cursus->vehiculorum;

    m.saltus_per    = cursus->visus.saltus_per;
    m.carrus_per    = cursus->visus.carrus_per;
    m.vorago_per    = cursus->visus.vorago_per;
    m.bellum_per    = cursus->visus.bellum_per;
    m.circus_per    = cursus->visus.circus_per;
    m.furtum_per    = cursus->visus.furtum_per;
    m.ludicrum_per  = cursus->visus.ludicrum_per;
    m.asseclae = cursus->descensus.merces.peculium
        .res[PECULIUM_ASSECLA];
    m.machinae      = cursus->visus.machinae;
    m.turba_per     = cursus->visus.turba_per;
    m.turba_puncta  = cursus->visus.turba_puncta;
    m.puncta        = artes_impensa(&cursus->artes, ZEPHYRUM);
    redde m;
}

/* pictura ad statum novum: nihil ex priore movetur */
interior vacuum
_picturam_novam (
    Cursus* cursus)
{
    HarenaMores visus = _visus(cursus);
            i32 k;

    cursus->prior         = cursus->pugna;
    cursus->finis_gradus  = ZEPHYRUM;
    si (cursus->in_gigante)
    {
        /* focus ante oculum */
        harena_gigas_picturam_incipere(cursus->gigantis_pictura,
            cursus->pictura, cursus->gigantes.singuli,
            cursus->gigantes.numerus, &cursus->pugna);
        per (k = ZEPHYRUM; k < cursus->gigantes.numerus; k++)
        {
            cursus->scriptor.vitae_visae[k] =
                cursus->gigantes.singuli[k].vita;
        }
    }
    si (cursus->in_insidiis)
    {
        harena_insidiarum_picturam_incipere(cursus->insidiarum_pictura,
            cursus->pictura);
    }
    si (cursus->in_furto)
    {
        harena_furti_picturam_incipere(cursus->furti_pictura,
            cursus->pictura, &cursus->furtum, &cursus->pugna,
            cursus->semen);
    }
    harena_picturam_incipere(cursus->pictura, &cursus->pugna, &visus);
    si (   cursus->in_hypogeo && !cursus->fractum
        && !harena_descensus_picturam_locare(&cursus->descensus_pictura,
            &cursus->descensus, &cursus->pugna))
    {
        cursus->fractum = VERUM;
    }
}

interior vacuum
_pugnam_novam (
    Cursus* cursus)
{
    i32 k;

    si (cursus->in_gigante)
    {
        gigantes_incipere(&cursus->gigantes, &cursus->pugna,
            &cursus->mores, _mores_gigantis(cursus), cursus->trucum
                ? cursus->trucum : I, cursus->athletarum,
            (i64)cursus->semen);
    }
    alioquin si (cursus->in_insidiis)
    {
        /* victoria: circuitus proxima. Acta a prima semper incipiunt */
        k = cursus->inscribitur || cursus->acta_dantur
            || !cursus->insidiae.circuitus ? I
            : cursus->insidiae.circuitus
            + (cursus->pugna.exitus == PUGNA_VICTA ? I : ZEPHYRUM);
        harena_insidiae_incipere(&cursus->insidiae, &cursus->pugna,
            &cursus->mores, (i64)cursus->semen, k);
    }
    alioquin si (cursus->in_furto)
    {
        k = cursus->inscribitur || cursus->acta_dantur
            || !cursus->furtum.circuitus ? I : cursus->furtum.circuitus
            + (cursus->pugna.exitus == PUGNA_VICTA ? I : ZEPHYRUM);
        harena_furtum_incipere(&cursus->furtum, &cursus->pugna,
            &cursus->mores, (i64)cursus->semen, k);
        /* rapulum primum, deinde bestiolae ceterae */
        cursus->furtum.forma = (AsseclaForma)((k - I)
            % ASSECLAE_FORMAE);
    }
    alioquin si (!cursus->in_hypogeo)
    {
        harena_conclave_incipere(&cursus->pugna, &cursus->mores, I,
            (i64)cursus->semen);
    }
    alioquin
    {
        HarenaDescensusMores mores = _mores_descensus(cursus);

        si (!harena_descensus_incipere(&cursus->descensus,
            &cursus->pugna, &mores, (i64)cursus->semen,
            cursus->athletarum))
        {
            fprintf(stderr, "harena: no floor from seed %u\n",
                cursus->semen);
            cursus->fractum = VERUM;
        }
        alioquin
        {
            harena_merces_incipere(&cursus->descensus.merces,
                cursus->glandes, (i64)cursus->semen);
            cursus->descensus.merces.peculium.res[PECULIUM_FAUCES]
                = cursus->usus_faucium;
            cursus->descensus.merces.peculium.res[PECULIUM_ASSECLA]
                = cursus->asseclae;
            per (k = ZEPHYRUM; cursus->formae
                && k < (i32)cursus->asseclae; k++)
            {
                cursus->descensus.merces.peculium.formae[k]
                    = (AsseclaForma)(k % ASSECLAE_FORMAE);
            }
            si (cursus->ab_turba)
            {
                (vacuum)harena_descensus_in_turbam(&cursus->descensus,
                    &cursus->pugna, &mores, cursus->saltus_primus);
            }
            alioquin si (cursus->ab_bello && cursus->altum)
            {
                (vacuum)harena_descensus_in_bellum_altum(
                    &cursus->descensus, &cursus->pugna, &mores,
                    cursus->saltus_primus);
            }
            alioquin si (cursus->ab_bello)
            {
                (vacuum)harena_descensus_in_bellum(&cursus->descensus,
                    &cursus->pugna, &mores, cursus->saltus_primus);
            }
            alioquin si (cursus->ab_voragine && cursus->ludicra)
            {
                (vacuum)harena_descensus_in_ludicrum(
                    &cursus->descensus, &cursus->pugna, &mores,
                    cursus->saltus_primus);
            }
            alioquin si (cursus->ab_voragine)
            {
                (vacuum)harena_descensus_in_voraginem(
                    &cursus->descensus, &cursus->pugna, &mores,
                    cursus->saltus_primus);
            }
            alioquin si (cursus->ab_carro)
            {
                (vacuum)harena_descensus_in_carrum(&cursus->descensus,
                    &cursus->pugna, &mores, cursus->saltus_primus);
                si (cursus->ab_semitis && cursus->descensus.in_carro)
                {
                    (vacuum)harena_carrus_ad_semitas(
                        cursus->descensus.carrus, &cursus->pugna,
                        (HarenaSemitarumGenus)cursus->semitarum_genus);
                }
            }
            alioquin si (cursus->ab_circo)
            {
                (vacuum)harena_descensus_in_circum(&cursus->descensus,
                    &cursus->pugna, &mores, cursus->saltus_primus);
            }
            alioquin si (cursus->ab_furto)
            {
                (vacuum)harena_descensus_in_furtum(&cursus->descensus,
                    &cursus->pugna, &mores, cursus->saltus_primus);
            }
            alioquin si (cursus->ab_saltu)
            {
                (vacuum)harena_descensus_in_saltum(&cursus->descensus,
                    &cursus->pugna, &mores, cursus->saltus_primus);
            }
        }
    }
    _picturam_novam(cursus);
}

/* cubiculum titulo Anglico; ABEST: hoc solum tale non habet */
interior s32
_cubiculum_petitum (
     constans Hypogeum* solum,
    constans character* titulus)
{
                   structura {
        constans character* titulus;
             HypogeumMunus  munus;
             HypogeumForma  forma;
    } tabula[] = {
        { "pillars", HYPOGEUM_COMMUNE, HYPOGEUM_COLUMNATA },
        { "narrow", HYPOGEUM_COMMUNE, HYPOGEUM_ANGUSTA },
        { "ledges", HYPOGEUM_COMMUNE, HYPOGEUM_PULPITA },
        { "bridges", HYPOGEUM_COMMUNE, HYPOGEUM_PONTES },
        { "shrine", HYPOGEUM_SACELLUM, HYPOGEUM_PLANA },
        { "treasure", HYPOGEUM_THESAURUS, HYPOGEUM_PLANA },
        { "jumps", HYPOGEUM_SALTUS, HYPOGEUM_PLANA },
        { "boss", HYPOGEUM_ARENA, HYPOGEUM_PLANA },
        { "gate", HYPOGEUM_VESTIBULUM, HYPOGEUM_PLANA },
        { "key", HYPOGEUM_CLAVIS, HYPOGEUM_PLANA },
        { "hoist", HYPOGEUM_TROCHLEA, HYPOGEUM_PLANA },
        { "stairs", HYPOGEUM_DEMERSUM, HYPOGEUM_PLANA },
        { "camp", HYPOGEUM_CASTRA, HYPOGEUM_PLANA }
    };
    i32 j;
    s32 k;

    si (strcmp(titulus, "barrels") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
        {
            si (   solum->cubicula[k].dolia == HYPOGEUM_DOLIA
                && solum->cubicula[k].munus == HYPOGEUM_COMMUNE)
            {
                redde k;
            }
        }
        redde HYPOGEUM_ABEST;
    }
    si (strcmp(titulus, "crowd") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < solum->cubiculorum; k++)
        {
            si (solum->cubicula[k].magnum)
            {
                redde k;
            }
        }
        redde HYPOGEUM_ABEST;
    }
    si (strcmp(titulus, "hall") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < solum->ostiorum; k++)
        {
            si (   solum->ostia[k].amplum
                && !hypogeum_in_arena(solum, solum->ostia[k].b))
            {
                redde solum->ostia[k].a;
            }
        }
        redde HYPOGEUM_ABEST;
    }
    per (j = ZEPHYRUM; j < magnitudo(tabula)
        / magnitudo(tabula[ZEPHYRUM]); j++)
    {
        per (k = ZEPHYRUM; k < solum->cubiculorum
            && strcmp(titulus, tabula[j].titulus) == ZEPHYRUM; k++)
        {
            si (   solum->cubicula[k].munus == tabula[j].munus
                && (tabula[j].munus != HYPOGEUM_COMMUNE
                || solum->cubicula[k].forma == tabula[j].forma))
            {
                redde k;
            }
        }
    }
    redde HYPOGEUM_ABEST;
}

/* -solum, -cubiculum: semina proxima temptat donec tale inveniat.
 * FALSUM: nullum */
interior b32
_initium_ponere (
             Cursus* cursus,
    constans Optiones* o)
{
    i32 k;

    per (k = ZEPHYRUM; k < CC; k++)
    {
        HarenaViaticum v;
                   s32 cubiculum;

        si (k)
        {
            cursus->semen++;
            _pugnam_novam(cursus);
        }
        si (o->solum > I)
        {
            harena_hypogeum_viaticum(&cursus->descensus.hypogeum,
                &cursus->pugna,
                &v);
            v.profunditas = o->solum;
            si (!harena_hypogeum_ex_viatico(&cursus->descensus.hypogeum,
                &cursus->pugna, &cursus->mores, &cursus->incolarum, &v))
            {
                redde FALSUM;
            }
        }
        cubiculum = o->cubiculum ? _cubiculum_petitum(
            &cursus->descensus.hypogeum.solum, o->cubiculum) : ZEPHYRUM;
        si (cubiculum != HYPOGEUM_ABEST)
        {
            si (o->cubiculum)
            {
                harena_hypogeum_in_cubiculo(&cursus->descensus.hypogeum,
                    &cursus->pugna, cubiculum);
                /* ne ultra portam clausam haereat */
                cursus->descensus.hypogeum.clavis |= cubiculum
                    == cursus->descensus.hypogeum.solum.arena;
                cursus->descensus.hypogeum.porta |= cubiculum
                    == cursus->descensus.hypogeum.solum.arena;
            }
            _picturam_novam(cursus);
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* -solum N sine cubiculo: solum idem ac descendenti */
interior vacuum
_solum_proprium_ponere (
    Cursus* cursus)
{
    HarenaDescensusMores mores = _mores_descensus(cursus);

    mores.asseclae = cursus->athletarum > I ? ZEPHYRUM
        : cursus->asseclae;            /* peculium nondum datum */
    commutatio (harena_descensus_locus(&mores, (i64)cursus->semen,
        cursus->athletarum, cursus->saltus_primus))
    {
        casus HARENA_DESCENSUS_SALTUS:
            cursus->ab_saltu = VERUM;
            frange;
        casus HARENA_DESCENSUS_CARRUS:
            cursus->ab_carro = VERUM;
            frange;
        casus HARENA_DESCENSUS_CIRCUS:
            cursus->ab_circo = VERUM;
            frange;
        casus HARENA_DESCENSUS_FURTUM:
            cursus->ab_furto = VERUM;
            frange;
        casus HARENA_DESCENSUS_VORAGO:
            cursus->ab_voragine = VERUM;
            frange;
        casus HARENA_DESCENSUS_LUDICRUM:
            cursus->ab_voragine  = VERUM;
            cursus->ludicra      = VERUM;
            frange;
        casus HARENA_DESCENSUS_BELLUM:
            cursus->ab_bello = VERUM;
            frange;
        casus HARENA_DESCENSUS_BELLUM_ALTUM:
            cursus->ab_bello  = VERUM;
            cursus->altum     = VERUM;
            frange;
        casus HARENA_DESCENSUS_TURBA:
            cursus->ab_turba = VERUM;
            frange;
        casus HARENA_DESCENSUS_HYPOGEUM:
        ordinarius:
            frange;
    }
}

/* portata ex persona pendet, ergo persona in actis est */
interior vacuum
_personam_inscribere (
    Cursus* cursus,
       i32  lusor)
{
    character linea[IUSSUM_MAXIMUM];

    sprintf(linea, "%s %s", lusor ? "persona_ii" : "persona",
        persona_ludi(cursus->persona[lusor])->titulus);
    _iussum_inscribere(cursus, linea);
}

interior vacuum
_personam_ponere (
    Cursus* cursus,
       i32  lusor,
       i32  persona)
{
    cursus->persona[lusor] = persona % PERSONAE_LUDI;
    cursus->persona_quadra = PERSONAE_QUADRA;
    cursus->persona_mutata = lusor;
    _personam_inscribere(cursus, lusor);
    si (   lusor == ZEPHYRUM
        && cursus->locus < HARENA_PERSONARUM_LOCULI)
    {
        HarenaPersonae* p = &cursus->electio.servatae;

        si (!harena_personam_nominare(p, cursus->locus,
            cursus->persona[lusor], p->loculi[cursus->locus].titulus,
            cursus->piscina))
        {
            fprintf(stderr, "harena: cannot write %s\n",
                cursus->viae.persona);
        }
    }
}

interior b32
_duo_licent (
    constans Cursus* cursus)
{
    redde cursus->in_hypogeo || cursus->in_gigante;
}

/* lusor secundus accedit aut abit */
interior vacuum
_socium_ponere (
    Cursus* cursus,
       b32  adest)
{
    cursus->athletarum    = adest ? II : I;
    cursus->socius_abest  = FALSUM;
    si (cursus->in_gigante)
    {
        gigantes_socium_ponere(&cursus->gigantes, &cursus->pugna,
            &cursus->mores, _mores_gigantis(cursus), adest);
    }
    alioquin
    {
        HarenaDescensusMores mores = _mores_descensus(cursus);

        harena_descensus_socium_ponere(&cursus->descensus,
            &cursus->pugna, &mores, adest);
    }
    cursus->prior           = cursus->pugna;
    cursus->persona_quadra  = adest ? PERSONAE_QUADRA : ZEPHYRUM;
    cursus->persona_mutata  = adest ? I : ZEPHYRUM;
    _iussum_inscribere(cursus, adest ? "socius 1" : "socius 0");
    si (!adest)
    {
        harena_fenestra_socium_dimittere(&cursus->fenestra);
    }
}

/* inscriptio ab initio: numeri mutati, deinde semen quod pugnam
 * incipit */
interior vacuum
_inscriptionem_incipere (
    Cursus* cursus)
{
    character linea[IUSSUM_MAXIMUM];
          i32 k;

    cursus->inscripta.numerus  = ZEPHYRUM;
    cursus->inscripta.gradus   = ZEPHYRUM;
    per (k = ZEPHYRUM; k < cursus->tabella.numerus; k++)
    {
        ConstitutioDescriptio d;
             ConstitutioValor v = constitutio_valor_ansae(
                 cursus->tabula, cursus->tabella.ansae[k]);
                       chorda t = constitutio_valorem_scribere(&v,
                           cursus->piscina);

        si (   constitutio_describere(cursus->tabula,
            cursus->tabella.ansae[k], &d)
            && !constitutio_valores_aequales(&v, &d.praestitutum))
        {
            sprintf(linea, "pone %.*s %.*s", (integer)d.titulus.mensura,
                (constans character*)d.titulus.datum,
                (integer)t.mensura, (constans character*)t.datum);
            _iussum_inscribere(cursus, linea);
        }
    }
    _personam_inscribere(cursus, ZEPHYRUM);
    si (cursus->athletarum > I)
    {
        _personam_inscribere(cursus, I);
        _iussum_inscribere(cursus, "socius 1");
    }
    si (cursus->ludicra)
    {
        _iussum_inscribere(cursus, "ludicra 1");
    }
    si (cursus->altum)
    {
        _iussum_inscribere(cursus, "bellum_altum 1");
    }
    si (cursus->ab_turba)
    {
        sprintf(linea, "turba %d", cursus->saltus_primus);
        _iussum_inscribere(cursus, linea);
    }
    alioquin si (cursus->ab_bello)
    {
        sprintf(linea, "bellum %d", cursus->saltus_primus);
        _iussum_inscribere(cursus, linea);
    }
    alioquin si (cursus->ab_voragine)
    {
        sprintf(linea, "vorago %d", cursus->saltus_primus);
        _iussum_inscribere(cursus, linea);
    }
    alioquin si (cursus->ab_carro)
    {
        si (cursus->ab_semitis)
        {
            sprintf(linea, "semitae %d %u", cursus->saltus_primus,
                cursus->semitarum_genus);
        }
        alioquin
        {
            sprintf(linea, "carrus %d", cursus->saltus_primus);
        }
        _iussum_inscribere(cursus, linea);
    }
    alioquin si (cursus->ab_circo)
    {
        sprintf(linea, "circus %d", cursus->saltus_primus);
        _iussum_inscribere(cursus, linea);
    }
    alioquin si (cursus->ab_saltu)
    {
        sprintf(linea, "saltus %d", cursus->saltus_primus);
        _iussum_inscribere(cursus, linea);
    }
    per (k = ZEPHYRUM; k < ARTES_ARBORES; k++)
    {
        si (cursus->artes.nodi[k])
        {
            _artes_inscribere(cursus, k);
        }
    }
    sprintf(linea, "semen %u", cursus->semen);
    _iussum_inscribere(cursus, linea);
}

/* solum modo inceptum servare (harena_reditus.h) */
interior vacuum
_cursum_servare (
    Cursus* cursus)
{
    HarenaReditus r;
        character textus[HARENA_REDITUS_TEXTUS];

    si (   !cursus->cursus_manet || !cursus->in_hypogeo
        || cursus->fractum)
    {
        redde;
    }
    harena_reditus_capere(&r, &cursus->descensus, &cursus->pugna,
        cursus->persona[ZEPHYRUM]);
    harena_reditus_scribere(&r, textus);
    si (!harena_plagulam_substituere(cursus->viae.cursus, textus, cursus->piscina))
    {
        fprintf(stderr, "harena: cannot write %s\n", cursus->viae.cursus);
        cursus->cursus_manet = FALSUM;
    }
}

/* cursus prior a solo suo. FALSUM: nullus est aut legi non potest */
interior b32
_cursum_repetere (
    Cursus* cursus)
{
           HarenaReditus r;
    HarenaDescensusMores mores = _mores_descensus(cursus);

    si (   !cursus->cursus_manet || !cursus->in_hypogeo
        || !filum_existit(cursus->viae.cursus)
        || !harena_reditus_legere(&r, chorda_ut_cstr(
            filum_legere_totum(cursus->viae.cursus, cursus->piscina),
            cursus->piscina)))
    {
        redde FALSUM;
    }
    si (cursus->locus < HARENA_PERSONARUM_LOCULI)
    {
        /* figura in loculo valet: post solum inceptum mutari potuit */
        r.persona = cursus->persona[ZEPHYRUM];
    }
    cursus->semen              = r.semen;
    cursus->athletarum         = I;
    cursus->persona[ZEPHYRUM]  = r.persona % PERSONAE_LUDI;
    cursus->descensus.persona  = cursus->persona[ZEPHYRUM];
    si (!harena_reditus_agere(&r, &cursus->descensus, &cursus->pugna,
        &mores))
    {
        redde FALSUM;
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
    _picturam_novam(cursus);
    redde VERUM;
}

interior vacuum
_incipere (
    Cursus* cursus)
{
    si (!cursus->semen_datum && !cursus->acta_dantur)
    {
        cursus->semen = (i32)(_nunc() % 1000000) + I;
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
    _pugnam_novam(cursus);
    cursus->acta.lecta    = ZEPHYRUM;
    cursus->acta.peracta  = ZEPHYRUM;
    cursus->pausa         = FALSUM;
    si (cursus->inscribitur)
    {
        _inscriptionem_incipere(cursus);
    }
    _cursum_servare(cursus);
}


/* ==================================================
 * Rogationes
 * ================================================== */

interior b32
_respondere_iussum (
                vacuum* datum,
    constans character* linea,
             character* responsum,
                   i32  capacitas)
{
               Cursus* cursus = (Cursus*)datum;
     ConstitutioCausa  causa;

    (vacuum)capacitas;
    si (strncmp(linea, "pone ", V) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (cursus->acta_dantur)
    {
        sprintf(responsum, "error: a recorded run is playing\n");
        redde VERUM;
    }
    causa.textus[ZEPHYRUM] = '\0';
    si (   strlen(linea) >= IUSSUM_MAXIMUM || !_ponere(cursus, linea,
        &causa))
    {
        sprintf(responsum, "error: %.250s\n", causa.textus);
        redde VERUM;
    }
    sprintf(responsum, "ok\n");
    redde VERUM;
}

interior vacuum
_respondere_statum (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
          constans Cursus* cursus  = (constans Cursus*)datum;
           constans Pugna* p       = &cursus->pugna;
    constans PugnaAthleta* a       = &p->athletae[ZEPHYRUM];

    (vacuum)argumentum;
    (vacuum)capacitas;
    sprintf(responsum,
        "passus %u unda %u vivae %u vita %d x %.3f y %.3f"
        " z %.3f actus %d exitus %d series %u pausa %d semen %u"
        " signatura %08x quadrum_medium_ms %.2f\n", p->passus, p->unda,
        pugna_vivae(p), a->vita, (f64)a->x, (f64)a->y, (f64)a->z,
        (integer)a->actus, (integer)p->exitus, a->series, cursus->pausa,
        cursus->semen, pugna_signatura(p),
        quadrorum_census_medium(&cursus->census));
    si (cursus->in_hypogeo)
    {
        constans HarenaHypogeum* h = &cursus->descensus.hypogeum;

        sprintf(responsum + strlen(responsum) - I, " solum %d cubiculum"
            " %d clavis %d porta %d trochlea %d casus %d lusores %u"
            " vita_ii %d\n",
            h->solum.profunditas, h->cubiculum, h->clavis, h->porta,
            h->trochlea, h->descensus, p->athletarum,
            p->athletarum > I ? p->athletae[I].vita : ZEPHYRUM);
        sprintf(responsum + strlen(responsum) - I, " glandes %d castra"
            " %d merx %d\n", cursus->descensus.merces.peculium.nummi,
            cursus->descensus.merces.cubiculum,
            cursus->descensus.merces.ad_mercem);
    }
    si (cursus->descensus.in_bello)
    {
        constans HarenaBellum* b = cursus->descensus.bellum;

        sprintf(responsum + strlen(responsum) - I, " bellum %d"
            " phasis %u restat %.1f vita_signi %d emissae %u"
            " transierunt %u nummi %d\n", b->profunditas,
            (i32)b->signum.phasis, (f64)propositum_restat(&b->signum),
            b->signum.vita, b->caterva.emissae, b->caterva.transierunt,
            b->nummi);
    }
    si (cursus->descensus.in_turba)
    {
        constans HarenaTurba* t = cursus->descensus.turba;

        sprintf(responsum + strlen(responsum) - I, " turba %d"
            " phasis %u tempus %.1f victi %u vivae %u lumina %u"
            " linea %u/%u impletiones %u eligit %d\n", t->profunditas,
            (i32)t->phasis, (f64)t->tempus, t->victi, pugna_vivae(p),
            t->luminum, t->lucis, t->opus, t->impletiones, t->eligit);
    }
    si (cursus->descensus.in_voragine)
    {
        constans HarenaVorago* v = cursus->descensus.vorago;

        sprintf(responsum + strlen(responsum) - I, " vorago %d"
            " phasis %u mensa %u camera %u aula %u gigas %u"
            " radius %.2f\n",
            v->profunditas, (i32)v->phasis, v->mensa.reliquae,
            v->camera.reliquae, v->aula.scaena.reliquae,
            (i32)(v->phasis >= HARENA_VORAGO_RECESSUS
            && !v->aula.gigas_devoratus),
            (f64)(v->phasis == HARENA_VORAGO_MENSA
            ? v->mensa.fauces.radius
            : v->phasis < HARENA_VORAGO_RECESSUS
            ? v->camera.fauces.radius : v->aula.scaena.fauces.radius));
    }
    si (cursus->descensus.in_carro)
    {
        constans HarenaCarrus* c = cursus->descensus.carrus;

        sprintf(responsum + strlen(responsum) - I, " carrus %d"
            " statio %u finis %u captae %u/%u\n", c->profunditas,
            c->statio, c->finis, c->summa, c->campus.glandium);
    }
    si (cursus->descensus.in_circo)
    {
              constans HarenaCircus* c = cursus->descensus.circus;
        constans HarenaCircusCurrus* q = &c->currus[ZEPHYRUM];

        sprintf(responsum + strlen(responsum) - I, " circus %d"
            " gyrus %u locus %u meta %u celeritas %.1f s %.0f/%.0f"
            " captae %u\n", c->profunditas, q->gyrus, q->ordo + I,
            q->meta, (duplex)vehiculi_celeritas(&q->corpus),
            (duplex)q->s, (duplex)c->campus.via.longitudo, c->summa);
    }
    si (cursus->descensus.in_saltu)
    {
        sprintf(responsum + strlen(responsum) - I, " a_latere %d"
            " statio %u finis %u\n",
            cursus->descensus.saltus->profunditas,
            cursus->descensus.saltus->statio,
            cursus->descensus.saltus->finis);
    }
    si (cursus->in_gigante)
    {
        constans Gigas* g = &cursus->gigantes.singuli[ZEPHYRUM];

        sprintf(responsum + strlen(responsum) - I, " gigas_vita %d/%d"
            " gigas_gradus %u gigas_actus %d gigas_signatura %08x"
            " lusores %u vita_ii %d\n", g->vita, g->vita_summa,
            g->gradus, (integer)g->actus,
            gigantes_signatura(&cursus->gigantes),
            p->athletarum, p->athletarum > I ? p->athletae[I].vita
            : ZEPHYRUM);
    }
}

interior vacuum
_respondere_imaginem (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    Cursus* cursus = (Cursus*)datum;

    (vacuum)capacitas;
    si (!captura_titulus_valet(argumentum))
    {
        sprintf(responsum, "error: a file name ending in .png,"
            " without a path\n");
        redde;
    }
    strcpy(cursus->petita, argumentum);
    sprintf(responsum, "%s/%s\n", DIRECTORIUM, argumentum);
}

interior vacuum
_respondere_pausam (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    Cursus* cursus = (Cursus*)datum;

    (vacuum)argumentum;
    (vacuum)capacitas;
    cursus->pausa = !cursus->pausa;
    sprintf(responsum, "pausa %d\n", cursus->pausa);
}

interior vacuum
_respondere_tabellam (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    Cursus* cursus = (Cursus*)datum;

    (vacuum)argumentum;
    (vacuum)capacitas;
    cursus->tabella_patet = !cursus->tabella_patet;
    sprintf(responsum, "tabella %d\n", cursus->tabella_patet);
}

interior vacuum
_respondere_initium (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    (vacuum)argumentum;
    (vacuum)capacitas;
    _incipere((Cursus*)datum);
    sprintf(responsum, "ok\n");
}

interior vacuum
_respondere_personam (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    i32 k = personam_ludi_invenire(argumentum);

    (vacuum)capacitas;
    si (k >= PERSONAE_LUDI)
    {
        sprintf(responsum, "error: no such character\n");
        redde;
    }
    _personam_ponere((Cursus*)datum, ZEPHYRUM, k);
    sprintf(responsum, "ok\n");
}

interior vacuum
_respondere_exitum (
                vacuum* datum,
    constans character* argumentum,
             character* responsum,
                   i32  capacitas)
{
    (vacuum)argumentum;
    (vacuum)capacitas;
    ((Cursus*)datum)->exeundum = VERUM;
    sprintf(responsum, "ok\n");
}

hic_manens constans RogatioVerbum VERBA[] = {
    { "status", FALSUM, "status", _respondere_statum },
    { "imago", VERUM, "imago NOMEN.png", _respondere_imaginem },
    { "pausa", FALSUM, "pausa", _respondere_pausam },
    { "tabella", FALSUM, "tabella", _respondere_tabellam },
    { "iterum", FALSUM, "iterum", _respondere_initium },
    { "persona", VERUM, "persona golem", _respondere_personam },
    { "exi", FALSUM, "exi", _respondere_exitum }
};

interior vacuum
_portum_aperire (
                Cursus* cursus,
    constans character* via)
{
    RogationesForma forma;
                s32 alter;

    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.verba     = VERBA;
    forma.verborum  = (i32)(magnitudo(VERBA)
        / magnitudo(VERBA[ZEPHYRUM]));
    forma.iussum  = _respondere_iussum;
    forma.iussa   = "pone NOMEN VALOR, pone NOMEN ordinarius";
    forma.tabula  = cursus->tabula;
    forma.datum   = cursus;
    alter = rogationes_aperire(&cursus->rogationes, &forma,
        via);
    si (alter != ZEPHYRUM)
    {
        imprimere("harena: another harena (process %d) already"
            " answers -rogare\n", (integer)alter);
    }
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* cursus = (Cursus*)ctx;

    redde captura_quadrum_scribere(&cursus->captura,
        cursus->fenestra.pro.pictrix, cursus->piscina, via);
}

interior vacuum
_statum_scribere (
    Cursus* cursus)
{
             HarenaScriptura* s      = &cursus->scriptor;
    constans HarenaDescensus* d      = &cursus->descensus;
        HarenaDescensusMores  mores  = _mores_descensus(cursus);
                         i32  k;
              constans Pugna* p      = &cursus->pugna;
       constans PugnaAthleta* a      = &p->athletae[ZEPHYRUM];
                         i32  albus  = RGB(CCL, CCL, CCXL);
                   character  textus[C];
                         b32  duo = p->athletarum > I
                             && !harena_descensus_commilito_adest(d);

    per (k = ZEPHYRUM; !_rapulum_est(cursus) && k < p->athletarum; k++)
    {
        harena_scriptura_vita(s, k, p->athletae[k].vita,
            cursus->in_hypogeo ? harena_descensus_vita(d, &mores)
            : cursus->mores.vita, VI + k * X);
    }
    si (cursus->descensus.in_saltu)
    {
        harena_scriptura_saltus(s, d->saltus, p, d->adventus);
    }
    alioquin si (cursus->descensus.in_bello)
    {
        harena_scriptura_bellum(s, d->bellum, p, &d->merces,
            &cursus->mercium, d->adventus);
    }
    alioquin si (cursus->descensus.in_turba)
    {
        harena_scriptura_turba(s, d->turba, p, &d->merces,
            &cursus->mercium, d->adventus);
    }
    alioquin si (cursus->descensus.in_voragine)
    {
        harena_scriptura_vorago(s, d->vorago, p, &d->merces,
            &cursus->mercium, d->adventus);
    }
    alioquin si (cursus->descensus.in_carro)
    {
        harena_scriptura_carrus(s, d->carrus, p, &d->merces,
            &cursus->mercium, d->adventus);
    }
    alioquin si (cursus->descensus.in_circo)
    {
        harena_scriptura_circus(s, d->circus, p, &d->merces,
            &cursus->mercium, d->adventus);
    }
    alioquin si (cursus->in_hypogeo && cursus->descensus.in_furto)
    {
        HarenaMores visus = _visus(cursus);

        harena_furtum_scribere(cursus->descensus_pictura.furtum,
            cursus->pictura, &visus, p, cursus->fenestra.pro.pictrix,
            s);
    }
    alioquin si (cursus->in_hypogeo)
    {
        harena_scriptura_hypogeum(s, &d->hypogeum, p, &cursus->gigantis,
            &d->merces, &cursus->mercium);
    }
    alioquin si (cursus->in_gigante)
    {
        harena_scriptura_gigantes(s, cursus->gigantes.singuli,
            cursus->gigantes.numerus, p, _mores_gigantis(cursus));
    }
    alioquin si (cursus->in_insidiis)
    {
        HarenaMores visus = _visus(cursus);

        harena_insidias_scribere(cursus->insidiarum_pictura,
            cursus->pictura, &visus, p, cursus->fenestra.pro.pictrix,
            s);
    }
    alioquin si (cursus->in_furto)
    {
        HarenaMores visus = _visus(cursus);

        harena_furtum_scribere(cursus->furti_pictura, cursus->pictura,
            &visus, p, cursus->fenestra.pro.pictrix, s);
    }
    alioquin si (p->unda > ZEPHYRUM)
    {
        sprintf(textus, "Wave %u of %d", p->unda, cursus->mores.undae);
        tabula_pixelorum_pingere_chordam(cursus->scriptura,
            HARENA_SCRIPTURAE_LATITUDO - VI - (i32)strlen(textus) * VI,
            VI,
            chorda_ex_literis(textus, cursus->piscina), albus);
    }
    si (cursus->arbor.patet)
    {
        redde;
    }
    si (cursus->in_hypogeo)
    {
        harena_arbor_nuntiare(&cursus->liber, s);
        harena_arbor_experientiam_pingere(&cursus->experientia,
            &cursus->artes, "Press the right stick, or T, to use it",
            cursus->descensus.in_bello ? HARENA_EXPERIENTIA_BELLI
            : cursus->descensus.in_turba ? HARENA_EXPERIENTIA_TURBAE
            : HARENA_EXPERIENTIA_SUMMA, s);
    }
    si (a->series > I && !cursus->tabella_patet)
    {
        sprintf(textus, "%u hits", a->series);
        harena_scriptura_linea(s, p->athletarum > I ? XXVIII : XVIII,
            FALSUM,
            RGB(CCLV, CCXX, CXX), textus);
    }
    si (cursus->tabella_patet)
    {
        redde;
    }
    si (   !_rapulum_est(cursus) && cursus->persona_quadra > ZEPHYRUM
        && !cursus->descensus.in_voragine)     /* nemo videtur */
    {
        cursus->persona_quadra--;
        sprintf(textus, "%s%s   %u of %u", duo
            ? (cursus->persona_mutata ? "Player 2: " : "Player 1: ")
            : "", persona_ludi(cursus->persona[
            cursus->persona_mutata])->monstrandus,
            cursus->persona[cursus->persona_mutata] + I,
            PERSONAE_LUDI);
        harena_scriptura_linea(s, XXXIV, VERUM,
            RGB(CCLV, CCXX, CXX), textus);
    }
    si (cursus->pausa)
    {
        harena_scriptura_linea(s, LX, VERUM, albus, "Paused");
        harena_scriptura_linea(s, LXXV, VERUM, albus,
            cursus->iterum_petitur ? "Start over? This run will be gone"
            : "P goes on   R starts again   Tab numbers   Q quits");
        harena_scriptura_linea(s, LXXXVI, VERUM, albus,
            cursus->in_insidiis ? "Character: 1 to 7"
            : cursus->in_furto ? "You are the turnip"
            : "Character: 1 to 7, or F for the next one");
        si (cursus->electionis_scaena && !cursus->fenestra.tactus)
        {
            harena_scriptura_linea(s, XCVII, VERUM, albus,
                "M: list of characters");
        }
        si (cursus->in_insidiis)
        {
            harena_scriptura_linea(s, CIII, VERUM, albus,
                "Vanish: F   Place: L   Next piece: E");
            harena_scriptura_linea(s, CXIV, VERUM, albus,
                "Gamepad: Y vanish, trigger place, RB next piece");
            harena_scriptura_linea(s, CXXV, VERUM, albus,
                "Strike a piece or a detonator to set it off");
        }
        si (cursus->in_furto)
        {
            harena_scriptura_linea(s, CIII, VERUM, albus,
            "Take or let go: strike   Squeak: jump   Sing: hold dash");
            harena_scriptura_linea(s, CXIV, VERUM, albus,
                "Hide: sit still among the turnips,");
            harena_scriptura_linea(s, CXXV, VERUM, albus,
                "or slip under a table");
        }
        si (cursus->in_hypogeo)
        {
            harena_scriptura_linea(s, CXXXI, VERUM, albus,
                "Acorn or bow: mouse, or L for the nearest enemy");
            harena_scriptura_linea(s, CXLII, VERUM, albus,
                "Gamepad: right stick, right trigger; LB RB: weapon");
            harena_scriptura_linea(s, CLIII, VERUM, RGB(CCLV, CCXX,
                CXX), "Skill tree: T, or press the right stick");
            si (cursus->descensus.merces.peculium.res[PECULIUM_FAUCES]
                > ZEPHYRUM)
            {
                harena_scriptura_linea(s, CLXIV, VERUM, RGB(CCLV, CCXX,
                    CXX), "Become a hole: H, or press the left stick");
            }
        }
        si (cursus->socius_abest)
        {
            harena_scriptura_linea(s, CIII, VERUM, RGB(CCLV, CCXX, CXX),
                "Player 2's gamepad is gone. Plug it in,");
            harena_scriptura_linea(s, CXIV, VERUM, RGB(CCLV, CCXX, CXX),
                "or press P to go on alone");
        }
        alioquin si (_duo_licent(cursus))
        {
            harena_scriptura_linea(s, CIII, VERUM, albus, duo
                ? "Player 2: press View to leave"
                : "Player 2: press Start on another gamepad");
        }
    }
    alioquin si (p->exitus == PUGNA_VICTA)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            cursus->in_gigante ? (cursus->trucum > I
                ? "The last troll falls!" : cursus->trucum
                ? "The troll falls!" : "The golem falls!")
            : cursus->in_furto ? "Away with the loot!"
            : "Room cleared!");
        si (!cursus->in_furto)
        {
            harena_scriptura_linea(s, LXV, VERUM, albus,
                cursus->in_insidiis ? "Strike for the next round"
                : "Strike to play again");
        }
        si (cursus->in_insidiis)
        {
            sprintf(textus, "Longest chain so far: %u",
                cursus->insidiae.optima);
            harena_scriptura_linea(s, LXXX, VERUM, albus, textus);
        }
    }
    alioquin si (p->exitus == PUGNA_PERDITA)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCXL, C, C), duo
            ? "You are both down" : "You are down");
        harena_scriptura_linea(s, LXV, VERUM, albus,
            "Strike to try again");
    }
    alioquin si (   cursus->in_gigante
                 && cursus->gigantes.singuli[ZEPHYRUM].levatio > 0.0f)
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCLV, CCXX, CXX),
            "Helping up...");
    }
    alioquin si (   cursus->in_gigante && duo
                 && (a->actus == PUGNA_IACET
                 || p->athletae[I].actus == PUGNA_IACET))
    {
        harena_scriptura_linea(s, L, VERUM, RGB(CCXL, C, C),
            "Stand beside your friend to help them up");
    }
    alioquin si (   p->passus < CDXX && !cursus->acta_dantur
                 && !harena_descensus_extra_hypogeum(
                    &cursus->descensus)
                 && !cursus->automaton && cursus->victoriae == ZEPHYRUM)
    {
        si (cursus->in_insidiis)
        {
            harena_scriptura_linea(s, CXXIV, VERUM,
                RGB(CCLV, CCXX, CXX),
                "Vanish, build a chain, then strike one end");
            harena_scriptura_linea(s, CXXXV, VERUM, albus,
                "Vanish: F   Place: L, hold and walk for a line");
            harena_scriptura_linea(s, CXLVI, VERUM, albus,
                "Next piece: E   Strike: J   Move: arrows, WASD");
            redde;
        }
        si (cursus->in_furto)
        {
            harena_scriptura_linea(s, CXXXV, VERUM,
                RGB(CCLV, CCXX, CXX),
                "Bring the crow the three things on its rug");
            harena_scriptura_linea(s, CXLVI, VERUM, albus,
                "Take: J   Squeak: Space   Move: arrows, WASD");
            redde;
        }
        si (cursus->in_hypogeo)
        {
            harena_scriptura_linea(s, CXXXIX, VERUM,
                RGB(CCLV, CCXX, CXX),
                "Find the key, open the gate, go down the stairs");
        }
        si (cursus->in_gigante)
        {
            harena_scriptura_linea(s, LXXXVI, VERUM,
                RGB(CCLV, CCXX, CXX),
                cursus->trucum ? "Step out of the red shapes, let it"
                    " hit the wall," : "Jump the waves, leave the red"
                    " circles,");
            harena_scriptura_linea(s, XCVII, VERUM,
                RGB(CCLV, CCXX, CXX),
                "strike when it is worn out");
            harena_scriptura_linea(s, CXXVI, VERUM, albus,
                "Move: arrows, WASD   Strike: J   Jump: Space");
            harena_scriptura_linea(s, CXXXVII, VERUM, albus,
                "Dash: K   Stomp: strike in the air   Numbers: Tab");
            redde;
        }
        harena_scriptura_linea(s, CL, VERUM, albus,
            "Move: arrows, WASD   Strike: J   Jump: Space");
        harena_scriptura_linea(s, CLXI, VERUM, albus,
            "Dash: K   Stomp: strike in the air   Numbers: Tab");
        harena_scriptura_linea(s, CLXXII, VERUM, albus,
            cursus->in_hypogeo
            ? "Shoot: mouse or L   Bow: E   Skill tree: T"
            : "Character: 1 to 7, or F for the next one");
    }
}

/* tabella legi debet: ludus sub ea obscuratur */
interior vacuum
_fundum_obscurare (
    Cursus* cursus)
{
    i32 x;
    i32 y;

    per (y = XVI; y < HARENA_SCRIPTURAE_ALTITUDO; y++)
    {
        per (x = ZEPHYRUM; x < HARENA_SCRIPTURAE_LATITUDO; x++)
        {
            tabula_pixelorum_ponere_pixelum(cursus->scriptura, x, y,
                RGBA(X, XIV, XX, CLXXX));
        }
    }
}

interior vacuum
_acumen_scribere (
    Cursus* cursus)
{
    character textus[LXXX];
          i32 latitudo;
          i32 altitudo;

    pictrix_magnitudo(cursus->fenestra.pro.pictrix, &latitudo,
        &altitudo);
    si (latitudo * altitudo < PICTURA_DENSA_PIXELA)
    {
        sprintf(textus, "Sharpness 100%% (this window is small)");
    }
    alioquin
    {
        sprintf(textus, "Sharpness %.0f%%   F9 changes it",
            (f64)cursus->picturae.acumen * 100.0);
    }
    harena_scriptura_linea(&cursus->scriptor, CLXVIII, VERUM,
        RGB(CC, CCVIII, CCXII), textus);
}

interior vacuum
_bullas_pingere (
    Cursus* cursus)
{
    i32 latitudo = ZEPHYRUM;
    i32 altitudo = ZEPHYRUM;

    si (!cursus->fenestra.tactus)
    {
        redde;
    }
    fenestra_obtinere_magnitudinem(cursus->fenestra.pro.fenestra,
        &latitudo, &altitudo);
    moderamen_tactile_picturam_pingere(&cursus->tactus,
        &cursus->fenestra.tactile, latitudo, altitudo, cursus->piscina);
}

interior vacuum
_scripturam_pingere (
    Cursus* cursus)
{
             HarenaScriptura* s = &cursus->scriptor;
    constans HarenaDescensus* d = &cursus->descensus;
              PiscinaNotatio  nota  =
                  piscina_notare(cursus->piscina);
    ScaenaSermonisFenestella fenestella;

    s->tabula   = cursus->scriptura;
    s->piscina  = cursus->piscina;
    s->tacet    = cursus->tabella_patet || cursus->arbor.patet;
    s->pausa    = cursus->pausa;
    s->tactus   = cursus->fenestra.tactus;
    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    si (cursus->in_hypogeo)
    {
        harena_scriptura_tenebrae(s, d->in_bello
            ? harena_scripturae_vis_belli(d->bellum, d->adventus)
            : d->in_turba
            ? harena_scripturae_vis_turbae(d->turba, d->adventus)
            : d->in_voragine
            ? harena_scripturae_vis_voraginis(d->vorago, d->adventus)
            : d->in_carro
            ? harena_scripturae_vis_carri(d->carrus, d->adventus)
            : d->in_circo
            ? harena_scripturae_vis_circi(d->circus, d->adventus)
            : d->in_furto
            ? harena_scripturae_vis_furti(d->furtum, d->adventus)
            : harena_scripturae_vis(&d->hypogeum, d->in_saltu
            ? d->saltus : NIHIL, d->adventus));
    }
    si (cursus->in_hypogeo)
    {
        harena_descensus_voces_scribere(&cursus->descensus_pictura,
            cursus->fenestra.pro.pictrix, s);
    }
    memset(&fenestella, ZEPHYRUM, magnitudo(fenestella));
    si (   cursus->in_hypogeo && !cursus->pausa
        && harena_descensus_scaena_agitur(d))
    {
        harena_scriptura_scaenam(s, &d->bellum->scaena, &fenestella);
    }
    alioquin
    {
        _statum_scribere(cursus);
    }
    si (cursus->arbor.patet)
    {
        harena_arborem_pingere(&cursus->arbor, &cursus->artes, s);
    }
    alioquin si (cursus->tabella_patet)
    {
        _fundum_obscurare(cursus);
        constitutio_tabella_pingere(&cursus->tabella, cursus->scriptura,
            XVIII, TABELLAE_LINEAE, cursus->piscina);
        harena_scriptura_linea(s, CLXVIII, FALSUM,
            RGB(CC, CCVIII, CCXII),
            "Up Down   Left Right change   O default   Tab plays");
    }
    si (cursus->acuminis_quadra > ZEPHYRUM)
    {
        cursus->acuminis_quadra--;
        si (!cursus->tabella_patet)
        {
            _acumen_scribere(cursus);
        }
    }
    (vacuum)pictrix_tabulam_pingere(cursus->fenestra.pro.pictrix,
        cursus->scriptura, VERUM);
    harena_descensus_effigiem_pingere(&cursus->descensus_pictura,
        cursus->fenestra.pro.pictrix, cursus->scriptura, &fenestella);
    _bullas_pingere(cursus);
    piscina_reficere(cursus->piscina, nota);
}

interior vacuum
_capturas_curare (
    Cursus* cursus)
{
    character via[CC];

    si (captura_indicis_curare(&cursus->captura, &cursus->passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    si (cursus->petita[ZEPHYRUM])
    {
        sprintf(via, "%s/%s", DIRECTORIUM, cursus->petita);
        si (!_capere(cursus, via))
        {
            fprintf(stderr, "harena: cannot write %s\n", via);
        }
        cursus->petita[ZEPHYRUM] = '\0';
    }
}

/* linea in acta si debetur; in stderr cum numerus duplicatur, etiam
 * cursu certo aut occulto, ubi acta nulla sunt */
interior vacuum
_defectum_nuntiare (
                    Cursus* cursus,
    AmbulatorDefectusGenus  genus,
        constans character* quid,
                       i32  maximum,
                       i32  omissa,
                       b32  debetur,
                       i32* dictae)
{
    character additum[CC];

    si (debetur)
    {
        sprintf(additum, "semen %u, solum %u, passus %u",
            (insignatus integer)cursus->semen,
            cursus->in_hypogeo ? (insignatus integer)
                harena_descensus_profunditas(&cursus->descensus) : 0u,
            (insignatus integer)cursus->pugna.passus);
        (vacuum)ambulator_defectum_scribere(&cursus->defectus, genus,
            additum);
    }
    si (omissa > ZEPHYRUM && omissa / II >= *dictae)
    {
        *dictae = omissa;
        fprintf(stderr, "harena: too many %s, %u over the limit of %u"
            " not drawn\n", quid, (insignatus integer)omissa,
            (insignatus integer)maximum);
    }
}

/* post scaenam pictam: quid ultra limites omissum sit */
interior vacuum
_defectus_curare (
    Cursus* cursus)
{
    constans StatuaPictrixNumeri* n = harena_picturae_numeri(
        cursus->pictura);
            StatuaLocatarumNumeri index;

    si (!n)
    {
        redde;
    }
    cursus->facies_focorum     += (f64)n->facies_focorum;
    cursus->trianguli_focorum  += (f64)n->trianguli_focorum;
    ambulator_defectus_quadrum(&cursus->defectus,
        (s64)fenestra_tempus_ms());
    _defectum_nuntiare(cursus, AMBULATOR_DEFECTUS_PICTIONES, "pieces",
        HARENA_FENESTRA_PICTIONES, n->nimiae,
        ambulator_defectum_videre(&cursus->defectus,
            AMBULATOR_DEFECTUS_PICTIONES,
            HARENA_FENESTRA_PICTIONES + n->nimiae,
            HARENA_FENESTRA_PICTIONES, n->nimiae),
        &cursus->nimiae_dictae);
    statua_locatae_numeri(cursus->fenestra.pro.index, &index);
    _defectum_nuntiare(cursus, AMBULATOR_DEFECTUS_INDEX, "models",
        index.capacitas, index.omissae - cursus->omissae_priores,
        ambulator_defectus_summam_videre(&cursus->defectus,
            AMBULATOR_DEFECTUS_INDEX, index.capacitas, index.omissae),
        &cursus->omissae_dictae);
    cursus->omissae_priores = index.omissae;
}

/* @pars: ubi inter gradum priorem et praesentem */
/* acumen ad novum lumen antri solum pertinet; tuber suum habet */
interior b32
_acumen_valet (
    constans Cursus* cursus)
{
    redde cursus->lumen && cursus->picturae.lumen
        && !cursus->picturae.tuber;
}

/* numeri "pictura.tuber" et "pictura.acumen" mutati in pictricem;
 * ludus idem manet */
interior vacuum
_picturam_curare (
    Cursus* cursus)
{
    StatuaPictrixQualitas qualitas;
                      i32 latitudo;
                      i32 altitudo;
                      f32 scala = 1.0f;

    si (cursus->qualitas_data)
    {
        redde;
    }
    si (_acumen_valet(cursus))
    {
        pictrix_magnitudo(cursus->fenestra.pro.pictrix, &latitudo,
            &altitudo);
        scala = pictura_acuminis_scala(&cursus->picturae, latitudo,
            altitudo);
    }
    si (   cursus->tuber == cursus->picturae.tuber
        && cursus->scala == scala)
    {
        redde;
    }
    cursus->tuber  = cursus->picturae.tuber;
    cursus->scala  = scala;
    qualitas       = statua_pictrix_qualitas_ordinaria();
    si (cursus->tuber)
    {
        qualitas = pictura_tuberis_qualitas();
    }
    alioquin
    {
        qualitas.scala = scala;
    }
    statua_pictrix_qualitatem_ponere(cursus->fenestra.pro.sp,
        &qualitas);
}

interior vacuum
_pingere (
    Cursus* cursus,
       f32  pars)
{
            i32 personae[PUGNA_ATHLETAE];
            s64 initium = (s64)fenestra_tempus_ms();
            s64 capturae;
            s64 praesentatio;
            i32 latitudo;
            i32 altitudo;
    HarenaMores visus = _visus(cursus);

    _picturam_curare(cursus);
    si (cursus->lumen)
    {
        /* pictura simplex veterem servat */
        harena_lumen_mores_ponere(cursus->lumen, cursus->picturae.lumen
            && !cursus->picturae.tuber, cursus->picturae.claritas);
    }
    si (!pictrix_quadrum_incipere(cursus->fenestra.pro.pictrix,
        RGB(X, XVI, XX)))
    {
        redde;       /* fenestra minuta */
    }
    pictrix_magnitudo(cursus->fenestra.pro.pictrix, &latitudo,
        &altitudo);
    personae[ZEPHYRUM]  = cursus->persona[ZEPHYRUM];
    personae[I]         = harena_descensus_persona(&cursus->descensus,
        I, cursus->persona[I]);
    si (cursus->in_hypogeo)
    {
        harena_descensus_oculus(&cursus->descensus_pictura, pars);
    }
    si (!harena_pictura_pingere(cursus->pictura,
        cursus->fenestra.pro.index, cursus->fenestra.pro.sp,
        &cursus->pugna, &cursus->prior, &cursus->mores, &visus,
        personae, pars, latitudo, altitudo)
        && !proscaenium_machina_amissa(&cursus->fenestra.pro))
    {
        cursus->fractum = VERUM;
    }
    _defectus_curare(cursus);
    _scripturam_pingere(cursus);
    capturae = (s64)fenestra_tempus_ms();
    _capturas_curare(cursus);
    praesentatio  = (s64)fenestra_tempus_ms();
    initium       += praesentatio - capturae; /* imaginem scribere ludi non est */
    (vacuum)pictrix_praesentare(cursus->fenestra.pro.pictrix);
    si (cursus->census.quadra > LX)
    {
        i32 k;

        per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
        {
            f64 ms = pictrix_horologium_ms(cursus->fenestra.pro.pictrix,
                k);

            cursus->machinae_ms[k] += ms > 0.0 ? ms : 0.0;
        }
        cursus->machinae_lecta++;
    }
    quadrorum_census_addere(&cursus->census,
        (s64)fenestra_tempus_ms() - initium,
        (s64)fenestra_tempus_ms() - praesentatio);
}

/* iussa actorum ante gradum; FALSUM: fracta */
interior b32
_iussa_actorum (
    Cursus* cursus)
{
    constans character* linea;
      ConstitutioCausa  causa;

    dum ((linea = acta_ludi_iussum(&cursus->acta)) != NIHIL)
    {
        insignatus semen;
        insignatus nodi;
               s32 profunditas;
               s32 genus = ZEPHYRUM;
         character titulus[C];

        si (   sscanf(linea, "persona %99s", titulus) == I
            && personam_ludi_invenire(titulus) < PERSONAE_LUDI)
        {
            cursus->persona[ZEPHYRUM] = personam_ludi_invenire(
                titulus);
            perge;
        }
        si (   sscanf(linea, "persona_ii %99s", titulus) == I
            && personam_ludi_invenire(titulus) < PERSONAE_LUDI)
        {
            cursus->persona[I] = personam_ludi_invenire(titulus);
            perge;
        }
        si (   _duo_licent(cursus) && (strcmp(linea, "socius 1")
            == ZEPHYRUM || strcmp(linea, "socius 0") == ZEPHYRUM))
        {
            _socium_ponere(cursus, linea[VII] == '1');
            perge;
        }
        si (cursus->in_hypogeo && strcmp(linea, "saltus") == ZEPHYRUM)
        {
            cursus->ab_saltu       = VERUM;     /* acta vetera */
            cursus->saltus_primus  = II;
            perge;
        }
        si (   cursus->in_hypogeo && sscanf(linea, "saltus %d",
            &profunditas) == I)
        {
            cursus->ab_saltu       = VERUM;
            cursus->saltus_primus  = profunditas;
            perge;
        }
        si (   cursus->in_hypogeo && sscanf(linea, "carrus %d",
            &profunditas) == I)
        {
            cursus->ab_carro       = VERUM;
            cursus->saltus_primus  = profunditas;
            perge;
        }
        si (   cursus->in_hypogeo && sscanf(linea,
            "semitae %d %d", &profunditas, &genus) >= I)
        {
            cursus->semitarum_genus = genus > ZEPHYRUM && genus
                < (integer)HARENA_SEMITARUM_GENERA ? (i32)genus
                : ZEPHYRUM;
            genus                  = ZEPHYRUM;
            cursus->ab_carro       = VERUM;
            cursus->ab_semitis     = VERUM;
            cursus->saltus_primus  = profunditas;
            perge;
        }
        si (   cursus->in_hypogeo && sscanf(linea, "circus %d",
            &profunditas) == I)
        {
            cursus->ab_circo       = VERUM;
            cursus->saltus_primus  = profunditas;
            perge;
        }
        si (   cursus->in_hypogeo && sscanf(linea, "turba %d",
            &profunditas) == I)
        {
            cursus->ab_turba       = VERUM;
            cursus->saltus_primus  = profunditas;
            perge;
        }
        si (   cursus->in_hypogeo && sscanf(linea, "bellum %d",
            &profunditas) == I)
        {
            cursus->ab_bello       = VERUM;
            cursus->saltus_primus  = profunditas;
            perge;
        }
        si (strcmp(linea, "bellum_altum 1") == ZEPHYRUM)
        {
            cursus->altum = VERUM;
            perge;
        }
        si (strcmp(linea, "ludicra 1") == ZEPHYRUM)
        {
            cursus->ludicra = VERUM;
            perge;
        }
        si (   cursus->in_hypogeo && sscanf(linea, "vorago %d",
            &profunditas) == I)
        {
            cursus->ab_voragine    = VERUM;
            cursus->saltus_primus  = profunditas;
            perge;
        }
        si (   sscanf(linea, "artes %u %u", &semen, &nodi) == II
            && semen < ARTES_ARBORES)
        {
            /* puncta tum habita in actis non stant */
            cursus->artes_omnes    = VERUM;
            cursus->artes.initium  = (s32)ARTES_PUNCTA_SUMMA;
            (vacuum)artes_ponere(&cursus->artes, semen, nodi);
            perge;
        }
        si (sscanf(linea, "semen %u", &semen) == I)
        {
            (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
            cursus->semen = (i32)semen;
            _pugnam_novam(cursus);
            perge;
        }
        causa.textus[ZEPHYRUM] = '\0';
        si (!_ponere(cursus, linea, &causa))
        {
            fprintf(stderr, "harena: the run's '%s' is refused: %s\n",
                linea, causa.textus);
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior PugnaVoluntas
_voluntas (
    Cursus* cursus,
       i32  lusor)
{
         Ligamina* l = lusor ? &cursus->fenestra.secunda
             : &cursus->fenestra.ligamina;
    PugnaVoluntas v;
              f32 dextrorsum;
              f32 sursum;

    si (cursus->automaton && cursus->in_hypogeo)
    {
        redde harena_acta_voluntas(harena_descensus_automaton(
            &cursus->descensus, &cursus->pugna, lusor));
    }
    si (cursus->automaton && cursus->in_gigante)
    {
        redde harena_acta_voluntas(gigantes_automaton(&cursus->gigantes,
            &cursus->pugna, _mores_gigantis(cursus), lusor));
    }
    si (cursus->automaton)
    {
        redde harena_acta_voluntas(pugna_automaton_voluntas(
            &cursus->pugna, ZEPHYRUM));
    }
    harena_fenestra_directio(&cursus->fenestra, lusor, &dextrorsum,
        &sursum);
    si (   cursus->in_hypogeo
        && harena_descensus_oculo_alio(&cursus->descensus))
    {
        v.x = dextrorsum;
        v.z = -sursum;
    }
    alioquin
    {
        harena_directio_mundi(dextrorsum, sursum, &v.x, &v.z);
    }
    /* ictus brevior gradu quoque valet */
    v.ictus   = ligamina_ictum(l, HARENA_ACTIO_ICTUS)
        || ligamina_tenta(l, HARENA_ACTIO_ICTUS);
    v.saltus  = ligamina_ictum(l, HARENA_ACTIO_SALTUS)
        || ligamina_tenta(l, HARENA_ACTIO_SALTUS);
    v.fuga    = ligamina_ictum(l, HARENA_ACTIO_FUGA)
        || ligamina_tenta(l, HARENA_ACTIO_FUGA);
    si (cursus->in_hypogeo && cursus->descensus.in_circo)
    {
        /* trahentes: lapsus, ut in certaminibus solet */
        v.fuga = v.fuga || ligamina_ictum(l, HARENA_ACTIO_IACTUS)
            || ligamina_tenta(l, HARENA_ACTIO_IACTUS);
    }
    redde harena_acta_voluntas(v);
}

/* baculus dexter, aut mus; clavis sola hostem proximum petit */
interior IactusVoluntas
_iactus_voluntas (
    Cursus* cursus,
       i32  lusor)
{
           HarenaFenestra* f      = &cursus->fenestra;
                 Ligamina* l      = lusor ? &f->secunda : &f->ligamina;
    constans PugnaAthleta* a      = &cursus->pugna.athletae[lusor];
              HarenaMores  visus  = _visus(cursus);
           IactusVoluntas  v;
                      b32  mure = FALSUM;
                      f32  portata;
                      f32  dextrorsum;
                      f32  sursum;
                      i32  latitudo;
                      i32  altitudo;

    memset(&v, ZEPHYRUM, magnitudo(v));
    si (cursus->in_insidiis)
    {
        /* iacit: bulla ponendi tenta. telum: genus proximum */
        v.iacit = ligamina_ictum(l, HARENA_ACTIO_IACTUS)
            || ligamina_tenta(l, HARENA_ACTIO_IACTUS) || f->mus_ictus
            || f->mus_tentus;
        f->mus_ictus           = FALSUM;
        v.telum                = cursus->genera_petita > ZEPHYRUM;
        cursus->genera_petita  -= v.telum ? I : ZEPHYRUM;
        redde v;
    }
    v.telum  = cursus->artes.tela[lusor];
    portata  = v.telum == (i32)TELUM_ARCUS
        ? cursus->iactuum.sagitta.campi[IACTUS_PORTATA]
        : cursus->iactuum.forma.campi[IACTUS_PORTATA];
    si (cursus->automaton)
    {
        i32 meta = cursus->automaton_iacit ? missilia_hostem_quaerere(
            &cursus->pugna, a->x, a->y, a->z, portata, ZEPHYRUM)
            : PUGNA_NEMO;

        si (meta != PUGNA_NEMO)
        {
            v.x      = (cursus->pugna.creaturae[meta].x - a->x)
                / portata;
            v.z      = (cursus->pugna.creaturae[meta].z - a->z)
                / portata;
            /* arcum plenum solvit */
            v.iacit  = v.telum != (i32)TELUM_ARCUS || cursus
                ->descensus.iactus.lusores[lusor].manus.tensio < 1.0f;
        }
        redde harena_acta_iactus(v);
    }
    v.iacit = ligamina_ictum(l, HARENA_ACTIO_IACTUS)
        || ligamina_tenta(l, HARENA_ACTIO_IACTUS);
    si (!lusor)
    {
        mure                = f->mus_ictus || f->mus_tentus;
        cursus->mus_gradus  = f->mus_motus || mure ? MURIS_GRADUS
            : (cursus->mus_gradus > ZEPHYRUM ? cursus->mus_gradus - I
            : ZEPHYRUM);
        f->mus_ictus = FALSUM;
        f->mus_motus = FALSUM;
    }
    harena_fenestra_intentum(f, lusor, &dextrorsum, &sursum);
    si (dextrorsum != 0.0f || sursum != 0.0f)
    {
        harena_directio_mundi(dextrorsum, sursum, &v.x, &v.z);
        redde harena_acta_iactus(v);
    }
    si (lusor || !cursus->mus_gradus || (v.iacit && !mure))
    {
        redde v;
    }
    pictrix_magnitudo(f->pro.pictrix, &latitudo, &altitudo);
    si (harena_picturae_punctum(cursus->pictura, &visus,
        f->mus_dextrorsum, f->mus_sursum, (f32)latitudo
        / (f32)(altitudo > ZEPHYRUM ? altitudo : I), a->y, &v.x, &v.z))
    {
        f32 longitudo;

        v.x        = (v.x - a->x) / portata;
        v.z        = (v.z - a->z) / portata;
        longitudo  = (f32)sqrt((f64)(v.x * v.x + v.z * v.z));
        si (longitudo > 1.0f)
        {
            v.x /= longitudo;
            v.z /= longitudo;
        }
        v.iacit = mure;
    }
    redde harena_acta_iactus(v);
}

interior vacuum
_descensum_agere (
                    Cursus* cursus,
    constans PugnaVoluntas* voluntates)
{
           HarenaDescensus* d         = &cursus->descensus;
      HarenaDescensusMores  mores     = _mores_descensus(cursus);
                       b32  a_latere  = d->in_saltu;
    HarenaDescensusEventus  eventus;
                       i32  latitudo;
                       i32  altitudo;

    pictrix_magnitudo(cursus->fenestra.pro.pictrix, &latitudo,
        &altitudo);
    eventus = harena_descensus_gradi(d, &cursus->pugna, &mores,
        voluntates, a_latere ? harena_saltus_dimidium(d->saltus,
            (f32)latitudo / (f32)(altitudo > ZEPHYRUM ? altitudo : I))
            : 0.0f);
    si (!a_latere && !harena_descensus_oculo_alio(d))
    {
        harena_recessum_curare(&cursus->recessus, &cursus->pugna,
            !harena_descensus_commilito_adest(d));
    }
    si (eventus == HARENA_DESCENSUS_FRACTUS)
    {
        cursus->fractum = VERUM;
        redde;
    }
    si (d->in_bello && d->bellum->victus)
    {
        imprimere("harena: dux %u victus, solum %d, gradus %u, vitae"
            " %d %d\n", d->bellum->victi, d->bellum->profunditas,
            d->adventus, cursus->pugna.athletae[ZEPHYRUM].vita,
            cursus->pugna.athletae[I].vita);
    }
    si (eventus == HARENA_DESCENSUS_LOCUS_NOVUS)
    {
        _cursum_servare(cursus);
        _picturam_novam(cursus);
    }
    si (   eventus != HARENA_DESCENSUS_LOCUS_NOVUS
        || !harena_descensus_extra_hypogeum(d))
    {
        harena_descensus_picturam_gradui(&cursus->descensus_pictura,
            &cursus->pugna);
    }
}

/* gradus unus; FALSUM si acta finita sunt */
/* machina petit cum hostis prope est */
interior b32
_fauces_petuntur (
    Cursus* cursus,
       i32  lusor)
{
    constans PugnaAthleta* a = &cursus->pugna.athletae[lusor];
                      i32  k;

    si (cursus->in_insidiis)
    {
        /* utraque consumitur */
        b32 petit = ligamina_ictum(&cursus->fenestra.ligamina,
            HARENA_ACTIO_FAUCES);

        redde ligamina_ictum(&cursus->fenestra.ligamina,
            HARENA_ACTIO_PERSONA) || petit;
    }
    si (!cursus->automaton)
    {
        redde ligamina_ictum(lusor ? &cursus->fenestra.secunda
            : &cursus->fenestra.ligamina, HARENA_ACTIO_FAUCES);
    }
    si (   !cursus->in_hypogeo
        || harena_descensus_extra_hypogeum(&cursus->descensus)
        || harena_fauces_residui(cursus->descensus.fauces,
            cursus->descensus.merces.peculium.res[PECULIUM_FAUCES],
            lusor) == ZEPHYRUM
        || cursus->pugna.passus % XX != lusor)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &cursus->pugna.creaturae[k];
                           f32  x = c->x - a->x;
                           f32  z = c->z - a->z;

        si (c->adest && !c->aliena && x * x + z * z < 16.0f)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* machina ludit: eadem quae manus premeret */
interior vacuum
_insidiarum_automaton (
            Cursus* cursus,
     PugnaVoluntas* voluntas,
    IactusVoluntas* iactus,
               b32* evanescit)
{
    InsidiaeVoluntas struens;

    *voluntas = harena_acta_voluntas(harena_insidiae_automaton(
        &cursus->insidiae, &cursus->pugna, &struens));
    memset(iactus, ZEPHYRUM, magnitudo(*iactus));
    iactus->iacit  = struens.ponit;
    iactus->telum  = struens.proxima ? I : ZEPHYRUM;
    *evanescit     = struens.evanescit;
}

interior vacuum
_insidias_agere (
                    Cursus* cursus,
    constans PugnaVoluntas* voluntates,
                       b32  evanescit)
{
    constans IactusVoluntas* iactus =
        &cursus->descensus.iactus.voluntates[ZEPHYRUM];
           InsidiaeVoluntas struens;

    memset(&struens, ZEPHYRUM, magnitudo(struens));
    struens.ponit      = iactus->iacit;
    struens.evanescit  = evanescit;
    struens.proxima    = iactus->telum != ZEPHYRUM;
    harena_insidiae_gradi(&cursus->insidiae, &cursus->pugna,
        &cursus->mores, voluntates, &struens);
}

interior b32
_gradum_agere (
    Cursus* cursus)
{
    PugnaVoluntas voluntates[PUGNA_ATHLETAE];
              b32 petitiones[PUGNA_ATHLETAE];
              b32 dantur  = VERUM;
      HarenaMores visus   = _visus(cursus);
              i32 k;

    memset(voluntates, ZEPHYRUM, magnitudo(voluntates));
    memset(petitiones, ZEPHYRUM, magnitudo(petitiones));
    si (cursus->acta_dantur)
    {
        si (!_iussa_actorum(cursus))
        {
            cursus->fractum = VERUM;
            redde FALSUM;
        }
        dantur = harena_acta_proxima(&cursus->acta, voluntates,
            cursus->descensus.iactus.voluntates, petitiones);
    }
    alioquin si (cursus->automaton && cursus->in_insidiis)
    {
        _insidiarum_automaton(cursus, &voluntates[ZEPHYRUM],
            &cursus->descensus.iactus.voluntates[ZEPHYRUM],
            &petitiones[ZEPHYRUM]);
    }
    alioquin si (cursus->automaton && cursus->in_furto)
    {
        voluntates[ZEPHYRUM] = harena_acta_voluntas(
            harena_furtum_automaton(&cursus->furtum, &cursus->pugna));
    }
    alioquin
    {
        per (k = ZEPHYRUM; k < cursus->athletarum; k++)
        {
            voluntates[k] = _voluntas(cursus, k);
            cursus->descensus.iactus.voluntates[k]
                = _iactus_voluntas(cursus, k);
            petitiones[k] = _fauces_petuntur(cursus, k);
        }
    }
    si (!dantur)
    {
        redde FALSUM;
    }
    si (   cursus->inscribitur && !harena_acta_addere(
        &cursus->inscripta, voluntates,
        cursus->descensus.iactus.voluntates, petitiones))
    {
        fprintf(stderr, "harena: recording is full\n");
        cursus->inscribitur = FALSUM;
    }
    si (cursus->descensus.fauces)
    {
        memcpy(cursus->descensus.fauces->petunt, petitiones,
            magnitudo(petitiones));
    }
    (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
    _initium_artium_curare(cursus);
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        cursus->descensus.iactus.modi[k] = cursus->artes.nodi[k];
        cursus->descensus.iactus.arci[k]
            = cursus->artes.nodi[ARTES_ARCUS(k)];
        cursus->descensus.ictus.lusores[k].modi
            = cursus->artes.nodi[ARTES_ICTUS(k)];
        cursus->pugna.athletae[k].portata
            = cursus->visus.portata[harena_descensus_persona(
            &cursus->descensus, k, cursus->persona[k])];
    }
    cursus->descensus.persona  = cursus->persona[ZEPHYRUM];
    cursus->prior              = cursus->pugna;
    si (cursus->in_hypogeo)
    {
        i32 inventa = cursus->artes.inventa;

        _descensum_agere(cursus, voluntates);
        si (   !cursus->fractum && !cursus->descensus.in_saltu
            && !cursus->descensus.in_carro
            && !cursus->descensus.in_circo)
        {
            harena_artes_gradi(&cursus->liber, &cursus->artes,
                &cursus->descensus.iactus.missilia,
                &cursus->descensus.elementa.leges);
        }
        si (   harena_arbor_victos_curare(&cursus->experientia,
                &cursus->artes, &cursus->artium,
                &cursus->descensus.merces, PUGNA_DT)
            || cursus->artes.inventa != inventa)
        {
            _artes_servare(cursus);
        }
    }
    alioquin si (cursus->in_gigante)
    {
        gigantes_gradi(&cursus->gigantes, &cursus->pugna,
            &cursus->mores, _mores_gigantis(cursus), voluntates,
            PUGNA_DT);
        harena_recessum_curare(&cursus->recessus, &cursus->pugna,
            VERUM);
    }
    alioquin si (cursus->in_insidiis)
    {
        _insidias_agere(cursus, voluntates, petitiones[ZEPHYRUM]);
        visus = _visus(cursus);
    }
    alioquin si (cursus->in_furto)
    {
        harena_furtum_gradi(&cursus->furtum, &cursus->pugna,
            &cursus->mores, &voluntates[ZEPHYRUM]);
    }
    alioquin
    {
        pugna_gradi(&cursus->pugna, &cursus->mores, voluntates,
            PUGNA_DT);
    }
    harena_picturam_gradui(cursus->pictura, &cursus->pugna,
        &cursus->mores, &visus);
    harena_sonum_musicae_lucrum(&cursus->sonus, visus.musica);
    harena_sonum_illisus_eligere(&cursus->sonus, visus.carri_illisus);
    harena_sonum_gradui(&cursus->sonus, &cursus->pugna);
    si (cursus->in_hypogeo && !cursus->fractum)
    {
        harena_descensus_gigantem_gradui(&cursus->descensus_pictura,
            &cursus->pugna, &visus);
        harena_descensus_sonare(&cursus->descensus, &cursus->sonus);
        harena_descensus_aquam_gradui(&cursus->descensus_pictura,
            &cursus->prior, &cursus->pugna, &cursus->sonus);
    }
    si (cursus->in_insidiis)
    {
        harena_insidiarum_picturam_gradui(cursus->insidiarum_pictura,
            cursus->pictura, &cursus->pugna);
        harena_insidias_sonare(&cursus->insidiae, &cursus->sonus);
    }
    si (cursus->in_furto)
    {
        harena_furti_picturam_gradui(cursus->furti_pictura,
            cursus->pictura, &cursus->pugna);
        harena_furtum_sonare(&cursus->furtum, &cursus->sonus);
    }
    si (cursus->in_gigante)
    {
        harena_gigas_picturam_gradui(cursus->gigantis_pictura,
            cursus->pictura, cursus->gigantes.singuli,
            cursus->gigantes.numerus, &cursus->pugna,
            _mores_gigantis(cursus), &visus);
        per (k = ZEPHYRUM; k < cursus->gigantes.numerus; k++)
        {
            harena_sonum_gigantis(&cursus->sonus,
                &cursus->gigantes.singuli[k]);
        }
        harena_sonum_musicae(&cursus->sonus,
            harena_musica_aulae(&cursus->gigantes,
            cursus->trucum > ZEPHYRUM),
            gigantes_victi(&cursus->gigantes)
                ? HARENA_MUSICAE_TRANSITUS_VICTIS
                : HARENA_MUSICAE_TRANSITUS);
    }
    si (   !cursus->in_hypogeo
        && cursus->pugna.exitus != PUGNA_PUGNATUR)
    {
        si (   cursus->finis_gradus == ZEPHYRUM
            && cursus->pugna.exitus == PUGNA_VICTA)
        {
            cursus->victoriae++;
        }
        cursus->finis_gradus++;
        si (   cursus->in_furto && !cursus->acta_dantur
            && cursus->finis_gradus > II * FINIS_GRADUS)
        {
            _incipere(cursus);          /* transitus ipse ducit */
        }
        alioquin si (   !cursus->in_furto && !cursus->acta_dantur
                     && !cursus->automaton
                     && cursus->finis_gradus > FINIS_GRADUS
                     && ((voluntates[ZEPHYRUM].ictus
                     && !cursus->prior.athletae[ZEPHYRUM].prior_ictus)
                     || (voluntates[I].ictus
                     && !cursus->prior.athletae[I].prior_ictus)))
        {
            _incipere(cursus);
            /* idem ictus in pugna nova non ferit */
            cursus->pugna.athletae[ZEPHYRUM].prior_ictus = FALSUM;
        }
    }
    redde VERUM;
}

/* clavis tenta: statim, deinde post moram celeriter */
interior b32
_repetita (
      Cursus* cursus,
    Ligamina* l,
         i32  actio,
         b32* ulla)
{
    si (ligamina_ictum(l, actio))
    {
        cursus->tenta_gradus  = ZEPHYRUM;
        *ulla                 = VERUM;
        redde VERUM;
    }
    si (!ligamina_tenta(l, actio))
    {
        redde FALSUM;
    }
    *ulla = VERUM;
    redde cursus->tenta_gradus > REPETITIO_MORA
        && cursus->tenta_gradus % REPETITIO_GRADUS == ZEPHYRUM;
}

interior vacuum
_tabellam_curare (
    Cursus* cursus)
{
    ConstitutioTabella* t        = &cursus->tabella;
              Ligamina* l        = &cursus->fenestra.ligamina;
                   b32  ulla     = FALSUM;
                   b32  mutatum  = FALSUM;
             character  linea[IUSSUM_MAXIMUM];

    si (_repetita(cursus, l, HARENA_ACTIO_DEORSUM, &ulla))
    {
        constitutio_tabella_movere(t, I);
    }
    si (_repetita(cursus, l, HARENA_ACTIO_SURSUM, &ulla))
    {
        constitutio_tabella_movere(t, -I);
    }
    si (_repetita(cursus, l, HARENA_ACTIO_DEXTRORSUM, &ulla))
    {
        mutatum = constitutio_tabella_mutare(t, I, _nunc(),
            cursus->piscina);
    }
    si (_repetita(cursus, l, HARENA_ACTIO_SINISTRORSUM, &ulla))
    {
        mutatum = constitutio_tabella_mutare(t, -I, _nunc(),
            cursus->piscina);
    }
    /* partes: K et J, B et X */
    si (ligamina_ictum(l, HARENA_ACTIO_FUGA))
    {
        constitutio_tabella_saltare(t, I);
    }
    si (ligamina_ictum(l, HARENA_ACTIO_ICTUS))
    {
        constitutio_tabella_saltare(t, -I);
    }
    si (   ligamina_ictum(l, HARENA_ACTIO_ORDINARIUS)
        || ligamina_ictum(l, HARENA_ACTIO_PERSONA))
    {
        mutatum = constitutio_tabella_ordinare(t, _nunc(),
            cursus->piscina);
    }
    (vacuum)ligamina_ictum(l, HARENA_ACTIO_SALTUS);
    cursus->tenta_gradus = ulla ? cursus->tenta_gradus + I : ZEPHYRUM;
    si (mutatum)
    {
        sprintf(linea, "pone %s", t->mutata);
        _iussum_inscribere(cursus, linea);
        (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
    }
}

interior vacuum
_arborem_aperire (
    Cursus* cursus,
       i32  lusor)
{
    si (!cursus->in_hypogeo || cursus->acta_dantur)
    {
        redde;
    }
    _initium_artium_curare(cursus);
    harena_arborem_teli_aperire(&cursus->arbor, lusor
        ? &cursus->fenestra.secunda : &cursus->fenestra.ligamina,
        &cursus->artes,
        lusor);
    cursus->experientia.nuntius  = 0.0f;
    cursus->pausa                = FALSUM;
}

/* tabella artium: claves lusoris qui eam aperuit */
interior vacuum
_arborem_curare (
    Cursus* cursus)
{
    i32 lusor = cursus->arbor.tabella.lusor;
    i32 k;

    si (harena_arborem_curare(&cursus->arbor, lusor
        ? &cursus->fenestra.secunda : &cursus->fenestra.ligamina,
        &cursus->artes))
    {
        _artes_inscribere(cursus, lusor);
        _artes_servare(cursus);
    }
    /* quod alter hic pressit in ludo non valet; claudere potest:
     * moderamen cadere solet */
    per (k = ZEPHYRUM; k < II; k++)
    {
        Ligamina* l = k ? &cursus->fenestra.secunda
            : &cursus->fenestra.ligamina;

        harena_arbor_ictus_delere(l);
        si (ligamina_ictum(l, HARENA_ACTIO_PAUSA))
        {
            cursus->arbor.patet = FALSUM;
        }
        si (ligamina_ictum(l, HARENA_ACTIO_ARBOR))
        {
            cursus->arbor.patet = FALSUM;
        }
    }
    si (lusor && cursus->fenestra.abest)
    {
        cursus->arbor.patet = FALSUM;
    }
    cursus->fenestra.mus_ictus = FALSUM;
}

/* numerus ipsam eligit, ceterae proximam aut priorem. Acta personam
 * suam ferunt */
interior vacuum
_personam_eligere (
    Cursus* cursus)
{
    Ligamina* l        = &cursus->fenestra.ligamina;
         i32  persona  = cursus->persona[ZEPHYRUM];
         b32  mutata   = FALSUM;
         i32  k;

    /* in insidiis eadem clavis lusorem celat (_fauces_petuntur) */
    si (   !cursus->in_insidiis && ligamina_ictum(l,
        HARENA_ACTIO_PERSONA))
    {
        persona  = persona + I;
        mutata   = VERUM;
    }
    si (ligamina_ictum(l, HARENA_ACTIO_PERSONA_PRIOR))
    {
        persona  = persona + PERSONAE_LUDI - I;
        mutata   = VERUM;
    }
    per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
    {
        si (ligamina_ictum(l, (i32)HARENA_ACTIO_PERSONA_I + k))
        {
            persona  = k;
            mutata   = VERUM;
        }
    }
    si (mutata && !cursus->acta_dantur)
    {
        _personam_ponere(cursus, ZEPHYRUM, persona);
    }
    si (cursus->in_insidiis)
    {
        si (ligamina_ictum(l, HARENA_ACTIO_TELUM))
        {
            cursus->genera_petita += I;
        }
        si (ligamina_ictum(l, HARENA_ACTIO_TELUM_PRIUS))
        {
            cursus->genera_petita += INSIDIARUM_GENERA - I;
        }
        redde;
    }
    si (harena_arbor_telum_curare(l, &cursus->artes, ZEPHYRUM))
    {
        _artes_servare(cursus);
    }
}

/* lusor secundus: accessus, abitus, persona, pausa */
interior vacuum
_socium_curare (
    Cursus* cursus)
{
    HarenaFenestra* f      = &cursus->fenestra;
          Ligamina* l      = &f->secunda;
               b32  novus  = ligamina_ictum(l, HARENA_ACTIO_PERSONA);
               b32  priorem = ligamina_ictum(l,
                   HARENA_ACTIO_PERSONA_PRIOR);
               b32 pausam   = ligamina_ictum(l, HARENA_ACTIO_PAUSA);
               b32 abit     = ligamina_ictum(l, HARENA_ACTIO_TABELLA);
               b32 arborem  = ligamina_ictum(l, HARENA_ACTIO_ARBOR);

    f->socius_licet = _duo_licent(cursus) && !cursus->acta_dantur
        && !cursus->automaton && cursus->athletarum < II;
    si (f->abest)
    {
        f->abest              = FALSUM;
        cursus->socius_abest  = VERUM;
        cursus->pausa         = VERUM;
    }
    si (f->accessit)
    {
        f->accessit    = FALSUM;
        cursus->pausa  = FALSUM;
        si (cursus->athletarum < II)
        {
            _personam_inscribere(cursus, I);
            _socium_ponere(cursus, VERUM);
        }
        cursus->socius_abest = FALSUM;
    }
    si (   cursus->athletarum < II || cursus->tabella_patet
        || cursus->acta_dantur)
    {
        redde;
    }
    si (arborem)
    {
        _arborem_aperire(cursus, I);
        redde;
    }
    si (harena_arbor_telum_curare(l, &cursus->artes, I))
    {
        _artes_servare(cursus);
    }
    si (pausam)
    {
        cursus->pausa = !cursus->pausa;
    }
    si (novus || priorem)
    {
        _personam_ponere(cursus, I, cursus->persona[I] + (novus ? I
            : PERSONAE_LUDI - I));
    }
    /* primus sine moderamine redeunte pergit */
    si (   (cursus->pausa && abit) || (cursus->socius_abest
        && !cursus->pausa))
    {
        _socium_ponere(cursus, FALSUM);
    }
    si (cursus->pausa)
    {
        si (ligamina_ictum(l, HARENA_ACTIO_ICTUS))
        {
            _arborem_aperire(cursus, I);
        }
        (vacuum)ligamina_ictum(l, HARENA_ACTIO_SALTUS);
        (vacuum)ligamina_ictum(l, HARENA_ACTIO_FUGA);
        (vacuum)ligamina_ictum(l, HARENA_ACTIO_IACTUS);
    }
}

/* F9: gradus proximus in tabulam, ut tabella eundem monstret */
interior vacuum
_acumen_mutare (
    Cursus* cursus)
{
    ConstitutioAuctor auctor;
     ConstitutioCausa causa;

    si (cursus->qualitas_data || !_acumen_valet(cursus))
    {
        redde;
    }
    memset(&auctor, ZEPHYRUM, magnitudo(auctor));
    auctor.auctor = chorda_ex_literis("homo", cursus->piscina);
    auctor.tempus = _nunc();
    si (constitutio_ponere(cursus->tabula, CONSTITUTIO_MANUS, &auctor,
        PICTURA_ACUMINIS_VALOR, constitutio_valor_fractus(
            pictura_acumen_proximum(cursus->picturae.acumen)), &causa))
    {
        (vacuum)constitutio_ligata_scribere(cursus->tabula, FALSUM);
        cursus->acuminis_quadra = ACUMINIS_QUADRA;
    }
}

interior b32
_modus_chartarum (
    constans Cursus* cursus)
{
    redde !cursus->arbor.patet && !cursus->tabella_patet
        && !cursus->pausa && cursus->in_hypogeo
        && cursus->descensus.in_turba && cursus->descensus.turba->eligit;
}

/* puncta fenestrae -> pixela scripturae */
interior b32
_in_scripturam (
    constans Cursus* cursus,
                f32  digiti_x,
                f32  digiti_y,
                s32* x,
                s32* y)
{
    constans Pictrix* p = cursus->fenestra.pro.pictrix;
                 i32  latitudo  = ZEPHYRUM;
                 i32  altitudo  = ZEPHYRUM;
                 i32  pixela    = ZEPHYRUM;
                 i32  linearum  = ZEPHYRUM;
                 i32  mx;
                 i32  my;
                 i32  ml;
                 i32  ma;

    fenestra_obtinere_magnitudinem(cursus->fenestra.pro.fenestra,
        &latitudo, &altitudo);
    pictrix_magnitudo(p, &pixela, &linearum);
    si (   latitudo == ZEPHYRUM || altitudo == ZEPHYRUM
        || !pictrix_tabulae_locus(p, cursus->scriptura, ZEPHYRUM,
            ZEPHYRUM, cursus->scriptura->latitudo,
            cursus->scriptura->altitudo, &mx, &my, &ml, &ma)
        || ml == ZEPHYRUM || ma == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *x = (s32)floor((f64)((digiti_x * (f32)pixela / (f32)latitudo
        - (f32)mx) * (f32)cursus->scriptura->latitudo / (f32)ml));
    *y = (s32)floor((f64)((digiti_y * (f32)linearum / (f32)altitudo
        - (f32)my) * (f32)cursus->scriptura->altitudo / (f32)ma));
    redde VERUM;
}

/* ictus digiti extra bullas, in pixelis scripturae; FALSUM: nullus.
 * Semel legitur */
interior b32
_ictum_in_scriptura (
    Cursus* cursus,
       s32* x,
       s32* y)
{
    f32 digiti_x;
    f32 digiti_y;

    redde moderamen_tactile_ictum(&cursus->fenestra.tactile, &digiti_x,
            &digiti_y)
        && _in_scripturam(cursus, digiti_x, digiti_y, x, y);
}

/* digitus indicem personarum volvit */
interior vacuum
_electionem_trahere (
    Cursus* cursus)
{
    f32 ab_x;
    f32 ab_y;
    f32 nunc_x;
    f32 nunc_y;
    s32 x       = ZEPHYRUM;
    s32 y       = ZEPHYRUM;
    s32 x_nunc  = ZEPHYRUM;
    s32 y_nunc  = ZEPHYRUM;
    b32 tentus;

    tentus = moderamen_tactile_tractum(&cursus->fenestra.tactile, &ab_x,
            &ab_y, &nunc_x, &nunc_y)
        && _in_scripturam(cursus, ab_x, ab_y, &x, &y)
        && _in_scripturam(cursus, nunc_x, nunc_y, &x_nunc, &y_nunc);
    harena_electio_trahere(&cursus->electio, tentus, x, y, y_nunc - y);
}

/* artem in tabella, auctum in charta */
interior vacuum
_ictum_digiti_curare (
    Cursus* cursus)
{
    HarenaTurba* t = cursus->descensus.turba;
            b32  eligit = _modus_chartarum(cursus);
            s32  x;
            s32  y;

    si (   !_ictum_in_scriptura(cursus, &x, &y)
        || (!cursus->arbor.patet && !eligit))
    {
        redde;
    }
    si (eligit)
    {
        harena_turba_tangere(t, harena_scriptura_charta(t, x, y));
        redde;
    }
    (vacuum)artes_tabella_tangere(&cursus->arbor.tabella, x, y);
}

/* bullae quas hoc tempus poscit */
interior vacuum
_tactum_curare (
    Cursus* cursus)
{
    constans HarenaDescensus* d = &cursus->descensus;
           HarenaTactusModus  modus = HARENA_TACTUS_LUDUS;
constans ModeramenTactileBulla* bullae;
                         i32  numerus;

    si (cursus->arbor.patet)
    {
        modus = HARENA_TACTUS_ARBOR;
    }
    alioquin si (cursus->tabella_patet)
    {
        modus = HARENA_TACTUS_TABELLA;
    }
    alioquin si (cursus->pausa)
    {
        modus = cursus->iterum_petitur ? HARENA_TACTUS_CERTUS
            : HARENA_TACTUS_PAUSA;
    }
    alioquin si (cursus->in_hypogeo)
    {
        modus = harena_tactus_descensus(d, &cursus->pugna);
    }
    alioquin si (cursus->pugna.exitus == PUGNA_PERDITA)
    {
        modus = HARENA_TACTUS_CASUS;
    }
    alioquin si (cursus->in_furto)
    {
        modus = harena_tactus_furti(&cursus->furtum, &cursus->pugna);
    }
    cursus->arbor.tabella.vertere = cursus->fenestra.tactus
        ? harena_tactus_textus : NIHIL;
    bullae = harena_tactus_bullae(modus, &numerus);
    moderamen_tactile_bullas_ponere(&cursus->fenestra.tactile, bullae,
        numerus, harena_tactus_latentes(modus,
        cursus->in_hypogeo && !harena_descensus_oculo_alio(d),
        d->merces.peculium.res[PECULIUM_FAUCES] > ZEPHYRUM,
        cursus->electionis_scaena != NIHIL, FALSUM));
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
    HarenaFenestra* f = &cursus->fenestra;

    _tactum_curare(cursus);
    si (!harena_fenestra_curare(f) || cursus->exeundum)
    {
        redde FALSUM;
    }
    _ictum_digiti_curare(cursus);
    si (f->focus_amissus)
    {
        f->focus_amissus  = FALSUM;
        cursus->pausa     = cursus->pausa || (f->initus
            && !cursus->automaton);
    }
    si (cursus->arbor.patet && !cursus->automaton)
    {
        _arborem_curare(cursus);
        redde VERUM;
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_LUMEN))
    {
        cursus->picturae.lumen = !cursus->picturae.lumen;
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_CLARITAS))
    {
        cursus->picturae.claritas = cursus->picturae.claritas > 0.99f
            ? 0.0f : cursus->picturae.claritas + 0.25f;
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_ACUMEN))
    {
        _acumen_mutare(cursus);
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_ARBOR))
    {
        cursus->tabella_patet = FALSUM;
        _arborem_aperire(cursus, ZEPHYRUM);
        redde VERUM;
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_TABELLA))
    {
        cursus->tabella_patet  = !cursus->tabella_patet
            && !cursus->socius_abest;
        cursus->pausa          = FALSUM;
    }
    si (cursus->tabella_patet)
    {
        si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_PAUSA))
        {
            cursus->tabella_patet = FALSUM;
        }
        _tabellam_curare(cursus);
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_IACTUS);
        (vacuum)ligamina_ictum(&f->secunda, HARENA_ACTIO_IACTUS);
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_FAUCES);
        (vacuum)ligamina_ictum(&f->secunda, HARENA_ACTIO_FAUCES);
        f->mus_ictus = FALSUM;
        redde VERUM;
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_PAUSA))
    {
        cursus->pausa = !cursus->pausa;
    }
    _socium_curare(cursus);
    si (!cursus->in_furto)              /* rapulum est */
    {
        _personam_eligere(cursus);
    }
    si (   ligamina_ictum(&f->ligamina, HARENA_ACTIO_ITERUM)
        && !cursus->acta_dantur)
    {
        b32 rogandum = f->tactus && !cursus->iterum_petitur;

        cursus->iterum_petitur = rogandum;
        si (!rogandum)
        {
            _incipere(cursus);
        }
    }
    si (   !cursus->pausa || !f->tactus || (cursus->iterum_petitur
        && ligamina_ictum(&f->ligamina, HARENA_ACTIO_FUGA)))
    {
        cursus->iterum_petitur = FALSUM;
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_ABITUS))
    {
        cursus->abeundum = cursus->pausa
            && cursus->electionis_scaena != NIHIL;
    }
    si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_EXI) && cursus->pausa)
    {
        redde FALSUM;
    }
    si (cursus->pausa)
    {
        /* bullae in pausa pressae post eam non valent */
        si (ligamina_ictum(&f->ligamina, HARENA_ACTIO_ICTUS))
        {
            _arborem_aperire(cursus, ZEPHYRUM);
        }
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_SALTUS);
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_FUGA);
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_IACTUS);
        (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_FAUCES);
        (vacuum)ligamina_ictum(&f->secunda, HARENA_ACTIO_FAUCES);
        si (cursus->in_insidiis)
        {
            (vacuum)ligamina_ictum(&f->ligamina, HARENA_ACTIO_PERSONA);
            cursus->genera_petita = ZEPHYRUM;
        }
        f->mus_ictus = FALSUM;
    }
    redde VERUM;
}

/* media et pessima quadri mora, per spatia */
interior vacuum
_metiri (
    Cursus* cursus,
       s64  ms)
{
    character linea[CXXVIII];

    si (!cursus->mensurae)
    {
        redde;
    }
    cursus->mensurae_ms += ms;
    cursus->mensurae_quadra++;
    cursus->mensurae_pessimum = ms > cursus->mensurae_pessimum ? ms
        : cursus->mensurae_pessimum;
    si (cursus->mensurae_ms < MENSURAE_SPATIUM)
    {
        redde;
    }
    sprintf(linea, "floor %d light %d frames %u mean %.2f ms worst %d"
        " ms\n", cursus->in_hypogeo ? harena_descensus_profunditas(
            &cursus->descensus) : ZEPHYRUM, cursus->lumen
            && cursus->picturae.lumen ? I : ZEPHYRUM,
        cursus->mensurae_quadra, (f64)cursus->mensurae_ms
            / (f64)cursus->mensurae_quadra,
        (integer)cursus->mensurae_pessimum);
    (vacuum)filum_appendere_literis(MENSURAE_VIA, linea);
    cursus->mensurae--;
    cursus->mensurae_ms        = ZEPHYRUM;
    cursus->mensurae_pessimum  = ZEPHYRUM;
    cursus->mensurae_quadra    = ZEPHYRUM;
}



/* ==================================================
 * Index personarum (harena_electio.h)
 * ================================================== */

/* artes et cursus loculi electi; aut cursus novus */
interior vacuum
_personam_ludere (
               Cursus* cursus,
    constans Optiones* o)
{
    si (cursus->electionis_scaena)
    {
        cursus->locus              = cursus->electio.locus;
        cursus->persona[ZEPHYRUM]  = cursus->electio.servatae
            .loculi[cursus->locus].persona;
        cursus->descensus.persona  = cursus->persona[ZEPHYRUM];
    }
    harena_personae_viae(DIRECTORIUM, cursus->locus
        < HARENA_PERSONARUM_LOCULI ? cursus->locus : ZEPHYRUM,
        &cursus->viae);
    _artes_aperire(cursus, o);
    cursus->pausa           = FALSUM;
    cursus->tabella_patet   = FALSUM;
    cursus->iterum_petitur  = FALSUM;
    cursus->persona_quadra  = PERSONAE_QUADRA;
    cursus->persona_mutata  = ZEPHYRUM;
    /* errore artium aut disci in alia persona facto haec non tenetur */
    cursus->cursus_manet = o->pergere && !o->fixus && !o->acta;
    si (!_cursum_repetere(cursus))
    {
        _incipere(cursus);
    }
}

interior vacuum
_electionem_pingere (
    Cursus* cursus)
{
    AmbulatorElectioQuadrum q;
             PiscinaNotatio nota;

    _picturam_curare(cursus);
    si (!pictrix_quadrum_incipere(cursus->fenestra.pro.pictrix,
        RGB(X, XVI, XX)))
    {
        redde;
    }
    memset(&q, ZEPHYRUM, magnitudo(q));
    q.persona  = harena_electio_persona(&cursus->electio);
    q.mundi    = cursus->electionis_mundi;
    pictrix_magnitudo(cursus->fenestra.pro.pictrix, &q.latitudo,
        &q.altitudo);
    si (!ambulator_electio_scaenam_pingere(cursus->electionis_scaena,
        cursus->fenestra.pro.sp, cursus->fenestra.pro.index, &q)
        && !proscaenium_machina_amissa(&cursus->fenestra.pro))
    {
        cursus->fractum = VERUM;
    }
    nota = piscina_notare(cursus->piscina);
    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    cursus->electio.tactus = cursus->fenestra.tactus;
    harena_electio_pingere(&cursus->electio, cursus->scriptura,
        cursus->piscina);
    (vacuum)pictrix_tabulam_pingere(cursus->fenestra.pro.pictrix,
        cursus->scriptura, VERUM);
    _bullas_pingere(cursus);
    piscina_reficere(cursus->piscina, nota);
    _capturas_curare(cursus);
    (vacuum)pictrix_praesentare(cursus->fenestra.pro.pictrix);
}

/* machina amissa reficitur, et lux hypogei cum ea. VERUM: exeundum */
interior b32
_machina_perdita (
    Cursus* cursus)
{
    si (!proscaenium_machina_amissa(&cursus->fenestra.pro))
    {
        redde FALSUM;
    }
    si (proscaenium_machina_perdita(&cursus->fenestra.pro, "Harena"))
    {
        redde VERUM;
    }
    harena_lumen_restituere(cursus->lumen);
    redde FALSUM;
}

/* donec aliquis eligitur. FALSUM: exeundum. Qui in pausa huc venit et
 * eandem personam iterum eligit, ubi erat pergit */
interior b32
_electionem_agere (
               Cursus* cursus,
    constans Optiones* o)
{
         HarenaFenestra* f      = &cursus->fenestra;
          HarenaElectio* e      = &cursus->electio;
         HorologiumLudi  tempus;
    HarenaElectioExitus  exitus = HARENA_ELECTIO_MANET;
constans ModeramenTactileBulla* bullae;
                    i32  numerus;
                    s64  ms;
                    s32  x;
                    s32  y;

    cursus->abeundum = FALSUM;
    si (!harena_electio_aperire(e, DIRECTORIUM, cursus->piscina))
    {
        redde FALSUM;
    }
    horologium_ludi_initiare(&tempus, NIHIL, IV, NIHIL);
    horologium_ludi_incipere(&tempus, ZEPHYRUM);
    dum (exitus == HARENA_ELECTIO_MANET && !cursus->fractum)
    {
        bullae = harena_tactus_bullae(harena_electio_tactus(e),
            &numerus);
        moderamen_tactile_bullas_ponere(&f->tactile, bullae, numerus,
            harena_tactus_latentes(harena_electio_tactus(e), FALSUM,
            FALSUM, VERUM, FALSUM));
        si (   !harena_fenestra_curare(f) || cursus->exeundum
            || _machina_perdita(cursus))
        {
            redde FALSUM;
        }
        f->mus_ictus = FALSUM;
        si (!horologium_ludi_quadrum(&tempus, &ms))
        {
            fenestra_expectare_eventus(f->pro.fenestra,
                (Mora)horologium_ludi_mora(&tempus));
            perge;
        }
        si (_ictum_in_scriptura(cursus, &x, &y))
        {
            harena_electio_tangere(e, x, y);
        }
        _electionem_trahere(cursus);
        exitus = harena_electio_curare(e, &f->ligamina,
            cursus->piscina);
        si (   cursus->locus < HARENA_PERSONARUM_LOCULI
            && !e->servatae.loculi[cursus->locus].adest)
        {
            cursus->locus = HARENA_PERSONARUM_LOCULI;
        }
        cursus->electionis_mundi += (f32)ms / 1000.0f;
        harena_sonum_curare(&cursus->sonus, ms);
        _electionem_pingere(cursus);
        rogationes_curare(&cursus->rogationes);
    }
    f->focus_amissus = FALSUM;
    si (exitus != HARENA_ELECTIO_INTRAT || cursus->fractum)
    {
        redde FALSUM;
    }
    si (e->locus != cursus->locus)
    {
        _personam_ludere(cursus, o);
    }
    redde !cursus->fractum;
}

/* quadrum quodque gradus unus; nihil exspectatur */
interior vacuum
_ansa_fixa (
               Cursus* cursus,
    constans Optiones* o)
{
    dum (_iussa_curare(cursus) && !cursus->fractum)
    {
        si (!_gradum_agere(cursus))
        {
            frange;
        }
        (vacuum)passus_fixus_promovere(&cursus->passus);
        _pingere(cursus, 1.0f);
        quadrorum_caudam_addere(&cursus->cauda,
            (s64)fenestra_tempus_ms());
        cursus->quadra++;
        si (   (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
            || _machina_perdita(cursus))
        {
            frange;
        }
    }
}

/* tempus verum: LX gradus per secundam, pictura quot schirmus vult */
interior vacuum
_ansa_vera (
               Cursus* cursus,
    constans Optiones* o)
{
    GradusAequi aequi;
            s64 ms;
            i32 gradus;

    gradus_aequi_initiare(&aequi, GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    si (cursus->electionis_scaena && !_electionem_agere(cursus, o))
    {
        redde;
    }
    horologium_ludi_initiare(&cursus->tempus, NIHIL, IV, NIHIL);
    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (_iussa_curare(cursus) && !cursus->fractum)
    {
        b32 stat = cursus->pausa || cursus->tabella_patet
            || cursus->arbor.patet;

        si (cursus->abeundum)
        {
            si (!_electionem_agere(cursus, o))
            {
                frange;
            }
            horologium_ludi_initiare(&cursus->tempus, NIHIL, IV, NIHIL);
            horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
            aequi.reliquum = ZEPHYRUM;
            perge;
        }
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->fenestra.pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        si (stat)
        {
            aequi.reliquum  = ZEPHYRUM;
            gradus          = ZEPHYRUM;
        }
        alioquin
        {
            gradus = gradus_aequi_quot(&aequi, ms);
        }
        per (; gradus > ZEPHYRUM; gradus--)
        {
            si (!_gradum_agere(cursus))
            {
                cursus->exeundum = VERUM;
                frange;
            }
        }
        _metiri(cursus, ms);
        harena_sonum_curare(&cursus->sonus, ms);
        _pingere(cursus, stat ? 1.0f : gradus_aequi_pars(&aequi));
        rogationes_curare(&cursus->rogationes);
        cursus->quadra++;
        si (   (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
            || _machina_perdita(cursus))
        {
            frange;
        }
    }
}


/* ==================================================
 * Principale
 * ================================================== */

/* onus machinae quadri ultimi: triangula et memoria */
interior vacuum
_machinam_nuntiare (
    constans Cursus* cursus)
{
    constans StatuaPictrixNumeri* n = harena_picturae_numeri(
        cursus->pictura);
                  PictrixMemoria m;

    pictrix_memoria(cursus->fenestra.pro.pictrix, &m);
    imprimere("harena: onus: trianguli %u, umbrarum %u, pictiones %u,"
        " partes parvae omissae %u; memoria machinae KiB: vertices %u"
        " indices %u mutabiles %u texturae %u metae %u fenestra %u\n",
        n ? n->trianguli : ZEPHYRUM,
        n ? n->trianguli_umbrarum : ZEPHYRUM,
        n ? n->coacervatae : ZEPHYRUM, n ? n->parvae : ZEPHYRUM,
        m.vertices >> X, m.indices >> X, m.mutabiles >> X,
        m.texturae >> X, m.metae >> X, m.fenestrae >> X);
    imprimere("harena: cauda: quadra ultima %.2f ms\n",
        quadrorum_cauda_medium(&cursus->cauda));
    si (cursus->machinae_lecta > ZEPHYRUM)
    {
        constans PictrixOrdo* ordo  = statua_pictrix_ordo(
            cursus->fenestra.pro.sp);
                 f64 summa = 0.0;
                 i32 k;

        imprimere("harena: machina ms:");
        per (k = ZEPHYRUM; k < PICTRIX_HOROLOGIA; k++)
        {
            f64 ms = cursus->machinae_ms[k]
                / (f64)cursus->machinae_lecta;

            summa += ms;
            si (ms > 0.0005)
            {
                imprimere(" %s %.3f", k == ZEPHYRUM ? "resultus"
                    : pictrix_ordo_transitus_titulus(ordo, k - I), ms);
            }
        }
        imprimere(" summa %.3f\n", summa);
    }
}

interior integer
_ludere (
               Cursus* cursus,
    constans Optiones* o)
{
         BibliothecaRerum bibliotheca;
          HarenaApparatus apparatus;
    StatuaPictrixQualitas qualitas;

    si (   !passus_fixus_initiare(&cursus->passus, XVI)
        || (o->capturae && !passus_fixus_capturas_legere(
            &cursus->passus, o->capturae)))
    {
        redde _usus();
    }
    cursus->captura.basis  = o->basis;
    cursus->automaton      = o->automaton;
    cursus->semen          = o->semen ? o->semen : I;
    cursus->athletarum         = o->duo && (o->hypogeum || o->gigas)
        ? II : I;
    cursus->semen_datum      = o->semen > ZEPHYRUM || o->fixus;
    cursus->ab_saltu         = o->saltus;
    cursus->ab_carro         = o->carrus;
    cursus->ab_semitis       = o->semitae;
    cursus->semitarum_genus  = o->semitarum_genus;
    cursus->ab_circo         = o->circus;
    cursus->ab_voragine      = o->vorago;
    cursus->ludicra          = o->ludicra;
    cursus->ab_bello         = o->bellum;
    cursus->altum            = o->bellum_altum;
    cursus->ab_turba         = o->turba;
    cursus->saltus_primus      = o->solum ? o->solum
        : o->turba ? VIII : o->bellum_altum ? XIII : o->bellum ? VII
        : o->circus ? VIII : o->officina ? X
        : o->vorago ? IV
        : o->carrus ? V : II;
    cursus->persona[ZEPHYRUM]  = personam_ludi_invenire(o->persona);
    cursus->persona[I] = (cursus->persona[ZEPHYRUM] + I)
        % PERSONAE_LUDI;
    cursus->persona_quadra = PERSONAE_QUADRA;
    si (   !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !harena_fenestra_aperire(&cursus->fenestra, cursus->piscina,
            "Harena", o->latitudo, o->altitudo, o->occulta, !o->fixus,
            o->charta))
    {
        fprintf(stderr, "harena: cannot open a window with the"
            " graphics card\n");
        redde I;
    }
    cursus->fenestra.tactus = o->tactus;
    (vacuum)moderamen_tactile_picturam_initiare(&cursus->tactus,
        cursus->fenestra.pro.pictrix);
    cursus->qualitas_data = o->qualitas != NIHIL;
    si (!pictura_qualitatem_legere(o->qualitas, &qualitas))
    {
        (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
        redde _usus();
    }
    statua_pictrix_qualitatem_ponere(cursus->fenestra.pro.sp,
        &qualitas);
    /* secundus moderamen primum quod INITIO premitur capiet */
    cursus->fenestra.sedes.exspectat = cursus->athletarum > I;
    _numeros_aperire(cursus, o);
    (vacuum)ambulator_defectus_initiare(&cursus->defectus,
        !o->fixus && !o->acta && !o->occulta ? DEFECTUUM_VIA : NIHIL);
    (vacuum)bibliotheca_rerum_aperire(&bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    si (!harena_apparatum_struere(&apparatus, cursus->piscina,
        &bibliotheca, cursus->fenestra.pro.sp, cursus->in_hypogeo
        ? HARENA_LOCUS_HYPOGEUM : cursus->in_gigante
        ? HARENA_LOCUS_GIGANTIS : HARENA_LOCUS_CONCLAVE))
    {
        cursus->fractum = VERUM;
    }
    cursus->pictura            = apparatus.pictura;
    si (   cursus->pictura
        && (o->pannus == I || (!o->pannus && !o->fixus)))
    {
        harena_picturam_vestire(cursus->pictura);
    }
    cursus->gigantis_pictura   = apparatus.gigantis;
    cursus->descensus_pictura  = apparatus.descensus;
    si (   cursus->in_hypogeo && (o->lumen > ZEPHYRUM
        || (o->lumen < ZEPHYRUM && !o->fixus && !o->acta)))
    {
        /* certo cursu opera statim finiuntur: pictura eadem semper */
        cursus->opifices = o->fixus ? NIHIL : opifices_creare(I,
            cursus->piscina);
        cursus->lumen = harena_lumen_creare(cursus->piscina,
            cursus->fenestra.pro.pictrix, cursus->opifices);
        si (o->lumen > ZEPHYRUM)
        {
            cursus->picturae.lumen     = VERUM;
            cursus->picturae.claritas  = (f32)(o->lumen - I) * 0.25f;
        }
        harena_descensus_picturam_illuminare(&cursus->descensus_pictura,
            cursus->lumen);
        si (!cursus->lumen)
        {
            fprintf(stderr, "harena: no real light on this card\n");
        }
    }
    si (cursus->in_insidiis)
    {
        cursus->insidiarum_pictura = harena_insidiarum_pictura_creare(
            cursus->piscina, &cursus->insidiae);
        cursus->fractum = cursus->fractum
            || !cursus->insidiarum_pictura;
    }
    si (cursus->in_furto)
    {
        cursus->furti_pictura  = harena_furti_pictura_creare(
            cursus->piscina, &bibliotheca);
        cursus->fractum        = cursus->fractum
            || !cursus->furti_pictura;
    }
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        HARENA_SCRIPTURAE_LATITUDO, HARENA_SCRIPTURAE_ALTITUDO);
    cursus->inscribitur = o->inscribe && harena_acta_creare(
        &cursus->inscripta, cursus->piscina);
    si (o->modi && !_modos_ponere(cursus, o->modi))
    {
        redde _usus();
    }
    cursus->automaton_iacit = o->automaton && (o->modi || o->artes
        || o->cum_arcu);
    si (cursus->in_hypogeo && cursus->pictura)
    {
        si (!harena_descensus_creare(&cursus->descensus,
            cursus->piscina))
        {
            cursus->fractum = VERUM;
        }
        cursus->descensus.persona     = cursus->persona[ZEPHYRUM];
        cursus->descensus.personarum  = PERSONAE_LUDI;
    }
    si (   !cursus->pictura || !cursus->scriptura || cursus->fractum)
    {
        fprintf(stderr,
            "harena: cannot build the room (is %s there?)\n",
            HARENA_FIGURAE);
        (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
        redde I;
    }
    si (   o->solum && !o->cubiculum && !o->saltus && !o->carrus
        && !o->vorago && !o->bellum && !o->circus
        && !o->turba)
    {
        _solum_proprium_ponere(cursus);
    }
    si (o->mensura)
    {
        cursus->mensurae = MENSURAE_LINEAE;
        (vacuum)filum_scribere_literis(MENSURAE_VIA, "");
    }
    cursus->locus = HARENA_PERSONARUM_LOCULI;
    si (o->electio && o->hypogeum && !o->fixus && !o->acta)
    {
        cursus->electionis_scaena = ambulator_electio_scaena_creare(
            cursus->piscina, &bibliotheca);
    }
    si (!cursus->electionis_scaena)
    {
        _personam_ludere(cursus, o);
    }
    si (   !cursus->electionis_scaena && !cursus->ab_saltu && !cursus->ab_carro
        && !cursus->ab_voragine && !cursus->ab_bello
        && !cursus->ab_circo && !cursus->ab_furto
        && !cursus->ab_turba
        && (o->solum || o->cubiculum)
        && !_initium_ponere(cursus, o))
    {
        fprintf(stderr, "harena: no room called %s\n", o->cubiculum
            ? o->cubiculum : "");
        (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
        redde II;
    }
    si (o->fixus)
    {
        (vacuum)harena_sonum_aperire(&cursus->sonus, cursus->piscina,
            o->res, 0.0f);            /* tacet, sed vocari potest */
        _ansa_fixa(cursus, o);
    }
    alioquin
    {
        si (o->rogationes)
        {
            _portum_aperire(cursus, o->portus);
        }
        si (!harena_sonum_aperire(&cursus->sonus, cursus->piscina,
            o->res, o->volumen))
        {
            imprimere("harena: no sound\n");
        }
        _ansa_vera(cursus, o);
        harena_sonum_claudere(&cursus->sonus);
        rogationes_claudere(&cursus->rogationes);
    }
    si (   o->inscribe && !filum_scribere(o->inscribe,
        harena_acta_scribere(&cursus->inscripta, cursus->piscina)))
    {
        fprintf(stderr, "harena: cannot write %s\n", o->inscribe);
        cursus->fractum = VERUM;
    }
    imprimere("harena: finis: passus %u quadra %u unda %u exitus %d"
        " vita %d signatura %08x quadrum_medium_ms %.2f (praesentatio"
        " %.2f) maximum %ld in quadro %u\n", cursus->pugna.passus,
        cursus->quadra,
        cursus->pugna.unda, (integer)cursus->pugna.exitus,
        cursus->pugna.athletae[ZEPHYRUM].vita,
        pugna_signatura(&cursus->pugna),
        quadrorum_census_medium(&cursus->census),
        quadrorum_census_medium_praesentationis(&cursus->census),
        (longus)cursus->census.ms_maximum,
        cursus->census.quadrum_maximum);
    _machinam_nuntiare(cursus);
    si (cursus->in_hypogeo)
    {
        imprimere("harena: solum %d casus %d glandes %d\n",
            cursus->descensus.hypogeum.solum.profunditas,
            cursus->descensus.hypogeum.descensus,
            cursus->descensus.merces.peculium.nummi);
    }
    si (cursus->in_gigante)
    {
        imprimere("harena: gigas vita %d/%d gradus %u signatura %08x\n",
            cursus->gigantes.singuli[ZEPHYRUM].vita,
            cursus->gigantes.singuli[ZEPHYRUM].vita_summa,
            cursus->gigantes.singuli[ZEPHYRUM].gradus,
            gigantes_signatura(&cursus->gigantes));
    }
    si (cursus->in_insidiis)
    {
        imprimere("harena: insidiae circuitus %u nexus %u occisae %u"
            " optima"
            " %u supersunt %u signatura %08x\n",
            cursus->insidiae.circuitus, cursus->insidiae.nexus,
            cursus->insidiae.occisae, cursus->insidiae.optima,
            pugna_vivae(&cursus->pugna),
            harena_insidiae_signatura(&cursus->insidiae));
    }
    si (cursus->descensus.in_bello && cursus->descensus.bellum->altum)
    {
        constans HarenaBellum* b = cursus->descensus.bellum;

        imprimere("harena: bellum altum %d duces victi %u missi %u"
            " commilito %s genus %u artes %05x %05x %05x\n",
            b->profunditas, b->victi, b->missi,
            persona_ludi(b->commilito.persona)->titulus,
            (i32)b->commilito.genus,
            b->commilito.artes[COMMILITO_GLANS],
            b->commilito.artes[COMMILITO_ARCUS],
            b->commilito.artes[COMMILITO_ICTUS]);
    }
    si (cursus->in_furto)
    {
        imprimere("harena: furtum circuitus %u redditae %u tacta %u"
            " passus %u signatura %08x\n", cursus->furtum.circuitus,
            harena_furti_redditae(&cursus->furtum),
            cursus->furtum.tacta, cursus->furtum.passus,
            harena_furti_signatura(&cursus->furtum, &cursus->pugna));
    }
    si (cursus->pugna.athletarum > I)
    {
        imprimere("harena: lusores II vita %d\n",
            cursus->pugna.athletae[I].vita);
    }
    si (cursus->lumen)
    {
        constans HarenaLuminisNumeri* n = harena_lumen_numeri(
            cursus->lumen);

        imprimere("harena: lumen fontes %u electi %u cellae %u latus"
            " %.2f explorantes %u structurae %u umbrae: facies %.0f"
            " trianguli %.0f mutationes %u\n", n->fontes,
            n->electi, n->cellarum, (f64)n->cella, n->explorantium,
            n->structurae, cursus->facies_focorum,
            cursus->trianguli_focorum, n->mutationes);
        harena_lumen_destruere(cursus->lumen);
        opifices_destruere(cursus->opifices);
    }
    harena_picturam_exuere(cursus->pictura, cursus->fenestra.pro.sp);
    moderamen_tactile_picturam_solvere(&cursus->tactus);
    (vacuum)proscaenium_claudere(&cursus->fenestra.pro);
    /* artes in mutatione ipsa servatae sunt; descensus sine -pergere non
     * servatur */
    si (proscaenium_amissionem_nuntiare(&cursus->fenestra.pro,
        "Harena", PROSCAENIUM_SERVATA_NULLA))
    {
        redde I;
    }
    redde cursus->fractum ? I : ZEPHYRUM;
}

interior integer
_ludum_agere (
      integer   argc,
    character** argv)
{
    hic_manens character  responsum[ROGATIONES_RESPONSUM * II];
                Optiones  o;
                 Piscina* piscina;
                  Cursus* cursus;
                 integer  exitus = I;

    si (provenientia_respondere((s32)argc, argv, &provenientia_harena))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    si (o.rogare)
    {
        si (auscultator_rogare(o.portus, o.rogare, responsum,
            ROGATIONES_RESPONSUM * II) < ZEPHYRUM)
        {
            fprintf(stderr, "harena: no running harena answers\n");
            redde I;
        }
        imprimere("%s", responsum);
        redde ZEPHYRUM;
    }
    piscina  = piscina_generare_dynamicum("harena", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina = piscina;
    si (_tabulam_parare(cursus, &o) && _acta_legere(cursus, &o))
    {
        exitus = _ludere(cursus, &o);
    }
    si (cursus->numeri)
    {
        constitutio_acta_claudere(cursus->numeri);
    }
    si (cursus->volumen)
    {
        volumen_claudere(cursus->volumen);
    }
    si (cursus->tabula)
    {
        constitutio_destruere(cursus->tabula);
    }
    piscina_destruere(piscina);
    redde exitus;
}

integer
principale (
      integer   argc,
    character** argv)
{
    redde introitus_currere(argc, argv, _ludum_agere);
}
