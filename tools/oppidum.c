/* oppidum.c - oppidum in clivo desuper pingere et enumerare (oppidum.h)
 *
 * Usus:
 *       oppidum pingere -o VIA.png [optiones]
 *       oppidum enumerare [optiones]
 *       oppidum iudicare [-semina N] [optiones]
 *
 *   pingere    situs desuper visus: humus (umbra, lineae aequae
 *              altitudinis per IV unitates), viae, scalae, area, tecta,
 *              muri, arcus, ostia cellarum
 *   enumerare  numeri: domus per seriem, scalae, muri, arcus, tempus
 *   iudicare   vitia (oppidum_iudicium.h) N seminum deinceps; exitus I
 *              si quod vitium est
 *
 * Optiones:
 *       -semen N       semen oppidi et collis (ordinarium I)
 *       -collis N      semen collis solius
 *       -latitudo N  -longitudo N  -viae N  -turris N  -suburbium N
 *       -gradus N      solum quae ad gradum N aedificata sunt (0 .. III)
 *       -scala N       pixela per unitatem mundi (ordinarium VI)
 */

#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "imago_typus.h"
#include "imago_png.h"
#include "oppidum.h"
#include "oppidum_clivus.h"
#include "oppidum_iudicium.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define U            OPPIDUM_UNITAS

/* pars mundi picta */
#define SINISTRA     (-100)
#define DEXTRA       100
#define SUMMUM       (-16)
#define IMUM         136

nomen structura {
    constans character* exitus;
      OppidumPraecepta  praecepta;
         OppidumClivus  clivus;
                   i32  gradus;
                   s32  scala;
                   s32  semina;
} Optiones;

nomen structura {
      Imago  imago;
        s32  scala;
} Tabula;

interior vacuum
_pixelum (
    Tabula* t,
       s32  x,
       s32  y,
   integer  r,
   integer  g,
   integer  b)
{
    i8* p;

    si (   x < ZEPHYRUM || y < ZEPHYRUM || x >= (s32)t->imago.latitudo
        || y >= (s32)t->imago.altitudo)
    {
        redde;
    }
    p = t->imago.pixela + ((memoriae_index)y * t->imago.latitudo
        + (memoriae_index)x) * IV;
    p[ZEPHYRUM]  = (i8)r;
    p[I]         = (i8)g;
    p[II]        = (i8)b;
    p[III]       = 255;
}

interior s32
_ad_x (
    constans Tabula* t,
                s32  x)
{
    redde (x - SINISTRA * U) * t->scala / U;
}

interior s32
_ad_y (
    constans Tabula* t,
                s32  z)
{
    redde (z - SUMMUM * U) * t->scala / U;
}

interior vacuum
_humum_pingere (
              Tabula* t,
    constans Oppidum* o)
{
    s32 i;
    s32 j;

    per (j = ZEPHYRUM; j < (s32)t->imago.altitudo; j++)
    {
        per (i = ZEPHYRUM; i < (s32)t->imago.latitudo; i++)
        {
            s32 x = SINISTRA * U + i * U / t->scala;
            s32 z = SUMMUM * U + j * U / t->scala;
            s32 h = oppidum_solum(o, x, z);
            s32 e = oppidum_solum(o, x + U / II, z);
            s32 a = oppidum_solum(o, x, z + U / II);
            s32 l = 168 + (h - e) * XXXII / U - (h - a) * XXXII / U
                + h / U / II;

            si (h / (IV * U) != e / (IV * U) || h / (IV * U) != a
                / (IV * U))
            {
                l -= XXV;
            }
            l = l < XXX ? XXX : l > 235 ? 235 : l;
            _pixelum(t, i, j, (integer)(l - XVI), (integer)l,
                (integer)(l - XXX));
        }
    }
}

/* quadrangulum convexum plenum */
interior vacuum
_quadrangulum (
          Tabula* t,
    constans s32* x,
    constans s32* z,
         integer  r,
         integer  g,
         integer  b)
{
    s32 p_x[IV];
    s32 p_y[IV];
    s32 a = 100000;
    s32 u = -100000;
    s32 s = 100000;
    s32 m = -100000;
    s32 i;
    s32 j;
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        p_x[k] = _ad_x(t, x[k]);
        p_y[k] = _ad_y(t, z[k]);
        a = p_x[k] < a ? p_x[k] : a;
        u = p_x[k] > u ? p_x[k] : u;
        s = p_y[k] < s ? p_y[k] : s;
        m = p_y[k] > m ? p_y[k] : m;
    }
    per (j = s; j <= m; j++)
    {
        per (i = a; i <= u; i++)
        {
            b32 sinister = VERUM;
            b32 dexter   = VERUM;

            per (k = ZEPHYRUM; k < IV; k++)
            {
                s32 n = (k + I) & III;
                s32 c = (p_x[n] - p_x[k]) * (j - p_y[k])
                    - (p_y[n] - p_y[k]) * (i - p_x[k]);

                sinister  = sinister && c >= ZEPHYRUM;
                dexter    = dexter && c <= ZEPHYRUM;
            }
            si (sinister || dexter)
            {
                _pixelum(t, i, j, r, g, b);
            }
        }
    }
}

