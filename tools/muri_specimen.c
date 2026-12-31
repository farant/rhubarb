/* tools/muri_specimen.c - murus lapideus ut pictura, sine machina
 * graphica
 *
 * Domus tofacea cum porta et fenestris rotundis, et arcus super viam
 * inter duas domus (muri_arcus.h).
 *
 * Usus: muri_specimen [-o VIA] [-aetas N] [-gyrus G] [-inclinatio G]
 *                     [-propius F] [-clavis] [-planus]
 *                     [-anguli] [-clivus N] [-tectum] [-clausa]
 *                     [-murus N] [-nudus]
 *   -aetas N   ruina, 0 .. XVI
 *   -clavis    clavis portae tollitur: quod ea tenuit cadit
 *   -anguli    lapides angulares, et fenestrae limine recto
 *   -clivus N  humus ascendit N centesimas per unitatem (muri_pes.h)
 *   -planus    colores plani sine texturis
 *   -tectum    tectum planum super domos
 *   -clausa    domus quas nemo intrat (MuriStatuaClausura)
 *   -murus N   murus N solus (0, 2 domus; I arcus viae)
 *   -nudus     sine solo: triangula muri sola numerantur
 *
 * In Windows: ./tools/windows/instrumentum_struere.sh muri_specimen */
/* <aedilis obiectum="build/fabrica/provenientia/muri_specimen.c"/> */
#include "postulata_posix.h"
#include "latina.h"
#include "imago_png.h"
#include "imago_typus.h"
#include "muri.h"
#include "muri_arcus.h"
#include "muri_materia.h"
#include "muri_statua.h"
#include "piscina.h"
#include "provenientia.h"
#include "statua.h"
#include "statua_pictura.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

externus constans ProvenientiaRelatio provenientia_muri_specimen;

#define LATITUDO   1280
#define ALTITUDO   800
#define IUNCTURA   0.03

/* tofus Etruriae: fulvus, cinereo mixtus */
hic_manens constans MuriColores TOFUS = {
    { 0.76, 0.62, 0.45 }, { 0.58, 0.48, 0.36 }, { 0.81, 0.68, 0.50 },
    { 0.70, 0.56, 0.42 }, { 0.55, 0.33, 0.26 }, { 0.35, 0.43, 0.22 },
    { 0.68, 0.66, 0.46 }, { 0.38, 0.68 }, 0.40, 0.75, FALSUM
};

/* datum: f64, quantum per unitatem ascendat; undis lenibus */
interior f64
_humus (
    vacuum* datum,
       f64  x,
       f64  z)
{
    f64 k = datum ? *(constans f64*)datum : 0.0;

    redde k * (0.9 * z + 0.43 * x + 0.9 * sin(x * 0.7) * cos(z * 0.5));
}

/* domus in clivo: summum aequum, porta ad humum suum */
interior vacuum
_in_clivum (
    MuriConsilium* c,
    MuriPraecepta* p,
           vacuum* datum,
              b32  porta)
{
    f64 x = c->vertices[ZEPHYRUM].x + c->vertices[I].x;
    f64 z = c->vertices[ZEPHYRUM].z;
    s32 gradus;

    p->pes.sequitur  = VERUM;
    p->pes.libratus  = VERUM;
    p->pes.y         = _humus(datum, x * 0.5, z + (porta ? 4.5 : 0.5));
    gradus = (s32)floor((_humus(datum, x * 0.5, z) - p->pes.y)
        / p->ordo_altitudo);
    si (porta && c->arcus_numerus == III)
    {
        c->arcus[ZEPHYRUM].imum   += gradus;
        c->arcus[ZEPHYRUM].ortus  += gradus;
    }
    si (porta && c->fenestrae_numerus > ZEPHYRUM)
    {
        c->fenestrae[ZEPHYRUM].imum    += gradus;
        c->fenestrae[ZEPHYRUM].summum  += gradus;
    }
}

interior MuriPraecepta
_praecepta (vacuum)
{
    MuriPraecepta p = muri_praecepta_ordinaria();

    p.lapis          = muri_lapis_arenarius();
    p.lapis.cellula  = 1.0;
    p.ordo_altitudo  = 0.5;
    p.ordines        = XXIV;
    p.crassitudo     = 1.0;
    p.pinnae         = ZEPHYRUM;
    p.fasciae        = FALSUM;
    p.lateres        = FALSUM;
    p.semen          = VII;
    redde p;
}

