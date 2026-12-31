/* oppidum.c - oppidum in clivo desuper pingere et enumerare (oppidum.h)
 *
 * Usus:
 *       oppidum pingere -o VIA.png [optiones]
 *       oppidum enumerare [optiones]
 *       oppidum iudicare [-semina N] [optiones]
 *       oppidum metiri [-semina N] [optiones]
 *
 *   pingere    situs desuper visus: humus (umbra, lineae aequae
 *              altitudinis per IV unitates), viae, scalae, area, tecta,
 *              muri, arcus, ostia cellarum
 *   enumerare  numeri: domus per seriem, scalae, muri, arcus, tempus
 *   iudicare   vitia (oppidum_iudicium.h) N seminum deinceps; exitus I
 *              si quod vitium est
 *   metiri     clivus sub parietibus, latera domuum, domus simul visae e
 *              valle et e viis: N seminum deinceps
 *
 * Optiones:
 *       -semen N       semen oppidi et collis (ordinarium I)
 *       -collis N      semen collis solius
 *       -latitudo N  -longitudo N  -viae N  -turris N  -suburbium N
 *       -via-ultima N (ubi via carraria desinat, x a turri)
 *       -gradus N      solum quae ad gradum N aedificata sunt (0 .. III)
 *       -scala N       pixela per unitatem mundi (ordinarium VI)
 */

