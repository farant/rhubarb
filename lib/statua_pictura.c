/* statua_pictura.c - pictor statuae (vide statua_pictura.h)
 *
 * Per triangulum: vertices in spatium oculi -> facies (tergum?
 * claritas) -> sectio ad planum propinquum -> proiectio -> schirmus
 * in punctis fixis (XVI partes pixeli) -> functiones marginum
 * integrae cum regula summi-sinistri (margo communis duorum
 * triangulorum semel pingitur, numquam bis, numquam foramen) ->
 * profunditas -> textura perspectiva correcta.
 */

#include "statua_pictura.h"
#include <math.h>
#include <string.h>

#define PARTES_PIXELI   XVI          /* puncta fixa per pixelum */
#define SCHIRMI_LIMES   1000000.0f   /* coordinatae ultra coguntur */
#define AREA_MINIMA     0.000000000001f
/* profunditas initialis: ultra planum longinquum quoque pingitur
 * (pars in cyclo longe volans), ergo limes non II sed immanis */
#define PROFUNDITAS_VACUA 1.0e30f
/* sphaerae partium: tolerantia axium rectorum, cautio radii */
#define AXES_RECTI       0.001f
#define SPHAERAE_CAUTIO  1.001f
#define SPHAERAE_MARGO   0.0001f

/* directio AD lucem in spatio oculi: sinistra, supra, ante */
#define LUX_X   (-0.5f)
#define LUX_Y   0.7f
#define LUX_Z   0.5f

/* vertex in spatio oculi cum coordinatis texturae */
nomen structura {
    f32 x;
    f32 y;
    f32 z;
    f32 s;
    f32 t;
} VertexOculi;

/* vertex in schirmo: puncta fixa, profunditas, 1/w, s/w, t/w */
nomen structura {
    s32 x;
    s32 y;
    f32 z;
    f32 iw;
    f32 sw;
    f32 tw;
} VertexSchirmi;

nomen structura {
     i8* rgba;
     i8* tectum;
    f32* profunditas;
    i32  latitudo;
    i32  altitudo;
    f32  fx;            /* proiectio: x' = fx * x / -z */
    f32  fy;
    f32  za;            /* z' = (za * z + zb) / -z */
    f32  zb;
    f32  prope;
     i8  signum;        /* quod in tectum scribitur (I; scaena: index
                         * locatae + I) */
    /* scaena (visus parallelus) */
    b32 parallela;
    f64 pixela;        /* partes pixeli per unitatem mundi */
    f64 origo_x;       /* origo picturae in partibus pixeli */
    f64 origo_y;

    /* directio AD lucem in spatio oculi, normalizata */
    StereometriaVector lux;
} Tabula;

/* quod triangulum pingit: materia soluta */
nomen structura {
    constans Imago* textura;      /* NIHIL = alba */
               f32  color[IV];    /* factor * claritas; [III] alpha */
               f32  limen_alpha;  /* < 0 = opaca */
               b32  repetit_s;
               b32  repetit_t;
               b32  speculat_s;
               b32  speculat_t;
} Pigmentum;


/* ==================================================
 * Textura
 * ================================================== */

/* coordinata in [0, 1] secundum involutionem materiae */
interior f32
_involvere (
    f32 u,
    b32 repetit,
    b32 speculat)
{
    si (!repetit)
    {
        redde u < 0.0f ? 0.0f : (u > 1.0f ? 1.0f : u);
    }
    si (speculat)
    {
        u = u - 2.0f * (f32)floor((f64)(u * 0.5f));
        redde u > 1.0f ? 2.0f - u : u;
    }
    redde u - (f32)floor((f64)u);
}

/* pixelum texturae proximum; FALSUM si excisum */
interior b32
_colorem_sumere (
    constans Pigmentum* p,
                   f32  s,
                   f32  t,
                    i8* exitus)
{
    constans i8* pixelum;
            i32  x;
            i32  y;
            i32  k;
            f32  c[IV];
            f32  v;

    c[ZEPHYRUM]  = 255.0f;
    c[I]         = 255.0f;
    c[II]        = 255.0f;
    c[III]       = 255.0f;
    si (p->textura)
    {
        s = _involvere(s, p->repetit_s, p->speculat_s);
        t = _involvere(t, p->repetit_t, p->speculat_t);
        x = (i32)(s * (f32)p->textura->latitudo);
        y = (i32)(t * (f32)p->textura->altitudo);
        si (x >= p->textura->latitudo)
        {
            x = p->textura->latitudo - I;
        }
        si (y >= p->textura->altitudo)
        {
            y = p->textura->altitudo - I;
        }
        pixelum = p->textura->pixela
            + ((memoriae_index)y * p->textura->latitudo + x) * IV;
        per (k = ZEPHYRUM; k < IV; k++)
        {
            c[k] = (f32)pixelum[k];
        }
    }
    si (   p->limen_alpha >= 0.0f
        && c[III] * p->color[III] < p->limen_alpha * 255.0f)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        v          = c[k] * p->color[k] + 0.5f;
        exitus[k]  = (i8)(v > 255.0f ? 255.0f : (v < 0.0f ? 0.0f : v));
    }
    exitus[III] = 255;
    redde VERUM;
}


/* ==================================================
 * Triangulum in schirmo
 * ================================================== */

/* functio marginis a -> b ad punctum (px, py), puncta fixa */
interior s64
_margo (
    constans VertexSchirmi* a,
    constans VertexSchirmi* b,
                       s64  px,
                       s64  py)
{
    redde (s64)(b->x - a->x) * (py - (s64)a->y)
        - (s64)(b->y - a->y) * (px - (s64)a->x);
}

