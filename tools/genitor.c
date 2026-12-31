/* genitor.c - res genitas pingere et enumerare (genitor.h)
 *
 * Usus: genitor enumerare
 *       genitor parametra TITULUS
 *       genitor pingere TITULUS -o VIA.png [optiones]
 *       genitor tabula TITULUS -o VIA.png [optiones]
 *       genitor varia tentorium -o VIA.png [optiones]
 *       genitor textura GENUS -o VIA.png [optiones]
 *       genitor textura GENUS parametra
 *
 *   enumerare  genitores omnes, unus per lineam
 *   parametra  parametra genitoris: titulus, fines, ordinarius,
 *              gradus, descriptio
 *   pingere    rem unam pingit, cum palo II unitatum (statura
 *              personae) ad mensuram
 *   tabula     tabula: ordo per tempus anni (ver, aestas, autumnus,
 *              hiems), columna per semen (-semen N et sequentia)
 *
 *   varia      tentoria varia (genitor_tentorium_variare): ordo per
 *              figuram, columna per semen; -par omnibus commune
 *
 *   textura    texturam materiae genitam (textura_genita.h; genus
 *              'lapis') in plagulam unam pingit: supra color,
 *              relevum, tabula physica; infra tegulae III x II
 *              luce obliqua illustratae (suturae et repetitio
 *              apparent). -par, -semen ut supra; -latitudo P
 *              latus tegulae (potentia binarii, ordinarium CCLVI).
 *              Genus 'granitum' superficiem familiae graniti pingit
 *              (granitum_superficies.h): -par parametra familiae,
 *              -electum CLAVIS electum genitoris granitum, -tegula P
 *              pollices per tegulam (ordinarium XLVIII), -strata N
 *              strata pingenda (I mineralia, II crystalli, IV tonus;
 *              summa, ordinarium VII)
 *
 *   -o VIA          plagula PNG scribenda
 *   -semen N        semen (ordinarium 0)
 *   -tempus T       tempus anni, 0 ver .. 3 hiems, fractum licet
 *                   (ordinarium 1; 'tabula' id neglegit)
 *   -par T=V        parametrum T valorem V accipit (iterari potest)
 *   -gyrus G        unde oculus spectat, gradus (ordinarium 30)
 *   -inclinatio G   quot gradus oculus deorsum spectat (ordinarium X)
 *   -procul F       distantia oculi, partes ordinariae (ordinarium 1)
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
#include "genitor_tentorium.h"
#include "genitor_turris.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "textura_genita.h"
#include "genitor_electa.h"
#include "genitor_granitum.h"
#include "granitum.h"
#include "granitum_superficies.h"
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
                   f32  inclinatio;
                   f32  procul;
                   i32  columnae;
                   i32  latitudo;
                   i32  altitudo;
    constans character* electum;
                   f32  tegula;
                   i32  strata;
             Genitores  index;     /* domus et turris */
} Optiones;

