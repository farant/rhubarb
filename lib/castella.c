/* castella.c - situs castelli, forma humi, consilia murorum: vide
 * castella.h */
#include "castella.h"
#include "fixus.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define PI_NUMERUS      3.141592653589793
#define RIVUS_HUMI      XI
#define RIVUS_COLLIS    XII
#define RIVI_CLAVIS     LXXVII
#define MARGINIS_PUNCTA LVI

/* fortuitum fluitans [0, 1) */
interior f64
_unitas (
    i32 x,
    i32 y,
    i32 s)
{
    redde (f64)(fixus_dispersio(x, y, s) >> XVI) / 65536.0;
}

interior f64
_hypotenusa (
    f64 x,
    f64 z)
{
    redde sqrt(x * x + z * z);
}

/* gradus lenis 0 .. 1 */
interior f64
_gradus (
    f64 t)
{
    si (t < 0.0)
    {
        t = 0.0;
    }
    si (t > 1.0)
    {
        t = 1.0;
    }
    redde t * t * (3.0 - 2.0 * t);
}

/* strepitus cancellorum 0 .. 1 */
interior f64
_cancelli (
    f64 x,
    f64 z,
    f64 passus,
    i32 s)
{
    f64 g_x  = x / passus;
    f64 g_z  = z / passus;
    f64 f_x  = floor(g_x);
    f64 f_z  = floor(g_z);
    i32 i_x  = (i32)(s32)f_x;
    i32 i_z  = (i32)(s32)f_z;
    f64 u    = g_x - f_x;
    f64 v    = g_z - f_z;
    f64 a;
    f64 b;
    f64 c;
    f64 d;

    u = u * u * (3.0 - 2.0 * u);
    v = v * v * (3.0 - 2.0 * v);
    a = _unitas(i_x, i_z, s);
    b = _unitas(i_x + I, i_z, s);
    c = _unitas(i_x, i_z + I, s);
    d = _unitas(i_x + I, i_z + I, s);
    redde (a + (b - a) * u) * (1.0 - v) + (c + (d - c) * u) * v;
}

interior f64
_asperitas (
    constans CastellaSolum* g,
                       f64  x,
                       f64  z)
{
    redde (_cancelli(x, z, 34.0, g->rivus_humi) - 0.5) * 5.0
        + (_cancelli(x, z, 11.0, g->rivus_humi + I) - 0.5) * 1.3;
}

/* promunturium: dimidia latitudo linguae ad u */
interior f64
_linguae_dimidium (
    constans CastellaSolum* g,
                       f64  u)
{
    f64 latitudo = 0.62 + 0.10 * mathematica_sinus(u * 0.09
        + g->phasis_a);
    f64 acumen = 1.0;

    si (u > 0.0)
    {
        latitudo += mathematica_potentia(u / g->amplitudo, 2.0) * 0.9;
    }
    si (u < 0.0)
    {
        f64 r = 1.0 - mathematica_potentia(-u / g->apex, 2.6);

        si (r < 0.02)
        {
            r = 0.02;
        }
        acumen = sqrt(r);
    }
    redde g->amplitudo * latitudo * acumen;
}

CastellaPraecepta
castella_praecepta_ordinaria (
    vacuum)
{
    CastellaPraecepta p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.genus      = CASTELLA_QUODLIBET;
    p.amplitudo  = 34.0;
    p.muri       = muri_praecepta_ordinaria();
    redde p;
}

s32
castella_genus (
    constans CastellaPraecepta* praecepta)
{
    si (!praecepta)
    {
        redde CASTELLA_QUODLIBET;
    }
    si (praecepta->genus == CASTELLA_QUODLIBET)
    {
        redde (s32)(fixus_dispersio(praecepta->semen, III, 505) % V);
    }
    redde praecepta->genus;
}

constans character*
castella_genus_titulus (
    s32 genus)
{
    commutatio (genus)
    {
        casus CASTELLA_ANULUS:
            redde "ring";
        casus CASTELLA_PROMUNTURIUM:
            redde "spur";
        casus CASTELLA_RUPES:
            redde "crag";
        casus CASTELLA_LITUS:
            redde "shore";
        casus CASTELLA_SPECULA:
            redde "watch";
        casus CASTELLA_PROBA:
            redde "tower";
        ordinarius:
            redde NIHIL;
    }
}

