/* genitor.c - res genitas pingere et enumerare (genitor.h)
 *
 * Usus: genitor enumerare
 *       genitor parametra TITULUS
 *       genitor pingere TITULUS -o VIA.png [optiones]
 *       genitor tabula TITULUS -o VIA.png [optiones]
 *
 *   enumerare  genitores omnes, unus per lineam
 *   parametra  parametra genitoris: titulus, fines, ordinarius,
 *              gradus, descriptio
 *   pingere    rem unam pingit, cum palo II unitatum (statura
 *              personae) ad mensuram
 *   tabula     tabula: ordo per tempus anni (ver, aestas, autumnus,
 *              hiems), columna per semen (-semen N et sequentia)
 *
 *   -o VIA          plagula PNG scribenda
 *   -semen N        semen (ordinarium 0)
 *   -tempus T       tempus anni, 0 ver .. 3 hiems, fractum licet
 *                   (ordinarium 1; 'tabula' id neglegit)
 *   -par T=V        parametrum T valorem V accipit (iterari potest)
 *   -gyrus G        unde oculus spectat, gradus (ordinarium 30)
 *   -columnae N     columnae tabulae (ordinarium IV; I .. VIII)
 *   -latitudo P -altitudo P   mensura picturae unius in pixelis
 *                   (ordinaria DCXL x DCCC; in tabula CCCXX x CD)
 *
 * Pictor in processore (statua_pictura.h): pictura eadem in omni
 * machina. Codex exitus: 0 bene; 1 fractum; 2 usus.
 *
 * Aedificatio: in Windows
 * ./tools/windows/instrumentum_struere.sh genitor */
/* <aedilis obiectum="build/fabrica/provenientia/genitor.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"
#include "imago_png.h"
#include "statua.h"
#include "statua_pictura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include "genitor.h"
#include "genitores.h"
#include "provenientia.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_genitor;

#define COLUMNAE_MAXIMAE VIII

nomen structura {
    constans character* imperium;
    constans character* titulus;
    constans character* exitus;
    constans character* paria[GENITOR_PARAMETRA_MAXIMA];
                   i32  parium;
                   i32  semen;
                   f32  tempus;
                   f32  gyrus;
                   i32  columnae;
                   i32  latitudo;
                   i32  altitudo;
} Optiones;

interior s32
_usus (vacuum)
{
    fprintf(stderr,
        "usus: genitor enumerare\n"
        "      genitor parametra TITULUS\n"
        "      genitor pingere TITULUS -o VIA.png [-semen N]"
        " [-tempus T]\n"
        "                [-par T=V]... [-gyrus G] [-latitudo P]"
        " [-altitudo P]\n"
        "      genitor tabula TITULUS -o VIA.png [-semen N]"
        " [-columnae N]\n"
        "                [-par T=V]... [-gyrus G]\n");
    redde II;
}

interior b32
_optiones_legere (
      integer   argc,
    character** argv,
     Optiones*  o)
{
    integer k;

    memset(o, ZEPHYRUM, magnitudo(*o));
    o->tempus    = GENITOR_AESTAS;
    o->gyrus     = 30.0f;
    o->columnae  = IV;
    si (argc < II)
    {
        redde FALSUM;
    }
    o->imperium  = argv[I];
    k            = II;
    si (argc > II && argv[II][ZEPHYRUM] != '-')
    {
        o->titulus  = argv[II];
        k           = III;
    }
    per (; k < argc; k++)
    {
        constans character* a = argv[k];

        si (k + I >= argc)
        {
            redde FALSUM;
        }
        si (strcmp(a, "-o") == ZEPHYRUM)
        {
            o->exitus = argv[++k];
        }
        alioquin si (strcmp(a, "-semen") == ZEPHYRUM)
        {
            o->semen = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(a, "-tempus") == ZEPHYRUM)
        {
            o->tempus = (f32)atof(argv[++k]);
        }
        alioquin si (strcmp(a, "-gyrus") == ZEPHYRUM)
        {
            o->gyrus = (f32)atof(argv[++k]);
        }
        alioquin si (strcmp(a, "-columnae") == ZEPHYRUM)
        {
            o->columnae = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(a, "-latitudo") == ZEPHYRUM)
        {
            o->latitudo = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (strcmp(a, "-altitudo") == ZEPHYRUM)
        {
            o->altitudo = (i32)strtoul(argv[++k], NIHIL, X);
        }
        alioquin si (   strcmp(a, "-par") == ZEPHYRUM
                     && o->parium < GENITOR_PARAMETRA_MAXIMA)
        {
            o->paria[o->parium++] = argv[++k];
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde o->columnae >= I && o->columnae <= COLUMNAE_MAXIMAE
        && o->latitudo <= 4096 && o->altitudo <= 4096;
}

/* "titulus=valor" in petitionem; FALSUM si male scriptum aut
 * parametrum ignotum */
