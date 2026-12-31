/* conclave_statua.c - vide conclave_statua.h */

#include "conclave_statua.h"
#include "conclave_forma.h"
#include "conclave_supellex.h"
#include "conclave_tinctae.h"
#include "statua_structor.h"
#include <math.h>
#include <string.h>

#define PI                3.1415927f

#define TEGULA_LAPIDIS    3.0f
#define TEGULA_LIGNI      1.6f
#define TEGULA_TECTORII   7.0f

#define PARIES_SECTUS           0.36f      /* parietis secti */
#define CRASSITUDO        0.4f
#define FACIES_SECTA      0.03f
#define SOLUM_CRASSUM     0.5f
#define PES_PARIETUM      -0.02f     /* ubi crepido soli desinit */

enumeratio {
    FONS_NULLUS = 0,
    FONS_LAPIS,
    FONS_LIGNUM,
    FONS_TECTORIUM,
    FONTIUM
};

nomen structura {
    s32 fons;
    f32 color[III];
} Tinctura;

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)CONCLAVE_UNITAS;
}


/* ==================================================
 * Corpus conclavis
 * ================================================== */

/* lateres pavimenti: quisque colore suo, iuncturis obscuris */
interior vacuum
_lateres (
    constans ConclaveForma* f,
                       f32  t0,
                       f32  t1,
                       f32  d0,
                       f32  d1,
                       f32  y,
                       i32  index)
{
    s32 columnae  = (s32)((t1 - t0) / 0.5f + 0.5f);
    s32 ordines   = (s32)((d1 - d0) / 0.5f + 0.5f);
    s32 i;
    s32 j;

    conclave_capsa(f, TINCTA_ATRUM, t0, t1, y - 0.1f, y - 0.012f, d0,
        d1);
    per (j = ZEPHYRUM; j < ordines; j++)
    {
        per (i = ZEPHYRUM; i < columnae; i++)
        {
            f32 a = t0 + (t1 - t0) * (f32)i / (f32)columnae;
            f32 b = t0 + (t1 - t0) * (f32)(i + I) / (f32)columnae;
            f32 u = d0 + (d1 - d0) * (f32)j / (f32)ordines;
            f32 v = d0 + (d1 - d0) * (f32)(j + I) / (f32)ordines;
            i32 q = index + (i32)(j * XL + i);
            f32 h = y - 0.008f * conclave_fors(f, q + 5000u);
            s32 c = TINCTA_LATER + (s32)(conclave_fors(f, q) * 3.99f);
            StereometriaVector intus = conclave_ad(f, (a + b) * 0.5f, h
                - 1.0f, (u + v) * 0.5f);

            conclave_quadrangulum(f, c, conclave_ad(f, a + 0.012f, h, u
                + 0.012f), conclave_ad(f, b - 0.012f, h, u + 0.012f),
                conclave_ad(f, b - 0.012f, h, v - 0.012f),
                conclave_ad(f, a + 0.012f, h, v - 0.012f), intus);
        }
    }
}

/* zona ima obscurior parietis, a manibus et pedibus trita */
interior vacuum
_zonam (
    constans ConclaveForma* f,
                       f32  t0,
                       f32  t1,
                       f32  y0,
                       f32  y1,
                       f32  d)
{
    conclave_capsa(f, TINCTA_CALX_INFERIOR, t0, t1, y0 + 0.14f, y1, d,
        d + 0.02f);
    conclave_capsa(f, TINCTA_LAPIS, t0, t1, y0, y0 + 0.14f, d, d
        + 0.05f);
}

interior vacuum
_ianuam (
    constans ConclaveForma* f,
         constans Conclave* c,
                       f32  summum)
{
    f32 x     = _f(c->petitio.ianua.x);
    f32 semi  = _f(c->petitio.ianua.semi);
    f32 alta  = _f(c->petitio.ianua.summum);
    s32 k;

    /* limen lapideum extra parietem prominet: exitus legitur */
    conclave_capsa(f, TINCTA_LAPIS_CLARUS, x - semi - 0.16f, x + semi
        + 0.16f, -0.3f, 0.03f, -0.1f, CRASSITUDO + 0.5f);
    per (k = -I; k <= I; k += II)
    {
        /* postis ultra finem parietis in vanum prominet */
        f32 t = x + (f32)k * (semi + 0.05f);

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.07f, t + 0.07f,
            0.0f, alta < summum ? alta : summum + 0.1f, -0.05f,
            CRASSITUDO + 0.03f);
    }
    si (alta < summum)
    {
        conclave_capsa(f, TINCTA_LIGNUM_VETUS, x - semi - 0.14f, x
            + semi + 0.14f, alta, alta + 0.16f, -0.05f, CRASSITUDO
            + 0.03f);
    }
}

/* trabes tecti: ad parietem visum adhuc in foraminibus haerent */
interior vacuum
_trabes (
    constans ConclaveForma* f,
         constans Conclave* c,
                       f32  alta)
{
    f32 lata   = _f(c->petitio.latitudo);
    f32 longa  = _f(c->petitio.profunditas);
    f32 t      = c->latus < ZEPHYRUM ? 0.0f : lata;
    f32 u      = c->latus < ZEPHYRUM ? 0.55f : lata - 0.55f;
    s32 n      = (s32)(longa / 1.6f);
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        f32 d = -longa * ((f32)k + 0.5f) / (f32)n;

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t < u ? t : u, t < u ? u
            : t, alta - 0.42f, alta - 0.14f, d - 0.13f, d + 0.13f);
    }
}