vacuum
castella_solum_parare (
                 CastellaSolum* g,
    constans CastellaPraecepta* praecepta,
                           s32  genus)
{
    i32 k;
    f64 levatio;

    si (!g || !praecepta)
    {
        redde;
    }
    memset(g, ZEPHYRUM, magnitudo(*g));
    g->genus      = genus;
    g->amplitudo  = praecepta->amplitudo;
    g->rivus_humi    = fixus_dispersio(praecepta->semen, RIVUS_HUMI,
        RIVI_CLAVIS);
    g->rivus_collis  = fixus_dispersio(praecepta->semen, RIVUS_COLLIS,
        RIVI_CLAVIS);
    k            = g->rivus_collis;
    g->phasis_a  = _unitas(I, ZEPHYRUM, k) * 6.283;
    g->phasis_b  = _unitas(II, ZEPHYRUM, k) * 6.283;
    g->facilis   = _unitas(III, ZEPHYRUM, k) * 6.283;
    g->ovalis_b  = 0.08 + 0.34 * _unitas(IV, ZEPHYRUM, k);
    g->ovalis_c  = 0.04 + 0.18 * _unitas(V, ZEPHYRUM, k);
    levatio      = _unitas(VI, ZEPHYRUM, k);
    g->cosinus   = mathematica_cosinus(g->facilis);
    g->sinus     = mathematica_sinus(g->facilis);
    commutatio (genus)
    {
        casus CASTELLA_PROBA:
            g->facilis = -PI_NUMERUS / 2.0;
            frange;
        casus CASTELLA_ANULUS:
            g->summum = 9.0 + 8.0 * levatio;
            frange;
        casus CASTELLA_PROMUNTURIUM:
            g->summum  = 14.0 + 9.0 * levatio;
            g->apex    = g->amplitudo
                * (1.25 + 0.55 * _unitas(VII, ZEPHYRUM, k));
            frange;
        casus CASTELLA_RUPES:
            g->summum          = 19.0 + 8.0 * levatio;
            g->pluteus         = g->summum * 0.45;
            g->radius_tuberis  = 11.0;
            g->radius_plutei   = g->amplitudo * 0.95;
            frange;
        casus CASTELLA_LITUS:
            g->dimidium_a  = g->amplitudo
                * (0.8 + 0.3 * _unitas(VIII, ZEPHYRUM, k));
            g->dimidium_b  = g->amplitudo
                * (0.75 + 0.3 * _unitas(IX, ZEPHYRUM, k));
            g->aqua_adest  = VERUM;
            g->aqua        = -1.6;
            g->summum      = 1.0;
            frange;
        ordinarius:
            g->summum = 7.0 + 5.0 * levatio;
            frange;
    }
}

