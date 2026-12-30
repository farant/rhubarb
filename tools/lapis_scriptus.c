/* tools/lapis_scriptus.c - bin/lapis_scriptus: lapis sub musco, littera
 * in eo, quam lusor sequendo discit
 *
 * Specimen primum ludi lapidum scriptorum: scaena una, lapis unus.
 * Regulae in lapis_ludus.h sunt, lapis in lapis_statua.h; hic oculus,
 * lux, sonus, claves. Littera discta sonum suum dicit (kana.h) et in
 * ordinem infra colligitur; deinde lapis proximus.
 *
 * Nihil servatur: ludus veri possessiones non tangit.
 *
 * Usus: bin/lapis_scriptus (-usus). Ductus: KanjiVG (ductus.h).
 */

/* <aedilis obiectum="build/fabrica/provenientia/lapis_scriptus.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "chorda.h"
#include "dictum.h"
#include "ductus.h"
#include "fenestra_tempus.h"
#include "filum.h"
#include "forma_locanda.h"
#include "fusura.h"
#include "genitor.h"
#include "genitor_acer.h"
#include "genitor_conifera.h"
#include "glyphotheca.h"
#include "horologium_ludi.h"
#include "imagines_schirmi.h"
#include "kana.h"
#include "lapis_facies.h"
#include "lapis_ludus.h"
#include "lapis_statua.h"
#include "lectiones.h"
#include "ligamina.h"
#include "particulae.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "sonus_ambiens.h"
#include "sonus_brevis.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_lapis_scriptus;

#define DIRECTORIUM        "build/lapis_scriptus"
#define VIA_FONTIS         "probationes/fixa/dictum/iaponica.otf"
#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    MM
#define HOROLOGIUM_LITTERARUM ZEPHYRUM
#define MORA_MINIMA        I          /* ms: schirmus quadra dat */
#define MORA_NOTABILIS     XX
#define SECUNDAE_MAXIMAE   0.1f       /* quadrum longius truncatur */
#define PI                 3.14159265f

#define OCULI_CAMPUS       40.0f
#define PARS_FACIEI        0.80f      /* faciei in altitudine schirmi */
#define SOLI_RADIUS        60.0f
#define SOLI_PARTES        XL
#define SOLI_ANULI         XIV
#define HERBARUM           CDXX
#define HERBARUM_FORMAE    III
#define ARBORUM            XVI
#define ARBORUM_FORMAE     IV
#define SAXORUM            IX
#define PARTICULARUM       CD
#define PARTICULARUM_GENERA IV
#define LITTERAE_ORDINIS   IX
#define COLLECTAE_MAXIMAE  LXIV
#define SONI_VARII         III
#define NOTAE_SCALAE       X
#define SONI_MORATI        XVI
#define HALONIS_LATUS      LXIV
#define VELI_CELERITAS     3.2f       /* per secundam */
#define VOLATUS_MORA       1.5f       /* ante collectionem */
#define VOLATUS_TEMPUS     0.9f