interior vacuum
_linea (
    Tabula* t,
       s32  x0,
       s32  z0,
       s32  x1,
       s32  z1,
       s32  crassitudo,
   integer  l)
{
    s32 a = _ad_x(t, x0);
    s32 b = _ad_y(t, z0);
    s32 c = _ad_x(t, x1);
    s32 d = _ad_y(t, z1);
    s32 n = abs(c - a) > abs(d - b) ? abs(c - a) : abs(d - b);
    s32 k;
    s32 i;
    s32 j;

    per (k = ZEPHYRUM; k <= n; k++)
    {
        s32 x = a + (c - a) * k / (n > ZEPHYRUM ? n : I);
        s32 y = b + (d - b) * k / (n > ZEPHYRUM ? n : I);

        per (j = ZEPHYRUM; j < crassitudo; j++)
        {
            per (i = ZEPHYRUM; i < crassitudo; i++)
            {
                _pixelum(t, x + i - crassitudo / II, y + j - crassitudo
                    / II, l, l, l);
            }
        }
    }
}

interior vacuum
_ambitus (
          Tabula* t,
    constans s32* x,
    constans s32* z,
             s32  crassitudo,
         integer  l)
{
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 n = (k + I) & III;

        _linea(t, x[k], z[k], x[n], z[n], crassitudo, l);
    }
}

interior vacuum
_taeniam_pingere (
                    Tabula* t,
    constans OppidumTaenia* v)
{
    s32 k;

    per (k = ZEPHYRUM; k + I < v->puncta; k++)
    {
        s32 x[IV];
        s32 z[IV];
        b32 linea = v->genus == OPPIDUM_SCALAE && k % II;

        x[ZEPHYRUM]  = v->a_x[k];
        x[I]         = v->b_x[k];
        x[II]        = v->b_x[k + I];
        x[III]       = v->a_x[k + I];
        z[ZEPHYRUM]  = v->a_z[k];
        z[I]         = v->b_z[k];
        z[II]        = v->b_z[k + I];
        z[III]       = v->a_z[k + I];
        _quadrangulum(t, x, z, linea ? 150 : 226, linea ? 130 : 208,
            linea ? 104 : 170);
    }
}

/* tectum: pars superior obscurior, inferior clarior; altitudo
 * cornicis supra viam inferiorem claritatem mutat */
interior vacuum
_aedificium_pingere (
                        Tabula* t,
    constans OppidumAedificium* a)
{
    s32 x[IV];
    s32 z[IV];
    integer l = 150 + (integer)((a->cornix - a->limen_superum) / U)
        * III;

    si (a->genus == OPPIDUM_DOMUS || a->genus == OPPIDUM_ECCLESIA)
    {
        integer r = a->genus == OPPIDUM_ECCLESIA ? l : l + XXX;
        integer b = a->genus == OPPIDUM_ECCLESIA ? l + XL : l - XXX;

        _quadrangulum(t, a->x, a->z, r, l, b);
        memcpy(x, a->x, magnitudo(x));
        memcpy(z, a->z, magnitudo(z));
        si (a->tectum == OPPIDUM_TECTUM_TRANSVERSUM)
        {
            x[I]   = (x[ZEPHYRUM] + x[I]) / II;
            z[I]   = (z[ZEPHYRUM] + z[I]) / II;
            x[II]  = (x[II] + x[III]) / II;
            z[II]  = (z[II] + z[III]) / II;
        }
        alioquin
        {
            x[III]  = (x[ZEPHYRUM] + x[III]) / II;
            z[III]  = (z[ZEPHYRUM] + z[III]) / II;
            x[II]   = (x[I] + x[II]) / II;
            z[II]   = (z[I] + z[II]) / II;
        }
        si (a->tectum != OPPIDUM_TECTUM_PRONUM)
        {
            _quadrangulum(t, x, z, r - XXXVI, l - XXXVI, b - XXXVI);
        }
        _ambitus(t, a->x, a->z, I, XL);
        redde;
    }
    _quadrangulum(t, a->x, a->z, LXXXVIII, LXXXVIII, XCVI);
    _ambitus(t, a->x, a->z, II, XVI);
}