f64
castella_altitudo (
    vacuum* solum,
       f64  x,
       f64  z)
{
    constans CastellaSolum* g = (constans CastellaSolum*)solum;
                       f64  asper;
                       f64  u;
                       f64  v;

    si (!g)
    {
        redde 0.0;
    }
    asper  = _asperitas(g, x, z);
    u      = x * g->cosinus + z * g->sinus;
    v      = z * g->cosinus - x * g->sinus;
    commutatio (g->genus)
    {
        casus CASTELLA_PROBA:
            redde asper * 0.55;
        casus CASTELLA_ANULUS:
        {
            f64 d        = _hypotenusa(x, z);
            f64 angulus  = mathematica_arcus_tangens(z, x);
            f64 margo  = g->amplitudo * (1.0
                + g->ovalis_b * mathematica_cosinus(
                    2.0 * angulus + g->phasis_a)
                + g->ovalis_c * mathematica_cosinus(
                    3.0 * angulus + g->phasis_b));
            f64 prope  = 0.5 + 0.5
                * mathematica_cosinus(angulus - g->facilis);
            f64 t      = _gradus((d - margo)
                / (g->amplitudo * (0.28 + 0.75 * prope * prope)));

            redde g->summum * (1.0 - t) + asper * (0.25 + 0.6 * t);
        }
        casus CASTELLA_PROMUNTURIUM:
        {
            /* lingua terrae altae, rupes tribus lateribus, cervice
             * colli iuncta */
            f64 ultra;
            f64 y;

            si (u < -g->apex)
            {
                ultra = _hypotenusa(u + g->apex, v);
            }
            alioquin
            {
                ultra = fabs(v) - _linguae_dimidium(g, u)
                    + (_cancelli(x, z, 7.0, g->rivus_humi + II) - 0.5)
                        * 2.4;
            }
            y = g->summum * (1.0 - _gradus(ultra / 7.0)) + asper * 0.4;
            /* fossa, aggere ad portam relicto */
            si (ultra < 1.0)
            {
                f64 d = fabs(u - 11.5);

                si (d < 4.5 && fabs(v) > 3.2)
                {
                    y -= 5.0 * (1.0 - _gradus((d - 1.5) / 3.0))
                        * _gradus((fabs(v) - 3.2) / 2.5);
                }
            }
            redde y;
        }
        casus CASTELLA_RUPES:
        {
            /* tuber saxi nudi cum pluteo uno a latere leni */
            f64 d        = _hypotenusa(x, z);
            f64 angulus  = mathematica_arcus_tangens(z, x);
            f64 prope    = mathematica_cosinus(angulus - g->facilis);
            f64 dens   = (_cancelli(x, z, 6.0, g->rivus_humi + II)
                - 0.5) * 4.0;
            f64 tuber  = g->summum * (1.0 - _gradus((d
                - g->radius_tuberis
                + dens * _gradus((d - 8.0) / 4.0)) / 9.0));
            f64 limbus = g->pluteus * _gradus((prope + 0.35) / 0.5)
                * (1.0 - _gradus((d - g->radius_plutei) / 15.0));

            redde (tuber > limbus ? tuber : limbus) + asper * 0.35;
        }
        casus CASTELLA_LITUS:
            redde 1.0 + asper * 0.3 - 6.5 * _gradus((-u
                - g->dimidium_a - 5.0
                + (_cancelli(x, z, 16.0, g->rivus_humi + II) - 0.5)
                    * 7.0) / 14.0);
        ordinarius:
            redde g->summum * (1.0 - _gradus((_hypotenusa(x,
                z * (1.0 + g->ovalis_b)) - 8.0) / 34.0))
                + asper * 0.7;
    }
}


/* ==================================================
 * Consilium: polygonum cursuum rectorum cum turribus
 * ================================================== */

/* fabri recte struunt: solos angulos graves servare (indices in
 * exitum, ordine) */
interior vacuum
_angulos_servare (
    constans MuriVertex* puncta,
                    s32  n,
                    s32  a,
                    s32  b,
                    f64  tolerantia,
                    s32* exitus,
                    s32* numerus)
{
    f64 d_x     = puncta[b % n].x - puncta[a % n].x;
    f64 d_z     = puncta[b % n].z - puncta[a % n].z;
    f64 l       = _hypotenusa(d_x, d_z);
    f64 maxima  = 0.0;
    s32 ubi     = -I;
    s32 i;

    si (l == 0.0)
    {
        l = 1.0;
    }
    d_x /= l;
    d_z /= l;
    per (i = a + I; i < b; i++)
    {
        f64 p_x        = puncta[i % n].x - puncta[a % n].x;
        f64 p_z        = puncta[i % n].z - puncta[a % n].z;
        f64 distantia  = fabs(p_x * d_z - p_z * d_x);

        si (distantia > maxima)
        {
            maxima  = distantia;
            ubi     = i;
        }
    }
    si (maxima > tolerantia)
    {
        _angulos_servare(puncta, n, a, ubi, tolerantia, exitus,
            numerus);
        exitus[(*numerus)++] = ubi;
        _angulos_servare(puncta, n, ubi, b, tolerantia, exitus,
            numerus);
    }
}

/* marginem collis ducere: ubi collis paulum infra culmen descendit,
 * a medio visus; reddit numerum angulorum */