/* margo summus aut sinister (orientatio areae positivae): pixelum
 * exacte in eo sedens triangulo huic pertinet */
interior b32
_summus_sinister (
    constans VertexSchirmi* a,
    constans VertexSchirmi* b)
{
    redde (b->y == a->y && b->x > a->x) || b->y < a->y;
}

interior s32
_minimum_trium (
    s32 a,
    s32 b,
    s32 d)
{
    s32 m = a < b ? a : b;

    redde m < d ? m : d;
}

interior s32
_maximum_trium (
    s32 a,
    s32 b,
    s32 d)
{
    s32 m = a > b ? a : b;

    redde m > d ? m : d;
}

interior vacuum
_triangulum_schirmi (
                    Tabula* tab,
    constans VertexSchirmi* v0,
    constans VertexSchirmi* v1,
    constans VertexSchirmi* v2,
        constans Pigmentum* pigmentum)
{
    constans VertexSchirmi* permutatus;
                       s64  area;
                       s64  e0;
                       s64  e1;
                       s64  e2;
                       s64  r0;
                       s64  r1;
                       s64  r2;
                       s32  x_min;
                       s32  x_max;
                       s32  y_min;
                       s32  y_max;
                       s32  x;
                       s32  y;
                       b32  s0;
                       b32  s1;
                       b32  s2;
                       f32  inversa;
                       f32  b0;
                       f32  b1;
                       f32  b2;
                       f32  z;
                       f32  q;
                        i8  color[IV];
            memoriae_index  locus;

    area = _margo(v0, v1, (s64)v2->x, (s64)v2->y);
    si (area == ZEPHYRUM)
    {
        redde;
    }
    si (area < ZEPHYRUM)
    {
        permutatus  = v1;
        v1          = v2;
        v2          = permutatus;
        area        = -area;
    }
    x_min = _minimum_trium(v0->x, v1->x, v2->x) / PARTES_PIXELI - I;
    x_max = _maximum_trium(v0->x, v1->x, v2->x) / PARTES_PIXELI + I;
    y_min = _minimum_trium(v0->y, v1->y, v2->y) / PARTES_PIXELI - I;
    y_max = _maximum_trium(v0->y, v1->y, v2->y) / PARTES_PIXELI + I;
    si (x_min < ZEPHYRUM)
    {
        x_min = ZEPHYRUM;
    }
    si (y_min < ZEPHYRUM)
    {
        y_min = ZEPHYRUM;
    }
    si (x_max > (s32)tab->latitudo - I)
    {
        x_max = (s32)tab->latitudo - I;
    }
    si (y_max > (s32)tab->altitudo - I)
    {
        y_max = (s32)tab->altitudo - I;
    }
    si (x_min > x_max || y_min > y_max)
    {
        redde;
    }
    s0       = _summus_sinister(v1, v2);
    s1       = _summus_sinister(v2, v0);
    s2       = _summus_sinister(v0, v1);
    inversa  = 1.0f / (f32)area;
    /* functiones ad centrum pixeli primi; deinde gradibus */
    r0 = _margo(v1, v2, (s64)x_min * PARTES_PIXELI + VIII,
        (s64)y_min * PARTES_PIXELI + VIII);
    r1 = _margo(v2, v0, (s64)x_min * PARTES_PIXELI + VIII,
        (s64)y_min * PARTES_PIXELI + VIII);
    r2 = _margo(v0, v1, (s64)x_min * PARTES_PIXELI + VIII,
        (s64)y_min * PARTES_PIXELI + VIII);
    per (y = y_min; y <= y_max; y++)
    {
        e0 = r0;
        e1 = r1;
        e2 = r2;
        per (x = x_min; x <= x_max; x++)
        {
            si (   (e0 > ZEPHYRUM || (e0 == ZEPHYRUM && s0))
                && (e1 > ZEPHYRUM || (e1 == ZEPHYRUM && s1))
                && (e2 > ZEPHYRUM || (e2 == ZEPHYRUM && s2)))
            {
                b0  = (f32)e0 * inversa;
                b1  = (f32)e1 * inversa;
                b2  = (f32)e2 * inversa;
                z   = b0 * v0->z + b1 * v1->z + b2 * v2->z;
                locus  = (memoriae_index)y * tab->latitudo
                    + (memoriae_index)x;
                si (z < tab->profunditas[locus])
                {
                    q = b0 * v0->iw + b1 * v1->iw + b2 * v2->iw;
                    si (   q > 0.0f
                        && _colorem_sumere(pigmentum,
                               (b0 * v0->sw + b1 * v1->sw
                                   + b2 * v2->sw) / q,
                               (b0 * v0->tw + b1 * v1->tw
                                   + b2 * v2->tw) / q, color))
                    {
                        tab->profunditas[locus]  = z;
                        tab->tectum[locus]       = tab->signum;
                        memcpy(tab->rgba + locus * IV, color, IV);
                    }
                }
            }
            e0 -= (s64)(v2->y - v1->y) * PARTES_PIXELI;
            e1 -= (s64)(v0->y - v2->y) * PARTES_PIXELI;
            e2 -= (s64)(v1->y - v0->y) * PARTES_PIXELI;
        }
        r0 += (s64)(v2->x - v1->x) * PARTES_PIXELI;
        r1 += (s64)(v0->x - v2->x) * PARTES_PIXELI;
        r2 += (s64)(v1->x - v0->x) * PARTES_PIXELI;
    }
}