#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "statua_concursus.h"
#include "imago_typus.h"
#include "imago_png.h"
#include "oppidum.h"
#include "oppidum_statua.h"
#include "oppidum_apparatus.h"
#include "oppidum_clivus.h"
#include "oppidum_iudicium.h"
#include "oppidum_rete.h"
#include <math.h>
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
      Imago imago;
        s32 scala;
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

            si (   h / (IV * U) != e / (IV * U) || h / (IV * U) != a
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
        p_x[k]  = _ad_x(t, x[k]);
        p_y[k]  = _ad_y(t, z[k]);
        a       = p_x[k] < a ? p_x[k] : a;
        u       = p_x[k] > u ? p_x[k] : u;
        s       = p_y[k] < s ? p_y[k] : s;
        m       = p_y[k] > m ? p_y[k] : m;
    }
    per (j = s; j <= m; j++)
    {
        per (i = a; i <= u; i++)
        {
            b32 sinister  = VERUM;
            b32 dexter    = VERUM;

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
    s32 domus      = ZEPHYRUM;
    s32 scalae     = ZEPHYRUM;
    s32 altissima  = ZEPHYRUM;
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
        integer   argc,
      character** argv,
       Optiones*  q)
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
                       s32  v = (s32)atoi(argv[k + I]);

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
        alioquin si (strcmp(n, "-via-ultima") == ZEPHYRUM)
        {
            q->praecepta.via_ultima = v;
        }
        alioquin si (strcmp(n, "-semina") == ZEPHYRUM && v > ZEPHYRUM)
        {
            q->semina = v;
        }
        alioquin si (strcmp(n, "-gradus") == ZEPHYRUM)
        {
            q->gradus = (i32)v;
        }
        alioquin si (   strcmp(n, "-scala") == ZEPHYRUM && v > ZEPHYRUM
                     && v                   <= XX)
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

#define CLIVORUM  262144

nomen structura {
    f64 clivi[CLIVORUM];    /* per murum: casus soli per unitatem */
    s32 omissi;             /* ultra CLIVORUM: numquam taciti */
    f64 maximus_domus;
    f64 maximus_portae;
    f64 maximus_moenium;
    f64 maximus_intra;      /* per unitatem quamque muri cuiusvis */
    i32 semen_maximi;
    s32 clivorum;
    f64 frons_minima;
    f64 frons_maxima;
    f64 longitudo_maxima;
    f64 paries_maximus;     /* a pede ad cornicem */
    s32 domus_maximae;
    s32 e_valle;            /* domus visae, maximum seminum */
    s32 e_via;
    f64 e_via_summa;
    s32 stationes;
} Mensurae;

interior f64
_maximum (
    f64 a,
    f64 b)
{
    redde a > b ? a : b;
}

interior f64
_minimum (
    f64 a,
    f64 b)
{
    redde a < b ? a : b;
}

interior f64
_longitudo_plana (
    f64 x,
    f64 z)
{
    redde sqrt(x * x + z * z);
}

interior s32
_summum (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

interior integer
_minor_prius (
    constans vacuum* a,
    constans vacuum* b)
{
    f64 u = *(constans f64*)a;
    f64 v = *(constans f64*)b;

    redde u < v ? -1 : u > v ? 1 : 0;
}

interior b32
_in_aedificio (
    constans OppidumAedificium* a,
                           f64  x,
                           f64  z)
{
    s32 k;
    s32 dextra    = ZEPHYRUM;
    s32 sinistra  = ZEPHYRUM;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        s32 j = (k + I) & III;
        f64 c = ((f64)a->x[j] - a->x[k]) * (z - a->z[k])
            - ((f64)a->z[j] - a->z[k]) * (x - a->x[k]);

        si (c > 0.0)
        {
            dextra++;
        }
        si (c < 0.0)
        {
            sinistra++;
        }
    }
    redde !dextra || !sinistra;
}

/* linea recta ab oculo ad punctum domus 'propria' libera? Domus obstant
 * usque ad cornicem et dimidium fastigium, solum quoque */
interior b32
_libera (
    constans Oppidum* o,
        constans f64* oculus,
        constans f64* punctum,
                 s32  propria)
{
    f64 d_x    = punctum[ZEPHYRUM] - oculus[ZEPHYRUM];
    f64 d_y    = punctum[I] - oculus[I];
    f64 d_z    = punctum[II] - oculus[II];
    f64 longa  = sqrt(d_x * d_x + d_z * d_z);
    s32 n      = (s32)(longa / (f64)U) + I;
    s32 k;
    s32 j;

    per (k = I; k < n; k++)
    {
        f64 t = (f64)k / (f64)n;
        f64 x = oculus[ZEPHYRUM] + d_x * t;
        f64 y = oculus[I] + d_y * t;
        f64 z = oculus[II] + d_z * t;

        si (y < (f64)oppidum_solum(o, (s32)x, (s32)z))
        {
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < o->aedificiorum; j++)
        {
            constans OppidumAedificium* a = &o->aedificia[j];

            si (   j != propria
                && y < (f64)(a->cornix + a->fastigium / II)
                && _in_aedificio(a, x, z))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* quot aedificia ex oculo videantur: anguli et media latera, sub
 * cornice et medio pariete, paulum extra parietem */
/* pes muri ab a ad b: casus totus per longitudinem, et maximus per
 * singulas unitates. maximus generis augetur */
interior vacuum
_clivum_addere (
    constans Oppidum* o,
            Mensurae* m,
                 s32  a_x,
                 s32  a_z,
                 s32  b_x,
                 s32  b_z,
                 f64* maximus)
{
    f64 longa  = _longitudo_plana((f64)(b_x - a_x), (f64)(b_z - a_z));
    s32 n      = (s32)(longa / (f64)U) + I;
    f64 clivus;
    s32 k;

    si (longa < (f64)U)
    {
        redde;
    }
    clivus = fabs((f64)(oppidum_solum(o, b_x, b_z)
        - oppidum_solum(o, a_x, a_z))) / longa;
    si (m->clivorum < CLIVORUM)
    {
        m->clivi[m->clivorum++] = clivus;
    }
    alioquin
    {
        m->omissi++;
    }
    *maximus = _maximum(*maximus, clivus);
    per (k = ZEPHYRUM; k < n; k++)
    {
        s32 u_x = a_x + (b_x - a_x) * k / n;
        s32 u_z = a_z + (b_z - a_z) * k / n;
        s32 v_x = a_x + (b_x - a_x) * (k + I) / n;
        s32 v_z = a_z + (b_z - a_z) * (k + I) / n;
        f64 casus_unus = fabs((f64)(oppidum_solum(o, v_x, v_z)
            - oppidum_solum(o, u_x, u_z))) * (f64)n / longa;

        si (casus_unus > m->maximus_intra)
        {
            m->maximus_intra  = casus_unus;
            m->semen_maximi   = o->praecepta.semen;
        }
    }
}

interior s32
_visa (
    constans Oppidum* o,
        constans f64* oculus)
{
    s32 summa = ZEPHYRUM;
    s32 j;

    per (j = ZEPHYRUM; j < o->aedificiorum; j++)
    {
        constans OppidumAedificium* a = &o->aedificia[j];
        f64 m_x = (f64)(a->x[0] + a->x[1] + a->x[2] + a->x[3]) / 4.0;
        f64 m_z = (f64)(a->z[0] + a->z[1] + a->z[2] + a->z[3]) / 4.0;
        s32 k;
        b32 visum = FALSUM;

        per (k = ZEPHYRUM; k < XVI && !visum; k++)
        {
            s32 i = (k >> I) & III;
            s32 l = (i + (k & I)) & III;
            f64 punctum[III];

            punctum[ZEPHYRUM]  = ((f64)a->x[i] + a->x[l]) / 2.0;
            punctum[II]        = ((f64)a->z[i] + a->z[l]) / 2.0;
            punctum[ZEPHYRUM]  += (punctum[ZEPHYRUM] - m_x) * 0.05;
            punctum[II]        += (punctum[II] - m_z) * 0.05;
            punctum[I]         = k < VIII ? (f64)a->cornix
                : ((f64)a->cornix + a->limen_inferum) / 2.0;
            visum = _libera(o, oculus, punctum, j);
        }
        summa += visum ? I : ZEPHYRUM;
    }
    redde summa;
}

interior vacuum
_unum_metiri (
    constans Oppidum* o,
            Mensurae* m)
{
    f64 oculus[III];
    s32 j;
    s32 k;

    per (j = ZEPHYRUM; j < o->aedificiorum; j++)
    {
        constans OppidumAedificium* a = &o->aedificia[j];

        si (a->genus != OPPIDUM_DOMUS)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < IV; k++)
        {
            s32 i     = (k + I) & III;
            f64 longa = _longitudo_plana((f64)(a->x[i] - a->x[k]),
                (f64)(a->z[i] - a->z[k]));

            si (longa < (f64)U)
            {
                perge;
            }
            longa /= (f64)U;
            si (k & I)
            {
                m->longitudo_maxima = _maximum(m->longitudo_maxima,
                    longa);
            }
            alioquin
            {
                m->frons_minima = _minimum(m->frons_minima, longa);
                m->frons_maxima = _maximum(m->frons_maxima, longa);
            }
            m->paries_maximus = _maximum(m->paries_maximus,
                (f64)(a->cornix - a->pes[k]) / (f64)U);
        }
    }
    per (j = ZEPHYRUM; j < o->aedificiorum; j++)
    {
        constans OppidumAedificium* a = &o->aedificia[j];

        per (k = ZEPHYRUM; k < IV; k++)
        {
            s32 i = (k + I) & III;

            _clivum_addere(o, m, a->x[k], a->z[k], a->x[i], a->z[i],
                a->genus == OPPIDUM_DOMUS ? &m->maximus_domus
                    : &m->maximus_portae);
        }
    }
    per (j = ZEPHYRUM; j < o->murorum; j++)
    {
        constans OppidumMurus* w = &o->muri[j];

        _clivum_addere(o, m, w->x[ZEPHYRUM], w->z[ZEPHYRUM], w->x[I],
            w->z[I], &m->maximus_moenium);
    }
    m->domus_maximae = _summum(m->domus_maximae, o->aedificiorum);
    /* e valle: CC unitates a turri, oculus III supra solum */
    oculus[ZEPHYRUM]  = 0.0;
    oculus[II]        = 204.0 * U;
    oculus[I]         = (f64)oppidum_solum(o, ZEPHYRUM, 204 * U)
        + 9.0 * U;
    m->e_valle        = _summum(m->e_valle, _visa(o, oculus));
    per (j = ZEPHYRUM; j < o->taeniarum; j++)
    {
        constans OppidumTaenia* t = &o->taeniae[j];

        si (t->genus != OPPIDUM_VIA)
        {
            perge;
        }
        per (k = VI; k < t->puncta; k += XII)
        {
            s32 n;

            oculus[ZEPHYRUM]  = ((f64)t->a_x[k] + t->b_x[k]) / 2.0;
            oculus[II]        = ((f64)t->a_z[k] + t->b_z[k]) / 2.0;
            oculus[I]         = (f64)t->y[k] + 3.0 * U;
            n                 = _visa(o, oculus);
            m->e_via          = _summum(m->e_via, n);
            m->e_via_summa    += (f64)n;
            m->stationes++;
        }
    }
}

interior b32
_metiri (
     Piscina* piscina,
    Optiones* q)
{
    Mensurae* m = (Mensurae*)piscina_allocare(piscina,
        magnitudo(Mensurae));
    s32 k;

    memset(m, 0, magnitudo(Mensurae));
    m->frons_minima = 1.0e9;
    per (k = ZEPHYRUM; k < q->semina; k++)
    {
        PiscinaNotatio  ante = piscina_notare(piscina);
               Oppidum* o    = oppidum_struere(piscina,
                   &q->praecepta,
                   oppidum_clivi_altitudo, &q->clivus);

        si (!o)
        {
            redde FALSUM;
        }
        _unum_metiri(o, m);
        q->praecepta.semen++;
        q->clivus.semen++;
        piscina_reficere(piscina, ante);
    }
    si (!m->clivorum || !m->stationes)
    {
        redde FALSUM;
    }
    qsort(m->clivi, (memoriae_index)m->clivorum, magnitudo(f64),
        _minor_prius);
    printf("clivus sub pariete: medius %.2f  nonaginta centesimae %.2f  "
        "maximus %.2f  (muri %d)\n", m->clivi[m->clivorum / II],
        m->clivi[m->clivorum * 9 / 10], m->clivi[m->clivorum - I],
        (integer)m->clivorum);
    printf("maximi: domus %.2f  turris, ecclesia, portae %.2f  moenia "
        "%.2f; per unitatem unam %.2f (semen %u); omissi %d\n",
        m->maximus_domus, m->maximus_portae, m->maximus_moenium,
        m->maximus_intra, (insignatus integer)m->semen_maximi,
        (integer)m->omissi);
    printf("frontes %.1f .. %.1f  latera usque ad %.1f  parietes usque "
        "ad %.1f\n", m->frons_minima, m->frons_maxima,
        m->longitudo_maxima, m->paries_maximus);
    printf("aedificia usque ad %d  visa: e valle %d, e via usque ad %d, "
        "fere %.1f (stationes %d)\n", (integer)m->domus_maximae,
        (integer)m->e_valle, (integer)m->e_via,
        m->e_via_summa / (f64)m->stationes, (integer)m->stationes);
    redde VERUM;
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
         PiscinaNotatio  ante = piscina_notare(piscina);
        OppidumIudicium  i;
                Oppidum* o    = oppidum_struere(piscina,
                    &q->praecepta,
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


/* ==================================================
 * Rete: vitia, et altitudines contra superficiem quae calcatur
 * ================================================== */

/* altitudo tabulae gressus (aut soli) ad (x, z), quae ad y proxima */
interior f32
_calcata (
    constans OppidumPars* partes,
                     i32  numerus,
        constans Oppidum* o,
                     f32  x,
                     f32  z,
                     f32  y)
{
    f32 optima = (f32)oppidum_solum(o, (s32)(x * (f32)U), (s32)(z
        * (f32)U)) / (f32)U;
    i32 k;
    i32 i;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        constans Statua* s = partes[k].gressus;

        per (i = ZEPHYRUM; s && i + II < s->indicum; i += III)
        {
            constans f32* a = &s->positiones[III * s->indices[i]];
            constans f32* b = &s->positiones[III * s->indices[i + I]];
            constans f32* c = &s->positiones[III * s->indices[i + II]];
                     f32  d = (b[0] - a[0]) * (c[2] - a[2])
                         - (c[0] - a[0]) * (b[2] - a[2]);
            f32 u;
            f32 v;
            f32 h;

            si (fabs((f64)d) < 1e-6)
            {
                perge;
            }
            u = ((x - a[0]) * (c[2] - a[2]) - (c[0] - a[0]) * (z
                - a[2])) / d;
            v = ((b[0] - a[0]) * (z - a[2]) - (x - a[0]) * (b[2]
                - a[2])) / d;
            si (u < 0.0f || v < 0.0f || u + v > 1.0f)
            {
                perge;
            }
            h = a[1] + u * (b[1] - a[1]) + v * (c[1] - a[1]);
            si (fabs((f64)(h - y)) < fabs((f64)(optima - y)))
            {
                optima = h;
            }
        }
    }
    redde optima;
}

interior s32
_rete (
     Piscina* piscina,
    Optiones* q)
{
    s32 summa      = ZEPHYRUM;
    s32 stationes[VI];
    s32 res[APPARATUS_USUUM];
    s32 obstantes  = ZEPHYRUM;
    s32 angusta    = ZEPHYRUM;
    s32 malae      = ZEPHYRUM;
    s32 mensurae   = ZEPHYRUM;
    f64 pessima    = 0.0;
    s32 k;
    s32 i;

    memset(stationes, ZEPHYRUM, magnitudo(stationes));
    memset(res, ZEPHYRUM, magnitudo(res));
    per (k = ZEPHYRUM; k < q->semina; k++)
    {
              PiscinaNotatio  ante = piscina_notare(piscina);
                 OppidumPars  partes[OPPIDUM_PARTES_MAXIMAE];
                         i32  numerus;
        OppidumRetisIudicium  e;
                 OppidumRete* r;
                     Oppidum* o = oppidum_struere(piscina,
                         &q->praecepta, oppidum_clivi_altitudo,
                         &q->clivus);

        r = o ? oppidum_rete_struere(piscina, o) : NIHIL;
        si (!r || !oppidum_rete_iudicare(piscina, o, r, &e))
        {
            printf("semen %u: rete nullum\n",
                (insignatus integer)q->praecepta.semen);
            redde I;
        }
        si (e.vitia || q->semina <= X)
        {
            printf("semen %u: puncta %d  itinera %d  ianuae %d  "
                "stationes %d | disiuncta %d  turris %d  ianuae "
                "clausae %d  in muro %d  stationes malae %d  angusta "
                "%d  (%.1f, %.1f)\n",
                (insignatus integer)q->praecepta.semen,
                (integer)r->punctorum, (integer)r->iterum,
                (integer)r->ianuarum, (integer)r->stationum,
                (integer)e.disiuncta, (integer)e.turres_clausae,
                (integer)e.ianuae_clausae, (integer)e.in_muro,
                (integer)e.stationes_malae, (integer)e.angusta, (f64)e.x
                / (f64)U, (f64)e.z / (f64)U);
        }
        per (i = ZEPHYRUM; i < r->ianuarum; i++)
        {
            constans OppidumRetisIanua* d = &r->ianuae[i];

            si (d->punctum < ZEPHYRUM)
            {
                printf("    ianua clausa: domus %d series %d (%.1f, "
                    "%.1f, %.1f) versus (%d, %d), ante eam %.2f\n",
                    (integer)d->aedificium,
                    (integer)o->aedificia[d->aedificium].series,
                    (f64)d->x / (f64)U, (f64)d->y / (f64)U, (f64)d->z
                    / (f64)U, (integer)d->d_x, (integer)d->d_z,
                    (f64)oppidum_obstaculum(o, d->x + d->d_x * U
                    / OPPIDUM_RETIS_DIRECTIO, d->z + d->d_z * U
                    / OPPIDUM_RETIS_DIRECTIO) / (f64)U);
            }
        }
        summa    += e.vitia;
        angusta  += e.angusta;
        per (i = ZEPHYRUM; i < r->stationum; i++)
        {
            stationes[r->stationes[i].genus]++;
        }
        {
                 ApparatusLocus  locus;
            ApparatusPositiones* t = oppidum_apparatum_struere(piscina,
                o, oppidum_rete_nudum_struere(piscina, o), &locus);

            si (!t)
            {
                redde I;
            }
            obstantes += apparatus_iudicare(&locus, t);
            per (i = ZEPHYRUM; i < t->numerus; i++)
            {
                character linea[APPARATUS_LINEA];

                res[t->res[i].usus]++;
                si (q->semina == I)
                {
                    apparatus_causam_scribere(&t->res[i], linea);
                    printf("  %s\n", linea);
                }
            }
        }
        numerus = oppidum_statuas_struere(piscina, o, NIHIL, NIHIL,
            OPPIDUM_GRADUUM, partes);
        per (i = ZEPHYRUM; i < r->punctorum + r->stationum; i++)
        {
            b32 statio  = i >= r->punctorum;
            s32 j       = statio ? i - r->punctorum : i;
            f32 x = (f32)(statio ? r->stationes[j].x : r->puncta[j].x)
                / (f32)U;
            f32 y = (f32)(statio ? r->stationes[j].y : r->puncta[j].y)
                / (f32)U;
            f32 z = (f32)(statio ? r->stationes[j].z : r->puncta[j].z)
                / (f32)U;
            f64 d = fabs((f64)(_calcata(partes, numerus, o, x, z, y)
                - y));

            mensurae++;
            pessima = d > pessima ? d : pessima;
            si (d > 0.35)
            {
                si (malae < XL)
                {
                    printf("    altitudo: semen %u (%.1f, %.1f, %.1f) "
                        "differt %.2f %s genus %d calcata %.2f solum %.2f\n",
                        (insignatus integer)q->praecepta.semen, (f64)x,
                        (f64)y, (f64)z, d, statio ? "statio" : "",
                        statio ? (integer)r->stationes[j].genus : -1,
                        (f64)_calcata(partes, numerus, o, x, z, y),
                        (f64)oppidum_solum(o, (s32)(x * (f32)U),
                        (s32)(z * (f32)U)) / (f64)U);
                }
                malae++;
            }
        }
        q->praecepta.semen++;
        q->clivus.semen++;
        piscina_reficere(piscina, ante);
    }
    printf("semina %d, vitia %d, itinera angusta %d; altitudines %d, "
        "malae %d, pessima %.2f\n", (integer)q->semina, (integer)summa,
        (integer)angusta, (integer)mensurae, (integer)malae, pessima);
    printf("stationes: area %d  ianua %d  ecclesia %d  specula %d  "
        "puteus %d  porta %d\n", (integer)stationes[ZEPHYRUM],
        (integer)stationes[I], (integer)stationes[II],
        (integer)stationes[III], (integer)stationes[IV],
        (integer)stationes[V]);
    per (i = ZEPHYRUM; i < APPARATUS_USUUM; i++)
    {
        printf("%s %d  ", apparatus_usus_titulus((i32)i),
            (integer)res[i]);
    }
    printf("| obstantes %d\n", (integer)obstantes);
    redde summa + malae + obstantes;
}


/* ==================================================
 * Concursus: facies fere coplanares (pixela vacillantia)
 * ================================================== */

#define CONCURSUUM_MAXIMUM  32768
#define CONCURSUS_DISTANTIA 0.04f
#define CONCURSUS_AREA      0.02f
#define MATERIARUM_MAXIMUM  XL
#define MATERIA_SOLI        (MATERIARUM_MAXIMUM - I)

interior s32
_concursus (
     Piscina* piscina,
    Optiones* q)
{
    hic_manens i32 numeri[MATERIARUM_MAXIMUM][MATERIARUM_MAXIMUM][III];
    hic_manens f64 areae[MATERIARUM_MAXIMUM][MATERIARUM_MAXIMUM][III];
    hic_manens StatuaConcursus prima[MATERIARUM_MAXIMUM]
        [MATERIARUM_MAXIMUM][III];
    hic_manens s32 semina[MATERIARUM_MAXIMUM][MATERIARUM_MAXIMUM][III];
               s32 summa = ZEPHYRUM;
               s32 a;
               s32 b;
               s32 k;

    per (k = ZEPHYRUM; k < q->semina; k++)
    {
         PiscinaNotatio  ante = piscina_notare(piscina);
            OppidumPars  partes[OPPIDUM_PARTES_MAXIMAE];
        constans Statua* statuae[OPPIDUM_PARTES_MAXIMAE + I];
        StatuaConcursus* c;
                Oppidum* o = oppidum_struere(piscina, &q->praecepta,
                    oppidum_clivi_altitudo, &q->clivus);
                    b32 memoria;
                    i32 n;
                    i32 i;

        c = (StatuaConcursus*)piscina_allocare(piscina,
            CONCURSUUM_MAXIMUM * magnitudo(StatuaConcursus));
        si (!o || !c)
        {
            redde -I;
        }
        n = oppidum_statuas_struere(piscina, o, NIHIL, NIHIL, q->gradus,
            partes);
        per (i = ZEPHYRUM; i < n; i++)
        {
            statuae[i] = partes[i].pictura;
        }
        statuae[n]  = oppidum_solum_statua(piscina, o);
        n           = statua_concursus_quaerere(piscina, statuae, n + I,
            CONCURSUS_DISTANTIA, CONCURSUS_AREA, c, CONCURSUUM_MAXIMUM,
            &memoria);
        si (!memoria)
        {
            redde -I;
        }
        si (n > CONCURSUUM_MAXIMUM)
        {
            fprintf(stderr, "oppidum: semen %u: concursus %u, %d "
                "numerati\n", (insignatus integer)q->praecepta.semen,
                (insignatus integer)n, CONCURSUUM_MAXIMUM);
        }
        per (i = ZEPHYRUM; i < n && i < CONCURSUUM_MAXIMUM; i++)
        {
            s32 m[II];
            s32 j;

            /* arduae eiusdem materiae: textura mundo affixa eadem
             * pixela dat, nihil vacillat */
            si (   c[i].tectus
                || (c[i].axis != I && c[i].materiae[ZEPHYRUM]
                    == c[i].materiae[I]))
            {
                perge;
            }
            summa++;
            per (j = ZEPHYRUM; j < II; j++)
            {
                m[j] = !statuae[c[i].statuae[j]]
                    || statuae[c[i].statuae[j]]->materiarum == I
                    ? MATERIA_SOLI : c[i].materiae[j]
                    - OPPIDUM_STATUA_FONTES;
                m[j] = m[j] < ZEPHYRUM ? ZEPHYRUM : m[j];
            }
            a = m[ZEPHYRUM] < m[I] ? m[ZEPHYRUM] : m[I];
            b = m[ZEPHYRUM] < m[I] ? m[I] : m[ZEPHYRUM];
            si (   numeri[a][b][c[i].axis]++ == ZEPHYRUM
                || c[i].area > prima[a][b][c[i].axis].area)
            {
                prima[a][b][c[i].axis]   = c[i];
                semina[a][b][c[i].axis]  = (s32)q->praecepta.semen;
            }
            areae[a][b][c[i].axis] += (f64)c[i].area;
        }
        q->praecepta.semen++;
        q->clivus.semen++;
        piscina_reficere(piscina, ante);
    }
    per (a = ZEPHYRUM; a < MATERIARUM_MAXIMUM; a++)
    {
        per (b = a; b < MATERIARUM_MAXIMUM; b++)
        {
            per (k = ZEPHYRUM; k < III; k++)
            {
                constans StatuaConcursus* c = &prima[a][b][k];

                si (numeri[a][b][k] > ZEPHYRUM)
                {
                    printf("%-10s %-10s axis %c  numerus %5u  area "
                        "%8.1f  maxima %6.2f: semen %d (%.1f, %.1f, "
                        "%.1f) distantia %.3f\n",
                        oppidum_statua_coloris_titulus(a),
                        oppidum_statua_coloris_titulus(b), 'x'
                        + (integer)k, (insignatus integer)
                        numeri[a][b][k], areae[a][b][k], (f64)c->area,
                        (integer)semina[a][b][k], (f64)c->locus.x,
                        (f64)c->locus.y, (f64)c->locus.z,
                        (f64)c->distantia);
                }
            }
        }
    }
    printf("semina %d, concursus %d\n", (integer)q->semina,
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
    Optiones  q;
     clock_t  initium;
         b32  pingit;
     integer  exitus = ZEPHYRUM;

    si (   argc < II || !_optiones_legere(argc, argv, &q)
        || (strcmp(argv[I], "pingere") && strcmp(argv[I], "enumerare")
            && strcmp(argv[I], "iudicare")
            && strcmp(argv[I], "metiri")
            && strcmp(argv[I], "concursus")
            && strcmp(argv[I], "rete")))
    {
        fprintf(stderr,
            "usus: oppidum pingere -o VIA.png | enumerare | iudicare | "
            "metiri | concursus | rete "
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
    si (strcmp(argv[I], "metiri") == ZEPHYRUM)
    {
        exitus = _metiri(piscina, &q) ? ZEPHYRUM : I;
        piscina_destruere(piscina);
        redde exitus;
    }
    si (strcmp(argv[I], "rete") == ZEPHYRUM)
    {
        exitus = _rete(piscina, &q) == ZEPHYRUM ? ZEPHYRUM : I;
        piscina_destruere(piscina);
        redde exitus;
    }
    si (strcmp(argv[I], "concursus") == ZEPHYRUM)
    {
        exitus = _concursus(piscina, &q) == ZEPHYRUM ? ZEPHYRUM : I;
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