/* domus quadrata, frons ad -z; a sinistra @x */
interior vacuum
_domus (
    MuriConsilium* c,
              f64  x,
              b32  porta)
{
    MuriArcus* a = c->arcus;

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->clausus               = VERUM;
    c->vertices_numerus      = IV;
    c->vertices[ZEPHYRUM].x  = x;
    c->vertices[I].x         = x + 13.0;
    c->vertices[II].x        = x + 13.0;
    c->vertices[II].z        = 9.0;
    c->vertices[III].x       = x;
    c->vertices[III].z       = 9.0;
    si (porta)
    {
        a->s              = 6.5;
        a->latitudo       = 1.5;
        a->imum           = -I;
        a->ortus          = VI;
        a->crassitudo     = 0.8;
        c->arcus_numerus  = I;
        a++;
    }
    /* fenestrae superiores */
    a->s              = 3.0;
    a->latitudo       = 0.6;
    a->imum           = XV;
    a->ortus          = XVIII;
    a->crassitudo     = 0.45;
    a[I]              = a[ZEPHYRUM];
    a[I].s            = 10.0;
    c->arcus_numerus  += II;
}

/* inter domos, altior via: 4 lata */
interior vacuum
_transitus (
    MuriConsilium* c,
              f64  x,
              f64  latitudo)
{
    MuriArcus* a = c->arcus;

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->vertices_numerus      = II;
    /* anulus parietes domorum intrat */
    c->vertices[ZEPHYRUM].x  = x - 0.6;
    c->vertices[I].x         = x + latitudo + 0.6;
    c->vertices[ZEPHYRUM].z  = c->vertices[I].z = 3.0;
    c->arcus_numerus         = I;
    a->s                     = latitudo * 0.5 + 0.6;
    a->latitudo              = latitudo * 0.5;
    a->imum                  = -II;
    a->ortus                 = X;
    a->crassitudo            = 0.6;
    a->fultus[ZEPHYRUM]      = a->fultus[I] = VERUM;
}

/* solum: craticula unitatum duarum */
interior vacuum
_solum_addere (
    StatuaStructor* s,
               s32  materia,
            vacuum* datum)
{
    StereometriaVector p[IV];
                   s32 i;
                   s32 j;
                   s32 q;

    per (i = -XX; i < XXX; i++)
    {
        per (j = -XX; j < XX + V; j++)
        {
            per (q = ZEPHYRUM; q < IV; q++)
            {
                f64 x = (f64)(i + (q & I)) * 2.0;
                f64 z = (f64)(j + (q >> I)) * 2.0;

                p[q] = stereometria_vector((f32)x, (f32)_humus(datum, x,
                    z), (f32)z);
            }
            statua_structor_triangulum(s, materia, p[ZEPHYRUM], p[I],
                p[III], stereometria_vector(p[ZEPHYRUM].x,
                    p[ZEPHYRUM].y - 99.0f, p[ZEPHYRUM].z), NIHIL);
            statua_structor_triangulum(s, materia, p[ZEPHYRUM], p[III],
                p[II], stereometria_vector(p[ZEPHYRUM].x,
                    p[ZEPHYRUM].y - 99.0f, p[ZEPHYRUM].z), NIHIL);
        }
    }
}