interior s32
_marginem_ducere (
    CastellaSolum* g,
       MuriVertex* polygonum)
{
    MuriVertex puncta[MARGINIS_PUNCTA];
           f64 radii[MARGINIS_PUNCTA];
           s32 indices[MARGINIS_PUNCTA + IV];
           s32 n            = MARGINIS_PUNCTA;
           s32 numerus      = ZEPHYRUM;
           s32 longissimum  = ZEPHYRUM;
           s32 dimidium;
           f64 libra    = g->summum - 2.2;
           b32 iterum;
           s32 i;

    per (i = ZEPHYRUM; i < n; i++)
    {
        f64 angulus  = (f64)i / (f64)n * 2.0 * PI_NUMERUS;
        f64 c        = mathematica_cosinus(angulus);
        f64 s        = mathematica_sinus(angulus);
        f64 r        = 14.0;

        dum (   r < g->amplitudo * 1.7
             && castella_altitudo(g, c * r, s * r) > libra)
        {
            r += 0.5;
        }
        puncta[i].x       = c * r;
        puncta[i].z       = s * r;
        puncta[i].radius  = 0.0;
        radii[i]          = r;
    }
    /* radius longissimus; inter pares PRIMUS. Radii gradibus dimidiis
     * crescunt, ergo pares saepe sunt: officina distantiam e_x puncto
     * recomputat et inter pares strepitu ultimi digiti eligit, quod
     * in alia machina aliud castellum dat. Hic radius ipse
     * confertur. */
    per (i = ZEPHYRUM; i < n; i++)
    {
        si (radii[i] > radii[longissimum])
        {
            longissimum = i;
        }
    }
    dimidium            = longissimum + n / II;
    indices[numerus++]  = longissimum;
    _angulos_servare(puncta, n, longissimum, dimidium, 3.2, indices,
        &numerus);
    indices[numerus++] = dimidium;
    _angulos_servare(puncta, n, dimidium, longissimum + n, 3.2, indices,
        &numerus);
    per (i = ZEPHYRUM; i < numerus; i++)
    {
        polygonum[i] = puncta[indices[i] % n];
    }
    /* anguli nimis propinqui in unum coeunt */
    iterum = VERUM;
    dum (iterum && numerus > IV)
    {
        iterum = FALSUM;
        per (i = ZEPHYRUM; i < numerus; i++)
        {
            s32 j = (i + I) % numerus;

            si (_hypotenusa(polygonum[i].x - polygonum[j].x,
                    polygonum[i].z - polygonum[j].z) < 20.0)
            {
                s32 q;

                polygonum[i].x = (polygonum[i].x + polygonum[j].x)
                    / 2.0;
                polygonum[i].z = (polygonum[i].z + polygonum[j].z)
                    / 2.0;
                per (q = j; q + I < numerus; q++)
                {
                    polygonum[q] = polygonum[q + I];
                }
                numerus--;
                iterum = VERUM;
                frange;
            }
        }
    }
    redde numerus;
}

nomen structura {
    b32 clausus;
    b32 porta;          /* portam ponere */
    s32 porta_ad;       /* cursus portae; -I: lenissimus eligitur */
    f64 longe;          /* cursus longissimus sine turri */
    f64 radius;
    f64 porta_latitudo;
} Ornatus;

interior vacuum
_verticem_addere (
    MuriConsilium* c,
              f64  x,
              f64  z,
              f64  radius)
{
    MuriVertex* v;

    si (c->vertices_numerus >= MURI_VERTICES_MAXIMI)
    {
        redde;
    }
    v          = &c->vertices[c->vertices_numerus++];
    v->x       = x;
    v->z       = z;
    v->radius  = radius;
}

