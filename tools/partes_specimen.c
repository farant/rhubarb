/* tools/partes_specimen.c - bin/partes_specimen: partes loci
 * subterranei (partes_hypogei.h) in cubiculo uno compositae, oculo
 * harenae, in plagulam PNG
 *
 * Usus: bin/partes_specimen [-thema caverna|cella|cisterna] [-magnitudo LxA]
 *           [-basis VIA] [-res RADIX] [-series] [-longe]
 *   -series: non cubiculum, sed partes omnes in ordine
 *   -longe:  oculus remotior, cubiculum totum
 * Fenestra semper occulta est; exitus VIA_1.png.
 */

/* <aedilis obiectum="build/fabrica/provenientia/partes_specimen.c"/> */

#include "latina.h"
#include "bibliotheca_rerum.h"
#include "captura.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "lectiones.h"
#include "partes_hypogei.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_glb.h"
#include "statua_mensura.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_partes_specimen;

#define PI               3.14159265f
#define DIRECTORIUM      "build/partes"
#define LOCATAE          DXII
#define GYRUS            45.0f     /* idem ac harena_pictura.c */
#define INCLINATIO       35.0f
#define CAMPUS           16.0f
#define DEMISSIO         1.15f     /* murus oculo propinquus */

nomen structura {
              Piscina* piscina;
          Proscaenium  pro;
          PartesThema  thema;
              Captura  captura;
                  b32  fractum;
                  i32  triangula;
} Cursus;

nomen structura {
    constans character* basis;
    constans character* res;
           PartesThema  thema;
                   i32  latitudo;
                   i32  altitudo;
                   b32  series;
                   b32  longe;
} Optiones;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: partes_specimen [-thema caverna|cella|cisterna] [-series]\n"
        "                       [-longe] [-magnitudo WxH]\n"
        "                       [-basis PATH] [-res DIR]\n"
        "Draws the room pieces to PATH.png, with a hidden window.\n"
        "-series shows every piece in rows, -longe the whole room.\n");
    redde II;
}

interior b32
_optiones_legere (
       Optiones*  o,
        integer   argc,
      character** argv)
{
    integer k;
    integer l;
    integer a;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->basis     = DIRECTORIUM "/cubiculum";
    o->latitudo  = 1600u;
    o->altitudo  = 900u;
    per (k = I; k < argc; k++)
    {
        constans character* valor = k + I < argc ? argv[k + I] : NIHIL;

        si (strcmp(argv[k], "-series") == ZEPHYRUM)
        {
            o->series = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-longe") == ZEPHYRUM)
        {
            o->longe = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-basis") == ZEPHYRUM)
        {
            o->basis = valor;
        }
        alioquin si (strcmp(argv[k], "-res") == ZEPHYRUM)
        {
            o->res = valor;
        }
        alioquin si (   strcmp(argv[k], "-thema")  == ZEPHYRUM
                     && (strcmp(valor, "caverna")  == ZEPHYRUM
                         || strcmp(valor, "cella") == ZEPHYRUM
                         || strcmp(valor, "cisterna") == ZEPHYRUM))
        {
            o->thema = valor[I] == 'a' ? PARTES_CAVERNA : valor[I] == 'e'
                ? PARTES_CELLA : PARTES_CISTERNA;
        }
        alioquin si (   strcmp(argv[k], "-magnitudo") == ZEPHYRUM
                     && sscanf(valor, "%dx%d", &l, &a) == II && l >= 160
                     && a >= 90 && l <= 7680 && a <= 4320)
        {
            o->latitudo = (i32)l;
            o->altitudo = (i32)a;
        }
        alioquin
        {
            redde FALSUM;
        }
        k++;
    }
    redde VERUM;
}


/* ==================================================
 * Locatio
 * ================================================== */

interior vacuum
_statuam_locare (
             Cursus* cursus,
    constans Statua* statua,
                f32  x,
                f32  y,
                f32  z,
                f32  angulus,
                f32  scala)
{
           StatuaLocata  l;
     StereometriaMatrix* matrices;

    memset(&l, ZEPHYRUM, magnitudo(l));
    matrices = statua ? (StereometriaMatrix*)piscina_allocare_ordinatum(
        cursus->piscina, (memoriae_index)statua->nodorum
        * magnitudo(StereometriaMatrix), VIII) : NIHIL;
    si (!matrices)
    {
        cursus->fractum = VERUM;
        redde;
    }
    statua_positura(statua, -I, 0.0f, matrices);
    l.statua    = statua;
    l.matrices  = matrices;
    l.locatio   = stereometria_multiplicare(stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(x, y, z)),
        stereometria_rotatio_y(angulus)), stereometria_ex_trs(
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_quaternio_identitas(),
            stereometria_vector(scala, scala, scala)));
    (vacuum)statua_locatae_addere(cursus->pro.index, &l);
}