/* vertex oculi (ante planum propinquum) in schirmum */
interior VertexSchirmi
_proicere (
         constans Tabula* tab,
    constans VertexOculi* v)
{
    VertexSchirmi r;
              f32 w = -v->z;
              f32 x;
              f32 y;

    x = (tab->fx * v->x / w * 0.5f + 0.5f) * (f32)tab->latitudo;
    y = (0.5f - tab->fy * v->y / w * 0.5f) * (f32)tab->altitudo;
    si (x > SCHIRMI_LIMES)
    {
        x = SCHIRMI_LIMES;
    }
    si (x < -SCHIRMI_LIMES)
    {
        x = -SCHIRMI_LIMES;
    }
    si (y > SCHIRMI_LIMES)
    {
        y = SCHIRMI_LIMES;
    }
    si (y < -SCHIRMI_LIMES)
    {
        y = -SCHIRMI_LIMES;
    }
    r.x   = (s32)floor((f64)x * PARTES_PIXELI + 0.5);
    r.y   = (s32)floor((f64)y * PARTES_PIXELI + 0.5);
    r.z   = (tab->za * v->z + tab->zb) / w;
    r.iw  = 1.0f / w;
    r.sw  = v->s / w;
    r.tw  = v->t / w;
    redde r;
}

/* vertex oculi in schirmum, sine perspectiva (scaena). Pixelum mundi
 * in partes fixas rotundatur ANTE originem demptam: origo integra
 * fractionem non mutat, ergo pictura lapsa eadem est. */
interior VertexSchirmi
_proicere_parallele (
         constans Tabula* tab,
    constans VertexOculi* v)
{
    VertexSchirmi r;
              f64 limes = (f64)SCHIRMI_LIMES * PARTES_PIXELI;
              f64 x;
              f64 y;

    x = floor((f64)v->x * tab->pixela + 0.5) - tab->origo_x;
    y = floor(-(f64)v->y * tab->pixela + 0.5) - tab->origo_y;
    si (x > limes)
    {
        x = limes;
    }
    si (x < -limes)
    {
        x = -limes;
    }
    si (y > limes)
    {
        y = limes;
    }
    si (y < -limes)
    {
        y = -limes;
    }
    r.x   = (s32)x;
    r.y   = (s32)y;
    r.z   = -v->z;
    r.iw  = 1.0f;
    r.sw  = v->s;
    r.tw  = v->t;
    redde r;
}

/* punctum in margine a -> b ubi z = -prope */
interior VertexOculi
_secare (
    constans VertexOculi* a,
    constans VertexOculi* b,
                     f32  prope)
{
    VertexOculi r;
            f32 t = (-prope - a->z) / (b->z - a->z);

    r.x = a->x + (b->x - a->x) * t;
    r.y = a->y + (b->y - a->y) * t;
    r.z = -prope;
    r.s = a->s + (b->s - a->s) * t;
    r.t = a->t + (b->t - a->t) * t;
    redde r;
}

/* triangulum in spatio oculi: ad planum propinquum sectum (0, III aut
 * IV vertices), proiectum, pictum */
interior vacuum
_triangulum_oculi (
                  Tabula* tab,
    constans VertexOculi* v,
      constans Pigmentum* pigmentum)
{
      VertexOculi secti[IV];
    VertexSchirmi s[IV];
              i32 n = ZEPHYRUM;
              i32 k;
              i32 proximus;
              b32 intra;
              b32 intra_proximus;

    si (tab->parallela)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            s[k] = _proicere_parallele(tab, &v[k]);
        }
        _triangulum_schirmi(tab, &s[ZEPHYRUM], &s[I], &s[II],
            pigmentum);
        redde;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        proximus        = (k + I) % III;
        intra           = v[k].z <= -tab->prope;
        intra_proximus  = v[proximus].z <= -tab->prope;
        si (intra)
        {
            secti[n++] = v[k];
        }
        si (intra != intra_proximus)
        {
            secti[n++] = _secare(&v[k], &v[proximus], tab->prope);
        }
    }
    si (n < III)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        s[k] = _proicere(tab, &secti[k]);
    }
    _triangulum_schirmi(tab, &s[ZEPHYRUM], &s[I], &s[II], pigmentum);
    si (n == IV)
    {
        _triangulum_schirmi(tab, &s[ZEPHYRUM], &s[II], &s[III],
            pigmentum);
    }
}


/* ==================================================
 * Statua
 * ================================================== */

interior VertexOculi
_verticem_ferre (
       constans Statua* s,
    StereometriaMatrix  m,
                   i32  vertex)
{
    StereometriaVector p;
           VertexOculi v;

    p = stereometria_punctum_transformare(m,
        stereometria_vector(s->positiones[vertex * III],
            s->positiones[vertex * III + I],
            s->positiones[vertex * III + II]), NIHIL);
    v.x = p.x;
    v.y = p.y;
    v.z = p.z;
    v.s = s->coordinatae[vertex * II];
    v.t = s->coordinatae[vertex * II + I];
    redde v;
}