/* turres et porta in linea angulorum */
interior vacuum
_ornare (
    constans MuriVertex* polygonum,
                    s32  n,
          CastellaSolum* g,
       constans Ornatus* o,
          MuriConsilium* c)
{
    s32 cursus   = o->clausus ? n : n - I;
    s32 porta    = -I;
    f64 optimum  = 1e9;
    s32 i;
    s32 j;

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->clausus = o->clausus;
    si (o->porta)
    {
        /* porta in cursu accessus lenissimi */
        per (i = ZEPHYRUM; i < cursus; i++)
        {
            constans MuriVertex* a = &polygonum[i];
            constans MuriVertex* b = &polygonum[(i + I) % n];
                            f64  m_x  = (a->x + b->x)
                                / 2.0;
                            f64 m_z  = (a->z + b->z)
                                / 2.0;
                            f64 d_x = b->x - a->x;
                            f64 d_z = b->z - a->z;
                            f64 l    = _hypotenusa(d_x,
                                d_z);
                            f64 lapsus_humi;

            si (l == 0.0)
            {
                l = 1.0;
            }
            /* foras(d) = (d.z, -d.x) */
            lapsus_humi = fabs(castella_altitudo(g, m_x, m_z)
                - castella_altitudo(g, m_x + d_z / l * 16.0,
                    m_z - d_x / l * 16.0));
            si (_hypotenusa(d_x, d_z) < 2.0 * o->radius + 14.0)
            {
                lapsus_humi += 6.0;
            }
            si (o->porta_ad >= ZEPHYRUM && o->porta_ad != i)
            {
                lapsus_humi += 99.0;
            }
            si (lapsus_humi < optimum)
            {
                optimum  = lapsus_humi;
                porta    = i;
            }
        }
    }
    per (i = ZEPHYRUM; i < cursus; i++)
    {
        constans MuriVertex* a  = &polygonum[i];
        constans MuriVertex* b  = &polygonum[(i + I) % n];
        f64 longitudo           = _hypotenusa(b->x - a->x, b->z - a->z);
        f64 l                   = longitudo == 0.0 ? 1.0 : longitudo;
        f64 d_x                 = (b->x - a->x) / l;
        f64 d_z                 = (b->z - a->z) / l;

        _verticem_addere(c, a->x, a->z,
            (o->clausus || i > ZEPHYRUM) ? o->radius : 0.0);
        si (i == porta)
        {
            f64 r        = o->radius * 0.75;
            f64 spatium  = r + o->porta_latitudo;

            c->porta    = VERUM;
            c->porta_x  = a->x + d_x * longitudo / 2.0;
            c->porta_z  = a->z + d_z * longitudo / 2.0;
            si (longitudo / 2.0 > spatium + r + o->radius + 1.5)
            {
                _verticem_addere(c, c->porta_x - d_x * spatium,
                    c->porta_z - d_z * spatium, r);
                _verticem_addere(c, c->porta_x + d_x * spatium,
                    c->porta_z + d_z * spatium, r);
            }
        }
        alioquin
        {
            s32 m = (s32)ceil(longitudo / o->longe);

            per (j = I; j < m; j++)
            {
                _verticem_addere(c,
                    a->x + d_x * longitudo * (f64)j / (f64)m,
                    a->z + d_z * longitudo * (f64)j / (f64)m,
                    o->radius * 0.9);
            }
        }
    }
    si (!o->clausus)
    {
        _verticem_addere(c, polygonum[n - I].x, polygonum[n - I].z,
            0.0);
    }
}

/* punctum e_x axibus situs (u secundum facilem, v trans) */
interior MuriVertex
_punctum (
    constans CastellaSolum* g,
                       f64  u,
                       f64  v)
{
    MuriVertex p;

    p.x       = u * g->cosinus - v * g->sinus;
    p.z       = u * g->sinus + v * g->cosinus;
    p.radius  = 0.0;
    redde p;
}

interior CastellaOpus*
_opus_novum (
                     Castellum* castellum,
    constans CastellaPraecepta* praecepta,
            constans character* titulus)
{
    CastellaOpus* opus;

    si (castellum->opera_numerus >= CASTELLA_OPERA_MAXIMA)
    {
        redde NIHIL;
    }
    opus = &castellum->opera[castellum->opera_numerus];
    memset(opus, ZEPHYRUM, magnitudo(*opus));
    opus->titulus            = titulus;
    opus->praecepta          = praecepta->muri;
    opus->praecepta.facilis  = castellum->solum.facilis;
    opus->praecepta.semen    = praecepta->semen
        + (i32)castellum->opera_numerus * 7001;
    si (castellum->opera_numerus > ZEPHYRUM)
    {
        opus->praecepta.ruinae = (praecepta->muri.ruinae + II) / III;
    }
    castellum->opera_numerus++;
    redde opus;
}