interior b32
_par_ponere (
      constans Genitor* g,
        GenitorPetitio* petitio,
    constans character* par)
{
    constans character* signum = strchr(par, '=');
             character  titulus[LXIV];
        memoriae_index  longitudo;
                   s32  index;

    si (!signum)
    {
        redde FALSUM;
    }
    longitudo = (memoriae_index)(signum - par);
    si (longitudo == ZEPHYRUM || longitudo >= magnitudo(titulus))
    {
        redde FALSUM;
    }
    memcpy(titulus, par, longitudo);
    titulus[longitudo]  = '\0';
    index               = genitor_parametrum_invenire(g, titulus);
    redde index >= ZEPHYRUM && genitor_valorem_ponere(g, petitio,
        index, (f32)atof(signum + I));
}

/* palus mensurae (II unitates, statura personae) et discus humi */
interior Statua*
_scaenam_struere (
        f32  radius,
    Piscina* piscina)
{
    StatuaStructor* s      = statua_structor_creare(piscina);
               s32  humus  = statua_structor_materia(s, 122.0f, 150.0f,
                   92.0f, VERUM);
               s32 palus  = statua_structor_materia(s, 200.0f, 96.0f,
                   72.0f, FALSUM);
               i32 k;

    si (!s)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < XXIV; k++)
    {
        f32 a0 = (f32)k * 6.2831853f / 24.0f;
        f32 a1 = (f32)(k + I) * 6.2831853f / 24.0f;

        statua_structor_triangulum(s, humus,
            stereometria_vector(0.0f, 0.0f, 0.0f),
            stereometria_vector(radius * (f32)cos((f64)a0), 0.0f,
                radius * (f32)sin((f64)a0)),
            stereometria_vector(radius * (f32)cos((f64)a1), 0.0f,
                radius * (f32)sin((f64)a1)),
            stereometria_vector(0.0f, -1.0f, 0.0f), NIHIL);
    }
    statua_structor_tubus(s, palus,
        stereometria_vector(radius * 0.55f, 0.0f, radius * 0.25f),
        0.28f,
        stereometria_vector(radius * 0.55f, 2.0f, radius * 0.25f),
        0.28f, VI, 0.0f, 1.0f, VERUM);
    redde statua_structor_finire(s);
}

interior vacuum
_colores_reddere (
    Statua* statua)
{
    i32 m;
    i32 c;

    per (m = ZEPHYRUM; m < statua->materiarum; m++)
    {
        per (c = ZEPHYRUM; c < III; c++)
        {
            statua->materiae[m].color[c] = (f32)pow(
                (f64)statua->materiae[m].color[c], 1.0 / 2.2);
        }
    }
}