interior vacuum
_partem_pingere (
                 Tabula* tab,
        constans Statua* s,
    constans StatuaPars* pars,
     StereometriaMatrix  m,
                    b32  speculum,
                    b32  illuminatum)
{
    constans StatuaMateria* materia = NIHIL;
        StereometriaVector  normalis;
        StereometriaVector  a;
               VertexOculi  v[III];
                 Pigmentum  p;
                       f32  claritas;
                       f32  longitudo;
                       f32  cosinus;
                       b32  frons;
                       i32  k;
                       i32  j;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.limen_alpha = -1.0f;
    si (pars->materia >= ZEPHYRUM)
    {
        materia        = &s->materiae[pars->materia];
        p.limen_alpha  = materia->limen_alpha;
        p.repetit_s    = materia->repetit_s;
        p.repetit_t    = materia->repetit_t;
        p.speculat_s   = materia->speculat_s;
        p.speculat_t   = materia->speculat_t;
        si (materia->textura >= ZEPHYRUM)
        {
            p.textura = &s->texturae[materia->textura];
        }
    }
    per (k = ZEPHYRUM; k + II < pars->indicum; k += III)
    {
        per (j = ZEPHYRUM; j < III; j++)
        {
            v[j] = _verticem_ferre(s, m,
                s->indices[pars->index_primus + k + j]);
        }
        a         = stereometria_vector(v[ZEPHYRUM].x, v[ZEPHYRUM].y,
            v[ZEPHYRUM].z);
        normalis  = stereometria_crux(
            stereometria_subtrahere(stereometria_vector(v[I].x, v[I].y,
                v[I].z), a),
            stereometria_subtrahere(stereometria_vector(v[II].x,
                v[II].y, v[II].z), a));
        si (speculum)
        {
            normalis = stereometria_scalare(normalis, -1.0f);
        }
        longitudo = stereometria_longitudo(normalis);
        si (!(longitudo * longitudo > AREA_MINIMA))
        {
            perge;
        }
        /* frons: normalis ad oculum (in origine) spectat; scaena
         * parallela: ad oculum secundum axem visus (+z) */
        frons = tab->parallela ? normalis.z > 0.0f
            : stereometria_productum(normalis, a) < 0.0f;
        si (!frons)
        {
            si (!materia || !materia->bilateralis)
            {
                perge;
            }
            normalis = stereometria_scalare(normalis, -1.0f);
        }
        claritas = 1.0f;
        si (illuminatum && !(materia && materia->emissiva))
        {
            cosinus = stereometria_productum(normalis, tab->lux)
                / longitudo;
            claritas = STATUA_LUX_FUNDI + (1.0f - STATUA_LUX_FUNDI)
                * (cosinus > 0.0f ? cosinus : 0.0f);
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            p.color[j] = (materia ? materia->color[j] : 1.0f)
                * claritas;
        }
        p.color[III] = materia ? materia->color[III] : 1.0f;
        _triangulum_oculi(tab, v, &p);
    }
}

/* lux visui affixa: sinistra, supra, ante */
interior StereometriaVector
_lux_visus (
    vacuum)
{
    redde stereometria_normalizare(stereometria_vector(LUX_X, LUX_Y,
        LUX_Z));
}

/* determinans partis superioris III x III: negativus = speculum */
interior b32
_est_speculum (
    StereometriaMatrix m)
{
    StereometriaVector a = stereometria_vector(m.e[ZEPHYRUM], m.e[I],
        m.e[II]);
    StereometriaVector b = stereometria_vector(m.e[IV], m.e[V],
        m.e[VI]);
    StereometriaVector d = stereometria_vector(m.e[VIII], m.e[IX],
        m.e[X]);

    redde stereometria_productum(stereometria_crux(a, b), d) < 0.0f;
}

b32
statua_pingere (
                constans Statua* statua,
    constans StereometriaMatrix* matrices,
           constans StatuaVisus* visus,
                            i32  latitudo,
                            i32  altitudo,
                  StatuaPictura* exitus,
                        Piscina* piscina)
{
    constans StatuaRete* rete;
     StereometriaMatrix  oculus;
     StereometriaMatrix  m;
                 Tabula  tab;
         memoriae_index  pixela;
         memoriae_index  k;
                    f32  gyrus        = STATUA_GYRUS_ORDINARIUS;
                    f32  inclinatio   = STATUA_INCLINATIO_ORDINARIA;
                    b32  illuminatum  = VERUM;
                    f32  radius;
                    f32  dimidium;
                    f32  tangens;
                    f32  distantia;
                    f32  procul;
                    f32  ratio;
                    i32  n;
                    i32  j;

    si (   !statua || !exitus || !piscina
        || (statua->nodorum && !matrices))
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(StatuaPictura));
    exitus->latitudo = latitudo;
    exitus->altitudo = altitudo;
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde VERUM;
    }
    si (visus)
    {
        gyrus        = visus->gyrus;
        inclinatio   = visus->inclinatio;
        illuminatum  = visus->illuminatum;
    }
    si (!(gyrus == gyrus) || (gyrus - gyrus) != 0.0f)
    {
        gyrus = 0.0f;
    }
    si (!(inclinatio <= STATUA_INCLINATIO_MAXIMA))
    {
        inclinatio = STATUA_INCLINATIO_MAXIMA;
    }
    si (inclinatio < -STATUA_INCLINATIO_MAXIMA)
    {
        inclinatio = -STATUA_INCLINATIO_MAXIMA;
    }
    pixela          = (memoriae_index)latitudo * altitudo;
    exitus->rgba    = (i8*)piscina_allocare(piscina, pixela * IV);
    exitus->tectum  = (i8*)piscina_allocare(piscina, pixela);
    tab.profunditas = (f32*)piscina_allocare(piscina,
        pixela * magnitudo(f32));
    memset(exitus->rgba, 0xFF, pixela * IV);
    memset(exitus->tectum, ZEPHYRUM, pixela);
    per (k = ZEPHYRUM; k < pixela; k++)
    {
        tab.profunditas[k] = PROFUNDITAS_VACUA;
    }
    tab.rgba       = exitus->rgba;
    tab.tectum     = exitus->tectum;
    tab.latitudo   = latitudo;
    tab.altitudo   = altitudo;
    tab.signum     = I;
    tab.parallela  = FALSUM;
    tab.lux        = _lux_visus();
    /* oculus: campus per latus brevius; sphaera cum margine intra */
    radius    = statua->radius > 0.000001f ? statua->radius : 1.0f;
    dimidium  = STATUA_CAMPUS_GRADUS * 0.5f * STEREOMETRIA_PI / 180.0f;
    tangens   = (f32)tan((f64)dimidium);
    distantia  = radius / (f32)sin((f64)dimidium)
        * (1.0f + 2.0f * STATUA_MARGO);
    ratio      = (f32)latitudo / (f32)altitudo;
    si (ratio >= 1.0f)
    {
        tab.fy = 1.0f / tangens;
        tab.fx = tab.fy / ratio;
    }
    alioquin
    {
        tab.fx = 1.0f / tangens;
        tab.fy = tab.fx * ratio;
    }
    tab.prope = distantia - radius * 1.5f;
    si (tab.prope < distantia * 0.01f)
    {
        tab.prope = distantia * 0.01f;
    }
    procul = distantia + radius * 1.5f;
    tab.za = (procul + tab.prope) / (tab.prope - procul);
    tab.zb = 2.0f * procul * tab.prope / (tab.prope - procul);
    oculus = stereometria_multiplicare(
        stereometria_translatio(stereometria_vector(0.0f, 0.0f,
            -distantia)),
        stereometria_multiplicare(
            stereometria_rotatio_x(inclinatio * STEREOMETRIA_PI
                / 180.0f),
            stereometria_multiplicare(
                stereometria_rotatio_y(gyrus * STEREOMETRIA_PI
                    / 180.0f),
                stereometria_translatio(stereometria_scalare(
                    statua->centrum, -1.0f)))));
    per (n = ZEPHYRUM; n < statua->nodorum; n++)
    {
        si (statua->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        rete  = &statua->retia[statua->nodi[n].rete];
        m     = stereometria_multiplicare(oculus, matrices[n]);
        per (j = ZEPHYRUM; j < rete->partium; j++)
        {
            _partem_pingere(&tab, statua,
                &statua->partes[rete->pars_prima + j], m,
                _est_speculum(m), illuminatum);
        }
    }
    redde VERUM;
}