/* turris sola: crassa, altior muro */
interior vacuum
_turrim_solam (
                     Castellum* castellum,
    constans CastellaPraecepta* praecepta,
            constans character* titulus,
                           f64  x,
                           f64  z,
                           f64  radius,
                           s32  ordines_plus)
{
    CastellaOpus* opus = _opus_novum(castellum, praecepta, titulus);

    si (!opus)
    {
        redde;
    }
    opus->consilium.clausus        = VERUM;
    opus->consilium.rotundum       = VERUM;
    opus->consilium.turris.x       = x;
    opus->consilium.turris.z       = z;
    opus->consilium.turris.radius  = radius;
    opus->praecepta.crassitudo     = radius * 0.5 < 4.0 ? radius * 0.5
        : 4.0;
    opus->praecepta.ordines        = praecepta->muri.ordines
        + ordines_plus;
}

/* consilia omnium murorum situs */
interior vacuum
_consilia_facere (
                     Castellum* castellum,
    constans CastellaPraecepta* praecepta)
{
     CastellaSolum* g = &castellum->solum;
      CastellaOpus* opus;
        MuriVertex  polygonum[MARGINIS_PUNCTA + IV];
           Ornatus  o;
               f64  radius  = praecepta->muri.turris;
               i32  k       = g->rivus_collis;
               s32  n;
               s32  i;

    memset(&o, ZEPHYRUM, magnitudo(o));
    o.porta_ad        = -I;
    o.radius          = radius;
    o.porta_latitudo  = praecepta->muri.porta_latitudo;
    commutatio (castellum->genus)
    {
        casus CASTELLA_PROBA:
            opus = _opus_novum(castellum, praecepta, "wall");
            si (opus)
            {
                MuriConsilium* c = &opus->consilium;

                _verticem_addere(c, -19.0, 0.0, 0.0);
                _verticem_addere(c, 0.0, 0.0, radius);
                _verticem_addere(c, 19.0, 0.0, 0.0);
            }
            frange;
        casus CASTELLA_ANULUS:
            opus = _opus_novum(castellum, praecepta, "ring");
            si (opus)
            {
                n          = _marginem_ducere(g, polygonum);
                o.clausus  = VERUM;
                o.porta    = VERUM;
                o.longe    = 46.0;
                _ornare(polygonum, n, g, &o, &opus->consilium);
            }
            frange;
        casus CASTELLA_SPECULA:
            _turrim_solam(castellum, praecepta, "watchtower", 0.0, 0.0,
                radius * 1.2, IX);
            frange;
        casus CASTELLA_LITUS:
            opus = _opus_novum(castellum, praecepta, "fort");
            si (opus)
            {
                /* mensum, sed numquam plane quadratum */
                f64 w = (_unitas(X, ZEPHYRUM, k) - 0.5) * 0.24
                    * g->dimidium_b;

                polygonum[ZEPHYRUM]  = _punctum(g, -g->dimidium_a,
                    -g->dimidium_b);
                polygonum[I]         = _punctum(g, g->dimidium_a,
                    -g->dimidium_b + w);
                polygonum[II]        = _punctum(g, g->dimidium_a,
                    g->dimidium_b);
                polygonum[III]       = _punctum(g, -g->dimidium_a,
                    g->dimidium_b - w);
                o.clausus   = VERUM;
                o.porta     = VERUM;
                o.porta_ad  = I;
                o.longe     = 31.0;
                _ornare(polygonum, IV, g, &o, &opus->consilium);
            }
            frange;
        casus CASTELLA_PROMUNTURIUM:
        {
            f64 h0     = _linguae_dimidium(g, 0.0);
            f64 arcus  = 2.0 + 5.0 * _unitas(XI, ZEPHYRUM, k);

            opus = _opus_novum(castellum, praecepta, "neck");
            si (opus)
            {
                polygonum[ZEPHYRUM]  = _punctum(g, -1.0, -h0 - 1.0);
                polygonum[I]         = _punctum(g, arcus, -h0 * 0.5);
                polygonum[II]        = _punctum(g, arcus, h0 * 0.5);
                polygonum[III]       = _punctum(g, -1.0, h0 + 1.0);
                o.porta              = VERUM;
                o.porta_ad           = I;
                o.longe              = 40.0;
                _ornare(polygonum, IV, g, &o, &opus->consilium);
                opus->praecepta.crassitudo
                    = praecepta->muri.crassitudo + 1.0;
            }
            si (_unitas(XII, ZEPHYRUM, k) < 0.7)
            {
                /* rupes plerumque sufficit: murus tenuis humilis in
                 * margine */
                opus = _opus_novum(castellum, praecepta, "brow");
                si (opus)
                {
                    s32 ordines = (s32)floor(
                        (f64)praecepta->muri.ordines * 0.55 + 0.5);

                    per (i = ZEPHYRUM; i <= VIII; i++)
                    {
                        f64 c = mathematica_cosinus((f64)i / 8.0
                            * PI_NUMERUS);
                        f64 u = -4.0 - (g->apex * 0.9 - 4.0)
                            * mathematica_sinus((f64)i
                                / 8.0 * PI_NUMERUS);
                               f64 v = _linguae_dimidium(g, u) - 2.5;
                        MuriVertex p;

                        si (fabs(c) * 99.0 < v)
                        {
                            v = fabs(c) * 99.0;
                        }
                        si (v < 0.0)
                        {
                            v = 0.0;
                        }
                        p = _punctum(g, u,
                            c > 0.0 ? v : (c < 0.0 ? -v : 0.0));
                        _verticem_addere(&opus->consilium, p.x, p.z,
                            0.0);
                    }
                    opus->praecepta.crassitudo  = 3.0;
                    opus->praecepta.ordines     = ordines < V ? V
                        : ordines;
                }
            }
            si (_unitas(XIII, ZEPHYRUM, k) < 0.75)
            {
                MuriVertex q = _punctum(g, -g->apex * 0.52, 0.0);

                _turrim_solam(castellum, praecepta, "keep", q.x, q.z,
                    radius * 1.15, VII);
            }
            frange;
        }
        casus CASTELLA_RUPES:
        {
            hic_manens constans f64 ANGULI[VI] = {
                -1.5, -0.95, -0.32, 0.32, 0.95, 1.5
            };
            hic_manens constans s32 CLAVES[VI] = {
                -150, -95, -32, 32, 95, 150
            };

            _turrim_solam(castellum, praecepta, "keep", 0.0, 0.0,
                radius * 1.15 < 8.0 ? radius * 1.15 : 8.0, VII);
            opus = _opus_novum(castellum, praecepta, "shelf");
            si (opus)
            {
                per (i = ZEPHYRUM; i < VI; i++)
                {
                    f64 a = ANGULI[i];
                    f64 d = fabs(a) > 1.2
                        ? g->radius_tuberis + 6.0
                        : g->radius_plutei * (0.86 + 0.16
                            * _unitas((i32)CLAVES[i], V, k));

                    polygonum[i] = _punctum(g,
                        mathematica_cosinus(a) * d,
                        mathematica_sinus(a) * d);
                }
                o.porta     = VERUM;
                o.porta_ad  = II;
                o.longe     = 46.0;
                o.radius    = radius * 0.85;
                _ornare(polygonum, VI, g, &o, &opus->consilium);
            }
            frange;
        }
        ordinarius:
            frange;
    }
}