/* rem unam in fenestram imaginis pingere */
interior b32
_cellam_pingere (
           constans Genitor* g,
    constans GenitorPetitio* petitio,
                        f32  gyrus,
                      Imago* imago,
                        i32  x0,
                        i32  y0,
                        i32  latitudo,
                        i32  altitudo,
                        i32* triangula,
                    Piscina* piscina)
{
    StatuaScaenaPictura  pictura;
           StatuaLocata  locatae[II];
           StatuaOculus  oculus;
     StereometriaVector  scopus;
     StereometriaVector  axis;
                 Statua* res;
                 Statua* scaena;
                    f32  distantia;
                    i32  x;
                    i32  y;
                    i32  k;

    res = genitor_gignere(g, petitio, piscina);
    si (!res)
    {
        redde FALSUM;
    }
    scaena = _scaenam_struere(res->radius * 0.9f + 1.0f, piscina);
    si (!scaena)
    {
        redde FALSUM;
    }
    si (triangula)
    {
        *triangula = res->indicum / III;
    }
    /* pictor processoris colores materiae ut scriptos pingit (sine
     * curva gamma); machina graphica eos lineares exspectat. Hic
     * solum, in exemplari nostro, in sRGB reddimus */
    _colores_reddere(res);
    _colores_reddere(scaena);
    memset(locatae, ZEPHYRUM, magnitudo(locatae));
    locatae[ZEPHYRUM].statua  = res;
    locatae[I].statua         = scaena;
    per (k = ZEPHYRUM; k < II; k++)
    {
        StereometriaMatrix* m = (StereometriaMatrix*)piscina_allocare(
            piscina, (memoriae_index)locatae[k].statua->nodorum
                * magnitudo(StereometriaMatrix));

        si (!m)
        {
            redde FALSUM;
        }
        statua_positura(locatae[k].statua, -I, 0.0f, m);
        locatae[k].matrices  = m;
        locatae[k].locatio   = stereometria_identitas();
    }

    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    scopus     = stereometria_vector(res->centrum.x,
        res->centrum.y * 0.95f, res->centrum.z);
    distantia           = res->radius * 3.1f + 1.0f;
    oculus.gyrus        = gyrus;
    oculus.inclinatio   = 10.0f;
    oculus.campus       = 38.0f;
    oculus.prope        = 0.2f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = stereometria_normalizare(
        stereometria_vector(0.45f, 0.8f, 0.4f));
    axis          = statua_oculi_axis(gyrus, oculus.inclinatio);
    oculus.locus  = stereometria_subtrahere(scopus,
        stereometria_scalare(axis, distantia));
    si (!statua_scaenam_pingere_oculo(locatae, II, &oculus, latitudo,
        altitudo, &pictura, piscina))
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < altitudo; y++)
    {
        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            memoriae_index q = (memoriae_index)y * latitudo + x;

            i8* p = imago->pixela + ((memoriae_index)(y0 + y)
                * imago->latitudo + (memoriae_index)(x0 + x)) * IV;

            si (pictura.tectum[q])
            {
                memcpy(p, pictura.rgba + q * IV, IV);
            }
            alioquin
            {
                /* caelum: clarius ad horizontem */
                f32 pars = (f32)y / (f32)altitudo;

                p[ZEPHYRUM]  = (i8)(150.0f + 60.0f * pars);
                p[I]         = (i8)(186.0f + 40.0f * pars);
                p[II]        = (i8)(222.0f + 16.0f * pars);
            }
            p[III] = (i8)255;
        }
    }
    redde VERUM;
}

interior b32
_imaginem_parare (
      Imago* imago,
        i32  latitudo,
        i32  altitudo,
    Piscina* piscina)
{
    imago->latitudo = latitudo;
    imago->altitudo = altitudo;
    imago->pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)latitudo * altitudo * IV);
    redde imago->pixela != NIHIL;
}

interior b32
_scribere (
        constans Imago* imago,
    constans character* via,
               Piscina* piscina)
{
    PngFructus png = imago_png_scribere(imago, via, piscina);

    si (!png.successus)
    {
        fprintf(stderr, "genitor: %s scribi non potuit\n", via);
        redde FALSUM;
    }
    redde VERUM;
}