/* tectum planum, ultra muros eminens: summa et interiora tegit */
interior vacuum
_tectum_addere (
            StatuaStructor* s,
                       s32  materia,
    constans MuriConsilium* c,
                       f64  y)
{
         StereometriaVector p[VIII];
    hic_manens constans s32 QUADRATA[VI][IV] = {
        { 0, 1, 3, 2 }, { 4, 5, 7, 6 }, { 0, 1, 5, 4 },
        { 2, 3, 7, 6 }, { 0, 2, 6, 4 }, { 1, 3, 7, 5 }
    };
                   f32 x0 = (f32)c->vertices[ZEPHYRUM].x - 0.4f;
                   f32 x1 = (f32)c->vertices[I].x + 0.4f;
                   f32 z0 = (f32)c->vertices[ZEPHYRUM].z - 0.4f;
                   f32 z1 = (f32)c->vertices[II].z + 0.4f;
    StereometriaVector medium = stereometria_vector((x0 + x1) * 0.5f,
        (f32)y + 0.15f, (z0 + z1) * 0.5f);
    s32 i;

    per (i = ZEPHYRUM; i < VIII; i++)
    {
        p[i] = stereometria_vector(i & I ? x1 : x0,
            (f32)y + (i & IV ? 0.3f : 0.0f), i & II ? z1 : z0);
    }
    per (i = ZEPHYRUM; i < VI; i++)
    {
        statua_structor_triangulum(s, materia, p[QUADRATA[i][ZEPHYRUM]],
            p[QUADRATA[i][I]], p[QUADRATA[i][II]], medium, NIHIL);
        statua_structor_triangulum(s, materia, p[QUADRATA[i][ZEPHYRUM]],
            p[QUADRATA[i][II]], p[QUADRATA[i][III]], medium, NIHIL);
    }
}