Castellum*
castella_struere (
                       Piscina* piscina,
    constans CastellaPraecepta* praecepta)
{
    Castellum* castellum;
          s32  genus;
          s32  i;

    si (!piscina || !praecepta)
    {
        redde NIHIL;
    }
    genus = castella_genus(praecepta);
    si (!castella_genus_titulus(genus))
    {
        redde NIHIL;
    }
    castellum = (Castellum*)piscina_conari_allocare(piscina,
        magnitudo(*castellum));
    si (!castellum)
    {
        redde NIHIL;
    }
    memset(castellum, ZEPHYRUM, magnitudo(*castellum));
    castellum->genus = genus;
    castella_solum_parare(&castellum->solum, praecepta, genus);
    _consilia_facere(castellum, praecepta);
    si (castellum->opera_numerus == ZEPHYRUM)
    {
        redde NIHIL;
    }
    per (i = ZEPHYRUM; i < castellum->opera_numerus; i++)
    {
        CastellaOpus* opus = &castellum->opera[i];

        opus->murus = muri_struere(piscina, &opus->consilium,
            &opus->praecepta, castella_altitudo, &castellum->solum);
        si (!opus->murus)
        {
            redde NIHIL;
        }
        si (!castellum->porta && opus->consilium.porta)
        {
            castellum->porta    = VERUM;
            castellum->porta_x  = opus->consilium.porta_x;
            castellum->porta_z  = opus->consilium.porta_z;
        }
    }
    redde castellum;
}