interior s32
_usus (vacuum)
{
    fprintf(stderr,
        "usus: genitor enumerare\n"
        "      genitor parametra TITULUS\n"
        "      genitor pingere TITULUS -o VIA.png [-semen N]"
        " [-tempus T]\n"
        "                [-par T=V]... [-gyrus G] [-inclinatio G]"
        " [-procul F] [-latitudo P]"
        " [-altitudo P]\n"
        "      genitor tabula TITULUS -o VIA.png [-semen N]"
        " [-columnae N]\n"
        "                [-par T=V]... [-gyrus G]\n"
        "      genitor varia tentorium -o VIA.png [-semen N]"
        " [-columnae N]\n"
        "                [-par T=V]... [-gyrus G]\n"
        "      genitor textura GENUS -o VIA.png [-semen N]"
        " [-par T=V]...\n"
        "                [-latitudo P]\n"
        "      genitor textura granitum -o VIA.png [-electum CLAVIS]"
        " [-par T=V]...\n"
        "                [-semen N] [-latitudo P] [-tegula P]"
        " [-strata N]\n"
        "      genitor textura GENUS parametra\n");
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
    o->tempus      = GENITOR_AESTAS;
    o->gyrus       = 30.0f;
    o->inclinatio  = 10.0f;
    o->procul      = 1.0f;
    o->columnae    = IV;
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
        alioquin si (strcmp(a, "-inclinatio") == ZEPHYRUM)
        {
            o->inclinatio = (f32)atof(argv[++k]);
        }
        alioquin si (strcmp(a, "-procul") == ZEPHYRUM)
        {
            o->procul = (f32)atof(argv[++k]);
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
        alioquin si (strcmp(a, "-electum") == ZEPHYRUM)
        {
            o->electum = argv[++k];
        }
        alioquin si (strcmp(a, "-tegula") == ZEPHYRUM)
        {
            o->tegula = (f32)atof(argv[++k]);
        }
        alioquin si (strcmp(a, "-strata") == ZEPHYRUM)
        {
            o->strata = (i32)strtoul(argv[++k], NIHIL, X);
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
           constans Optiones* o,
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
    distantia           = (res->radius * 3.1f + 1.0f) * o->procul;
    oculus.gyrus        = o->gyrus;
    oculus.inclinatio   = o->inclinatio;
    oculus.campus       = 38.0f;
    oculus.prope        = 0.2f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = stereometria_normalizare(
        stereometria_vector(0.45f, 0.8f, 0.4f));
    axis          = statua_oculi_axis(o->gyrus, oculus.inclinatio);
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
    si (o->electum)
    {
        GenitorElectum e;
             character causa[GENITOR_LECTIO_CAUSA];

        si (!genitor_electa_legere(&o->index, GENITOR_ELECTA_RADIX,
            g, o->electum, &e, causa))
        {
            fprintf(stderr, "genitor: electum %s: %s\n", o->electum,
                causa);
            redde FALSUM;
        }
        *petitio = e.petitio;
    }
    si (!o->electum || o->semen != ZEPHYRUM)
    {
        petitio->semen = o->semen;
    }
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
        || !_cellam_pingere(g, &petitio, o, &imago, ZEPHYRUM,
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
            si (!_cellam_pingere(g, &petitio, o, &imago,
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

/* tentoria varia: ordo per figuram, columna per semen */
interior b32
_varia_pingere (
     constans Optiones* o,
               Piscina* piscina)
{
    constans Genitor* g = genitor_tentorium();
      GenitorPetitio  petitio;
               Imago  imago;
                 i32  latitudo = o->latitudo ? o->latitudo : CCCXX;
                 i32  altitudo = o->altitudo ? o->altitudo : CCCXX;
                 i32  ordo;
                 i32  columna;
                 i32  k;

    si (!_imaginem_parare(&imago, latitudo * o->columnae, altitudo
        * (i32)GENITOR_TENTORIUM_FORMAE, piscina))
    {
        redde FALSUM;
    }
    per (ordo = ZEPHYRUM; ordo < (i32)GENITOR_TENTORIUM_FORMAE; ordo++)
    {
        per (columna = ZEPHYRUM; columna < o->columnae; columna++)
        {
            (vacuum)genitor_tentorium_variare(o->semen + columna
                + ordo * o->columnae, (s32)ordo, &petitio);
            per (k = ZEPHYRUM; k < o->parium; k++)
            {
                si (!_par_ponere(g, &petitio, o->paria[k]))
                {
                    fprintf(stderr, "genitor: parametrum pravum: %s\n",
                        o->paria[k]);
                    redde FALSUM;
                }
            }
            si (!_cellam_pingere(g, &petitio, o, &imago,
                columna * latitudo, ordo * altitudo, latitudo,
                altitudo, NIHIL, piscina))
            {
                redde FALSUM;
            }
        }
    }
    redde _scribere(&imago, o->exitus, piscina);
}


/* ==================================================
 * Textura materiae
 * ================================================== */

/* tegulae luce obliqua illustratae: lux ex sinistra superiore,
 * oculus desuper. Aestimatio ad spectandum, non pictor ludi */
interior vacuum
_texturam_illustrare (
    constans TexturaGenita* t,
                     Imago* imago,
                       i32  x0,
                       i32  y0,
                       i32  latitudo,
                       i32  altitudo)
{
    constans f32 lux[III]    = { -0.50f, 0.50f, 0.707f };
    constans f32 media[III]  = { -0.2706f, 0.2706f, 0.9239f };
             i32 latus       = t->color.latitudo;
             i32 x;
             i32 y;

    per (y = ZEPHYRUM; y < altitudo; y++)
    {
        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            memoriae_index fons = ((memoriae_index)(y % latus)
                * latus + (x % latus)) * IV;
              constans i8* c = &t->color.pixela[fons];
              constans i8* n = &t->normales.pixela[fons];
              constans i8* f = &t->physica.pixela[fons];
                       i8* p = &imago->pixela[
                           ((memoriae_index)(y0 + y) * imago->latitudo
                           + (x0 + x)) * IV];
                       f32 nx = (f32)n[ZEPHYRUM] / 127.5f - 1.0f;
                       f32 ny = (f32)n[I] / 127.5f - 1.0f;
                       f32 n_z = (f32)n[II] / 127.5f - 1.0f;
                       f32 asper = (f32)f[I] / 255.0f;
                       f32 obscuratio = (f32)f[ZEPHYRUM] / 255.0f;
                       f32 nl = nx * lux[ZEPHYRUM] + ny * lux[I]
                           + n_z * lux[II];
                       f32 n_h = nx * media[ZEPHYRUM]
                           + ny * media[I] + n_z * media[II];
                       f32 fulgor;
                       i32 k;

            nl   = nl < 0.0f ? 0.0f : nl;
            n_h  = n_h < 0.0f ? 0.0f : n_h;
            fulgor  = (1.0f - asper) * (f32)pow((duplex)n_h,
                (duplex)(4.0f + 60.0f * (1.0f - asper)
                    * (1.0f - asper)));
            per (k = ZEPHYRUM; k < III; k++)
            {
                f32 v = (f32)c[k] * (0.30f * obscuratio + 0.95f * nl)
                    + 255.0f * 0.6f * fulgor;

                p[k] = (i8)(v > 255.0f ? 255.0f : v);
            }
            p[III] = CCLV;
        }
    }
}

interior vacuum
_imaginem_ponere (
    constans Imago* fons,
             Imago* imago,
               i32  x0)
{
    i32 y;

    per (y = ZEPHYRUM; y < fons->altitudo; y++)
    {
        memcpy(&imago->pixela[((memoriae_index)y * imago->latitudo
            + x0) * IV], &fons->pixela[(memoriae_index)y
            * fons->latitudo * IV],
            (memoriae_index)fons->latitudo * IV);
    }
}

/* superficies graniti: parametra familiae ut in genitore granitum
 * (-par, -electum), deinde -latitudo (latus), -tegula (pollices),
 * -strata (GRANITUM_STRATUM_* coniuncta) */
interior s32
_granitum_agere (
    constans Optiones* o,
                  b32  parametra_sola)
{
              constans Genitor* g = genitor_granitum();
                GenitorPetitio  petitio;
    GranitumSuperficiesPetitio  superficies;
                 TexturaGenita  t;
                         Imago  imago;
                       Piscina* piscina;
                           f32  discrimen;
                           i32  grana;
                           i32  k;
                           b32  bene;

    si (parametra_sola)
    {
        per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA; k++)
        {
            constans GenitorParametrum* p = genitor_parametrum(g, k);

            fprintf(stdout, "%s\t%g\t%g\t%g\t%s\n", p->titulus,
                (duplex)p->minimum, (duplex)p->maximum,
                (duplex)p->initialis, p->descriptio);
        }
        redde ZEPHYRUM;
    }
    si (!o->exitus)
    {
        redde _usus();
    }
    si (!_petitionem_parare(g, o, &petitio))
    {
        redde II;
    }
    granitum_superficies_ordinaria(petitio.valores, &superficies);
    superficies.semen = petitio.semen;
    si (o->latitudo > ZEPHYRUM)
    {
        superficies.latus = o->latitudo;
    }
    si (o->tegula > 0.0f)
    {
        superficies.tegula = o->tegula;
    }
    si (o->strata > ZEPHYRUM)
    {
        superficies.strata = o->strata;
    }
    piscina = piscina_generare_dynamicum("genitor",
        (memoriae_index)64 * MXXIV * MXXIV);
    si (!piscina)
    {
        fprintf(stderr, "genitor: memoria deest\n");
        redde I;
    }
    bene = granitum_superficies_generare(&superficies, piscina, &t)
        && _imaginem_parare(&imago, superficies.latus * III,
            superficies.latus * III, piscina);
    si (!bene)
    {
        fprintf(stderr, "genitor: superficies generari non potuit"
            " (latus potentia binarii inter %d et %d)\n",
            TEXTURA_GENITA_LATUS_MINIMUM,
            TEXTURA_GENITA_LATUS_MAXIMUM);
    }
    alioquin
    {
        _imaginem_ponere(&t.color, &imago, ZEPHYRUM);
        _imaginem_ponere(&t.normales, &imago, superficies.latus);
        _imaginem_ponere(&t.physica, &imago, superficies.latus * II);
        _texturam_illustrare(&t, &imago, ZEPHYRUM, superficies.latus,
            superficies.latus * III, superficies.latus * II);
        bene   = _scribere(&imago, o->exitus, piscina);
        grana  = granitum_superficies_grana(&superficies, &discrimen);
        fprintf(stdout, "granitum: latus %u, tegula %g poll., %u grana"
            " per latus, discrimen %.2f -> %s\n",
            (insignatus)superficies.latus, (duplex)superficies.tegula,
            (insignatus)grana, (duplex)discrimen, o->exitus);
    }
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}

interior s32
_texturam_agere (
    constans Optiones* o,
                  b32  parametra_sola)
{
    constans TexturaGenitaParametrum* parametra;
                TexturaGenitaPetitio  petitio;
                       TexturaGenita  t;
                               Imago  imago;
                             Piscina* piscina;
                                 s32  genus;
                                 i32  numerus;
                                 i32  k;
                                 i32  n;
                                 b32  bene;

    si (o->titulus && strcmp(o->titulus, "granitum") == ZEPHYRUM)
    {
        redde _granitum_agere(o, parametra_sola);
    }
    genus = textura_genita_genus_invenire(o->titulus);
    si (genus < ZEPHYRUM)
    {
        fprintf(stderr, "genitor: genus texturae ignotum: %s\n",
            o->titulus ? o->titulus : "(nullum)");
        redde II;
    }
    parametra = textura_genita_parametra((i32)genus, &numerus);
    si (parametra_sola)
    {
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            fprintf(stdout, "%s\t0\t1\t%g\t%s\n", parametra[k].titulus,
                (duplex)parametra[k].initialis,
                parametra[k].descriptio);
        }
        redde ZEPHYRUM;
    }
    si (!o->exitus)
    {
        redde _usus();
    }
    textura_genita_ordinaria((i32)genus, &petitio);
    petitio.semen = o->semen;
    si (o->latitudo > ZEPHYRUM)
    {
        petitio.latus = o->latitudo;
    }
    per (k = ZEPHYRUM; k < o->parium; k++)
    {
        constans character* signum = strchr(o->paria[k], '=');

        per (n = ZEPHYRUM; signum && n < numerus; n++)
        {
            memoriae_index longitudo = strlen(parametra[n].titulus);

            si (   (memoriae_index)(signum - o->paria[k]) == longitudo
                && strncmp(o->paria[k], parametra[n].titulus,
                    longitudo) == ZEPHYRUM)
            {
                petitio.valores[n] = (f32)atof(signum + I);
                frange;
            }
        }
        si (!signum || n == numerus)
        {
            fprintf(stderr, "genitor: parametrum pravum: %s\n",
                o->paria[k]);
            redde II;
        }
    }
    piscina = piscina_generare_dynamicum("genitor",
        (memoriae_index)64 * MXXIV * MXXIV);
    si (!piscina)
    {
        fprintf(stderr, "genitor: memoria deest\n");
        redde I;
    }
    bene = textura_genita_generare(&petitio, piscina, &t)
        && _imaginem_parare(&imago, petitio.latus * III,
            petitio.latus * III, piscina);
    si (!bene)
    {
        fprintf(stderr, "genitor: textura generari non potuit"
            " (latus potentia binarii inter %d et %d)\n",
            TEXTURA_GENITA_LATUS_MINIMUM,
            TEXTURA_GENITA_LATUS_MAXIMUM);
    }
    alioquin
    {
        _imaginem_ponere(&t.color, &imago, ZEPHYRUM);
        _imaginem_ponere(&t.normales, &imago, petitio.latus);
        _imaginem_ponere(&t.physica, &imago, petitio.latus * II);
        _texturam_illustrare(&t, &imago, ZEPHYRUM, petitio.latus,
            petitio.latus * III, petitio.latus * II);
        bene = _scribere(&imago, o->exitus, piscina);
    }
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}

interior vacuum
_parametra_imprimere (
    constans Genitor* g)
{
    i32 k;

    per (k = ZEPHYRUM; k < genitor_parametra_numerus(g); k++)
    {
        constans GenitorParametrum* p = genitor_parametrum(g, k);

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
           character  causa[GENITORES_CAUSA];
                 b32  bene;
                 b32  parametra_sola;
                 i32  k;

    si (provenientia_respondere((s32)argc, argv,
        &provenientia_genitor))
    {
        redde ZEPHYRUM;
    }
    /* 'textura GENUS parametra': verbum ultimum optio non est */
    parametra_sola = argc == IV
        && strcmp(argv[I], "textura") == ZEPHYRUM
        && strcmp(argv[III], "parametra") == ZEPHYRUM;
    si (!_optiones_legere(parametra_sola ? III : argc, argv, &o))
    {
        redde _usus();
    }
    genitores_initiare(&o.index);
    (vacuum)genitores_ordinarios_addere(&o.index);
    (vacuum)genitores_addere(&o.index, genitor_turris());
    si (!genitores_omnes(&o.index, causa))
    {
        fprintf(stderr, "genitor: ERRATUM: %s\n", causa);
        redde I;
    }
    si (strcmp(o.imperium, "enumerare") == ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < genitores_numerus(&o.index); k++)
        {
            g = genitores_obtinere(&o.index, k);
            fprintf(stdout, "%s\t%s\n", g->titulus, g->descriptio);
        }
        redde ZEPHYRUM;
    }
    si (strcmp(o.imperium, "textura") == ZEPHYRUM)
    {
        redde _texturam_agere(&o, parametra_sola);
    }
    g = genitores_invenire(&o.index, o.titulus);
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
            && strcmp(o.imperium, "tabula") != ZEPHYRUM
            && (   strcmp(o.imperium, "varia") != ZEPHYRUM
                || g != genitor_tentorium()))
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
    bene = strcmp(o.imperium, "varia") == ZEPHYRUM
        ? _varia_pingere(&o, piscina)
        : strcmp(o.imperium, "tabula") == ZEPHYRUM
        ? _tabulam_pingere(g, &o, piscina) : _pingere(g, &o, piscina);
    piscina_destruere(piscina);
    redde bene ? ZEPHYRUM : I;
}
