/* tools/scansor.c - bin/scansor: scansio in scaena parva, SINE
 * AMBULATORE
 *
 * Demonstratio trium modulorum (Ginger Ale):
 *   scansio_ansae     ansae ex triangulis lectae, non positae
 *   membrum_flexum    bracchia et crura ad loca vera flexa
 *   scansio           corpus quod inter ea pendet
 * Rupes una aspera (ubique prehenditur) et domus una (tectorium leve:
 * limina, trabes, subgrunda sola tenent). Eaedem leges utrique.
 *
 * Usus: bin/scansor (-usus). Claves in fenestra scriptae sunt.
 */

/* <aedilis obiectum="build/fabrica/provenientia/scansor.c"/> */

#include "latina.h"
#include "captura.h"
#include "chorda.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "horologium_ludi.h"
#include "ligamina.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "scansio.h"
#include "scansor_figura.h"
#include "statua_glb.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_scansor;

#define DIRECTORIUM           "build/scansor"
#define TABULAE_LATITUDO      320u
#define TABULAE_ALTITUDO      180u
#define PICTIONES_MAXIMAE     8192u
#define LOCATAE_MAXIMAE       64u
#define GRADUS_PER_SECUNDAM   C
#define GRADUS_SECUNDAE       (1.0f / (f32)GRADUS_PER_SECUNDAM)
#define GRADUS_PER_QUADRUM    X
#define MATERIAE_MAXIMAE      XXXII
#define FORMAE_MAXIMAE        XXIV
#define ANSAE_PROPINQUAE      14.0f

#define VECTOR(x, y, z)       stereometria_vector((x), (y), (z))

nomen enumeratio {
    ACTIO_SALIT = ZEPHYRUM,
    ACTIO_DIMITTIT,
    ACTIO_RESILIT,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_MUTAT,
    ACTIO_ITERUM,
    ACTIO_ANSAE,
    ACTIO_OCULUS_SINISTRORSUM,
    ACTIO_OCULUS_DEXTRORSUM,
    ACTIO_EXI,
    ACTIONES
} Actio;

hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_SALIT, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_SALIT, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_DIMITTIT, LIGAMEN_RUNA, 'c' },
    { ACTIO_DIMITTIT, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { ACTIO_RESILIT, LIGAMEN_RUNA, 'e' },
    { ACTIO_RESILIT, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_MUTAT, LIGAMEN_RUNA, 't' },
    { ACTIO_MUTAT, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { ACTIO_ANSAE, LIGAMEN_RUNA, 'h' },
    { ACTIO_OCULUS_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_OCULUS_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

/* partes corporis; cuiusque axis -y secundum os, frons +z */
nomen enumeratio {
    PARS_TRUNCUS = ZEPHYRUM,
    PARS_CAPUT,
    PARS_BRACCHIUM,
    PARS_ANTEBRACCHIUM,
    PARS_MANUS,
    PARS_FEMUR,
    PARS_TIBIA,
    PARS_PES,
    PARTES
} Pars;

/* fabula: iussa per tempora, ut cursus sine homine idem sit */
nomen structura {
    f32 secundae;
    f32 dextrorsum;
    f32 sursum;
    b32 salit;
    b32 dimittit;
    b32 resilit;
} Fabula;

hic_manens constans Fabula FABULA_SAXI[] = {
    { 0.4f, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 4.2f, 0.0f, 1.0f, FALSUM, FALSUM, FALSUM },
    { 1.8f, 0.7f, 0.7f, FALSUM, FALSUM, FALSUM },
    { 1.9f, 0.0f, -1.0f, FALSUM, FALSUM, FALSUM },
    { 0.5f, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 0.8f, 0.0f, 1.0f, VERUM, FALSUM, FALSUM },
    { 14.0f, 0.2f, 1.0f, FALSUM, FALSUM, FALSUM }
};
hic_manens constans Fabula FABULA_DOMUS[] = {
    { 0.4f, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 5.4f, 0.0f, 1.0f, FALSUM, FALSUM, FALSUM },
    { 0.6f, 1.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 0.8f, 0.0f, 1.0f, FALSUM, FALSUM, FALSUM },
    { 0.6f, -1.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    /* retro ultra marginem, pendet, iterum ascendit */
    { 3.2f, 0.0f, -1.0f, FALSUM, FALSUM, FALSUM },
    { 1.0f, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 14.0f, 0.0f, 1.0f, FALSUM, FALSUM, FALSUM }
};
/* circum angulum, trans angiportum, in angulum interiorem, ad summum */
hic_manens constans Fabula FABULA_CURSUS[] = {
    { 0.4f, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 2.4f, 0.0f, 1.0f, FALSUM, FALSUM, FALSUM },
    { 4.4f, 1.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 0.3f, 0.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 1.4f, 0.0f, 0.0f, FALSUM, FALSUM, VERUM },
    { 3.6f, -1.0f, 0.0f, FALSUM, FALSUM, FALSUM },
    { 1.2f, 0.0f, -1.0f, FALSUM, FALSUM, FALSUM },
    { 14.0f, 0.0f, 1.0f, FALSUM, FALSUM, FALSUM }
};

nomen structura {
    constans character* capturae;
    constans character* basis;
                   i32  pellicula;     /* quadrum quodque N scribitur */
                   i32  latitudo;
                   i32  altitudo;
                   i32  quadra;
                   b32  occulta;
                   b32  fixus;
                   b32  fabula;
                   b32  ansae;
                   b32  cursus;
                   b32  domus;
                   b32  libera;        /* formae ubique prehensibiles */
    constans character* formae[FORMAE_MAXIMAE];
                   i32  formarum;
                   f32  latus;         /* oculus: gradus a latere */
    constans character* figura;        /* GLB; NIHIL = figura vicaria */
                   f32  initium[V];    /* X Y Z pectoris, facies X Z */
} Optiones;

nomen structura {
        constans Statua* statua;
     StereometriaMatrix* matrices;
} Forma;

nomen structura {
              Piscina* piscina;
              Piscina* quadri;
          Proscaenium  pro;
             Ligamina  ligamina;
       HorologiumLudi  tempus;
          GradusAequi  gradus;
              Captura  captura;
      TabulaPixelorum* scriptura;
                Forma  scaena;
                Forma  alienae[FORMAE_MAXIMAE];
                  i32  alienarum;
   StereometriaVector  initium;
   StereometriaVector  initii_foras;
                Forma  notae;          /* ansae monstratae */
                Forma  partes[PARTES];
        ScansorFigura  figura;         /* si statua non NIHIL */
                Forma  figurae_forma;
                  b32* figurae_celata;   /* nodi qui non pinguntur */
        ScansioFacies* facies;
              Scansor  scansor;
         ScansorIussa  iussa;
                  b32  domus;
                  b32  ansae_visae;
                  b32  fabula;
                  f32  fabulae_tempus;
                  s32  fabulae_versus;
                  b32  cursus;
                  f32  facies_gyrus;   /* oculus corpus sequitur */
                  f32  latus_gyrus;
                  f32  procul;
                  i32  situs;
   StereometriaVector  oculi_scopus;
                  f32  gyrus;
                  f32  gyri_celeritas;
                  i32  quadra;
                  f32  altum;          /* pectus altissimum */
                  f32  lapsus;         /* quantum membrum tenens
                                        * motum sit, maximum */
                  f32 defectus;       /* quantum manus ab ansa absit */
                  b32 fractum;
} Cursus;


/* ==================================================
 * Optiones
 * ================================================== */

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: scansor [-domus] [-fabula] [-cursus] [-ansae]\n"
        "               [-magnitudo WxH] [-occulta] [-fixus]\n"
        "               [-quadra N] [-capturae A,B] [-pellicula N]\n"
        "               [-basis PATH]\n"
        "               [-forma MODEL.glb ... -initium X,Y,Z,FX,FZ\n"
        "               [-libera]] [-latus DEGREES]\n"
        "               [-figura MODEL.glb]\n"
        "Climbing on a rough cliff and on a house wall. Hands and\n"
        "feet hold real places found in the shapes.\n"
        "-domus starts at the house, -fabula plays a set climb,\n"
        "-cursus plays a run round a corner and across an alley,\n"
        "-ansae shows every hold, -pellicula N writes every Nth\n"
        "frame as a picture. -fixus gives the same frames twice.\n"
        "-forma climbs other models instead: -initium is the chest\n"
        "and the way the wall faces (scansio_iudicare -optimi\n"
        "lists good places), -libera makes them rock.\n");
    redde II;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;
    integer latitudo;
    integer altitudo;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->basis     = DIRECTORIUM "/quadrum";
    o->latitudo  = 1280u;
    o->altitudo  = 720u;
    per (k = I; k < argc; k++)
    {
        constans character* t = argv[k];
        constans character* v = k + I < argc ? argv[k + I] : "";

        si (strcmp(t, "-occulta") == ZEPHYRUM)
        {
            o->occulta = VERUM;
        }
        alioquin si (strcmp(t, "-fixus") == ZEPHYRUM)
        {
            o->fixus = VERUM;
        }
        alioquin si (strcmp(t, "-fabula") == ZEPHYRUM)
        {
            o->fabula = VERUM;
        }
        alioquin si (strcmp(t, "-ansae") == ZEPHYRUM)
        {
            o->ansae = VERUM;
        }
        alioquin si (strcmp(t, "-cursus") == ZEPHYRUM)
        {
            o->cursus  = VERUM;
            o->domus   = VERUM;
            o->fabula  = VERUM;
        }
        alioquin si (strcmp(t, "-figura") == ZEPHYRUM && *v)
        {
            o->figura = v;
            k++;
        }
        alioquin si (strcmp(t, "-latus") == ZEPHYRUM && atoi(v))
        {
            o->latus = (f32)atoi(v);
            k++;
        }
        alioquin si (strcmp(t, "-libera") == ZEPHYRUM)
        {
            o->libera = VERUM;
        }
        alioquin si (   strcmp(t, "-forma") == ZEPHYRUM && *v
                     && o->formarum < FORMAE_MAXIMAE)
        {
            o->formae[o->formarum++] = v;
            k++;
        }
        alioquin si (   strcmp(t, "-initium") == ZEPHYRUM
                     && sscanf(v, "%f,%f,%f,%f,%f",
                        &o->initium[ZEPHYRUM], &o->initium[I],
                        &o->initium[II], &o->initium[III],
                        &o->initium[IV]) == V)
        {
            k++;
        }
        alioquin si (strcmp(t, "-domus") == ZEPHYRUM)
        {
            o->domus = VERUM;
        }
        alioquin si (strcmp(t, "-capturae") == ZEPHYRUM && *v)
        {
            o->capturae = v;
            k++;
        }
        alioquin si (strcmp(t, "-basis") == ZEPHYRUM && *v)
        {
            o->basis = v;
            k++;
        }
        alioquin si (   strcmp(t, "-pellicula") == ZEPHYRUM && atoi(v)
                     > ZEPHYRUM)
        {
            o->pellicula = (i32)atoi(v);
            k++;
        }
        alioquin si (   strcmp(t, "-quadra") == ZEPHYRUM && atoi(v)
                     > ZEPHYRUM)
        {
            o->quadra = (i32)atoi(v);
            k++;
        }
        alioquin si (   strcmp(t, "-magnitudo") == ZEPHYRUM
                     && sscanf(v, "%dx%d", &latitudo, &altitudo) == II
                     && latitudo >= 160 && altitudo >= 90
                     && latitudo <= 7680 && altitudo <= 4320)
        {
            o->latitudo = (i32)latitudo;
            o->altitudo = (i32)altitudo;
            k++;
        }
        alioquin
        {
            fprintf(stderr, "scansor: %s ?\n", t);
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Scaena
 * ================================================== */

interior b32
_formam_finire (
           Piscina* piscina,
    StatuaStructor* s,
             Forma* forma)
{
    forma->statua = statua_structor_finire(s);
    si (!forma->statua)
    {
        redde FALSUM;
    }
    forma->matrices = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)forma->statua->nodorum
        * magnitudo(StereometriaMatrix), VIII);
    si (!forma->matrices)
    {
        redde FALSUM;
    }
    statua_positura(forma->statua, -I, 0.0f, forma->matrices);
    redde VERUM;
}

interior f32
_sors_cellae (
    s32 x,
    s32 y,
    s32 semen)
{
    i32 h = (i32)x * 374761393u + (i32)y * 668265263u + (i32)semen
        * 2246822519u;

    h = (h ^ (h >> XIII)) * 1274126177u;
    h ^= h >> XVI;
    redde (f32)(h & 0xffffu) / 65535.0f;
}

interior f32
_strepitus (
    f32 x,
    f32 y,
    s32 semen)
{
    s32 a = (s32)floor((f64)x);
    s32 b = (s32)floor((f64)y);
    f32 u = x - (f32)a;
    f32 w = y - (f32)b;

    u = u * u * (3.0f - 2.0f * u);
    w = w * w * (3.0f - 2.0f * w);
    redde (_sors_cellae(a, b, semen) * (1.0f - u)
        + _sors_cellae(a + I, b, semen) * u) * (1.0f - w)
        + (_sors_cellae(a, b + I, semen) * (1.0f - u)
        + _sors_cellae(a + I, b + I, semen) * u) * w;
}

#define RUPIS_COLUMNAE   XXVIII
#define RUPIS_ORDINES    XXX
#define RUPIS_CELLA      0.32f
#define RUPIS_X          (-10.5f)

/* crepidines saxi: planum inclinatum, tumores, strata exesa */
interior StereometriaVector
_punctum_rupis (
    i32 columna,
    i32 ordo)
{
    f32 x = RUPIS_X + (f32)columna * RUPIS_CELLA;
    f32 y = (f32)ordo * RUPIS_CELLA;
    f32 stratum = y / 1.25f + 0.9f * _strepitus(x * 0.45f, y * 0.2f,
        III);
    f32 z = -0.13f * y;

    stratum  -= (f32)floor((f64)stratum);
    z        += 1.5f * (_strepitus(x * 0.33f, y * 0.28f, I) - 0.5f);
    /* summum strati eminet, deinde subito recedit */
    z        += 0.42f * stratum;
    z        += 0.22f * (_sors_cellae((s32)columna, (s32)ordo, VII)
        - 0.5f);
    x        += 0.16f * (_sors_cellae((s32)columna, (s32)ordo, VIII)
        - 0.5f);
    y        += ordo > ZEPHYRUM && ordo < RUPIS_ORDINES ? 0.16f
        * (_sors_cellae((s32)columna, (s32)ordo, IX) - 0.5f) : 0.0f;
    redde VECTOR(x, y, z);
}

interior vacuum
_quadrangulum (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
    StereometriaVector  intus)
{
    statua_structor_triangulum(s, materia, a, b, c, intus, NIHIL);
    statua_structor_triangulum(s, materia, a, c, d, intus, NIHIL);
}

interior vacuum
_rupem_struere (
    StatuaStructor* s,
      constans s32* saxa,
               s32  herba)
{
    StereometriaVector intus = VECTOR(-6.0f, 4.0f, -40.0f);
                   i32 a;
                   i32 b;

    per (a = ZEPHYRUM; a < RUPIS_COLUMNAE; a++)
    {
        StereometriaVector p = _punctum_rupis(a, RUPIS_ORDINES);
        StereometriaVector q = _punctum_rupis(a + I, RUPIS_ORDINES);

        per (b = ZEPHYRUM; b < RUPIS_ORDINES; b++)
        {
            s32 m = saxa[(i32)(_strepitus((f32)a * 0.4f, (f32)b * 0.9f,
                XI) * 2.99f)];

            _quadrangulum(s, m, _punctum_rupis(a, b),
                _punctum_rupis(a + I, b), _punctum_rupis(a + I, b + I),
                _punctum_rupis(a, b + I), intus);
        }
        _quadrangulum(s, herba, p, q, VECTOR(q.x, q.y + 0.25f, -9.0f),
            VECTOR(p.x, p.y + 0.25f, -9.0f), VECTOR(p.x, -9.0f, -5.0f));
    }
}

interior vacuum
_capsam (
    StatuaStructor* s,
               s32  materia,
               f32  x,
               f32  y,
               f32  z,
               f32  latitudo,
               f32  altitudo,
               f32  profunditas)
{
    statua_structor_capsa(s, materia, VECTOR(x, y, z), VECTOR(latitudo,
        altitudo, profunditas));
}

interior vacuum
_fenestram_domus (
    StatuaStructor* s,
               s32  lignum,
               s32  vitrum,
               s32  color,
               f32  x,
               f32  y)
{
    _capsam(s, vitrum, x, y, 0.0f, 0.9f, 1.05f, 0.06f);
    _capsam(s, lignum, x, y - 0.12f, 0.08f, 1.4f, 0.12f, 0.36f);
    _capsam(s, lignum, x, y + 1.05f, 0.04f, 1.2f, 0.12f, 0.2f);
    _capsam(s, lignum, x, y, 0.03f, 0.06f, 1.05f, 0.08f);
    _capsam(s, color, x - 0.66f, y + 0.02f, 0.03f, 0.34f, 1.0f, 0.06f);
    _capsam(s, color, x + 0.66f, y + 0.02f, 0.03f, 0.34f, 1.0f, 0.06f);
}

/* frons in z 0; tectum ad +z super eam eminet */
interior vacuum
_domum_struere (
    StatuaStructor* s)
{
    s32 tectorium = statua_structor_materia(s, 226.0f, 208.0f, 172.0f,
        FALSUM);
    s32 saxum = statua_structor_materia(s, 150.0f, 142.0f, 128.0f,
        FALSUM);
    s32 lignum = statua_structor_materia(s, 112.0f, 76.0f, 48.0f,
        FALSUM);
    s32 vitrum = statua_structor_materia(s, 62.0f, 84.0f, 104.0f,
        FALSUM);
    s32 color = statua_structor_materia(s, 86.0f, 126.0f, 104.0f,
        FALSUM);
    s32 tegulae = statua_structor_materia(s, 182.0f, 92.0f, 62.0f,
        FALSUM);
    StereometriaVector medium = VECTOR(5.0f, 6.6f, -2.0f);
    StereometriaVector p[VI];
                   i32 k;

    _capsam(s, tectorium, 5.0f, 0.0f, -2.0f, 8.0f, 6.3f, 4.0f);
    _capsam(s, saxum, 5.0f, 0.0f, -1.98f, 8.1f, 0.7f, 4.08f);
    _capsam(s, lignum, 5.0f, 3.25f, -2.0f, 8.36f, 0.2f, 4.36f);
    per (k = ZEPHYRUM; k < V; k++)
    {
        /* capita trabium sub tecto */
        _capsam(s, lignum, 1.6f + 1.7f * (f32)k, 5.98f, 0.2f, 0.18f,
            0.18f, 0.5f);
    }
    _capsam(s, lignum, 5.0f, 0.0f, 0.02f, 1.1f, 2.2f, 0.12f);
    _capsam(s, lignum, 5.0f, 2.2f, 0.1f, 1.6f, 0.14f, 0.42f);
    _fenestram_domus(s, lignum, vitrum, color, 2.6f, 1.55f);
    _fenestram_domus(s, lignum, vitrum, color, 7.4f, 1.55f);
    _fenestram_domus(s, lignum, vitrum, color, 2.4f, 4.4f);
    _fenestram_domus(s, lignum, vitrum, color, 5.0f, 4.4f);
    _fenestram_domus(s, lignum, vitrum, color, 7.6f, 4.4f);
    /* vicina: planum tectum, ala angulum interiorem facit */
    _capsam(s, saxum, 14.2f, 0.0f, -3.0f, 4.6f, 5.2f, 6.0f);
    _capsam(s, saxum, 11.4f, 0.0f, -5.0f, 1.4f, 5.2f, 2.0f);
    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 y = 1.55f + 1.35f * (f32)k;

        _capsam(s, lignum, 14.2f, y, -3.0f, 4.9f, 0.16f, 6.3f);
        _capsam(s, lignum, 11.4f, y, -5.0f, 1.7f, 0.16f, 2.3f);
    }
    _capsam(s, tegulae, 14.2f, 5.2f, -3.0f, 5.0f, 0.2f, 6.4f);
    _capsam(s, tegulae, 11.4f, 5.2f, -5.0f, 1.8f, 0.2f, 2.4f);
    /* tectum: prisma triangulum, margine crasso */
    p[ZEPHYRUM]  = VECTOR(0.6f, 6.28f, 0.62f);
    p[I]         = VECTOR(9.4f, 6.28f, 0.62f);
    p[II]        = VECTOR(9.4f, 7.9f, -2.0f);
    p[III]       = VECTOR(0.6f, 7.9f, -2.0f);
    p[IV]        = VECTOR(0.6f, 6.28f, -4.62f);
    p[V]         = VECTOR(9.4f, 6.28f, -4.62f);
    _quadrangulum(s, tegulae, p[0], p[I], p[II], p[III], medium);
    _quadrangulum(s, tegulae, p[III], p[II], p[V], p[IV], medium);
    statua_structor_triangulum(s, tectorium, p[0], p[III], p[IV],
        medium, NIHIL);
    statua_structor_triangulum(s, tectorium, p[I], p[II], p[V], medium,
        NIHIL);
    per (k = ZEPHYRUM; k < II; k++)
    {
        StereometriaVector a = p[k ? IV : ZEPHYRUM];
        StereometriaVector b = p[k ? V : I];
        StereometriaVector c = VECTOR(b.x, b.y - 0.16f, b.z);
        StereometriaVector d = VECTOR(a.x, a.y - 0.16f, a.z);

        _quadrangulum(s, lignum, a, b, c, d, medium);
    }
    _quadrangulum(s, lignum, VECTOR(0.6f, 6.12f, 0.62f), VECTOR(9.4f,
        6.12f, 0.62f), VECTOR(9.4f, 6.12f, -4.62f), VECTOR(0.6f, 6.12f,
        -4.62f), medium);
}

interior b32
_formas_onerare (
               Cursus* cursus,
    constans Optiones* o)
{
    constans Statua* statuae[FORMAE_MAXIMAE];
       constans b32* liberae[FORMAE_MAXIMAE];
                i32  k;
                i32  m;

    per (k = ZEPHYRUM; k < o->formarum; k++)
    {
                Forma* forma = &cursus->alienae[k];
        StatuaFructus  fructus = statua_glb_legere(filum_legere_totum(
            o->formae[k], cursus->piscina), cursus->piscina);
                  b32* l;

        si (!fructus.successus)
        {
            fprintf(stderr, "scansor: %s ?\n", o->formae[k]);
            redde FALSUM;
        }
        forma->statua    = fructus.statua;
        forma->matrices  = (StereometriaMatrix*)
            piscina_allocare_ordinatum(cursus->piscina,
            (memoriae_index)forma->statua->nodorum
            * magnitudo(StereometriaMatrix), VIII);
        l = (b32*)piscina_allocare(cursus->piscina, (memoriae_index)(
            forma->statua->materiarum + I) * magnitudo(b32));
        si (!forma->matrices || !l)
        {
            redde FALSUM;
        }
        per (m = ZEPHYRUM; m <= forma->statua->materiarum; m++)
        {
            l[m] = o->libera;
        }
        statua_positura(forma->statua, -I, 0.0f, forma->matrices);
        statuae[k] = forma->statua;
        liberae[k] = l;
    }
    cursus->alienarum = o->formarum;
    cursus->facies = scansio_facies_ex_statuis(statuae, liberae,
        o->formarum, cursus->piscina);
    redde cursus->facies != NIHIL;
}

/* figura domus loco vicariae; baculum in manu dextra non fertur */
interior b32
_figuram_onerare (
                Cursus* cursus,
    constans character* via)
{
    StatuaFructus fructus = statua_glb_legere(filum_legere_totum(via,
        cursus->piscina), cursus->piscina);
            Forma* forma = &cursus->figurae_forma;
              i32  n;

    si (   !fructus.successus
        || !scansor_figuram_legere(&cursus->figura, fructus.statua,
            fructus.tituli, cursus->piscina))
    {
        fprintf(stderr, "scansor: %s ? (no such joints)\n", via);
        redde FALSUM;
    }
    forma->statua           = fructus.statua;
    forma->matrices         = (StereometriaMatrix*)
        piscina_allocare_ordinatum(cursus->piscina, (memoriae_index)
        forma->statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    cursus->figurae_celata  = (b32*)piscina_allocare(cursus->piscina,
        (memoriae_index)forma->statua->nodorum * magnitudo(b32));
    si (!forma->matrices || !cursus->figurae_celata)
    {
        redde FALSUM;
    }
    per (n = ZEPHYRUM; n < forma->statua->nodorum; n++)
    {
        s32 m = (s32)n;

        cursus->figurae_celata[n] = FALSUM;
        dum (m >= ZEPHYRUM)
        {
            si (chorda_aequalis_literis(fructus.tituli[m], "baculum"))
            {
                cursus->figurae_celata[n] = VERUM;
            }
            m = forma->statua->nodi[m].parens;
        }
    }
    redde VERUM;
}

interior b32
_scaenam_struere (
    Cursus* cursus,
    constans Optiones* o)
{
           StatuaStructor* s = statua_structor_creare(cursus->piscina);
           StatuaStructor* n = statua_structor_creare(cursus->piscina);
                      b32  liberae[MATERIAE_MAXIMAE];
                      s32  saxa[III];
                      s32  herbae;
                      s32  aurum;
     constans ScansioAnsa* ansae;
                      i32  numerus;
                      i32  k;

    memset(liberae, ZEPHYRUM, magnitudo(liberae));
    saxa[ZEPHYRUM] = statua_structor_materia(s, 148.0f, 140.0f, 132.0f,
        FALSUM);
    saxa[I]   = statua_structor_materia(s, 134.0f, 127.0f, 120.0f,
        FALSUM);
    saxa[II]  = statua_structor_materia(s, 160.0f, 150.0f, 136.0f,
        FALSUM);
    herbae    = statua_structor_materia(s, 112.0f, 154.0f, 78.0f,
        FALSUM);
    /* materiae partibus ordine additionis serviunt: omnes adhibentur */
    per (k = ZEPHYRUM; k < III; k++)
    {
        liberae[saxa[k]] = VERUM;
    }
    si (o->figura && !_figuram_onerare(cursus, o->figura))
    {
        redde FALSUM;
    }
    si (o->formarum > ZEPHYRUM)
    {
        si (!_formas_onerare(cursus, o))
        {
            redde FALSUM;
        }
    }
    alioquin
    {
    _rupem_struere(s, saxa, herbae);
    _quadrangulum(s, herbae, VECTOR(-24.0f, 0.0f, 20.0f), VECTOR(24.0f,
        0.0f, 20.0f), VECTOR(24.0f, 0.0f, -12.0f), VECTOR(-24.0f, 0.0f,
        -12.0f), VECTOR(0.0f, -9.0f, 0.0f));
    _domum_struere(s);
    si (!_formam_finire(cursus->piscina, s, &cursus->scaena))
    {
        redde FALSUM;
    }
    cursus->facies = scansio_facies_struere(cursus->scaena.statua,
        liberae, cursus->piscina);
    si (!cursus->facies)
    {
        redde FALSUM;
    }
    }
    ansae = scansio_ansae(cursus->facies, &numerus);
    aurum = statua_structor_materia(n, 255.0f, 206.0f, 60.0f, FALSUM);
    imprimere("scansor: ansae %u, triangula %u\n", numerus,
        statua_structor_triangula(s));
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   o->formarum > ZEPHYRUM && stereometria_longitudo(
                stereometria_subtrahere(ansae[k].locus, VECTOR(
                o->initium[ZEPHYRUM], o->initium[I], o->initium[II])))
                > ANSAE_PROPINQUAE)
        {
            perge;
        }
        statua_structor_gleba(n, aurum, ansae[k].locus, VECTOR(0.045f,
            0.045f, 0.045f), 0.0f, I);
    }
    redde numerus > ZEPHYRUM && _formam_finire(cursus->piscina, n,
        &cursus->notae);
}

interior vacuum
_os_struere (
    StatuaStructor* s,
               s32  materia,
               f32  longitudo,
               f32  radius_a,
               f32  radius_b)
{
    statua_structor_gleba(s, materia, VECTOR(0.0f, 0.0f, 0.0f),
        VECTOR(radius_a, radius_a, radius_a), 0.0f, I);
    statua_structor_tubus(s, materia, VECTOR(0.0f, 0.0f, 0.0f),
        radius_a, VECTOR(0.0f, -longitudo, 0.0f), radius_b, VIII, 0.0f,
        1.0f, VERUM);
}

/* figura probationis: meles parvus cum cubitis et genibus */
interior b32
_partes_struere (
    Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < PARTES; k++)
    {
        StatuaStructor* s = statua_structor_creare(cursus->piscina);
        ScansorCorpus corpus;
        s32 pilus = statua_structor_materia(s, 96.0f, 92.0f, 96.0f,
            FALSUM);
        s32 corium = statua_structor_materia(s, 116.0f, 74.0f, 40.0f,
            FALSUM);
        s32 rostrum = statua_structor_materia(s, 236.0f, 196.0f, 96.0f,
            FALSUM);
        s32 albus = statua_structor_materia(s, 238.0f, 232.0f, 220.0f,
            FALSUM);
        s32 niger = statua_structor_materia(s, 40.0f, 38.0f, 44.0f,
            FALSUM);
        s32 camisia = statua_structor_materia(s, 186.0f, 70.0f, 58.0f,
            FALSUM);
        s32 bracae = statua_structor_materia(s, 66.0f, 82.0f, 118.0f,
            FALSUM);

        scansor_corpus_ordinarium(&corpus);
        commutatio (k)
        {
            casus PARS_TRUNCUS:
                statua_structor_gleba(s, camisia, VECTOR(0.0f, -0.08f,
                    0.0f), VECTOR(0.33f, 0.40f, 0.24f), 0.0f, I);
                statua_structor_gleba(s, bracae, VECTOR(0.0f, -0.40f,
                    0.0f), VECTOR(0.28f, 0.24f, 0.23f), 0.0f, II);
                statua_structor_tubus(s, pilus, VECTOR(0.0f, -0.45f,
                    -0.15f), 0.09f, VECTOR(0.0f, -0.62f, -0.48f), 0.02f,
                    VII, 0.0f, 1.0f, VERUM);
                frange;
            casus PARS_CAPUT:
                statua_structor_gleba(s, albus, VECTOR(0.0f, 0.16f,
                    0.0f), VECTOR(0.27f, 0.27f, 0.26f), 0.0f, I);
                statua_structor_gleba(s, niger, VECTOR(0.13f, 0.19f,
                    0.03f), VECTOR(0.13f, 0.21f, 0.26f), 0.0f, I);
                statua_structor_gleba(s, niger, VECTOR(-0.13f, 0.19f,
                    0.03f), VECTOR(0.13f, 0.21f, 0.26f), 0.0f, I);
                statua_structor_gleba(s, pilus, VECTOR(0.0f, 0.15f,
                    -0.12f), VECTOR(0.26f, 0.26f, 0.2f), 0.0f, I);
                statua_structor_tubus(s, albus, VECTOR(0.0f, 0.10f,
                    0.16f), 0.13f, VECTOR(0.0f, 0.06f, 0.42f), 0.06f,
                    VIII, 0.0f, 1.0f, VERUM);
                statua_structor_gleba(s, niger, VECTOR(0.0f, 0.08f,
                    0.43f), VECTOR(0.05f, 0.045f, 0.04f), 0.0f, I);
                statua_structor_gleba(s, pilus, VECTOR(0.21f, 0.38f,
                    -0.04f), VECTOR(0.08f, 0.09f, 0.05f), 0.0f, I);
                statua_structor_gleba(s, pilus, VECTOR(-0.21f, 0.38f,
                    -0.04f), VECTOR(0.08f, 0.09f, 0.05f), 0.0f, I);
                frange;
            casus PARS_BRACCHIUM:
                _os_struere(s, camisia, corpus.bracchium, 0.115f,
                    0.095f);
                frange;
            casus PARS_ANTEBRACCHIUM:
                _os_struere(s, pilus, corpus.bracchium, 0.092f,
                    0.068f);
                frange;
            casus PARS_MANUS:
                statua_structor_gleba(s, niger, VECTOR(0.0f, 0.0f,
                    0.05f), VECTOR(0.095f, 0.055f, 0.11f), 0.0f, I);
                frange;
            casus PARS_FEMUR:
                _os_struere(s, bracae, corpus.femur, 0.135f, 0.105f);
                frange;
            casus PARS_TIBIA:
                _os_struere(s, bracae, corpus.femur, 0.104f, 0.075f);
                frange;
            ordinarius:
                /* origo talus; calx fusca post, digiti clari ante */
                statua_structor_gleba(s, corium, VECTOR(0.0f, -0.015f,
                    0.055f), VECTOR(0.085f, 0.06f, 0.145f), 0.0f, I);
                statua_structor_gleba(s, rostrum, VECTOR(0.0f, -0.025f,
                    0.175f), VECTOR(0.082f, 0.05f, 0.07f), 0.0f, I);
                frange;
        }
        si (!_formam_finire(cursus->piscina, s, &cursus->partes[k]))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_incipere (
    Cursus* cursus)
{
    scansor_initiare(&cursus->scansor, cursus->facies);
    si (cursus->figura.statua)
    {
        cursus->scansor.corpus = cursus->figura.corpus;
    }
    scansor_ponere(&cursus->scansor, cursus->domus ? VECTOR(
        cursus->cursus ? 7.4f : 2.6f, 1.3f, 0.75f) : VECTOR(-6.6f, 1.3f,
        1.1f), VECTOR(0.0f, 0.0f, 1.0f));
    si (cursus->alienarum > ZEPHYRUM)
    {
        scansor_ponere(&cursus->scansor, cursus->initium,
            cursus->initii_foras);
    }
    cursus->oculi_scopus    = cursus->scansor.pectus;
    cursus->fabulae_tempus  = 0.0f;
    cursus->fabulae_versus  = -I;
    memset(&cursus->iussa, ZEPHYRUM, magnitudo(cursus->iussa));
}

interior vacuum
_fabulam_agere (
    Cursus* cursus)
{
    constans Fabula* f = cursus->cursus ? FABULA_CURSUS
        : cursus->domus ? FABULA_DOMUS : FABULA_SAXI;
                i32 n = (i32)((cursus->cursus
                    ? magnitudo(FABULA_CURSUS) : cursus->domus
                    ? magnitudo(FABULA_DOMUS) : magnitudo(FABULA_SAXI))
                    / magnitudo(Fabula));
                f32 t = cursus->fabulae_tempus;
                i32 k;

    si (cursus->alienarum > ZEPHYRUM)
    {
        cursus->iussa.sursum = cursus->scansor.status == SCANSOR_STAT
            && cursus->scansor.pectus.y > cursus->initium.y + 3.0f
            ? 0.0f : 1.0f;
        redde;
    }
    per (k = ZEPHYRUM; k + I < n && t >= f[k].secundae; k++)
    {
        t -= f[k].secundae;
    }
    /* in summo lusor quiescit */
    cursus->iussa.dextrorsum  = f[k].dextrorsum;
    cursus->iussa.sursum      = cursus->scansor.status == SCANSOR_STAT
        && (k + I == n || cursus->cursus || !cursus->domus)
        && cursus->scansor.pectus.y > (cursus->domus ? 5.0f : 9.0f)
        ? 0.0f : f[k].sursum;
    si ((s32)k != cursus->fabulae_versus)
    {
        cursus->iussa.salit     = f[k].salit;
        cursus->iussa.dimittit  = f[k].dimittit;
        cursus->iussa.resilit   = f[k].resilit;
        cursus->fabulae_versus  = (s32)k;
    }
    cursus->fabulae_tempus += GRADUS_SECUNDAE;
}

/* manus et pedes tenentes: num ab loco suo moti sint? */
interior vacuum
_metiri (
              Cursus* cursus,
    constans Scansor* prior)
{
    constans Scansor* s = &cursus->scansor;
     ScansorPositura  p;
                 i32  k;

    scansor_positura(s, &p);
    cursus->altum = s->pectus.y > cursus->altum ? s->pectus.y
        : cursus->altum;
    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        constans ScansorManus* m = &s->membra[k];
                          f32  d;

        si (   !m->tenet || m->pars < 1.0f || !prior->membra[k].tenet
            || prior->membra[k].pars < 1.0f)
        {
            perge;
        }
        d = stereometria_longitudo(stereometria_subtrahere(m->locus,
            prior->membra[k].locus));
        cursus->lapsus = d > cursus->lapsus ? d : cursus->lapsus;
        d = stereometria_longitudo(stereometria_subtrahere(m->locus,
            k <= SCANSOR_MANUS_DEXTRA ? p.membra[k].finis
            : p.pedes[k - SCANSOR_PES_SINISTER].tactus));
        si (d > cursus->defectus && s->status != SCANSOR_EMERGIT)
        {
            cursus->defectus = d;
        }
    }
}

interior StereometriaVector
_ad_oculum (
    f32 gyrus)
{
    f32 a = gyrus * STEREOMETRIA_PI / 180.0f;

    redde VECTOR(-(f32)sin((f64)a), 0.11f, (f32)cos((f64)a));
}

/* oculus corpus circum angulos sequitur et muros vitat: situs primus
 * unde satis spatii est */
interior vacuum
_oculum_curare (
    Cursus* cursus)
{
    hic_manens constans f32 SITUS[] = { 24.0f, -24.0f, 62.0f,
        -62.0f };
           constans Scansor* s = &cursus->scansor;
                        f32  petitum = -(f32)atan2((f64)s->foras.x,
                            (f64)s->foras.z) * 180.0f / STEREOMETRIA_PI;
                 f32 d        = petitum - cursus->facies_gyrus;
                 f32 optimum  = 0.0f;
                 f32 liberum[IV];
                 i32 k;
                 f32 procul;

    d = d - 360.0f * (f32)floor((f64)((d + 180.0f) / 360.0f));
    cursus->facies_gyrus += d * 2.6f * GRADUS_SECUNDAE;
    per (k = ZEPHYRUM; k < IV; k++)
    {
        ScansioTactus t;

        liberum[k] = scansio_radium_mittere(cursus->facies, s->pectus,
            stereometria_normalizare(_ad_oculum(petitum + SITUS[k])),
            5.0f, &t) ? t.distantia : 5.0f;
    }
    si (liberum[cursus->situs] < 4.0f)
    {
        per (k = ZEPHYRUM; k < IV; k++)
        {
            si (liberum[k] > optimum + 0.5f)
            {
                optimum        = liberum[k];
                cursus->situs  = k;
            }
        }
    }
    cursus->latus_gyrus += (SITUS[cursus->situs] - cursus->latus_gyrus)
        * 2.6f * GRADUS_SECUNDAE;
    /* via vera ad oculum: propius ubi murus obstat */
    procul = 5.0f;
    {
        ScansioTactus t;

        si (scansio_radium_mittere(cursus->facies, cursus->oculi_scopus,
            stereometria_normalizare(_ad_oculum(cursus->facies_gyrus
            + cursus->latus_gyrus + cursus->gyrus)), 5.3f, &t))
        {
            procul = t.distantia - 0.3f;
        }
    }
    procul          = procul < 1.0f ? 1.0f : procul;
    cursus->procul += (procul - cursus->procul)
        * (procul < cursus->procul ? 14.0f : 2.0f) * GRADUS_SECUNDAE;
}

interior vacuum
_gradi (
    Cursus* cursus)
{
    Scansor prior = cursus->scansor;

    si (cursus->fabula)
    {
        _fabulam_agere(cursus);
    }
    scansor_gradi(&cursus->scansor, &cursus->iussa, GRADUS_SECUNDAE);
    cursus->iussa.salit     = FALSUM;
    cursus->iussa.dimittit  = FALSUM;
    cursus->iussa.resilit   = FALSUM;
    _oculum_curare(cursus);
    _metiri(cursus, &prior);
    cursus->oculi_scopus = stereometria_miscere(cursus->oculi_scopus,
        cursus->scansor.pectus, 3.0f * GRADUS_SECUNDAE);
    cursus->gyrus += cursus->gyri_celeritas * 90.0f * GRADUS_SECUNDAE;
}

interior b32
_iussa_curare (
    Cursus* cursus)
{
             Ligamina* l = &cursus->ligamina;
              Eventus  e;
     ModeramenNotitia  notitia;
    ModeramenIntentum  baculus;

    fenestra_perscrutari_eventus(cursus->pro.fenestra);
    dum (fenestra_obtinere_eventus(cursus->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            redde FALSUM;
        }
        (vacuum)ligamina_eventum_accipere(l, &e);
    }
    si (cursus->pro.fons)
    {
        proscaenium_moderamen_colligere(&cursus->pro);
        dum (proscaenium_notitiam_haurire(&cursus->pro, &notitia))
        {
            ligamina_notitiam_accipere(l, &notitia);
        }
    }
    si (cursus->fabula)
    {
        redde !fenestra_debet_claudere(cursus->pro.fenestra)
            && !ligamina_ictum(l, ACTIO_EXI);
    }
    baculus                   = ligamina_baculus(l);
    cursus->iussa.dextrorsum  = ligamina_axis(l, ACTIO_SINISTRORSUM,
        ACTIO_DEXTRORSUM, baculus.dextrorsum);
    cursus->iussa.sursum  = ligamina_axis(l, ACTIO_DEORSUM,
        ACTIO_SURSUM, baculus.sursum);
    cursus->gyri_celeritas = ligamina_axis(l, ACTIO_OCULUS_SINISTRORSUM,
        ACTIO_OCULUS_DEXTRORSUM, 0.0f);
    si (ligamina_ictum(l, ACTIO_SALIT))
    {
        cursus->iussa.salit = VERUM;
    }
    si (ligamina_ictum(l, ACTIO_DIMITTIT))
    {
        cursus->iussa.dimittit = VERUM;
    }
    si (ligamina_ictum(l, ACTIO_RESILIT))
    {
        cursus->iussa.resilit = VERUM;
    }
    si (ligamina_ictum(l, ACTIO_ANSAE))
    {
        cursus->ansae_visae = !cursus->ansae_visae;
    }
    si (ligamina_ictum(l, ACTIO_MUTAT))
    {
        cursus->domus = !cursus->domus;
        _incipere(cursus);
    }
    si (ligamina_ictum(l, ACTIO_ITERUM))
    {
        _incipere(cursus);
    }
    redde !ligamina_ictum(l, ACTIO_EXI)
        && !fenestra_debet_claudere(cursus->pro.fenestra);
}


/* ==================================================
 * Pictura
 * ================================================== */

interior vacuum
_formam_addere (
                Cursus* cursus,
       constans  Forma* forma,
    StereometriaMatrix  locatio)
{
    StatuaLocata locata;

    memset(&locata, ZEPHYRUM, magnitudo(locata));
    locata.statua    = forma->statua;
    locata.matrices  = forma->matrices;
    locata.locatio   = locatio;
    (vacuum)statua_locatae_addere(cursus->pro.index, &locata);
}

/* axes ex +y et +z */
interior StereometriaMatrix
_locatio (
    StereometriaVector locus,
    StereometriaVector sursum,
    StereometriaVector frons)
{
    redde membrum_os_locare(locus, stereometria_subtrahere(locus,
        sursum), frons);
}

interior vacuum
_corpus_addere (
    Cursus* cursus)
{
       ScansorPositura p;
                   i32 k;
    StereometriaVector caelum = VECTOR(0.0f, 1.0f, 0.0f);

    scansor_positura(&cursus->scansor, &p);
    si (cursus->figura.statua)
    {
        Forma* forma = &cursus->figurae_forma;

        scansor_figuram_ponere(&cursus->figura, &p, forma->matrices);
        per (k = ZEPHYRUM; k < forma->statua->nodorum; k++)
        {
            si (cursus->figurae_celata[k])
            {
                memset(forma->matrices[k].e, ZEPHYRUM, XII * magnitudo(
                    f32));
            }
        }
        _formam_addere(cursus, forma, stereometria_identitas());
        redde;
    }
    _formam_addere(cursus, &cursus->partes[PARS_TRUNCUS],
        _locatio(p.pectus, p.sursum, p.frons));
    /* caput: +z quo spectat, y quam proxime sursum */
    _formam_addere(cursus, &cursus->partes[PARS_CAPUT], _locatio(
        stereometria_addere(p.pectus, stereometria_scalare(p.sursum,
        0.34f)), stereometria_normalizare(stereometria_subtrahere(
        p.sursum, stereometria_scalare(p.spectat,
        stereometria_productum(p.sursum, p.spectat)))), p.spectat));
    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        constans MembrumFlexum* m      = &p.membra[k];
                           b32  manus  = k <= SCANSOR_MANUS_DEXTRA;
            StereometriaVector  intro = stereometria_scalare(p.foras[k],
                -1.0f);

        _formam_addere(cursus, &cursus->partes[manus ? PARS_BRACCHIUM
            : PARS_FEMUR], membrum_os_locare(m->radix, m->medium,
            p.frons));
        _formam_addere(cursus, &cursus->partes[manus
            ? PARS_ANTEBRACCHIUM : PARS_TIBIA], membrum_os_locare(
            m->medium, m->finis, p.frons));
        si (manus)
        {
            si (   intro.y < -0.8f || (cursus->scansor.status
                                    == SCANSOR_STAT))
            {
                intro = p.frons;     /* in solo planus */
            }
            _formam_addere(cursus, &cursus->partes[PARS_MANUS],
                _locatio(m->finis, caelum, intro));
        }
        alioquin
        {
            constans ScansorPes* pes = &p.pedes[k
                - SCANSOR_PES_SINISTER];

            _formam_addere(cursus, &cursus->partes[PARS_PES], _locatio(
                m->finis, pes->sursum, pes->via));
        }
    }
}

