/* typarium.c - vide typarium.h */

#include "typarium.h"
#include <math.h>
#include <string.h>

#define INFINITUM       1.0e12f
#define MENSURA_FONTIS  1204224.0f  /* DCCCXCVI x MCCCXLIV: mensurae
                                     * purgationis ad hanc dantur */
#define MACULA_MINIMA   9.0f        /* areae, pixela fontis */
#define MACULA_SOLA     28.0f       /* si longe a rebus magnis */
#define MACULA_LATUS    12.0f       /* avis latior est */
#define RES_MAGNA       400.0f
#define SOLITUDO        9.0f
#define FORAMEN         14.0f
#define MARGO           VI
#define CONTRASTUS      40.0f
#define DENSITAS        II          /* craticula / exitus */

nomen structura {
    i32 area;
    i32 x0;
    i32 x1;
    i32 y0;
    i32 y1;
} Insula;


/* ==================================================
 * Distantiae (Felzenszwalb: parabolae per versus et columnas)
 * ================================================== */

interior vacuum
_lineam_distantiae (
    constans f32* f,
             i32  n,
             i32* v,
             f32* z,
             f32* d)
{
    i32 k  = ZEPHYRUM;
    i32 q;

    v[ZEPHYRUM]  = ZEPHYRUM;
    z[ZEPHYRUM]  = -INFINITUM;
    z[I]         = INFINITUM;
    per (q = I; q < n; q++)
    {
        f32 s;

        per (;;)
        {
            f32 a = (f32)q;
            f32 b = (f32)v[k];

            s = ((f[q] + a * a) - (f[v[k]] + b * b)) / (2.0f * (a - b));
            si (s > z[k] || k == ZEPHYRUM)
            {
                frange;
            }
            k--;
        }
        si (s > z[k])
        {
            k++;
        }
        v[k]      = q;
        z[k]      = k == ZEPHYRUM ? -INFINITUM : s;
        z[k + I]  = INFINITUM;
    }
    k = ZEPHYRUM;
    per (q = ZEPHYRUM; q < n; q++)
    {
        f32 a;

        dum (z[k + I] < (f32)q)
        {
            k++;
        }
        a     = (f32)q - (f32)v[k];
        d[q]  = a * a + f[v[k]];
    }
}

/* distantia pixeli cuiusque a proximo cuius larva = @petita */
interior f32*
_distantias (
     constans i8* larva,
             i32  latitudo,
             i32  altitudo,
              i8  petita,
         Piscina* piscina)
{
    i32  m   = latitudo > altitudo ? latitudo : altitudo;
    f32* d   = (f32*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo * altitudo * magnitudo(f32));
    f32* f   = (f32*)piscina_conari_allocare(piscina,
        (memoriae_index)m * magnitudo(f32));
    f32* g   = (f32*)piscina_conari_allocare(piscina,
        (memoriae_index)m * magnitudo(f32));
    f32* z   = (f32*)piscina_conari_allocare(piscina,
        (memoriae_index)(m + I) * magnitudo(f32));
    i32* v   = (i32*)piscina_conari_allocare(piscina,
        (memoriae_index)m * magnitudo(i32));
    i32 x;
    i32 y;

    si (!d || !f || !g || !z || !v)
    {
        redde NIHIL;
    }
    per (x = ZEPHYRUM; x < latitudo; x++)
    {
        per (y = ZEPHYRUM; y < altitudo; y++)
        {
            f[y] = larva[(memoriae_index)y * latitudo + x] == petita
                ? 0.0f : 1.0e9f;
        }
        _lineam_distantiae(f, altitudo, v, z, g);
        per (y = ZEPHYRUM; y < altitudo; y++)
        {
            d[(memoriae_index)y * latitudo + x] = g[y];
        }
    }
    per (y = ZEPHYRUM; y < altitudo; y++)
    {
        f32* versus = d + (memoriae_index)y * latitudo;

        _lineam_distantiae(versus, latitudo, v, z, g);
        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            versus[x] = (f32)sqrt((f64)g[x]);
        }
    }
    redde d;
}

