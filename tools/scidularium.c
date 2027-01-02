/* tools/scidularium.c - bin/scidularium: scidularia linguarum, folia
 * vertenda, scidulae spectandae
 *
 * Specimen primum: duo libri (Latinus, Iaponicus) in mensa, folia
 * perspicua II x II, scidula una prope oculum cum tergo. Nihil
 * servatur, nihil invenitur: indices (scidulae/LINGUA.stml) dicunt quid
 * in loculis sit. Picturae in assets__communia/scidulae; clavis R eas
 * iterum legit.
 *
 * Usus: bin/scidularium (-usus)
 */

/* <aedilis obiectum="build/fabrica/provenientia/scidularium.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "fenestra_tempus.h"
#include "filum.h"
#include "horologium_ludi.h"
#include "imagines_schirmi.h"
#include "imago.h"
#include "iter_directoria.h"
#include "lectiones.h"
#include "ligamina.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "scidularium_imago.h"
#include "scidularium_index.h"
#include "scidularium_liber.h"
#include "scidularium_materia.h"
#include "scidularium_pictura.h"
#include "soni_ludi.h"
#include "tituli_schirmi.h"
#include "typarium.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_scidularium;

#define DIRECTORIUM          "build/scidularium"
#define VIA_LATINAE          "linguae/latina/latina.ttf"
#define PICTURARUM_SEDES     "scidulae/"
#define MENSARUM_SEDES       "mensae"
#define CHARTARUM_SEDES      "chartae"   /* intra tabulas */
#define CHARTAE_FINIS        ".png"
#define CHARTAE_MAXIMAE      VIII
#define MENSAE_FINIS         "-color.png"
#define MENSA_NULLA          M
#define MENSAE_MIXTAE        "-mixta"
#define MENSA_PRIMA          "nux"     /* initio, si adest */
#define MENSAE_TITULUS       LXIV
#define LIBRI                II
#define LOCI                 (SCIDULARII_PAGINAE * SCIDULARII_LOCULI)
#define LATUS_LIBRI          640u     /* textura in loculo */
#define LATUS_PROPE          1024u    /* textura ante oculum */
#define HOROLOGIUM           ZEPHYRUM
#define SECUNDAE_MAXIMAE     0.1f
#define LATUS_ABSENTIS       80.0f
#define PI                   3.14159265f
#define PROPE_ALTITUDO       0.84f    /* scidulae in schirmo */
#define PROPE_LATITUDO       0.86f
#define ITERATIO_PRIMA       0.34f
#define ITERATIO             0.13f
#define LIMEN_TRACTUS        0.012f   /* partes altitudinis fenestrae */
#define PRAESENTATIO_MORA    XX
#define TYPARIA_MAXIMA       XII      /* picturae tegumenti unius */
#define TYPARII_ALTITUDO_HIC 1024     /* celerius quam ordinaria */
#define ROTAE_MORA           0.25f    /* secundae ante novum typarium */
#define GYRUS_CLAUSI         (-0.42f) /* ut dorsum appareat */
#define GYRI_AMPLITUDO       1.30f
#define ORNAMENTI_LATUS      DXII     /* cellae campi */