interior vacuum
_scribere (
                Cursus* cursus,
                   i32  y,
    constans character* textus)
{
    chorda c = chorda_ex_literis(textus, cursus->quadri);

    tabula_pixelorum_pingere_chordam(cursus->scriptura, VII, y + I, c,
        RGB(XX, XXV, XXXV));
    tabula_pixelorum_pingere_chordam(cursus->scriptura, VI, y, c,
        RGB(CCL, CCL, CCXL));
}

interior vacuum
_scripturam_pingere (
    Cursus* cursus)
{
    character textus[C];

    tabula_pixelorum_vacare(cursus->scriptura, ZEPHYRUM);
    sprintf(textus, "%s: %s", cursus->domus ? "House"
        : cursus->alienarum > ZEPHYRUM ? "Town" : "Cliff",
        scansor_status_titulus(cursus->scansor.status));
    _scribere(cursus, V, textus);
    si (!cursus->fabula)
    {
        _scribere(cursus, TABULAE_ALTITUDO - 32u,
            "WASD climb, walk, turn   Space leap   E leap back");
        _scribere(cursus, TABULAE_ALTITUDO - 22u,
            "S over an edge hangs   C let go   H show holds");
        _scribere(cursus, TABULAE_ALTITUDO - 12u, cursus->alienarum
            > ZEPHYRUM ? "Arrows camera   R again   Q quit"
            : "T other wall   Arrows camera   R again   Q quit");
    }
    (vacuum)pictrix_tabulam_pingere(cursus->pro.pictrix,
        cursus->scriptura, VERUM);
}