nomen enumeratio {
    ACTIO_AGE = ZEPHYRUM,             /* incidere; deinde: proximus */
    ACTIO_PROXIMUS,
    ACTIO_ITERUM,
    ACTIO_EXI,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_AGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_PROXIMUS, LIGAMEN_RUNA, 'n' },
    { ACTIO_PROXIMUS, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { ACTIO_ITERUM, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' },
    { ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

/* ka, no, te, i, a, shi, ko, ma, yo: ab ductibus claris */
hic_manens constans i32 ORDO[LITTERAE_ORDINIS] = {
    0x304Bu, 0x306Eu, 0x3066u, 0x3044u, 0x3042u, 0x3057u, 0x3053u,
    0x307Eu, 0x3088u
};

nomen structura {
    constans character* res;
    constans character* capturae;
    constans character* basis;
    constans character* litterae;      /* UTF-8; NIHIL: ORDO */
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;        /* 0: sine fine */
                   f32  volumen;
                   b32  occulta;
                   b32  fixus;
                   b32  mensura;
                   b32  ipse;          /* manus ficta ludit */
                   b32  tacitus;
                   b32  acies;         /* hebetudo silvae */
    constans character* sine;          /* transitus exstinctus */
} Optiones;

/* linea textus alba in machina */
nomen structura {
    PictrixTextura  textura;
               i32  latitudo;
               i32  altitudo;
               i32  pixela;            /* quibus picta */
    constans character* textus;
} Titulus;

nomen structura {
    character littera[VIII];           /* UTF-8 */
    character sonus[KANA_SONUS_MAXIMUS];
          i32 runa;
      Titulus titulus_litterae;
      Titulus titulus_soni;
          b32 collecta;                /* in ordine infra stat */
} Collecta;

nomen enumeratio {
    MONITUM_TERGE = ZEPHYRUM,
    MONITUM_SPECTA,
    MONITUM_DUC,
    MONITUM_DUC_BACULO,
    MONITUM_PERGE,
    MONITUM_PERGE_BACULO,
    MONITUM_CLAVES,
    MONITA
} Monitum;

hic_manens constans character* constans TEXTUS_MONITORUM[MONITA] = {
    "Brush the moss away",
    "Watch",
    "Draw from the glowing dot",
    "Hold A and follow the stroke with the left stick",
    "Click for the next stone",
    "Press A for the next stone",
    "N  next stone      R  again      Q  quit"
};

nomen enumeratio {
    SONUS_TERGIT = ZEPHYRUM,
    SONUS_NUDUS,
    SONUS_COEPIT,
    SONUS_INCIDIT,
    SONUS_LONGE,
    SONUS_ERRAVIT,
    SONUS_COLLIGIT,
    SONI
} Sonus;

nomen structura {
    SonusBrevis sonus;
            f32 lucrum;
            f32 mora;                  /* secundae; negativa: liber */
} SonusMoratus;

/* oculus: locus et meta */
nomen structura {
    StereometriaVector locus;
    StereometriaVector meta;
} Visus;

nomen structura {
    s64 partes[III];                   /* scaena, litterae,
                                        * praesentatio */
    s64 nota;
    s64 quadrum_prius;
    s64 intervalla;
    s64 maximum;
    i32 numerus;
    i32 tarda;
    i32 tegulae;
    f64 machinae;
    f64 machinae_litterarum;
} Mensurae;

nomen structura {
            Piscina* piscina;
            Piscina* quadri;
        Proscaenium  pro;
           Ligamina  ligamina;
     HorologiumLudi  tempus;
            Captura  captura;
             Fusura  fons;
        Glyphotheca  glyphae;
    ImaginesSchirmi  imagines;
        LapisFacies* facies;
        LapisStatua  lapis;
         LapisLudus  ludus;
         LapisManus  manus;
    BibliothecaRerum bibliotheca;
       SonusAmbiens  sonus;
        SonusBrevis  soni[SONI][SONI_VARII];
        SonusBrevis  scala[NOTAE_SCALAE];
       SonusMoratus  morati[SONI_MORATI];
       FormaLocanda  solum;
       FormaLocanda  herbae[HERBARUM_FORMAE];
       FormaLocanda  arbores[ARBORUM_FORMAE];
       FormaLocanda  saxa[II];
       FormaLocanda  particulae_formae[PARTICULARUM_GENERA];
         Particulae* particulae;
     PictrixTextura  halo;
     PictrixTextura  lux;              /* sulcorum firmorum */
            Titulus  monita[MONITA];
              Titulus sonus_magnus;
           Collecta  collectae[COLLECTAE_MAXIMAE];
                i32  collectarum;      /* quarum ductus dati sunt */
                i32  currens;          /* index in collectis */
                i32  proxima;          /* post velum */
                i32  runae[COLLECTAE_MAXIMAE];
                i32  runarum;
       StatuaOculus  oculus;
                f32  prope;            /* 0 procul .. 1 ante faciem */
                f32  prope_celeritas;
                f32  retro;            /* 1: littera discta */
                f32  retro_celeritas;
                f32  mundi;
                f32  velum;
                b32  velatur;
                f32  fulgor;           /* tractus modo perfecti */
                f32  tergendi_mora;
                f32  incidendi_mora;
                i32  sors;
    /* indicator, pixela fenestrae */
                s32  mus_x;
                s32  mus_y;
                b32  mus_visus;
                b32  mus_motus;
                b32  mus_pressus;
                b32  mus_solutus;
                b32  baculo;           /* moderamen ultimum adhibitum */
                f32  baculi_x;
                f32  baculi_y;
                b32  tenet;
                f32  moniti_vis;
                i32  monitum;
                i32  quadra;
                b32  acies;
                b32  fractum;
           Mensurae  mensurae;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: lapis_scriptus [-litterae TEXT] [-magnitudo WxH]\n"
        "                [-volumen 0..1] [-res DIR] [-occulta]\n"
        "                [-fixus] [-quadra N] [-capturae A,B]\n"
        "                [-basis PATH] [-mensura] [-ipse] [-acies]\n"
        "                [-sine PASS]\n"
        "Brush the moss off a stone, then trace the character to\n"
        "learn its sound. -litterae picks the characters (hiragana\n"
        "or katakana, all 92 are there). -ipse plays by itself.\n"
        "-acies blurs the wood (slow on large screens). -sine\n"
        "leaves out one drawing pass, to measure it (umbrae).\n"
        "%s\n", DUCTUS_AUCTOR);
    redde II;
}

interior b32
_optionem_legere (
              Optiones* o,
    constans character* titulus,
    constans character* valor)
{
    integer latitudo;
    integer altitudo;

    si (strcmp(titulus, "-res") == ZEPHYRUM)
    {
        o->res = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-capturae") == ZEPHYRUM)
    {
        o->capturae = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-basis") == ZEPHYRUM)
    {
        o->basis = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-sine") == ZEPHYRUM)
    {
        o->sine = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-litterae") == ZEPHYRUM)
    {
        o->litterae = valor;
        redde VERUM;
    }
    si (strcmp(titulus, "-volumen") == ZEPHYRUM)
    {
        o->volumen = (f32)atof(valor);
        redde o->volumen >= 0.0f && o->volumen <= 1.0f;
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
    o->latitudo  = 1280u;
    o->altitudo  = 800u;
    o->volumen   = 0.8f;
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
        alioquin si (strcmp(argv[k], "-acies") == ZEPHYRUM)
        {
            o->acies = VERUM;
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
            fprintf(stderr, "lapis_scriptus: %s ?\n", argv[k]);
            redde FALSUM;
        }
    }
    /* probationes occultae et passus fixus tacent */
    o->tacitus = o->occulta || o->fixus || !(o->volumen > 0.0f);
    redde VERUM;
}

/* runa ex UTF-8 (III octeti: kana omnia); 0 si alia */
interior i32
_runam_legere (
    constans character* textus)
{
    constans i8* q = (constans i8*)textus;

    si ((q[ZEPHYRUM] & 0xF0u) != 0xE0u || (q[I] & 0xC0u) != 0x80u
        || (q[II] & 0xC0u) != 0x80u)
    {
        redde ZEPHYRUM;
    }
    redde ((i32)q[ZEPHYRUM] & 0x0Fu) << XII
        | ((i32)q[I] & 0x3Fu) << VI | ((i32)q[II] & 0x3Fu);
}

interior b32
_litteras_eligere (
               Cursus* cursus,
    constans Optiones* o)
{
    constans character* t = o->litterae;

    si (!t)
    {
        memcpy(cursus->runae, ORDO, magnitudo(ORDO));
        cursus->runarum = LITTERAE_ORDINIS;
        redde VERUM;
    }
    dum (*t && cursus->runarum < COLLECTAE_MAXIMAE)
    {
        i32 runa = _runam_legere(t);

        si (runa == ZEPHYRUM || !ductus_invenire(runa))
        {
            fprintf(stderr, "lapis_scriptus: no strokes for \"%s\"\n",
                t);
            redde FALSUM;
        }
        cursus->runae[cursus->runarum++]  = runa;
        t                                += III;
    }
    redde cursus->runarum > ZEPHYRUM;
}


/* ==================================================
 * Fortuita
 * ================================================== */

interior f32
_fors (
    i32* status)
{
    *status = *status * 1664525u + 1013904223u;
    redde (f32)((*status >> VIII) & 0xFFFFu) / 65536.0f;
}

interior f32
_inter (
    i32* status,
     f32 minimum,
     f32 maximum)
{
    redde minimum + (maximum - minimum) * _fors(status);
}


/* ==================================================
 * Scaena
 * ================================================== */

interior StereometriaVector
_soli_punctum (
    i32 anulus,
    i32 pars)
{
    f32 u      = (f32)anulus / (f32)SOLI_ANULI;
    f64 gyrus  = (f64)(pars % SOLI_PARTES) * 2.0 * 3.14159265358979
        / (f64)SOLI_PARTES;
    f32 radius = SOLI_RADIUS * u * u;
    f32 y      = radius > 12.0f ? (radius - 12.0f) * 0.07f
        * (1.0f + 0.6f * (f32)sin(gyrus * 5.0 + (f64)anulus)) : 0.0f;

    redde stereometria_vector(radius * (f32)cos(gyrus), y, radius
        * (f32)sin(gyrus));
}

interior b32
_solum_struere (
    Cursus* cursus)
{
        StatuaStructor* s     = statua_structor_creare(cursus->piscina);
    StereometriaVector  infra = stereometria_vector(0.0f, -1000.0f,
        0.0f);
                   s32  herbae[III];
                   i32  a;
                   i32  k;

    herbae[ZEPHYRUM]  = statua_structor_materia(s, 88.0f, 108.0f, 52.0f,
        FALSUM);
    herbae[I]         = statua_structor_materia(s, 78.0f, 99.0f, 48.0f,
        FALSUM);
    herbae[II]        = statua_structor_materia(s, 103.0f, 112.0f,
        58.0f, FALSUM);
    per (a = ZEPHYRUM; a < SOLI_ANULI; a++)
    {
        per (k = ZEPHYRUM; k < SOLI_PARTES; k++)
        {
            statua_structor_triangulum(s, herbae[(a * VII + k * V + a
                * k) % III], _soli_punctum(a, k), _soli_punctum(a + I,
                k), _soli_punctum(a + I, k + I), infra, NIHIL);
            statua_structor_triangulum(s, herbae[(a * III + k * XI + a
                * k) % III], _soli_punctum(a, k), _soli_punctum(a + I,
                k + I), _soli_punctum(a, k + I), infra, NIHIL);
        }
    }
    redde forma_locanda_finire(cursus->piscina, s, &cursus->solum);
}

/* caespes: laminae triangulae ex medio */
interior b32
_herbam_struere (
    Cursus* cursus,
       i32  index)
{
    StatuaStructor* s      = statua_structor_creare(cursus->piscina);
               i32  status = index * 977u + V;
               s32  viride = statua_structor_materia(s, 96.0f + 14.0f
        * (f32)index, 126.0f, 54.0f, VERUM);
               s32  obscurum = statua_structor_materia(s, 74.0f, 104.0f,
        44.0f, VERUM);
               i32  k;

    (vacuum)statua_structor_materiam_ventilare(s, viride, 1.0f, 0.6f);
    (vacuum)statua_structor_materiam_ventilare(s, obscurum, 1.0f, 0.6f);
    per (k = ZEPHYRUM; k < XVI; k++)
    {
        f32 a  = _inter(&status, 0.0f, 2.0f * PI);
        f32 r  = _inter(&status, 0.01f, 0.09f);
        f32 h  = _inter(&status, 0.14f, 0.32f);
        f32 l  = 0.016f;
        f32 cx = (f32)cos((f64)a);
        f32 cz = (f32)sin((f64)a);
        f32 e  = r + h * _inter(&status, 0.15f, 0.55f);

        statua_structor_triangulum(s, k % III == ZEPHYRUM ? obscurum
            : viride,
            stereometria_vector(cx * r - cz * l, -0.02f, cz * r + cx
            * l), stereometria_vector(cx * r + cz * l, -0.02f, cz * r
            - cx * l), stereometria_vector(cx * e, h, cz * e),
            stereometria_vector(0.0f, 0.0f, 0.0f), NIHIL);
    }
    redde forma_locanda_finire(cursus->piscina, s,
        &cursus->herbae[index]);
}

/* gleba una: saxa, muscus volans, assulae, scintillae */
interior b32
_glebam_struere (
         Cursus* cursus,
            f32  rubrum,
            f32  viride,
            f32  caeruleum,
            f32  planities,
            i32  semen,
            b32  lucens,
    FormaLocanda* forma)
{
    StatuaStructor* s = statua_structor_creare(cursus->piscina);
               s32  m = statua_structor_materia(s, rubrum, viride,
        caeruleum, FALSUM);

    statua_structor_gleba(s, m, stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(1.0f, planities, 0.9f), 0.4f, semen);
    si (!forma_locanda_finire(cursus->piscina, s, forma))
    {
        redde FALSUM;
    }
    forma->statua->materiae[ZEPHYRUM].emissiva = lucens;
    /* volantia umbram non iaciunt: maculae turbidae in facie essent */
    forma->statua->materiae[ZEPHYRUM].sine_umbra = forma
        >= cursus->particulae_formae && forma
        < cursus->particulae_formae + PARTICULARUM_GENERA;
    redde VERUM;
}

interior b32
_arborem_gignere (
              Cursus* cursus,
     constans Genitor* genitor,
                 i32  semen,
                 f32  aetas,
        FormaLocanda* forma)
{
    GenitorPetitio petitio;

    genitor_petitio_ordinaria(genitor, &petitio);
    petitio.semen        = semen;
    petitio.tempus_anni  = 1.9f;       /* autumnus incipit */
    (vacuum)genitor_valorem_ponere(genitor, &petitio,
        genitor_parametrum_invenire(genitor, "aetas"), aetas);
    redde forma_locanda_facere(cursus->piscina, genitor_gignere(genitor,
        &petitio, cursus->piscina), forma);
}

interior b32
_scaenam_struere (
    Cursus* cursus)
{
    b32 bona;
    i32 k;

    cursus->facies = lapis_faciem_creare(cursus->piscina, XI);
    bona           = cursus->facies != NIHIL
        && lapis_statuam_creare(&cursus->lapis, cursus->piscina,
            cursus->facies, III)
        && _solum_struere(cursus)
        && _arborem_gignere(cursus, genitor_picea(), IV, 0.55f,
            &cursus->arbores[ZEPHYRUM])
        && _arborem_gignere(cursus, genitor_picea(), IX, 0.35f,
            &cursus->arbores[I])
        && _arborem_gignere(cursus, genitor_acer(), VII, 0.45f,
            &cursus->arbores[II])
        && _arborem_gignere(cursus, genitor_acer(), XX, 0.3f,
            &cursus->arbores[III])
        && _glebam_struere(cursus, 124.0f, 119.0f, 110.0f, 0.62f, V,
            FALSUM, &cursus->saxa[ZEPHYRUM])
        && _glebam_struere(cursus, 82.0f, 112.0f, 50.0f, 0.4f, XII,
            FALSUM, &cursus->saxa[I])
        && _glebam_struere(cursus, 86.0f, 120.0f, 46.0f, 0.6f, II,
            FALSUM, &cursus->particulae_formae[ZEPHYRUM])
        && _glebam_struere(cursus, 60.0f, 88.0f, 36.0f, 0.6f, III,
            FALSUM, &cursus->particulae_formae[I])
        && _glebam_struere(cursus, 168.0f, 160.0f, 146.0f, 0.7f, IV,
            FALSUM, &cursus->particulae_formae[II])
        && _glebam_struere(cursus, 255.0f, 214.0f, 120.0f, 1.0f, V,
            VERUM, &cursus->particulae_formae[III]);
    per (k = ZEPHYRUM; bona && k < HERBARUM_FORMAE; k++)
    {
        bona = _herbam_struere(cursus, k);
    }
    cursus->particulae = particulae_creare(cursus->piscina,
        PARTICULARUM, XVII);
    redde bona && cursus->particulae != NIHIL;
}

/* matrix cum scala: herbae et saxa eandem formam habent */
interior vacuum
_scalatum_locare (
           StatuaLocatae* index,
    constans FormaLocanda* forma,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  angulus,
                      f32  scala)
{
    StatuaLocata l;

    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = forma->statua;
    l.matrices  = forma->matrices;
    l.locatio   = stereometria_ex_trs(stereometria_vector(x, y, z),
        stereometria_quaternio_ex_axe(stereometria_vector(0.0f, 1.0f,
        0.0f), angulus), stereometria_vector(scala, scala, scala));
    (vacuum)statua_locatae_addere(index, &l);
}

/* silva circa lapidem; quisque lapis suam habet (semen) */
interior vacuum
_locum_locare (
           Cursus* cursus,
    StatuaLocatae* index)
{
    i32 status = (cursus->currens + I) * 7349u + XI;
    i32 k;

    forma_locanda_addere(index, &cursus->solum, 0.0f, 0.0f, 0.0f, 0.0f);
    lapis_statuam_locare(&cursus->lapis, index, 0.0f, 0.0f, 0.0f, 0.0f);
    per (k = ZEPHYRUM; k < HERBARUM; k++)
    {
        f32 a = _inter(&status, 0.0f, 2.0f * PI);
        f32 u = _fors(&status);
        f32 r = 0.5f + 8.5f * u * u;
        f32 x = (f32)cos((f64)a) * r;
        f32 z = (f32)sin((f64)a) * r;
        f32 s = _inter(&status, 0.7f, 1.5f);
        f32 g = _inter(&status, 0.0f, 6.0f);

        /* ante faciem humiles, ne eam tegant; in lapide nullae */
        si (x > -0.85f && x < 0.85f && z > -0.3f && z < 0.3f)
        {
            perge;
        }
        si (z > 0.0f && x > -1.6f && x < 1.6f)
        {
            s *= 0.62f;
        }
        _scalatum_locare(index, &cursus->herbae[k % HERBARUM_FORMAE], x,
            0.0f, z, g, s);
    }
    per (k = ZEPHYRUM; k < SAXORUM; k++)
    {
        f32 a = _inter(&status, 0.0f, 2.0f * PI);
        f32 r = _inter(&status, 1.2f, 5.0f);
        f32 s = _inter(&status, 0.10f, 0.34f);
        f32 x = (f32)cos((f64)a) * r;
        f32 z = (f32)sin((f64)a) * r * 0.8f - 0.6f;

        _scalatum_locare(index, &cursus->saxa[ZEPHYRUM], x, s * 0.15f,
            z, a, s);
        _scalatum_locare(index, &cursus->saxa[I], x - 0.1f * s, s
            * 0.55f, z, a, s * 0.72f);
    }
    per (k = ZEPHYRUM; k < ARBORUM; k++)
    {
        /* a tergo in arcu lato */
        f32 a = PI * (-0.02f - 0.96f * ((f32)k + _fors(&status) * 0.7f)
            / (f32)ARBORUM);
        f32 r = _inter(&status, 6.5f, 17.0f);

        forma_locanda_addere(index, &cursus->arbores[(i32)(_fors(
            &status) * 3.99f)], (f32)cos((f64)a) * r, -0.05f,
            (f32)sin((f64)a) * r, _inter(&status, 0.0f, 6.0f));
    }
}

interior vacuum
_particulas_locare (
           Cursus* cursus,
    StatuaLocatae* index)
{
    ParticulaVisa v;
              i32 k;

    per (k = ZEPHYRUM; particulae_legere(cursus->particulae, k, &v);
        k++)
    {
        si (v.genus >= ZEPHYRUM && v.genus < (s32)PARTICULARUM_GENERA)
        {
            _scalatum_locare(index, &cursus->particulae_formae[v.genus],
                v.x, v.y, v.z, v.angulus * PI / 180.0f, v.mensura);
        }
    }
}


/* ==================================================
 * Soni
 * ================================================== */

hic_manens constans structura {
    constans character* titulus;
      SonitusParametra  p;
} SONITUS[SONI] = {
    { "lapis_tergit", { 4.0f, 0.03f, 0.03f, 0.0f, 0.13f, 2100.0f, -1.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3400.0f, 700.0f, 0.0f,
        0.0f, 0.42f, 0.25f } },
    { "lapis_nudus", { 3.0f, 0.06f, 0.20f, 0.0f, 0.90f, 392.0f, 0.0f,
        0.0f, 0.15f, 5.0f, 1.5f, 0.12f, 0.5f, 0.0f, 5000.0f, 90.0f,
        0.0f, 0.0f, 0.34f, 0.0f } },
    { "lapis_coepit", { 4.0f, 0.001f, 0.01f, 0.6f, 0.06f, 1250.0f,
        -6.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 3600.0f,
        240.0f, 0.0f, 0.0f, 0.60f, 0.08f } },
    { "lapis_incidit", { 4.0f, 0.004f, 0.03f, 0.1f, 0.06f, 900.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2600.0f, 420.0f, 0.0f,
        0.0f, 0.46f, 0.30f } },
    { "lapis_longe", { 3.0f, 0.003f, 0.03f, 0.3f, 0.12f, 311.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f, 0.0f, 2400.0f, 60.0f, 0.0f,
        0.0f, 0.40f, 0.0f } },
    /* mollis, sine opprobrio: duo gradus deorsum */
    { "lapis_erravit", { 3.0f, 0.01f, 0.10f, 0.0f, 0.26f, 349.0f, 0.0f,
        0.0f, 0.0f, 0.0f, 0.841f, 0.10f, 0.5f, 0.0f, 1900.0f, 60.0f,
        0.0f, 0.0f, 0.36f, 0.0f } },
    { "lapis_colligit", { 3.0f, 0.003f, 0.05f, 0.2f, 0.40f, 1046.0f,
        0.0f, 0.0f, 0.0f, 0.0f, 1.5f, 0.07f, 0.5f, 0.0f, 7000.0f,
        200.0f, 0.0f, 0.0f, 0.30f, 0.0f } }
};

hic_manens constans f32 LUCRA[SONI] = { 0.30f, 0.60f, 0.55f, 0.26f,
    0.45f, 0.50f, 0.55f };

/* campana lapidea: tractus quisque gradum ascendit */
hic_manens constans SonitusParametra CAMPANA = { 3.0f, 0.002f, 0.04f,
    0.35f, 0.85f, 523.3f, 0.0f, 0.0f, 0.0f, 0.0f, 1.0f, 0.0f, 0.5f,
    0.0f, 6000.0f, 90.0f, 0.0f, 0.0f, 0.42f, 0.0f };

#define SEMPER  { 0.0f, 0.0f }

hic_manens constans SonusLociStratum STRATA[] = {
    { "ventus", "ventus", SONUS_LOCI_CONTINUUM, 0.10f,
        { 1.0f, 1.0f, 1.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { SEMPER, SEMPER, SEMPER, SEMPER, SEMPER, SEMPER }, 0.0f,
        0.0f }
};

interior b32
_viam_soni (
              vacuum* contextus,
  constans character* fons,
           character* via,
                 i32  mensura)
{
    character plagula[CXXVIII];

    via[ZEPHYRUM] = '\0';
    si (!contextus || strlen(fons) > C)
    {
        redde FALSUM;
    }
    sprintf(plagula, "soni/%s.wav", fons);
    redde bibliotheca_rerum_invenire(
        (constans BibliothecaRerum*)contextus,
        BIBLIOTHECA_RERUM_COMMUNIA, plagula, NIHIL, via, mensura);
}

interior vacuum
_locum_legere (
           vacuum* contextus,
   SonusLociLocus* locus)
{
    (vacuum)contextus;
    memset(locus->factores, ZEPHYRUM, magnitudo(locus->factores));
}

interior vacuum
_sonum_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    /* pentatonica: nullae duae inter se discordant */
    hic_manens constans f32 INTERVALLA[V] = { 1.0f, 1.125f, 1.25f, 1.5f,
        1.6667f };
    SonusAmbiensForma forma;
                  i32 k;
                  i32 j;

    per (k = ZEPHYRUM; k < SONI_MORATI; k++)
    {
        cursus->morati[k].mora = -1.0f;
    }
    si (o->tacitus)
    {
        redde;
    }
    (vacuum)bibliotheca_rerum_aperire(&cursus->bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    memset(&forma, ZEPHYRUM, magnitudo(forma));
    forma.titulus      = "lapis_scriptus";
    forma.strata       = STRATA;
    forma.numerus      = I;
    forma.semen        = VII;
    forma.volumen      = o->volumen;
    forma.tempus_anni  = II;
    forma.via          = _viam_soni;
    forma.contextus    = &cursus->bibliotheca;
    si (!sonus_ambiens_initiare(&cursus->sonus, &forma,
        cursus->piscina))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < SONI; k++)
    {
        per (j = ZEPHYRUM; j < SONI_VARII; j++)
        {
            (vacuum)sonus_brevis_parare(&cursus->sonus, j == ZEPHYRUM
                ? SONITUS[k].titulus : NIHIL, &SONITUS[k].p, (i64)(k
                * SONI_VARII + j + I), &cursus->soni[k][j]);
        }
    }
    per (k = ZEPHYRUM; k < NOTAE_SCALAE; k++)
    {
        SonitusParametra p = CAMPANA;

        p.frequentia *= INTERVALLA[k % V] * (f32)((i32)I << (k / V));
        (vacuum)sonus_brevis_parare(&cursus->sonus, NIHIL, &p, (i64)(k
            + C), &cursus->scala[k]);
    }
    (vacuum)sonus_ambiens_aperire(&cursus->sonus);
}

/* @x: unitates ductus, ad positionem */
interior vacuum
_sonare (
    Cursus* cursus,
     Sonus  sonus,
       f32  lucrum,
       f32  x)
{
    i32 k = (i32)(_fors(&cursus->sors) * 2.99f);

    (vacuum)sonus_brevis_sonare(&cursus->sonus, &cursus->soni[sonus][k],
        LUCRA[sonus] * lucrum, (x - 54.0f) / 54.0f * 0.35f);
}

interior vacuum
_notam_morari (
    Cursus* cursus,
       i32  gradus,
       f32  lucrum,
       f32  mora)
{
    i32 k;

    per (k = ZEPHYRUM; k < SONI_MORATI; k++)
    {
        si (cursus->morati[k].mora < 0.0f)
        {
            cursus->morati[k].sonus   = cursus->scala[gradus
                % NOTAE_SCALAE];
            cursus->morati[k].lucrum  = lucrum;
            cursus->morati[k].mora    = mora;
            redde;
        }
    }
}

interior vacuum
_sonos_curare (
    Cursus* cursus,
       s64  ms,
       f32  secundae)
{
    i32 k;

    (vacuum)sonus_ambiens_curare(&cursus->sonus, II, 17.0f, ms,
        _locum_legere, NIHIL);
    per (k = ZEPHYRUM; k < SONI_MORATI; k++)
    {
        SonusMoratus* m = &cursus->morati[k];

        si (m->mora >= 0.0f)
        {
            m->mora -= secundae;
            si (m->mora < 0.0f)
            {
                (vacuum)sonus_brevis_sonare(&cursus->sonus, &m->sonus,
                    m->lucrum, 0.0f);
            }
        }
    }
}


/* ==================================================
 * Eventus ludi: particulae, soni, lux
 * ================================================== */

interior vacuum
_emittere (
    Cursus* cursus,
       s32  genus,
       f32  x,
       f32  y,
       i32  numerus,
       f32  mensura,
       f32  celeritas)
{
     ParticulaeRecepta r = particulae_recepta_ordinaria();
    StereometriaVector p = lapis_statuae_punctum(x, y, 0.02f);

    r.genus              = genus;
    r.vita_minima        = genus == III ? 0.5f : 1.2f;
    r.vita_maxima        = genus == III ? 1.3f : 2.6f;
    r.directio[I]        = genus == III ? 0.7f : 0.25f;
    r.directio[II]       = 1.0f;
    r.dispersio          = 0.9f;
    r.celeritas_minima   = celeritas * 0.4f;
    r.celeritas_maxima   = celeritas;
    r.gravitas           = genus == III ? -0.25f : 5.0f;
    r.resistentia        = genus == III ? 1.4f : 0.6f;
    r.mensura_initio     = mensura;
    r.mensura_summa      = mensura;
    r.mensura_fine       = 0.0f;
    r.summum             = 0.6f;
    r.mensurae_varietas  = 0.5f;
    r.gyrus              = 240.0f;
    r.humus              = genus == III ? PARTICULAE_HUMUS_NULLA
        : PARTICULAE_HUMUS_SISTIT;
    (vacuum)particulae_emittere(cursus->particulae, &r, p.x, p.y, p.z,
        numerus, NIHIL);
}

interior f32
_humus (
    vacuum* datum,
       f32  x,
       f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 0.02f;
}

/* scintillae per tractum totum */
interior vacuum
_tractum_celebrare (
    Cursus* cursus,
       i32  tractus,
       i32  numerus)
{
    constans DuctusLittera* l         = cursus->ludus.littera;
                       f32  longitudo = scalprum_tractus_longitudo(l,
        tractus);
                       i32  k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 x;
        f32 y;

        scalprum_viae_punctum(l, tractus, longitudo * ((f32)k + 0.5f)
            / (f32)numerus, &x, &y);
        _emittere(cursus, III, x, y, I, 0.0085f, 0.55f);
    }
}

interior vacuum
_eventum_curare (
                   Cursus* cursus,
    constans LapisEventus* e)
{
    LapisLudus* l = &cursus->ludus;
           i32  k;

    commutatio (e->genus)
    {
        casus LAPIS_EVENTUS_TERSIT:
        {
            _emittere(cursus, (s32)(_fors(&cursus->sors) * 1.99f), e->x,
                e->y, I + (i32)(e->vis * 1.6f), 0.022f, 1.1f);
            si (cursus->tergendi_mora <= 0.0f)
            {
                _sonare(cursus, SONUS_TERGIT, e->vis > 1.0f ? 1.0f
                    : 0.5f + 0.5f * e->vis, e->x);
                cursus->tergendi_mora = 0.085f;
            }
            frange;
        }
        casus LAPIS_EVENTUS_CADIT:
        {
            _emittere(cursus, (s32)(_fors(&cursus->sors) * 1.99f), e->x,
                e->y, II, 0.026f, 0.6f);
            si (cursus->tergendi_mora <= 0.0f)
            {
                _sonare(cursus, SONUS_TERGIT, 0.6f, e->x);
                cursus->tergendi_mora = 0.07f;
            }
            frange;
        }
        casus LAPIS_EVENTUS_NUDUS:
        {
            _sonare(cursus, SONUS_NUDUS, 1.0f, 54.0f);
            frange;
        }
        casus LAPIS_EVENTUS_MONSTRAT:
        {
            _notam_morari(cursus, e->index, 0.16f, 0.0f);
            frange;
        }
        casus LAPIS_EVENTUS_COEPIT:
        {
            _sonare(cursus, SONUS_COEPIT, 1.0f, e->x);
            _emittere(cursus, II, e->x, e->y, III, 0.011f, 0.9f);
            frange;
        }
        casus LAPIS_EVENTUS_INCIDIT:
        {
            si (cursus->incidendi_mora <= 0.0f)
            {
                _sonare(cursus, SONUS_INCIDIT, 0.6f + 0.4f * _fors(
                    &cursus->sors), e->x);
                _emittere(cursus, II, e->x, e->y, II, 0.009f, 0.8f);
                cursus->incidendi_mora = 0.055f;
            }
            frange;
        }
        casus LAPIS_EVENTUS_LONGE:
        {
            _sonare(cursus, SONUS_LONGE, 1.0f, e->x);
            frange;
        }
        casus LAPIS_EVENTUS_ERRAVIT:
        {
            _sonare(cursus, SONUS_ERRAVIT, 1.0f, e->x);
            frange;
        }
        casus LAPIS_EVENTUS_TRACTUS:
        {
            cursus->fulgor = 1.0f;
            _notam_morari(cursus, e->index, 0.55f, 0.0f);
            _tractum_celebrare(cursus, e->index, XIV);
            frange;
        }
        casus LAPIS_EVENTUS_LITTERA:
        {
            cursus->fulgor = 1.6f;
            _notam_morari(cursus, II, 0.42f, 0.28f);
            _notam_morari(cursus, III, 0.42f, 0.40f);
            _notam_morari(cursus, V, 0.42f, 0.52f);
            _notam_morari(cursus, VII, 0.50f, 0.64f);
            per (k = ZEPHYRUM; k < l->littera->numerus; k++)
            {
                _tractum_celebrare(cursus, k, XVIII);
            }
            frange;
        }
        ordinarius:
        {
            frange;
        }
    }
}

/* lapidem collectarum @index aperire */
interior b32
_lapidem_ponere (
    Cursus* cursus,
       i32  index)
{
    cursus->currens          = index;
    cursus->prope            = 0.0f;
    cursus->prope_celeritas  = 0.0f;
    cursus->retro            = 0.0f;
    cursus->retro_celeritas  = 0.0f;
    cursus->fulgor           = 0.0f;
    cursus->mus_visus        = FALSUM;
    memset(&cursus->manus, ZEPHYRUM, magnitudo(cursus->manus));
    particulae_purgare(cursus->particulae);
    redde lapis_ludum_incipere(&cursus->ludus, cursus->facies,
        cursus->collectae[index].runa);
}

interior b32
_collectas_parare (
    Cursus* cursus)
{
    i32 k;

    cursus->collectarum = cursus->runarum;
    per (k = ZEPHYRUM; k < cursus->runarum; k++)
    {
          Collecta* c = &cursus->collectae[k];
               i32  r = cursus->runae[k];
        KanaUnitas  u;

        c->runa               = r;
        c->littera[ZEPHYRUM]  = (character)(i8)(0xE0u | r >> XII);
        c->littera[I]         = (character)(i8)(0x80u | (r >> VI
            & 0x3Fu));
        c->littera[II]        = (character)(i8)(0x80u | (r & 0x3Fu));
        si (!kana_unitas(chorda_ex_literis(c->littera, cursus->piscina),
            ZEPHYRUM, NIHIL, &u))
        {
            redde FALSUM;
        }
        strcpy(c->sonus, u.sonus);
    }
    redde VERUM;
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

interior vacuum
_velare (
    Cursus* cursus,
       i32  proxima)
{
    si (!cursus->velatur)
    {
        cursus->velatur  = VERUM;
        cursus->proxima  = proxima;
    }
}

interior vacuum
_gradi (
    Cursus* cursus,
       f32  secundae)
{
    LapisLudus* l       = &cursus->ludus;
           b32  discta  = l->gradus == LAPIS_DISCITUR;
           i32  gradus;
           i32  k;

    /* passus parvi: elastra et particulae in quadro tardo stabiles */
    gradus = (i32)(secundae / 0.02f) + I;
    per (k = ZEPHYRUM; k < gradus; k++)
    {
        f32 t = secundae / (f32)gradus;

        _ad_metam(&cursus->prope, &cursus->prope_celeritas, 1.0f, 2.1f,
            t);
        _ad_metam(&cursus->retro, &cursus->retro_celeritas, discta
            && l->tempus > 0.35f ? 1.0f : 0.0f, 2.6f, t);
    }
    cursus->fulgor          *= (f32)exp((f64)(secundae * -2.4f));
    cursus->tergendi_mora   -= secundae;
    cursus->incidendi_mora  -= secundae;
    lapis_ludum_gradi(l, secundae);
    per (k = ZEPHYRUM; k < l->eventuum; k++)
    {
        _eventum_curare(cursus, &l->eventus[k]);
    }
    l->eventuum = ZEPHYRUM;
    particulae_gradi(cursus->particulae, secundae, NIHIL, _humus,
        NIHIL);
    si (discta && !cursus->collectae[cursus->currens].collecta
        && l->tempus > VOLATUS_MORA + VOLATUS_TEMPUS)
    {
        cursus->collectae[cursus->currens].collecta = VERUM;
        _sonare(cursus, SONUS_COLLIGIT, 1.0f, 20.0f);
    }
    si (cursus->velatur)
    {
        cursus->velum += secundae * VELI_CELERITAS;
        si (cursus->velum >= 1.0f)
        {
            cursus->velum    = 1.0f;
            cursus->velatur  = FALSUM;
            (vacuum)_lapidem_ponere(cursus, cursus->proxima);
        }
    }
    alioquin si (cursus->velum > 0.0f)
    {
        cursus->velum -= secundae * VELI_CELERITAS * 0.6f;
        cursus->velum  = cursus->velum < 0.0f ? 0.0f : cursus->velum;
    }
}


/* ==================================================
 * Oculus
 * ================================================== */

interior StatuaOculus
_oculus (
    constans Cursus* cursus,
                i32  latitudo,
                i32  altitudo)
{
    f32 ratio   = altitudo > ZEPHYRUM ? (f32)latitudo / (f32)altitudo
        : 1.0f;
    f32 longe   = LAPIS_FACIEI_Z + 0.5f * LAPIS_FACIEI_LATUS
        / PARS_FACIEI / (f32)tan((f64)(OCULI_CAMPUS * 0.5f * PI
        / 180.0f)) / (ratio < 1.0f ? ratio : 1.0f);
    Visus        procul;
    Visus        prope;
    Visus        retro;
    StatuaOculus o;
    StereometriaVector meta;
    StereometriaVector d;
    /* spiritus lenis dum procul est */
    f32 s = (f32)sin((f64)cursus->mundi * 0.5) * 0.02f;

    procul.locus  = stereometria_vector(1.9f, 1.9f, 6.6f);
    procul.meta   = stereometria_vector(0.0f, 1.25f, 0.0f);
    prope.locus   = stereometria_vector(0.0f, LAPIS_FACIEI_Y, longe);
    prope.meta    = stereometria_vector(0.0f, LAPIS_FACIEI_Y, 0.0f);
    retro.locus   = stereometria_vector(-0.55f, 1.55f + s, 4.55f
        / (ratio < 1.0f ? ratio : 1.0f));
    retro.meta    = stereometria_vector(0.0f, 1.42f, 0.0f);
    memset(&o, ZEPHYRUM, magnitudo(o));
    o.locus = stereometria_miscere(stereometria_miscere(procul.locus,
        prope.locus, cursus->prope), retro.locus, cursus->retro);
    meta    = stereometria_miscere(stereometria_miscere(procul.meta,
        prope.meta, cursus->prope), retro.meta, cursus->retro);
    d              = stereometria_subtrahere(meta, o.locus);
    o.gyrus        = (f32)atan2((f64)d.x, (f64)-d.z) * 180.0f / PI;
    o.inclinatio   = (f32)atan2((f64)-d.y, sqrt((f64)(d.x * d.x + d.z
        * d.z))) * 180.0f / PI;
    o.campus       = OCULI_CAMPUS;
    o.prope        = 0.05f;
    o.illuminatum  = VERUM;
    o.lux          = stereometria_vector(-0.62f, 0.60f, 0.72f);
    redde o;
}

interior StatuaPictrixLux
_lux (
    constans Cursus* cursus)
{
    StatuaPictrixLux l = statua_pictrix_lux_ordinaria();
    StereometriaVector d = stereometria_subtrahere(cursus->oculus.locus,
        stereometria_vector(0.0f, LAPIS_FACIEI_Y, LAPIS_FACIEI_Z));

    /* sol vespertinus humilis, silva caligine tepida */
    l.sol[ZEPHYRUM]        = 2.75f;
    l.sol[I]               = 2.20f;
    l.sol[II]              = 1.55f;
    l.caelum[ZEPHYRUM]     = 0.30f;
    l.caelum[I]            = 0.36f;
    l.caelum[II]           = 0.50f;
    l.zenith[ZEPHYRUM]     = 0.20f;
    l.zenith[I]            = 0.33f;
    l.zenith[II]           = 0.56f;
    l.horizon[ZEPHYRUM]    = 0.92f;
    l.horizon[I]           = 0.74f;
    l.horizon[II]          = 0.52f;
    l.nebula[ZEPHYRUM]     = 0.80f;
    l.nebula[I]            = 0.68f;
    l.nebula[II]           = 0.50f;
    l.nebulae_densitas     = 0.022f;
    l.nebulae_casus        = 0.10f;
    l.umbrarum_distantia   = 20.0f;
    l.tempus               = cursus->mundi;
    l.ventus[ZEPHYRUM]     = 0.05f;
    l.ventus[I]            = 0.03f;
    l.marginum_umbra       = 0.35f;
    l.acies_radius         = cursus->acies ? 0.0065f : 0.0f;
    l.acies_distantia      = stereometria_longitudo(d);
    l.acies_zona           = 0.9f;
    l.acies_transitus      = 5.0f;
    redde l;
}


/* ==================================================
 * Tituli et halones
 * ================================================== */

/* litterae albae in textura; iterum pinguntur solum cum textus aut
 * mensura mutatur */
interior b32
_titulum_parare (
                Cursus* cursus,
               Titulus* t,
    constans character* textus,
                   i32  pixela)
{
    hic_manens constans i32 ALBI[DICTUM_GENERUM] = { 0xFFFFFFu,
        0xFFFFFFu, 0xFFFFFFu, 0xFFFFFFu, 0xFFFFFFu };
        DictumForma  f;
             Dictum  d;
                i32* tabula;
                i32  k;
                i32  margo = pixela / VI + II;

    si (t->textura.ansa != ZEPHYRUM && t->textus == textus
        && t->pixela == pixela)
    {
        redde VERUM;
    }
    si (t->textura.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, t->textura);
    }
    memset(t, ZEPHYRUM, magnitudo(*t));
    memset(&f, ZEPHYRUM, magnitudo(f));
    f.fons              = &cursus->fons;
    f.fons_glossae      = &cursus->fons;
    f.pixela            = pixela;
    f.pixela_lectionis  = I;
    f.pixela_glossae    = I;
    f.pixela_soni       = I;
    f.latitudo          = 16384u;
    si (!dictum_componere(&d, chorda_ex_literis(textus, cursus->quadri),
        NIHIL, ZEPHYRUM, &f, cursus->quadri))
    {
        redde FALSUM;
    }
    t->latitudo  = d.latitudo + margo * II;
    t->altitudo  = d.altitudo + margo * II;
    tabula       = (i32*)piscina_allocare_ordinatum(cursus->quadri,
        (memoriae_index)t->latitudo * t->altitudo * magnitudo(i32),
        VIII);
    si (!tabula)
    {
        redde FALSUM;
    }
    /* album translucidum: margo litterae non obscuratur */
    per (k = ZEPHYRUM; k < t->latitudo * t->altitudo; k++)
    {
        tabula[k] = 0x00FFFFFFu;
    }
    dictum_pingere(&d, &cursus->glyphae, (i8*)tabula,
        t->latitudo, t->altitudo, (s32)margo, (s32)margo, ALBI,
        d.nudus.mensura);
    t->textura  = imagines_schirmi_imaginem(&cursus->imagines,
        "titulus", t->latitudo, t->altitudo, tabula);
    t->textus   = textus;
    t->pixela   = pixela;
    redde t->textura.ansa != ZEPHYRUM;
}

interior vacuum
_colorem (
    f32* c,
    f32  r,
    f32  g,
    f32  b,
    f32  a)
{
    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    c[III]       = a;
}

/* titulum medium in (x, y) ponere, cum umbra */
interior vacuum
_titulum_pingere (
          Cursus* cursus,
    constans Titulus* t,
              f32  x,
              f32  y,
              f32  scala,
     constans f32* color)
{
    f32 umbra[IV];
    f32 l = (f32)t->latitudo * scala;
    f32 a = (f32)t->altitudo * scala;
    f32 d = (f32)t->pixela * scala * 0.045f + 1.0f;

    si (t->textura.ansa == ZEPHYRUM || color[III] <= 0.004f)
    {
        redde;
    }
    _colorem(umbra, 0.05f, 0.04f, 0.03f, color[III] * 0.62f);
    imagines_schirmi_rectangulum(&cursus->imagines, t->textura, x - l
        * 0.5f + d * 0.6f, y - a * 0.5f + d, l, a, umbra, FALSUM);
    imagines_schirmi_rectangulum(&cursus->imagines, t->textura, x - l
        * 0.5f, y - a * 0.5f, l, a, color, FALSUM);
}

/* fundus obscurus sub titulo, medio in (x, y) */
interior vacuum
_taeniam_pingere (
              Cursus* cursus,
    constans Titulus* t,
                 f32  x,
                 f32  y,
                 f32  scala,
                 f32  vis)
{
    PictrixTextura nulla;
               f32 c[IV];
               f32 l = ((f32)t->latitudo + (f32)t->pixela) * scala;
               f32 a = (f32)t->pixela * 1.55f * scala;

    nulla.ansa = ZEPHYRUM;
    _colorem(c, 0.07f, 0.06f, 0.05f, vis);
    imagines_schirmi_rectangulum(&cursus->imagines, nulla, x - l * 0.5f,
        y - a * 0.5f, l, a, c, FALSUM);
}

/* discus lucis mollis in facie, (x, y) et radius in unitatibus */
interior vacuum
_halonem_pingere (
    Cursus* cursus,
       f32  x,
       f32  y,
       f32  radius,
       f32  r,
       f32  g,
       f32  b,
       f32  vis)
{
    f32 c[IV];
    f32 k = LAPIS_FACIEI_LATUS * LAPIS_SCALA / (f32)LAPIS_LATUS;
    f32 l = radius * 2.0f * k;
    StereometriaVector p = lapis_statuae_punctum(x - radius, y - radius,
        0.004f);

    _colorem(c, r, g, b, vis);
    imagines_schirmi_in_mundo(&cursus->imagines, cursus->halo,
        &cursus->oculus, p, stereometria_vector(l, 0.0f, 0.0f),
        stereometria_vector(0.0f, -l, 0.0f), c, VERUM);
}

interior b32
_halonem_creare (
    Cursus* cursus)
{
    i32 pixela[HALONIS_LATUS * HALONIS_LATUS];
    i32 x;
    i32 y;

    per (y = ZEPHYRUM; y < HALONIS_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < HALONIS_LATUS; x++)
        {
            f32 dx = ((f32)x + 0.5f) / (f32)HALONIS_LATUS * 2.0f - 1.0f;
            f32 dy = ((f32)y + 0.5f) / (f32)HALONIS_LATUS * 2.0f - 1.0f;
            f32 d  = 1.0f - (dx * dx + dy * dy);
            i32 v  = d > 0.0f ? (i32)(d * d * d * 255.0f) : ZEPHYRUM;

            pixela[y * HALONIS_LATUS + x] = v * 0x01010101u;
        }
    }
    cursus->halo = imagines_schirmi_imaginem(&cursus->imagines, "halo",
        HALONIS_LATUS, HALONIS_LATUS, pixela);
    redde cursus->halo.ansa != ZEPHYRUM;
}

/* lux sulcorum: alpha in rgb, quia additur */
interior vacuum
_lucem_renovare (
    Cursus* cursus)
{
             b32  mutata;
    constans i32* fons = lapis_faciei_lux(cursus->facies, &mutata);
             i32* pixela;
             i32  k;

    si (!mutata && cursus->lux.ansa != ZEPHYRUM)
    {
        redde;
    }
    pixela = (i32*)piscina_allocare_ordinatum(cursus->quadri,
        (memoriae_index)LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS
        * magnitudo(i32), VIII);
    si (!pixela)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS; k++)
    {
        pixela[k] = (fons[k] >> XXIV) * 0x01010101u;
    }
    si (cursus->lux.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, cursus->lux);
    }
    cursus->lux = imagines_schirmi_imaginem(&cursus->imagines, "lux",
        LAPIS_LUCIS_LATUS, LAPIS_LUCIS_LATUS, pixela);
}

interior vacuum
_faciem_illustrare (
    Cursus* cursus)
{
    constans LapisLudus* l     = &cursus->ludus;
                    f32  pulsus = 0.5f + 0.5f * (f32)sin(
        (f64)cursus->mundi * 3.4);
                    f32  c[IV];
                    f32  vis   = 0.10f + cursus->fulgor * 0.30f;
                    f32  x;
                    f32  y;
                    i32  k;

    si (l->gradus == LAPIS_DISCITUR)
    {
        vis += 0.06f + 0.08f * pulsus;
    }
    si (cursus->lux.ansa != ZEPHYRUM)
    {
        _colorem(c, 1.0f, 0.80f, 0.42f, vis);
        imagines_schirmi_in_mundo(&cursus->imagines, cursus->lux,
            &cursus->oculus, stereometria_vector(-0.5f
            * LAPIS_FACIEI_LATUS, LAPIS_FACIEI_Y + 0.5f
            * LAPIS_FACIEI_LATUS, LAPIS_FACIEI_Z + 0.003f),
            stereometria_vector(LAPIS_FACIEI_LATUS, 0.0f, 0.0f),
            stereometria_vector(0.0f, -LAPIS_FACIEI_LATUS, 0.0f), c,
            VERUM);
    }
    si (l->gradus == LAPIS_MUSCUS && l->baculo)
    {
        _halonem_pingere(cursus, l->baculi_x, l->baculi_y,
            LAPIS_LUDI_RADIUS * 1.6f, 0.9f, 1.0f, 0.7f, 0.30f);
    }
    /* scintilla cum cauda */
    per (k = ZEPHYRUM; l->scintilla && k < XII; k++)
    {
        f32 via  = l->scintillae_via - (f32)k * 2.6f;
        f32 finis = scalprum_tractus_longitudo(l->littera,
            l->scintillae_tractus);

        si (via < 0.0f || via > finis)
        {
            perge;
        }
        scalprum_viae_punctum(l->littera, l->scintillae_tractus, via,
            &x, &y);
        _halonem_pingere(cursus, x, y, 6.5f - 0.36f * (f32)k, 1.0f,
            0.74f, 0.34f, 0.36f - 0.028f * (f32)k);
    }
    si (l->gradus == LAPIS_DUCITUR && !l->scalprum.incidit)
    {
        /* initium pulsat; mica exigua quo eundum sit monstrat */
        f32 via  = (f32)fmod((f64)cursus->mundi * 15.0, 24.0);
        f32 a    = l->admonitio;
        f32 mica = via < 17.0f ? (1.0f - via / 17.0f) : 0.0f;

        scalprum_viae_punctum(l->littera, l->scalprum.tractus, 0.0f, &x,
            &y);
        _halonem_pingere(cursus, x, y, 8.0f + 2.5f * pulsus + 9.0f * a,
            1.0f, 0.74f, 0.34f, 0.50f + 0.25f * pulsus + 0.3f * a);
        _halonem_pingere(cursus, x, y, 3.2f, 1.0f, 0.95f, 0.8f, 1.0f);
        scalprum_viae_punctum(l->littera, l->scalprum.tractus, via, &x,
            &y);
        _halonem_pingere(cursus, x, y, 3.6f, 1.0f, 0.85f, 0.5f, mica
            * 0.8f);
    }
    si (lapis_ludi_mucro(l, &x, &y))
    {
        _halonem_pingere(cursus, x, y, 6.5f, 1.0f, 0.86f, 0.55f, 0.55f);
    }
}


/* ==================================================
 * Litterae in schirmo
 * ================================================== */

interior f32
_lenis (
    f32 t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

/* locus litterae @ordinis-tae in ordine collectarum */
interior vacuum
_collectae_locus (
    i32  ordinis,
    i32  altitudo,
    f32* x,
    f32* y)
{
    f32 gradus = (f32)altitudo * 0.072f;

    *x = gradus * (0.75f + (f32)ordinis);
    *y = (f32)altitudo - gradus * 1.35f;
}

interior vacuum
_collectas_pingere (
    Cursus* cursus,
       i32  latitudo,
       i32  altitudo)
{
    constans LapisLudus* l = &cursus->ludus;
                    f32  c[IV];
                    f32  x;
                    f32  y;
                    i32  ordinis = ZEPHYRUM;
                    i32  k;

    per (k = ZEPHYRUM; k < cursus->collectarum; k++)
    {
        Collecta* e    = &cursus->collectae[k];
             b32  volat = !e->collecta && k == cursus->currens
            && l->gradus == LAPIS_DISCITUR && l->tempus > VOLATUS_MORA;
             f32  t = 1.0f;
             f32  scala = 1.0f;

        si (!e->collecta && !volat)
        {
            perge;
        }
        si (   !_titulum_parare(cursus, &e->titulus_litterae,
                e->littera, altitudo / XX)
            || !_titulum_parare(cursus, &e->titulus_soni, e->sonus,
                altitudo / XXXVI))
        {
            perge;
        }
        _collectae_locus(ordinis++, altitudo, &x, &y);
        si (volat)
        {
            /* a facie ad ordinem, arcu */
            f32 fx;
            f32 fy;
            f32 longe;

            t = _lenis((l->tempus - VOLATUS_MORA) / VOLATUS_TEMPUS);
            si (!statua_oculus_proicere(&cursus->oculus, latitudo,
                altitudo, lapis_statuae_punctum(54.5f, 54.5f, 0.0f),
                &fx, &fy, &longe))
            {
                perge;
            }
            x      = fx + (x - fx) * t;
            y      = fy + (y - fy) * t - (f32)altitudo * 0.16f
                * (f32)sin((f64)(t * PI));
            scala  = 1.0f + 3.0f * (1.0f - t);
        }
        _colorem(c, 1.0f, 0.90f, 0.66f, volat ? _lenis(t * 4.0f)
            : 1.0f);
        _titulum_pingere(cursus, &e->titulus_litterae, x, y, scala, c);
        _colorem(c, 0.96f, 0.94f, 0.88f, volat ? _lenis(t * 3.0f
            - 2.0f) : 0.95f);
        _titulum_pingere(cursus, &e->titulus_soni, x, y
            + (f32)altitudo * 0.045f, 1.0f, c);
    }
}

/* sonus super lapidem surgit */
interior vacuum
_sonum_pingere (
    Cursus* cursus,
       i32  latitudo,
       i32  altitudo)
{
    constans LapisLudus* l = &cursus->ludus;
                    f32  t = _lenis((l->tempus - 0.55f) / 0.9f);
                    f32  c[IV];
                    f32  x;
                    f32  y;
                    f32  longe;
                    f32  r;

    si (   l->gradus != LAPIS_DISCITUR || t <= 0.0f
        || !_titulum_parare(cursus, &cursus->sonus_magnus,
            cursus->collectae[cursus->currens].sonus, altitudo / VI)
        || !statua_oculus_proicere(&cursus->oculus, latitudo, altitudo,
            stereometria_vector(0.0f, 1.9f + 0.56f * t, 0.1f), &x, &y,
            &longe))
    {
        redde;
    }
    r = (f32)altitudo * 0.26f;
    _colorem(c, 1.0f, 0.72f, 0.32f, 0.34f * t);
    imagines_schirmi_rectangulum(&cursus->imagines, cursus->halo, x - r
        * 1.5f, y - r, r * 3.0f, r * 2.0f, c, VERUM);
    _colorem(c, 1.0f, 0.95f, 0.80f, t);
    _titulum_pingere(cursus, &cursus->sonus_magnus, x, y, 0.8f + 0.2f
        * t, c);
}

interior vacuum
_monita_pingere (
    Cursus* cursus,
       i32  latitudo,
       i32  altitudo,
       f32  secundae)
{
    constans LapisLudus* l = &cursus->ludus;
                    i32  petitum;
                    f32  meta = 1.0f;
                    f32  c[IV];
                    f32  scala;

    commutatio (l->gradus)
    {
        casus LAPIS_MUSCUS:
        {
            petitum  = MONITUM_TERGE;
            meta     = lapis_faciei_nudum(cursus->facies) > 0.35f
                || cursus->prope < 0.5f ? 0.0f : 1.0f;
            frange;
        }
        casus LAPIS_MONSTRATUR:
        {
            petitum = MONITUM_SPECTA;
            frange;
        }
        casus LAPIS_DUCITUR:
        {
            petitum  = cursus->baculo ? MONITUM_DUC_BACULO
                : MONITUM_DUC;
            meta     = l->scalprum.incidit
                || l->scalprum.tractus > ZEPHYRUM ? 0.0f : 1.0f;
            frange;
        }
        ordinarius:
        {
            petitum  = cursus->baculo ? MONITUM_PERGE_BACULO
                : MONITUM_PERGE;
            meta     = l->tempus > 2.6f ? 1.0f : 0.0f;
            frange;
        }
    }
    /* monitum mutatum: vetus prius evanescit */
    si (petitum != cursus->monitum)
    {
        meta = 0.0f;
        si (cursus->moniti_vis <= 0.02f)
        {
            cursus->monitum = petitum;
        }
    }
    cursus->moniti_vis += (meta > cursus->moniti_vis ? 1.0f : -1.0f)
        * secundae * 3.0f;
    cursus->moniti_vis  = cursus->moniti_vis < 0.0f ? 0.0f
        : cursus->moniti_vis > 1.0f ? 1.0f : cursus->moniti_vis;
    si (_titulum_parare(cursus, &cursus->monita[cursus->monitum],
        TEXTUS_MONITORUM[cursus->monitum], altitudo / XXVI))
    {
        constans Titulus* t = &cursus->monita[cursus->monitum];

        scala = (f32)t->latitudo > 0.94f * (f32)latitudo
            ? 0.94f * (f32)latitudo / (f32)t->latitudo : 1.0f;
        /* taenia obscura: litterae super saxum pallidum legantur */
        _taeniam_pingere(cursus, t, (f32)latitudo * 0.5f, (f32)altitudo
            * 0.045f, scala, 0.52f * _lenis(cursus->moniti_vis));
        _colorem(c, 0.98f, 0.95f, 0.86f, _lenis(cursus->moniti_vis));
        _titulum_pingere(cursus, t, (f32)latitudo * 0.5f, (f32)altitudo
            * 0.045f, scala, c);
    }
    si (_titulum_parare(cursus, &cursus->monita[MONITUM_CLAVES],
        TEXTUS_MONITORUM[MONITUM_CLAVES], altitudo / XXXVI))
    {
        constans Titulus* t = &cursus->monita[MONITUM_CLAVES];

        _taeniam_pingere(cursus, t, (f32)latitudo - (f32)t->latitudo
            * 0.5f - (f32)altitudo * 0.015f, (f32)altitudo * 0.975f,
            1.0f, 0.42f);
        _colorem(c, 0.98f, 0.96f, 0.90f, 0.92f);
        _titulum_pingere(cursus, t, (f32)latitudo - (f32)t->latitudo
            * 0.5f - (f32)altitudo * 0.015f, (f32)altitudo * 0.975f,
            1.0f, c);
    }
}


/* ==================================================
 * Mensurae
 * ================================================== */

interior vacuum
_partem_notare (
    Cursus* cursus,
       i32  pars)
{
    s64 nunc = fenestra_tempus_ms();

    cursus->mensurae.partes[pars]  += nunc - cursus->mensurae.nota;
    cursus->mensurae.nota           = nunc;
}

interior vacuum
_quadrum_notare (
    Cursus* cursus)
{
    Mensurae* m = &cursus->mensurae;

    m->nota = fenestra_tempus_ms();
    si (m->quadrum_prius > ZEPHYRUM)
    {
        s64 intervallum = m->nota - m->quadrum_prius;

        m->intervalla  += intervallum;
        m->maximum      = intervallum > m->maximum ? intervallum
            : m->maximum;
        m->tarda       += intervallum > MORA_NOTABILIS ? I : ZEPHYRUM;
        m->numerus++;
    }
    m->quadrum_prius = m->nota;
}

interior vacuum
_machinam_notare (
    Cursus* cursus)
{
    PictrixOrdo* ordo = statua_pictrix_ordo(cursus->pro.sp);
            f64  ms   = pictrix_horologium_ms(cursus->pro.pictrix,
        HOROLOGIUM_LITTERARUM);
            i32  k;

    cursus->mensurae.machinae_litterarum += ms > 0.0 ? ms : 0.0;
    per (k = ZEPHYRUM; ordo && k < PICTRIX_ORDO_TRANSITUS_MAXIMI; k++)
    {
        ms                          = pictrix_ordo_transitus_ms(ordo,
            k);
        cursus->mensurae.machinae  += ms > 0.0 ? ms : 0.0;
    }
}

interior vacuum
_mensuras_scribere (
    constans Cursus* cursus)
{
    constans Mensurae* m = &cursus->mensurae;
                  f64  n = m->numerus > ZEPHYRUM ? (f64)m->numerus
        : 1.0;
                  i32  latitudo;
                  i32  altitudo;

    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    imprimere("mensura: %ux%u, %u frames\n"
        "  frame to frame: %.2f ms, longest %d, over %d ms: %u\n"
        "  processor, ms per frame: scene %.2f, glow and letters %.2f,"
        " present %.2f\n"
        "  graphics card, ms per frame: scene %.2f, glow and letters"
        " %.2f\n"
        "  stone tiles redrawn: %u\n",
        latitudo, altitudo, m->numerus, (f64)m->intervalla / n,
        (integer)m->maximum, (integer)MORA_NOTABILIS, m->tarda,
        (f64)m->partes[ZEPHYRUM] / n, (f64)m->partes[I] / n,
        (f64)m->partes[II] / n, m->machinae / n,
        m->machinae_litterarum / n, m->tegulae);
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
_pingere (
    Cursus* cursus,
       f32  secundae)
{
       StatuaLocatae* index = cursus->pro.index;
    StatuaPictrixLux  lux;
                 i32  latitudo;
                 i32  altitudo;
                 f32  c[IV];

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CC)))
    {
        redde;                         /* fenestra minuta */
    }
    _quadrum_notare(cursus);
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    cursus->oculus  = _oculus(cursus, latitudo, altitudo);
    lux             = _lux(cursus);
    /* facies nova tota simul sub velo; aliter pauca per quadrum */
    cursus->mensurae.tegulae += lapis_statuae_tegulas_ferre(
        &cursus->lapis, cursus->pro.sp, cursus->velum > 0.5f
        || cursus->quadra == ZEPHYRUM ? LAPIS_TEGULARUM : XII);
    statua_locatae_vacare(index);
    _locum_locare(cursus, index);
    _particulas_locare(cursus, index);
    si (statua_locatae_parare(index, cursus->pro.sp) > ZEPHYRUM)
    {
        cursus->fractum = VERUM;
    }
    statua_locatae_sphaeras_supplere(index, cursus->pro.sp);
    si (!statua_locatae_scaenam_pingere(index, cursus->pro.sp,
        &cursus->oculus, ZEPHYRUM, ZEPHYRUM, latitudo, altitudo, &lux,
        NIHIL))
    {
        cursus->fractum = VERUM;
    }
    _partem_notare(cursus, ZEPHYRUM);
    _lucem_renovare(cursus);
    pictrix_horologium_incipere(cursus->pro.pictrix,
        HOROLOGIUM_LITTERARUM);
    si (imagines_schirmi_incipere(&cursus->imagines, latitudo,
        altitudo))
    {
        PictrixTextura nulla;

        nulla.ansa = ZEPHYRUM;
        _faciem_illustrare(cursus);
        _sonum_pingere(cursus, latitudo, altitudo);
        _collectas_pingere(cursus, latitudo, altitudo);
        _monita_pingere(cursus, latitudo, altitudo, secundae);
        si (cursus->velum > 0.0f)
        {
            _colorem(c, 0.06f, 0.05f, 0.04f, _lenis(cursus->velum));
            imagines_schirmi_rectangulum(&cursus->imagines, nulla, 0.0f,
                0.0f, (f32)latitudo, (f32)altitudo, c, FALSUM);
        }
    }
    pictrix_horologium_finire(cursus->pro.pictrix,
        HOROLOGIUM_LITTERARUM);
    _partem_notare(cursus, I);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    _partem_notare(cursus, II);
    _machinam_notare(cursus);
}


/* ==================================================
 * Manus lusoris
 * ================================================== */

interior vacuum
_murem_accipere (
             Cursus* cursus,
    constans Eventus* e)
{
    si (   e->genus != EVENTUS_MUS_MOTUS
        && e->genus != EVENTUS_MUS_DEPRESSUS
        && e->genus != EVENTUS_MUS_LIBERATUS)
    {
        redde;
    }
    cursus->mus_x      = e->datum.mus.x;
    cursus->mus_y      = e->datum.mus.y;
    cursus->mus_visus  = VERUM;
    cursus->baculo     = FALSUM;
    si (e->genus == EVENTUS_MUS_DEPRESSUS && e->datum.mus.botton
        == MUS_SINISTER)
    {
        cursus->mus_pressus = VERUM;
    }
    si (e->genus == EVENTUS_MUS_LIBERATUS && e->datum.mus.botton
        == MUS_SINISTER)
    {
        cursus->mus_solutus = VERUM;
    }
}

/* mus quoque eventu in ludum it: motus celer inter quadra duo formam
 * suam servat. Oculus quadri PRIORIS, quem lusor vidit */
interior vacuum
_murem_ludo_dare (
    Cursus* cursus)
{
    b32 pressus = cursus->mus_pressus;
    b32 solutus = cursus->mus_solutus;
    i32 latitudo;
    i32 altitudo;
    f32 x;
    f32 y;

    cursus->mus_pressus  = FALSUM;
    cursus->mus_solutus  = FALSUM;
    si (pressus && cursus->ludus.gradus == LAPIS_DISCITUR
        && cursus->ludus.tempus > 1.2f)
    {
        _velare(cursus, (cursus->currens + I) % cursus->collectarum);
        redde;
    }
    fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
        &altitudo);
    si (cursus->quadra == ZEPHYRUM || !lapis_statuae_unitates(
        &cursus->oculus, latitudo, altitudo, (f32)cursus->mus_x + 0.5f,
        (f32)cursus->mus_y + 0.5f, &x, &y))
    {
        lapis_ludi_indicator_abest(&cursus->ludus);
        redde;
    }
    lapis_ludi_indicator(&cursus->ludus, x, y, pressus, solutus);
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
             Ligamina* l = &cursus->ligamina;
              Eventus  e;
     ModeramenNotitia  notitia;
    ModeramenIntentum  baculus;
                  b32  age;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        (vacuum)ligamina_eventum_accipere(l, &e);
        _murem_accipere(cursus, &e);
        si (   cursus->mus_visus && (e.genus == EVENTUS_MUS_MOTUS
            || e.genus == EVENTUS_MUS_DEPRESSUS
            || e.genus == EVENTUS_MUS_LIBERATUS))
        {
            _murem_ludo_dare(cursus);
        }
    }
    proscaenium_moderamen_colligere(&cursus->pro);
    dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
    {
        ligamina_notitiam_accipere(l, &notitia);
    }
    baculus           = ligamina_baculus(l);
    cursus->baculi_x  = ligamina_axis(l, ACTIO_SINISTRORSUM,
        ACTIO_DEXTRORSUM, baculus.dextrorsum);
    cursus->baculi_y  = ligamina_axis(l, ACTIO_SURSUM, ACTIO_DEORSUM,
        -baculus.sursum);
    cursus->tenet     = ligamina_tenta(l, ACTIO_AGE);
    si (   cursus->baculi_x * cursus->baculi_x + cursus->baculi_y
        * cursus->baculi_y > 0.0625f || cursus->tenet)
    {
        cursus->baculo = VERUM;
    }
    age = ligamina_ictum(l, ACTIO_AGE)
        && cursus->ludus.gradus == LAPIS_DISCITUR
        && cursus->ludus.tempus > 1.2f;
    si (ligamina_ictum(l, ACTIO_PROXIMUS) || age)
    {
        _velare(cursus, (cursus->currens + I) % cursus->collectarum);
    }
    si (ligamina_ictum(l, ACTIO_ITERUM))
    {
        _velare(cursus, cursus->currens);
    }
    redde !ligamina_ictum(l, ACTIO_EXI)
        && !fenestra_debet_claudere(cursus->pro.fenestra);
}