interior vacuum
_corpus (
    constans ConclaveForma* f,
         constans Conclave* c)
{
    constans ConclavePetitio* p          = &c->petitio;
                         f32  lata       = _f(p->latitudo);
                         f32  longa      = _f(p->profunditas);
                         f32  alta       = _f(p->altitudo);
                         f32  margo      = _f(c->suggestus_z);
                         f32  suggestus  = _f(c->suggestus_y);
                         b32  obliquus  = p->oculus
                             == CONCLAVE_OCULUS_OBLIQUUS;
                         b32 laevus     = c->latus < ZEPHYRUM;
             ConclaveForamen foramina[CONCLAVE_APERTURAE_MAXIMAE + II];
             ConclaveForamen q;
                         s32 n = ZEPHYRUM;
                         f32 w = CRASSITUDO;
                         f32 summum =
                             obliquus ? PARIES_SECTUS : alta;
                         f32 visus_0   = laevus ? -w : lata;
                         f32 visus_1   = laevus ? 0.0f : lata + w;
                         f32 sectus_0  = laevus ? lata : -w;
                         f32 sectus_1  = laevus ? lata + w : 0.0f;
                         s32 k;
                         s32 j;

    /* aperturae parietis ianuae, ordine */
    per (k = -II; k < p->fenestrarum; k++)
    {
        constans ConclaveApertura* a = k == -II ? &p->ianua : k == -I
            ? &p->taberna : &p->fenestrae[k];

        si (a->semi <= ZEPHYRUM)
        {
            perge;
        }
        q.t0 = _f(a->x - a->semi);
        q.t1 = _f(a->x + a->semi);
        q.y0 = _f(a->imum);
        q.y1 = _f(a->summum);
        per (j = n; j > ZEPHYRUM && foramina[j - I].t0 > q.t0; j--)
        {
            foramina[j] = foramina[j - I];
        }
        foramina[j] = q;
        n++;
    }
    /* solum, cum crassitudine: in nigro pendet */
    conclave_capsa(f, TINCTA_LAPIS_OBSCURUS, -w, lata + w,
        -SOLUM_CRASSUM, PES_PARIETUM, -longa - w, w);
    _lateres(f, 0.0f, lata, margo, 0.0f, 0.0f, ZEPHYRUM);
    /* suggestus: rupes, tabulato ligneo */
    conclave_capsa(f, TINCTA_LAPIS_OBSCURUS, 0.0f, lata, 0.0f, suggestus
        - 0.06f, -longa, margo);
    per (k = ZEPHYRUM; k < XXII; k++)
    {
        f32 a = lata * (f32)k / 22.0f;

        conclave_capsa(f, k & I ? TINCTA_LIGNUM : TINCTA_LIGNUM_VETUS, a
            + 0.008f, a + lata / 22.0f - 0.008f, suggestus - 0.06f,
            suggestus
            - 0.006f * conclave_fors(f, 9000u + (i32)k), -longa, margo
            + 0.05f);
    }
    per (k = ZEPHYRUM; k < c->graduum - I; k++)
    {
        f32 y  = suggestus * (f32)(k + I) / (f32)c->graduum;
        f32 z  = _f(c->scalae_z) - (_f(c->scalae_z) - margo) * (f32)k
            / (f32)(c->graduum - I);
        f32 x = _f(c->scalae_x);
        f32 s = _f(c->scalae_semi);

        conclave_capsa(f, TINCTA_LAPIS, x - s, x + s, 0.0f, y - 0.05f,
            margo, z);
        conclave_capsa(f, TINCTA_LAPIS_CLARUS, x - s - 0.03f, x + s
            + 0.03f, y - 0.05f, y, margo, z + 0.04f);
    }
    /* parietes: fundus et lateralis visus integri */
    conclave_capsa(f, TINCTA_CALX, -w, lata + w, PES_PARIETUM, alta,
        -longa - w, -longa);
    conclave_capsa(f, TINCTA_CALX, visus_0, visus_1, PES_PARIETUM, alta,
        -longa, w);
    conclave_capsa(f, TINCTA_ATRUM, -w, lata + w, alta, alta
        + FACIES_SECTA, -longa - w, -longa);
    conclave_capsa(f, TINCTA_ATRUM, visus_0, visus_1, alta, alta
        + FACIES_SECTA, -longa, w);
    _zonam(f, 0.0f, lata, suggestus, suggestus + 0.95f, -longa);
    {
        /* idem in pariete laterali: axes versi */
        ConclaveForma g = conclave_forma(f->s, f->materia, laevus ? 0.0f
            : lata, 0.0f, 0.0f, laevus ? I : III, f->semen);
        f32 a = laevus ? -margo : margo;
        f32 b = laevus ? longa : -longa;

        /* t = -z si ad +x spectat, z si ad -x */
        _zonam(&g, laevus ? 0.0f : a, laevus ? a : 0.0f, 0.0f, 1.05f,
            0.0f);
        _zonam(&g, laevus ? a : b, laevus ? b : a, suggestus, suggestus
            + 0.95f,
            0.0f);
    }
    /* paries sectus et paries ianuae */
    conclave_paries(f, TINCTA_CALX, 0.0f, lata, summum, 0.0f, w,
        foramina, n);
    conclave_capsa(f, TINCTA_CALX, sectus_0, sectus_1, 0.0f, obliquus
        ? suggestus + PARIES_SECTUS : alta, -longa, margo);
    conclave_capsa(f, TINCTA_CALX, sectus_0, sectus_1, 0.0f, summum,
        margo, w);
    si (obliquus)
    {
        per (k = ZEPHYRUM; k <= n; k++)
        {
            f32 a = k ? foramina[k - I].t1 : 0.0f;
            f32 b = k < n ? foramina[k].t0 : lata;

            conclave_capsa(f, TINCTA_ATRUM, a, b, PARIES_SECTUS,
                PARIES_SECTUS
                + FACIES_SECTA, 0.0f, w);
            si (k < n && foramina[k].y0 >= PARIES_SECTUS)
            {
                conclave_capsa(f, TINCTA_ATRUM, foramina[k].t0,
                    foramina[k].t1, PARIES_SECTUS, PARIES_SECTUS
                        + FACIES_SECTA,
                    0.0f, w);
            }
        }
        conclave_capsa(f, TINCTA_ATRUM, sectus_0, sectus_1,
            PARIES_SECTUS,
            PARIES_SECTUS + FACIES_SECTA, margo, w);
        conclave_capsa(f, TINCTA_ATRUM, sectus_0, sectus_1, suggestus
            + PARIES_SECTUS, suggestus + PARIES_SECTUS + FACIES_SECTA,
            -longa,
            margo);
        /* CORTEX: parietes integri et tectum, soli soli noti */
        conclave_paries(f, TINCTA_CORTEX_UMBRAE, -w, lata + w, alta,
            0.0f, w, foramina, n);
        conclave_capsa(f, TINCTA_CORTEX_UMBRAE, sectus_0, sectus_1,
            0.0f, alta, -longa, w);
        conclave_capsa(f, TINCTA_CORTEX_UMBRAE, -w, lata + w, alta
            + 0.05f, alta + 0.3f, -longa - w, w);
    }
    alioquin
    {
        conclave_capsa(f, TINCTA_LIGNUM_VETUS, -w, lata + w, alta, alta
            + 0.2f, -longa - w, w);
    }
    _ianuam(f, c, summum);
    _trabes(f, c, alta);
}


/* ==================================================
 * Res
 * ================================================== */