/* craticulam in campum exitus: media IV cellarum, in octetum */
interior b32
_campum_scribere (
     constans i8* larva,
             i32  latitudo,      /* exitus */
             i32  altitudo,
              i8* pixela,
             i32  canalis,
         Piscina* piscina)
{
    i32  l      = latitudo * DENSITAS;
    f32* intus  = _distantias(larva, l, altitudo * DENSITAS, ZEPHYRUM,
        piscina);
    f32* extra  = _distantias(larva, l, altitudo * DENSITAS, I,
        piscina);
    i32 x;
    i32 y;

    si (!intus || !extra)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < altitudo; y++)
    {
        per (x = ZEPHYRUM; x < latitudo; x++)
        {
            f32 summa = 0.0f;
            i32 k;

            per (k = ZEPHYRUM; k < DENSITAS * DENSITAS; k++)
            {
                memoriae_index q = (memoriae_index)(y * DENSITAS + k
                    / DENSITAS) * l + x * DENSITAS + k % DENSITAS;

                summa += larva[q] ? intus[q] - 0.5f : 0.5f - extra[q];
            }
            summa /= (f32)(DENSITAS * DENSITAS * DENSITAS);
            summa = 127.5f + summa * 127.5f / TYPARII_RADIUS;
            pixela[((memoriae_index)y * latitudo + x) * IV + canalis]
                = (i8)(summa < 0.0f ? 0.0f : summa > 255.0f ? 255.0f
                    : summa + 0.5f);
        }
    }
    redde VERUM;
}


/* ==================================================
 * Insulae: partes cohaerentes
 * ================================================== */

/* insula cuiusque pixeli cuius larva = @petita, a I; ceteris ZEPHYRUM.
 * @octo: etiam per angulos cohaeret. NIHIL: memoria deest */
interior i32*
_insulas (
     constans i8*  larva,
             i32   latitudo,
             i32   altitudo,
              i8   petita,
             b32   octo,
          Insula** insulae,
             i32*  numerus,
         Piscina*  piscina)
{
    hic_manens constans s32 GRADUS_X[VIII] = { 1, -1, 0, 0, 1, 1, -1,
        -1 };
    hic_manens constans s32 GRADUS_Y[VIII] = { 0, 0, 1, -1, 1, -1, 1,
        -1 };
    i32  n = latitudo * altitudo;
    i32* sigilla = (i32*)piscina_conari_allocare(piscina,
        (memoriae_index)n * magnitudo(i32));
    i32* acervus = (i32*)piscina_conari_allocare(piscina,
        (memoriae_index)n * magnitudo(i32));
    Insula* ins;
       i32  k;
       i32  m      = ZEPHYRUM;
       i32  capax  = ZEPHYRUM;

    si (!sigilla || !acervus)
    {
        redde NIHIL;
    }
    /* initia numerantur: non plura quam pixela sine sinistro aequali */
    per (k = ZEPHYRUM; k < n; k++)
    {
        capax += larva[k] == petita && (k % latitudo == ZEPHYRUM
            || larva[k - I] != petita) ? I : ZEPHYRUM;
    }
    ins = (Insula*)piscina_conari_allocare(piscina,
        (memoriae_index)(capax + I) * magnitudo(Insula));
    si (!ins)
    {
        redde NIHIL;
    }
    memset(sigilla, ZEPHYRUM, (memoriae_index)n * magnitudo(i32));
    memset(ins, ZEPHYRUM, magnitudo(Insula));
    per (k = ZEPHYRUM; k < n; k++)
    {
        i32 altus = ZEPHYRUM;

        si (larva[k] != petita || sigilla[k] != ZEPHYRUM)
        {
            perge;
        }
        m++;
        ins[m].area       = ZEPHYRUM;
        ins[m].x0         = latitudo;
        ins[m].x1         = ZEPHYRUM;
        ins[m].y0         = altitudo;
        ins[m].y1         = ZEPHYRUM;
        sigilla[k]        = m;
        acervus[altus++]  = k;
        dum (altus > ZEPHYRUM)
        {
            i32 p = acervus[--altus];
            s32 x = (s32)(p % latitudo);
            s32 y = (s32)(p / latitudo);
            i32 j;

            ins[m].area++;
            ins[m].x0 = (i32)x < ins[m].x0 ? (i32)x : ins[m].x0;
            ins[m].x1 = (i32)x > ins[m].x1 ? (i32)x : ins[m].x1;
            ins[m].y0 = (i32)y < ins[m].y0 ? (i32)y : ins[m].y0;
            ins[m].y1 = (i32)y > ins[m].y1 ? (i32)y : ins[m].y1;
            per (j = ZEPHYRUM; j < (octo ? (i32)VIII : (i32)IV); j++)
            {
                s32 u = x + GRADUS_X[j];
                s32 w = y + GRADUS_Y[j];
                i32 q;

                si (   u < 0 || w < 0 || u >= (s32)latitudo
                    || w >= (s32)altitudo)
                {
                    perge;
                }
                q = (i32)w * latitudo + (i32)u;
                si (larva[q] == petita && sigilla[q] == ZEPHYRUM)
                {
                    sigilla[q]        = m;
                    acervus[altus++]  = q;
                }
            }
        }
    }
    *insulae = ins;
    *numerus = m;
    redde sigilla;
}