/* mensurae in unitatibus; @imum et @summum in quartis; @quartae: gyri
 * quartae */
interior vacuum
_molem (
         Cursus* cursus,
    PartisGenus  genus,
            i32  longitudo,
            i32  latitudo,
            s32  imum,
            s32  summum,
            i32  varietas,
            f32  x,
            f32  z,
            s32  quartae,
            f32  y)
{
    PartisForma forma = partes_hypogei_forma(genus);

    forma.longitudo  = longitudo * IV;
    forma.latitudo   = latitudo * IV;
    forma.imum       = imum;
    forma.summum     = summum;
    forma.varietas   = varietas;
    _statuam_locare(cursus, partes_hypogei_struere(cursus->piscina,
        cursus->thema, &forma), x, y, z, (f32)quartae * PI * 0.5f,
        1.0f);
}

/* res mensurae certae */
interior vacuum
_rem (
         Cursus* cursus,
    PartisGenus  genus,
            i32  varietas,
            f32  x,
            f32  z)
{
    _molem(cursus, genus, II, II, ZEPHYRUM, VI, varietas, x, z,
        ZEPHYRUM, 0.0f);
}

/* persona e bibliotheca, II alta: mensura oculis data */
interior vacuum
_personam (
                 Cursus* cursus,
       BibliothecaRerum* bibliotheca,
     constans character* titulus,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  angulus)
{
        character via[BIBLIOTHECA_RERUM_VIA_MAXIMA];
    StatuaFructus fructus;

    si (!bibliotheca_rerum_invenire(bibliotheca,
        BIBLIOTHECA_RERUM_COMMUNIA, titulus, NIHIL, via,
        BIBLIOTHECA_RERUM_VIA_MAXIMA))
    {
        redde;
    }
    fructus = statua_glb_legere(filum_legere_totum(via,
        cursus->piscina), cursus->piscina);
    si (fructus.successus)
    {
             StatuaMensura  mensura;
        StereometriaMatrix* matrices = (StereometriaMatrix*)
            piscina_allocare_ordinatum(cursus->piscina,
            (memoriae_index)fructus.statua->nodorum
            * magnitudo(StereometriaMatrix), VIII);
        f32 scala;

        si (!matrices)
        {
            redde;
        }
        statua_positura(fructus.statua, -I, 0.0f, matrices);
        si (!statua_mensuram_capere(fructus.statua, matrices, &mensura))
        {
            redde;
        }
        scala = statua_scala_ad_altitudinem(&mensura, 2.0f);
        _statuam_locare(cursus, fructus.statua, x, y - mensura.minimum.y
            * scala, z, angulus, scala);
    }
}

/* fundus obscurus late circum */
interior vacuum
_fundum (
    Cursus* cursus)
{
    StatuaStructor* s = statua_structor_creare(cursus->piscina);
               s32  m = statua_structor_materia(s, 20.0f, 24.0f, 36.0f,
                   FALSUM);

    statua_structor_capsa(s, m, stereometria_vector(0.0f, -3.2f, 0.0f),
        stereometria_vector(240.0f, 1.0f, 240.0f));
    _statuam_locare(cursus, statua_structor_finire(s), 0.0f, 0.0f, 0.0f,
        0.0f, 1.0f);
}