interior vacuum
_furnus (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  tectum)
{
                   f32 focus    = 0.95f;
                   f32 os       = 0.52f;
                   f32 imposta  = 1.22f;
                   f32 summum   = 2.05f;
    StereometriaVector intus    = conclave_ad(f, 0.0f, 1.4f, -9.0f);
                   s32 k;

    conclave_capsa(f, TINCTA_LAPIS, -semi, semi, 0.0f, focus - 0.12f,
        -prof, prof);
    conclave_capsa(f, TINCTA_ATRUM, -0.5f, 0.5f, 0.08f, 0.62f, prof
        - 0.2f, prof + 0.004f);
    per (k = ZEPHYRUM; k < VII; k++)
    {
        f32 t = k < IV ? -0.36f + 0.24f * (f32)k : -0.24f + 0.24f
            * (f32)(k - IV);
        f32 y = k < IV ? 0.19f : 0.39f;

        conclave_tubus(f, TINCTA_CORTEX, t, y, prof - 0.5f, 0.105f, t,
            y, prof + 0.03f, 0.105f, VIII, FALSUM);
        conclave_tubus(f, TINCTA_SECTUM, t, y, prof, 0.1f, t, y, prof
            + 0.034f, 0.095f, VIII, VERUM);
    }
    conclave_capsa(f, TINCTA_LAPIS_CLARUS, -semi - 0.04f, semi + 0.04f,
        focus - 0.12f, focus, -prof, prof + 0.1f);
    /* frons circa os */
    conclave_capsa(f, TINCTA_CALX, -semi, -os, focus, summum, -prof,
        prof);
    conclave_capsa(f, TINCTA_CALX, os, semi, focus, summum, -prof,
        prof);
    conclave_capsa(f, TINCTA_FULIGO, -os, os, focus, summum, -prof,
        -prof + 0.4f);
    per (k = ZEPHYRUM; k < X; k++)
    {
        f32 a   = PI * (f32)k / 10.0f;
        f32 b   = PI * (f32)(k + I) / 10.0f;
        f32 t0  = -os * (f32)cos((f64)a);
        f32 t1  = -os * (f32)cos((f64)b);
        f32 y0  = imposta + os * 0.85f * (f32)sin((f64)a);
        f32 y1  = imposta + os * 0.85f * (f32)sin((f64)b);
        f32 q   = 0.2f;
        f32 r   = os + q;
        s32 c   = TINCTA_LATER + (k + (k >> I)) % IV;
        StereometriaVector medium = conclave_ad(f, (t0 + t1) * 0.5f
            * (r / os), imposta + 0.4f, prof - 0.4f);

        conclave_quadrangulum(f, TINCTA_CALX, conclave_ad(f, t0, y0,
            prof), conclave_ad(f, t1, y1, prof), conclave_ad(f, t1,
            summum, prof), conclave_ad(f, t0, summum, prof), intus);
        /* camera intus */
        conclave_quadrangulum(f, TINCTA_FULIGO, conclave_ad(f, t0
            * 0.98f, y0, prof), conclave_ad(f, t1 * 0.98f, y1, prof),
            conclave_ad(f, t1 * 0.98f, y1, -prof + 0.4f), conclave_ad(f,
            t0 * 0.98f, y0, -prof + 0.4f),
            conclave_ad(f, (t0 + t1) * 0.6f, y0 + 3.0f, 0.0f));
        /* cunei lateris */
        conclave_quadrangulum(f, c, conclave_ad(f, -os * (f32)cos((f64)
            (a + 0.02f)), imposta + os * 0.85f * (f32)sin((f64)(a
            + 0.02f)), prof + 0.05f), conclave_ad(f, -os * (f32)cos(
            (f64)(b - 0.02f)), imposta + os * 0.85f * (f32)sin((f64)(b
            - 0.02f)), prof + 0.05f), conclave_ad(f, -r * (f32)cos((f64)
            (b - 0.02f)), imposta + (os * 0.85f + q) * (f32)sin((f64)(b
            - 0.02f)), prof + 0.05f), conclave_ad(f, -r * (f32)cos((f64)
            (a + 0.02f)), imposta + (os * 0.85f + q) * (f32)sin((f64)(a
            + 0.02f)), prof + 0.05f), medium);
    }
    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * (os + 0.1f);

        conclave_capsa(f, TINCTA_LATER + I, t - 0.1f, t + 0.1f, focus,
            imposta - 0.01f, prof, prof + 0.05f);
        /* genae cavi */
        conclave_quadrangulum(f, TINCTA_FULIGO, conclave_ad(f, (f32)k
            * os * 0.98f, focus, prof), conclave_ad(f, (f32)k * os
            * 0.98f, imposta, prof), conclave_ad(f, (f32)k * os
            * 0.98f, imposta, -prof + 0.4f), conclave_ad(f, (f32)k * os
            * 0.98f, focus, -prof + 0.4f), conclave_ad(f, (f32)k
            * 3.0f, 1.0f, 0.0f));
    }
    /* fuligo supra os */
    conclave_quadrangulum(f, TINCTA_FULIGO, conclave_ad(f, -0.3f,
        imposta + 0.64f, prof + 0.006f), conclave_ad(f, 0.3f, imposta
        + 0.64f, prof + 0.006f), conclave_ad(f, 0.18f, summum, prof
        + 0.006f), conclave_ad(f, -0.24f, summum, prof + 0.006f),
        intus);
    /* tholus et fumarium */
    conclave_truncus(f, TINCTA_CALX, -semi, semi, summum, summum
        + 0.24f, -prof, prof, 0.22f);
    conclave_truncus(f, TINCTA_CALX, -semi + 0.22f, semi - 0.22f, summum
        + 0.24f, summum + 0.42f, -prof + 0.22f, prof - 0.22f, 0.32f);
    conclave_capsa(f, TINCTA_CALX, -0.42f, 0.42f, summum, tectum, -prof
        - 0.05f, -prof + 0.7f);
    conclave_capsa(f, TINCTA_ATRUM, -0.42f, 0.42f, tectum, tectum
        + FACIES_SECTA, -prof - 0.05f, -prof + 0.7f);
}

/* flamma, prunae: statua ignis */
interior vacuum
_flammae (
    constans ConclaveForma* f,
                       f32  prof)
{
    s32 k;

    per (k = ZEPHYRUM; k < XIV; k++)
    {
        f32 t = -0.38f + 0.76f * conclave_fors(f, 300u + (i32)k);
        f32 d = -prof + 0.8f + 1.0f * conclave_fors(f, 330u + (i32)k);

        conclave_gleba(f, TINCTA_FLAMMA + II, t, 1.0f, d, 0.1f, 0.06f,
            0.1f, 0.5f, f->semen + (i32)k);
    }
    per (k = ZEPHYRUM; k < V; k++)
    {
        f32 t = -0.28f + 0.14f * (f32)k;
        f32 h = 0.36f + 0.26f * conclave_fors(f, 360u + (i32)k);
        f32 d = -prof + 1.0f + 0.3f * (f32)(k & I);

        conclave_tubus(f, TINCTA_FLAMMA + (k & I), t, 0.97f, d, 0.1f, t
            + 0.05f, 0.97f + h, d, 0.0f, VI, FALSUM);
    }
}

interior vacuum
_panis (
    constans ConclaveForma* f,
                       f32  t,
                       f32  y,
                       f32  d,
                       i32  q)
{
    s32 c = TINCTA_PANIS + (s32)(conclave_fors(f, q) * 2.99f);

    si (conclave_fors(f, q + I) < 0.6f)
    {
        conclave_gleba(f, c, t, y + 0.075f, d, 0.13f, 0.09f, 0.13f,
            0.12f, f->semen + q);
    }
    alioquin
    {
        conclave_gleba(f, c, t, y + 0.06f, d, 0.09f, 0.075f, 0.17f,
            0.1f, f->semen + q);
    }
}