/* ==================================================
 * Scaena
 * ================================================== */

/* E = rotatio_x(inclinatio) * rotatio_y(gyrus) */
interior StereometriaMatrix
_oculus_scaenae (
    constans StatuaScaenaVisus* visus)
{
    f32 gyrus       = visus->gyrus;
    f32 inclinatio  = visus->inclinatio;

    si (!(gyrus == gyrus) || (gyrus - gyrus) != 0.0f)
    {
        gyrus = 0.0f;
    }
    si (   !(inclinatio == inclinatio)
        || (inclinatio - inclinatio) != 0.0f)
    {
        inclinatio = 0.0f;
    }
    redde stereometria_multiplicare(
        stereometria_rotatio_x(inclinatio * STEREOMETRIA_PI / 180.0f),
        stereometria_rotatio_y(gyrus * STEREOMETRIA_PI / 180.0f));
}

vacuum
statua_scaena_proicere (
    constans StatuaScaenaVisus* visus,
            StereometriaVector  punctum,
                           f32* x,
                           f32* y,
                           f32* profunditas)
{
    StereometriaVector p;

    si (!visus || !x || !y || !profunditas)
    {
        redde;
    }
    p = stereometria_punctum_transformare(_oculus_scaenae(visus),
        punctum, NIHIL);
    *x            = p.x * visus->pixela_per_unitatem;
    *y            = -p.y * visus->pixela_per_unitatem;
    *profunditas  = -p.z;
}