nomen enumeratio {
    ACTIO_AGE = ZEPHYRUM,
    ACTIO_RETRO,
    ACTIO_VERTE,
    ACTIO_VARIA,
    ACTIO_PRIOR,
    ACTIO_PROXIMA,
    ACTIO_LIBER,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIO_RELEGE,
    ACTIO_MENSA,
    ACTIO_CHARTA,
    ACTIO_ROTA,                     /* deinde paria: minus, plus */
    ACTIO_ROTA_ULTIMA = ACTIO_ROTA + VII,
    ACTIO_ROTAS_REDDE,
    ACTIO_EXI,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { ACTIO_AGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_RETRO, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { ACTIO_RETRO, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { ACTIO_VERTE, LIGAMEN_RUNA, 'f' },
    { ACTIO_VERTE, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { ACTIO_VARIA, LIGAMEN_RUNA, 'v' },
    { ACTIO_VARIA, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { ACTIO_PRIOR, LIGAMEN_CLAVIS, CLAVIS_PAGINA_SURSUM },
    { ACTIO_PRIOR, LIGAMEN_RUNA, 'a' },
    { ACTIO_PRIOR, LIGAMEN_BULLA, MODERAMEN_BULLA_UMERUS_SINISTER },
    { ACTIO_PROXIMA, LIGAMEN_CLAVIS, CLAVIS_PAGINA_DEORSUM },
    { ACTIO_PROXIMA, LIGAMEN_RUNA, 'd' },
    { ACTIO_PROXIMA, LIGAMEN_BULLA, MODERAMEN_BULLA_UMERUS_DEXTER },
    { ACTIO_LIBER, LIGAMEN_CLAVIS, CLAVIS_TABULA },
    { ACTIO_LIBER, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { ACTIO_LIBER, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_SURSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_SURSUM },
    { ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_DEORSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEORSUM },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
        MODERAMEN_BULLA_CRUX_SINISTRA },
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEXTRA },
    { ACTIO_RELEGE, LIGAMEN_RUNA, 'r' },
    { ACTIO_MENSA, LIGAMEN_RUNA, 't' },
    { ACTIO_MENSA, LIGAMEN_BULLA, MODERAMEN_BULLA_BACULUS_DEXTER },
    { ACTIO_CHARTA, LIGAMEN_RUNA, 'p' },
    { ACTIO_CHARTA, LIGAMEN_BULLA, MODERAMEN_BULLA_BACULUS_SINISTER },
    { ACTIO_ROTA, LIGAMEN_RUNA, '1' },
    { ACTIO_ROTA + I, LIGAMEN_RUNA, '2' },
    { ACTIO_ROTA + II, LIGAMEN_RUNA, '3' },
    { ACTIO_ROTA + III, LIGAMEN_RUNA, '4' },
    { ACTIO_ROTA + IV, LIGAMEN_RUNA, '5' },
    { ACTIO_ROTA + V, LIGAMEN_RUNA, '6' },
    { ACTIO_ROTA + VI, LIGAMEN_RUNA, '7' },
    { ACTIO_ROTA + VII, LIGAMEN_RUNA, '8' },
    { ACTIO_ROTAS_REDDE, LIGAMEN_RUNA, '0' },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

nomen enumeratio {
    SONUS_SURGIT = ZEPHYRUM,
    SONUS_CADIT,
    SONUS_TEGUMENTUM,
    SONUS_EXTRAHIT,
    SONUS_CONDIT,
    SONUS_VERTIT,
    SONORUM
} Sonus;

/* chartae et pelliculae: strepitus breves. Campi ordine sonitus.h:
 * forma, impetus, mora, ictus, remissio, frequentia, clivus,
 * acceleratio, vibratus, celeritas, saltus, tempus, officium, clivus,
 * gravia, acuta, gradus, retentio, amplitudo, varietas */
hic_manens constans SonusLudi SONI[SONORUM] = {
    { "folium_surgit", 0.34f, { 4.0f, 0.05f, 0.06f, 0.0f, 0.22f,
        5200.0f, 1.2f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        900.0f, 6800.0f, 0.0f, 0.0f, 0.5f, 0.25f } },
    { "folium_cadit", 0.42f, { 4.0f, 0.004f, 0.02f, 0.5f, 0.11f,
        2600.0f, -3.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        160.0f, 3600.0f, 0.0f, 0.0f, 0.6f, 0.25f } },
    { "tegumentum", 0.60f, { 4.0f, 0.003f, 0.03f, 0.6f, 0.16f, 900.0f,
        -3.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 60.0f,
        1300.0f, 0.0f, 0.0f, 0.8f, 0.15f } },
    { "scidula_extrahitur", 0.30f, { 4.0f, 0.03f, 0.05f, 0.0f, 0.10f,
        6800.0f, 2.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1800.0f, 9000.0f, 0.0f, 0.0f, 0.5f, 0.2f } },
    { "scidula_conditur", 0.30f, { 4.0f, 0.02f, 0.05f, 0.0f, 0.08f,
        6200.0f, -2.5f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1400.0f, 8000.0f, 0.0f, 0.0f, 0.5f, 0.2f } },
    { "scidula_vertitur", 0.26f, { 4.0f, 0.02f, 0.02f, 0.3f, 0.06f,
        4200.0f, 1.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f,
        1100.0f, 7000.0f, 0.0f, 0.0f, 0.5f, 0.2f } }
};

nomen structura {
    constans character* res;
    constans character* capturae;
    constans character* basis;
    constans character* claves;          /* ad probationes */
    constans character* fontes[LIBRI];   /* NIHIL: ex indice */
    constans character* picturae[TYPARIA_MAXIMA]; /* tegumenti */
                   i32  picturarum;
                   b32  tempta;      /* rotae ostenduntur */
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;
                   i32  apertura;
                   i32  liber;
                   i32  tegumentum;
                   i32  mensa;
                   i32  charta;     /* I + numerus; 0 ordinaria */
                   f32  gyrus;
                   f32  volumen;
                   b32  occulta;
                   b32  fixus;
                   b32  mensura;
                   b32  ipse;
                   b32  tacitus;
                   b32  lineare;
} Optiones;

nomen enumeratio {
    MONITUM_CLAUSUM = ZEPHYRUM,
    MONITUM_CLAUSUM_BACULO,
    MONITUM_PAGINAE,
    MONITUM_PAGINAE_BACULO,
    MONITUM_SCIDULA,
    MONITUM_SCIDULA_BACULO,
    MONITA
} Monitum;

hic_manens constans character* constans TEXTUS_MONITORUM[MONITA] = {
    "Click to open      V  other cover      F  solid or outlined gold"
        "      T  other table      Tab  other binder",
    "A  open      Y  other cover      X  solid or outlined gold      "
        "Menu  other binder",
    "Drag a page or roll the wheel      Click a card      "
        "V  other picture      P  other paper      Tab  other binder",
    "LB, RB  turn      A  take a card      Y  other picture      "
        "Menu  other binder",
    "Click the card to turn it over      V  other picture      "
        "Click beside it to put it back",
    "A  turn over      Stick  tilt      Y  other picture      "
        "B  put back"
};

/* rotae quibus Franus typarium temptat */
nomen enumeratio {
    ROTA_ATRAMENTUM = ZEPHYRUM,
    ROTA_GRANA,
    ROTA_LINEA,
    ROTA_PRESSURA,
    ROTAE
} Rota;

hic_manens constans f32 ROTARUM_INITIA[ROTAE] = {
    0.0f, 1.0f, 3.0f, 1.0f
};
hic_manens constans f32 ROTARUM_GRADUS[ROTAE] = {
    0.05f, 0.5f, 0.5f, 0.25f
};
hic_manens constans f32 ROTARUM_FINES[ROTAE][II] = {
    { -0.45f, 0.45f }, { 0.0f, 20.0f }, { 1.0f, 12.0f }, { 0.0f, 4.0f }
};

nomen structura {
          ScidulariumIndex index;
           ScidulariumTypi typi;
                     Liber liber;
    ScidulariumLiberPictus pictus;
            PictrixTextura typaria[TYPARIA_MAXIMA];
                       f32 rationes[TYPARIA_MAXIMA];
                       i32 typariorum;
                       i32 typarium;
                       i32 charta;              /* chartarum: nulla */
                       b32 patebat;             /* ante mutationem */
            PictrixTextura frontes[LOCI][SCIDULARII_PICTURAE];
                       b32 temptatae[LOCI];     /* iam lectae */
                       i32 ante[LOCI];          /* pictura prior */
                       i32 electus;
                       i32 apertura;            /* reditus */
} Scidularium;

nomen enumeratio {
    TRACTUS_NULLUS = ZEPHYRUM,
    TRACTUS_PRESSUS,
    TRACTUS_FOLII
} TractusGenus;

nomen structura {
    f64 processor;
    f64 processor_maximus;
    f64 machina;
    s64 quadri_initium;
    s64 prius;
    s64 intervallum_maximum;
    i32 numerus;
    i32 tarda;
} Mensurae;

nomen structura {
              Piscina* piscina;
              Piscina* quadri;
              Piscina* officina;        /* picturae dum componuntur */
          Proscaenium  pro;
             Ligamina  ligamina;
       HorologiumLudi  tempus;
              Captura  captura;
      ImaginesSchirmi  imagines;
        TituliSchirmi  tituli;
       TitulusSchirmi  monita[MONITA];
       TitulusSchirmi  titulus_rotarum;
            character  textus_rotarum[CCLVI];
  constans character* constans* picturae; /* a Frano nominatae */
                  i32  picturarum;
                  i32  mensa_prima;
       PictrixTextura  chartae[CHARTAE_MAXIMAE];
                  f32  chartarum_rationes[CHARTAE_MAXIMAE];
                  i32  chartarum;
   constans character* claves;          /* ficta: una per XV quadra */
                  f32  rotae[ROTAE];
                  f32  rotarum_mora;    /* > 0: typarium exspectatur */
                  b32  tempta;
             SoniLudi  soni;
     BibliothecaRerum  bibliotheca;
   ScidulariumPictura  pictura;
    ScidulariumOculus  oculus;
                  f32  gyrus;           /* libri clausi, a manu */
          Scidularium* libri[LIBRI];
                  i32  activus;
                  b32  mutatur;         /* liber alter petitur */
                  f32  lapsus;          /* 0 activus in medio .. I */
    /* scidula ante oculum */
 ScidulariumPropinqua propinqua;
                  i32 locus;
                  b32 redit;
                  f32 prope_celeritas;
                  f32 versio;          /* 0 frons .. I tergum */
                  f32 versionis_celeritas;
                  b32 versa;
                  f32 inclinatio_x;
                  f32 inclinatio_y;
                  b32 prope_petitur;   /* texturae magnae legendae */
    /* manus */
                  f32 mus_x;           /* partes fenestrae 0 .. I */
                  f32 mus_y;
                  b32 mus_adest;
                  b32 baculo;
         TractusGenus tractus;
                  f32 pressus_x;
                  f32 pressus_y;
                  f32 tractus_s;
                  f32 iteratio;
                  i32 iterata;         /* Actio; ACTIONES: nulla */
                  f32 axis_x;
                  f32 axis_y;
                  f32 rotula;
                  f32 mundi;
                  f32 scaenarii;       /* manus ficta: tempus */
                  i32 scaena;
                  f32 moniti_vis;
                  i32 monitum;
                  i32 latitudo;        /* metae, pixela */
                  i32 altitudo;
                  i32 quadra;
                  b32 fractum;
                  b32 exeundum;
             Mensurae mensurae;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fputs(
        "usage: scidularium [-magnitudo WxH] [-volumen 0..1]\n"
        "            [-res DIR]\n"
        "            [-fons_latina PATH] [-fons_iaponica PATH]\n"
        "            [-ipse] [-mensura] [-occulta] [-fixus]\n"
        "            [-apertura N] [-quadra N] [-capturae A,B]\n"
        "            [-basis PATH] [-liber 0|1] [-tegumentum N]\n"
        "            [-lineare] [-gyrus RADIANS] [-mensa NUMBER]\n"
        "            [-charta NUMBER]\n"
        "            [-pictura FILE]... [-tempta] [-claves KEYS]\n",
        stderr);
    fputs(
        "Two ring binders with word cards. Drag a page, roll the\n"
        "wheel or press Page Down; click a card to look at it, click\n"
        "it again to turn it over. Tab changes the binder, V brings\n"
        "another picture of the same word to the front, R reads the\n"
        "pictures again, Q quits. On a closed binder V changes the\n"
        "cover picture and F its gold, solid or outlined. T changes\n"
        "the table: wood or tuff. Gamepad: LB and RB turn, A takes\n"
        "a card, pressing the right stick changes the table. P or\n"
        "the left stick changes the paper inside the covers.\n",
        stderr);
    fputs("-res names the asset folder (default ../rhubarb-assets);\n"
        "without it the cards have no pictures. -ipse plays by\n"
        "itself. -mensura prints frame times at the end.\n",
        stderr);
    redde II;
}

interior b32
_optionem_legere (
              Optiones* o,
    constans character* titulus,
    constans character* valor)
{
    hic_manens constans character* constans TEXTUS[] = {
        "-res", "-capturae", "-basis", "-claves", "-fons_latina",
            "-fons_iaponica"
    };
     constans character** metae[VI];
                integer   latitudo;
                integer   altitudo;
                    i32   k;

    metae[ZEPHYRUM]  = &o->res;
    metae[I]         = &o->capturae;
    metae[II]        = &o->basis;
    metae[III]       = &o->claves;
    metae[IV]        = &o->fontes[ZEPHYRUM];
    metae[V]         = &o->fontes[I];
    per (k = ZEPHYRUM; k < VI; k++)
    {
        si (strcmp(titulus, TEXTUS[k]) == ZEPHYRUM)
        {
            *metae[k] = valor;
            redde VERUM;
        }
    }
    si (strcmp(titulus, "-pictura") == ZEPHYRUM)
    {
        si (o->picturarum >= TYPARIA_MAXIMA)
        {
            redde FALSUM;
        }
        o->picturae[o->picturarum++]  = valor;
        o->tempta                     = VERUM;
        redde VERUM;
    }
    si (strcmp(titulus, "-volumen") == ZEPHYRUM)
    {
        o->volumen = (f32)atof(valor);
        redde o->volumen >= 0.0f && o->volumen <= 1.0f;
    }
    si (strcmp(titulus, "-apertura") == ZEPHYRUM)
    {
        o->apertura = (i32)atoi(valor) + I;
        redde o->apertura <= LIBRI_FOLIA_MAXIMA + I;
    }
    si (strcmp(titulus, "-liber") == ZEPHYRUM)
    {
        o->liber = (i32)atoi(valor);
        redde o->liber < LIBRI;
    }
    si (strcmp(titulus, "-tegumentum") == ZEPHYRUM)
    {
        o->tegumentum = (i32)atoi(valor);
        redde o->tegumentum < TYPARIA_MAXIMA;
    }
    si (strcmp(titulus, "-mensa") == ZEPHYRUM)
    {
        o->mensa = (i32)atoi(valor);
        redde o->mensa < SCIDULARII_MENSAE + SCIDULARII_MENSAE_ADDITAE;
    }
    si (strcmp(titulus, "-charta") == ZEPHYRUM)
    {
        o->charta = (i32)atoi(valor) + I;
        redde o->charta <= CHARTAE_MAXIMAE + I;
    }
    si (strcmp(titulus, "-gyrus") == ZEPHYRUM)
    {
        o->gyrus = (f32)atof(valor);
        redde o->gyrus > -1.5f && o->gyrus < 1.5f;
    }
    si (strcmp(titulus, "-quadra") == ZEPHYRUM)
    {
        o->quadra = (i32)atoi(valor);
        redde o->quadra > ZEPHYRUM && o->quadra < 1000000u;
    }
    si (   strcmp(titulus, "-magnitudo") == ZEPHYRUM
        && sscanf(valor, "%dx%d", &latitudo, &altitudo) == II
        && latitudo >= 320 && altitudo >= 180 && latitudo <= 7680
        && altitudo <= 4320)
    {
        o->latitudo = (i32)latitudo;
        o->altitudo = (i32)altitudo;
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
    o->basis     = DIRECTORIUM "/quadrum";
    o->latitudo  = 1440u;
    o->altitudo  = 900u;
    o->volumen   = 0.8f;
    o->mensa     = MENSA_NULLA;
    per (k = I; k < argc; k++)
    {
        si (strcmp(argv[k], "-occulta") == ZEPHYRUM)
        {
            o->occulta = VERUM;
        }
        alioquin si (strcmp(argv[k], "-fixus") == ZEPHYRUM)
        {
            o->fixus = VERUM;
        }
        alioquin si (strcmp(argv[k], "-mensura") == ZEPHYRUM)
        {
            o->mensura = VERUM;
        }
        alioquin si (strcmp(argv[k], "-tempta") == ZEPHYRUM)
        {
            o->tempta = VERUM;
        }
        alioquin si (strcmp(argv[k], "-lineare") == ZEPHYRUM)
        {
            o->lineare = VERUM;
        }
        alioquin si (strcmp(argv[k], "-ipse") == ZEPHYRUM)
        {
            o->ipse = VERUM;
        }
        alioquin si (   k + I < argc
                     && _optionem_legere(o, argv[k], argv[k + I]))
        {
            k++;
        }
        alioquin
        {
            fprintf(stderr, "scidularium: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    o->tacitus = o->occulta || o->fixus || !(o->volumen > 0.0f);
    redde VERUM;
}


/* ==================================================
 * Texturae
 * ================================================== */

interior vacuum
_texturam_solvere (
            Cursus* cursus,
    PictrixTextura* t)
{
    si (t->ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, *t);
    }
    t->ansa = ZEPHYRUM;
}

/* imago ex bibliotheca in officinam; FALSUM: deest aut laesa */
/* via quaevis, ut a systemate datur */
interior b32
_filum_picturae_legere (
                Cursus* cursus,
    constans character* via,
                 Imago* imago)
{
    ImagoFructus fructus;
          chorda octeti = filum_legere_totum(via, cursus->officina);

    si (octeti.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    fructus = imago_caricare_ex_memoria(octeti.datum, octeti.mensura,
        cursus->officina);
    si (!fructus.successus)
    {
        fprintf(stderr, "scidularium: cannot read %s\n", via);
        redde FALSUM;
    }
    *imago = fructus.imago;
    redde VERUM;
}

interior b32
_picturam_legere (
                Cursus* cursus,
    constans character* via,
                 Imago* imago)
{
       character relativa[SCIDULARII_VIA + XXXII];
       character tota[BIBLIOTHECA_RERUM_VIA_MAXIMA];

    sprintf(relativa, PICTURARUM_SEDES "%s", via);
    si (!bibliotheca_rerum_invenire(&cursus->bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, relativa, NIHIL, tota,
        (i32)magnitudo(tota)))
    {
        redde FALSUM;
    }
    redde _filum_picturae_legere(cursus, tota, imago);
}

interior PictrixTextura
_texturam_mittere (
      Cursus* cursus,
         i32  latitudo,
         i32  altitudo,
          i8* pixela)
{
    redde pictrix_texturam_creare(cursus->pro.pictrix, "scidula",
        latitudo, altitudo, PICTRIX_TEXTURA_RGBA8_SRGB, VERUM,
        (constans i32*)(constans vacuum*)pixela);
}

interior i8*
_pixela_parare (
    Cursus* cursus,
       i32  latitudo,
       i32  altitudo)
{
    redde (i8*)piscina_conari_allocare(cursus->officina,
        (memoriae_index)latitudo * altitudo * IV);
}

interior PictrixTextura
_frontem_facere (
              Cursus* cursus,
         Scidularium* s,
    constans Scidula* scidula,
                 i32  pictura,
                 i32  latus)
{
    PictrixTextura t;
             Imago imago;
               b32 adest = pictura < scidula->picturarum
                   && _picturam_legere(cursus,
                       scidula->picturae[pictura], &imago);
                i8* pixela = _pixela_parare(cursus, latus, latus * III
                    / II);

    t.ansa = ZEPHYRUM;
    si (!pixela)
    {
        redde t;
    }
    /* littera deficiens scidulam non tollit: pictura manet */
    (vacuum)scidulae_frontem_componere(&s->typi, &s->index, scidula,
        adest ? &imago : NIHIL, latus, pixela, cursus->officina);
    redde _texturam_mittere(cursus, latus, latus * III / II, pixela);
}

/* locus unus: picturae eius omnes aut loculus vacuus */
interior vacuum
_locum_legere (
         Cursus* cursus,
    Scidularium* s,
            i32  locus)
{
    constans Scidula* scidula = scidularium_scidula(&s->index, locus);
                 i32  k;

    s->temptatae[locus] = VERUM;
    si (!scidula)
    {
        redde;
    }
    si (scidula->status == SCIDULA_INVENTA)
    {
        i32 n = scidula->picturarum > ZEPHYRUM ? scidula->picturarum
            : I;

        per (k = ZEPHYRUM; k < n; k++)
        {
            piscina_vacare(cursus->officina);
            s->frontes[locus][k] = _frontem_facere(cursus, s, scidula,
                k, LATUS_LIBRI);
        }
    }
    {
        Imago  umbra;
          b32  adest;
           i8* pixela;

        piscina_vacare(cursus->officina);
        adest = scidula->status == SCIDULA_VISA
            && _picturam_legere(cursus, scidula->umbra, &umbra);
        pixela = _pixela_parare(cursus, LATUS_LIBRI, LATUS_LIBRI * III
            / II);
        si (   pixela && scidulae_vacuam_componere(&s->index, adest
            ? &umbra : NIHIL, LATUS_LIBRI, pixela, cursus->officina))
        {
            s->pictus.vacuae[locus] = _texturam_mittere(cursus,
                LATUS_LIBRI, LATUS_LIBRI * III / II, pixela);
        }
    }
    piscina_vacare(cursus->officina);
}

/* quae pictura in loculo ante sit, quae post eam */
interior vacuum
_locum_ordinare (
    Scidularium* s,
            i32  locus)
{
    constans Scidula* scidula = scidularium_scidula(&s->index, locus);
                 i32  n       = scidula ? scidula->picturarum
                     : ZEPHYRUM;
                 i32 a       = s->ante[locus];

    s->pictus.frontes[locus]           = s->frontes[locus][a];
    s->pictus.posteriores[locus].ansa  = ZEPHYRUM;
    s->pictus.laminae[locus]           = scidula && scidula->lamina;
    si (n > I)
    {
        s->pictus.posteriores[locus] = s->frontes[locus][(a + I) % n];
    }
}

interior i32
_distantia_paginae (
    constans Scidularium* s,
                     i32  locus)
{
    i32 a = (locus / SCIDULARII_LOCULI + I) / II;

    redde a > s->liber.apertura ? a - s->liber.apertura
        : s->liber.apertura - a;
}

/* locus unus per quadrum, proximus aperturae primum. Redde: VERUM si
 * aliquid lectum est */
interior b32
_texturas_curare (
    Cursus* cursus)
{
    i32 b;
    i32 k;

    per (b = ZEPHYRUM; b < LIBRI; b++)
    {
        Scidularium* s       = cursus->libri[(cursus->activus + b)
            % LIBRI];
                i32 optimus  = LOCI;
                i32 n        = s->index.paginarum * SCIDULARII_LOCULI;

        per (k = ZEPHYRUM; k < n; k++)
        {
            si (   !s->temptatae[k] && (optimus == LOCI
                || _distantia_paginae(s, k) < _distantia_paginae(s,
                    optimus)))
            {
                optimus = k;
            }
        }
        si (optimus < LOCI)
        {
            _locum_legere(cursus, s, optimus);
            _locum_ordinare(s, optimus);
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_loci_texturas_solvere (
         Cursus* cursus,
    Scidularium* s,
            i32  locus)
{
    i32 k;

    per (k = ZEPHYRUM; k < SCIDULARII_PICTURAE; k++)
    {
        _texturam_solvere(cursus, &s->frontes[locus][k]);
    }
    _texturam_solvere(cursus, &s->pictus.vacuae[locus]);
    s->pictus.frontes[locus].ansa      = ZEPHYRUM;
    s->pictus.posteriores[locus].ansa  = ZEPHYRUM;
    s->temptatae[locus]                = FALSUM;
}

/* pictura cuius titulus verbo indicis respondet sponte apparet,
 * etiam si index scidulam nondum inventam dicit: picturae catervatim
 * veniunt */
interior vacuum
_picturas_quaerere (
    constans Cursus* cursus,
        Scidularium* s)
{
    character relativa[SCIDULARII_VIA + XXXII];
    character tota[BIBLIOTHECA_RERUM_VIA_MAXIMA];
    character via[SCIDULARII_VIA];
          i32 locus;
          i32 n;
          i32 k;

    per (locus = ZEPHYRUM; locus < LOCI; locus++)
    {
        Scidula* scidula = &s->index.loculi[locus
            / SCIDULARII_LOCULI][locus % SCIDULARII_LOCULI];

        per (n = I; n <= SCIDULARII_PICTURAE; n++)
        {
            si (!scidularium_viam_picturae(&s->index, scidula, n, via))
            {
                frange;
            }
            per (k = ZEPHYRUM; k < scidula->picturarum
                && strcmp(scidula->picturae[k], via) != ZEPHYRUM; k++)
            {
            }
            sprintf(relativa, PICTURARUM_SEDES "%s", via);
            si (   k == scidula->picturarum && k < SCIDULARII_PICTURAE
                && bibliotheca_rerum_invenire(&cursus->bibliotheca,
                    BIBLIOTHECA_RERUM_COMMUNIA, relativa, NIHIL, tota,
                    (i32)magnitudo(tota)))
            {
                strcpy(scidula->picturae[scidula->picturarum++], via);
                scidula->status = SCIDULA_INVENTA;
            }
        }
    }
}

/* clavis R: picturae mutatae sine novo cursu videntur */
interior vacuum
_picturas_relegere (
    Cursus* cursus)
{
    i32 b;
    i32 k;

    per (b = ZEPHYRUM; b < LIBRI; b++)
    {
        per (k = ZEPHYRUM; k < LOCI; k++)
        {
            _loci_texturas_solvere(cursus, cursus->libri[b], k);
        }
        _picturas_quaerere(cursus, cursus->libri[b]);
    }
}


/* ==================================================
 * Scidula ante oculum
 * ================================================== */

interior f32
_coerce (
    f32 x,
    f32 a,
    f32 b)
{
    redde x < a ? a : x > b ? b : x;
}

interior f32
_lenis (
    f32 t)
{
    t = _coerce(t, 0.0f, 1.0f);
    redde t * t * (3.0f - 2.0f * t);
}

/* elastrum sine oscillatione */
interior vacuum
_ad_metam (
    f32* valor,
    f32* celeritas,
    f32  meta,
    f32  vis,
    f32  secundae)
{
    f32 a = (meta - *valor) * vis * vis - *celeritas * 2.0f * vis;

    *celeritas  += a * secundae;
    *valor      += *celeritas * secundae;
}

interior Scidularium*
_liber (
    constans Cursus* cursus)
{
    redde cursus->libri[cursus->activus];
}

interior vacuum
_sonare (
    Cursus* cursus,
       i32  sonus,
       f32  lucrum,
       f32  positio)
{
    soni_ludi_sonare(&cursus->soni, sonus, lucrum, positio);
}

interior vacuum
_propinquam_solvere (
    Cursus* cursus)
{
    _texturam_solvere(cursus, &cursus->propinqua.frons);
    _texturam_solvere(cursus, &cursus->propinqua.tergum);
    cursus->propinqua.adest        = FALSUM;
    _liber(cursus)->pictus.absens  = SCIDULARII_LOCUS_NULLUS;
}

interior vacuum
_extrahere (
    Cursus* cursus,
       i32  locus)
{
    Scidularium* s = _liber(cursus);

    si (   locus >= LOCI || cursus->propinqua.adest
        || !liber_locus_patet(&s->liber, locus)
        || s->pictus.frontes[locus].ansa == ZEPHYRUM)
    {
        redde;
    }
    memset(&cursus->propinqua, ZEPHYRUM, magnitudo(cursus->propinqua));
    cursus->propinqua.adest      = VERUM;
    cursus->propinqua.lamina     = s->pictus.laminae[locus];
    cursus->locus                = locus;
    cursus->redit                = FALSUM;
    cursus->prope_celeritas      = 0.0f;
    cursus->versio               = 0.0f;
    cursus->versionis_celeritas  = 0.0f;
    cursus->versa                = FALSUM;
    cursus->inclinatio_x         = 0.0f;
    cursus->inclinatio_y         = 0.0f;
    cursus->prope_petitur        = VERUM;
    s->pictus.absens             = locus;
    _sonare(cursus, SONUS_EXTRAHIT, 1.0f, 0.0f);
}

interior vacuum
_reponere (
    Cursus* cursus)
{
    si (cursus->propinqua.adest && !cursus->redit)
    {
        cursus->redit = VERUM;
        cursus->versa = FALSUM;
        _sonare(cursus, SONUS_CONDIT, 1.0f, 0.0f);
    }
}

/* tergum statim, textura magna frontis post volatum */
interior vacuum
_propinquam_componere (
    Cursus* cursus)
{
          Scidularium* s       = _liber(cursus);
     constans Scidula* scidula = scidularium_scidula(&s->index,
         cursus->locus);
                   i8* pixela;

    si (!cursus->prope_petitur || !cursus->propinqua.adest || !scidula)
    {
        redde;
    }
    si (cursus->propinqua.tergum.ansa != ZEPHYRUM)
    {
        /* pictura magna tarde legitur: cum scidula iam paene stat,
         * ne volatus haereat; interim parva ostenditur */
        si (cursus->propinqua.prope > 0.97f)
        {
            cursus->prope_petitur = FALSUM;
            piscina_vacare(cursus->officina);
            cursus->propinqua.frons = _frontem_facere(cursus, s,
                scidula, s->ante[cursus->locus], LATUS_PROPE);
        }
        redde;
    }
    piscina_vacare(cursus->officina);
    pixela = _pixela_parare(cursus, LATUS_PROPE, LATUS_PROPE * III
        / II);
    si (pixela)
    {
        (vacuum)scidulae_tergum_componere(&s->typi, &s->index, scidula,
            LATUS_PROPE, pixela, cursus->officina);
        cursus->propinqua.tergum = _texturam_mittere(cursus,
            LATUS_PROPE, LATUS_PROPE * III / II, pixela);
    }
}

/* pictura alia eiusdem verbi ante venit */
interior vacuum
_typarium_eligere (
    Scidularium* s,
            i32  k)
{
    s->typarium              = k;
    s->pictus.typarium       = s->typaria[k];
    s->pictus.typarii_ratio  = s->rationes[k];
}

/* typarium ex lineis @imaginis secundum rotas; FALSUM: causa dicta */
interior b32
_typarium_secare (
                 Cursus* cursus,
            Scidularium* s,
                    i32  k,
         constans Imago* imago,
     constans character* via)
{
    TypariumOptiones o;
            Typarium t;

    o.altitudo    = TYPARII_ALTITUDO_HIC;
    o.linea       = cursus->rotae[ROTA_LINEA];
    o.grana       = cursus->rotae[ROTA_GRANA];
    o.atramentum  = cursus->rotae[ROTA_ATRAMENTUM];
    si (!typarium_facere(imago, &o, cursus->officina, &t))
    {
        fprintf(stderr, "scidularium: %s: %s\n", via, t.causa);
        redde FALSUM;
    }
    _texturam_solvere(cursus, &s->typaria[k]);
    s->typaria[k] = pictrix_texturam_creare(cursus->pro.pictrix,
        "typarium", t.imago.latitudo, t.imago.altitudo,
        PICTRIX_TEXTURA_RGBA8, VERUM,
        (constans i32*)(constans vacuum*)t.imago.pixela);
    s->rationes[k]              = (f32)t.imago.latitudo
        / (f32)t.imago.altitudo;
    s->pictus.typarii_altitudo  = t.imago.altitudo;
    redde VERUM;
}

/* Picturae linearum: primum quas Franus nominavit, deinde
 * scidulae/tegumenta/LINGUA-N. Novum legitur typarium unum (@solum)
 * aut omnia (TYPARIA_MAXIMA) */
interior vacuum
_typaria_legere (
         Cursus* cursus,
    Scidularium* s,
            i32  solum)
{
    i32 k;
    i32 n = ZEPHYRUM;

    per (k = ZEPHYRUM; n < TYPARIA_MAXIMA; k++)
    {
                 character  relativa[SCIDULARII_VIA];
        constans character* via = relativa;
                     Imago  imago;
                       b32  lecta;

        si (solum != TYPARIA_MAXIMA && n != solum)
        {
            n++;
            perge;
        }
        piscina_vacare(cursus->officina);
        si (k < cursus->picturarum)
        {
            via    = cursus->picturae[k];
            lecta  = _filum_picturae_legere(cursus, via, &imago);
            si (!lecta)
            {
                fprintf(stderr, "scidularium: %s ?\n", via);
            }
        }
        alioquin
        {
            sprintf(relativa, "tegumenta/%s-%u.png", s->index.lingua,
                k - cursus->picturarum + I);
            lecta = _picturam_legere(cursus, relativa, &imago);
        }
        si (lecta && _typarium_secare(cursus, s, n, &imago, via))
        {
            n++;
        }
        alioquin si (k >= cursus->picturarum)
        {
            frange;
        }
        si (solum != TYPARIA_MAXIMA)
        {
            frange;
        }
    }
    si (solum == TYPARIA_MAXIMA)
    {
        s->typariorum = n;
    }
    _typarium_eligere(s, s->typarium < s->typariorum ? s->typarium
        : ZEPHYRUM);
}

interior vacuum
_rotam_movere (
    Cursus* cursus,
       i32  rota,
       f32  gradus)
{
    i32 k;

    si (_liber(cursus)->liber.apertus || cursus->mutatur)
    {
        redde;
    }
    cursus->tempta       = VERUM;
    cursus->rotae[rota]  = _coerce(cursus->rotae[rota] + gradus
        * ROTARUM_GRADUS[rota], ROTARUM_FINES[rota][ZEPHYRUM],
        ROTARUM_FINES[rota][I]);
    si (rota != ROTA_PRESSURA)
    {
        cursus->rotarum_mora = ROTAE_MORA;
    }
    per (k = ZEPHYRUM; k < LIBRI; k++)
    {
        cursus->libri[k]->pictus.pressura
            = cursus->rotae[ROTA_PRESSURA];
    }
}

/* rotis quietis typarium visum novum secatur; cetera cum eliguntur */
interior vacuum
_rotas_curare (
    Cursus* cursus,
       f32  secundae)
{
    si (cursus->rotarum_mora <= 0.0f)
    {
        redde;
    }
    cursus->rotarum_mora -= secundae;
    si (cursus->rotarum_mora <= 0.0f)
    {
        Scidularium* s = _liber(cursus);

        si (s->typariorum > ZEPHYRUM)
        {
            _typaria_legere(cursus, s, s->typarium);
        }
    }
}

/* Mensae ex picturis: scidulae/mensae/TITULUS-color.png, et si adsunt
 * TITULUS-normal.png, TITULUS-roughness.png; secundum litteras */
interior b32
_mensam_legere (
                  Cursus* cursus,
      constans character* titulus)
{
    hic_manens constans character* constans PARTES[III] = { "color",
        "normal", "roughness" };
    ScidulariumMateria m;
                 Imago imagines[III];
                   b32 adest[III];
             character via[SCIDULARII_VIA];
                   i32 k;

    piscina_vacare(cursus->officina);
    per (k = ZEPHYRUM; k < III; k++)
    {
        sprintf(via, MENSARUM_SEDES "/%s-%s.png", titulus, PARTES[k]);
        adest[k] = _picturam_legere(cursus, via, &imagines[k]);
    }
    si (   !adest[ZEPHYRUM]
        || !scidularium_materiam_componere(cursus->officina,
            &imagines[ZEPHYRUM], adest[I] ? &imagines[I] : NIHIL,
            adest[II] ? &imagines[II] : NIHIL, &m))
    {
        fprintf(stderr, "scidularium: table %s: the pictures must be "
            "readable PNG files of one size\n", titulus);
        redde FALSUM;
    }
    si (strcmp(titulus, MENSA_PRIMA) == ZEPHYRUM)
    {
        cursus->mensa_prima = cursus->pictura.mensarum;
    }
    k = (i32)strlen(titulus);
    redde scidularium_mensam_addere(&cursus->pictura, &m,
        k > (i32)strlen(MENSAE_MIXTAE) && strcmp(titulus + k
        - strlen(MENSAE_MIXTAE), MENSAE_MIXTAE) == ZEPHYRUM);
}

/* picturae directorii quae @finis habent, sine eo, ordine litterarum;
 * redde numerum */
interior i32
_titulos_quaerere (
                Cursus* cursus,
    constans character* sedes,
    constans character* finis,
             character  tituli[SCIDULARII_MENSAE_ADDITAE]
                              [MENSAE_TITULUS])
{
               character  tota[BIBLIOTHECA_RERUM_VIA_MAXIMA];
     DirectoriumIterator* iter;
    DirectoriumIntroitus* e;
                     i32  n = ZEPHYRUM;
                     i32  f = (i32)strlen(finis);
                     i32  k;

    (vacuum)bibliotheca_rerum_invenire(&cursus->bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, sedes, NIHIL, tota,
        (i32)magnitudo(tota));
    piscina_vacare(cursus->officina);
    iter = tota[ZEPHYRUM] && directorium_existit(tota)
        ? directorium_iterator_aperire(tota, cursus->officina) : NIHIL;
    si (!iter)
    {
        redde ZEPHYRUM;
    }
    dum ((e = directorium_iterator_proximum(iter)) != NIHIL)
    {
        character titulus[MENSAE_TITULUS];
              i32 m = e->titulus.mensura;

        si (   m <= f || m - f >= MENSAE_TITULUS
            || n >= SCIDULARII_MENSAE_ADDITAE
            || e->titulus.datum[ZEPHYRUM] == (i8)'.'
            || memcmp(e->titulus.datum + m - f, finis, f) != ZEPHYRUM)
        {
            perge;
        }
        memcpy(titulus, e->titulus.datum, m - f);
        titulus[m - f] = '\0';
        per (k = n; k > ZEPHYRUM && strcmp(tituli[k - I], titulus)
            > ZEPHYRUM; k--)
        {
            strcpy(tituli[k], tituli[k - I]);
        }
        strcpy(tituli[k], titulus);
        n++;
    }
    directorium_iterator_claudere(iter);
    redde n;
}

interior vacuum
_mensas_legere (
    Cursus* cursus)
{
    character tituli[SCIDULARII_MENSAE_ADDITAE][MENSAE_TITULUS];
          i32 n;
          i32 k;

    scidularium_mensas_additas_solvere(&cursus->pictura);
    n = _titulos_quaerere(cursus, PICTURARUM_SEDES MENSARUM_SEDES,
        MENSAE_FINIS, tituli);
    per (k = ZEPHYRUM; k < n; k++)
    {
        (vacuum)_mensam_legere(cursus, tituli[k]);
    }
}

/* charta @k ante alias; numerus ultra chartas: color planus */
interior vacuum
_chartam_eligere (
         Cursus* cursus,
    Scidularium* s,
            i32  k)
{
    s->charta = k % (cursus->chartarum + I);
    memset(&s->pictus.charta, ZEPHYRUM, magnitudo(s->pictus.charta));
    si (s->charta < cursus->chartarum)
    {
        s->pictus.charta         = cursus->chartae[s->charta];
        s->pictus.chartae_ratio  = cursus->chartarum_rationes[
            s->charta];
    }
}

interior vacuum
_chartas_solvere (
    Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < cursus->chartarum; k++)
    {
        _texturam_solvere(cursus, &cursus->chartae[k]);
    }
    cursus->chartarum = ZEPHYRUM;
}

interior vacuum
_chartas_legere (
    Cursus* cursus)
{
    character tituli[SCIDULARII_MENSAE_ADDITAE][MENSAE_TITULUS];
    character via[SCIDULARII_VIA];
        Imago imago;
          i32 n;
          i32 k;

    _chartas_solvere(cursus);
    n = _titulos_quaerere(cursus, PICTURARUM_SEDES CHARTARUM_SEDES,
        CHARTAE_FINIS, tituli);
    per (k = ZEPHYRUM; k < n && cursus->chartarum < CHARTAE_MAXIMAE;
        k++)
    {
        PictrixTextura t;

        piscina_vacare(cursus->officina);
        sprintf(via, CHARTARUM_SEDES "/%s" CHARTAE_FINIS, tituli[k]);
        si (!_picturam_legere(cursus, via, &imago))
        {
            fprintf(stderr, "scidularium: paper %s: not a readable "
                "picture\n", tituli[k]);
            perge;
        }
        t = _texturam_mittere(cursus, imago.latitudo, imago.altitudo,
            imago.pixela);
        si (t.ansa == ZEPHYRUM)
        {
            perge;
        }
        cursus->chartae[cursus->chartarum]             = t;
        cursus->chartarum_rationes[cursus->chartarum]  = (f32)
            imago.latitudo / (f32)imago.altitudo;
        cursus->chartarum++;
    }
}

/* typarium quadratum a Frano datum in cellam ornamentorum, medium */
interior b32
_ornamentum_legere (
                 Cursus* cursus,
            Scidularium* s,
     constans character* quid,
                  Imago* campus,
                    i32  cella)
{
    TypariumOptiones o;
            Typarium t;
           character via[SCIDULARII_VIA];
               Imago imago;
                 i32 x;
                 i32 y;

    sprintf(via, "tegumenta/%s-%s.png", s->index.lingua, quid);
    si (!_picturam_legere(cursus, via, &imago))
    {
        redde FALSUM;
    }
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.altitudo  = ORNAMENTI_LATUS;
    o.grana     = 1.0f;
    si (!typarium_facere(&imago, &o, cursus->officina, &t))
    {
        fprintf(stderr, "scidularium: %s: %s\n", via, t.causa);
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < ORNAMENTI_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < ORNAMENTI_LATUS; x++)
        {
            i8* meta = campus->pixela + (y * campus->latitudo + cella
                * ORNAMENTI_LATUS + x) * IV;
            i32 u = x * t.imago.altitudo / ORNAMENTI_LATUS;
            i32 v = y * t.imago.altitudo / ORNAMENTI_LATUS;

            /* angulus in angulo manet, flos in medio */
            si (cella != ZEPHYRUM)
            {
                u = u + t.imago.latitudo / II - t.imago.altitudo / II;
            }
            si (u < t.imago.latitudo && v < t.imago.altitudo)
            {
                memcpy(meta, t.imago.pixela + (v * t.imago.latitudo + u)
                    * IV, IV);
            }
            alioquin
            {
                memset(meta, ZEPHYRUM, IV);
            }
        }
    }
    redde VERUM;
}

interior vacuum
_ornamenta_legere (
         Cursus* cursus,
    Scidularium* s)
{
    Imago tectura;
    Imago campus;

    piscina_vacare(cursus->officina);
    si (   !scidularium_ornamenta_pingere(cursus->officina, &tectura)
        || !typarium_ex_tectura(&tectura, cursus->officina, &campus))
    {
        redde;
    }
    (vacuum)_ornamentum_legere(cursus, s, "angulus", &campus,
        ZEPHYRUM);
    (vacuum)_ornamentum_legere(cursus, s, "dorsum", &campus, I);
    s->pictus.ornamenta = pictrix_texturam_creare(cursus->pro.pictrix,
        "ornamenta", campus.latitudo, campus.altitudo,
        PICTRIX_TEXTURA_RGBA8, VERUM, (constans i32*)(constans vacuum*)
        campus.pixela);
}

interior vacuum
_typaria_solvere (
         Cursus* cursus,
    Scidularium* s)
{
    i32 k;

    per (k = ZEPHYRUM; k < TYPARIA_MAXIMA; k++)
    {
        _texturam_solvere(cursus, &s->typaria[k]);
    }
    s->pictus.typarium = s->typaria[ZEPHYRUM];
    _texturam_solvere(cursus, &s->pictus.ornamenta);
}

interior vacuum
_variare (
    Cursus* cursus,
       i32  locus)
{
          Scidularium* s = _liber(cursus);
     constans Scidula* scidula;

    si (!s->liber.apertus)
    {
        si (s->typariorum > ZEPHYRUM)
        {
            _typarium_eligere(s, (s->typarium + I) % s->typariorum);
            /* rotae interea motae: hoc quoque secundum eas */
            si (cursus->tempta)
            {
                cursus->rotarum_mora = ROTAE_MORA;
            }
        }
        redde;
    }
    si (locus >= LOCI || !liber_locus_patet(&s->liber, locus))
    {
        redde;
    }
    scidula = scidularium_scidula(&s->index, locus);
    si (   !scidula || scidula->status != SCIDULA_INVENTA
        || scidula->picturarum < II)
    {
        redde;
    }
    s->ante[locus] = (s->ante[locus] + I) % scidula->picturarum;
    _locum_ordinare(s, locus);
    s->pictus.permutatus = locus;
    s->pictus.permutatio = 1.0f;
    si (cursus->propinqua.adest && cursus->locus == locus)
    {
        _texturam_solvere(cursus, &cursus->propinqua.frons);
        cursus->prope_petitur = VERUM;
    }
    _sonare(cursus, SONUS_EXTRAHIT, 0.8f, 0.0f);
}

interior StereometriaQuaternio
_rotatio (
    f32 x,
    f32 y,
    f32 z,
    f32 angulus)
{
    redde stereometria_quaternio_ex_axe(stereometria_vector(x, y, z),
        angulus);
}

interior vacuum
_propinquam_gradi (
    Cursus* cursus,
       f32  secundae)
{
    ScidulariumPropinqua* p = &cursus->propinqua;
             Scidularium* s = _liber(cursus);
      StereometriaMatrix  in_loculo;
      StereometriaMatrix  ante;
      StereometriaVector  locus_a;
      StereometriaVector  locus_b;
      StereometriaVector  scala;
   StereometriaQuaternio  rotatio_a;
   StereometriaQuaternio  rotatio_b;
                     f32  ix;
                     f32  iy;
                     f32  t;
                     f32  ratio;
                     f32  visum;
                     f32  longe;

    si (!p->adest)
    {
        redde;
    }
    _ad_metam(&p->prope, &cursus->prope_celeritas, cursus->redit ? 0.0f
        : 1.0f, cursus->redit ? 9.5f : 7.5f, secundae);
    _ad_metam(&cursus->versio, &cursus->versionis_celeritas,
        cursus->versa ? 1.0f : 0.0f, 9.0f, secundae);
    si (cursus->redit && p->prope < 0.008f)
    {
        _propinquam_solvere(cursus);
        redde;
    }
    si (cursus->baculo)
    {
        /* sine manu lente nutat, ut lux videatur */
        ix = cursus->axis_x * 0.62f
            + 0.07f * (f32)sin((f64)cursus->mundi
            * 0.9);
        iy = cursus->axis_y * 0.50f
            + 0.05f * (f32)cos((f64)cursus->mundi
            * 0.7);
    }
    alioquin
    {
        ix = (cursus->mus_x - 0.5f) * 1.25f;
        iy = (cursus->mus_y - 0.5f) * 0.95f;
    }
    t = _coerce(secundae * 9.0f, 0.0f, 1.0f);
    cursus->inclinatio_x += ((cursus->redit ? 0.0f : ix)
        - cursus->inclinatio_x) * t;
    cursus->inclinatio_y += ((cursus->redit ? 0.0f : iy)
        - cursus->inclinatio_y) * t;

    in_loculo = scidularium_scidulae_mundus(&s->liber, s->pictus.latus,
        cursus->locus);
    stereometria_in_trs(in_loculo, &locus_a, &rotatio_a, &scala);
    ante              = stereometria_identitas();
    ante.e[ZEPHYRUM]  = cursus->oculus.dexter.x;
    ante.e[I]         = cursus->oculus.dexter.y;
    ante.e[II]        = cursus->oculus.dexter.z;
    ante.e[IV]        = cursus->oculus.retro.x;
    ante.e[V]         = cursus->oculus.retro.y;
    ante.e[VI]        = cursus->oculus.retro.z;
    ante.e[VIII]      = -cursus->oculus.sursum.x;
    ante.e[IX]        = -cursus->oculus.sursum.y;
    ante.e[X]         = -cursus->oculus.sursum.z;
    stereometria_in_trs(ante, &locus_b, &rotatio_b, &scala);
    rotatio_b = stereometria_quaternio_multiplicare(rotatio_b,
        _rotatio(0.0f, 0.0f, 1.0f, -cursus->inclinatio_x));
    rotatio_b = stereometria_quaternio_multiplicare(rotatio_b,
        _rotatio(1.0f, 0.0f, 0.0f, -cursus->inclinatio_y));
    rotatio_b = stereometria_quaternio_multiplicare(rotatio_b,
        _rotatio(0.0f, 0.0f, 1.0f, PI * cursus->versio));
    /* distantia qua scidula schirmum paene implet */
    ratio   = cursus->altitudo > ZEPHYRUM ? (f32)cursus->latitudo
        / (f32)cursus->altitudo : 1.0f;
    visum = 2.0f * (f32)tan((f64)SCIDULARII_CAMPUS * 0.5);
    longe = LIBRI_SCIDULAE_ALTITUDO / (PROPE_ALTITUDO * visum);
    t       = LIBRI_SCIDULAE_LATITUDO / (PROPE_LATITUDO * visum
        * ratio);
    longe   = t > longe ? t : longe;
    locus_b = stereometria_subtrahere(cursus->oculus.locus,
        stereometria_scalare(cursus->oculus.retro, longe));
    t = p->prope;
    p->mundus = stereometria_ex_trs(stereometria_miscere(locus_a,
        locus_b, t), stereometria_quaternio_slerp(rotatio_a, rotatio_b,
        _coerce(t, 0.0f, 1.0f)), stereometria_vector(1.0f, 1.0f, 1.0f));
}


/* ==================================================
 * Libri
 * ================================================== */

interior vacuum
_paginam_petere (
    Cursus* cursus,
       s32  passus)
{
    Scidularium* s = _liber(cursus);

    si (cursus->propinqua.adest || cursus->mutatur)
    {
        redde;
    }
    si (!s->liber.apertus)
    {
        si (passus > ZEPHYRUM)
        {
            liber_petere(&s->liber, s->apertura);
        }
        redde;
    }
    si (passus < ZEPHYRUM && s->liber.apertura == ZEPHYRUM)
    {
        s->apertura = ZEPHYRUM;
        liber_claudere(&s->liber);
        redde;
    }
    liber_petere(&s->liber, (i32)((s32)s->liber.apertura + passus));
    s->electus = liber_locum_accommodare(&s->liber, s->electus);
}

interior vacuum
_librum_mutare (
    Cursus* cursus)
{
    Scidularium* s = _liber(cursus);

    si (   cursus->mutatur || cursus->propinqua.adest
        || liber_trahitur(&s->liber))
    {
        redde;
    }
    si (s->liber.apertus)
    {
        s->apertura = s->liber.apertura;
    }
    s->patebat       = s->liber.apertus;
    liber_claudere(&s->liber);
    cursus->mutatur  = VERUM;
}

interior vacuum
_libros_gradi (
    Cursus* cursus,
       f32  secundae)
{
    Scidularium* s = _liber(cursus);
            i32  k;

    per (k = ZEPHYRUM; k < LIBRI; k++)
    {
        liber_gradi(&cursus->libri[k]->liber, secundae);
    }
    per (k = ZEPHYRUM; k < s->liber.eventuum; k++)
    {
        constans LiberEventus* e = &s->liber.eventus[k];

        _sonare(cursus, e->genus == LIBRI_EVENTUS_VERTITUR
            ? SONUS_SURGIT : e->genus == LIBRI_EVENTUS_CADIT
            ? SONUS_CADIT : SONUS_TEGUMENTUM, 0.35f + 0.65f * e->vis,
            e->positio * 0.6f);
    }
    per (k = ZEPHYRUM; k < LIBRI; k++)
    {
        cursus->libri[k]->liber.eventuum = ZEPHYRUM;
    }
    si (cursus->mutatur && liber_quiescit(&s->liber))
    {
        cursus->lapsus += secundae * 1.7f;
        si (cursus->lapsus >= 1.0f)
        {
            s->pictus.latus  = LATUS_ABSENTIS;
            cursus->activus  = (cursus->activus + I) % LIBRI;
            cursus->lapsus   = 0.0f;
            cursus->mutatur  = FALSUM;
            si (cursus->tempta)
            {
                cursus->rotarum_mora = ROTAE_MORA;
            }
            s                = _liber(cursus);
            s->pictus.latus  = 0.0f;
            si (s->patebat)
            {
                liber_petere(&s->liber, s->apertura);
            }
        }
        alioquin
        {
            f32 u = _lenis(cursus->lapsus);

            s->pictus.latus = -LATUS_ABSENTIS * u;
            cursus->libri[(cursus->activus + I) % LIBRI]->pictus.latus
                = LATUS_ABSENTIS * (1.0f - u);
        }
    }
    si (s->pictus.permutatio > 0.0f)
    {
        s->pictus.permutatio = _coerce(s->pictus.permutatio - secundae
            * 3.4f, 0.0f, 1.0f);
    }
}


/* ==================================================
 * Mus
 * ================================================== */

/* punctum mensae (altitudine folii) sub indicatore; FALSUM si radius
 * mensam non tangit */
interior b32
_sub_indicatore (
    constans Cursus* cursus,
                f32  mx,
                f32  my,
                f32* x,
                f32* z)
{
    f32 ratio   = cursus->altitudo > ZEPHYRUM ? (f32)cursus->latitudo
        / (f32)cursus->altitudo : 1.0f;
                   f32 tangens = (f32)tan((f64)SCIDULARII_CAMPUS * 0.5);
    StereometriaVector d = stereometria_subtrahere(stereometria_addere(
        stereometria_scalare(cursus->oculus.dexter, (mx * 2.0f - 1.0f)
        * tangens * ratio), stereometria_scalare(cursus->oculus.sursum,
        (1.0f - my * 2.0f) * tangens)), cursus->oculus.retro);
    f32 t;

    si (!(d.y < -0.01f))
    {
        redde FALSUM;
    }
    t   = (1.0f - cursus->oculus.locus.y) / d.y;
    *x  = cursus->oculus.locus.x + d.x * t;
    *z  = cursus->oculus.locus.z + d.z * t;
    redde VERUM;
}

/* s in folio patente sub x; @dextrum: pagina dextra */
interior f32
_folii_s (
    constans Scidularium* s,
                     f32  x,
                     b32  dextrum)
{
    i32 a = s->liber.apertura;
    i32 k = dextrum ? (a < s->liber.foliorum ? a : a - I)
        : (a > ZEPHYRUM ? a - I : ZEPHYRUM);
    LiberPunctum p = liber_punctum(&s->liber, k, 9.0f, 0.0f);

    redde dextrum ? 9.0f + x - p.x : 9.0f - x + p.x;
}

/* loculus sub indicatore; LOCI: nullus */
interior i32
_locus_sub_indicatore (
    constans Cursus* cursus)
{
    constans Scidularium* s = _liber(cursus);
                     f32  x;
                     f32  z;
                     f32  u;
                     b32  dextrum;
                     i32  k;

    si (   !s->liber.apertus || !_sub_indicatore(cursus, cursus->mus_x,
            cursus->mus_y, &x, &z))
    {
        redde LOCI;
    }
    dextrum = x > 0.0f;
    si (dextrum ? s->liber.apertura >= s->liber.foliorum
        : s->liber.apertura == ZEPHYRUM)
    {
        redde LOCI;
    }
    u = _folii_s(s, x, dextrum);
    per (k = ZEPHYRUM; k < SCIDULARII_LOCULI; k++)
    {
        f32 s0;
        f32 s1;
        f32 z0;
        f32 z1;

        liber_loculus(!dextrum, k, &s0, &s1, &z0, &z1);
        si (u >= s0 && u <= s1 && z >= z0 && z <= z1)
        {
            redde (dextrum ? s->liber.apertura * II
                : s->liber.apertura * II - I) * SCIDULARII_LOCULI + k;
        }
    }
    redde LOCI;
}

/* estne indicator super scidulam quae ante oculum est? */
interior b32
_super_propinquam (
    constans Cursus* cursus)
{
    f32 ratio = (f32)cursus->latitudo / (f32)cursus->altitudo;
    f32 dimidia = PROPE_ALTITUDO * 0.5f * (LIBRI_SCIDULAE_LATITUDO
        / LIBRI_SCIDULAE_ALTITUDO) / ratio;
    f32 dx = cursus->mus_x - 0.5f;
    f32 dy = cursus->mus_y - 0.5f;

    dimidia = dimidia > PROPE_LATITUDO * 0.5f ? PROPE_LATITUDO * 0.5f
        : dimidia;
    redde dx > -dimidia && dx < dimidia && dy > -PROPE_ALTITUDO * 0.5f
        && dy < PROPE_ALTITUDO * 0.5f;
}

interior vacuum
_murem_movere (
    Cursus* cursus)
{
    Scidularium* s      = _liber(cursus);
            f32  ratio  = (f32)cursus->latitudo / (f32)cursus->altitudo;
            f32  x;
            f32  z;
            f32  ax;
            f32  ay;
            f32  radius;

    si (cursus->tractus == TRACTUS_PRESSUS)
    {
        f32 dx = (cursus->mus_x - cursus->pressus_x) * ratio;
        f32 dy = cursus->mus_y - cursus->pressus_y;

        si (   dx * dx + dy * dy > LIMEN_TRACTUS * LIMEN_TRACTUS
            && !cursus->propinqua.adest && !cursus->mutatur
            && _sub_indicatore(cursus, cursus->pressus_x,
                cursus->pressus_y, &x, &z)
            && liber_prehendere(&s->liber, x > 0.0f, z > 0.0f))
        {
            cursus->tractus    = TRACTUS_FOLII;
            cursus->tractus_s  = _coerce(x > 0.0f ? x : -x, 5.0f,
                19.0f);
        }
    }
    si (   cursus->tractus == TRACTUS_FOLII && _sub_indicatore(cursus,
            cursus->mus_x, cursus->mus_y, &x, &z))
    {
        /* quasi desuper: folium stans medium tenet */
        liber_anulus(&s->liber, &ax, &ay, &radius);
        liber_trahere(&s->liber, (f32)acos((f64)_coerce((x - ax)
            / cursus->tractus_s, -1.0f, 1.0f)) / PI);
    }
}

interior vacuum
_murem_premere (
    Cursus* cursus)
{
    cursus->tractus    = TRACTUS_PRESSUS;
    cursus->pressus_x  = cursus->mus_x;
    cursus->pressus_y  = cursus->mus_y;
}

interior vacuum
_murem_solvere (
    Cursus* cursus)
{
    Scidularium* s        = _liber(cursus);
   TractusGenus  tractus  = cursus->tractus;
            i32  locus;
            f32  x;
            f32  z;

    cursus->tractus = TRACTUS_NULLUS;
    si (tractus == TRACTUS_FOLII)
    {
        liber_demittere(&s->liber);
        s->electus = liber_locum_accommodare(&s->liber, s->electus);
        redde;
    }
    si (tractus == TRACTUS_NULLUS || cursus->mutatur)
    {
        redde;
    }
    si (cursus->propinqua.adest)
    {
        si (_super_propinquam(cursus) && !cursus->redit)
        {
            cursus->versa = !cursus->versa;
            _sonare(cursus, SONUS_VERTIT, 1.0f, 0.0f);
        }
        alioquin
        {
            _reponere(cursus);
        }
        redde;
    }
    si (!s->liber.apertus)
    {
        _paginam_petere(cursus, I);
        redde;
    }
    locus = _locus_sub_indicatore(cursus);
    si (locus < LOCI)
    {
        s->electus = locus;
        _extrahere(cursus, locus);
    }
    alioquin si (_sub_indicatore(cursus, cursus->mus_x, cursus->mus_y,
                 &x, &z) && (x > 17.0f || x < -17.0f))
    {
        /* ora folii aut mensa iuxta librum */
        _paginam_petere(cursus, x > 0.0f ? I : -1);
    }
}

interior vacuum
_murem_accipere (
              Cursus* cursus,
    constans Eventus* e)
{
    i32 latitudo;
    i32 altitudo;

    si (e->genus == EVENTUS_MUS_ROTULA)
    {
        cursus->rotula += e->datum.rotula.genus
            == EVENTUS_ROTULA_GRADATA ? (e->datum.rotula.dy > ZEPHYRUM
            ? -1.0f : e->datum.rotula.dy < ZEPHYRUM ? 1.0f : 0.0f)
            : -(f32)e->datum.rotula.dy / 90.0f;
        cursus->baculo = FALSUM;
        redde;
    }
    si (   e->genus != EVENTUS_MUS_MOTUS
        && e->genus != EVENTUS_MUS_DEPRESSUS
        && e->genus != EVENTUS_MUS_LIBERATUS)
    {
        redde;
    }
    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde;
    }
    cursus->mus_x      = (f32)e->datum.mus.x / (f32)latitudo;
    cursus->mus_y      = (f32)e->datum.mus.y / (f32)altitudo;
    cursus->mus_adest  = VERUM;
    cursus->baculo     = FALSUM;
    _murem_movere(cursus);
    si (e->datum.mus.botton != MUS_SINISTER)
    {
        redde;
    }
    si (e->genus == EVENTUS_MUS_DEPRESSUS)
    {
        _murem_premere(cursus);
    }
    alioquin si (e->genus == EVENTUS_MUS_LIBERATUS)
    {
        _murem_solvere(cursus);
    }
}


/* ==================================================
 * Claves et moderamen
 * ================================================== */

interior vacuum
_age (
    Cursus* cursus)
{
    Scidularium* s = _liber(cursus);

    si (cursus->propinqua.adest)
    {
        si (!cursus->redit)
        {
            cursus->versa = !cursus->versa;
            _sonare(cursus, SONUS_VERTIT, 1.0f, 0.0f);
        }
    }
    alioquin si (!s->liber.apertus)
    {
        _paginam_petere(cursus, I);
    }
    alioquin
    {
        _extrahere(cursus, s->electus);
    }
}

interior vacuum
_retro (
    Cursus* cursus)
{
    Scidularium* s = _liber(cursus);

    si (cursus->propinqua.adest)
    {
        _reponere(cursus);
    }
    alioquin si (s->liber.apertus && !cursus->mutatur)
    {
        s->apertura = s->liber.apertura;
        liber_claudere(&s->liber);
    }
}

interior vacuum
_actionem_iteratam_agere (
    Cursus* cursus,
       i32  actio)
{
    Scidularium* s = _liber(cursus);

    si (actio == ACTIO_PRIOR || actio == ACTIO_PROXIMA)
    {
        _paginam_petere(cursus, actio == ACTIO_PROXIMA ? I : -1);
        redde;
    }
    si (cursus->propinqua.adest || cursus->mutatur)
    {
        redde;
    }
    si (!s->liber.apertus)
    {
        si (actio == ACTIO_DEXTRORSUM)
        {
            _paginam_petere(cursus, I);
        }
        redde;
    }
    s->electus = liber_locum_movere(&s->liber, s->electus, actio
        == ACTIO_DEXTRORSUM ? I : actio == ACTIO_SINISTRORSUM ? -1
        : ZEPHYRUM, actio == ACTIO_DEORSUM ? I : actio == ACTIO_SURSUM
        ? -1 : ZEPHYRUM);
}

/* actio tenta iteratur: folia celeriter percurruntur */
interior vacuum
_iterata_curare (
    Cursus* cursus,
       f32  secundae)
{
    constans Ligamina* l      = &cursus->ligamina;
                  i32  tenta  = ACTIONES;
                  i32  k;

    per (k = ACTIO_PRIOR; k <= ACTIO_DEXTRORSUM; k++)
    {
        si (k != ACTIO_LIBER && ligamina_tenta(l, k))
        {
            tenta = k;
        }
    }
    si (tenta == ACTIONES)
    {
        f32 x = cursus->axis_x < 0.0f ? -cursus->axis_x
            : cursus->axis_x;
        f32 y = cursus->axis_y < 0.0f ? -cursus->axis_y
            : cursus->axis_y;

        si (x > 0.6f || y > 0.6f)
        {
            tenta = x >= y ? (cursus->axis_x > 0.0f ? ACTIO_DEXTRORSUM
                : ACTIO_SINISTRORSUM) : (cursus->axis_y > 0.0f
                ? ACTIO_DEORSUM : ACTIO_SURSUM);
        }
    }
    si (tenta != cursus->iterata)
    {
        cursus->iterata   = tenta;
        cursus->iteratio  = ITERATIO_PRIMA;
        si (tenta != ACTIONES)
        {
            _actionem_iteratam_agere(cursus, tenta);
        }
        redde;
    }
    si (tenta == ACTIONES)
    {
        redde;
    }
    cursus->iteratio -= secundae;
    si (cursus->iteratio <= 0.0f)
    {
        cursus->iteratio = ITERATIO;
        _actionem_iteratam_agere(cursus, tenta);
    }
}

interior vacuum
_actiones_curare (
    Cursus* cursus)
{
             Ligamina* l = &cursus->ligamina;
    ModeramenIntentum  sinister;
    ModeramenIntentum  dexter;
                  i32  k;

    sinister  = ligamina_baculus(l);
    dexter    = moderamen_lusor_intentum_dexter(&l->lusor);
    cursus->axis_x  = ligamina_axis(l, ACTIO_SINISTRORSUM,
        ACTIO_DEXTRORSUM, _coerce(sinister.dextrorsum
        + dexter.dextrorsum, -1.0f, 1.0f));
    cursus->axis_y  = ligamina_axis(l, ACTIO_SURSUM, ACTIO_DEORSUM,
        _coerce(-sinister.sursum - dexter.sursum, -1.0f, 1.0f));
    si (cursus->axis_x * cursus->axis_x + cursus->axis_y
        * cursus->axis_y > 0.05f)
    {
        cursus->baculo = VERUM;
    }
    per (k = ZEPHYRUM; k < ACTIONES; k++)
    {
        si (!ligamina_ictum(l, k))
        {
            perge;
        }
        commutatio (k)
        {
            casus ACTIO_AGE:
            {
                cursus->baculo = VERUM;
                _age(cursus);
                frange;
            }
            casus ACTIO_RETRO:
            {
                _retro(cursus);
                frange;
            }
            casus ACTIO_VERTE:
            {
                si (cursus->propinqua.adest)
                {
                    _age(cursus);
                }
                alioquin si (!_liber(cursus)->liber.apertus)
                {
                    _liber(cursus)->pictus.lineare = !_liber(cursus)
                        ->pictus.lineare;
                }
                frange;
            }
            casus ACTIO_VARIA:
            {
                _variare(cursus, cursus->propinqua.adest ? cursus->locus
                    : _liber(cursus)->electus);
                frange;
            }
            casus ACTIO_LIBER:
            {
                _librum_mutare(cursus);
                frange;
            }
            casus ACTIO_MENSA:
            {
                cursus->pictura.mensa = (cursus->pictura.mensa + I)
                    % cursus->pictura.mensarum;
                frange;
            }
            casus ACTIO_CHARTA:
            {
                _chartam_eligere(cursus, _liber(cursus),
                    _liber(cursus)->charta + I);
                frange;
            }
            casus ACTIO_ROTAS_REDDE:
            {
                memcpy(cursus->rotae, ROTARUM_INITIA,
                    magnitudo(cursus->rotae));
                _rotam_movere(cursus, ROTA_PRESSURA, 0.0f);
                _rotam_movere(cursus, ROTA_LINEA, 0.0f);
                frange;
            }
            casus ACTIO_RELEGE:
            {
                k = cursus->pictura.mensa;
                _mensas_legere(cursus);
                cursus->pictura.mensa = k % cursus->pictura.mensarum;
                _picturas_relegere(cursus);
                _chartas_legere(cursus);
                per (k = ZEPHYRUM; k < LIBRI; k++)
                {
                    _chartam_eligere(cursus, cursus->libri[k],
                        cursus->libri[k]->charta);
                    _typaria_solvere(cursus, cursus->libri[k]);
                    _typaria_legere(cursus, cursus->libri[k],
                        TYPARIA_MAXIMA);
                    _ornamenta_legere(cursus, cursus->libri[k]);
                }
                redde;
            }
            casus ACTIO_EXI:
            {
                cursus->exeundum = VERUM;
                frange;
            }
            ordinarius:
            {
                si (k >= ACTIO_ROTA && k <= ACTIO_ROTA_ULTIMA)
                {
                    _rotam_movere(cursus, (k - ACTIO_ROTA) / II,
                        (k - ACTIO_ROTA) % II == ZEPHYRUM ? -1.0f
                        : 1.0f);
                }
                frange;     /* cetera per _iterata_curare */
            }
        }
    }
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
             Eventus e;
    ModeramenNotitia notitia;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        (vacuum)ligamina_eventum_accipere(&cursus->ligamina, &e);
        si (cursus->quadra > ZEPHYRUM)
        {
            _murem_accipere(cursus, &e);
        }
    }
    si (   cursus->claves && cursus->quadra >= XXX
        && strlen(cursus->claves) * XV > cursus->quadra - XXX)
    {
        i32 k = cursus->quadra - XXX;

        memset(&e, ZEPHYRUM, magnitudo(e));
        /* spatium et tabula claves sunt, ceterae runae ('_' tabula) */
        e.datum.clavis.runa = (s32)cursus->claves[k / XV];
        si (cursus->claves[k / XV] == '_')
        {
            e.datum.clavis.clavis = CLAVIS_TABULA;
        }
        alioquin si (cursus->claves[k / XV] == ' ')
        {
            e.datum.clavis.clavis = CLAVIS_SPATIUM;
        }
        e.genus = k % XV < V ? EVENTUS_CLAVIS_DEPRESSUS
            : EVENTUS_CLAVIS_LIBERATUS;
        si (k % V == ZEPHYRUM && k % XV < X)
        {
            (vacuum)ligamina_eventum_accipere(&cursus->ligamina, &e);
        }
    }
    proscaenium_moderamen_colligere(&cursus->pro);
    dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
    {
        ligamina_notitiam_accipere(&cursus->ligamina, &notitia);
    }
    _actiones_curare(cursus);
    redde !cursus->exeundum
        && !fenestra_debet_claudere(cursus->pro.fenestra);
}


/* ==================================================
 * Manus ficta (-ipse): ad picturas motas et probationes
 * ================================================== */

nomen enumeratio {
    FICTA_PROXIMA = ZEPHYRUM,
    FICTA_PRIOR,
    FICTA_TRAHE,            /* folium lente, per II secundas */
    FICTA_CAPE,             /* codex: loculus in apertura (0..VII) */
    FICTA_VERTE,
    FICTA_VARIA,
    FICTA_REPONE,
    FICTA_ELIGE,
    FICTA_LIBER,
    FICTA_ITERUM
} FictaGenus;

nomen structura {
           f32 tempus;
    FictaGenus genus;
           i32 codex;
} Ficta;

hic_manens constans Ficta FICTAE[] = {
    { 0.8f, FICTA_PROXIMA, ZEPHYRUM },
    { 2.8f, FICTA_CAPE, IV },
    { 6.2f, FICTA_VERTE, ZEPHYRUM },
    { 8.6f, FICTA_REPONE, ZEPHYRUM },
    { 9.8f, FICTA_TRAHE, ZEPHYRUM },
    { 13.0f, FICTA_CAPE, ZEPHYRUM },
    { 16.4f, FICTA_REPONE, ZEPHYRUM },
    { 17.4f, FICTA_PROXIMA, ZEPHYRUM },
    { 17.7f, FICTA_PROXIMA, ZEPHYRUM },
    { 19.6f, FICTA_PRIOR, ZEPHYRUM },
    { 19.8f, FICTA_PRIOR, ZEPHYRUM },
    { 20.0f, FICTA_PRIOR, ZEPHYRUM },
    { 21.8f, FICTA_ELIGE, VI },
    { 22.4f, FICTA_VARIA, ZEPHYRUM },
    { 23.6f, FICTA_VARIA, ZEPHYRUM },
    { 25.0f, FICTA_LIBER, ZEPHYRUM },
    { 28.8f, FICTA_PROXIMA, ZEPHYRUM },
    { 29.6f, FICTA_PROXIMA, ZEPHYRUM },
    { 31.0f, FICTA_CAPE, III },
    { 32.6f, FICTA_VERTE, ZEPHYRUM },
    { 35.0f, FICTA_REPONE, ZEPHYRUM },
    { 36.2f, FICTA_LIBER, ZEPHYRUM },
    { 40.0f, FICTA_ITERUM, ZEPHYRUM }
};

/* mus scidulam in loco @locus premit. Via eadem ac manus vera: si
 * index ex puncto alium locum legit, cursus frangitur */
interior vacuum
_fictam_premere (
    Cursus* cursus,
       i32  locus)
{
           Scidularium* s = _liber(cursus);
    StereometriaMatrix  m = scidularium_scidulae_mundus(&s->liber,
        s->pictus.latus, locus);
                   f32 x = 0.0f;
                   f32 y = 0.0f;

    si (scidularium_proicere(&cursus->oculus, stereometria_vector(
        m.e[XII], m.e[XIII], m.e[XIV]), cursus->latitudo,
        cursus->altitudo, &x, &y))
    {
        cursus->mus_x = x / (f32)cursus->latitudo;
        cursus->mus_y = y / (f32)cursus->altitudo;
    }
    si (_locus_sub_indicatore(cursus) != locus)
    {
        fprintf(stderr, "scidularium: locus %u premitur, %u legitur\n",
            locus, _locus_sub_indicatore(cursus));
        cursus->fractum = VERUM;
    }
    _murem_premere(cursus);
    _murem_solvere(cursus);
}

interior vacuum
_fictam_agere (
            Cursus* cursus,
    constans Ficta* f)
{
    Scidularium* s = _liber(cursus);
            i32  a = s->liber.apertura;
            i32  locus = (f->codex < IV ? a * II - I : a * II) * IV
                + f->codex % IV;

    commutatio (f->genus)
    {
        casus FICTA_PROXIMA:
        casus FICTA_PRIOR:
        {
            _paginam_petere(cursus, f->genus == FICTA_PROXIMA ? I : -1);
            frange;
        }
        casus FICTA_TRAHE:
        {
            /* ut mus: in ora folii premitur, deinde trahitur */
            cursus->mus_x = 0.84f;
            cursus->mus_y = 0.70f;
            _murem_premere(cursus);
            frange;
        }
        casus FICTA_ELIGE:
        casus FICTA_CAPE:
        {
            si (   !s->liber.apertus || !liber_locus_patet(&s->liber,
                locus))
            {
                fprintf(stderr, "scidularium: loculus %u clausus\n",
                    f->codex);
                cursus->fractum = VERUM;
                frange;
            }
            si (f->genus == FICTA_CAPE)
            {
                _fictam_premere(cursus, locus);
            }
            s->electus = locus;
            frange;
        }
        casus FICTA_VERTE:
        {
            _age(cursus);
            frange;
        }
        casus FICTA_VARIA:
        {
            _variare(cursus, s->electus);
            frange;
        }
        casus FICTA_REPONE:
        {
            _reponere(cursus);
            frange;
        }
        casus FICTA_LIBER:
        {
            _librum_mutare(cursus);
            frange;
        }
        ordinarius:
        {
            cursus->scaena     = ZEPHYRUM;
            cursus->scaenarii  = -1.0f;
            per (a = ZEPHYRUM; a < LIBRI; a++)
            {
                cursus->libri[a]->apertura = ZEPHYRUM;
            }
            liber_claudere(&s->liber);
            frange;
        }
    }
}

interior vacuum
_manum_fictam_gradi (
    Cursus* cursus,
       f32  secundae)
{
    f32 t;

    cursus->scaenarii  += secundae;
    cursus->baculo     = VERUM;
    si (   cursus->scaena < (i32)(magnitudo(FICTAE)
        / magnitudo(FICTAE[ZEPHYRUM])) && cursus->scaenarii
        >= FICTAE[cursus->scaena].tempus)
    {
        cursus->scaena++;
        _fictam_agere(cursus, &FICTAE[cursus->scaena - I]);
    }
    si (cursus->tractus != TRACTUS_NULLUS)
    {
        t = (cursus->scaenarii - FICTAE[cursus->scaena - I].tempus)
            / 2.0f;
        /* it, haesitat, pergit */
        cursus->mus_x = 0.84f - 0.36f * _lenis(t * 1.8f) - 0.30f
            * _lenis(t * 2.4f - 1.4f);
        _murem_movere(cursus);
        si (t >= 1.0f)
        {
            _murem_solvere(cursus);
        }
    }
    cursus->axis_x = 0.75f * (f32)sin((f64)cursus->mundi * 1.5);
    cursus->axis_y = 0.45f * (f32)cos((f64)cursus->mundi * 1.1);
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_gradi (
    Cursus* cursus,
       f32  secundae)
{
    Scidularium* s       = _liber(cursus);
            i32  gradus  = (i32)(secundae / 0.01f) + I;
            b32  meta;
            i32  k;

    dum (cursus->rotula >= 1.0f || cursus->rotula <= -1.0f)
    {
        _paginam_petere(cursus, cursus->rotula > 0.0f ? I : -1);
        cursus->rotula += cursus->rotula > 0.0f ? -1.0f : 1.0f;
    }
    _propinquam_componere(cursus);
    _libros_gradi(cursus, secundae);
    _rotas_curare(cursus, secundae);
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        _propinquam_gradi(cursus, secundae / (f32)gradus);
    }
    s = _liber(cursus);
    si (!cursus->baculo && cursus->mus_adest)
    {
        i32 sub = _locus_sub_indicatore(cursus);

        si (sub < LOCI && !cursus->propinqua.adest)
        {
            s->electus = sub;
        }
        meta = sub < LOCI;
    }
    alioquin
    {
        meta = cursus->baculo;
    }
    meta = meta && liber_locus_patet(&s->liber, s->electus)
        && s->liber.apertus && s->liber.tegumentum >= 1.0f
        && !cursus->propinqua.adest && !cursus->mutatur
        && liber_quiescit(&s->liber);
    s->pictus.electus     = s->electus;
    s->pictus.electi_vis  = _coerce(s->pictus.electi_vis + (meta ? 6.0f
        : -9.0f) * secundae, 0.0f, 0.85f);
}


/* ==================================================
 * Pictura
 * ================================================== */

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* cursus = (Cursus*)ctx;

    redde captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
}

interior vacuum
_monita_pingere (
    Cursus* cursus,
       f32  secundae)
{
    constans Scidularium* s = _liber(cursus);
                     i32  petitum;
                     f32  c[IV];

    petitum = (cursus->propinqua.adest ? MONITUM_SCIDULA
        : s->liber.apertus ? MONITUM_PAGINAE : MONITUM_CLAUSUM)
        + (cursus->baculo ? I : ZEPHYRUM);
    si (petitum != cursus->monitum || cursus->mutatur)
    {
        cursus->moniti_vis -= secundae * 5.0f;
        si (cursus->moniti_vis <= 0.0f)
        {
            cursus->moniti_vis  = 0.0f;
            cursus->monitum     = petitum;
        }
    }
    alioquin
    {
        cursus->moniti_vis = _coerce(cursus->moniti_vis + secundae
            * 3.0f, 0.0f, 1.0f);
    }
    si (   cursus->moniti_vis > 0.0f && titulum_schirmi_parare(
        &cursus->tituli, &cursus->monita[cursus->monitum],
        TEXTUS_MONITORUM[cursus->monitum], cursus->altitudo / XLV))
    {
        c[ZEPHYRUM]  = 0.95f;
        c[I]         = 0.91f;
        c[II]        = 0.82f;
        c[III]       = 0.8f * cursus->moniti_vis;
        titulum_schirmi_pingere(&cursus->tituli,
            &cursus->monita[cursus->monitum], (f32)cursus->latitudo
            * 0.5f, (f32)cursus->altitudo * 0.968f, 1.0f, c);
    }
}

/* rotae super monitum, dum liber clausus est */
interior vacuum
_rotas_pingere (
    Cursus* cursus)
{
    character textus[CCLVI];
          f32 c[IV];

    si (   !cursus->tempta || cursus->mutatur
        || _liber(cursus)->liber.apertus)
    {
        redde;
    }
    sprintf(textus, "1 2  ink %+.2f      3 4  specks %.1f      "
        "5 6  outline %.1f      7 8  depth %.2f      0  reset      "
        "R  read again", (f64)cursus->rotae[ROTA_ATRAMENTUM],
        (f64)cursus->rotae[ROTA_GRANA],
        (f64)cursus->rotae[ROTA_LINEA],
        (f64)cursus->rotae[ROTA_PRESSURA]);
    /* titulus textum per locum suum agnoscit: mutatus solvendus est */
    si (strcmp(textus, cursus->textus_rotarum) != ZEPHYRUM)
    {
        titulum_schirmi_solvere(&cursus->tituli,
            &cursus->titulus_rotarum);
        strcpy(cursus->textus_rotarum, textus);
    }
    si (titulum_schirmi_parare(&cursus->tituli,
        &cursus->titulus_rotarum, cursus->textus_rotarum,
        cursus->altitudo / XLV))
    {
        c[ZEPHYRUM]  = 0.98f;
        c[I]         = 0.86f;
        c[II]        = 0.58f;
        c[III]       = 0.95f;
        titulum_schirmi_pingere(&cursus->tituli,
            &cursus->titulus_rotarum, (f32)cursus->latitudo * 0.5f,
            (f32)cursus->altitudo * 0.925f, 1.0f, c);
    }
}

interior vacuum
_scaenam_pingere (
    Cursus* cursus,
       f32  secundae)
{
    ScidulariumLiberPictus* visi = (ScidulariumLiberPictus*)
        piscina_allocare(cursus->quadri, LIBRI * magnitudo(
        ScidulariumLiberPictus));
           ScidulariumPropinqua  p = cursus->propinqua;
                    Scidularium* s = _liber(cursus);
                            i32  n = ZEPHYRUM;

    visi[n++] = s->pictus;
    si (cursus->lapsus > 0.0f)
    {
        visi[n++] = cursus->libri[(cursus->activus + I) % LIBRI]
            ->pictus;
    }
    /* dum textura magna legitur, parva ostenditur */
    si (p.adest && p.frons.ansa == ZEPHYRUM)
    {
        p.frons = s->pictus.frontes[cursus->locus];
    }
    si (!scidularium_pingere(&cursus->pictura, visi, n, &p,
        &cursus->oculus, cursus->latitudo, cursus->altitudo))
    {
        cursus->fractum = VERUM;
    }
    si (imagines_schirmi_incipere(&cursus->imagines, cursus->latitudo,
        cursus->altitudo))
    {
        _monita_pingere(cursus, secundae);
        _rotas_pingere(cursus);
    }
}

interior vacuum
_pingere (
    Cursus* cursus,
       f32  secundae)
{
    Mensurae* m = &cursus->mensurae;
         s64  nunc;
         f64  ms;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(XX, XVI,
        XIV)))
    {
        redde;
    }
    pictrix_horologium_incipere(cursus->pro.pictrix, HOROLOGIUM);
    _scaenam_pingere(cursus, secundae);
    pictrix_horologium_finire(cursus->pro.pictrix, HOROLOGIUM);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    nunc  = fenestra_tempus_ms();
    ms    = (f64)(nunc - m->quadri_initium);
    si (cursus->quadra > LX)
    {
        m->processor         += ms;
        m->processor_maximus  = ms > m->processor_maximus ? ms
            : m->processor_maximus;
        si (m->prius > ZEPHYRUM)
        {
            s64 inter = nunc - m->prius;

            m->intervallum_maximum = inter > m->intervallum_maximum
                ? inter : m->intervallum_maximum;
            m->tarda += inter > PRAESENTATIO_MORA ? I : ZEPHYRUM;
        }
        m->numerus++;
        ms          = pictrix_horologium_ms(cursus->pro.pictrix,
            HOROLOGIUM);
        m->machina  += ms > 0.0 ? ms : 0.0;
        m->prius    = nunc;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
}


/* ==================================================
 * Principale
 * ================================================== */

interior b32
_libros_legere (
               Cursus* cursus,
    constans Optiones* o)
{
    hic_manens constans character* constans INDICES[LIBRI] = {
        "scidulae/latina.stml", "scidulae/iaponica.stml"
    };
    constans character* latina = o->fontes[ZEPHYRUM]
        ? o->fontes[ZEPHYRUM] : VIA_LATINAE;
    character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];
          i32 k;

    per (k = ZEPHYRUM; k < LIBRI; k++)
    {
        Scidularium* s = (Scidularium*)piscina_allocare(cursus->piscina,
            magnitudo(Scidularium));
        constans character* fons = o->fontes[k];

        memset(s, ZEPHYRUM, magnitudo(*s));
        cursus->libri[k] = s;
        si (!scidularium_indicem_legere(&s->index, INDICES[k],
            cursus->piscina))
        {
            fprintf(stderr, "scidularium: %s: %s\n", INDICES[k],
                s->index.causa);
            redde FALSUM;
        }
        si (!fons)
        {
            /* fons plenus extra arborem est; sine eo sectus, cui
             * litterae quaedam desunt */
            fons = s->index.fons_plenus[ZEPHYRUM] != ZEPHYRUM
                && bibliotheca_rerum_invenire(&cursus->bibliotheca,
                    BIBLIOTHECA_RERUM_COMMUNIA, s->index.fons_plenus,
                    s->index.fons, via, (i32)magnitudo(via)) ? via
                : s->index.fons;
        }
        si (!scidularii_typos_aperire(&s->typi, fons, latina,
            cursus->piscina))
        {
            fprintf(stderr, "scidularium: cannot read the font %s (run"
                " from the repository root)\n", fons);
            redde FALSUM;
        }
        _picturas_quaerere(cursus, s);
        (vacuum)liber_initiare(&s->liber, s->index.foliorum);
        s->pictus.liber       = &s->liber;
        s->pictus.latus       = k == ZEPHYRUM ? 0.0f : LATUS_ABSENTIS;
        s->pictus.absens      = SCIDULARII_LOCUS_NULLUS;
        s->pictus.permutatus  = SCIDULARII_LOCUS_NULLUS;
        memcpy(s->pictus.corium, s->index.corium,
            magnitudo(s->index.corium));
    }
    redde VERUM;
}

interior b32
_fenestram_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;
                     i32 k;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "Scidularium";
    configuratio.latitudo  = o->latitudo;
    configuratio.altitudo  = o->altitudo;
    configuratio.vexilla   = o->occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = LXIV;
    optiones.locatae                   = LXIV;
    si (o->occulta)
    {
        optiones.pictrix.latitudo = o->latitudo;
        optiones.pictrix.altitudo = o->altitudo;
    }
    si (   !ligamina_initiare(&cursus->ligamina, LIGAMINA, LIGAMINUM,
            ACTIONES)
        || !proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
            &configuratio)
        || !proscaenium_pictricem_aperire(&cursus->pro, cursus->piscina,
            &optiones)
        || !imagines_schirmi_initiare(&cursus->imagines,
            cursus->pro.pictrix)
        || !scidularium_picturam_creare(&cursus->pictura,
            cursus->pro.pictrix, cursus->piscina)
        || !scidularium_materias_creare(&cursus->pictura,
            cursus->officina))
    {
        redde FALSUM;
    }
    _mensas_legere(cursus);
    cursus->pictura.mensa = o->mensa == MENSA_NULLA
        ? cursus->mensa_prima : o->mensa % cursus->pictura.mensarum;
    _chartas_legere(cursus);
    tituli_schirmi_ligare(&cursus->tituli, &cursus->imagines);
    cursus->picturae    = o->picturae;
    cursus->picturarum  = o->picturarum;
    cursus->claves      = o->claves;
    cursus->tempta      = o->tempta;
    memcpy(cursus->rotae, ROTARUM_INITIA, magnitudo(cursus->rotae));
    per (k = ZEPHYRUM; k < LIBRI; k++)
    {
        Scidularium* s = cursus->libri[k];
                 i8* pixela;

        piscina_vacare(cursus->officina);
        pixela = _pixela_parare(cursus, 2048u, 512u);
        si (   pixela && scidularii_titulum_componere(&s->typi,
            s->index.titulus, 2048u, 512u, pixela, cursus->officina))
        {
            Imago tectura;
            Imago campus;

            tectura.pixela    = pixela;
            tectura.latitudo  = 2048u;
            tectura.altitudo  = 512u;
            si (typarium_ex_tectura(&tectura, cursus->officina,
                &campus))
            {
                s->pictus.titulus = pictrix_texturam_creare(
                    cursus->pro.pictrix, "titulus", campus.latitudo,
                    campus.altitudo, PICTRIX_TEXTURA_RGBA8, VERUM,
                    (constans i32*)(constans vacuum*)campus.pixela);
            }
        }
        _typaria_legere(cursus, s, TYPARIA_MAXIMA);
        _ornamenta_legere(cursus, s);
        si (o->tegumentum < s->typariorum)
        {
            _typarium_eligere(s, o->tegumentum);
        }
        /* suum cuique libro initium */
        _chartam_eligere(cursus, s, o->charta ? o->charta - I : k);
        s->pictus.lineare   = o->lineare;
        s->pictus.pressura  = cursus->rotae[ROTA_PRESSURA];
    }
    si (!o->occulta)
    {
        (vacuum)proscaenium_moderamen_aperire(&cursus->pro,
            cursus->piscina);
        fenestra_monstrare(cursus->pro.fenestra);
        fenestra_focus(cursus->pro.fenestra);
    }
    redde VERUM;
}

interior vacuum
_imagines_solvere (
    Cursus* cursus)
{
    i32 b;
    i32 k;

    si (!cursus->pro.pictrix)
    {
        redde;
    }
    _chartas_solvere(cursus);
    titulum_schirmi_solvere(&cursus->tituli, &cursus->titulus_rotarum);
    per (k = ZEPHYRUM; k < MONITA; k++)
    {
        titulum_schirmi_solvere(&cursus->tituli, &cursus->monita[k]);
    }
    _texturam_solvere(cursus, &cursus->propinqua.frons);
    _texturam_solvere(cursus, &cursus->propinqua.tergum);
    _picturas_relegere(cursus);
    per (b = ZEPHYRUM; b < LIBRI; b++)
    {
        _texturam_solvere(cursus, &cursus->libri[b]->pictus.titulus);
        _typaria_solvere(cursus, cursus->libri[b]);
    }
    scidularium_picturam_solvere(&cursus->pictura);
    imagines_schirmi_solvere(&cursus->imagines);
}

interior vacuum
_ansa (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 ms;
    f32 secundae;
    f32 apertum;

    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (   _iussa_curare(cursus) && !cursus->fractum
         && !horologium_ludi_finitum(&cursus->tempus)
         && !proscaenium_machina_amissa(&cursus->pro))
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        cursus->mensurae.quadri_initium = fenestra_tempus_ms();
        piscina_vacare(cursus->quadri);
        secundae        = _coerce((f32)ms / 1000.0f, 0.0f,
            SECUNDAE_MAXIMAE);
        cursus->mundi  += secundae;
        (vacuum)_texturas_curare(cursus);
        pictrix_magnitudo(cursus->pro.pictrix, &cursus->latitudo,
            &cursus->altitudo);
        si (   cursus->latitudo == ZEPHYRUM || cursus->altitudo
            == ZEPHYRUM)
        {
            cursus->latitudo = o->latitudo;
            cursus->altitudo = o->altitudo;
        }
        /* liber clausus a dextra dorsi iacet: oculus eum sequitur */
        apertum         = cursus->mutatur && cursus->lapsus > 0.0f
            ? 0.0f : _lenis(_liber(cursus)->liber.tegumentum);
        /* manus librum clausum paulum gyrat, ut lux in auro currat */
        cursus->gyrus  += ((cursus->baculo ? cursus->axis_x * 0.5f
            : cursus->mus_adest ? cursus->mus_x - 0.5f : 0.0f)
            * GYRI_AMPLITUDO - cursus->gyrus) * _coerce(secundae * 5.0f,
            0.0f, 1.0f);
        cursus->oculus  = scidularium_oculum_ponere(stereometria_vector(
            11.5f * (1.0f - apertum), 2.0f * (1.0f - apertum), 0.4f
                + 0.9f * (1.0f
            - apertum)),
            (GYRUS_CLAUSI + o->gyrus + cursus->gyrus) * (1.0f
            - apertum), 0.36f + (0.30f + (cursus->mus_adest
            ? (cursus->mus_y - 0.5f) * 0.45f : 0.0f)) * (1.0f
            - apertum),
            cursus->latitudo, cursus->altitudo);
        si (o->ipse)
        {
            _manum_fictam_gradi(cursus, secundae);
        }
        alioquin
        {
            _iterata_curare(cursus, secundae);
        }
        _gradi(cursus, secundae);
        soni_ludi_curare(&cursus->soni, ms);
        _pingere(cursus, secundae);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

interior vacuum
_mensuras_scribere (
    constans Cursus* cursus)
{
    constans Mensurae* m = &cursus->mensurae;
                  f64  n = m->numerus > ZEPHYRUM ? (f64)m->numerus
                      : 1.0;

    imprimere("mensura: %ux%u, %u frames\n"
        "  processor %.2f ms per frame, longest %.0f\n"
        "  graphics card %.2f ms per frame\n"
        "  longest gap between frames %d ms, over %d ms: %u\n",
        cursus->latitudo, cursus->altitudo, m->numerus, m->processor
        / n, m->processor_maximus, m->machina / n,
        (integer)m->intervallum_maximum, (integer)PRAESENTATIO_MORA,
        m->tarda);
}

interior integer
_agere (
               Cursus* cursus,
    constans Optiones* o)
{
    PassusFixus passus;
            i32 relictae;
            i32 k;

    memset(&passus, ZEPHYRUM, magnitudo(passus));
    si (   o->fixus && (!passus_fixus_initiare(&passus,
        PASSUS_FIXUS_ORDINARIUS) || (o->capturae
        && !passus_fixus_capturas_legere(&passus, o->capturae))))
    {
        redde _usus();
    }
    horologium_ludi_initiare(&cursus->tempus, &passus, I, NIHIL);
    cursus->captura.basis  = o->basis;
    cursus->iterata        = ACTIONES;
    (vacuum)bibliotheca_rerum_aperire(&cursus->bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    si (!cursus->bibliotheca.adest)
    {
        fprintf(stderr, "scidularium: no asset folder, the cards stay"
            " without pictures (-res DIR)\n");
    }
    si (!_libros_legere(cursus, o))
    {
        redde I;
    }
    si (   !tituli_schirmi_initiare(&cursus->tituli, cursus->piscina,
            cursus->quadri, o->fontes[ZEPHYRUM] ? o->fontes[ZEPHYRUM]
            : VIA_LATINAE)
        || !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !_fenestram_parare(cursus, o))
    {
        fprintf(stderr, "scidularium: cannot start (window, graphics"
            " card or memory): %s\n", cursus->pro.pictrix
            ? pictrix_error_ultimus(cursus->pro.pictrix) : "");
        _imagines_solvere(cursus);
        (vacuum)proscaenium_claudere(&cursus->pro);
        redde I;
    }
    cursus->activus = o->liber;
    per (k = ZEPHYRUM; k < LIBRI; k++)
    {
        cursus->libri[k]->pictus.latus = k == o->liber ? 0.0f
            : LATUS_ABSENTIS;
    }
    si (o->apertura > ZEPHYRUM)
    {
        liber_ponere(&_liber(cursus)->liber, o->apertura - I, VERUM);
        _liber(cursus)->electus = liber_locum_accommodare(
            &_liber(cursus)->liber, ZEPHYRUM);
    }
    si (!o->tacitus)
    {
        (vacuum)soni_ludi_aperire(&cursus->soni, "scidularium", SONI,
            SONORUM, NIHIL, NIHIL, cursus->piscina);
        soni_ludi_lucra_ponere(&cursus->soni, o->volumen, 0.0f);
    }
    _ansa(cursus, o);
    imprimere("scidularium: finis: quadra %u errores machinae %u %s\n",
        cursus->quadra, pictrix_errores(cursus->pro.pictrix),
        pictrix_error_ultimus(cursus->pro.pictrix));
    si (o->mensura)
    {
        _mensuras_scribere(cursus);
    }
    si (pictrix_errores(cursus->pro.pictrix) > ZEPHYRUM)
    {
        cursus->fractum = VERUM;
    }
    soni_ludi_claudere(&cursus->soni);
    _imagines_solvere(cursus);
    relictae = proscaenium_claudere(&cursus->pro);
    (vacuum)proscaenium_amissionem_nuntiare(&cursus->pro, "Scidularium",
        PROSCAENIUM_SERVATA_NULLA);
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, "scidularium: res machinae relictae: %u\n",
            relictae);
        redde I;
    }
    redde cursus->fractum ? I : ZEPHYRUM;
}

integer
principale (
      integer   argc,
    character** argv)
{
    Optiones  o;
     Piscina* piscina;
      Cursus* cursus;
     integer  exitus;
         i32  k;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_scidularium))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("scidularium", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina   = piscina;
    cursus->quadri    = piscina_generare_dynamicum("scidularium.quadri",
        CCLVI * M);
    cursus->officina  = piscina_generare_dynamicum(
        "scidularium.officina", IV * M * M);
    exitus            = _agere(cursus, &o);
    tituli_schirmi_destruere(&cursus->tituli);
    per (k = ZEPHYRUM; k < LIBRI; k++)
    {
        si (cursus->libri[k])
        {
            scidularii_typos_claudere(&cursus->libri[k]->typi);
        }
    }
    piscina_destruere(cursus->officina);
    piscina_destruere(cursus->quadri);
    piscina_destruere(piscina);
    redde exitus;
}