interior vacuum
_crura (
    constans ConclaveForma* f,
                       s32  color,
                       f32  semi,
                       f32  prof,
                       f32  alta,
                       f32  r)
{
    s32 k;

    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 t = (k & I ? 1.0f : -1.0f) * (semi - r);
        f32 d = (k & II ? 1.0f : -1.0f) * (prof - r);

        conclave_capsa(f, color, t - r, t + r, 0.0f, alta, d - r, d
            + r);
    }
}

interior vacuum
_mensa (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    _crura(f, TINCTA_LIGNUM_VETUS, semi - 0.12f, prof - 0.06f, alta
        - 0.1f, 0.06f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi + 0.16f, semi - 0.16f,
        alta - 0.24f, alta - 0.1f, -prof + 0.08f, prof - 0.08f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi + 0.16f, semi - 0.16f,
        0.2f, 0.27f, -0.05f, 0.05f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 a = -prof + 2.0f * prof * (f32)k / 4.0f;

        conclave_capsa(f, k & I ? TINCTA_LIGNUM : TINCTA_SECTUM, -semi,
            semi, alta - 0.1f, alta, a + 0.004f, a + prof * 0.5f
            - 0.004f);
    }
    /* farina, massa, panes informes */
    conclave_discus(f, TINCTA_FARINA, -0.25f, alta + 0.004f, 0.02f,
        0.62f, 0.4f, 0.45f, 100u);
    conclave_discus(f, TINCTA_FARINA, 0.42f, alta + 0.003f, -0.08f,
        0.3f, 0.24f, 0.5f, 120u);
    conclave_gleba(f, TINCTA_MASSA, -0.42f, alta + 0.09f, 0.04f, 0.27f,
        0.14f, 0.2f, 0.14f, f->semen);
    per (k = ZEPHYRUM; k < V; k++)
    {
        conclave_gleba(f, TINCTA_MASSA, 0.02f + 0.21f * (f32)(k % III),
            alta + 0.05f, -0.24f + 0.24f * (f32)(k / III), 0.09f, 0.07f,
            0.09f, 0.12f, f->semen + (i32)k);
    }
    /* cylindrus, patera farinae */
    conclave_tubus(f, TINCTA_LIGNUM, -0.5f, alta + 0.05f, 0.36f, 0.05f,
        0.02f, alta + 0.05f, 0.42f, 0.05f, VIII, VERUM);
    conclave_tubus(f, TINCTA_FICTILE, 0.62f, alta, 0.2f, 0.1f, 0.62f,
        alta + 0.14f, 0.2f, 0.19f, XII, FALSUM);
    conclave_discus(f, TINCTA_FARINA, 0.62f, alta + 0.11f, 0.2f, 0.17f,
        0.17f, 0.0f, ZEPHYRUM);
}

/* lucerna olearia: fictilis; flamma in statua lucernarum */
interior vacuum
_lucerna (
    constans ConclaveForma* f,
                       f32  t,
                       f32  y,
                       f32  d)
{
    conclave_tubus(f, TINCTA_FERRUM, t, y, d, 0.1f, t, y + 0.03f, d,
        0.08f, X, VERUM);
    conclave_tubus(f, TINCTA_FERRUM, t, y + 0.03f, d, 0.018f, t, y
        + 0.26f, d, 0.018f, VI, FALSUM);
    conclave_tubus(f, TINCTA_CERA, t, y + 0.2f, d, 0.035f, t, y + 0.36f,
        d, 0.032f, VIII, VERUM);
}

interior vacuum
_flammula (
    constans ConclaveForma* f,
                       f32  t,
                       f32  y,
                       f32  d)
{
    conclave_gleba(f, TINCTA_FLAMMA, t, y + 0.07f, d, 0.03f, 0.075f,
        0.03f, 0.0f, I);
}

interior vacuum
_alveus (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    f32 a = alta - 0.3f;

    _crura(f, TINCTA_LIGNUM_VETUS, semi - 0.1f, prof - 0.03f, a - 0.04f,
        0.05f);
    conclave_capsa(f, TINCTA_LIGNUM, -semi, semi, a - 0.04f, a, -prof,
        prof);
    conclave_capsa(f, TINCTA_LIGNUM, -semi + 0.05f, semi - 0.05f, a,
        alta, -prof, -prof + 0.05f);
    conclave_capsa(f, TINCTA_LIGNUM, -semi + 0.05f, semi - 0.05f, a,
        alta, prof - 0.05f, prof);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, -semi + 0.05f, a,
        alta, -prof, prof);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, semi - 0.05f, semi, a, alta,
        -prof, prof);
    conclave_gleba(f, TINCTA_MASSA, -0.2f, a + 0.1f, 0.0f, semi * 0.62f,
        0.2f, prof * 0.78f, 0.08f, f->semen);
    /* linteum super massam */
    conclave_capsa(f, TINCTA_LINUM, semi * 0.35f, semi * 0.8f, alta,
        alta + 0.012f, -prof - 0.02f, prof + 0.02f);
    conclave_capsa(f, TINCTA_LINUM, semi * 0.35f, semi * 0.8f, alta
        - 0.22f, alta + 0.012f, prof + 0.004f, prof + 0.02f);
}

interior vacuum
_taberna (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi + 0.05f, semi - 0.05f,
        0.0f, alta - 0.08f, -prof, prof - 0.06f);
    conclave_capsa(f, TINCTA_SECTUM, -semi, semi, alta - 0.08f, alta,
        -prof - 0.4f, prof);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _panis(f, -semi + 0.22f + (2.0f * semi - 0.44f) * (f32)k / 3.0f,
            alta, -0.02f + 0.06f * conclave_fors(f, 40u + (i32)k), 50u
            + (i32)k * III);
    }
    /* statera parva */
    conclave_tubus(f, TINCTA_AES_RUBRUM, semi - 0.3f, alta, -0.3f,
        0.07f,
        semi - 0.3f, alta + 0.05f, -0.3f, 0.12f, X, VERUM);
}

interior vacuum
_plutei (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;
    s32 j;

    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * (semi - 0.03f);

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.03f, t + 0.03f,
            0.0f, alta, -prof, prof);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 y = 0.22f + (alta - 0.3f) * (f32)k / 3.0f;
        s32 n = (s32)(semi * 2.0f / 0.3f);

        conclave_capsa(f, TINCTA_LIGNUM, -semi + 0.06f, semi - 0.06f, y,
            y + 0.045f, -prof, prof + 0.02f);
        per (j = ZEPHYRUM; j < n; j++)
        {
            i32 q = 60u + (i32)(k * XVI + j) * III;
            f32 t = -semi + 0.2f + (2.0f * semi - 0.4f) * ((f32)j
                + 0.5f) / (f32)n;

            si (k == ZEPHYRUM)
            {
                si ((j & I) == ZEPHYRUM)
                {
                    conclave_tubus(f, TINCTA_FICTILE, t, y + 0.045f,
                        0.0f, 0.1f, t, y + 0.25f, 0.0f, 0.14f, X,
                        FALSUM);
                    conclave_tubus(f, TINCTA_FICTILE, t, y + 0.25f,
                        0.0f, 0.14f, t, y + 0.36f, 0.0f, 0.07f, X,
                        VERUM);
                }
                perge;
            }
            si (conclave_fors(f, q + II) < 0.86f)
            {
                _panis(f, t, y + 0.045f, 0.02f, q);
            }
        }
    }
}

