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
#include "lectiones.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "scidularium_visus.h"
#include "soni_ludi.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_scidularium;

#define DIRECTORIUM          "build/scidularium"
#define MENSA_NULLA          SCIDULARII_MENSA_NULLA
#define LIBRI                SCIDULARII_LIBRI
#define TYPARIA_MAXIMA       SCIDULARII_TYPARIA
#define HOROLOGIUM           ZEPHYRUM
#define SECUNDAE_MAXIMAE     0.1f
#define PRAESENTATIO_MORA    XX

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
          Proscaenium  pro;
       HorologiumLudi  tempus;
              Captura  captura;
            SonusLudi  formae[SCIDULARII_SONI];
             SoniLudi  soni;
     BibliothecaRerum  bibliotheca;
     ScidulariumVisus  visus;
   constans character* claves;          /* ficta: una per XV quadra */
                  f32  scaenarii;       /* manus ficta: tempus */
                  i32  scaena;
                  b32  trahit;
                  i32  latitudo;        /* metae, pixela */
                  i32  altitudo;
                  i32  quadra;
                  b32  fractum;
             Mensurae  mensurae;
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
        "            [-fons_LANGUAGE PATH]\n"
        "            [-ipse] [-mensura] [-occulta] [-fixus]\n"
        "            [-apertura N] [-quadra N] [-capturae A,B]\n"
        "            [-basis PATH] [-liber 0|1|2] [-tegumentum N]\n"
        "            [-lineare] [-gyrus RADIANS] [-mensa NUMBER]\n"
        "            [-charta NUMBER]\n"
        "            [-pictura FILE]... [-tempta] [-claves KEYS]\n",
        stderr);
    fputs(
        "Ring binders with word cards. Drag a page, roll the\n"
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
        "-res", "-capturae", "-basis", "-claves"
    };
     constans character** metae[IV];
                integer   latitudo;
                integer   altitudo;
                    i32   k;

    metae[ZEPHYRUM]  = &o->res;
    metae[I]         = &o->capturae;
    metae[II]        = &o->basis;
    metae[III]       = &o->claves;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        si (strcmp(titulus, TEXTUS[k]) == ZEPHYRUM)
        {
            *metae[k] = valor;
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; k < LIBRI; k++)
    {
        si (   strncmp(titulus, "-fons_", VI) == ZEPHYRUM
            && strcmp(titulus + VI, SCIDULARII_LINGUAE[k].lingua)
                == ZEPHYRUM)
        {
            o->fontes[k] = valor;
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
        redde o->charta <= SCIDULARII_CHARTAE + I;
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
 * Iussa
 * ================================================== */

interior vacuum
_sonare (
              vacuum* contextus,
    ScidulariumSonus  sonus,
                 f32  lucrum,
                 f32  positio)
{
    Cursus* cursus = (Cursus*)contextus;

    soni_ludi_sonare(&cursus->soni, (i32)sonus, lucrum, positio);
}

/* FALSUM: exeundum */
interior b32
_iussa_curare (
    Cursus* cursus)
{
             Eventus e;
    ModeramenNotitia notitia;
                 i32 latitudo;
                 i32 altitudo;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        fenestra_obtinere_magnitudinem(cursus->pro.fenestra, &latitudo,
            &altitudo);
        scidularium_visum_eventum(&cursus->visus, &e, latitudo,
            altitudo);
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
            scidularium_visum_eventum(&cursus->visus, &e, I, I);
        }
    }
    proscaenium_moderamen_colligere(&cursus->pro);
    dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
    {
        scidularium_visum_notitiam(&cursus->visus, &notitia);
    }
    redde !cursus->visus.exeundum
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
           ScidulariumVisusLiber* s =
               cursus->visus.libri[cursus->visus.activus];
    StereometriaMatrix m = scidularium_scidulae_mundus(&s->liber,
        s->pictus.latus, locus);
                   f32 x = 0.0f;
                   f32 y = 0.0f;

    si (scidularium_proicere(&cursus->visus.oculus, stereometria_vector(
        m.e[XII], m.e[XIII], m.e[XIV]), cursus->latitudo,
        cursus->altitudo, &x, &y))
    {
        scidularium_visum_murem_ponere(&cursus->visus,
            x / (f32)cursus->latitudo, y / (f32)cursus->altitudo);
    }
    si (scidularium_visum_locus(&cursus->visus) != locus)
    {
        fprintf(stderr, "scidularium: locus %u premitur, %u legitur\n",
            locus, scidularium_visum_locus(&cursus->visus));
        cursus->fractum = VERUM;
    }
    scidularium_visum_murem_premere(&cursus->visus);
    scidularium_visum_murem_solvere(&cursus->visus);
}