/* cubiculum XX x XII: stagnum cum ponte, sacellum, hiatus cum saxis
 * saliendis, suggestus III gradatim. Oculus ab -x et +z spectat: muri
 * eorum demissi */
interior vacuum
_cubiculum (
              Cursus* cursus,
    BibliothecaRerum* bibliotheca)
{
    _molem(cursus, PARS_SOLUM, VIII, XII, -VIII, ZEPHYRUM, I, -6.0f,
        0.0f, 0, 0.0f);
    _molem(cursus, PARS_SOLUM, IV, IV, -VIII, ZEPHYRUM, II, 0.0f, -4.0f,
        0, 0.0f);
    _molem(cursus, PARS_SOLUM, VIII, VIII, -VIII, ZEPHYRUM, III, 6.0f,
        -2.0f, 0,
        0.0f);
    _molem(cursus, PARS_SOLUM, II, IV, -VIII, ZEPHYRUM, IV, 9.0f, 4.0f,
        0, 0.0f);

    _molem(cursus, PARS_AQUA, IV, VIII, ZEPHYRUM, ZEPHYRUM, I, 0.0f,
        2.0f, 0, 0.0f);
    _molem(cursus, PARS_RIPA, VIII, I, ZEPHYRUM, ZEPHYRUM, I, -2.0f,
        2.0f, I, 0.0f);
    _molem(cursus, PARS_RIPA, IV, I, ZEPHYRUM, ZEPHYRUM, II, 2.0f, 0.0f,
        -I, 0.0f);
    _molem(cursus, PARS_RIPA, IV, I, ZEPHYRUM, ZEPHYRUM, III, 0.0f,
        -2.0f, 0, 0.0f);
    _molem(cursus, PARS_MOLES, IV, I, -8, 1, I, 2.0f, 4.0f, I, 0.0f);
    _rem(cursus, PARS_RIPAE_ANGULUS, I, -2.0f, -2.0f);
    _rem(cursus, PARS_RIPAE_ANGULUS, II, 2.0f, -2.0f);
    _molem(cursus, PARS_PONS, IV, II, ZEPHYRUM, ZEPHYRUM, I, 0.0f, 0.6f,
        0, 0.0f);

    /* saxa in hiatu */
    _molem(cursus, PARS_SUGGESTUS, II, II, -VIII, ZEPHYRUM, V, 4.4f,
        4.2f, 0,
        0.0f);
    _molem(cursus, PARS_SUGGESTUS, II, II, -8, 3, VI, 7.0f, 3.9f, 0,
        0.0f);

    _molem(cursus, PARS_MURUS, VIII, I, ZEPHYRUM, ZEPHYRUM, I, -6.0f,
        -6.0f, 0, 0.0f);
    _molem(cursus, PARS_OSTIUM, IV, I, ZEPHYRUM, ZEPHYRUM, I, 0.0f,
        -6.0f, 0, 0.0f);
    _molem(cursus, PARS_MURUS, VIII, I, ZEPHYRUM, ZEPHYRUM, II, 6.0f,
        -6.0f, 0, 0.0f);
    _molem(cursus, PARS_MURUS, XII, I, ZEPHYRUM, ZEPHYRUM, III, 10.0f,
        0.0f, -I,
        0.0f);
    _molem(cursus, PARS_MURUS, XII, I, ZEPHYRUM, ZEPHYRUM, IV, -10.0f,
        0.0f, I,
        -DEMISSIO);
    _molem(cursus, PARS_MURUS, X, I, ZEPHYRUM, ZEPHYRUM, V, -5.0f, 6.0f,
        II,
        -DEMISSIO);
    _molem(cursus, PARS_MURUS, X, I, ZEPHYRUM, ZEPHYRUM, VI, 5.0f, 6.0f,
        II,
        -DEMISSIO);
    _molem(cursus, PARS_ANGULUS, I, I, ZEPHYRUM, ZEPHYRUM, I, 10.0f,
        -6.0f, 0, 0.0f);
    _molem(cursus, PARS_ANGULUS, I, I, ZEPHYRUM, ZEPHYRUM, II, -10.0f,
        -6.0f, 0,
        -DEMISSIO);
    _molem(cursus, PARS_ANGULUS, I, I, ZEPHYRUM, ZEPHYRUM, III, -10.0f,
        6.0f, 0,
        -DEMISSIO);
    _molem(cursus, PARS_ANGULUS, I, I, ZEPHYRUM, ZEPHYRUM, IV, 10.0f,
        6.0f, 0,
        -DEMISSIO);

    /* suggestus gradatim ad angulum remotum */
    _molem(cursus, PARS_SUGGESTUS, IV, III, 0, 9, I, 7.5f, -4.0f, 0,
        0.0f);
    _molem(cursus, PARS_SUGGESTUS, III, II, 0, 6, II, 8.0f, -1.5f, 0,
        0.0f);
    _molem(cursus, PARS_SUGGESTUS, II, II, 0, 3, III, 8.5f, 0.5f, 0,
        0.0f);
    _rem(cursus, PARS_ARA, I, -6.4f, -3.4f);
    _rem(cursus, PARS_COLUMNA, I, -4.0f, 1.2f);
    _rem(cursus, PARS_COLUMNA, II, 3.8f, -3.4f);
    _rem(cursus, PARS_STALAGMITAE, I, -8.7f, 0.4f);
    _rem(cursus, PARS_STALAGMITAE, II, 3.2f, 1.0f);
    _rem(cursus, PARS_FUNGI, I, -3.0f, -4.8f);
    _rem(cursus, PARS_FUNGI, II, -8.4f, 4.2f);
    _rem(cursus, PARS_FUNGI, III, 9.2f, 4.8f);
    _rem(cursus, PARS_RUDERA, I, -5.8f, 4.6f);
    _rem(cursus, PARS_OSSA, I, -4.0f, 3.6f);
    _rem(cursus, PARS_CRYSTALLI, I, 4.9f, -5.0f);
    _rem(cursus, PARS_CRYSTALLI, II, -9.0f, 2.4f);
    _rem(cursus, PARS_FILICES, I, -1.9f, -5.0f);
    _rem(cursus, PARS_AMPHORAE, I, 1.9f, -4.6f);
    _rem(cursus, PARS_NYMPHAEAE, I, 0.9f, 3.4f);
    _rem(cursus, PARS_NYMPHAEAE, II, -0.9f, -1.0f);
    _rem(cursus, PARS_DOLIUM, I, -8.9f, -4.9f);
    _rem(cursus, PARS_DOLIUM, II, -8.9f, -3.8f);
    _molem(cursus, PARS_ARCA, II, II, ZEPHYRUM, ZEPHYRUM, I, 8.2f,
        -4.4f, 0, 2.25f);

    _personam(cursus, bibliotheca, "statuae/fox-tinkerer.glb", -6.2f,
        0.0f, 0.9f, -0.6f);
    _personam(cursus, bibliotheca, "statuae/stone-golem.glb", 7.0f,
        0.75f, 3.9f, -0.8f);
}