interior vacuum
_saccus (
    constans ConclaveForma* f,
                       f32  t,
                       f32  d,
                       f32  alta,
                       i32  q,
                       b32  apertus)
{
    s32 c = TINCTA_SACCUS + (conclave_fors(f, q) < 0.5f ? ZEPHYRUM : I);
    f32 n = (conclave_fors(f, q + I) - 0.5f) * 0.1f;

    conclave_tubus(f, c, t, 0.0f, d, 0.22f, t, alta * 0.3f, d, 0.27f, X,
        FALSUM);
    conclave_tubus(f, c, t, alta * 0.3f, d, 0.27f, t + n, alta * 0.75f,
        d, 0.23f, X, FALSUM);
    si (apertus)
    {
        conclave_tubus(f, c, t + n, alta * 0.75f, d, 0.23f, t + n, alta
            * 0.86f, d, 0.26f, X, FALSUM);
        conclave_discus(f, TINCTA_FARINA, t + n, alta * 0.8f, d, 0.24f,
            0.24f, 0.0f, ZEPHYRUM);
        conclave_gleba(f, TINCTA_FARINA, t + n, alta * 0.8f, d, 0.17f,
            0.08f, 0.17f, 0.2f, q);
        redde;
    }
    conclave_tubus(f, c, t + n, alta * 0.75f, d, 0.23f, t + n, alta
        * 0.9f, d, 0.06f, X, FALSUM);
    conclave_tubus(f, TINCTA_FUNIS, t + n, alta * 0.88f, d, 0.075f, t
        + n, alta * 0.92f, d, 0.075f, VIII, FALSUM);
    conclave_tubus(f, c, t + n, alta * 0.91f, d, 0.06f, t + n, alta, d,
        0.12f, VIII, VERUM);
}

interior vacuum
_dolium (
    constans ConclaveForma* f,
                       f32  alta)
{
    conclave_tubus(f, TINCTA_LIGNUM, 0.0f, 0.0f, 0.0f, 0.27f, 0.0f, alta
        * 0.5f, 0.0f, 0.335f, XIV, FALSUM);
    conclave_tubus(f, TINCTA_LIGNUM, 0.0f, alta * 0.5f, 0.0f, 0.335f,
        0.0f, alta, 0.0f, 0.28f, XIV, FALSUM);
    conclave_tubus(f, TINCTA_FERRUM, 0.0f, alta * 0.2f, 0.0f, 0.305f,
        0.0f, alta * 0.27f, 0.0f, 0.316f, XIV, FALSUM);
    conclave_tubus(f, TINCTA_FERRUM, 0.0f, alta * 0.76f, 0.0f, 0.316f,
        0.0f, alta * 0.83f, 0.0f, 0.305f, XIV, FALSUM);
    conclave_discus(f, TINCTA_AQUA, 0.0f, alta - 0.08f, 0.0f, 0.285f,
        0.285f, 0.0f, ZEPHYRUM);
}

interior vacuum
_ligna (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof)
{
    s32 ordo;
    s32 k;

    per (ordo = ZEPHYRUM; ordo < V; ordo++)
    {
        s32 n = IV - (ordo & I);

        per (k = ZEPHYRUM; k < n; k++)
        {
            i32 q = (i32)(ordo * X + k);
            f32 r = 0.115f + 0.02f * conclave_fors(f, q + XX);
            f32 t = ((f32)k - (f32)(n - I) * 0.5f) * 0.25f;
            f32 y = 0.12f + 0.215f * (f32)ordo;
            f32 d = prof - 0.08f * conclave_fors(f, q + LX);

            conclave_tubus(f, TINCTA_CORTEX, t, y, -prof, r, t, y, d, r,
                VIII, FALSUM);
            conclave_tubus(f, TINCTA_SECTUM, t, y, d - 0.02f, r * 0.97f,
                t, y, d + 0.004f, r * 0.93f, VIII, VERUM);
        }
    }
    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * (semi - 0.03f);

        conclave_capsa(f, TINCTA_LIGNUM_VETUS, t - 0.03f, t + 0.03f,
            0.0f, 1.2f, prof - 0.16f, prof - 0.08f);
    }
}

/* caput lecti a tergo (d negativum) */
interior vacuum
_lectus (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof)
{
    s32 k;

    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 0.0f, 1.05f,
        -prof, -prof + 0.08f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 0.0f, 0.6f, prof
        - 0.07f, prof);
    conclave_capsa(f, TINCTA_LIGNUM, -semi, -semi + 0.05f, 0.18f, 0.36f,
        -prof + 0.08f, prof - 0.07f);
    conclave_capsa(f, TINCTA_LIGNUM, semi - 0.05f, semi, 0.18f, 0.36f,
        -prof + 0.08f, prof - 0.07f);
    conclave_truncus(f, TINCTA_LINUM, -semi + 0.05f, semi - 0.05f,
        0.28f, 0.52f, -prof + 0.08f, prof - 0.08f, 0.04f);
    conclave_gleba(f, TINCTA_LINUM, 0.0f, 0.58f, -prof + 0.34f, semi
        * 0.68f, 0.12f, 0.2f, 0.08f, f->semen);
    /* stragulum virgatum, ora pendente */
    per (k = ZEPHYRUM; k < VII; k++)
    {
        /* finis in tabula pedum latet */
        f32 longa  = 2.0f * prof - 0.77f;
        f32 a      = -prof + 0.72f + longa * (f32)k / 7.0f;
        f32 b      = -prof + 0.72f + longa * (f32)(k + I) / 7.0f;

        conclave_truncus(f, TINCTA_LANA + (k % III == I ? I : k == V
            ? II : ZEPHYRUM), -semi - 0.02f, semi + 0.02f, 0.26f, 0.57f,
            a, b, 0.0f);
    }
}

interior vacuum
_arca (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof,
                       f32  alta)
{
    s32 k;

    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 0.0f, alta
        - 0.07f, -prof, prof);
    conclave_capsa(f, TINCTA_LIGNUM, -semi - 0.02f, semi + 0.02f, alta
        - 0.07f, alta, -prof, prof + 0.02f);
    per (k = -I; k <= I; k += II)
    {
        f32 t = (f32)k * semi * 0.6f;

        conclave_capsa(f, TINCTA_FERRUM, t - 0.03f, t + 0.03f, 0.0f,
            alta + 0.006f, prof - 0.02f, prof + 0.028f);
    }
    conclave_capsa(f, TINCTA_FERRUM, -0.05f, 0.05f, alta - 0.2f, alta
        - 0.08f, prof, prof + 0.03f);
}

