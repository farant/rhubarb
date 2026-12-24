/* castella_statua.c - murum dirutum in statuam vertere: vide
 * castella_statua.h */
#include "castella_statua.h"
#include "fixus.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

nomen structura {
    f64 x;
    f64 y;
    f64 z;
} Punctum;

/* fortuitum fluitans [0, 1), ut `unit` officinae */
interior f64
_unitas (
    s32 x,
    s32 y,
    i32 s)
{
    redde (f64)(fixus_dispersio((i32)x, (i32)y, s) >> XVI) / 65536.0;
}

interior Punctum
_punctum (
    f64 x,
    f64 y,
    f64 z)
{
    Punctum p;

    p.x = x;
    p.y = y;
    p.z = z;
    redde p;
}

interior StereometriaVector
_vector (
    Punctum p)
{
    redde stereometria_vector((f32)p.x, (f32)p.y, (f32)p.z);
}

/* quadratum a b c d, a puncto `intus` aversum */
interior vacuum
_quadratum (
    StatuaStructor* s,
               s32  materia,
           Punctum  a,
           Punctum  b,
           Punctum  c,
           Punctum  d,
           Punctum  intus)
{
    statua_structor_triangulum(s, materia, _vector(a), _vector(b),
        _vector(c), _vector(intus), NIHIL);
    statua_structor_triangulum(s, materia, _vector(a), _vector(c),
        _vector(d), _vector(intus), NIHIL);
}


/* ==================================================
 * Materiae
 * ================================================== */

/* colores officinae (sRGB 0 .. 1): facies, nucleus, angulus, tabula */
hic_manens constans f64 COLORES[CASTELLA_LAPIDES][IV][III] = {
    { { 0.60, 0.60, 0.64 }, { 0.45, 0.42, 0.40 }, { 0.69, 0.69, 0.72 },
        { 0.40, 0.41, 0.46 } },
    { { 0.74, 0.54, 0.37 }, { 0.58, 0.42, 0.30 }, { 0.81, 0.62, 0.44 },
        { 0.50, 0.31, 0.23 } },
    { { 0.80, 0.77, 0.67 }, { 0.62, 0.57, 0.47 }, { 0.88, 0.85, 0.76 },
        { 0.55, 0.53, 0.49 } }
};

hic_manens constans f64 COLOR_LATERIS[III] = { 0.55, 0.33, 0.26 };

/* color sRGB per umbram LINEAREM multiplicatus, ut materia */
interior s32
_materia (
    StatuaStructor* s,
      constans f64* color,
               f64  umbra)
{
    f64 m = pow(umbra, 1.0 / 2.2) * 255.0;
    f64 r = color[ZEPHYRUM] * m;
    f64 g = color[I] * m;
    f64 b = color[II] * m;

    redde statua_structor_materia(s, (f32)(r > 255.0 ? 255.0 : r),
        (f32)(g > 255.0 ? 255.0 : g), (f32)(b > 255.0 ? 255.0 : b),
        FALSUM);
}