interior b32
_petitionem_parare (
      constans Genitor* g,
     constans Optiones* o,
        GenitorPetitio* petitio)
{
    i32 k;

    genitor_petitio_ordinaria(g, petitio);
    petitio->semen        = o->semen;
    petitio->tempus_anni  = o->tempus;
    per (k = ZEPHYRUM; k < o->parium; k++)
    {
        si (!_par_ponere(g, petitio, o->paria[k]))
        {
            fprintf(stderr, "genitor: parametrum pravum: %s\n",
                o->paria[k]);
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_pingere (
      constans Genitor* g,
     constans Optiones* o,
               Piscina* piscina)
{
    GenitorPetitio petitio;
             Imago imago;
               i32 latitudo   = o->latitudo ? o->latitudo : DCXL;
               i32 altitudo   = o->altitudo ? o->altitudo : DCCC;
               i32 triangula  = ZEPHYRUM;

    si (   !_petitionem_parare(g, o, &petitio)
        || !_imaginem_parare(&imago, latitudo, altitudo, piscina)
        || !_cellam_pingere(g, &petitio, o->gyrus, &imago, ZEPHYRUM,
            ZEPHYRUM, latitudo, altitudo, &triangula, piscina)
        || !_scribere(&imago, o->exitus, piscina))
    {
        redde FALSUM;
    }
    fprintf(stdout, "%s: semen %u, tempus %.2f, %u triangula -> %s\n",
        g->titulus, (insignatus)petitio.semen,
        (duplex)genitor_tempus_cogere(petitio.tempus_anni),
        (insignatus)triangula, o->exitus);
    redde VERUM;
}

interior b32
_tabulam_pingere (
      constans Genitor* g,
     constans Optiones* o,
               Piscina* piscina)
{
    GenitorPetitio petitio;
             Imago imago;
               i32 latitudo = o->latitudo ? o->latitudo : CCCXX;
               i32 altitudo = o->altitudo ? o->altitudo : CD;
               i32 ordo;
               i32 columna;

    si (   !_petitionem_parare(g, o, &petitio)
        || !_imaginem_parare(&imago, latitudo * o->columnae,
            altitudo * IV, piscina))
    {
        redde FALSUM;
    }
    per (ordo = ZEPHYRUM; ordo < IV; ordo++)
    {
        per (columna = ZEPHYRUM; columna < o->columnae; columna++)
        {
            petitio.semen        = o->semen + columna;
            petitio.tempus_anni  = (f32)ordo;
            si (!_cellam_pingere(g, &petitio, o->gyrus, &imago,
                columna * latitudo, ordo * altitudo, latitudo,
                altitudo, NIHIL, piscina))
            {
                redde FALSUM;
            }
        }
    }
    si (!_scribere(&imago, o->exitus, piscina))
    {
        redde FALSUM;
    }
    fprintf(stdout, "%s: tabula IV x %u, semina %u .. %u -> %s\n",
        g->titulus, (insignatus)o->columnae, (insignatus)o->semen,
        (insignatus)(o->semen + o->columnae - I), o->exitus);
    redde VERUM;
}

interior vacuum
_parametra_imprimere (
    constans Genitor* g)
{
    i32 k;

    per (k = ZEPHYRUM; k < g->parametrorum; k++)
    {
        constans GenitorParametrum* p = &g->parametra[k];

        fprintf(stdout, "%s\t%g\t%g\t%g\t%g\t%s\n", p->titulus,
            (duplex)p->minimum, (duplex)p->maximum,
            (duplex)p->initialis, (duplex)p->gradus, p->descriptio);
    }
}

s32
principale (
      integer   argc,
    character** argv)
{
            Optiones  o;
    constans Genitor* g;
             Piscina* piscina;
                 b32  bene;
                 i32  k;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_genitor))
    {
        redde ZEPHYRUM;
    }
    si (!_optiones_legere(argc, argv, &o))
    {
        redde _usus();
    }
    si (strcmp(o.imperium, "enumerare") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < genitores_numerus(); k++)
        {
            fprintf(stdout, "%s\t%s\n", genitores_index(k)->titulus,
                genitores_index(k)->descriptio);
        }
        redde ZEPHYRUM;
    }
    g = genitores_invenire(o.titulus);
    si (!g)
    {
        fprintf(stderr, "genitor: genitor ignotus: %s\n",
            o.titulus ? o.titulus : "(nullus)");
        redde II;
    }
    si (strcmp(o.imperium, "parametra") == ZEPHYRUM)
    {
        _parametra_imprimere(g);
        redde ZEPHYRUM;
    }
    si (   (   strcmp(o.imperium, "pingere") != ZEPHYRUM
            && strcmp(o.imperium, "tabula") != ZEPHYRUM)
        || !o.exitus)
    {
        redde _usus();
    }
    piscina = piscina_generare_dynamicum("genitor",
        (memoriae_index)64 * MXXIV * MXXIV);
    si (!piscina)
    {
        fprintf(stderr, "genitor: memoria deest\n");
        redde I;
    }
    bene = strcmp(o.imperium, "tabula") == ZEPHYRUM
        ? _tabulam_pingere(g, &o, piscina) : _pingere(g, &o, piscina);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