interior vacuum
_scamnum (
    constans ConclaveForma* f,
                       f32  alta)
{
    s32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        f32 a = PI * 2.0f * ((f32)k + 0.3f) / 3.0f;
        f32 c = (f32)cos((f64)a);
        f32 s = (f32)sin((f64)a);

        conclave_tubus(f, TINCTA_LIGNUM_VETUS, 0.17f * c, 0.0f, 0.17f
            * s, 0.03f, 0.1f * c, alta - 0.04f, 0.1f * s, 0.03f, VI,
            FALSUM);
    }
    conclave_tubus(f, TINCTA_LIGNUM, 0.0f, alta - 0.06f, 0.0f, 0.18f,
        0.0f, alta, 0.0f, 0.18f, XII, VERUM);
}

/* crux cum corpore; infra eam lucerna rubra in bracchio */
interior vacuum
_crux (
    constans ConclaveForma* f)
{
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -0.035f, 0.035f, 0.05f,
        0.78f, 0.0f, 0.045f);
    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -0.23f, 0.23f, 0.52f, 0.59f,
        0.0f, 0.045f);
    conclave_tubus(f, TINCTA_CORPUS, -0.19f, 0.57f, 0.06f, 0.014f, 0.0f,
        0.5f, 0.07f, 0.018f, V, FALSUM);
    conclave_tubus(f, TINCTA_CORPUS, 0.19f, 0.57f, 0.06f, 0.014f, 0.0f,
        0.5f, 0.07f, 0.018f, V, FALSUM);
    conclave_tubus(f, TINCTA_CORPUS, 0.0f, 0.52f, 0.07f, 0.034f, 0.0f,
        0.33f, 0.07f, 0.026f, VI, FALSUM);
    conclave_tubus(f, TINCTA_CORPUS, 0.0f, 0.34f, 0.07f, 0.028f, 0.0f,
        0.12f, 0.06f, 0.014f, VI, FALSUM);
    conclave_gleba(f, TINCTA_CORPUS, 0.0f, 0.57f, 0.08f, 0.032f, 0.04f,
        0.032f, 0.0f, I);
    conclave_tubus(f, TINCTA_FERRUM, 0.0f, -0.16f, 0.0f, 0.012f, 0.0f,
        -0.16f, 0.18f, 0.012f, V, FALSUM);
    conclave_tubus(f, TINCTA_AES_RUBRUM, 0.0f, -0.18f, 0.18f, 0.03f,
        0.0f,
        -0.1f, 0.18f, 0.055f, X, FALSUM);
}

interior vacuum
_ollae (
    constans ConclaveForma* f,
                       f32  semi)
{
    s32 k;

    conclave_capsa(f, TINCTA_LIGNUM_VETUS, -semi, semi, 0.56f, 0.64f,
        0.0f, 0.06f);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        f32 t = -semi + 0.2f + (2.0f * semi - 0.4f) * (f32)k / 3.0f;
        f32 r = 0.17f - 0.025f * (f32)k;
        s32 c = k & I ? TINCTA_FERRUM : TINCTA_AES_RUBRUM;

        conclave_tubus(f, c, t, 0.58f, 0.09f, 0.014f, t, 0.32f, 0.07f,
            0.014f, V, FALSUM);
        conclave_tubus(f, c, t, 0.32f - r, 0.03f, r, t, 0.32f - r,
            0.11f, r * 0.9f, XIV, VERUM);
    }
}

interior vacuum
_allium (
    constans ConclaveForma* f)
{
    s32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        f32 t = -0.14f + 0.28f * (f32)k;
        s32 j;

        conclave_tubus(f, TINCTA_FUNIS, t, 1.0f, 0.03f, 0.014f, t, 0.1f,
            0.07f, 0.014f, V, FALSUM);
        per (j = ZEPHYRUM; j < IX; j++)
        {
            conclave_gleba(f, k ? TINCTA_LATER : TINCTA_ALLIUM, t + (j
                & I ? 0.05f : -0.05f), 0.12f + 0.075f * (f32)j, 0.09f,
                0.055f, 0.05f, 0.055f, 0.1f, f->semen + (i32)j);
        }
    }
}

interior vacuum
_pala (
    constans ConclaveForma* f)
{
    conclave_tubus(f, TINCTA_LIGNUM, 0.0f, 0.0f, 0.24f, 0.028f, 0.0f,
        2.0f, -0.08f, 0.024f, VI, VERUM);
    conclave_capsa(f, TINCTA_SECTUM, -0.2f, 0.2f, 2.0f, 2.55f, -0.13f,
        -0.1f);
}

interior vacuum
_scopae (
    constans ConclaveForma* f)
{
    conclave_tubus(f, TINCTA_LIGNUM, 0.0f, 0.3f, 0.1f, 0.022f, 0.0f,
        1.5f, -0.12f, 0.022f, VI, VERUM);
    conclave_tubus(f, TINCTA_FUNIS, 0.0f, 0.36f, 0.09f, 0.05f, 0.0f,
        0.0f, 0.14f, 0.15f, VIII, FALSUM);
}

interior vacuum
_tapete (
    constans ConclaveForma* f,
                       f32  semi,
                       f32  prof)
{
    conclave_capsa(f, TINCTA_LANA, -semi, semi, 0.0f, 0.02f, -prof,
        prof);
    conclave_capsa(f, TINCTA_LANA + I, -semi + 0.1f, semi - 0.1f, 0.0f,
        0.028f, -prof + 0.08f, prof - 0.08f);
    conclave_capsa(f, TINCTA_LANA + II, -semi + 0.22f, semi - 0.22f,
        0.0f, 0.036f, -prof + 0.18f, prof - 0.18f);
}

interior vacuum
_corbis (
    constans ConclaveForma* f,
                       f32  alta)
{
    s32 k;

    conclave_tubus(f, TINCTA_FUNIS, 0.0f, 0.0f, 0.0f, 0.18f, 0.0f, alta,
        0.0f, 0.24f, XII, FALSUM);
    conclave_tubus(f, TINCTA_SECTUM, 0.0f, alta - 0.05f, 0.0f, 0.25f,
        0.0f, alta, 0.0f, 0.25f, XII, FALSUM);
    conclave_discus(f, TINCTA_ATRUM, 0.0f, alta - 0.12f, 0.0f, 0.22f,
        0.22f, 0.0f, ZEPHYRUM);
    per (k = ZEPHYRUM; k < IV; k++)
    {
        _panis(f, 0.1f * (k & I ? 1.0f : -1.0f), alta - 0.1f, 0.1f * (k
            & II ? 1.0f : -1.0f), 20u + (i32)k * III);
    }
}