interior b32
_capere (
                vacuum* ctx,
    constans character* via)
{
    Cursus* cursus = (Cursus*)ctx;

    redde captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
}

/* a latere paulum et infra: membra a tergo non teguntur */
interior StatuaOculus
_oculus (
    constans Cursus* cursus)
{
    StatuaOculus o;
             f32 gyrus = cursus->facies_gyrus + cursus->latus_gyrus
                 + cursus->gyrus;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.gyrus        = gyrus;
    o.inclinatio   = 6.0f;
    o.campus       = 42.0f;
    o.prope        = 0.1f;
    o.illuminatum  = VERUM;
    o.lux          = VECTOR(0.55f, 0.75f, 0.62f);
    o.locus = stereometria_addere(cursus->oculi_scopus,
        stereometria_scalare(stereometria_normalizare(_ad_oculum(
        gyrus)), cursus->procul));
    /* numquam intra murum: a corpore ad oculum via patere debet */
    {
        StereometriaVector via = stereometria_subtrahere(o.locus,
            cursus->scansor.pectus);
                       f32 l = stereometria_longitudo(via);
             ScansioTactus t;

        si (   l > 0.01f && scansio_radium_mittere(cursus->facies,
            cursus->scansor.pectus, stereometria_scalare(via, 1.0f / l),
            l + 0.3f, &t))
        {
            o.locus = stereometria_addere(cursus->scansor.pectus,
                stereometria_scalare(via, (t.distantia > 0.4f
                ? t.distantia - 0.3f : 0.1f) / l));
        }
    }
    redde o;
}