interior vacuum
_seriem (
    Cursus* cursus)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)PARTES_GENERA; k++)
    {
        PartisForma forma = partes_hypogei_forma((PartisGenus)k);

        _statuam_locare(cursus, partes_hypogei_struere(cursus->piscina,
            cursus->thema, &forma), ((f32)(k % VI) - 2.5f) * 5.2f, 0.0f,
            ((f32)(k / VI) - 1.6f) * 5.0f, 0.0f, 1.0f);
    }
}


/* ==================================================
 * Pictura
 * ================================================== */

interior StatuaPictrixLux
_lux (
    PartesThema thema)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();

    /* numeri harenae; caverna frigidior et obscurior */
    lux.sol[ZEPHYRUM]     = thema == PARTES_CAVERNA ? 2.3f : 2.7f;
    lux.sol[I]            = thema == PARTES_CAVERNA ? 2.1f : 2.35f;
    lux.sol[II]           = 1.85f;
    lux.caelum[ZEPHYRUM]  = 0.42f;
    lux.caelum[I]         = 0.55f;
    lux.caelum[II]        = 0.85f;
    lux.nebulae_densitas  = 0.0f;
    lux.marginum_umbra    = 0.4f;
    redde lux;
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

interior b32
_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
      StatuaPictrixLux lux   = _lux(o->thema);
    StereometriaVector axis  = statua_oculi_axis(GYRUS, INCLINATIO);
                   f32 visa      = o->series ? 19.0f : o->longe ? 19.0f
                       : 11.4f;
                   f32 distantia = visa * 0.5f / (f32)tan((f64)(CAMPUS
                       * 0.5f * PI / 180.0f));
          StatuaOculus oculus;
             character via[CCLVI];
                   b32 bene;

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(-axis.x * distantia,
        0.6f - axis.y * distantia, -axis.z * distantia);
    oculus.gyrus            = GYRUS;
    oculus.inclinatio       = INCLINATIO;
    oculus.campus           = CAMPUS;
    oculus.prope            = 0.5f;
    oculus.illuminatum      = VERUM;
    oculus.lux              = stereometria_vector(-0.55f, 1.0f, 0.15f);
    lux.umbrarum_distantia  = visa * 1.6f + distantia;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(X, XII,
        XVIII)))
    {
        redde FALSUM;
    }
    bene = statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
        == ZEPHYRUM && statua_locatae_scaenam_pingere(cursus->pro.index,
        cursus->pro.sp, &oculus, ZEPHYRUM, ZEPHYRUM, o->latitudo,
        o->altitudo, &lux, NIHIL);
    sprintf(via, "%.240s.png", o->basis);
    bene = bene && _capere(cursus, via);
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    imprimere("partes_specimen: %s\n", bene ? via : "fractum");
    redde bene;
}