interior vacuum
_rem (
    constans ConclaveForma* f,
      constans ConclaveRes* r,
                       f32  tectum)
{
    f32 semi = _f(r->semi);
    f32 prof = _f(r->profunda);
    f32 alta = _f(r->altitudo);

    commutatio (r->genus)
    {
        casus CONCLAVE_FURNUS:
            _furnus(f, semi, prof, tectum);
            frange;
        casus CONCLAVE_MENSA:
            _mensa(f, semi, prof, alta);
            frange;
        casus CONCLAVE_ALVEUS:
            _alveus(f, semi, prof, alta);
            frange;
        casus CONCLAVE_TABERNA:
            _taberna(f, semi, prof, alta);
            frange;
        casus CONCLAVE_PLUTEI:
            _plutei(f, semi, prof, alta);
            frange;
        casus CONCLAVE_SACCI:
            _saccus(f, -semi + 0.28f, 0.0f, alta, X, FALSUM);
            _saccus(f, 0.06f, 0.05f, alta * 0.86f, XX, VERUM);
            _saccus(f, semi - 0.16f, -0.06f, alta * 0.95f, XXX, FALSUM);
            conclave_discus(f, TINCTA_FARINA, 0.1f, 0.006f, 0.42f,
                0.26f, 0.15f, 0.55f, XL);
            frange;
        casus CONCLAVE_DOLIUM:
            _dolium(f, alta);
            frange;
        casus CONCLAVE_LIGNA:
            _ligna(f, semi, prof);
            frange;
        casus CONCLAVE_LECTUS:
            _lectus(f, semi, prof);
            frange;
        casus CONCLAVE_ARCA:
            _arca(f, semi, prof, alta);
            frange;
        casus CONCLAVE_SCAMNUM:
            _scamnum(f, alta);
            frange;
        casus CONCLAVE_CRUX:
            _crux(f);
            frange;
        casus CONCLAVE_OLLAE:
            _ollae(f, semi);
            frange;
        casus CONCLAVE_ALLIUM:
            _allium(f);
            frange;
        casus CONCLAVE_PALA:
            _pala(f);
            frange;
        casus CONCLAVE_SCOPAE:
            _scopae(f);
            frange;
        casus CONCLAVE_TAPETE:
            _tapete(f, semi, prof);
            frange;
        casus CONCLAVE_CORBIS:
            _corbis(f, alta);
            frange;
        ordinarius:
            conclave_supellectilem_struere(f, r, tectum);
            frange;
    }
}


/* ==================================================
 * Materiae
 * ================================================== */

/* index primae tincturae, aut -I */
interior s32
_colores (
                StatuaStructor* s,
     constans ConclaveTexturae* t,
                           i32  semen)
{
    /* tectorium, zona, pavimentum, stragula: quaeque domus suum */
    hic_manens constans f32 VARIA[IV][IV][III] = {
        { { 236.0f, 218.0f, 186.0f }, { 196.0f, 160.0f, 122.0f },
            { 1.0f, 1.0f, 1.0f }, { 148.0f, 50.0f, 44.0f } },
        { { 226.0f, 226.0f, 216.0f }, { 150.0f, 164.0f, 158.0f },
            { 0.98f, 1.12f, 1.2f }, { 60.0f, 96.0f, 84.0f } },
        { { 240.0f, 208.0f, 160.0f }, { 178.0f, 116.0f, 84.0f },
            { 1.06f, 1.08f, 1.0f }, { 66.0f, 82.0f, 128.0f } },
        { { 238.0f, 214.0f, 200.0f }, { 166.0f, 122.0f, 116.0f },
            { 0.92f, 0.9f, 0.92f }, { 176.0f, 122.0f, 52.0f } }
    };
    constans f32 (*varia)[III] = VARIA[semen % IV];
    hic_manens constans Tinctura TINCTURAE[TINCTAE] = {
        { FONS_TECTORIUM, { 236.0f, 218.0f, 186.0f } },
        { FONS_TECTORIUM, { 196.0f, 160.0f, 122.0f } },
        { FONS_LAPIS, { 214.0f, 182.0f, 140.0f } },
        { FONS_LAPIS, { 150.0f, 126.0f, 100.0f } },
        { FONS_LAPIS, { 238.0f, 212.0f, 172.0f } },
        { FONS_NULLUS, { 170.0f, 118.0f, 88.0f } },
        { FONS_NULLUS, { 184.0f, 130.0f, 98.0f } },
        { FONS_NULLUS, { 156.0f, 106.0f, 80.0f } },
        { FONS_NULLUS, { 176.0f, 134.0f, 106.0f } },
        { FONS_LIGNUM, { 168.0f, 122.0f, 80.0f } },
        { FONS_LIGNUM, { 116.0f, 82.0f, 56.0f } },
        { FONS_NULLUS, { 104.0f, 80.0f, 60.0f } },
        { FONS_LIGNUM, { 222.0f, 184.0f, 132.0f } },
        { FONS_NULLUS, { 62.0f, 58.0f, 60.0f } },
        { FONS_NULLUS, { 196.0f, 112.0f, 66.0f } },
        { FONS_NULLUS, { 190.0f, 162.0f, 112.0f } },
        { FONS_NULLUS, { 46.0f, 72.0f, 82.0f } },
        { FONS_NULLUS, { 20.0f, 15.0f, 14.0f } },
        { FONS_NULLUS, { 62.0f, 46.0f, 38.0f } },
        { FONS_NULLUS, { 148.0f, 130.0f, 112.0f } },
        { FONS_NULLUS, { 214.0f, 192.0f, 150.0f } },
        { FONS_NULLUS, { 196.0f, 170.0f, 128.0f } },
        { FONS_NULLUS, { 248.0f, 243.0f, 230.0f } },
        { FONS_NULLUS, { 206.0f, 146.0f, 78.0f } },
        { FONS_NULLUS, { 222.0f, 168.0f, 98.0f } },
        { FONS_NULLUS, { 178.0f, 114.0f, 58.0f } },
        { FONS_NULLUS, { 240.0f, 224.0f, 188.0f } },
        { FONS_NULLUS, { 236.0f, 226.0f, 204.0f } },
        { FONS_NULLUS, { 148.0f, 50.0f, 44.0f } },
        { FONS_NULLUS, { 222.0f, 188.0f, 128.0f } },
        { FONS_NULLUS, { 58.0f, 80.0f, 104.0f } },
        { FONS_NULLUS, { 184.0f, 106.0f, 70.0f } },
        { FONS_NULLUS, { 236.0f, 222.0f, 206.0f } },
        { FONS_NULLUS, { 240.0f, 226.0f, 186.0f } },
        { FONS_NULLUS, { 255.0f, 204.0f, 96.0f } },
        { FONS_NULLUS, { 255.0f, 146.0f, 48.0f } },
        { FONS_NULLUS, { 226.0f, 74.0f, 26.0f } },
        { FONS_NULLUS, { 226.0f, 196.0f, 160.0f } },
        { FONS_NULLUS, { 0.0f, 0.0f, 0.0f } }
    };
    hic_manens constans f32 TEGULAE[FONTIUM] = { 1.0f, TEGULA_LAPIDIS,
        TEGULA_LIGNI, TEGULA_TECTORII };
    s32 fontes[FONTIUM];
    s32 prima = -I;
    s32 k;

    statua_structor_texturas_alienas(s, VERUM);
    fontes[FONS_NULLUS] = -I;
    per (k = FONS_LAPIS; k < FONTIUM; k++)
    {
        constans TexturaGenita* q = k == FONS_LAPIS ? t->lapis : k
            == FONS_LIGNUM ? t->lignum : t->tectorium;

        fontes[k] = -I;
        si (!q)
        {
            perge;
        }
        fontes[k] = statua_structor_materia_texturae(s, &q->color);
        si (   fontes[k] < ZEPHYRUM
            || !statua_structor_tabulam_normalium(s, fontes[k],
                   &q->normales, 1.0f)
            || !statua_structor_tabulam_physicam(s, fontes[k],
                   &q->physica, 1.0f)
            || !statua_structor_materiam_proicere(s, fontes[k],
                   TEGULAE[k]))
        {
            redde -I;
        }
    }
    per (k = ZEPHYRUM; k < TINCTAE; k++)
    {
        f32 c[III];
        s32 j;
        s32 fons = fontes[TINCTURAE[k].fons];
        s32 m;

        per (j = ZEPHYRUM; j < III; j++)
        {
            c[j] = k == TINCTA_CALX ? varia[ZEPHYRUM][j]
                : k == TINCTA_CALX_INFERIOR ? varia[I][j]
                : k >= TINCTA_LATER && k < TINCTA_LATER + IV
                ? TINCTURAE[k].color[j] * varia[II][j]
                : k == TINCTA_LANA ? varia[III][j]
                : TINCTURAE[k].color[j];
        }
        m = fons >= ZEPHYRUM
                     ? statua_structor_materia_similis(s, fons,
                         c[ZEPHYRUM], c[I], c[II])
                     : statua_structor_materia(s, c[ZEPHYRUM], c[I],
                         c[II], k == TINCTA_CORTEX_UMBRAE || k
                             == TINCTA_FICTILE || k == TINCTA_FUNIS || k
                             == TINCTA_AES_RUBRUM);

        si (m < ZEPHYRUM)
        {
            redde -I;
        }
        prima = k == ZEPHYRUM ? m : prima;
        (vacuum)statua_structor_materia_nivalis(s, m, FALSUM);
        si (k == TINCTA_AQUA)
        {
            (vacuum)statua_structor_materiam_polire(s, m, 0.85f, 0.0f);
        }
        si (k == TINCTA_FERRUM || k == TINCTA_AES_RUBRUM)
        {
            (vacuum)statua_structor_materiam_polire(s, m, 0.5f, 0.6f);
        }
        si (k >= TINCTA_LATER && k < TINCTA_LATER + IV)
        {
            (vacuum)statua_structor_materiam_polire(s, m, 0.32f, 0.0f);
        }
    }
    redde prima;
}