/* ==================================================
 * Atramentum
 * ================================================== */

/* atramentum 0 .. I; FALSUM: contrastus deest. Limes Otsu: qui duas
 * turbas claritatum optime dividit */
interior b32
_atramentum_legere (
    constans Imago* fons,
               f32  augmentum,
               f32* k)
{
    i32 n             = fons->latitudo * fons->altitudo;
    f64 turba[CCLVI];
    f64 totum    = 0.0;
    f64 summa    = 0.0;
    f64 pondus   = 0.0;
    f64 optimum  = -1.0;
    f64 atrum    = 0.0;
    f64 album    = 0.0;
    i32 j;

    memset(turba, ZEPHYRUM, magnitudo(turba));
    per (j = ZEPHYRUM; j < n; j++)
    {
         constans i8* p = fons->pixela + (memoriae_index)j * IV;
                 f32  a = (f32)p[III] / 255.0f;
                 f32  l = ((f32)p[ZEPHYRUM] * 0.30f + (f32)p[I] * 0.59f
                     + (f32)p[II] * 0.11f) * a + 255.0f * (1.0f - a);

        k[j] = l;
        turba[l < 0.0f ? ZEPHYRUM : l > 255.0f ? (i32)CCLV : (i32)l]
            += 1.0;
    }
    /* ex turba ipsa, non ex claritatibus: dimidium gradus discriminis
     * per pixela pauca alba divisum optimum falsum faceret (JPEG) */
    per (j = ZEPHYRUM; j < CCLVI; j++)
    {
        totum += turba[j] * ((f64)j + 0.5);
    }
    per (j = ZEPHYRUM; j < CCLV; j++)
    {
        f64 a;
        f64 b;
        f64 d;

        pondus  += turba[j];
        summa   += turba[j] * ((f64)j + 0.5);
        si (pondus < 1.0 || pondus > (f64)n - 1.0)
        {
            perge;
        }
        a = summa / pondus;
        b = (totum - summa) / ((f64)n - pondus);
        d = pondus * ((f64)n - pondus) * (b - a) * (b - a);
        si (d > optimum)
        {
            optimum  = d;
            atrum    = a;
            album    = b;
        }
    }
    si (album - atrum < (f64)CONTRASTUS)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        f32 v = ((f32)album - k[j]) / (f32)(album - atrum)
            + augmentum;

        k[j] = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
    }
    redde VERUM;
}

interior vacuum
_larvam_implere (
    constans f32* k,
             i32  n,
              i8* larva)
{
    i32 j;

    per (j = ZEPHYRUM; j < n; j++)
    {
        larva[j] = k[j] >= 0.5f ? I : ZEPHYRUM;
    }
}