/* ==================================================
 * Principale
 * ================================================== */

interior b32
_fenestram_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "Lapis scriptus";
    configuratio.latitudo  = o->latitudo;
    configuratio.altitudo  = o->altitudo;
    configuratio.vexilla   = o->occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = PICTIONES_MAXIMAE;
    optiones.locatae                   = LOCATAE_MAXIMAE;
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
        || !_halonem_creare(cursus))
    {
        redde FALSUM;
    }
    si (!o->occulta)
    {
        /* probationes occultae moderamen lusoris non tangunt */
        (vacuum)proscaenium_moderamen_aperire(&cursus->pro,
            cursus->piscina);
        fenestra_monstrare(cursus->pro.fenestra);
        si (!o->mensura)
        {
            fenestra_focus(cursus->pro.fenestra);
        }
    }
    redde VERUM;
}

interior vacuum
_titulum_solvere (
     Cursus* cursus,
    Titulus* t)
{
    si (t->textura.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, t->textura);
        t->textura.ansa = ZEPHYRUM;
    }
}

interior vacuum
_imagines_solvere (
    Cursus* cursus)
{
    i32 k;

    si (!cursus->pro.pictrix)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < MONITA; k++)
    {
        _titulum_solvere(cursus, &cursus->monita[k]);
    }
    per (k = ZEPHYRUM; k < cursus->collectarum; k++)
    {
        _titulum_solvere(cursus,
            &cursus->collectae[k].titulus_litterae);
        _titulum_solvere(cursus, &cursus->collectae[k].titulus_soni);
    }
    _titulum_solvere(cursus, &cursus->sonus_magnus);
    si (cursus->halo.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, cursus->halo);
    }
    si (cursus->lux.ansa != ZEPHYRUM)
    {
        pictrix_texturam_solvere(cursus->pro.pictrix, cursus->lux);
    }
    imagines_schirmi_solvere(&cursus->imagines);
}

