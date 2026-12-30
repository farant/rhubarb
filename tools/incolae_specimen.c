/* tools/incolae_specimen.c - bin/incolae_specimen: incolae
 * (incola.h) iuxta exemplar GLB, in plagulam PNG
 *
 * Usus: bin/incolae_specimen [-exemplar GLB] [-caput] [-decem] [-femina] [-corvus]
 *       [-magnitudo LxA] [-basis VIA] [-tabula VIA]
 *   ordines: exemplar (si datum), subuculatus, mercator, agricola
 *   columnae: frons, obliquus, latus, tergum
 *   -decem: decem oppidani, quini in ordine (sine -exemplar)
 *   -femina: olitrix stans, deinde gradiens
 *   -corvus: corvus vestitus, deinde nudus
 *   -caput: capita sola, prope
 *   -tabula: tabulae colorum quoque VIA_mercator.png, VIA_agricola.png
 * Fenestra semper occulta est; exitus VIA.png.
 */

/* <aedilis obiectum="build/fabrica/provenientia/incolae_specimen.c"/> */

#include "latina.h"
#include "captura.h"
#include "delineare_mandata.h"
#include "filum.h"
#include "forma_locanda.h"
#include "imago_png.h"
#include "incola.h"
#include "piscina.h"
#include "proscaenium.h"
#include "provenientia.h"
#include "statua_glb.h"
#include "statua_structor.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_incolae_specimen;

#define PI            3.14159265f
#define DIRECTORIUM   "build/incolae"
#define LOCATAE       CXXVIII
#define CAMPUS        14.0f
#define ALTITUDO_EXEMPLARIS  1.85f
#define ORDINES       X
#define COLUMNAE      IV

nomen structura {
    constans character* exemplar;
    constans character* basis;
    constans character* tabula;
                   i32  latitudo;
                   i32  altitudo;
                   b32  caput;
                   b32  decem;
                   b32  femina;
                   b32  corvus;
} Optiones;

nomen structura {
         Piscina* piscina;
     Proscaenium  pro;
         Captura  captura;
    FormaLocanda  formae[ORDINES];
             i32  formarum;
    FormaLocanda  humus;
} Cursus;