/* maculas delet, foramina implet; fines rerum manentium in @fines */
interior b32
_purgare (
         f32* k,
          i8* larva,
         i32  latitudo,
         i32  altitudo,
         f32  vis,
    Typarium* t,
      Insula* fines,
     Piscina* piscina)
{
        i32  n   = latitudo * altitudo;
        f32  u   = (f32)sqrt((f64)((f32)n / MENSURA_FONTIS));
        f32  a2  = u * u * vis;
     Insula* ins;
        i32* sigilla;
         i8* magna;
         i8* deleta;
        f32* d;
        f32* proxima;
        i32  m;
        i32  j;

    sigilla  = _insulas(larva, latitudo, altitudo, I, VERUM, &ins, &m,
        piscina);
    magna    = (i8*)piscina_conari_allocare(piscina, (memoriae_index)n);
    si (!sigilla || !magna)
    {
        redde FALSUM;
    }
    deleta   = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)(m + I));
    proxima  = (f32*)piscina_conari_allocare(piscina,
        (memoriae_index)(m + I) * magnitudo(f32));
    si (!deleta || !proxima)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j <= m; j++)
    {
        proxima[j] = INFINITUM;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        magna[j] = sigilla[j] != ZEPHYRUM
            && (f32)ins[sigilla[j]].area >= RES_MAGNA * u * u ? I
            : ZEPHYRUM;
    }
    d = _distantias(magna, latitudo, altitudo, I, piscina);
    si (!d)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        si (sigilla[j] != ZEPHYRUM && d[j] < proxima[sigilla[j]])
        {
            proxima[sigilla[j]] = d[j];
        }
    }
    fines->x0 = latitudo;
    fines->y0 = altitudo;
    fines->x1 = ZEPHYRUM;
    fines->y1 = ZEPHYRUM;
    per (j = I; j <= m; j++)
    {
        constans Insula* i = &ins[j];
                    f32  latus = (f32)(i->x1 - i->x0 > i->y1 - i->y0
                        ? i->x1 - i->x0 : i->y1 - i->y0) + 1.0f;

        deleta[j] = (f32)i->area < MACULA_MINIMA * a2
            || ((f32)i->area < MACULA_SOLA * a2 && latus < MACULA_LATUS
                * u && proxima[j] > SOLITUDO * u) ? I : ZEPHYRUM;
        si (deleta[j])
        {
            t->maculae++;
            perge;
        }
        fines->x0 = i->x0 < fines->x0 ? i->x0 : fines->x0;
        fines->x1 = i->x1 > fines->x1 ? i->x1 : fines->x1;
        fines->y0 = i->y0 < fines->y0 ? i->y0 : fines->y0;
        fines->y1 = i->y1 > fines->y1 ? i->y1 : fines->y1;
    }
    /* macula cum halo suo: aliter interpolatio punctum relinquit */
    per (j = ZEPHYRUM; j < n; j++)
    {
        s32 x = (s32)(j % latitudo);
        s32 y = (s32)(j / latitudo);
        i32 q;

        si (sigilla[j] == ZEPHYRUM || !deleta[sigilla[j]])
        {
            perge;
        }
        per (q = ZEPHYRUM; q < XXV; q++)
        {
            s32 u = x + (s32)(q % V) - 2;
            s32 w = y + (s32)(q / V) - 2;

            si (   u >= 0 && w >= 0 && u < (s32)latitudo
                && w < (s32)altitudo)
            {
                i32 p = (i32)w * latitudo + (i32)u;

                si (sigilla[p] == ZEPHYRUM || deleta[sigilla[p]])
                {
                    k[p] = 0.0f;
                }
            }
        }
    }
    _larvam_implere(k, n, larva);
    redde fines->x1 > fines->x0 && fines->y1 > fines->y0;
}

interior b32
_foramina_implere (
         f32* k,
          i8* larva,
         i32  latitudo,
         i32  altitudo,
         f32  vis,
    Typarium* t,
     Piscina* piscina)
{
        i32  n      = latitudo * altitudo;
        f32  limes  = FORAMEN * vis * (f32)n / MENSURA_FONTIS;
     Insula* ins;
        i32* sigilla;
        i32  m;
        i32  j;

    sigilla = _insulas(larva, latitudo, altitudo, ZEPHYRUM, FALSUM,
        &ins, &m, piscina);
    si (!sigilla)
    {
        redde FALSUM;
    }
    per (j = I; j <= m; j++)
    {
        t->foramina += (f32)ins[j].area < limes ? I : ZEPHYRUM;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        si (sigilla[j] != ZEPHYRUM && (f32)ins[sigilla[j]].area < limes)
        {
            k[j] = 1.0f;
        }
    }
    _larvam_implere(k, n, larva);
    redde VERUM;
}


/* ==================================================
 * Craticula exitus
 * ================================================== */

interior f32
_cubicum (
    f32 a,
    f32 b,
    f32 c,
    f32 d,
    f32 t)
{
    redde b + 0.5f * t * (c - a + t * (2.0f * a - 5.0f * b + 4.0f * c
        - d + t * (3.0f * (b - c) + d - a)));
}