b32
statua_scaenam_pingere (
         constans StatuaLocata* locatae,
                           i32  numerus,
    constans StatuaScaenaVisus* visus,
                           i32  latitudo,
                           i32  altitudo,
           StatuaScaenaPictura* exitus,
                       Piscina* piscina)
{
    constans StatuaLocata* locata;
          constans Statua* statua;
      constans StatuaRete* rete;
       StereometriaMatrix  oculus;
       StereometriaMatrix  basis;
       StereometriaMatrix  m;
                   Tabula  tab;
           memoriae_index  pixela;
           memoriae_index  p;
                      i32  k;
                      i32  n;
                      i32  j;

    si (   !visus || !exitus || !piscina || (numerus && !locatae)
        || numerus > STATUA_LOCATAE_MAXIMAE
        || !(visus->pixela_per_unitatem > 0.0f))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   !locatae[k].statua
            || (locatae[k].statua->nodorum && !locatae[k].matrices))
        {
            redde FALSUM;
        }
    }
    memset(exitus, ZEPHYRUM, magnitudo(StatuaScaenaPictura));
    exitus->latitudo = latitudo;
    exitus->altitudo = altitudo;
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde VERUM;
    }
    pixela          = (memoriae_index)latitudo * altitudo;
    exitus->rgba    = (i8*)piscina_allocare(piscina, pixela * IV);
    exitus->tectum  = (i8*)piscina_allocare(piscina, pixela);
    exitus->profunditas  = (f32*)piscina_allocare(piscina,
        pixela * magnitudo(f32));
    memset(exitus->rgba, 0xFF, pixela * IV);
    memset(exitus->tectum, ZEPHYRUM, pixela);
    per (p = ZEPHYRUM; p < pixela; p++)
    {
        exitus->profunditas[p] = PROFUNDITAS_VACUA;
    }
    memset(&tab, ZEPHYRUM, magnitudo(tab));
    tab.rgba         = exitus->rgba;
    tab.tectum       = exitus->tectum;
    tab.profunditas  = exitus->profunditas;
    tab.latitudo     = latitudo;
    tab.altitudo     = altitudo;
    tab.parallela    = VERUM;
    tab.lux          = _lux_visus();
    tab.pixela       = (f64)visus->pixela_per_unitatem * PARTES_PIXELI;
    tab.origo_x      = (f64)visus->origo_x * PARTES_PIXELI;
    tab.origo_y      = (f64)visus->origo_y * PARTES_PIXELI;
    oculus           = _oculus_scaenae(visus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        locata      = &locatae[k];
        statua      = locata->statua;
        tab.signum  = (i8)(k + I);
        basis = stereometria_multiplicare(oculus,
            locata->locatio);
        per (n = ZEPHYRUM; n < statua->nodorum; n++)
        {
            si (statua->nodi[n].rete < ZEPHYRUM)
            {
                perge;
            }
            rete = &statua->retia[statua->nodi[n].rete];
            m = stereometria_multiplicare(basis,
                locata->matrices[n]);
            per (j = ZEPHYRUM; j < rete->partium; j++)
            {
                _partem_pingere(&tab, statua,
                    &statua->partes[rete->pars_prima + j], m,
                    _est_speculum(m), visus->illuminatum);
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Scaena perspectiva: oculus liber
 * ================================================== */

interior b32
_finitus (
    f32 v)
{
    redde v == v && (v - v) == 0.0f;
}

interior b32
_oculus_validus (
    constans StatuaOculus* o)
{
    redde o && _finitus(o->locus.x) && _finitus(o->locus.y)
        && _finitus(o->locus.z) && _finitus(o->gyrus)
        && _finitus(o->inclinatio) && _finitus(o->prope)
        && o->prope > 0.0f && o->campus >= STATUA_OCULI_CAMPUS_MINIMUS
        && o->campus <= STATUA_OCULI_CAMPUS_MAXIMUS;
}

/* rotatio mundi in spatium oculi: ut scaena parallela */
interior StereometriaMatrix
_oculi_rotatio (
    constans StatuaOculus* o)
{
    redde stereometria_multiplicare(
        stereometria_rotatio_x(o->inclinatio * STEREOMETRIA_PI
            / 180.0f),
        stereometria_rotatio_y(o->gyrus * STEREOMETRIA_PI / 180.0f));
}

interior StereometriaMatrix
_oculi_matrix (
    constans StatuaOculus* o)
{
    redde stereometria_multiplicare(_oculi_rotatio(o),
        stereometria_translatio(stereometria_scalare(o->locus,
            -1.0f)));
}

/* scala_x, scala_y ex campo verticali et ratione picturae */
interior vacuum
_oculi_proiectio (
    constans StatuaOculus* o,
                      i32  latitudo,
                      i32  altitudo,
                      f32* scala_x,
                      f32* scala_y)
{
    *scala_y = 1.0f / (f32)tan((f64)(o->campus * 0.5f * STEREOMETRIA_PI
        / 180.0f));
    *scala_x = *scala_y * (f32)altitudo / (f32)latitudo;
}

/* rotatio spatii oculi in mundum (inversa _oculi_rotatio) */
interior StereometriaMatrix
_oculi_rotatio_inversa (
    f32 gyrus,
    f32 inclinatio)
{
    redde stereometria_multiplicare(
        stereometria_rotatio_y(-gyrus * STEREOMETRIA_PI / 180.0f),
        stereometria_rotatio_x(-inclinatio * STEREOMETRIA_PI
            / 180.0f));
}

StereometriaVector
statua_oculi_axis (
    f32 gyrus,
    f32 inclinatio)
{
    redde stereometria_directionem_transformare(
        _oculi_rotatio_inversa(gyrus, inclinatio),
        stereometria_vector(0.0f, 0.0f, -1.0f));
}

StereometriaVector
statua_lux_mundi (
    f32 gyrus,
    f32 inclinatio)
{
    redde stereometria_directionem_transformare(
        _oculi_rotatio_inversa(gyrus, inclinatio), _lux_visus());
}

StatuaSphaera*
statua_sphaerae_partium (
    constans Statua* statua,
            Piscina* piscina)
{
    constans StatuaPars* pars;
          StatuaSphaera* sphaerae;
           constans f32* v;
                    f32  minimum[III];
                    f32  maximum[III];
                    f32  spatium_x;
                    f32  spatium_y;
                    f32  spatium_z;
                    f32  quadratum;
                    f32  maximum_quadratum;
                    i32  n;
                    i32  k;
                    i32  j;

    si (!statua || !piscina)
    {
        redde NIHIL;
    }
    sphaerae = (StatuaSphaera*)piscina_allocare(piscina,
        ((memoriae_index)statua->partium + I)
            * magnitudo(StatuaSphaera));
    si (!sphaerae)
    {
        redde NIHIL;
    }
    per (n = ZEPHYRUM; n < statua->partium; n++)
    {
        pars = &statua->partes[n];
        memset(&sphaerae[n], ZEPHYRUM, magnitudo(StatuaSphaera));
        si (pars->indicum == ZEPHYRUM)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < pars->indicum; k++)
        {
            v = &statua->positiones[
                statua->indices[pars->index_primus + k] * III];
            per (j = ZEPHYRUM; j < III; j++)
            {
                si (k == ZEPHYRUM || v[j] < minimum[j])
                {
                    minimum[j] = v[j];
                }
                si (k == ZEPHYRUM || v[j] > maximum[j])
                {
                    maximum[j] = v[j];
                }
            }
        }
        sphaerae[n].x = (minimum[ZEPHYRUM] + maximum[ZEPHYRUM]) * 0.5f;
        sphaerae[n].y = (minimum[I] + maximum[I]) * 0.5f;
        sphaerae[n].z = (minimum[II] + maximum[II]) * 0.5f;
        maximum_quadratum = 0.0f;
        per (k = ZEPHYRUM; k < pars->indicum; k++)
        {
            v = &statua->positiones[
                statua->indices[pars->index_primus + k] * III];
            spatium_x = v[ZEPHYRUM] - sphaerae[n].x;
            spatium_y = v[I] - sphaerae[n].y;
            spatium_z = v[II] - sphaerae[n].z;
            quadratum = spatium_x * spatium_x + spatium_y * spatium_y
                + spatium_z * spatium_z;
            si (quadratum > maximum_quadratum)
            {
                maximum_quadratum = quadratum;
            }
        }
        sphaerae[n].radius = (f32)sqrt((f64)maximum_quadratum);
    }
    redde sphaerae;
}

/* quantum matrix (pars III x III) longitudinem maxime augere potest:
 * axes recti - axis longissimus (exactum); aliter radix summae
 * quadratorum (numquam minus quam verum) */
f32
statua_amplificatio (
    StereometriaMatrix m)
{
    StereometriaVector a = stereometria_vector(m.e[ZEPHYRUM], m.e[I],
        m.e[II]);
    StereometriaVector b = stereometria_vector(m.e[IV], m.e[V],
        m.e[VI]);
    StereometriaVector d = stereometria_vector(m.e[VIII], m.e[IX],
        m.e[X]);
                   f32 la       = stereometria_longitudo(a);
                   f32 lb       = stereometria_longitudo(b);
                   f32 ld       = stereometria_longitudo(d);
                   f32 maximum  = la;

    si (lb > maximum)
    {
        maximum = lb;
    }
    si (ld > maximum)
    {
        maximum = ld;
    }
    si (   fabs((f64)stereometria_productum(a, b))
               <= (f64)(AXES_RECTI * la * lb)
        && fabs((f64)stereometria_productum(a, d))
               <= (f64)(AXES_RECTI * la * ld)
        && fabs((f64)stereometria_productum(b, d))
               <= (f64)(AXES_RECTI * lb * ld))
    {
        redde maximum * (1.0f + AXES_RECTI);
    }
    redde (f32)sqrt((f64)(la * la + lb * lb + ld * ld));
}

/* VERUM si sphaera (in spatio retis) sub matrice m tota extra visum
 * iacet: citra planum propinquum aut extra latus aliquod */
interior b32
_sphaera_extra (
           constans Tabula* tab,
        StereometriaMatrix  m,
                       f32  amplificatio,
    constans StatuaSphaera* sphaera)
{
    StereometriaVector c;
                   f32 r;
                   f32 latus_x;
                   f32 latus_y;

    c = stereometria_punctum_transformare(m,
        stereometria_vector(sphaera->x, sphaera->y, sphaera->z),
        NIHIL);
    r = sphaera->radius * amplificatio * SPHAERAE_CAUTIO
        + SPHAERAE_MARGO;
    si (c.z - r > -tab->prope)
    {
        redde VERUM;
    }
    /* latus dextrum: fx * x + z <= 0 intra; normalis (fx, 0, 1) */
    latus_x = r * (f32)sqrt((f64)(tab->fx * tab->fx + 1.0f));
    latus_y = r * (f32)sqrt((f64)(tab->fy * tab->fy + 1.0f));
    redde tab->fx * c.x + c.z > latus_x
        || -tab->fx * c.x + c.z > latus_x
        || tab->fy * c.y + c.z > latus_y
        || -tab->fy * c.y + c.z > latus_y;
}

StereometriaMatrix
statua_oculi_matrix (
    constans StatuaOculus* oculus)
{
    redde oculus ? _oculi_matrix(oculus) : stereometria_identitas();
}

StereometriaVector
statua_oculi_lux (
    constans StatuaOculus* oculus)
{
    redde oculus && stereometria_longitudo(oculus->lux) > 0.000001f
        ? stereometria_normalizare(
              stereometria_directionem_transformare(
                  _oculi_rotatio(oculus), oculus->lux))
        : _lux_visus();
}

StatuaCribrum
statua_cribrum (
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo)
{
    StatuaCribrum r;

    memset(&r, ZEPHYRUM, magnitudo(r));
    r.valet = _oculus_validus(oculus) && latitudo != ZEPHYRUM
        && altitudo != ZEPHYRUM;
    si (r.valet)
    {
        r.prope = oculus->prope;
        _oculi_proiectio(oculus, latitudo, altitudo, &r.fx, &r.fy);
        r.norma_x = (f32)sqrt((f64)(r.fx * r.fx + 1.0f));
        r.norma_y = (f32)sqrt((f64)(r.fy * r.fy + 1.0f));
    }
    redde r;
}

b32
statua_cribrum_excludit (
    constans StatuaCribrum* cribrum,
        StereometriaVector  centrum,
                       f32  radius)
{
    f32 r = radius * SPHAERAE_CAUTIO + SPHAERAE_MARGO;
    f32 x = cribrum->fx * centrum.x;
    f32 y = cribrum->fy * centrum.y;

    /* latus dextrum: fx * x + z <= 0 intra; normalis (fx, 0, 1) */
    redde cribrum->valet && (centrum.z - r > -cribrum->prope
        || x + centrum.z > r * cribrum->norma_x
        || -x + centrum.z > r * cribrum->norma_x
        || y + centrum.z > r * cribrum->norma_y
        || -y + centrum.z > r * cribrum->norma_y);
}

b32
statua_sphaera_extra_visum (
     constans StatuaOculus* oculus,
                       i32  latitudo,
                       i32  altitudo,
        StereometriaMatrix  m,
    constans StatuaSphaera* sphaera)
{
    StatuaCribrum cribrum = statua_cribrum(oculus, latitudo, altitudo);

    redde sphaera && statua_cribrum_excludit(&cribrum,
        stereometria_punctum_transformare(m, stereometria_vector(
            sphaera->x, sphaera->y, sphaera->z), NIHIL),
        sphaera->radius * statua_amplificatio(m));
}

b32
statua_oculus_proicere (
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
       StereometriaVector  punctum,
                      f32* x,
                      f32* y,
                      f32* profunditas)
{
    StereometriaVector p;
                   f32 scala_x;
                   f32 scala_y;

    si (   !_oculus_validus(oculus) || !x || !y || !profunditas
        || latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde FALSUM;
    }
    p = stereometria_punctum_transformare(_oculi_matrix(oculus),
        punctum, NIHIL);
    si (!(-p.z >= oculus->prope))
    {
        redde FALSUM;
    }
    _oculi_proiectio(oculus, latitudo, altitudo, &scala_x, &scala_y);
    *x            = (scala_x * p.x / -p.z * 0.5f + 0.5f)
        * (f32)latitudo;
    *y            = (0.5f - scala_y * p.y / -p.z * 0.5f)
        * (f32)altitudo;
    *profunditas  = -p.z;
    redde VERUM;
}

b32
statua_scaenam_pingere_oculo (
    constans StatuaLocata* locatae,
                      i32  numerus,
    constans StatuaOculus* oculus,
                      i32  latitudo,
                      i32  altitudo,
      StatuaScaenaPictura* exitus,
                  Piscina* piscina)
{
    constans StatuaLocata* locata;
          constans Statua* statua;
      constans StatuaRete* rete;
       StereometriaMatrix  basis;
       StereometriaMatrix  visus;
       StereometriaMatrix  m;
                   Tabula  tab;
           memoriae_index  pixela;
           memoriae_index  p;
                      i32  k;
                      f32  amplificatio;
                      i32  n;
                      i32  j;

    si (   !_oculus_validus(oculus) || !exitus || !piscina
        || (numerus && !locatae) || numerus > STATUA_LOCATAE_MAXIMAE)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (   !locatae[k].statua
            || (locatae[k].statua->nodorum && !locatae[k].matrices))
        {
            redde FALSUM;
        }
    }
    memset(exitus, ZEPHYRUM, magnitudo(StatuaScaenaPictura));
    exitus->latitudo = latitudo;
    exitus->altitudo = altitudo;
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde VERUM;
    }
    pixela          = (memoriae_index)latitudo * altitudo;
    exitus->rgba    = (i8*)piscina_allocare(piscina, pixela * IV);
    exitus->tectum  = (i8*)piscina_allocare(piscina, pixela);
    exitus->profunditas  = (f32*)piscina_allocare(piscina,
        pixela * magnitudo(f32));
    memset(exitus->rgba, 0xFF, pixela * IV);
    memset(exitus->tectum, ZEPHYRUM, pixela);
    per (p = ZEPHYRUM; p < pixela; p++)
    {
        exitus->profunditas[p] = PROFUNDITAS_VACUA;
    }
    memset(&tab, ZEPHYRUM, magnitudo(tab));
    tab.rgba         = exitus->rgba;
    tab.tectum       = exitus->tectum;
    tab.profunditas  = exitus->profunditas;
    tab.latitudo     = latitudo;
    tab.altitudo     = altitudo;
    tab.prope        = oculus->prope;
    /* z' = 1 - prope / w: in schirmo linearis, cum distantia crescit,
     * in [0, 1) */
    tab.za = -1.0f;
    tab.zb = -oculus->prope;
    _oculi_proiectio(oculus, latitudo, altitudo, &tab.fx, &tab.fy);
    tab.lux  = statua_oculi_lux(oculus);
    visus    = _oculi_matrix(oculus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        locata      = &locatae[k];
        statua      = locata->statua;
        tab.signum  = (i8)(k + I);
        basis       = stereometria_multiplicare(visus, locata->locatio);
        per (n = ZEPHYRUM; n < statua->nodorum; n++)
        {
            si (statua->nodi[n].rete < ZEPHYRUM)
            {
                perge;
            }
            rete  = &statua->retia[statua->nodi[n].rete];
            m     = stereometria_multiplicare(basis,
                locata->matrices[n]);
            amplificatio =
                locata->sphaerae ? statua_amplificatio(m) : 0.0f;
            per (j = ZEPHYRUM; j < rete->partium; j++)
            {
                si (   locata->sphaerae
                    && _sphaera_extra(&tab, m, amplificatio,
                           &locata->sphaerae[rete->pars_prima + j]))
                {
                    exitus->partes_praeteritae++;
                    perge;
                }
                exitus->partes_pictae++;
                _partem_pingere(&tab, statua,
                    &statua->partes[rete->pars_prima + j], m,
                    _est_speculum(m), oculus->illuminatum);
            }
        }
    }
    /* z' -> distantia secundum axem visus (unitates mundi) */
    per (p = ZEPHYRUM; p < pixela; p++)
    {
        si (exitus->tectum[p])
        {
            exitus->profunditas[p] = oculus->prope
                / (1.0f - exitus->profunditas[p]);
        }
    }
    redde VERUM;
}