interior integer
_usus (vacuum)
{
    fprintf(stderr,
        "usage: incolae_specimen [-exemplar GLB] [-caput] [-decem] [-femina] [-corvus]"
        " [-magnitudo WxH]\n"
        "                        [-basis PATH] [-tabula PATH]\n"
        "Draws the townsfolk from four sides to PATH.png, below the"
        " model in GLB.\n"
        "-caput shows the heads alone. The window stays hidden.\n");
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
    o->basis     = DIRECTORIUM "/incolae";
    o->latitudo  = 1600u;
    o->altitudo  = 1500u;
    per (k = I; k < argc; k++)
    {
        constans character* valor = k + I < argc ? argv[k + I] : NIHIL;

        si (strcmp(argv[k], "-caput") == ZEPHYRUM)
        {
            o->caput = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-femina") == ZEPHYRUM)
        {
            o->femina = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-corvus") == ZEPHYRUM)
        {
            o->corvus = VERUM;
            perge;
        }
        si (strcmp(argv[k], "-decem") == ZEPHYRUM)
        {
            o->decem = VERUM;
            perge;
        }
        si (!valor)
        {
            redde FALSUM;
        }
        si (strcmp(argv[k], "-exemplar") == ZEPHYRUM)
        {
            o->exemplar = valor;
        }
        alioquin si (strcmp(argv[k], "-basis") == ZEPHYRUM)
        {
            o->basis = valor;
        }
        alioquin si (strcmp(argv[k], "-tabula") == ZEPHYRUM)
        {
            o->tabula = valor;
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

/* passus medius: articuli stolae cum cruribus eunt */
interior vacuum
_gradum_ponere (
    Statua* statua)
{
    hic_manens constans i32 QUI[VIII] = { INCOLAE_CRUS_SINISTRUM,
        INCOLAE_CRUS_DEXTRUM, INCOLAE_STOLA_ANTERIOR,
        INCOLAE_STOLA_POSTERIOR, INCOLAE_BRACCHIUM_SINISTRUM,
        INCOLAE_BRACCHIUM_DEXTRUM, INCOLAE_MANUS_SINISTRA,
        INCOLAE_MANUS_DEXTRA };
    hic_manens constans f32 GRADUS_X[VIII] = { -24.0f, 24.0f, -11.0f,
        11.0f, 9.0f, -9.0f, -7.0f, 7.0f };
    i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        StatuaNodus* nodus = &statua->nodi[QUI[k]];

        nodus->rotatio = stereometria_quaternio_multiplicare(
            stereometria_quaternio_ex_axe(stereometria_vector(1.0f,
                0.0f, 0.0f), GRADUS_X[k] * PI / 180.0f),
            nodus->rotatio);
    }
}

interior b32
_formas_parare (
               Cursus* cursus,
    constans Optiones* o)
{
    i32 k;

    si (o->exemplar)
    {
        StatuaFructus fructus = statua_glb_legere(filum_legere_totum(
            o->exemplar, cursus->piscina), cursus->piscina);

        si (!fructus.successus || !forma_locanda_vestire(
            cursus->piscina, fructus.statua, ALTITUDO_EXEMPLARIS,
            &cursus->formae[cursus->formarum]))
        {
            fprintf(stderr, "incolae_specimen: cannot read %s\n",
                o->exemplar);
            redde FALSUM;
        }
        cursus->formarum++;
    }
    per (k = ZEPHYRUM; k < (o->decem ? (i32)INCOLAE_OPPIDANI
        : o->femina || o->corvus ? (i32)II : (i32)III); k++)
    {
         constans character* titulus;
        IncolaePraescriptum p;
                    Statua* statua;
                  character via[CCLVI];

        si (o->decem)
        {
            titulus = incola_oppidanus(&p, k);
        }
        alioquin si (o->corvus)
        {
            titulus = k ? "corvus_nudus" : "corvus";
            incola_corvus(&p, k == ZEPHYRUM);
        }
        alioquin si (o->femina)
        {
            titulus = k ? "olitrix_gradiens" : "olitrix";
            incola_olitrix(&p);
        }
        alioquin si (k == ZEPHYRUM)
        {
            titulus = "subuculatus";
            incola_subuculatus(&p);
        }
        alioquin si (k == I)
        {
            titulus = "mercator";
            incola_ordinarius(&p);
        }
        alioquin
        {
            titulus = "agricola";
            incola_agricola(&p);
        }
        statua = incola_struere(&p, cursus->piscina);
        si (statua && o->femina && k)
        {
            _gradum_ponere(statua);
        }
        si (!statua || !forma_locanda_facere(cursus->piscina, statua,
            &cursus->formae[cursus->formarum]))
        {
            fprintf(stderr, "incolae_specimen: cannot build figure\n");
            redde FALSUM;
        }
        imprimere("%s: triangula %u, articuli %u, tabula %ux%u\n", titulus,
            (insignatus integer)(statua->indicum / III),
            (insignatus integer)statua->nodorum,
            (insignatus integer)statua->texturae->latitudo,
            (insignatus integer)statua->texturae->altitudo);
        si (o->tabula)
        {
            sprintf(via, "%.200s_%s.png", o->tabula, titulus);
            (vacuum)imago_png_scribere(statua->texturae, via,
                cursus->piscina);
        }
        cursus->formarum++;
    }
    redde VERUM;
}

interior b32
_humum_struere (
    Cursus* cursus)
{
    StatuaStructor* s = statua_structor_creare(cursus->piscina);
               s32  m = statua_structor_materia(s, 176.0f, 170.0f,
                   156.0f, FALSUM);

    statua_structor_capsa(s, m, stereometria_vector(0.0f, -1.0f, 0.0f),
        stereometria_vector(60.0f, 1.0f, 60.0f));
    redde forma_locanda_finire(cursus->piscina, s, &cursus->humus);
}

/* ordo quisque scaena sua: lux et umbra eaedem */
interior b32
_ordinem_pingere (
               Cursus* cursus,
    constans Optiones* o,
                  i32  ordo)
{
    hic_manens constans f32 GYRI[COLUMNAE] = { 0.0f, 40.0f, 90.0f,
        180.0f };
      StatuaPictrixLux lux    = statua_pictrix_lux_ordinaria();
    StereometriaVector axis   = statua_oculi_axis(0.0f, 5.0f);
                   i32 columnae = o->decem ? V : COLUMNAE;
                   i32 altum  = o->altitudo / (o->decem ? II
                       : cursus->formarum);
                   f32 visa   = o->caput ? 0.98f : 2.25f;
                   f32 medium = o->caput ? 1.45f : 0.98f;
                   f32 passus = visa * (f32)o->latitudo / (f32)altum
                       / (f32)columnae;
                   f32 distantia = visa * 0.5f / (f32)tan((f64)(CAMPUS
                       * 0.5f * PI / 180.0f));
          StatuaOculus oculus;
                   i32 k;

    statua_locatae_vacare(cursus->pro.index);
    forma_locanda_addere(cursus->pro.index, &cursus->humus, 0.0f, 0.0f,
        0.0f, 0.0f);
    per (k = ZEPHYRUM; k < columnae; k++)
    {
        f32 x = ((f32)k - (f32)(columnae - I) * 0.5f) * passus;
        /* perspectiva: oculus ex medio spectat, figura contra gyratur */
        f32 g = (f32)atan2((f64)-x, (f64)distantia);

        forma_locanda_addere(cursus->pro.index, &cursus->formae[
            o->decem ? ordo * V + k : ordo], x, 0.0f, 0.0f, (o->decem
                ? 25.0f : GYRI[k]) * (o->corvus ? -1.0f : 1.0f) * PI / 180.0f + g);
    }
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    oculus.locus = stereometria_vector(-axis.x * distantia,
        medium - axis.y * distantia, -axis.z * distantia);
    oculus.gyrus            = 0.0f;
    oculus.inclinatio       = 5.0f;
    oculus.campus           = CAMPUS;
    oculus.prope            = 0.2f;
    oculus.illuminatum      = VERUM;
    oculus.lux              = stereometria_vector(-0.45f, 0.9f, 0.85f);
    lux.nebulae_densitas    = 0.0f;
    lux.umbrarum_distantia  = distantia + 6.0f;
    redde statua_locatae_parare(cursus->pro.index, cursus->pro.sp)
        == ZEPHYRUM && statua_locatae_scaenam_pingere(cursus->pro.index,
        cursus->pro.sp, &oculus, ZEPHYRUM, ordo * altum, o->latitudo,
        altum, &lux, NIHIL);
}

interior b32
_pingere (
               Cursus* cursus,
    constans Optiones* o)
{
    character via[CCLVI];
          b32 bene;
          i32 k;

    si (!pictrix_quadrum_incipere(cursus->pro.pictrix, RGB(CXX, CL,
        CLXXX)))
    {
        redde FALSUM;
    }
    bene = VERUM;
    per (k = ZEPHYRUM; k < (o->decem ? II : cursus->formarum); k++)
    {
        bene = _ordinem_pingere(cursus, o, k) && bene;
    }
    sprintf(via, "%.240s.png", o->basis);
    bene = bene && captura_quadrum_scribere(&cursus->captura,
        cursus->pro.pictrix, cursus->piscina, via);
    (vacuum)pictrix_praesentare(cursus->pro.pictrix);
    imprimere("incolae_specimen: %s\n", bene ? via : "fractum");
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
    configuratio.titulus               = "Incolae";
    configuratio.latitudo              = o->latitudo;
    configuratio.altitudo              = o->altitudo;
    configuratio.vexilla               = FENESTRA_OCCULTA;
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictrix.latitudo          = o->latitudo;
    optiones.pictrix.altitudo          = o->altitudo;
    optiones.pictiones                 = 4096u;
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
      Cursus* cursus;
     Piscina* piscina;
         b32  bene = FALSUM;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_incolae_specimen))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(&o, argc, argv))
    {
        redde _usus();
    }
    piscina  = piscina_generare_dynamicum("incolae_specimen", M * M);
    cursus   = (Cursus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*cursus), VIII);
    si (!cursus)
    {
        redde I;
    }
    memset(cursus, ZEPHYRUM, magnitudo(*cursus));
    cursus->piscina = piscina;
    si (!_aperire(cursus, &o))
    {
        fprintf(stderr, "incolae_specimen: cannot open graphics\n");
    }
    alioquin si (_formas_parare(cursus, &o) && _humum_struere(cursus))
    {
        bene = _pingere(cursus, &o);
    }
    (vacuum)proscaenium_claudere(&cursus->pro);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