interior vacuum
_fictam_agere (
            Cursus* cursus,
    constans Ficta* f)
{
    ScidulariumVisusLiber* s =
        cursus->visus.libri[cursus->visus.activus];
            i32 a = s->liber.apertura;
            i32 locus = (f->codex < IV ? a * II - I : a * II) * IV
                + f->codex % IV;

    commutatio (f->genus)
    {
        casus FICTA_PROXIMA:
        casus FICTA_PRIOR:
        {
            scidularium_visum_actionem(&cursus->visus, f->genus
                == FICTA_PROXIMA ? SCIDULARII_ACTIO_PROXIMA
                : SCIDULARII_ACTIO_PRIOR);
            frange;
        }
        casus FICTA_TRAHE:
        {
            /* ut mus: in ora folii premitur, deinde trahitur */
            cursus->trahit = VERUM;
            scidularium_visum_murem_ponere(&cursus->visus, 0.84f,
                0.70f);
            scidularium_visum_murem_premere(&cursus->visus);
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
            scidularium_visum_actionem(&cursus->visus,
                SCIDULARII_ACTIO_AGE);
            frange;
        }
        casus FICTA_VARIA:
        {
            scidularium_visum_actionem(&cursus->visus,
                SCIDULARII_ACTIO_VARIA);
            frange;
        }
        casus FICTA_REPONE:
        {
            scidularium_visum_actionem(&cursus->visus,
                SCIDULARII_ACTIO_RETRO);
            frange;
        }
        casus FICTA_LIBER:
        {
            scidularium_visum_actionem(&cursus->visus,
                SCIDULARII_ACTIO_LIBER);
            frange;
        }
        ordinarius:
        {
            cursus->scaena     = ZEPHYRUM;
            cursus->scaenarii  = -1.0f;
            per (a = ZEPHYRUM; a < LIBRI; a++)
            {
                cursus->visus.libri[a]->apertura = ZEPHYRUM;
            }
            liber_claudere(&s->liber);
            frange;
        }
    }
}

interior f32
_lenis (
    f32 t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

interior vacuum
_manum_fictam_gradi (
    Cursus* cursus,
       f32  secundae)
{
    f32 t;

    cursus->scaenarii  += secundae;
    si (   cursus->scaena < (i32)(magnitudo(FICTAE)
        / magnitudo(FICTAE[ZEPHYRUM])) && cursus->scaenarii
        >= FICTAE[cursus->scaena].tempus)
    {
        cursus->scaena++;
        _fictam_agere(cursus, &FICTAE[cursus->scaena - I]);
    }
    si (cursus->trahit)
    {
        t = (cursus->scaenarii - FICTAE[cursus->scaena - I].tempus)
            / 2.0f;
        /* it, haesitat, pergit */
        scidularium_visum_murem_ponere(&cursus->visus, 0.84f
            - 0.36f * _lenis(t * 1.8f) - 0.30f
            * _lenis(t * 2.4f - 1.4f), 0.70f);
        si (t >= 1.0f)
        {
            cursus->trahit = FALSUM;
            scidularium_visum_murem_solvere(&cursus->visus);
        }
    }
    cursus->visus.axis_x =
        0.75f * (f32)sin((f64)cursus->visus.mundi * 1.5);
    cursus->visus.axis_y =
        0.45f * (f32)cos((f64)cursus->visus.mundi * 1.1);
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
    Mensurae* m = &cursus->mensurae;
         s64  nunc;
         f64  ms;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(XX, XVI,
        XIV)))
    {
        redde;
    }
    pictrix_horologium_incipere(cursus->pro.pictrix, HOROLOGIUM);
    scidularium_visum_pingere(&cursus->visus, secundae);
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
_visum_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    ScidulariumVisusOptiones v;

    memset(&v, ZEPHYRUM, magnitudo(v));
    v.pictrix      = cursus->pro.pictrix;
    v.bibliotheca  = &cursus->bibliotheca;
    v.sonare       = _sonare;
    v.contextus    = cursus;
    v.picturarum   = o->picturarum;
    v.mensa        = o->mensa;
    v.tegumentum   = o->tegumentum;
    v.charta       = o->charta;
    v.gyrus        = o->gyrus;
    v.lineare      = o->lineare;
    v.tempta       = o->tempta;
    v.ipse         = o->ipse;
    memcpy(v.fontes, o->fontes, magnitudo(v.fontes));
    memcpy(v.picturae, o->picturae, magnitudo(v.picturae));
    si (!scidularium_visum_creare(&cursus->visus, &v, cursus->piscina))
    {
        redde FALSUM;
    }
    dum (scidularium_visum_parare(&cursus->visus))
    {
    }
    redde !cursus->visus.fractum;
}

