/* muri_statua.c - murum dirutum in statuam vertere: vide
 * muri_statua.h */
#include "muri_statua.h"
#include "muri_arcus.h"
#include "muri_pes.h"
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

/* quadratum a b c d, a puncto `intus` aversum; coordinatae texturae
 * octo (s t per verticem, ordine a b c d) aut NIHIL */
interior vacuum
_quadratum (
    StatuaStructor* s,
               s32  materia,
           Punctum  a,
           Punctum  b,
           Punctum  c,
           Punctum  d,
           Punctum  intus,
      constans f32* coordinatae)
{
    f32 altera[VI];

    si (!coordinatae)
    {
        statua_structor_triangulum(s, materia, _vector(a), _vector(b),
            _vector(c), _vector(intus), NIHIL);
        statua_structor_triangulum(s, materia, _vector(a), _vector(c),
            _vector(d), _vector(intus), NIHIL);
        redde;
    }
    altera[ZEPHYRUM]  = coordinatae[ZEPHYRUM];
    altera[I]         = coordinatae[I];
    altera[II]        = coordinatae[IV];
    altera[III]       = coordinatae[V];
    altera[IV]        = coordinatae[VI];
    altera[V]         = coordinatae[VII];
    statua_structor_triangulum(s, materia, _vector(a), _vector(b),
        _vector(c), _vector(intus), coordinatae);
    statua_structor_triangulum(s, materia, _vector(a), _vector(c),
        _vector(d), _vector(intus), altera);
}

/* octo coordinatae in tabulam */
interior vacuum
_coordinatae (
    f32* tabula,
    f64  s0,
    f64  t0,
    f64  s1,
    f64  t1,
    f64  s2,
    f64  t2,
    f64  s3,
    f64  t3)
{
    tabula[ZEPHYRUM]  = (f32)s0;
    tabula[I]         = (f32)t0;
    tabula[II]        = (f32)s1;
    tabula[III]       = (f32)t1;
    tabula[IV]        = (f32)s2;
    tabula[V]         = (f32)t2;
    tabula[VI]        = (f32)s3;
    tabula[VII]       = (f32)t3;
}


/* ==================================================
 * Materiae
 * ================================================== */

/* colores officinae. Muscus et lichen: officina, linearis [.10 .15 .04]
 * et [.42 .39 .18]; hic sRGB */
#define LATER_ET_VITA \
    { 0.55, 0.33, 0.26 }, { 0.35, 0.43, 0.22 }, { 0.68, 0.66, 0.46 }, \
    { 0.38, 0.68 }, 0.40, 0.75
hic_manens constans MuriColores COLORES[MURI_LAPIDES] = {
    { { 0.60, 0.60, 0.64 }, { 0.45, 0.42, 0.40 }, { 0.69, 0.69, 0.72 },
        { 0.40, 0.41, 0.46 }, LATER_ET_VITA, VERUM },
    { { 0.74, 0.54, 0.37 }, { 0.58, 0.42, 0.30 }, { 0.81, 0.62, 0.44 },
        { 0.50, 0.31, 0.23 }, LATER_ET_VITA, FALSUM },
    { { 0.80, 0.77, 0.67 }, { 0.62, 0.57, 0.47 }, { 0.88, 0.85, 0.76 },
        { 0.55, 0.53, 0.49 }, LATER_ET_VITA, FALSUM }
};

b32
muri_statua_colores (
            s32  lapis,
    MuriColores* colores)
{
    si (!colores || lapis < ZEPHYRUM || lapis >= MURI_LAPIDES)
    {
        redde FALSUM;
    }
    *colores = COLORES[lapis];
    redde VERUM;
}