/* fons ad craticulam densiorem, ora lenis (Catmull-Rom) */
interior i8*
_craticulam_legere (
    constans f32* k,
             i32  latitudo,
             i32  altitudo,
             f32  x0,
             f32  y0,
             f32  gradus,
             i32  l,
             i32  a,
         Piscina* piscina)
{
    i8* larva = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)l * a);
    i32 x;
    i32 y;

    si (!larva)
    {
        redde NIHIL;
    }
    per (y = ZEPHYRUM; y < a; y++)
    {
        f32 fy = y0 + ((f32)y + 0.5f) * gradus - 0.5f;
        s32 iy = (s32)floor((f64)fy);

        per (x = ZEPHYRUM; x < l; x++)
        {
            f32 fx = x0 + ((f32)x + 0.5f) * gradus - 0.5f;
            s32 ix = (s32)floor((f64)fx);
            f32 v[IV];
            i32 j;

            per (j = ZEPHYRUM; j < IV; j++)
            {
                f32 h[IV];
                i32 i;
                s32 w = iy + (s32)j - 1;

                per (i = ZEPHYRUM; i < IV; i++)
                {
                    s32 u = ix + (s32)i - 1;

                    /* extra fontem charta est */
                    h[i] = u < 0 || w < 0 || u >= (s32)latitudo
                        || w >= (s32)altitudo ? 0.0f
                        : k[(memoriae_index)w * latitudo
                            + (memoriae_index)u];
                }
                v[j] = _cubicum(h[ZEPHYRUM], h[I], h[II], h[III], fx
                    - (f32)ix);
            }
            larva[(memoriae_index)y * l + x] = _cubicum(v[ZEPHYRUM],
                v[I], v[II], v[III], fy - (f32)iy) >= 0.5f ? I
                : ZEPHYRUM;
        }
    }
    redde larva;
}

/* areae latae cavantur: sola ora manet, et grana (foramina fontis) ut
 * aurum in cavo. Lineae crassae integrae manent: cavatur solum quod
 * alicubi duplo profundius linea est */