interior b32
_addere (
                  StatuaStructor* s,
     constans MuriStatuaMateriae* materiae,
          constans MuriConsilium* consilium,
          constans MuriPraecepta* praecepta,
                          vacuum* clivus,
                             s32  aetas,
                             b32  clavis,
                             s32  imbrex,
                 MuriStatuaSumma* summa,
                         Piscina* piscina)
{
    Murus* m = muri_struere(piscina, consilium, praecepta, _humus,
        clivus);
      s32 t;

    si (!m || !muri_incipere(m))
    {
        redde FALSUM;
    }
    per (t = ZEPHYRUM; t < aetas; t++)
    {
        si (!muri_aetatem_agere(m))
        {
            redde FALSUM;
        }
    }
    si (clavis && m->arcus_numerus > ZEPHYRUM)
    {
        per (t = ZEPHYRUM; t < MURI_STRATA; t++)
        {
            m->status[muri_cuneus(m, m->arcus[ZEPHYRUM].primus
                + m->arcus[ZEPHYRUM].cunei / II, t)] = MURI_ABLATA;
        }
        printf("clavis sublata: %u lapides ceciderunt\n",
            muri_sustinere(m));
    }
    si (imbrex >= ZEPHYRUM)
    {
        _tectum_addere(s, imbrex, consilium, (f64)(m->basis
            + m->locus[ZEPHYRUM][ZEPHYRUM].summum) * m->ordo_altitudo);
    }
    redde muri_statua_murum_addere(piscina, s, materiae, m,
        aetas > ZEPHYRUM ? LV : ZEPHYRUM, 0.0, _humus, clivus, summa);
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

interior b32
_pingere (
                Statua* statua,
                   f32  gyrus,
                   f32  inclinatio,
                   f32  propius,
    constans character* via,
               Piscina* piscina)
{
    StatuaScaenaPictura  pictura;
           StatuaLocata  locata;
           StatuaOculus  oculus;
     StereometriaMatrix* m = (StereometriaMatrix*)piscina_allocare(
         piscina, (memoriae_index)statua->nodorum
             * magnitudo(StereometriaMatrix));
                  Imago imago;
             PngFructus png;
                    i32 q;

    si (!m)
    {
        redde FALSUM;
    }
    _colores_reddere(statua);
    memset(&locata, ZEPHYRUM, magnitudo(locata));
    memset(&oculus, ZEPHYRUM, magnitudo(oculus));
    statua_positura(statua, -I, 0.0f, m);
    locata.statua       = statua;
    locata.matrices     = m;
    locata.locatio      = stereometria_identitas();
    oculus.gyrus        = gyrus;
    oculus.inclinatio   = inclinatio;
    oculus.campus       = 38.0f;
    oculus.prope        = 0.2f;
    oculus.illuminatum  = VERUM;
    oculus.lux          = stereometria_normalizare(
        stereometria_vector(-0.45f, 0.7f, -0.6f));
    oculus.locus = stereometria_subtrahere(
        stereometria_vector(8.0f, 5.0f, 2.0f), stereometria_scalare(
            statua_oculi_axis(gyrus, inclinatio), 34.0f / propius));
    si (!statua_scaenam_pingere_oculo(&locata, I, &oculus, LATITUDO,
        ALTITUDO, &pictura, piscina))
    {
        redde FALSUM;
    }
    per (q = ZEPHYRUM; q < LATITUDO * ALTITUDO; q++)
    {
        si (!pictura.tectum[q])
        {
            pictura.rgba[q * IV]       = 178;
            pictura.rgba[q * IV + I]   = 205;
            pictura.rgba[q * IV + II]  = 230;
        }
        pictura.rgba[q * IV + III] = 255;
    }
    memset(&imago, ZEPHYRUM, magnitudo(imago));
    imago.latitudo  = LATITUDO;
    imago.altitudo  = ALTITUDO;
    imago.pixela    = pictura.rgba;
    png             = imago_png_scribere(&imago, via, piscina);
    redde png.successus;
}

s32
principale (
           s32   argc,
     character** argv)
{
     constans character* via         = "build/muri_specimen.png";
                    s32  aetas       = ZEPHYRUM;
                    f32  gyrus       = 200.0f;
                    f32  inclinatio  = 14.0f;
                    f32  propius     = 1.0f;
                    b32  clavis      = FALSUM;
                    b32  planus      = FALSUM;
                    b32  anguli      = FALSUM;
                    b32  clausa      = FALSUM;
                    b32  tectum      = FALSUM;
                    b32  nudus       = FALSUM;
                    s32  solus       = -I;
                    f64  clivus      = 0.0;
                Piscina* piscina;
         StatuaStructor* s;
            MuriMateria* tegulae;
     MuriStatuaMateriae  materiae;
        MuriStatuaSumma  numeri;
    MuriMateriaQuadrata  forma;
          MuriConsilium* c;
          MuriPraecepta  p = _praecepta();
                 Statua* statua;
                    s32  humus;
                    s32  imbrex;
                    s32  i;

    si (provenientia_respondere(argc, argv,
        &provenientia_muri_specimen))
    {
        redde ZEPHYRUM;
    }
    per (i = I; i < argc; i++)
    {
        si (strcmp(argv[i], "-clavis") == ZEPHYRUM)
        {
            clavis = VERUM;
        }
        alioquin si (strcmp(argv[i], "-anguli") == ZEPHYRUM)
        {
            anguli = VERUM;
        }
        alioquin si (strcmp(argv[i], "-clausa") == ZEPHYRUM)
        {
            clausa = VERUM;
        }
        alioquin si (strcmp(argv[i], "-tectum") == ZEPHYRUM)
        {
            tectum = VERUM;
        }
        alioquin si (strcmp(argv[i], "-nudus") == ZEPHYRUM)
        {
            nudus = VERUM;
        }
        alioquin si (   i + I < argc
                     && strcmp(argv[i], "-murus") == ZEPHYRUM)
        {
            solus = (s32)atoi(argv[++i]);
        }
        alioquin si (strcmp(argv[i], "-planus") == ZEPHYRUM)
        {
            planus = VERUM;
        }
        alioquin si (i + I < argc && strcmp(argv[i], "-o") == ZEPHYRUM)
        {
            via = argv[++i];
        }
        alioquin si (   i + I < argc
                     && strcmp(argv[i], "-aetas") == ZEPHYRUM)
        {
            aetas = (s32)atoi(argv[++i]);
        }
        alioquin si (   i + I < argc
                     && strcmp(argv[i], "-gyrus") == ZEPHYRUM)
        {
            gyrus = (f32)atof(argv[++i]);
        }
        alioquin si (   i + I < argc
                     && strcmp(argv[i], "-inclinatio") == ZEPHYRUM)
        {
            inclinatio = (f32)atof(argv[++i]);
        }
        alioquin si (   i + I < argc
                     && strcmp(argv[i], "-clivus") == ZEPHYRUM)
        {
            clivus = atof(argv[++i]) / 100.0;
        }
        alioquin si (   i + I < argc
                     && strcmp(argv[i], "-propius") == ZEPHYRUM)
        {
            propius = (f32)atof(argv[++i]);
        }
        alioquin
        {
            fprintf(stderr,
                "usus: muri_specimen [-anguli] [-clivus N] [-o VIA] "
                "[-aetas N] [-gyrus G] [-inclinatio G] [-propius F] "
                "[-clavis] [-planus] [-clausa] [-tectum] [-nudus] "
                "[-murus N]\n");
            redde II;
        }
    }
    piscina  = piscina_generare_dynamicum("muri_specimen", 1 << 24);
    s        = statua_structor_creare(piscina);
    tegulae = (MuriMateria*)piscina_allocare(piscina,
        magnitudo(*tegulae));
    c = (MuriConsilium*)piscina_allocare(piscina, magnitudo(*c));
    forma.lapides = IV;
    forma.iunctura = IUNCTURA;
    forma.cellula = p.lapis.cellula;
    forma.ordo_altitudo = p.ordo_altitudo;
    forma.inaequalitas = 0.6;
    si (   !s || !tegulae || !c || aetas < ZEPHYRUM
        || aetas > MURI_AETATES || !(propius > 0.0f)
        || !muri_materia_quadrata_generare(piscina, NIHIL, 0.0f, VII,
               &forma, tegulae)
        || !muri_statua_materias_parare(s, &TOFUS, FALSUM,
               planus ? NIHIL : tegulae, &materiae)
        || !muri_statua_cuneos_parare(s, &TOFUS,
               planus ? NIHIL : tegulae, IUNCTURA * 2.0, &materiae))
    {
        fprintf(stderr, "muri_specimen: materiae fractae\n");
        redde I;
    }
    humus = statua_structor_materia(s, 128.0f, 140.0f, 98.0f, VERUM);
    si (!nudus)
    {
        _solum_addere(s, humus, &clivus);
    }
    si (clausa)
    {
        materiae.clausura.strata  = II;
        materiae.clausura.tecta   = tectum;
        materiae.clausura.iuncta  = VERUM;
        materiae.clausura.tabula  = statua_structor_materia(s, 34.0f,
            27.0f, 22.0f, VERUM);
    }
    imbrex = statua_structor_materia(s, 150.0f, 84.0f, 58.0f, VERUM);
    memset(&numeri, ZEPHYRUM, magnitudo(numeri));
    per (i = ZEPHYRUM; i < III; i++)
    {
        MuriPraecepta q = p;

        si (solus >= ZEPHYRUM && solus != i)
        {
            perge;
        }
        si (i == I)
        {
            _transitus(c, 10.0, 4.0);
            q.ordines      = XVIII;
            q.fines_recti  = VERUM;
            q.crassitudo   = 2.0;
        }
        alioquin
        {
            _domus(c, i ? 14.0 : -3.0, i == ZEPHYRUM);
            si (anguli)
            {
                q.angulares.longior    = 1.5;
                q.angulares.brevior    = 0.75;
                q.angulares.aperturae  = VERUM;
            }
            si (anguli && i)
            {
                /* limina recta: ostium et fenestrae */
                c->arcus_numerus                 = ZEPHYRUM;
                c->fenestrae_numerus             = III;
                c->fenestrae[ZEPHYRUM].s         = 6.5;
                c->fenestrae[ZEPHYRUM].latitudo  = 0.75;
                c->fenestrae[ZEPHYRUM].imum      = -I;
                c->fenestrae[ZEPHYRUM].summum    = V;
                c->fenestrae[I].s                = 3.0;
                c->fenestrae[I].latitudo         = 0.45;
                c->fenestrae[I].imum             = XIV;
                c->fenestrae[I].summum           = XVI;
                c->fenestrae[II]                 = c->fenestrae[I];
                c->fenestrae[II].s               = 10.0;
            }
        }
        si (clivus > 0.0)
        {
            _in_clivum(c, &q, &clivus, i != I);
        }
        si (!_addere(s, &materiae, c, &q, &clivus, aetas,
            clavis && !i, tectum && i != I ? imbrex : -I, &numeri,
            piscina))
        {
            fprintf(stderr, "muri_specimen: murus %d fractus\n", i);
            redde I;
        }
        printf("murus %d: facies %u, cunei %u\n", i, numeri.facies,
            numeri.cunei);
    }
    statua = statua_structor_finire(s);
    si (   !statua || !_pingere(statua, gyrus, inclinatio, propius, via,
            piscina))
    {
        fprintf(stderr, "muri_specimen: pictura fracta\n");
        redde I;
    }
    printf("%s: %u triangula (%s)\n", via, statua->indicum / III,
        provenientia_muri_specimen.commissum);
    piscina_destruere(piscina);
    redde ZEPHYRUM;
}