/* non-numerus quoque cadit */
interior b32
_intra (
    constans f64* valores,
             s32  numerus)
{
    s32 u;

    per (u = ZEPHYRUM; u < numerus; u++)
    {
        si (!(valores[u] >= 0.0 && valores[u] <= 1.0))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
muri_statua_colores_valent (
    constans MuriColores* colores)
{
    redde colores
        && _intra(colores->facies, III) && _intra(colores->nucleus, III)
        && _intra(colores->angulus, III) && _intra(colores->tabula, III)
        && _intra(colores->later, III) && _intra(colores->muscus, III)
        && _intra(colores->lichen, III)
        && _intra(colores->muscus_mixtio, II)
        && _intra(&colores->lichen_mixtio, I)
        && _intra(&colores->cacumen_mixtio, I);
}

/* color faciei aut lapidis alterius, e_x petra loci si iubetur (facies
 * nigra rationem non habet: suus manet) */
interior vacuum
_colorem_lapidis (
    constans MuriColores* c,
    constans MuriMateria* texturae,
            constans f64* suus,
                     f64* exitus)
{
    s32 u;

    per (u = ZEPHYRUM; u < III; u++)
    {
        exitus[u] = suus[u];
        si (   c->petra && texturae && texturae->petra
            && c->facies[u] > 0.0)
        {
            exitus[u] = (f64)texturae->medius[u] / 255.0 * suus[u]
                / c->facies[u];
        }
    }
}

interior vacuum
_mixtus (
    constans f64* a,
    constans f64* b,
             f64  pondus,
             f64* exitus)
{
    s32 u;

    per (u = ZEPHYRUM; u < III; u++)
    {
        exitus[u] = a[u] + (b[u] - a[u]) * pondus;
    }
}

/* color sRGB per umbram LINEAREM multiplicatus, ut materia.
 * exemplar < 0: color planus; aliter materia exemplaris (textura
 * eius) cum hoc colore iteratur */
interior s32
_materia (
    StatuaStructor* s,
               s32  exemplar,
      constans f64* color,
               f64  umbra)
{
    f64 m = pow(umbra, 1.0 / 2.2) * 255.0;
    f64 r = color[ZEPHYRUM] * m;
    f64 g = color[I] * m;
    f64 b = color[II] * m;

    r = r > 255.0 ? 255.0 : r;
    g = g > 255.0 ? 255.0 : g;
    b = b > 255.0 ? 255.0 : b;
    si (exemplar >= ZEPHYRUM)
    {
        redde statua_structor_materia_similis(s, exemplar, (f32)r,
            (f32)g, (f32)b);
    }
    redde statua_structor_materia(s, (f32)r, (f32)g, (f32)b, FALSUM);
}

/* materia cum tribus tabulis tegulae; -I si deficit */
interior s32
_exemplar (
            StatuaStructor* s,
    constans TexturaGenita* tegula)
{
    s32 materia = statua_structor_materia_texturae(s, &tegula->color);

    si (materia < ZEPHYRUM)
    {
        redde -I;
    }
    si (tegula->normales.pixela)
    {
        (vacuum)statua_structor_tabulam_normalium(s, materia,
            &tegula->normales, 1.0f);
    }
    si (tegula->physica.pixela)
    {
        (vacuum)statua_structor_tabulam_physicam(s, materia,
            &tegula->physica, 0.6f);
    }
    redde materia;
}

b32
muri_statua_materias_parare (
              StatuaStructor* structor,
        constans MuriColores* colores,
                         b32  lateres,
        constans MuriMateria* texturae,
          MuriStatuaMateriae* materiae)
{
    /* pes muri et subtus; deinde tres gradus (0.88 .. 1.12) */
    hic_manens constans f64 UMBRAE[MURI_STATUA_UMBRAE] = {
        0.72, 0.92, 1.0, 1.08
    };
    hic_manens constans f64  UMBRAE_RUDERUM[III] = { 0.86, 0.97, 1.09 };
    hic_manens constans f64  UMBRAE_SAXORUM[III] = { 0.82, 0.95, 1.08 };
                        f64  facies[III];
                        f64  nucleus[III];
                        f64  angulus[III];
                        f64  tabula[III];
               constans f64* generis[MURI_STATUA_GENERA];
                        s32  strata   = -I;
                        s32  rudis    = -I;
                        s32  solutus  = -I;
                        s32  genus;
                        s32  u;

    si (   !structor || !materiae
        || !muri_statua_colores_valent(colores))
    {
        redde FALSUM;
    }
    memset(materiae, ZEPHYRUM, magnitudo(*materiae));
    materiae->lateres = lateres;
    _colorem_lapidis(colores, texturae, colores->facies, facies);
    _colorem_lapidis(colores, texturae, colores->nucleus, nucleus);
    _colorem_lapidis(colores, texturae, colores->angulus, angulus);
    _colorem_lapidis(colores, texturae, colores->tabula, tabula);
    si (texturae)
    {
        statua_structor_texturas_alienas(structor, VERUM);
        strata   = _exemplar(structor, &texturae->strata);
        rudis    = _exemplar(structor, &texturae->rudis);
        solutus  = _exemplar(structor, &texturae->lapis);
        statua_structor_texturas_alienas(structor, FALSUM);
        /* saxa soluta versa iacent: lapis per locum proicitur */
        si (   strata < ZEPHYRUM || rudis < ZEPHYRUM
            || solutus < ZEPHYRUM
            || !statua_structor_materiam_proicere(structor, solutus,
                MURI_MATERIA_LAPIDIS_TEGULA))
        {
            redde FALSUM;
        }
        materiae->texturae  = VERUM;
        materiae->lapides   = texturae->lapides;
    }
    per (genus = ZEPHYRUM; genus < MURI_STATUA_GENERA; genus++)
    {
        constans f64* color;

        commutatio (genus)
        {
            casus MURI_NUCLEUS:
                color = nucleus;
                frange;
            casus MURI_ANGULUS:
            casus MURI_LIMEN_SUPERUM:
                color = angulus;
                frange;
            casus MURI_FASCIA:
                color = lateres ? colores->later : tabula;
                frange;
            ordinarius:
                color = facies;
                frange;
        }
        per (u = ZEPHYRUM; u < MURI_STATUA_UMBRAE; u++)
        {
            materiae->genera[genus][u] = _materia(structor, strata,
                color, UMBRAE[u]);
            materiae->rudia[genus][u] = texturae
                ? _materia(structor, rudis, color, UMBRAE[u])
                : materiae->genera[genus][u];
            si (   materiae->genera[genus][u] < ZEPHYRUM
                || materiae->rudia[genus][u] < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
        generis[genus] = color;
    }
    per (u = ZEPHYRUM; u < III; u++)
    {
        materiae->rudera[u]  = _materia(structor, rudis, nucleus,
            UMBRAE_RUDERUM[u]);
        materiae->saxa[u]    = _materia(structor, solutus,
            facies, UMBRAE_SAXORUM[u]);
        si (   materiae->rudera[u] < ZEPHYRUM
            || materiae->saxa[u] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    materiae->later = _materia(structor, solutus, colores->later,
        0.95);
    si (materiae->later < ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* muscus et lichen POST ceteras (indices earum manent): color
     * generis ad viride aut pallidum mixtus, tegula strata; summum
     * muscosum tegula rudi */
    per (genus = ZEPHYRUM; genus < MURI_STATUA_GENERA; genus++)
    {
        f64 mixtus[III];

        per (u = ZEPHYRUM; u < II; u++)
        {
            _mixtus(generis[genus], colores->muscus,
                colores->muscus_mixtio[u],
                mixtus);
            materiae->muscus[genus][u] = _materia(structor, strata,
                mixtus, 0.95);
            si (materiae->muscus[genus][u] < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
        _mixtus(generis[genus], colores->lichen,
            colores->lichen_mixtio,
            mixtus);
        materiae->lichen[genus] = _materia(structor, strata, mixtus,
            1.0);
        si (materiae->lichen[genus] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    {
        f64 mixtus[III];

        _mixtus(nucleus, colores->muscus, colores->cacumen_mixtio,
            mixtus);
        materiae->cacumen = _materia(structor, rudis, mixtus, 0.95);
    }
    redde materiae->cacumen >= ZEPHYRUM;
}

b32
muri_statua_cuneos_parare (
              StatuaStructor* structor,
        constans MuriColores* colores,
        constans MuriMateria* texturae,
                         f64  iunctura,
          MuriStatuaMateriae* materiae)
{
    hic_manens constans f64 UMBRAE[III]  = { 0.88, 1.0, 1.1 };
                        f64 angulus[III];
                        s32 lapis = -I;
                        s32 u;

    si (   !structor || !materiae || !(iunctura >= 0.0)
        || iunctura > 0.5 || !muri_statua_colores_valent(colores))
    {
        redde FALSUM;
    }
    _colorem_lapidis(colores, texturae, colores->angulus, angulus);
    si (texturae)
    {
        statua_structor_texturas_alienas(structor, VERUM);
        lapis = _exemplar(structor, &texturae->lapis);
        statua_structor_texturas_alienas(structor, FALSUM);
        si (   lapis < ZEPHYRUM || !statua_structor_materiam_proicere(
                structor, lapis, MURI_MATERIA_LAPIDIS_TEGULA))
        {
            redde FALSUM;
        }
    }
    per (u = ZEPHYRUM; u < III; u++)
    {
        materiae->cunei[u] = _materia(structor, lapis, angulus,
            UMBRAE[u]);
        si (materiae->cunei[u] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    materiae->iuncturae     = _materia(structor, -I, angulus,
        0.3);
    materiae->iunctura      = iunctura;
    materiae->cunei_parati  = materiae->iuncturae >= ZEPHYRUM;
    redde materiae->cunei_parati;
}

b32
muri_statua_materias_gressus (
            StatuaStructor* structor,
        MuriStatuaMateriae* materiae)
{
    hic_manens constans f64 CINEREUS[III] = { 0.5, 0.5, 0.5 };
                        s32 una;
                        s32 genus;
                        s32 u;

    si (!structor || !materiae)
    {
        redde FALSUM;
    }
    una = _materia(structor, -I, CINEREUS, 1.0);
    si (una < ZEPHYRUM)
    {
        redde FALSUM;
    }
    memset(materiae, ZEPHYRUM, magnitudo(*materiae));
    per (genus = ZEPHYRUM; genus < MURI_STATUA_GENERA; genus++)
    {
        per (u = ZEPHYRUM; u < MURI_STATUA_UMBRAE; u++)
        {
            materiae->genera[genus][u]      = una;
            materiae->rudia[genus][u]       = una;
            materiae->muscus[genus][u & I]  = una;
            materiae->lichen[genus]         = una;
        }
    }
    per (u = ZEPHYRUM; u < III; u++)
    {
        materiae->rudera[u]  = una;
        materiae->saxa[u]    = una;
    }
    materiae->later    = una;
    materiae->cacumen  = una;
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

/* segmentum rectum quod segmento recto g ad finem (aut ad initium)
 * iungitur, si est; aliter NIHIL */
interior constans MuriSegmentum*
_iunctum (
             constans Murus* m,
     constans MuriSegmentum* g,
                        b32  ad_finem)
{
           constans MuriVia* via = m->via;
                        s32  j   = (s32)(g - via->segmenta)
                            + (ad_finem ? I : -I);
     constans MuriSegmentum* v;

    si (j < ZEPHYRUM || j >= via->numerus)
    {
        si (!m->clausus)
        {
            redde NIHIL;
        }
        j = j < ZEPHYRUM ? via->numerus - I : ZEPHYRUM;
    }
    v = &via->segmenta[j];
    si (v == g || g->arcus || v->arcus)
    {
        redde NIHIL;
    }
    redde v;
}

/* SECTIO iuncturae: ubi linea strati d segmenti g lineam strati
 * d_vicini segmenti v secat. Punctum in linea PROPRIA segmenti g
 * manet (solum secundum murum movetur: crassitudo numquam mutatur).
 * FALSUM si lineae fere parallelae sunt aut punctum longius quam
 * 'limes' a fine segmenti g abest */
interior b32
_sectio (
    constans MuriSegmentum* g,
    constans MuriSegmentum* v,
                       b32  ad_finem,
                       s32  d,
                       s32  d_vicini,
                       f64  limes,
                       f64* x,
                       f64* z)
{
    f64 g_x;
    f64 g_z;
    f64 v_x;
    f64 v_z;
    f64 n_x;
    f64 n_z;
    f64 crux = g->d_x * v->d_z - g->d_z * v->d_x;
    f64 t;

    si (fabs(crux) < 0.17)
    {
        redde FALSUM;
    }
    muri_in_via(g, ad_finem ? g->s1 - g->s0 : 0.0, &g_x, &g_z, &n_x,
        &n_z);
    g_x += n_x * _altum(g, d);
    g_z += n_z * _altum(g, d);
    muri_in_via(v, ad_finem ? 0.0 : v->s1 - v->s0, &v_x, &v_z, &n_x,
        &n_z);
    v_x  += n_x * _altum(v, d_vicini);
    v_z  += n_z * _altum(v, d_vicini);
    t    = ((v_x - g_x) * v->d_z - (v_z - g_z) * v->d_x) / crux;
    si (fabs(t) > limes)
    {
        redde FALSUM;
    }
    *x = g_x + g->d_x * t;
    *z = g_z + g->d_z * t;
    redde VERUM;
}

/* punctum viae ad s intra segmentum, stratum d, altitudo y.
 * Fines segmentorum rectorum QUADRATI erant; in iuncturis cuneus
 * apertus manebat. Duo genera iuncturae:
 * - ANGULUS verus (fines in eodem puncto: cursus ad cursum sine
 *   turri): stratum ibi finitur ubi linea eius lineam eiusdem strati
 *   vicini secat; fines amborum congruunt.
 * - LATUS TURRIS ad cursum: latus in facie EXTERIORE cursus stat,
 *   in medio eius (cursus post latus pergit; fines non congruunt).
 *   Latus solum ad faciem exteriorem cursus secatur; cursus manet.
 * Iunctura TOTA aut iungitur aut non (strata extrema ambo sectionem
 * habere debent), ne stratum unum moveatur et alterum maneat */
interior Punctum
_in_muro (
            constans Murus* m,
    constans MuriSegmentum* g,
                       f64  s,
                       s32  d,
                       f64  y)
{
    constans MuriSegmentum* v         = NIHIL;
                       b32  ad_finem  = FALSUM;
                       f64  x;
                       f64  z;
                       f64  n_x;
                       f64  n_z;
                       f64  q = _altum(g, d);

    si (s <= 1e-6)
    {
        v = _iunctum(m, g, FALSUM);
    }
    alioquin si (s >= g->s1 - g->s0 - 1e-6)
    {
        v         = _iunctum(m, g, VERUM);
        ad_finem  = VERUM;
    }
    si (v)
    {
        f64 v_x;
        f64 v_z;
        f64 limes;
        s32 d_vicini = -I;
        s32 extremum = ZEPHYRUM;

        muri_in_via(g, ad_finem ? g->s1 - g->s0 : 0.0, &x, &z, &n_x,
            &n_z);
        muri_in_via(v, ad_finem ? 0.0 : v->s1 - v->s0, &v_x, &v_z,
            &n_x, &n_z);
        si (fabs(v_x - x) < 1e-4 && fabs(v_z - z) < 1e-4)
        {
            /* angulus verus */
            d_vicini = d;
            extremum = III;
            limes     = (g->crassitudo > v->crassitudo ? g->crassitudo
                : v->crassitudo) * 2.0;
        }
        alioquin si (g->turris && !v->turris)
        {
            /* latus turris ad faciem exteriorem cursus */
            d_vicini  = ZEPHYRUM;
            /* latus ad XLV gradus obliquum crassitudinem totam labitur:
             * limes bis crassitudo, ne aequalitas fluitans decidat */
            limes     = g->crassitudo * 2.0;
        }
        si (   d_vicini >= ZEPHYRUM
            && _sectio(g, v, ad_finem, ZEPHYRUM, ZEPHYRUM, limes, &x,
                   &z)
            && _sectio(g, v, ad_finem, III, extremum, limes, &x, &z)
            && _sectio(g, v, ad_finem, d, d_vicini, limes, &x, &z))
        {
            redde _punctum(x, y, z);
        }
    }
    muri_in_via(g, s, &x, &z, &n_x, &n_z);
    redde _punctum(x + n_x * q, y, z + n_z * q);
}


/* ==================================================
 * Murus longinquus
 * ================================================== */

/* umbra coloris medii: iuncturae et umbrae cellularum */
#define UMBRA_LONGINQUA   0.82
/* columna quae humum tangit tantum infra eam mergitur (terra
 * longinqua demissa et rudis est) */
#define MERSIO_LONGINQUA  3.0
/* loci plurimi in columna una iuncti */
#define IUNCTI_LONGINQUI  VIII
/* spatia stantia plurima in loco uno (murus, limen superum, pars
 * super fenestram) */
#define SPATIA_LONGINQUA  III

/* punctum ad s viae TOTIUS; q: 0 facies exterior, I interior */
interior Punctum
_in_via_tota (
    constans Murus* m,
               f64  s,
               f64  q,
               f64  y)
{
          constans MuriVia* via  = m->via;
    constans MuriSegmentum* g    = &via->segmenta[via->numerus - I];
                       f64  w    = s;
                       f64  x;
                       f64  z;
                       f64  n_x;
                       f64  n_z;
                       s32  j;

    si (m->clausus)
    {
        w = fmod(s, via->summa);
        si (w < 0.0)
        {
            w += via->summa;
        }
    }
    per (j = ZEPHYRUM; j < via->numerus; j++)
    {
        si (w < via->segmenta[j].s1 - 1e-6)
        {
            g = &via->segmenta[j];
            frange;
        }
    }
    w -= g->s0;
    si (w > g->s1 - g->s0)
    {
        w = g->s1 - g->s0;
    }
    si (w < 0.0)
    {
        w = 0.0;
    }
    muri_in_via(g, w, &x, &z, &n_x, &n_z);
    redde _punctum(x + n_x * q * g->crassitudo, y,
        z + n_z * q * g->crassitudo);
}

/* stetne lapis in medio cellulae? Cum arcubus: lapis qui punctum
 * medium re vera tenet, aut cuneus, aut nihil */
interior b32
_stat_procul (
    constans Murus* m,
               s32  h,
               s32  k,
               s32  d)
{
    s32 c;

    si (!m->sectiones)
    {
        redde _solida(m, h, k, d);
    }
    c = muri_dominus(m, ((f64)k + 0.5) * m->passus,
        ((f64)(m->basis + h) + 0.5) * m->ordo_altitudo, d);
    redde c >= ZEPHYRUM && (m->status[c] == MURI_STANS
        || m->status[c] == MURI_SEPULTA);
}

/* SPATIA stantia loci k: series cellularum continuarum [imum,
 * summum), ab imo. Spatium totum sub humo (sepultum) omittitur;
 * plura quam SPATIA_LONGINQUA in ultimum iunguntur. Redde: numerus */
interior s32
_columnae_spatia (
    constans Murus* m,
               s32  k,
               s32* initia,
               s32* summa)
{
    s32 humus    = m->locus[ZEPHYRUM][k].humus;
    s32 numerus  = ZEPHYRUM;
    b32 apertum  = FALSUM;
    s32 initium  = ZEPHYRUM;
    s32 h;
    s32 d;

    per (h = ZEPHYRUM; h <= m->ordines; h++)
    {
        b32 stat = FALSUM;

        per (d = ZEPHYRUM; h < m->ordines && d < MURI_STRATA; d++)
        {
            si (_stat_procul(m, h, k, d))
            {
                stat = VERUM;
                frange;
            }
        }
        si (stat && !apertum)
        {
            apertum = VERUM;
            initium = h;
        }
        alioquin si (!stat && apertum)
        {
            apertum = FALSUM;
            si (h <= humus)
            {
                perge;      /* sepultum */
            }
            si (numerus < SPATIA_LONGINQUA)
            {
                initia[numerus]  = initium;
                summa[numerus]   = h;
                numerus++;
            }
            alioquin
            {
                summa[numerus - I] = h;
            }
        }
    }
    redde numerus;
}

s32
muri_statua_materia_longinqua (
              StatuaStructor* structor,
        constans MuriColores* colores,
        constans MuriMateria* texturae)
{
    f64 color[III];

    si (!structor || !muri_statua_colores_valent(colores))
    {
        redde -I;
    }
    _colorem_lapidis(colores, texturae, colores->facies, color);
    redde _materia(structor, -I, color, UMBRA_LONGINQUA);
}

b32
muri_statua_murum_longinquum_addere (
    StatuaStructor* structor,
               s32  materia,
    constans Murus* murus,
               i32* facies)
{
    constans Murus* m = murus;
               s32  k = ZEPHYRUM;

    si (!structor || !m || !m->via || materia < ZEPHYRUM)
    {
        redde FALSUM;
    }
    dum (k < m->loci)
    {
        constans MuriLocus* p = &m->locus[ZEPHYRUM][k];
                       s32  initia[SPATIA_LONGINQUA];
                       s32  summa[SPATIA_LONGINQUA];
                       s32  spatia  = _columnae_spatia(m, k, initia,
                           summa);
                       s32 finis   = k + I;
                       s32 q;
                       f64 s0;
                       f64 s1;

        si (spatia == ZEPHYRUM)
        {
            k++;
            perge;
        }
        si (!m->via->segmenta[p->segmentum].arcus)
        {
            dum (finis < m->loci && finis - k < IUNCTI_LONGINQUI)
            {
                s32 initia_altera[SPATIA_LONGINQUA];
                s32 fines_alteri[SPATIA_LONGINQUA];
                b32 eadem;

                si (   m->locus[ZEPHYRUM][finis].segmentum
                    != p->segmentum
                    || _columnae_spatia(m, finis, initia_altera,
                        fines_alteri) != spatia)
                {
                    frange;
                }
                eadem = VERUM;
                per (q = ZEPHYRUM; q < spatia; q++)
                {
                    si (   initia_altera[q] != initia[q]
                        || fines_alteri[q]  != summa[q])
                    {
                        eadem = FALSUM;
                    }
                }
                si (!eadem)
                {
                    frange;
                }
                finis++;
            }
        }
        s0 = (f64)k * m->passus;
        s1 = (f64)finis * m->passus;
        per (q = ZEPHYRUM; q < spatia; q++)
        {
                b32 pes = initia[q] <= p->humus + I;
                f64 y0  = (f64)(m->basis + initia[q])
                    * m->ordo_altitudo
                    - (pes ? MERSIO_LONGINQUA : 0.0);
                f64 y1 = (f64)(m->basis + summa[q])
                    * m->ordo_altitudo;
            Punctum o0 = _in_via_tota(m, s0, 0.0, y0);
            Punctum o1 = _in_via_tota(m, s1, 0.0, y0);
            Punctum i0 = _in_via_tota(m, s0, 1.0, y0);
            Punctum i1 = _in_via_tota(m, s1, 1.0, y0);
            Punctum a0 = _punctum(o0.x, y1, o0.z);
            Punctum a1 = _punctum(o1.x, y1, o1.z);
            Punctum b0 = _punctum(i0.x, y1, i0.z);
            Punctum b1 = _punctum(i1.x, y1, i1.z);
            Punctum intus = _punctum(
                (o0.x + o1.x + i0.x + i1.x) / 4.0, (y0 + y1) / 2.0,
                (o0.z + o1.z + i0.z + i1.z) / 4.0);

            _quadratum(structor, materia, o0, o1, a1, a0, intus, NIHIL);
            _quadratum(structor, materia, i0, i1, b1, b0, intus, NIHIL);
            _quadratum(structor, materia, a0, a1, b1, b0, intus, NIHIL);
            _quadratum(structor, materia, o0, i0, b0, a0, intus, NIHIL);
            _quadratum(structor, materia, o1, i1, b1, a1, intus, NIHIL);
            si (facies)
            {
                *facies += V;
            }
            si (!pes)
            {
                /* limen superum, murus super fenestram: subtus
                 * quoque videtur */
                _quadratum(structor, materia, o0, o1, i1, i0, intus,
                    NIHIL);
                si (facies)
                {
                    *facies += I;
                }
            }
        }
        k = finis;
    }
    redde VERUM;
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

    per (gradus = ZEPHYRUM; (f64)gradus * m->ordo_altitudo < 3.0;
         gradus++)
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

/* altitudo summi fracti ad partem f (0 .. 1) cellulae: dimidium super
 * quod cellula superior iacet PLANUM manet (aliter sub ea cuneus
 * pateret), dimidium liberum ad angulum suum descendit; si neutrum
 * tenetur, recta inter angulos */
interior f64
_summum_ad (
    f64 sinistrum,
    f64 dextrum,
    f64 planum,
    b32 tenet_sinistrum,
    b32 tenet_dextrum,
    f64 f)
{
    si (tenet_sinistrum && !tenet_dextrum)
    {
        redde f <= 0.5 ? planum
            : planum + (dextrum - planum) * (f - 0.5) * 2.0;
    }
    si (tenet_dextrum && !tenet_sinistrum)
    {
        redde f >= 0.5 ? planum
            : sinistrum + (planum - sinistrum) * f * 2.0;
    }
    redde sinistrum + (dextrum - sinistrum) * f;
}

/* an cellula stans summum FRACTUM habeat cuius angulus saltem unus
 * demittitur: tum summum eius cum vicinis non congruit, et latera
 * inter eas pingenda sunt ne rima pateat */
interior b32
_demissa (
    constans Murus* m,
               s32  h,
               s32  k,
               s32  d)
{
    constans MuriLocus* p    = &m->locus[h & I][k];
                   s32  par  = h & I;
                   s32  supra[II];
                   s32  q;

    si (!_solida(m, h, k, d))
    {
        redde FALSUM;
    }
    supra[ZEPHYRUM]  = par ? k : _ad(m, k - I);
    supra[I]         = par ? _ad(m, k + I) : k;
    si (   h == p->summum - I
        || (m->pinnae && d != ZEPHYRUM && h == p->summum - III)
        || (   h + I < m->ordines
            && m->status[muri_cellula(m, h + I, k, d)] == MURI_NULLA))
    {
        redde FALSUM;
    }
    per (q = ZEPHYRUM; q < II; q++)
    {
        si (   h + I >= m->ordines || supra[q] < ZEPHYRUM
            || !_solida(m, h + I, supra[q], d))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Clausura
 * ================================================== */

/* stetne murus integer? aliter clausura tacet */
interior b32
_clausura_valet (
    constans MuriStatuaMateriae* materiae,
                 constans Murus* m)
{
    s32 numerus;
    s32 c;

    si (   materiae->clausura.strata <= ZEPHYRUM || materiae->gressus
        || !m->clausus || m->aetas > ZEPHYRUM)
    {
        redde FALSUM;
    }
    numerus = muri_cellulae(m);
    per (c = ZEPHYRUM; c < numerus; c++)
    {
        si (   m->status[c] == MURI_LAPSA
            || m->status[c] == MURI_ABLATA)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* finis segmenti in angulo vero, stratis utrimque congruentibus:
 * latera ibi se invicem tegunt */
interior b32
_angulus_iunctus (
            constans Murus* m,
    constans MuriSegmentum* g,
                       b32  ad_finem)
{
    constans MuriSegmentum* v = _iunctum(m, g, ad_finem);
                   Punctum  a;
                   Punctum  b;
                       s32  d;

    si (!v)
    {
        redde FALSUM;
    }
    per (d = ZEPHYRUM; d <= MURI_STRATA; d++)
    {
        a = _in_muro(m, g, ad_finem ? g->s1 - g->s0 : 0.0, d, 0.0);
        b = _in_muro(m, v, ad_finem ? 0.0 : v->s1 - v->s0, d, 0.0);
        si (fabs(a.x - b.x) > 1e-4 || fabs(a.z - b.z) > 1e-4)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* frons cellulae integrae in cursu recto: signum materiae et cursus,
 * idem in lapidibus qui iungi possunt; -I si non potest */
interior s32
_frons_iungenda (
    constans Murus* m,
               s32  h,
               s32  k)
{
    constans MuriLocus* p = &m->locus[h & I][k];
                   s32  c = muri_cellula(m, h, k, ZEPHYRUM);
                   f64  s0 = ((f64)k + ((h & I) ? 0.5 : 0.0))
                       * m->passus;
                   s32 umbra;
                   s32 j;

    si (   h >= p->summum || !_solida(m, h, k, ZEPHYRUM)
        || (m->sectiones && m->sectiones[h * m->loci + k].mutata))
    {
        redde -I;
    }
    per (j = ZEPHYRUM; j < m->via->numerus; j++)
    {
        constans MuriSegmentum* g = &m->via->segmenta[j];

        si (   s0 >= g->s0 - 1e-6 && s0 + m->passus <= g->s1 + 1e-6
            && !g->arcus)
        {
            umbra = I + (s32)(_unitas(c, I, V) * 3.0);
            umbra = umbra > III ? III : umbra;
            umbra = h - p->humus < II ? ZEPHYRUM : umbra;
            redde (j * MURI_STATUA_GENERA + m->genera[c])
                * MURI_STATUA_UMBRAE + umbra;
        }
    }
    redde -I;
}

/* tabulae obscurae post strata picta, una per cursum et altitudinem */
interior vacuum
_tabulas_addere (
                     StatuaStructor* s,
        constans MuriStatuaMateriae* materiae,
                     constans Murus* m,
                    MuriStatuaSumma* summa)
{
    s32 linea = materiae->clausura.strata;
    s32 i;

    per (i = ZEPHYRUM; i < m->via->numerus; i++)
    {
        constans MuriSegmentum* g = &m->via->segmenta[i];
                           f64  a = g->s0;

        dum (a < g->s1 - 1e-6)
        {
                s32 k       = (s32)floor(a / m->passus + 1e-6);
                f64 gradus  = g->arcus ? 0.5 : 1.0;
                f64 b       = a;
                f64 imum    = 1e30;
                f64 summum;
                f64 x;
                f64 z;
                f64 n_x;
                f64 n_z;
            Punctum p;
            Punctum q;
            Punctum medium;

            k       = k >= m->loci ? m->loci - I : k;
            summum  = (f64)(m->basis + m->locus[ZEPHYRUM][k].summum)
                * m->ordo_altitudo;
            fac
            {
                f64 finis = (floor(b / m->passus / gradus + 1e-6) + 1.0)
                    * m->passus * gradus;
                f64 y = (f64)(m->basis + m->locus[ZEPHYRUM][k].humus
                    - I) * m->ordo_altitudo;

                finis = finis > g->s1 ? g->s1 : finis;
                si (m->humi)
                {
                    y = muri_humus_infima(m, linea - I, b, finis)
                        - m->ordo_altitudo;
                }
                imum  = y < imum ? y : imum;
                b     = finis;
                k     = (s32)floor(b / m->passus + 1e-6);
                k     = k >= m->loci ? m->loci - I : k;
            }
            dum (   !g->arcus && b < g->s1 - 1e-6
                 && m->locus[ZEPHYRUM][k].summum
                     == (s32)floor(summum / m->ordo_altitudo + 0.5)
                         - m->basis);
            p = _in_muro(m, g, a - g->s0, linea, imum);
            q = _in_muro(m, g, b - g->s0, linea, imum);
            muri_in_via(g, (a + b) * 0.5 - g->s0, &x, &z, &n_x, &n_z);
            medium    = _punctum((p.x + q.x) * 0.5 + n_x,
                (imum + summum) * 0.5, (p.z + q.z) * 0.5 + n_z);
            _quadratum(s, materiae->clausura.tabula, q, p,
                _punctum(p.x, summum, p.z), _punctum(q.x, summum, q.z),
                medium, NIHIL);
            summa->tabulae++;
            a = b;
        }
    }
}


/* ==================================================
 * Lapides secti et cunei (muri_arcus.h)
 * ================================================== */

/* s et y in coordinatas texturae */
nomen structura {
    f64 u;
    f64 u_s;
    f64 v;
    f64 v_y;
} Tegula;

/* lapis qui trans latus i partis iacet in strato d: stat ille et
 * latus totum tegit? */
interior b32
_latus_tectum (
       constans Murus* m,
    constans MuriPars* p,
                  s32  i,
                  s32  d,
                  b32  murus_integer)
{
    s32 j    = (i + I) % p->vertices;
    f64 d_s  = p->s[j] - p->s[i];
    f64 d_y  = p->y[j] - p->y[i];
    f64 l    = sqrt(d_s * d_s + d_y * d_y);
    s32 c;
    s32 locus;

    si (   p->latera[i] == MURI_LATUS_INTERNUM
        || p->latera[i] == MURI_LATUS_HUMI || l < 1e-6)
    {
        redde VERUM;
    }
    si (p->latera[i] == MURI_LATUS_APERTURAE)
    {
        redde FALSUM;
    }
    /* contra horologium: foras est (d_y, -d_s) */
    c = muri_dominus(m, (p->s[i] + p->s[j]) * 0.5 + d_y / l * 0.01,
        (p->y[i] + p->y[j]) * 0.5 - d_s / l * 0.01, d);
    si (   c < ZEPHYRUM || (m->status[c] != MURI_STANS
            && m->status[c] != MURI_SEPULTA))
    {
        redde FALSUM;
    }
    locus = c / MURI_STRATA;
    si (   locus >= m->ordines * m->loci
        || (murus_integer && m->sectiones[locus].mutata))
    {
        /* cuneus; aut lapis sectus, cuius summum planum manet */
        redde VERUM;
    }
    redde !_demissa(m, locus / m->loci, locus % m->loci, d);
}

/* polygonum partis in facie strati, 'intro' unitates a facie */
interior vacuum
_faciem_partis (
            StatuaStructor* s,
                       s32  materia,
            constans Murus* m,
    constans MuriSegmentum* g,
         constans MuriPars* p,
           constans Tegula* tegula,
                       s32  linea,
                       f64  intro,
                   Punctum  medium)
{
    Punctum puncta[MURI_PARS_VERTICES];
        f32 tabula[VI];
        s32 i;
        s32 j;

    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        puncta[i]    = _in_muro(m, g, p->s[i] - g->s0, linea, p->y[i]);
        puncta[i].x  -= g->d_z * intro;
        puncta[i].z  += g->d_x * intro;
    }
    per (i = I; i + I < p->vertices; i++)
    {
        si (tegula)
        {
            per (j = ZEPHYRUM; j < III; j++)
            {
                s32 q = j == ZEPHYRUM ? ZEPHYRUM : i + j - I;

                tabula[j * II]      = (f32)(tegula->u
                    + tegula->u_s * p->s[q]);
                tabula[j * II + I]  = (f32)(tegula->v
                    + tegula->v_y * p->y[q]);
            }
        }
        statua_structor_triangulum(s, materia,
            _vector(puncta[ZEPHYRUM]), _vector(puncta[i]),
            _vector(puncta[i + I]), _vector(medium),
            tegula ? tabula : NIHIL);
    }
}

/* summum lapidis sub apertura (limen inferius) politum est; murus
 * fractus aut summus caementa nuclei ostendit */
interior b32
_limen_imum (
    constans Murus* m,
               f64  s,
               f64  y,
               s32  d)
{
    s32 k = (s32)(s / m->passus);
    s32 c = muri_dominus(m, s, y + 0.01, d);

    k = k >= m->loci ? m->loci - I : k;
    redde c < ZEPHYRUM && y < (f64)(m->basis
        + m->locus[ZEPHYRUM][k].summum) * m->ordo_altitudo - 0.01;
}

/* iacetne y in summo muri ipso? */
interior b32
_summum_muri (
    constans Murus* m,
               f64  s,
               f64  y)
{
    s32 k = (s32)(s / m->passus);

    k = k >= m->loci ? m->loci - I : k;
    redde y > (f64)(m->basis + m->locus[ZEPHYRUM][k].summum)
        * m->ordo_altitudo - 1e-6;
}

/* iacetne y infra ordinem primum supra humum? */
interior b32
_sub_humo (
    constans Murus* m,
               f64  s,
               f64  y)
{
    s32 k = (s32)(s / m->passus);

    k = k >= m->loci ? m->loci - I : k;
    redde y < (f64)(m->basis + m->locus[ZEPHYRUM][k].humus)
        * m->ordo_altitudo - 1e-6;
}

/* pars una: frons, tergum, latera quae patent */
interior vacuum
_partem_addere (
                     StatuaStructor* s,
        constans MuriStatuaMateriae* materiae,
                     constans Murus* m,
                  constans MuriPars* p,
                                s32  d,
                                b32  ante,
                                b32  post,
                                s32  materia,
                                s32  rudis,
                    constans Tegula* tegula,
                                b32  cuneus,
                    MuriStatuaSumma* summa)
{
    constans MuriSegmentum* g   = &m->via->segmenta[m->via->numerus
        - I];
                  MuriPars minor;
                    Tegula altera;
                   Punctum medium;
                       f64 s_medium  = 0.0;
                       f64 y_medium  = 0.0;
                       f64 margo     = materiae->iunctura * 0.5;
                       s32 i;
                       s32 facies;

    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        s_medium += p->s[i] / (f64)p->vertices;
        y_medium += p->y[i] / (f64)p->vertices;
    }
    per (i = ZEPHYRUM; i < m->via->numerus; i++)
    {
        si (s_medium < m->via->segmenta[i].s1)
        {
            g = &m->via->segmenta[i];
            frange;
        }
    }
    medium = _in_muro(m, g, s_medium - g->s0, d, y_medium);
    {
        f64 intro = (_altum(g, d + I) - _altum(g, d)) * 0.5;

        medium.x -= g->d_z * intro;
        medium.z += g->d_x * intro;
    }
    altera.u    = 0.0;
    altera.u_s  = 1.0 / MURI_MATERIA_TEGULA;
    altera.v    = 0.0;
    altera.v_y  = 1.0 / MURI_MATERIA_TEGULA;
    si (!materiae->texturae)
    {
        tegula = NIHIL;
    }
    per (facies = ZEPHYRUM; facies < II; facies++)
    {
        s32 linea   = d + facies;
        b32 extima  = facies ? d == II : d == ZEPHYRUM;
        f64 intro   = facies ? -margo : margo;

        si (facies ? !post : !ante)
        {
            perge;
        }
        si (   cuneus && extima && margo > 0.0
            && muri_partem_contrahere(p, margo, &minor))
        {
            /* margo declivis calcem ostendit */
            _faciem_partis(s, materia, m, g, &minor, tegula, linea, 0.0,
                medium);
            per (i = ZEPHYRUM; i < p->vertices; i++)
            {
                      s32 j = (i + I) % p->vertices;
                  Punctum a = _in_muro(m, g, p->s[i] - g->s0, linea,
                      p->y[i]);
                  Punctum b = _in_muro(m, g, p->s[j] - g->s0, linea,
                      p->y[j]);

                a.x -= g->d_z * intro;
                a.z += g->d_x * intro;
                b.x -= g->d_z * intro;
                b.z += g->d_x * intro;
                _quadratum(s, materiae->iuncturae, a, b,
                    _in_muro(m, g, minor.s[j] - g->s0, linea,
                        minor.y[j]),
                    _in_muro(m, g, minor.s[i] - g->s0, linea,
                        minor.y[i]), medium, NIHIL);
                summa->facies++;
            }
        }
        alioquin
        {
            _faciem_partis(s, extima ? materia : rudis, m, g, p,
                extima || !tegula ? tegula : &altera, linea, 0.0,
                medium);
        }
        summa->facies++;
    }
    per (i = ZEPHYRUM; i < p->vertices; i++)
    {
        s32 j = (i + I) % p->vertices;
        f32 tabula[VIII];
        b32 minuta;
        f64 longe;
        f64 e0 = _altum(g, d) / MURI_MATERIA_TEGULA;
        f64 e1 = _altum(g, d + I) / MURI_MATERIA_TEGULA;

        si (_latus_tectum(m, p, i, d,
            materiae->clausura.strata > ZEPHYRUM))
        {
            perge;
        }
        si (   materiae->clausura.strata && materiae->clausura.tecta
            && p->latera[i] == MURI_LATUS_SUMMUM
            && _summum_muri(m, s_medium, p->y[i]))
        {
            perge;
        }
        si (   materiae->clausura.strata
            && p->latera[i] == MURI_LATUS_IMUM
            && _sub_humo(m, s_medium, p->y[i]))
        {
            perge;
        }
        longe = sqrt((p->s[j] - p->s[i]) * (p->s[j] - p->s[i])
            + (p->y[j] - p->y[i]) * (p->y[j] - p->y[i]))
            / MURI_MATERIA_TEGULA;
        minuta = materiae->lapides && !materiae->gressus && !cuneus
            && !(d == I && p->latera[i] == MURI_LATUS_SUMMUM
                && !_limen_imum(m, s_medium, p->y[i], d));
        si (minuta)
        {
            /* latus aperturae: lapis caesus, non caementa */
            f64 u = 0.4 / (f64)materiae->lapides;
            f64 v = 0.4 / (f64)MURI_MATERIA_ORDINES;

            _coordinatae(tabula, u, v, u + longe * 0.1, v,
                u + longe * 0.1, v + (e1 - e0) * 0.1, u,
                v + (e1 - e0) * 0.1);
        }
        alioquin
        {
            _coordinatae(tabula, 0.0, e0, longe, e0, longe, e1, 0.0,
                e1);
        }
        _quadratum(s, cuneus || minuta ? materia : rudis,
            _in_muro(m, g, p->s[i] - g->s0, d, p->y[i]),
            _in_muro(m, g, p->s[j] - g->s0, d, p->y[j]),
            _in_muro(m, g, p->s[j] - g->s0, d + I, p->y[j]),
            _in_muro(m, g, p->s[i] - g->s0, d + I, p->y[i]), medium,
            materiae->texturae ? tabula : NIHIL);
        summa->facies++;
    }
}

/* lapis longior aut brevior loco suo: iuncturae latitudinem veram
 * servant, medium solum tenditur.  rectangulum (ordo verticum
 * _rectanguli); : u per unitatem ubi lapis cellula est.
 * Redde: quot partes */
#define MARGO_IUNCTURAE  0.1

interior s32
_margines_dividere (
         constans Murus* m,
    constans MuriSectio* q,
      constans MuriPars* p,
        constans Tegula* tegula,
                    f64  proprius,
               MuriPars* tres,
                 Tegula* tegulae)
{
    f64 a        = p->s[ZEPHYRUM];
    f64 b        = p->s[I];
    f64 gyrus    = a < q->s0 - 1e-6 ? m->via->summa : 0.0;
    b32 ante     = p->latera[III] != MURI_LATUS_INTERNUM;
    b32 post     = p->latera[I] != MURI_LATUS_INTERNUM;
    f64 margo    = m->passus * MARGO_IUNCTURAE;
    f64 u0       = tegula->u + tegula->u_s * q->s0;
    f64 u1       = tegula->u + tegula->u_s * q->s1;
    f64 m0       = q->s0 + margo;
    f64 m1       = q->s1 - margo;
    f64 tensio   = (u1 - u0 - II * margo * proprius) / (m1 - m0);
    s32 numerus  = ZEPHYRUM;
    s32 i;

    si (b - a < margo * 2.5)
    {
        tres[ZEPHYRUM]     = *p;
        tegulae[ZEPHYRUM]  = *tegula;
        redde I;
    }
    per (i = ZEPHYRUM; i < III; i++)
    {
        MuriPars* t = &tres[numerus];

        si ((i == ZEPHYRUM && !ante) || (i == II && !post))
        {
            perge;
        }
        *t                = *p;
        tegulae[numerus]  = *tegula;
        si (i == ZEPHYRUM)
        {
            t->s[I]               = t->s[II] = a + margo;
            tegulae[numerus].u_s  = proprius;
            tegulae[numerus].u    = u0 - proprius * a;
        }
        alioquin si (i == II)
        {
            t->s[ZEPHYRUM]        = t->s[III] = b - margo;
            tegulae[numerus].u_s  = proprius;
            tegulae[numerus].u    = u1 - proprius * b;
        }
        alioquin
        {
            t->s[ZEPHYRUM]        = t->s[III] = ante ? a + margo : a;
            t->s[I]               = t->s[II] = post ? b - margo : b;
            tegulae[numerus].u_s  = tensio;
            tegulae[numerus].u    = u0 + margo * proprius
                - tensio * (m0 - gyrus);
        }
        si (i != ZEPHYRUM && ante)
        {
            t->latera[III] = MURI_LATUS_INTERNUM;
        }
        si (i != II && post)
        {
            t->latera[I] = MURI_LATUS_INTERNUM;
        }
        numerus++;
    }
    redde numerus;
}

/* cellula ordinis ad arcum aut ad finem rectum secta: summum eius
 * planum manet etiam ubi fractum est */
interior vacuum
_sectum_addere (
                     StatuaStructor* s,
        constans MuriStatuaMateriae* materiae,
                     constans Murus* m,
                                s32  h,
                                s32  k,
                                s32  d,
                    MuriStatuaSumma* summa)
{
      constans MuriSectio* q     = &m->sectiones[h * m->loci + k];
                 MuriPars  partes[MURI_PARTES_MAXIMAE];
                   Tegula  tegula;
                      s32  c      = muri_cellula(m, h, k, d);
                      s32  genus  = m->genera[c];
                      f64  y0     = (f64)(m->basis + h)
                          * m->ordo_altitudo;
                      f64 latus  = MURI_MATERIA_TEGULA
                          * m->ordo_altitudo;
                      s32 umbra  = I
                          + (s32)(_unitas(c, I, V) * 3.0);
                      s32 n;
                      s32 i;

    n = muri_lapidis_partes(m, c, partes, MURI_PARTES_MAXIMAE);
    si (materiae->gressus)
    {
        /* tabula gressus: summa sola quae patent */
        si (_humus_patet(m, k))
        {
            redde;
        }
        per (i = ZEPHYRUM; i < n; i++)
        {
            s32 j;

            per (j = ZEPHYRUM; j < partes[i].vertices; j++)
            {
                partes[i].latera[j] = (i8)(
                    partes[i].latera[j] == MURI_LATUS_SUMMUM
                    ? MURI_LATUS_SUMMUM : MURI_LATUS_INTERNUM);
            }
            _partem_addere(s, materiae, m, &partes[i], d, FALSUM,
                FALSUM, materiae->rudera[ZEPHYRUM],
                materiae->rudera[ZEPHYRUM], NIHIL, FALSUM, summa);
        }
        redde;
    }
    umbra = umbra > III ? III : umbra;
    si (h - m->locus[h & I][k].humus < II)
    {
        umbra = ZEPHYRUM;
    }
    si (materiae->lapides)
    {
        /* lapis sectus lapis totus tegulae est: margines eius
         * iuncturas habent */
        tegula.u_s  = 1.0 / (q->s1 - q->s0) / (f64)materiae->lapides;
        tegula.u    = ((f64)k + ((h & I) ? 0.5 : 0.0))
            / (f64)materiae->lapides - tegula.u_s * q->s0;
        tegula.v_y  = 1.0 / latus;
        tegula.v    = (f64)h / (f64)MURI_MATERIA_ORDINES - y0 / latus;
    }
    alioquin
    {
        tegula.u    = tegula.v = 0.0;
        tegula.u_s  = tegula.v_y = 1.0 / latus;
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        MuriPars tres[III];
          Tegula tegulae[III];
             s32 quot = I;
             s32 j;

        tres[ZEPHYRUM]     = partes[i];
        tegulae[ZEPHYRUM]  = tegula;
        si (   materiae->clausura.iuncta
            && partes[i].s[ZEPHYRUM] < q->s0 - m->passus * II)
        {
            /* lapis qui initium viae transit */
            tegulae[ZEPHYRUM].u += tegula.u_s * m->via->summa;
        }
        si (   materiae->lapides && partes[i].vertices == IV
            && fabs(partes[i].y[ZEPHYRUM] - partes[i].y[I]) < 1e-6
            && fabs(partes[i].s[ZEPHYRUM] - partes[i].s[III]) < 1e-6
            && q->arcus < ZEPHYRUM && !materiae->clausura.iuncta
            && fabs(q->s1 - q->s0 - m->passus) > m->passus * 0.15)
        {
            quot = _margines_dividere(m, q, &partes[i], &tegula,
                1.0 / (m->passus * (f64)materiae->lapides), tres,
                tegulae);
        }
        per (j = ZEPHYRUM; j < quot; j++)
        {
            _partem_addere(s, materiae, m, &tres[j], d,
                d == ZEPHYRUM || !_solida(m, h, k, d - I),
                d + I != materiae->clausura.strata
                    && (d == II || !_solida(m, h, k, d + I)),
                materiae->genera[genus][umbra],
                materiae->rudia[genus][umbra], &tegulae[j], FALSUM,
                summa);
        }
    }
    summa->cellulae++;
}

interior vacuum
_cuneum_addere (
                     StatuaStructor* s,
        constans MuriStatuaMateriae* materiae,
                     constans Murus* m,
                                s32  cuneus,
                                s32  d,
                    MuriStatuaSumma* summa)
{
    MuriPars partes[MURI_PARTES_MAXIMAE];
      Tegula tegula;
      Tegula minuta;
         s32 frons  = materiae->genera[MURI_FACIES][II];
         s32 c      = muri_cuneus(m, cuneus, d);
         s32 tonus  = (s32)(_unitas(cuneus, XIII, V) * 3.0);
         s32 lapis;
         s32 rudis  = materiae->rudia[MURI_FACIES][II];
         s32 n;
         s32 i;

    tonus = tonus > II ? II : tonus;
    lapis = materiae->cunei_parati ? materiae->cunei[tonus]
        : materiae->rudia[MURI_ANGULUS][I + tonus];
    tegula.u = tegula.v = 0.0;
    tegula.u_s = tegula.v_y = 1.0 / MURI_MATERIA_TEGULA;
    n = muri_lapidis_partes(m, c, partes, MURI_PARTES_MAXIMAE);
    per (i = ZEPHYRUM; i < n; i++)
    {
        b32 ante = d == ZEPHYRUM
            || m->status[c - I] != MURI_STANS;
        b32 post       = d + I != materiae->clausura.strata
            && (d == II || m->status[c + I] != MURI_STANS);
        b32 caementum  = partes[i].residuum;

        si (caementum && materiae->lapides)
        {
            /* e_x medio lapidis, sine iuncturis */
            minuta.u_s  = minuta.v_y = 0.1 / MURI_MATERIA_TEGULA;
            minuta.u    = 0.4 / (f64)materiae->lapides
                - minuta.u_s * partes[i].s[ZEPHYRUM];
            minuta.v    = 0.4 / (f64)MURI_MATERIA_ORDINES
                - minuta.v_y * partes[i].y[ZEPHYRUM];
        }
        _partem_addere(s, materiae, m, &partes[i], d, ante, post,
            caementum ? frons : lapis, caementum ? rudis : lapis,
            caementum && materiae->lapides ? &minuta : &tegula,
            !caementum, summa);
    }
    summa->cunei++;
}

interior vacuum
_cellulam_addere (
                     StatuaStructor* s,
        constans MuriStatuaMateriae* materiae,
                     constans Murus* m,
                                s32  h,
                                s32  k,
                                s32  d,
                    MuriStatuaSumma* summa)
{
          constans MuriVia* via  = m->via;
        constans MuriLocus* p    = &m->locus[h & I][k];
                       s32  par  = h & I;
                       s32  c    = muri_cellula(m, h, k, d);
                       f64  s0   = ((f64)k + (par ? 0.5 : 0.0))
                           * m->passus;
                       f64 s1    = s0 + m->passus;
                       f64 unus  = m->ordo_altitudo;
                       f64 y0    = (f64)(m->basis + h) * unus;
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
                       b32 tenet[II];
                       s32 materia;
                       s32 rudis;
                       s32 subtus;
                       s32 cacumen;
                       s32 umbra;
                       b32 pictae = materiae->texturae;
                       f64 mensura;
                       s32 q;
                       f64 a;
                       i32 ante_facies  = summa->facies;
                       b32 gressus      = materiae->gressus;
                       s32 iuncta       = -I;

    si (m->sectiones && m->sectiones[h * m->loci + k].mutata)
    {
        _sectum_addere(s, materiae, m, h, k, d, summa);
        redde;
    }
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
    si (!gressus)
    {
        /* vicina stat sed summum eius (aut huius) demissum est:
         * latus commune pingitur, aliter per rimam caelum videtur */
        b32 haec = _demissa(m, h, k, d);

        si (   sinister >= ZEPHYRUM
            && (haec || _demissa(m, h, sinister, d)))
        {
            apertum_sinistrum = VERUM;
        }
        si (dexter >= ZEPHYRUM && (haec || _demissa(m, h, dexter, d)))
        {
            apertum_dextrum = VERUM;
        }
        si (d > ZEPHYRUM && (haec || _demissa(m, h, k, d - I)))
        {
            ante = VERUM;
        }
        si (d < II && (haec || _demissa(m, h, k, d + I)))
        {
            post = VERUM;
        }
    }
    si (materiae->clausura.strata)
    {
        post = post && d + I != materiae->clausura.strata;
        summum_apertum = summum_apertum
            && !(materiae->clausura.tecta && h == p->summum - I);
        si (ante && d == ZEPHYRUM && materiae->clausura.iuncta)
        {
            iuncta = _frons_iungenda(m, h, k);
            si (   iuncta >= ZEPHYRUM && k > ZEPHYRUM
                && _frons_iungenda(m, h, k - I) == iuncta)
            {
                /* iam a vicina sinistra picta */
                ante = FALSUM;
            }
        }
    }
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

        tenet[q & I]  = tenetur;
        summa_y[q]    = (fracta && !tenetur)
            ? y0 + unus - 0.5 * unus * _unitas(c, X + q, V)
            : y0 + unus;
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
    rudis    = materiae->rudia[m->genera[c]][umbra];
    subtus   = materiae->rudia[m->genera[c]][ZEPHYRUM];
    cacumen  = rudis;
    /* MUSCUS et LICHEN (officina view.js): muscus ad pedem et in
     * faciebus a sole aversis (septentrio -z; n intus spectat), cum
     * aetate; lichen pallidus ubi siccum. Cellula tota tingitur:
     * frons aut tergum eius. Summa fracta ab aetate IV muscosa. */
    si (!gressus && m->aetas > I)
    {
        f64 vetustas  = (f64)(m->aetas - I) / 15.0;
        f64 umor      = 0.5 + 0.5 * p->n_z;
        f64 pes       = 1.0 - (f64)(h - p->humus) / 6.0;
        f64 muscus;

        si (d == II)
        {
            umor = 1.0 - umor;
        }
        si (pes < 0.0)
        {
            pes = 0.0;
        }
        muscus = vetustas * (umor * 0.5 + pes * 0.7)
            * (_unitas(c, VIII, V) + 0.2);
        si (muscus >= 0.16)
        {
            materia = materiae->muscus[m->genera[c]]
                [muscus >= 0.36 ? I : ZEPHYRUM];
            summa->muscosae++;
        }
        alioquin si (_unitas(c, IX, V)
                     < 0.3 * vetustas * (1.2 - umor))
        {
            materia = materiae->lichen[m->genera[c]];
            summa->lichenosae++;
        }
        si (   fracta && m->aetas > III && _unitas(c, VII, V) > 0.25
            && (f64)(m->aetas - III) / 9.0 > 0.4)
        {
            cacumen = materiae->cacumen;
            summa->cacumina++;
        }
    }
    /* fasciae latericiae tegulam minore mensura ferunt */
    mensura = (m->genera[c] == MURI_FASCIA && materiae->lateres)
        ? 2.5 : 1.0;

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
        f32 tabula[VIII];
        f64 u0;
        f64 u1;
        f64 v0;
        f64 v1;
        f64 e0;
        f64 e1;
        f64 f0;
        f64 f1;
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
        si (g->arcus || (fracta && tenet[ZEPHYRUM] != tenet[I]))
        {
            /* eaedem facies in omni ordine; et summum cuius
             * dimidium unum tenetur in medio flectitur */
            f64 finis = (floor(a / m->passus * 2.0 + 1e-6) + 1.0)
                * m->passus / 2.0;

            si (finis < b)
            {
                b = finis;
            }
        }
        t0 = w - g->s0;
        t1 = t0 + b - a;
        o0 = _in_muro(m, g, t0, d, y0);
        o1 = _in_muro(m, g, t1, d, y0);
        i0 = _in_muro(m, g, t0, d + I, y0);
        i1 = _in_muro(m, g, t1, d + I, y0);
        /* summum per cellulam TOTAM inter angulos eius ducitur: pars
         * cellulae sectae (in arcu, in angulo viae) altitudinem loci
         * sui sumit, ne inter partes gradus sine facie pateat
         * (officina angulos cellulae cuique parti dat: rimae) */
        f0 = (a - s0) / (s1 - s0);
        f1 = (b - s0) / (s1 - s0);
        summum_o0  = _in_muro(m, g, t0, d, _summum_ad(summa_y[ZEPHYRUM],
            summa_y[I], y0 + unus, tenet[ZEPHYRUM], tenet[I], f0));
        summum_o1  = _in_muro(m, g, t1, d, _summum_ad(summa_y[ZEPHYRUM],
            summa_y[I], y0 + unus, tenet[ZEPHYRUM], tenet[I], f1));
        summum_i0  = _in_muro(m, g, t0, d + I, _summum_ad(summa_y[II],
            summa_y[III], y0 + unus, tenet[ZEPHYRUM], tenet[I], f0));
        summum_i1  = _in_muro(m, g, t1, d + I, _summum_ad(summa_y[II],
            summa_y[III], y0 + unus, tenet[ZEPHYRUM], tenet[I], f1));
        medium = _punctum((o0.x + o1.x + i0.x + i1.x) / 4.0, y0
            + 0.4 * unus,
            (o0.z + o1.z + i0.z + i1.z) / 4.0);
        /* coordinatae texturae: u secundum viam, v altitudo, e
         * crassitudo; tegula MURI_MATERIA_TEGULA unitatum */
        si (materiae->lapides)
        {
            u0 = w / m->passus / (f64)materiae->lapides;
            u1 = (w + b - a) / m->passus / (f64)materiae->lapides;
            v0 = (f64)h / (f64)MURI_MATERIA_ORDINES;
            v1 = (f64)(h + I) / (f64)MURI_MATERIA_ORDINES;
        }
        alioquin
        {
            /* ordo tegulae ordo muri est */
            f64 latus = MURI_MATERIA_TEGULA * unus;

            u0 = w / latus * mensura;
            u1 = (w + b - a) / latus * mensura;
            v0 = y0 / latus * mensura;
            v1 = (y0 + unus) / latus * mensura;
        }
        e0 = _altum(g, d) / MURI_MATERIA_TEGULA;
        e1 = _altum(g, d + I) / MURI_MATERIA_TEGULA;
        si (ante)
        {
            si (iuncta >= ZEPHYRUM)
            {
                s32 ultima = k;

                dum (   ultima + I < m->loci
                     && _frons_iungenda(m, h, ultima + I) == iuncta)
                {
                    ultima++;
                }
                f0         = (f64)(ultima - k) * m->passus;
                o1         = _in_muro(m, g, t1 + f0, d, y0);
                summum_o1  = _in_muro(m, g, t1 + f0, d, y0 + unus);
                u1         += (u1 - u0) * (f64)(ultima - k);
            }
            _coordinatae(tabula, u1, v0, u0, v0, u0, v1, u1, v1);
            _quadratum(s, d == ZEPHYRUM ? materia : rudis, o1, o0,
                summum_o0, summum_o1, medium, pictae ? tabula : NIHIL);
            summa->facies++;
        }
        si (post)
        {
            _coordinatae(tabula, u0, v0, u1, v0, u1, v1, u0, v1);
            _quadratum(s, d == II ? materia : rudis, i0, i1,
                summum_i1, summum_i0, medium, pictae ? tabula : NIHIL);
            summa->facies++;
        }
        si (summum_apertum)
        {
            _coordinatae(tabula, u0, e0, u0, e1, u1, e1, u1, e0);
            _quadratum(s, cacumen, summum_o0, summum_i0, summum_i1,
                summum_o1, medium, pictae ? tabula : NIHIL);
            summa->facies++;
        }
        si (imum_apertum)
        {
            _coordinatae(tabula, u0, e0, u1, e0, u1, e1, u0, e1);
            _quadratum(s, subtus, o0, o1, i1, i0, medium,
                pictae ? tabula : NIHIL);
            summa->facies++;
        }
        /* finis segmenti recti (angulus viae) utrimque clauditur:
         * hic initium, infra finis */
        si (   (apertum_sinistrum && a == s0)
            || (!gressus && t0 <= 1e-6 && !g->arcus
                && !(materiae->clausura.strata
                    && _angulus_iunctus(m, g, FALSUM))))
        {
            _coordinatae(tabula, e0, v0, e1, v0, e1, v1, e0, v1);
            _quadratum(s, rudis, o0, i0, summum_i0, summum_o0,
                medium, pictae ? tabula : NIHIL);
            summa->facies++;
        }
        si (   (apertum_dextrum && b == s1)
            || (!gressus && g->s1 - w <= b - a + 1e-6 && !g->arcus
                && !(materiae->clausura.strata
                    && _angulus_iunctus(m, g, VERUM))))
        {
            _coordinatae(tabula, e1, v0, e0, v0, e0, v1, e1, v1);
            _quadratum(s, rudis, i1, o1, summum_o1, summum_i1,
                medium, pictae ? tabula : NIHIL);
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

#define ACERVI_PUNCTA MURI_STATUA_ACERVI_PUNCTA
/* latus tegulae rudis in acervis: caementa minora quam in nucleo */
#define ACERVI_TEGULA 3.2

nomen structura {
    Punctum puncta[ACERVI_PUNCTA];
        f64 trans[ACERVI_PUNCTA];   /* distantia trans murum */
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
            anguli[FACIES[i][III]], locus, NIHIL);
    }
}

interior vacuum
_rudera_addere (
                     StatuaStructor* s,
        constans MuriStatuaMateriae* materiae,
                     constans Murus* m,
                                s32  copia,
                                f64  turris,
                       MuriAltitudo  altitudo,
                             vacuum* datum,
                       constans f64* foris,
                       constans f64* intus,
                               Ordo* ordines,
                    MuriStatuaSumma* summa)
{
    s32 n = m->loci;
    s32 k;
    s32 j;
    s32 i;
    /* saxa soluta lapidibus muri paria */
    f64 minuti = m->ordo_altitudo < 1.0 ? m->ordo_altitudo * 1.2 : 1.0;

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

            ordines[k].trans[j]  = quam[j];
            ordines[k].puncta[j] = _punctum(x,
                (j == ZEPHYRUM || j == VI) ? y - 0.35 : y + alta[j], z);
        }
        ordines[k].adest = extra + intra > 0.35;

        /* saxa soluta in acervis (in tabula gressus nulla); sine
         * structore ordines soli computantur */
        si (!s || copia <= IV || materiae->gressus)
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
                (0.7 + 0.5 * _unitas(k, i, XLIV)) * minuti, r);
            summa->saxa++;
        }
    }
    si (!s)
    {
        redde;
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
                f32 tabula[VIII];
            Punctum sub = _punctum(
                (a->puncta[j].x + b->puncta[j + I].x) / 2.0,
                (a->puncta[j].y + b->puncta[j + I].y) / 2.0 - 5.0,
                (a->puncta[j].z + b->puncta[j + I].z) / 2.0);

            /* mensura vera: tegula ACERVI_TEGULA unitatum
             * secundum murum et trans eum (officina tegulam per
             * quattuor locos tendit: caementa nimis magna) */
            f64 u0 = (f64)k * m->passus / ACERVI_TEGULA;
            f64 u1 = (f64)(k + I) * m->passus / ACERVI_TEGULA;

            _coordinatae(tabula,
                u0, a->trans[j] / ACERVI_TEGULA, u0,
                a->trans[j + I] / ACERVI_TEGULA, u1,
                b->trans[j + I] / ACERVI_TEGULA, u1,
                b->trans[j] / ACERVI_TEGULA);
            _quadratum(s, materiae->rudera[gradus >= 3.0 ? II
                : (s32)gradus], a->puncta[j], a->puncta[j + I],
                b->puncta[j + I], b->puncta[j], sub,
                materiae->texturae ? tabula : NIHIL);
            summa->acervi++;
        }
    }
}

MuriStatuaAcervus*
muri_statua_acervi (
           Piscina* piscina,
    constans Murus* murus,
               s32  rudera,
               f64  turris,
      MuriAltitudo  altitudo,
            vacuum* datum)
{
           memoriae_index  n;
                      f64* foris;
                      f64* intus;
                     Ordo* ordines;
        MuriStatuaAcervus* acervi;
                      s32  k;
                      s32  j;

    si (   !piscina || !murus || !murus->via || !altitudo
        || rudera <= ZEPHYRUM)
    {
        redde NIHIL;
    }
    n      = (memoriae_index)murus->loci;
    foris  = (f64*)piscina_conari_allocare(piscina,
        n * magnitudo(f64));
    intus  = (f64*)piscina_conari_allocare(piscina,
        n * magnitudo(f64));
    ordines  = (Ordo*)piscina_conari_allocare(piscina,
        n * magnitudo(Ordo));
    acervi   = (MuriStatuaAcervus*)piscina_conari_allocare(piscina,
        n * magnitudo(MuriStatuaAcervus));
    si (   !foris || !intus || !ordines || !acervi
        || !muri_rudera(murus, rudera, foris, intus))
    {
        redde NIHIL;
    }
    _rudera_addere(NIHIL, NIHIL, murus, rudera, turris, altitudo, datum,
        foris, intus, ordines, NIHIL);
    per (k = ZEPHYRUM; k < murus->loci; k++)
    {
        per (j = ZEPHYRUM; j < ACERVI_PUNCTA; j++)
        {
            acervi[k].x[j] = ordines[k].puncta[j].x;
            acervi[k].y[j] = ordines[k].puncta[j].y;
            acervi[k].z[j] = ordines[k].puncta[j].z;
        }
        acervi[k].adest = ordines[k].adest;
    }
    redde acervi;
}

b32
muri_statua_murum_addere (
                            Piscina* piscina,
                     StatuaStructor* structor,
        constans MuriStatuaMateriae* materiae,
                     constans Murus* murus,
                                s32  rudera,
                                f64  turris,
                       MuriAltitudo  altitudo,
                             vacuum* datum,
                    MuriStatuaSumma* summa)
{
        MuriStatuaSumma numeri;
     MuriStatuaMateriae propriae;
                    s32 strata = MURI_STRATA;
                    s32 h;
                    s32 k;
                    s32 d;

    si (   !piscina || !structor || !materiae || !murus || !murus->via
        || !altitudo)
    {
        redde FALSUM;
    }
    si (   materiae->clausura.strata < ZEPHYRUM
        || materiae->clausura.strata > MURI_STRATA)
    {
        redde FALSUM;
    }
    memset(&numeri, ZEPHYRUM, magnitudo(numeri));
    propriae = *materiae;
    si (_clausura_valet(materiae, murus))
    {
        strata = materiae->clausura.strata;
        _tabulas_addere(structor, materiae, murus, &numeri);
    }
    alioquin
    {
        memset(&propriae.clausura, ZEPHYRUM,
            magnitudo(propriae.clausura));
    }
    materiae = &propriae;
    per (h = ZEPHYRUM; h < murus->ordines; h++)
    {
        per (k = ZEPHYRUM; k < murus->loci; k++)
        {
            constans MuriLocus* p = &murus->locus[h & I][k];

            si (h >= p->summum || h < p->humus - II)
            {
                perge;
            }
            per (d = ZEPHYRUM; d < strata; d++)
            {
                si (_solida(murus, h, k, d))
                {
                    _cellulam_addere(structor, materiae, murus, h, k,
                        d, &numeri);
                }
            }
        }
    }
    per (k = ZEPHYRUM; !materiae->gressus && k < murus->cunei_numerus;
         k++)
    {
        per (d = ZEPHYRUM; d < strata; d++)
        {
            si (murus->status[muri_cuneus(murus, k, d)] == MURI_STANS)
            {
                _cuneum_addere(structor, materiae, murus, k, d,
                    &numeri);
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