interior vacuum
_pingere (
              Tabula* t,
    constans Oppidum* o,
                 i32  gradus)
{
    s32 k;

    _humum_pingere(t, o);
    si (o->area.adest)
    {
        _quadrangulum(t, o->area.x, o->area.z, 238, 224, 190);
        _ambitus(t, o->area.x, o->area.z, I, XC);
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        si (o->taeniae[k].gradus <= gradus)
        {
            _taeniam_pingere(t, &o->taeniae[k]);
        }
    }
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        si (o->aedificia[k].gradus <= gradus)
        {
            _aedificium_pingere(t, &o->aedificia[k]);
        }
    }
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        constans OppidumMurus* m = &o->muri[k];

        si (m->gradus <= gradus)
        {
            _linea(t, m->x[ZEPHYRUM], m->z[ZEPHYRUM], m->x[I], m->z[I],
                m->crassitudo * t->scala / U, m->genus == OPPIDUM_MOENIA
                    ? XX : LXX);
        }
    }
    per (k = ZEPHYRUM; k < o->arcuum; k++)
    {
        si (o->arcus[k].gradus <= gradus)
        {
            _quadrangulum(t, o->arcus[k].x, o->arcus[k].z, 200, 90, 70);
        }
    }
    per (k = ZEPHYRUM; k < o->cellarum; k++)
    {
        _linea(t, o->cellae[k].x - U, o->cellae[k].z, o->cellae[k].x
            + U, o->cellae[k].z, V, ZEPHYRUM);
    }
}

interior vacuum
_enumerare (
    constans Oppidum* o,
                 f64  tempus)
{
    s32 series[OPPIDUM_VIARUM_MAXIMUM + II];
    s32 domus     = ZEPHYRUM;
    s32 scalae    = ZEPHYRUM;
    s32 altissima = ZEPHYRUM;
    s32 k;

    memset(series, ZEPHYRUM, magnitudo(series));
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a = &o->aedificia[k];

        si (a->genus == OPPIDUM_DOMUS)
        {
            domus++;
            series[a->series + I]++;
            si (a->cornix - a->limen_inferum > altissima)
            {
                altissima = a->cornix - a->limen_inferum;
            }
        }
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        si (o->taeniae[k].genus == OPPIDUM_SCALAE)
        {
            scalae++;
        }
    }
    printf("semen %u  domus %d (", (insignatus integer)
        o->praecepta.semen, (integer)domus);
    per (k = I; k <= o->praecepta.viae + I; k++)
    {
        printf("%d ", (integer)series[k]);
    }
    printf("extra %d)  scalae %d  muri %d  arcus %d  cellae %d  area "
        "%d  porta %d  altissima %.1f  %.1f ms\n",
        (integer)series[ZEPHYRUM], (integer)scalae, (integer)o->murorum,
        (integer)o->arcuum, (integer)o->cellarum,
        (integer)o->area.adest, (integer)o->latus_portae,
        (f64)altissima / (f64)U, tempus);
}

interior b32
_optiones_legere (
        integer  argc,
     character** argv,
       Optiones* q)
{
    integer k;

    q->exitus        = NIHIL;
    q->praecepta     = oppidum_praecepta_ordinaria();
    q->clivus.semen  = I;
    q->gradus        = OPPIDUM_GRADUUM;
    q->scala         = VI;
    q->semina        = I;
    per (k = II; k + I < argc; k += II)
    {
        constans character* n = argv[k];
        s32 v                 = (s32)atoi(argv[k + I]);

        si (strcmp(n, "-o") == ZEPHYRUM)
        {
            q->exitus = argv[k + I];
        }
        alioquin si (strcmp(n, "-semen") == ZEPHYRUM)
        {
            q->praecepta.semen  = (i32)v;
            q->clivus.semen     = (i32)v;
        }
        alioquin si (strcmp(n, "-collis") == ZEPHYRUM)
        {
            q->clivus.semen = (i32)v;
        }
        alioquin si (strcmp(n, "-latitudo") == ZEPHYRUM)
        {
            q->praecepta.latitudo = v;
        }
        alioquin si (strcmp(n, "-longitudo") == ZEPHYRUM)
        {
            q->praecepta.longitudo = v;
        }
        alioquin si (strcmp(n, "-viae") == ZEPHYRUM)
        {
            q->praecepta.viae = v;
        }
        alioquin si (strcmp(n, "-turris") == ZEPHYRUM)
        {
            q->praecepta.turris = v;
        }
        alioquin si (strcmp(n, "-suburbium") == ZEPHYRUM)
        {
            q->praecepta.suburbium = v;
        }
        alioquin si (strcmp(n, "-semina") == ZEPHYRUM && v > ZEPHYRUM)
        {
            q->semina = v;
        }
        alioquin si (strcmp(n, "-gradus") == ZEPHYRUM)
        {
            q->gradus = (i32)v;
        }
        alioquin si (strcmp(n, "-scala") == ZEPHYRUM && v > ZEPHYRUM
            && v <= XX)
        {
            q->scala = v;
        }
        alioquin
        {
            redde FALSUM;
        }
    }
    redde k == argc;
}