interior vacuum
_manum_fictam_agere (
    Cursus* cursus,
       f32  secundae)
{
    LapisLudus* l = &cursus->ludus;

    si (cursus->prope > 0.8f && !cursus->velatur)
    {
        lapis_manum_gradi(&cursus->manus, l, secundae);
    }
    si (l->gradus == LAPIS_DISCITUR && l->tempus > 4.5f)
    {
        _velare(cursus, (cursus->currens + I) % cursus->collectarum);
    }
}

interior vacuum
_ansa (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 ms;
    f32 secundae;

    horologium_ludi_incipere(&cursus->tempus, ZEPHYRUM);
    dum (   _iussa_curare(cursus) && !cursus->fractum
         && !horologium_ludi_finitum(&cursus->tempus))
    {
        si (!horologium_ludi_quadrum(&cursus->tempus, &ms))
        {
            fenestra_expectare_eventus(cursus->pro.fenestra,
                (Mora)horologium_ludi_mora(&cursus->tempus));
            perge;
        }
        piscina_vacare(cursus->quadri);
        secundae        = (f32)ms / 1000.0f;
        secundae        = secundae > SECUNDAE_MAXIMAE ? SECUNDAE_MAXIMAE
            : secundae;
        cursus->mundi  += secundae;
        si (o->ipse)
        {
            _manum_fictam_agere(cursus, secundae);
        }
        alioquin
        {
            lapis_ludi_baculus(&cursus->ludus, cursus->baculi_x,
                cursus->baculi_y, cursus->tenet, secundae);
        }
        _gradi(cursus, secundae);
        _sonos_curare(cursus, ms, secundae);
        _pingere(cursus, secundae);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

interior b32
_fontem_legere (
    Cursus* cursus)
{
    chorda fons = filum_legere_totum(VIA_FONTIS, cursus->piscina);

    si (   fusura_aperire(&cursus->fons, fons.datum, fons.mensura,
            ZEPHYRUM) != FUSURA_BONA
        || !glyphotheca_initiare(&cursus->glyphae, cursus->piscina,
            CDXCVI + XVI, IV * M * M))
    {
        fprintf(stderr, "lapis_scriptus: cannot read " VIA_FONTIS
            " (run from the repository root)\n");
        redde FALSUM;
    }
    redde VERUM;
}

interior integer
_agere (
               Cursus* cursus,
    constans Optiones* o)
{
    PassusFixus passus;
            i32 collectae = ZEPHYRUM;
            i32 relictae;
            i32 k;

    memset(&passus, ZEPHYRUM, magnitudo(passus));
    si (   o->fixus && (!passus_fixus_initiare(&passus,
        PASSUS_FIXUS_ORDINARIUS) || (o->capturae
        && !passus_fixus_capturas_legere(&passus, o->capturae))))
    {
        redde _usus();
    }
    horologium_ludi_initiare(&cursus->tempus, &passus, MORA_MINIMA,
        NIHIL);
    cursus->captura.basis  = o->basis;
    cursus->acies          = o->acies;
    cursus->sors           = XIX;
    si (   !_litteras_eligere(cursus, o) || !_fontem_legere(cursus)
        || !_collectas_parare(cursus))
    {
        redde I;
    }
    si (   !_scaenam_struere(cursus)
        || !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !_fenestram_parare(cursus, o)
        || !_lapidem_ponere(cursus, ZEPHYRUM))
    {
        _imagines_solvere(cursus);
        (vacuum)proscaenium_claudere(&cursus->pro);
        fprintf(stderr, "lapis_scriptus: cannot start (window, graphics"
            " card or memory)\n");
        redde I;
    }
    si (o->sine && !pictrix_ordo_transitum_ponere(statua_pictrix_ordo(
        cursus->pro.sp), o->sine, FALSUM))
    {
        fprintf(stderr, "lapis_scriptus: no pass %s\n", o->sine);
    }
    _sonum_parare(cursus, o);
    imprimere("lapis_scriptus: %s\n", DUCTUS_AUCTOR);
    _ansa(cursus, o);
    per (k = ZEPHYRUM; k < cursus->collectarum; k++)
    {
        collectae += cursus->collectae[k].collecta ? I : ZEPHYRUM;
    }
    imprimere("lapis_scriptus: finis: quadra %u litterae collectae %u"
        " errores machinae %u %s\n", cursus->quadra, collectae,
        pictrix_errores(cursus->pro.pictrix), pictrix_error_ultimus(
        cursus->pro.pictrix));
    si (o->mensura)
    {
        _mensuras_scribere(cursus);
    }
    sonus_ambiens_claudere(&cursus->sonus);
    _imagines_solvere(cursus);
    relictae = proscaenium_claudere(&cursus->pro);
    si (relictae > ZEPHYRUM)
    {
        fprintf(stderr, "lapis_scriptus: res machinae relictae: %u\n",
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

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_lapis_scriptus))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("lapis_scriptus", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    cursus->quadri   = piscina_generare_dynamicum(
        "lapis_scriptus.quadri", CCLVI * M);
    exitus           = _agere(cursus, &o);
    glyphotheca_destruere(&cursus->glyphae);
    piscina_destruere(cursus->quadri);
    piscina_destruere(piscina);
    redde exitus;
}
