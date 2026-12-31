/* statua_praeparatio.c - vide statua_praeparatio.h */

#include "statua_praeparatio.h"
#include "statua_textus.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define VERTEX_OCTETI   XX
/* sphaera quietis: cyclus aut ventus partes extra eam ferre potest */
#define SPHAERAE_LAXITAS  1.25f
#define SPHAERAE_MARGO    2.0f
/* arca tabulae umbrarum (statua_pictrix.c, _umbras_parare) in radiis:
 * quadratum trans solem, a medio dimidio radii ante oculum; paulo
 * laxior, quia medium ad pixela movetur */
#define ARCAE_TRANS       1.45f
#define ARCAE_INFRA       1.05f
#define ARCAE_SUPRA       3.05f

i32
statua_praeparatio_octeti (
    constans Statua* statua)
{
    i32 verticum;

    si (!statua)
    {
        redde ZEPHYRUM;
    }
    verticum = statua->textus ? statua->textus->verticum
        : statua->verticum;
    redde verticum * VERTEX_OCTETI
        + statua->indicum * II * (i32)magnitudo(i32);
}

/* sphaera (in spatio oculi) umbram in tabulam iacere potest */
interior b32
_umbrat (
    StereometriaVector c,
                   f32 radius,
    StereometriaVector sol,
                   f32 distantia)
{
    f32 secundum;
    f32 trans;

    si (!(distantia > 0.0f))
    {
        redde FALSUM;
    }
    c.z       += distantia * 0.5f;     /* a medio tabulae */
    secundum  = c.x * sol.x + c.y * sol.y + c.z * sol.z;
    trans     = c.x * c.x + c.y * c.y + c.z * c.z - secundum * secundum;
    trans     = trans > 0.0f ? (f32)sqrt((f64)trans) : 0.0f;
    redde trans - radius < distantia * ARCAE_TRANS
        && secundum + radius > -distantia * ARCAE_INFRA
        && secundum - radius < distantia * ARCAE_SUPRA;
}

nomen structura {
    StereometriaMatrix visus;       /* mundus -> oculus */
    StereometriaVector sol;         /* in spatio oculi */
         StatuaCribrum cribrum;
                   f32 umbrarum_distantia;
} Iudex;

/* distantia superficiei sphaerae locatae ab oculo; @petita: quadro
 * opus est */
interior f32
_distantia (
    constans StatuaLocata* l,
           constans Iudex* i,
                      b32* petita)
{
    StereometriaMatrix m = stereometria_multiplicare(i->visus,
        l->locatio);
    StereometriaVector c = stereometria_punctum_transformare(m,
        l->statua->centrum, NIHIL);
    f32 radius = l->statua->radius * statua_amplificatio(m)
        * SPHAERAE_LAXITAS + SPHAERAE_MARGO;

    *petita = !statua_cribrum_excludit(&i->cribrum, c, radius)
        || _umbrat(c, radius, i->sol, i->umbrarum_distantia);
    redde (f32)sqrt((f64)(c.x * c.x + c.y * c.y + c.z * c.z)) - radius;
}

interior vacuum
_tradere (
              StatuaPictrix* sp,
            constans Statua* statua,
                        i32* numerus,
    StatuaPraeparatioNumeri* n)
{
    si (statua_pictrix_parare(sp, statua))
    {
        *numerus   += I;
        n->octeti  += statua_praeparatio_octeti(statua);
    }
    alioquin
    {
        n->fractae++;
    }
}

i32
statua_locatas_paulatim_parare (
             constans StatuaLocatae* l,
                      StatuaPictrix* sp,
              constans StatuaOculus* oculus,
                                i32  latitudo,
                                i32  altitudo,
    constans StatuaPraeparatioMores* mores,
            StatuaPraeparatioNumeri* numeri)
{
       constans StatuaLocata* series;
     StatuaPraeparatioNumeri  n;
                       Iudex  iudex;
                         i32  numerus  = ZEPHYRUM;
                         i32  octeti   = ZEPHYRUM;
                         b32  dilata   = FALSUM;
                         b32  omnes;
                         i32  k;

    memset(&n, ZEPHYRUM, magnitudo(n));
    series  = statua_locatae_omnes(l, &numerus);
    omnes   = !oculus || !mores || mores->modus == ZEPHYRUM;
    memset(&iudex, ZEPHYRUM, magnitudo(iudex));
    iudex.visus    = statua_oculi_matrix(oculus);
    iudex.sol      = statua_oculi_lux(oculus);
    iudex.cribrum  = statua_cribrum(oculus, latitudo, altitudo);
    iudex.umbrarum_distantia  = mores ? mores->umbrarum_distantia
        : 0.0f;
    /* primum quae videri possunt */
    per (k = ZEPHYRUM; sp && k < numerus; k++)
    {
        b32 visa = VERUM;

        si (   !series[k].statua
            || statua_pictrix_parata(sp, series[k].statua))
        {
            perge;
        }
        si (!omnes)
        {
            (vacuum)_distantia(&series[k], &iudex, &visa);
        }
        si (visa)
        {
            _tradere(sp, series[k].statua, &n.statim, &n);
        }
        alioquin
        {
            dilata = VERUM;
        }
    }
    /* deinde ceterae, proxima primum: paucae sunt, ergo quaeque
     * iterum quaeritur */
    dum (dilata)
    {
        constans Statua* proxima  = NIHIL;
                    f32  minima   = 0.0f;
                    i32  sua;

        n.dilatae = ZEPHYRUM;
        per (k = ZEPHYRUM; k < numerus; k++)
        {
            b32 visa;
            f32 d;

            si (   !series[k].statua
                || statua_pictrix_parata(sp, series[k].statua))
            {
                perge;
            }
            n.dilatae++;
            d = _distantia(&series[k], &iudex, &visa);
            si (!proxima || d < minima)
            {
                proxima  = series[k].statua;
                minima   = d;
            }
        }
        si (!proxima || n.fractae > ZEPHYRUM)
        {
            frange;
        }
        sua = statua_praeparatio_octeti(proxima);
        si (   n.paratae > ZEPHYRUM && (sua > mores->modus
            || octeti > mores->modus - sua))
        {
            frange;
        }
        octeti += sua;
        _tradere(sp, proxima, &n.paratae, &n);
    }
    si (numeri)
    {
        *numeri = n;
    }
    redde n.fractae;
}