interior b32
_aperire (
               Cursus* cursus,
    constans Optiones* o)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus               = "Partes";
    configuratio.latitudo              = o->latitudo;
    configuratio.altitudo              = o->altitudo;
    configuratio.vexilla               = FENESTRA_OCCULTA;
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictrix.latitudo          = o->latitudo;
    optiones.pictrix.altitudo          = o->altitudo;
    optiones.pictiones                 = 8192u;
    optiones.locatae                   = LOCATAE;
    redde filum_directorium_creare_cum_parentibus(DIRECTORIUM)
        && proscaenium_fenestram_aperire(&cursus->pro, cursus->piscina,
            &configuratio)
        && proscaenium_pictricem_aperire(&cursus->pro, cursus->piscina,
            &optiones);
}

integer
principale (
      integer   argc,
    character** argv)
{
            Optiones  o;
    BibliothecaRerum  bibliotheca;
              Cursus* cursus;
             Piscina* piscina;
                 b32  bene = FALSUM;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_partes_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("partes_specimen", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina  = piscina;
    cursus->thema    = o.thema;
    si (_aperire(cursus, &o))
    {
        (vacuum)bibliotheca_rerum_aperire(&bibliotheca, o.res,
            lectiones_ambitus(BIBLIOTHECA_RERUM_AMBITUS), NIHIL);
        _fundum(cursus);
        si (o.series)
        {
            _seriem(cursus);
        }
        alioquin
        {
            _cubiculum(cursus, &bibliotheca);
        }
        bene = !cursus->fractum && _pingere(cursus, &o);
    }
    alioquin
    {
        fprintf(stderr, "partes_specimen: cannot open graphics\n");
    }
    (vacuum)proscaenium_claudere(&cursus->pro);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