interior b32
_fenestram_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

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
    si (   !proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
            &configuratio)
        || !proscaenium_pictricem_aperire(&cursus->pro, cursus->piscina,
            &optiones)
        || !_visum_parare(cursus, o))
    {
        redde FALSUM;
    }
    cursus->claves = o->claves;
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
_ansa (
               Cursus* cursus,
    constans Optiones* o)
{
    s64 ms;
    f32 secundae;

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
        cursus->mensurae.quadri_initium  = fenestra_tempus_ms();
        secundae                         = (f32)ms / 1000.0f;
        secundae = secundae > SECUNDAE_MAXIMAE ? SECUNDAE_MAXIMAE
            : secundae;
        pictrix_magnitudo(cursus->pro.pictrix, &cursus->latitudo,
            &cursus->altitudo);
        si (   cursus->latitudo == ZEPHYRUM || cursus->altitudo
            == ZEPHYRUM)
        {
            cursus->latitudo = o->latitudo;
            cursus->altitudo = o->altitudo;
        }
        si (o->ipse)
        {
            _manum_fictam_gradi(cursus, secundae);
        }
        scidularium_visum_agere(&cursus->visus, secundae,
            cursus->latitudo, cursus->altitudo);
        cursus->fractum = cursus->fractum || cursus->visus.fractum;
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
    (vacuum)bibliotheca_rerum_aperire(&cursus->bibliotheca, o->res,
        lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
    si (!cursus->bibliotheca.adest)
    {
        fprintf(stderr, "scidularium: no asset folder, the cards stay"
            " without pictures (-res DIR)\n");
    }
    si (   !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !_fenestram_parare(cursus, o))
    {
        fprintf(stderr, "scidularium: cannot start (window, graphics"
            " card or memory): %s\n", cursus->pro.pictrix
            ? pictrix_error_ultimus(cursus->pro.pictrix) : "");
        scidularium_visum_solvere(&cursus->visus);
        (vacuum)proscaenium_claudere(&cursus->pro);
        redde I;
    }
    scidularium_visum_librum_ponere(&cursus->visus, o->liber);
    si (o->apertura > ZEPHYRUM)
    {
        scidularium_visum_aperturam_ponere(&cursus->visus, o->apertura
            - I);
    }
    si (!o->tacitus)
    {
        per (k = ZEPHYRUM; k < SCIDULARII_SONI; k++)
        {
            cursus->formae[k].titulus
                = SCIDULARII_SONORUM_FORMAE[k].titulus;
            cursus->formae[k].lucrum
                = SCIDULARII_SONORUM_FORMAE[k].lucrum;
            cursus->formae[k].parametra
                = SCIDULARII_SONORUM_FORMAE[k].parametra;
        }
        (vacuum)soni_ludi_aperire(&cursus->soni, "scidularium",
            cursus->formae, SCIDULARII_SONI, NIHIL, NIHIL,
            cursus->piscina);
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
    scidularium_visum_solvere(&cursus->visus);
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
    cursus->piscina  = piscina;
    exitus           = _agere(cursus, &o);
    scidularium_visum_destruere(&cursus->visus);
    piscina_destruere(piscina);
    redde exitus;
}