/* Redde: summa vitiorum */
interior s32
_iudicare (
     Piscina* piscina,
    Optiones* q)
{
    s32 summa = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < q->semina; k++)
    {
        PiscinaNotatio   ante = piscina_notare(piscina);
        OppidumIudicium  i;
        Oppidum*         o    = oppidum_struere(piscina, &q->praecepta,
            oppidum_clivi_altitudo, &q->clivus);

        si (!o || !oppidum_iudicare(piscina, o, &i))
        {
            redde I;
        }
        si (oppidum_iudicii_vitia(&i) || q->semina <= X)
        {
            printf("semen %u  domus %d: pendent %d  sepultae %d  "
                "secant %d  depressae %d  viae clausae %d  sine aditu "
                "%d  portae clausae %d  obrutae %d  arcus humiles "
                "%d\n", (insignatus integer)q->praecepta.semen,
                (integer)i.domus, (integer)i.pendentes,
                (integer)i.sepultae, (integer)i.secantes,
                (integer)i.depressae, (integer)i.viae_clausae,
                (integer)i.inattingibiles, (integer)i.portae_clausae,
                (integer)i.viae_obrutae, (integer)i.arcus_humiles);
            si (i.viae_clausae + i.viae_obrutae > ZEPHYRUM)
            {
                printf("    prima clausa: %.1f, %.1f\n", (f64)i.clausa_x
                    / (f64)U, (f64)i.clausa_z / (f64)U);
            }
        }
        summa += oppidum_iudicii_vitia(&i);
        q->praecepta.semen++;
        q->clivus.semen++;
        piscina_reficere(piscina, ante);
    }
    printf("semina %d, vitia %d\n", (integer)q->semina,
        (integer)summa);
    redde summa;
}

integer
principale (
      integer  argc,
    character** argv)
{
    Piscina* piscina;
    Oppidum* o;
    Optiones q;
    clock_t initium;
    b32 pingit;
    integer exitus = ZEPHYRUM;

    si (   argc < II || !_optiones_legere(argc, argv, &q)
        || (strcmp(argv[I], "pingere") && strcmp(argv[I], "enumerare")
            && strcmp(argv[I], "iudicare")))
    {
        fprintf(stderr, "usus: oppidum pingere -o VIA.png | enumerare | iudicare "
            "[-semen N] [-collis N] [-latitudo N] [-longitudo N] "
            "[-viae N] [-turris N] [-suburbium N] [-gradus N] "
            "[-scala N]\n");
        redde II;
    }
    pingit = strcmp(argv[I], "pingere") == ZEPHYRUM;
    si (pingit && !q.exitus)
    {
        fprintf(stderr, "oppidum: -o deest\n");
        redde II;
    }
    piscina  = piscina_generare_dynamicum("oppidum", M * M * IV);
    si (strcmp(argv[I], "iudicare") == ZEPHYRUM)
    {
        exitus = _iudicare(piscina, &q) ? I : ZEPHYRUM;
        piscina_destruere(piscina);
        redde exitus;
    }
    initium  = clock();
    o        = oppidum_struere(piscina, &q.praecepta,
        oppidum_clivi_altitudo, &q.clivus);
    si (!o)
    {
        fprintf(stderr, "oppidum: praecepta extra fines\n");
        piscina_destruere(piscina);
        redde I;
    }
    _enumerare(o, (f64)(clock() - initium) * 1000.0
        / (f64)CLOCKS_PER_SEC);
    si (pingit)
    {
        Tabula t;

        t.scala           = q.scala;
        t.imago.latitudo  = (i32)((DEXTRA - SINISTRA) * q.scala);
        t.imago.altitudo  = (i32)((IMUM - SUMMUM) * q.scala);
        t.imago.pixela    = (i8*)piscina_allocare(piscina,
            (memoriae_index)t.imago.latitudo * t.imago.altitudo * IV);
        _pingere(&t, o, q.gradus);
        si (!imago_png_scribere(&t.imago, q.exitus, piscina).successus)
        {
            fprintf(stderr, "oppidum: %s non scriptum\n", q.exitus);
            exitus = I;
        }
    }
    piscina_destruere(piscina);
    redde exitus;
}