interior Statua*
_finire (
    StatuaStructor* s,
               s32  prima)
{
    Statua* statua = statua_structor_finire(s);
       s32  k;

    si (statua)
    {
        statua->materiae[prima + TINCTA_CORTEX_UMBRAE].umbra_sola
            = VERUM;
        per (k = ZEPHYRUM; k < III; k++)
        {
            statua->materiae[prima + TINCTA_FLAMMA + k].emissiva
                = VERUM;
        }
    }
    redde statua;
}

b32
conclave_statuas_struere (
                      Piscina* piscina,
            constans Conclave* c,
    constans ConclaveTexturae* texturae,
              ConclaveStatuae* exitus)
{
    ConclaveTexturae  nullae;
      StatuaStructor* s[IV];
                 s32  prima[IV];
              Statua* statuae[IV];
       ConclaveForma  f;
                 s32  k;

    si (!piscina || !c || !exitus)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    memset(&nullae, ZEPHYRUM, magnitudo(nullae));
    per (k = ZEPHYRUM; k < IV; k++)
    {
        s[k]      = statua_structor_creare(piscina);
        /* flammae imaginibus carent: quaeque imago tenta totam legi
         * cogit (statua_pictrix), ergo sola statua fixa eas habet */
        prima[k]  = s[k] ? _colores(s[k], texturae && k == ZEPHYRUM
            ? texturae : &nullae,
            c->petitio.munus == CONCLAVE_PISTRINUM ? ZEPHYRUM
            : c->petitio.semen >> III)
            : -I;
        si (prima[k] < ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    f = conclave_forma(s[ZEPHYRUM], prima[ZEPHYRUM], 0.0f, 0.0f, 0.0f,
        ZEPHYRUM, c->petitio.semen);
    _corpus(&f, c);
    per (k = ZEPHYRUM; k < c->rerum; k++)
    {
        constans ConclaveRes* r = &c->res[k];

        f = conclave_forma(s[ZEPHYRUM], prima[ZEPHYRUM], _f(r->x),
            _f(r->y), _f(r->z), r->gyrus, r->semen);
        _rem(&f, r, _f(c->petitio.altitudo - r->y));
        si (r->genus == CONCLAVE_FURNUS)
        {
            f.s        = s[I];
            f.materia  = prima[I];
            _flammae(&f, _f(r->profunda));
        }
        si (   r->genus == CONCLAVE_FOCUS
            || r->genus == CONCLAVE_FOCULUS
            || r->genus == CONCLAVE_FORNAX)
        {
            f.s        = s[I];
            f.materia  = prima[I];
            conclave_focum_accendere(&f, r);
        }
    }
    per (k = ZEPHYRUM; k < c->lucum; k++)
    {
        constans ConclaveLux* l = &c->luces[k];
                         s32  q = l->genus == CONCLAVE_LUX_LUCERNA ? II
                             : III;

        si (   l->genus != CONCLAVE_LUX_LUCERNA
            && l->genus != CONCLAVE_LUX_PERPETUA)
        {
            perge;
        }
        f = conclave_forma(s[ZEPHYRUM], prima[ZEPHYRUM], _f(l->x),
            _f(l->y), _f(l->z), ZEPHYRUM, ZEPHYRUM);
        si (l->genus == CONCLAVE_LUX_LUCERNA)
        {
            _lucerna(&f, 0.0f, -0.4f, 0.0f);
        }
        f.s        = s[q];
        f.materia  = prima[q];
        _flammula(&f, 0.0f, l->genus == CONCLAVE_LUX_LUCERNA ? -0.03f
            : -0.06f, 0.0f);
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        exitus->triangula += statua_structor_triangula(s[k]);
        statuae[k] = statua_structor_triangula(s[k]) > ZEPHYRUM
            ? _finire(s[k], prima[k]) : NIHIL;
    }
    exitus->fixa      = statuae[ZEPHYRUM];
    exitus->ignis     = statuae[I];
    exitus->lucernae  = statuae[II];
    exitus->perpetua  = statuae[III];
    redde exitus->fixa != NIHIL;
}