interior vacuum
_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
      StatuaPictrixLux lux     = statua_pictrix_lux_ordinaria();
          StatuaOculus oculus  = _oculus(cursus);
                   i32 latitudo;
                   i32 k;
                   i32 altitudo;
             character via[CCLVI];

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXXX, CLXX,
        CCX)))
    {
        redde;
    }
    piscina_vacare(cursus->quadri);
    pictrix_magnitudo(cursus->pro.pictrix, &latitudo, &altitudo);
    lux.umbrarum_distantia = 18.0f;
    statua_locatae_vacare(cursus->pro.index);
    si (cursus->alienarum == ZEPHYRUM)
    {
        _formam_addere(cursus, &cursus->scaena,
            stereometria_identitas());
    }
    per (k = ZEPHYRUM; k < cursus->alienarum; k++)
    {
        _formam_addere(cursus, &cursus->alienae[k],
            stereometria_identitas());
    }
    si (cursus->ansae_visae)
    {
        _formam_addere(cursus, &cursus->notae,
            stereometria_identitas());
    }
    _corpus_addere(cursus);
    si (   statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
           > ZEPHYRUM
        || !statua_locatae_scaenam_pingere(cursus->pro.index,
            cursus->pro.sp, &oculus, ZEPHYRUM, ZEPHYRUM, latitudo,
            altitudo, &lux, NIHIL))
    {
        cursus->fractum = VERUM;
    }
    _scripturam_pingere(cursus);
    si (captura_indicis_curare(&cursus->captura, &cursus->tempus.passus,
        _capere, cursus) == CAPTURA_FRACTA)
    {
        cursus->fractum = VERUM;
    }
    si (   o->pellicula > ZEPHYRUM && strlen(o->basis) < CC
        && cursus->quadra % o->pellicula == ZEPHYRUM)
    {
        sprintf(via, "%s_%05u.png", o->basis, cursus->quadra
            / o->pellicula);
        si (!_capere(cursus, via))
        {
            cursus->fractum = VERUM;
        }
    }
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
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
    configuratio.titulus   = "Scansor";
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
            &optiones))
    {
        redde FALSUM;
    }
    si (!o->occulta)
    {
        /* fenestra occulta moderamen lusoris non tangit */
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
    i32 gradus;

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
        per (gradus = gradus_aequi_quot(&cursus->gradus, ms);
            gradus > ZEPHYRUM; gradus--)
        {
            _gradi(cursus);
        }
        _pingere(cursus, o);
        cursus->quadra++;
        si (o->quadra > ZEPHYRUM && cursus->quadra >= o->quadra)
        {
            frange;
        }
    }
}