b32
castella_statua_materias_parare (
            StatuaStructor* structor,
                       s32  lapis,
                       b32  lateres,
    CastellaStatuaMateriae* materiae)
{
    /* pes muri et subtus; deinde tres gradus (0.88 .. 1.12) */
    hic_manens constans f64 UMBRAE[CASTELLA_STATUA_UMBRAE] = {
        0.72, 0.92, 1.0, 1.08
    };
    hic_manens constans f64 UMBRAE_RUDERUM[III] = { 0.86, 0.97, 1.09 };
    hic_manens constans f64 UMBRAE_SAXORUM[III] = { 0.82, 0.95, 1.08 };
                        s32 genus;
                        s32 u;

    si (   !structor || !materiae || lapis < ZEPHYRUM
        || lapis >= CASTELLA_LAPIDES)
    {
        redde FALSUM;
    }
    memset(materiae, ZEPHYRUM, magnitudo(*materiae));
    materiae->lateres = lateres;
    per (genus = ZEPHYRUM; genus < CASTELLA_STATUA_GENERA; genus++)
    {
        constans f64* color;

        commutatio (genus)
        {
            casus MURI_NUCLEUS:
                color = COLORES[lapis][I];
                frange;
            casus MURI_ANGULUS:
            casus MURI_LIMEN_SUPERUM:
                color = COLORES[lapis][II];
                frange;
            casus MURI_FASCIA:
                color = lateres ? COLOR_LATERIS : COLORES[lapis][III];
                frange;
            ordinarius:
                color = COLORES[lapis][ZEPHYRUM];
                frange;
        }
        per (u = ZEPHYRUM; u < CASTELLA_STATUA_UMBRAE; u++)
        {
            materiae->genera[genus][u] = _materia(structor, color,
                UMBRAE[u]);
            si (materiae->genera[genus][u] < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }
    per (u = ZEPHYRUM; u < III; u++)
    {
        materiae->rudera[u]  = _materia(structor, COLORES[lapis][I],
            UMBRAE_RUDERUM[u]);
        materiae->saxa[u]    = _materia(structor,
            COLORES[lapis][ZEPHYRUM], UMBRAE_SAXORUM[u]);
        si (   materiae->rudera[u] < ZEPHYRUM
            || materiae->saxa[u] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    materiae->later = _materia(structor, COLOR_LATERIS, 0.95);
    redde materiae->later >= ZEPHYRUM;
}

b32
castella_statua_materias_gressus (
            StatuaStructor* structor,
    CastellaStatuaMateriae* materiae)
{
    hic_manens constans f64 CINEREUS[III] = { 0.5, 0.5, 0.5 };
                        s32 una;
                        s32 genus;
                        s32 u;

    si (!structor || !materiae)
    {
        redde FALSUM;
    }
    una = _materia(structor, CINEREUS, 1.0);
    si (una < ZEPHYRUM)
    {
        redde FALSUM;
    }
    memset(materiae, ZEPHYRUM, magnitudo(*materiae));
    per (genus = ZEPHYRUM; genus < CASTELLA_STATUA_GENERA; genus++)
    {
        per (u = ZEPHYRUM; u < CASTELLA_STATUA_UMBRAE; u++)
        {
            materiae->genera[genus][u] = una;
        }
    }
    per (u = ZEPHYRUM; u < III; u++)
    {
        materiae->rudera[u]  = una;
        materiae->saxa[u]    = una;
    }
    materiae->later    = una;
    materiae->gressus  = VERUM;
    redde VERUM;
}


/* ==================================================
 * Murus
 * ================================================== */

/* locus vicinus: circum in muro clauso, -I extra fines aperti */
interior s32
_ad (
    constans Murus* m,
               s32  k)
{
    si (m->clausus)
    {
        redde ((k % m->loci) + m->loci) % m->loci;
    }
    redde (k < ZEPHYRUM || k >= m->loci) ? -I : k;
}

interior b32
_solida (
    constans Murus* m,
               s32  h,
               s32  k,
               s32  d)
{
    i8 status = m->status[muri_cellula(m, h, k, d)];

    redde status == MURI_STANS || status == MURI_SEPULTA;
}

/* quantum intro stratum d incipiat (d III: facies interior) */
interior f64
_altum (
    constans MuriSegmentum* g,
                       s32  d)
{
    commutatio (d)
    {
        casus ZEPHYRUM:
            redde 0.0;
        casus I:
            redde g->crassitudo * 0.2;
        casus II:
            redde g->crassitudo * 0.8;
        ordinarius:
            redde g->crassitudo;
    }
}

interior s32
_grex (
    constans Murus* m,
               s32  par,
               s32  k)
{
    redde m->via->segmenta[m->locus[par][k].segmentum].grex;
}

/* punctum viae ad s intra segmentum, stratum d, altitudo y */
interior Punctum
_in_muro (
    constans MuriSegmentum* g,
                       f64  s,
                       s32  d,
                       f64  y)
{
    f64 x;
    f64 z;
    f64 n_x;
    f64 n_z;
    f64 q = _altum(g, d);

    muri_in_via(g, s, &x, &z, &n_x, &n_z);
    redde _punctum(x + n_x * q, y, z + n_z * q);
}

/* GRESSUS (castella-spec C21): humus in loco k per tres ordines supra
 * se patet (porta, ostium, ruina ad pedem): ibi humus vincit, et
 * quod supra est (arcus, murus super portam) solum pingitur */
interior b32
_humus_patet (
    constans Murus* m,
               s32  k)
{
    s32 gradus;
    s32 d;

    per (gradus = ZEPHYRUM; gradus < III; gradus++)
    {
        s32 h = m->locus[ZEPHYRUM][k].humus + gradus;

        si (h < ZEPHYRUM || h >= m->ordines)
        {
            perge;
        }
        per (d = ZEPHYRUM; d < MURI_STRATA; d++)
        {
            si (_solida(m, h, k, d))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

interior vacuum
_cellulam_addere (
                     StatuaStructor* s,
    constans CastellaStatuaMateriae* materiae,
                     constans Murus* m,
                                s32  h,
                                s32  k,
                                s32  d,
                CastellaStatuaSumma* summa)
{
          constans MuriVia* via  = m->via;
        constans MuriLocus* p    = &m->locus[h & I][k];
                       s32  par  = h & I;
                       s32  c    = muri_cellula(m, h, k, d);
                       f64  s0   = ((f64)k + (par ? 0.5 : 0.0))
                           * m->passus;
                       f64 s1 = s0 + m->passus;
                       f64 y0 = (f64)(m->basis + h);
                       s32 supra[II];
                       s32 sinister  = _ad(m, k - I);
                       s32 dexter    = _ad(m, k + I);
                       b32 summum_apertum;
                       b32 imum_apertum = FALSUM;
                       b32 apertum_sinistrum;
                       b32 apertum_dextrum;
                       b32 ante;
                       b32 post;
                       b32 fracta;
                       f64 summa_y[IV];
                       s32 materia;
                       s32 subtus;
                       s32 umbra;
                       s32 q;
                       f64 a;
                       i32 ante_facies  = summa->facies;
                       b32 gressus      = materiae->gressus;

    supra[ZEPHYRUM]  = par ? k : sinister;
    supra[I]         = par ? dexter : k;
    summum_apertum   = h + I >= m->ordines || supra[ZEPHYRUM] < ZEPHYRUM
        || supra[I] < ZEPHYRUM
        || !_solida(m, h + I, supra[ZEPHYRUM], d)
        || !_solida(m, h + I, supra[I], d);
    si (h > ZEPHYRUM)
    {
        imum_apertum = supra[ZEPHYRUM] < ZEPHYRUM || supra[I] < ZEPHYRUM
            || !_solida(m, h - I, supra[ZEPHYRUM], d)
            || !_solida(m, h - I, supra[I], d);
    }
    apertum_sinistrum  = sinister < ZEPHYRUM
        || !_solida(m, h, sinister, d)
        || _grex(m, par, sinister) != _grex(m, par, k);
    apertum_dextrum    = dexter < ZEPHYRUM || !_solida(m, h, dexter, d)
        || _grex(m, par, dexter) != _grex(m, par, k);
    ante = d == ZEPHYRUM || !_solida(m, h, k, d - I);
    post = d == II || !_solida(m, h, k, d + I);
    si (gressus)
    {
        /* tabula gressus: summa sola, nisi humus sub eis patet */
        si (!summum_apertum || _humus_patet(m, k))
        {
            redde;
        }
        imum_apertum       = FALSUM;
        apertum_sinistrum  = FALSUM;
        apertum_dextrum    = FALSUM;
        ante               = FALSUM;
        post               = FALSUM;
    }
    si (   !summum_apertum && !imum_apertum && !apertum_sinistrum
        && !apertum_dextrum && !ante && !post)
    {
        redde;
    }
    /* summum FRACTUM: non summum muri, non ambulacrum sub pinnis, non
     * sub cellula numquam structa (fenestra, intervallum pinnarum) */
    fracta = summum_apertum
        && !(   h == p->summum - I
             || (m->pinnae && d != ZEPHYRUM && h == p->summum - III)
             || (   h + I < m->ordines
                 && m->status[muri_cellula(m, h + I, k, d)]
                     == MURI_NULLA));
    per (q = ZEPHYRUM; q < IV; q++)
    {
        s32 fulcrum  = supra[q & I];
        b32 tenetur  = fulcrum >= ZEPHYRUM && h + I < m->ordines
            && _solida(m, h + I, fulcrum, d);

        summa_y[q] = (fracta && !tenetur)
            ? y0 + 1.0 - 0.5 * _unitas(c, X + q, V) : y0 + 1.0;
    }
    /* umbra: pes muri obscurior; alibi tres gradus per cellulam */
    umbra = I + (s32)(_unitas(c, I, V) * 3.0);
    si (umbra > III)
    {
        umbra = III;
    }
    si (h - p->humus < II)
    {
        umbra = ZEPHYRUM;
    }
    materia  = materiae->genera[m->genera[c]][umbra];
    subtus   = materiae->genera[m->genera[c]][ZEPHYRUM];

    /* cellula quae angulum transit in partes secatur, unam per
     * partem rectam aut arcum */
    a = s0;
    dum (a < s1 - 1e-4)
    {
        constans MuriSegmentum* g = &via->segmenta[via->numerus - I];
        f64 w = m->clausus ? fmod(a, via->summa) : a;
        f64 b;
        f64 t0;
        f64 t1;
        Punctum o0;
        Punctum o1;
        Punctum i0;
        Punctum i1;
        Punctum summum_o0;
        Punctum summum_o1;
        Punctum summum_i0;
        Punctum summum_i1;
        Punctum medium;
        s32 j;

        si (w >= via->summa - 1e-6)
        {
            frange;
        }
        per (j = ZEPHYRUM; j < via->numerus; j++)
        {
            si (w < via->segmenta[j].s1 - 1e-6)
            {
                g = &via->segmenta[j];
                frange;
            }
        }
        b = a + (g->s1 - w);
        si (b > s1)
        {
            b = s1;
        }
        si (g->arcus)
        {
            /* eaedem facies in omni ordine */
            f64 finis = (floor(a / m->passus * 2.0 + 1e-6) + 1.0)
                * m->passus / 2.0;

            si (finis < b)
            {
                b = finis;
            }
        }
        t0         = w - g->s0;
        t1         = t0 + b - a;
        o0         = _in_muro(g, t0, d, y0);
        o1         = _in_muro(g, t1, d, y0);
        i0         = _in_muro(g, t0, d + I, y0);
        i1         = _in_muro(g, t1, d + I, y0);
        summum_o0  = _in_muro(g, t0, d, summa_y[ZEPHYRUM]);
        summum_o1  = _in_muro(g, t1, d, summa_y[I]);
        summum_i0  = _in_muro(g, t0, d + I, summa_y[II]);
        summum_i1  = _in_muro(g, t1, d + I, summa_y[III]);
        medium = _punctum((o0.x + o1.x + i0.x + i1.x) / 4.0, y0 + 0.4,
            (o0.z + o1.z + i0.z + i1.z) / 4.0);
        si (ante)
        {
            _quadratum(s, materia, o1, o0, summum_o0, summum_o1,
                medium);
            summa->facies++;
        }
        si (post)
        {
            _quadratum(s, materia, i0, i1, summum_i1, summum_i0,
                medium);
            summa->facies++;
        }
        si (summum_apertum)
        {
            _quadratum(s, materia, summum_o0, summum_i0, summum_i1,
                summum_o1, medium);
            summa->facies++;
        }
        si (imum_apertum)
        {
            _quadratum(s, subtus, o0, o1, i1, i0, medium);
            summa->facies++;
        }
        si (apertum_sinistrum && a == s0)
        {
            _quadratum(s, materia, o0, i0, summum_i0, summum_o0,
                medium);
            summa->facies++;
        }
        si (   (apertum_dextrum && b == s1)
            || (!gressus && g->s1 - w <= b - a + 1e-6 && !g->arcus))
        {
            _quadratum(s, materia, i1, o1, summum_o1, summum_i1,
                medium);
            summa->facies++;
        }
        a = b;
    }
    si (summa->facies != ante_facies)
    {
        summa->cellulae++;
    }
}


/* ==================================================
 * Rudera
 * ================================================== */

#define ACERVI_PUNCTA VII

nomen structura {
    Punctum puncta[ACERVI_PUNCTA];
        b32 adest;
} Ordo;

/* saxum solutum: capsa 1.5 x 0.95 x 1 versa et posita */
interior vacuum
_saxum_addere (
    StatuaStructor* s,
               s32  materia,
           Punctum  locus,
               f64  scala,
               s32  r)
{
    hic_manens constans s32 FACIES[VI][IV] = {
        { 0, 1, 3, 2 }, { 4, 6, 7, 5 }, { 0, 4, 5, 1 },
        { 2, 3, 7, 6 }, { 0, 2, 6, 4 }, { 1, 5, 7, 3 }
    };
    Punctum anguli[VIII];
        f64 a   = (_unitas(r, I, LXI) - 0.5) * 0.9;
        f64 b   = _unitas(r, II, LXI) * 6.0;
        f64 c   = (_unitas(r, III, LXI) - 0.5) * 0.9;
        f64 ca  = cos(a);
        f64 sa  = sin(a);
        f64 cb  = cos(b);
        f64 sb  = sin(b);
        f64 cc  = cos(c);
        f64 sc  = sin(c);
        s32 i;

    per (i = ZEPHYRUM; i < VIII; i++)
    {
        f64 x = ((i & I) ? 0.75 : -0.75) * scala;
        f64 y = ((i & II) ? 0.475 : -0.475) * scala;
        f64 z = ((i & IV) ? 0.5 : -0.5) * scala;
        f64 t;

        /* circa z, deinde y, deinde x */
        t          = x * cc - y * sc;
        y          = x * sc + y * cc;
        x          = t;
        t          = x * cb + z * sb;
        z          = -x * sb + z * cb;
        x          = t;
        t          = y * ca - z * sa;
        z          = y * sa + z * ca;
        y          = t;
        anguli[i]  = _punctum(locus.x + x, locus.y + y, locus.z + z);
    }
    per (i = ZEPHYRUM; i < VI; i++)
    {
        _quadratum(s, materia, anguli[FACIES[i][ZEPHYRUM]],
            anguli[FACIES[i][I]], anguli[FACIES[i][II]],
            anguli[FACIES[i][III]], locus);
    }
}

interior vacuum
_rudera_addere (
                     StatuaStructor* s,
    constans CastellaStatuaMateriae* materiae,
                     constans Murus* m,
                                s32  copia,
                                f64  turris,
                       MuriAltitudo  altitudo,
                             vacuum* datum,
                       constans f64* foris,
                       constans f64* intus,
                               Ordo* ordines,
                CastellaStatuaSumma* summa)
{
    s32 n = m->loci;
    s32 k;
    s32 j;
    s32 i;

    per (k = ZEPHYRUM; k < n; k++)
    {
            constans MuriLocus* p = &m->locus[ZEPHYRUM][k];
        constans MuriSegmentum* g = &m->via->segmenta[p->segmentum];
        f64 t = g->crassitudo;
        f64 extra = foris[k] * (0.75 + 0.5 * _unitas(k, I, XXXI));
        f64 spatium = 99.0;
        f64 intra = intus[k] * (0.75 + 0.5 * _unitas(k, II, XXXI));
        f64 lata_extra;
        f64 lata_intra;
        f64 alta[ACERVI_PUNCTA];
        f64 quam[ACERVI_PUNCTA];

        si (g->turris)
        {
            spatium = (g->radius > 0.0 ? g->radius : turris) - t - 0.3;
            si (spatium < 0.6)
            {
                spatium = 0.6;
            }
        }
        si (intra > 7.0)
        {
            intra = 7.0;
        }
        lata_extra  = extra * 1.43 * (0.75 + 0.5 * _unitas(k, III,
            XXXI))
            + 0.1;
        lata_intra  = intra * 1.43 * (0.75 + 0.5 * _unitas(k, IV, XXXI))
            + 0.1;
        si (lata_intra > spatium)
        {
            lata_intra = spatium;
        }
        /* quam[]: distantia a facie exteriore intro; alta[]: supra
         * humum, aut -I: in humo mersum */
        quam[ZEPHYRUM]  = -lata_extra;
        alta[ZEPHYRUM]  = -1.0;
        quam[I]         = -lata_extra * 0.5;
        alta[I]         = extra * 0.56
            * (0.75 + 0.5 * _unitas(k, V, XXXI)) - 0.1;
        quam[II]   = 0.05;
        alta[II]   = extra - 0.1;
        quam[III]  = t * 0.5;
        alta[III]  = (extra > intra ? extra : intra) * 0.95 - 0.1;
        quam[IV]   = t - 0.05;
        alta[IV]   = intra - 0.1;
        quam[V]    = t + lata_intra * 0.5;
        alta[V]         = intra * 0.56
            * (0.75 + 0.5 * _unitas(k, VI, XXXI)) - 0.1;
        quam[VI] = t + lata_intra;
        alta[VI] = -1.0;
        per (j = ZEPHYRUM; j < ACERVI_PUNCTA; j++)
        {
            f64 x = p->x + p->n_x * quam[j];
            f64 z = p->z + p->n_z * quam[j];
            f64 y = altitudo(datum, x, z);

            ordines[k].puncta[j] = _punctum(x,
                (j == ZEPHYRUM || j == VI) ? y - 0.35 : y + alta[j], z);
        }
        ordines[k].adest = extra + intra > 0.35;

        /* saxa soluta in acervis (in tabula gressus nulla) */
        si (copia <= IV || materiae->gressus)
        {
            perge;
        }
        per (i = ZEPHYRUM; i < V; i++)
        {
            b32 foras    = (i & I) == ZEPHYRUM;
            f64 acervus  = foras ? extra : intra;
            f64 lata     = foras ? lata_extra : lata_intra;
            f64 f;
            f64 ubi;
            f64 secundum;
            f64 x;
            f64 z;
            f64 y;
            f64 supra;
            s32 r        = i * XCI + k;
            s32 materia;
            f64 gradus;

            si (   acervus < 0.4
                || _unitas(k, i, XLI) > 0.35 + acervus * 0.16)
            {
                perge;
            }
            f = pow(_unitas(k, i, XLII), 0.7)
                * (foras ? 1.5 : (g->turris ? 0.8 : 1.4));
            ubi       = foras ? -lata * f - 0.3 : t + lata * f + 0.3;
            secundum  = (_unitas(k, i, XLIII) - 0.5) * m->passus;
            supra     = acervus * (1.0 - f);
            si (supra < 0.0)
            {
                supra = 0.0;
            }
            x        = p->x + p->n_x * ubi;
            z        = p->z + p->n_z * ubi;
            y        = altitudo(datum, x, z) + supra - 0.12 + 0.2;
            gradus   = _unitas(r, V, LXI) * 3.0;
            materia  = materiae->saxa[gradus >= 3.0 ? II : (s32)gradus];
            si (materiae->lateres && _unitas(r, IV, LXI) < 0.14)
            {
                materia = materiae->later;
            }
            _saxum_addere(s, materia, _punctum(x - p->n_z * secundum, y,
                z + p->n_x * secundum),
                0.7 + 0.5 * _unitas(k, i, XLIV), r);
            summa->saxa++;
        }
    }
    per (k = ZEPHYRUM; k < (m->clausus ? n : n - I); k++)
    {
        constans Ordo* a = &ordines[k];
        constans Ordo* b = &ordines[(k + I) % n];

        si (!a->adest && !b->adest)
        {
            perge;
        }
        per (j = ZEPHYRUM; j + I < ACERVI_PUNCTA; j++)
        {
                f64 gradus = _unitas(k, j, LII) * 3.0;
            Punctum sub = _punctum(
                (a->puncta[j].x + b->puncta[j + I].x) / 2.0,
                (a->puncta[j].y + b->puncta[j + I].y) / 2.0 - 5.0,
                (a->puncta[j].z + b->puncta[j + I].z) / 2.0);

            _quadratum(s, materiae->rudera[gradus >= 3.0 ? II
                : (s32)gradus], a->puncta[j], a->puncta[j + I],
                b->puncta[j + I], b->puncta[j], sub);
            summa->acervi++;
        }
    }
}

b32
castella_statua_murum_addere (
                            Piscina* piscina,
                     StatuaStructor* structor,
    constans CastellaStatuaMateriae* materiae,
                     constans Murus* murus,
                                s32  rudera,
                                f64  turris,
                       MuriAltitudo  altitudo,
                             vacuum* datum,
                CastellaStatuaSumma* summa)
{
    CastellaStatuaSumma numeri;
                    s32 h;
                    s32 k;
                    s32 d;

    si (   !piscina || !structor || !materiae || !murus || !murus->via
        || !altitudo)
    {
        redde FALSUM;
    }
    memset(&numeri, ZEPHYRUM, magnitudo(numeri));
    per (h = ZEPHYRUM; h < murus->ordines; h++)
    {
        per (k = ZEPHYRUM; k < murus->loci; k++)
        {
            constans MuriLocus* p = &murus->locus[h & I][k];

            si (h >= p->summum || h < p->humus - II)
            {
                perge;
            }
            per (d = ZEPHYRUM; d < MURI_STRATA; d++)
            {
                si (_solida(murus, h, k, d))
                {
                    _cellulam_addere(structor, materiae, murus, h, k,
                        d, &numeri);
                }
            }
        }
    }
    si (rudera > ZEPHYRUM)
    {
        memoriae_index n = (memoriae_index)murus->loci;
         f64* foris    = (f64*)piscina_conari_allocare(piscina,
             n * magnitudo(f64));
         f64* intus    = (f64*)piscina_conari_allocare(piscina,
             n * magnitudo(f64));
        Ordo* ordines  = (Ordo*)piscina_conari_allocare(piscina,
            n * magnitudo(Ordo));

        si (   !foris || !intus || !ordines
            || !muri_rudera(murus, rudera, foris, intus))
        {
            redde FALSUM;
        }
        _rudera_addere(structor, materiae, murus, rudera, turris,
            altitudo, datum, foris, intus, ordines, &numeri);
    }
    si (summa)
    {
        *summa = numeri;
    }
    redde VERUM;
}