interior b32
_cavare (
              i8* larva,
     constans i8* cruda,
             i32  l,
             i32  a,
             f32  linea,
        Typarium* t,
         Piscina* piscina)
{
        i32  n      = l * a;
        f32* intus  = _distantias(larva, l, a, ZEPHYRUM, piscina);
         i8* profunda = (i8*)piscina_conari_allocare(piscina,
             (memoriae_index)n);
         f32  minima   = linea * linea * 9.0f;
         f32* imum;
      Insula* ins;
         i32* sigilla;
         i32  m;
         i32  j;

    si (!intus || !profunda)
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        profunda[j] = intus[j] > linea ? I : ZEPHYRUM;
    }
    sigilla = _insulas(profunda, l, a, I, FALSUM, &ins, &m, piscina);
    si (!sigilla)
    {
        redde FALSUM;
    }
    imum = (f32*)piscina_conari_allocare(piscina,
        (memoriae_index)(m + I) * magnitudo(f32));
    si (!imum)
    {
        redde FALSUM;
    }
    memset(imum, ZEPHYRUM, (memoriae_index)(m + I) * magnitudo(f32));
    per (j = ZEPHYRUM; j < n; j++)
    {
        imum[sigilla[j]] = intus[j] > imum[sigilla[j]] ? intus[j]
            : imum[sigilla[j]];
    }
    per (j = I; j <= m; j++)
    {
        si ((f32)ins[j].area < minima || imum[j] < linea * 2.0f)
        {
            ins[j].area = ZEPHYRUM;
        }
        t->areae += ins[j].area > ZEPHYRUM ? I : ZEPHYRUM;
    }
    per (j = ZEPHYRUM; j < n; j++)
    {
        si (sigilla[j] != ZEPHYRUM && ins[sigilla[j]].area > ZEPHYRUM)
        {
            larva[j] = cruda[j] ? ZEPHYRUM : I;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Typarium
 * ================================================== */

interior b32
_deficere (
               Typarium* t,
     constans character* causa)
{
    t->causa = causa;
    redde FALSUM;
}

b32
typarium_facere (
               constans Imago* fons,
    constans TypariumOptiones* optiones,
                      Piscina* piscina,
                     Typarium* exitus)
{
    i32 n        = fons->latitudo * fons->altitudo;
    i32 altitudo = optiones->altitudo ? optiones->altitudo
        : (i32)TYPARII_ALTITUDO;
    f32 linea    = optiones->linea > 0.0f ? optiones->linea
        : TYPARII_LINEA;
       f32* k;
       f32* crudum;
        i8* larva;
        i8* cruda;
        i8* pixela;
    Insula  fines;
       f32  gradus;
       f32  x0;
       f32  y0;
       i32  latitudo;
       i32  l;
       i32  a;
       i32  j;

    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    memset(&fines, ZEPHYRUM, magnitudo(fines));
    k       = (f32*)piscina_conari_allocare(piscina, (memoriae_index)n
        * magnitudo(f32));
    crudum  = (f32*)piscina_conari_allocare(piscina, (memoriae_index)n
        * magnitudo(f32));
    larva   = (i8*)piscina_conari_allocare(piscina, (memoriae_index)n);
    si (!k || !crudum || !larva)
    {
        redde _deficere(exitus, "out of memory");
    }
    si (!_atramentum_legere(fons, optiones->atramentum, k))
    {
        redde _deficere(exitus,
            "ink and paper are too alike to tell apart");
    }
    _larvam_implere(k, n, larva);
    si (!_purgare(k, larva, fons->latitudo, fons->altitudo,
        optiones->grana, exitus, &fines, piscina))
    {
        redde _deficere(exitus, "nothing is left after cleaning");
    }
    memcpy(crudum, k, (memoriae_index)n * magnitudo(f32));
    si (!_foramina_implere(k, larva, fons->latitudo, fons->altitudo,
        optiones->grana, exitus, piscina))
    {
        redde _deficere(exitus, "out of memory");
    }
    exitus->secta_latitudo  = fines.x1 - fines.x0 + I;
    exitus->secta_altitudo  = fines.y1 - fines.y0 + I;
    x0                      = (f32)fines.x0 - (f32)MARGO;
    y0                      = (f32)fines.y0 - (f32)MARGO;
    gradus    = ((f32)exitus->secta_altitudo + 2.0f * (f32)MARGO)
        / (f32)altitudo;
    latitudo  = (i32)(((f32)exitus->secta_latitudo + 2.0f * (f32)MARGO)
        / gradus + 0.5f);
    l       = latitudo * DENSITAS;
    a       = altitudo * DENSITAS;
    gradus  /= (f32)DENSITAS;
    larva     = _craticulam_legere(k, fons->latitudo, fons->altitudo,
        x0, y0, gradus, l, a, piscina);
    cruda     = _craticulam_legere(crudum, fons->latitudo,
        fons->altitudo, x0, y0, gradus, l, a, piscina);
    pixela    = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo * altitudo * IV);
    si (!larva || !cruda || !pixela)
    {
        redde _deficere(exitus, "out of memory");
    }
    memset(pixela, 0xFF, (memoriae_index)latitudo * altitudo * IV);
    per (j = ZEPHYRUM; j < l * a; j++)
    {
        exitus->auri_pars += larva[j] ? 1.0f : 0.0f;
    }
    exitus->auri_pars /= (f32)l * (f32)a;
    si (   !_campum_scribere(larva, latitudo, altitudo, pixela,
            ZEPHYRUM, piscina)
        || !_cavare(larva, cruda, l, a, linea * (f32)DENSITAS, exitus,
            piscina)
        || !_campum_scribere(larva, latitudo, altitudo, pixela, I,
            piscina))
    {
        redde _deficere(exitus, "out of memory");
    }
    per (j = ZEPHYRUM; j < latitudo * altitudo; j++)
    {
        pixela[(memoriae_index)j * IV + II] = ZEPHYRUM;
    }
    exitus->imago.pixela    = pixela;
    exitus->imago.latitudo  = latitudo;
    exitus->imago.altitudo  = altitudo;
    redde VERUM;
}

b32
typarium_ex_tectura (
    constans Imago* fons,
           Piscina* piscina,
             Imago* exitus)
{
    i32  latitudo  = fons->latitudo / DENSITAS;
    i32  altitudo  = fons->altitudo / DENSITAS;
    i32  l         = latitudo * DENSITAS;
     i8* larva     = (i8*)piscina_conari_allocare(piscina,
         (memoriae_index)l * altitudo * DENSITAS);
    i8* pixela    = (i8*)piscina_conari_allocare(piscina,
        (memoriae_index)latitudo * altitudo * IV);
    i32 x;
    i32 y;

    si (!larva || !pixela)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < altitudo * DENSITAS; y++)
    {
        per (x = ZEPHYRUM; x < l; x++)
        {
            larva[(memoriae_index)y * l + x] = fons->pixela[
                ((memoriae_index)y * fons->latitudo + x) * IV + III]
                >= CXXVIII ? I : ZEPHYRUM;
        }
    }
    memset(pixela, 0xFF, (memoriae_index)latitudo * altitudo * IV);
    si (!_campum_scribere(larva, latitudo, altitudo, pixela, ZEPHYRUM,
        piscina))
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < latitudo * altitudo; y++)
    {
        pixela[(memoriae_index)y * IV + I]   = pixela[(memoriae_index)y
            * IV];
        pixela[(memoriae_index)y * IV + II]  = ZEPHYRUM;
    }
    exitus->pixela    = pixela;
    exitus->latitudo  = latitudo;
    exitus->altitudo  = altitudo;
    redde VERUM;
}