interior integer
_ludere (
               Cursus* cursus,
    constans Optiones* o)
{
    constans Scansor* s = &cursus->scansor;
         PassusFixus  passus;

    memset(&passus, ZEPHYRUM, magnitudo(passus));
    si (   o->fixus && (!passus_fixus_initiare(&passus,
        PASSUS_FIXUS_ORDINARIUS) || (o->capturae
        && !passus_fixus_capturas_legere(&passus, o->capturae))))
    {
        redde _usus();
    }
    horologium_ludi_initiare(&cursus->tempus, &passus, XVI, NIHIL);
    cursus->captura.basis  = o->basis;
    cursus->domus          = o->domus;
    cursus->cursus         = o->cursus;
    cursus->fabula         = o->fabula;
    cursus->gyrus          = o->latus;
    cursus->initium        = VECTOR(o->initium[ZEPHYRUM], o->initium[I],
        o->initium[II]);
    cursus->initii_foras   = VECTOR(o->initium[III], 0.0f,
        o->initium[IV]);
    cursus->ansae_visae  = o->ansae;
    cursus->latus_gyrus  = 24.0f;
    cursus->procul       = 5.0f;
    gradus_aequi_initiare(&cursus->gradus, GRADUS_PER_SECUNDAM,
        GRADUS_PER_QUADRUM);
    cursus->scriptura = tabula_pixelorum_creare_nuda(cursus->piscina,
        TABULAE_LATITUDO, TABULAE_ALTITUDO);
    si (   !cursus->scriptura || !_scaenam_struere(cursus, o)
        || !_partes_struere(cursus)
        || !filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        || !_fenestram_parare(cursus, o))
    {
        (vacuum)proscaenium_claudere(&cursus->pro);
        fprintf(stderr, "scansor: cannot start (window, graphics"
            " card or memory)\n");
        redde I;
    }
    _incipere(cursus);
    _ansa(cursus, o);
    imprimere("scansor: finis: quadra %u status %s passus %u saltus %u"
        " altum %.3f locus %.3f %.3f %.3f lapsus %.5f defectus %.5f\n",
        cursus->quadra, scansor_status_titulus(s->status), s->passus,
        s->saltus, (f64)cursus->altum, (f64)s->pectus.x,
        (f64)s->pectus.y, (f64)s->pectus.z, (f64)cursus->lapsus,
        (f64)cursus->defectus);
    si (proscaenium_claudere(&cursus->pro) > ZEPHYRUM)
    {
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

    si (provenientia_respondere((s32)argc, argv, &provenientia_scansor))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("scansor", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    cursus->quadri   = piscina_generare_dynamicum("scansor.quadri",
        LXIV * M);
    exitus           = _ludere(cursus, &o);
    piscina_destruere(cursus->quadri);
    piscina_destruere(piscina);
    redde exitus;
}
