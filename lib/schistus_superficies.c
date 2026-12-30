/* schistus_superficies.c - vide schistus_superficies.h */
#include "schistus_superficies.h"
#include "fixus.h"
#include "schistus.h"
#include "superficies.h"

#define UNUM      FIXUS_UNUM
#define DIMIDIUM  FIXUS_DIMIDIUM

#define RIVUS_LATITUDINIS  I
#define RIVUS_TONI         II
#define RIVUS_LIMITIS      III
#define RIVUS_FLEXUS       IV
#define RIVUS_GRANI        V
#define RIVUS_LAMINAE      VI
#define RIVUS_NITORIS      VII
#define RIVUS_CATERVAE     VIII
#define RIVUS_MICAE        IX

#define STRIAE_MINIMAE   IV
#define STRIAE_MAXIMAE   CXXVIII
/* index striarum: locus t per tot partes divisus */
#define INDEX_STRIARUM   MXXIV
/* granum tot tesserae in t habet: ita secundum s longum fit */
#define GRANI_TESSERAE   XVI
/* gradus laminarum in plano */
#define GRADUS_LAMINAE   V

nomen structura {
    s32 color[III];
    s32 vis;                        /* striarum */
    s32 obscuritas;                 /* fracturae */
    s32 nitor;                      /* laminae */
    i32 semen;
    i32 numerus;                    /* striarum */
    s32 limites[STRIAE_MAXIMAE + I];
    s32 toni[STRIAE_MAXIMAE];       /* [0, UNUM] */
    s32 altitudines[STRIAE_MAXIMAE];
    s32 rimae[STRIAE_MAXIMAE];      /* quam obscurus limes imus */
    i32 index[INDEX_STRIARUM];
} Lapis;

interior f32
_valor (
    constans f32* valores,
             i32  index)
{
    constans GenitorParametrum* p = &SCHISTUS_FAMILIA.parametra[index];
                           f32  v = valores[index];

    /* NaN quoque in minimum cadit */
    si (!(v > p->minimum))
    {
        redde p->minimum;
    }
    redde v > p->maximum ? p->maximum : v;
}

interior s32
_fixum (
    f32 v)
{
    si (!(v > 0.0f))
    {
        redde ZEPHYRUM;
    }
    redde v >= 1.0f ? UNUM : (s32)(v * 65536.0f + 0.5f);
}

i32
schistus_superficies_striae (
    constans f32* valores)
{
    i32 n;

    si (!valores)
    {
        redde ZEPHYRUM;
    }
    n = (i32)(SCHISTUS_SUPERFICIES_TEGULA
        / _valor(valores, SCHISTUS_STRIA_CRASSA) + 0.5f);
    si (n < STRIAE_MINIMAE)
    {
        redde STRIAE_MINIMAE;
    }
    redde n > STRIAE_MAXIMAE ? STRIAE_MAXIMAE : n;
}

interior vacuum
_lapidem_parare (
    constans SchistusSuperficiesPetitio* p,
                                  Lapis* lapis)
{
    f32 color[III];
    s64 summa           = ZEPHYRUM;
    s64 locus           = ZEPHYRUM;
    i32 semen           = p->semen * 7919u;
    i32 caterva         = ZEPHYRUM;
    s32 tonus_catervae  = DIMIDIUM;
    i32 k;
    i32 s;

    schistus_color(p->valores, color);
    per (k = ZEPHYRUM; k < III; k++)
    {
        lapis->color[k] = _fixum(color[k] / 255.0f);
    }
    lapis->vis         = _fixum(_valor(p->valores, SCHISTUS_STRIAE));
    lapis->obscuritas  = _fixum(_valor(p->valores,
        SCHISTUS_OBSCURITAS));
    lapis->nitor    = _fixum(_valor(p->valores, SCHISTUS_NITOR));
    lapis->semen    = semen;
    lapis->numerus  = schistus_superficies_striae(p->valores);
    /* latitudines I ad VIII et ultra: paucae crassae, multae tenues */
    per (k = ZEPHYRUM; k < lapis->numerus; k++)
    {
        s32 f = fixus_fortuitum(k, I, semen + RIVUS_LATITUDINIS);

        f                  = fixus_duc(fixus_duc(f, f), f);
        lapis->limites[k]  = UNUM / VI + f;
        summa              += lapis->limites[k];
    }
    per (k = ZEPHYRUM; k < lapis->numerus; k++)
    {
        s32 lata      = lapis->limites[k];
        s32 proprius  = fixus_fortuitum(k, I, semen + RIVUS_TONI);

        /* CATERVA: striae aliquot vicinae tonum communem habent, ne
         * procul omnes in canum unum confluant */
        si (caterva == ZEPHYRUM)
        {
            caterva = III + (fixus_dispersio(k, II,
                semen + RIVUS_CATERVAE) & 3u);
            tonus_catervae = fixus_fortuitum(k, III,
                semen + RIVUS_CATERVAE);
        }
        caterva--;
        lapis->limites[k]  = (s32)((locus * UNUM) / summa);
        locus              += lata;
        lapis->toni[k]     = (proprius + tonus_catervae) / II;
        /* stria clara (quarzosa) dura est et eminet (2.1.2) */
        lapis->altitudines[k] = UNUM / IV + lapis->toni[k] / II;
        proprius = fixus_fortuitum(k, I, semen + RIVUS_LIMITIS);
        lapis->rimae[k] = fixus_duc(proprius, proprius);
    }
    lapis->limites[lapis->numerus]  = UNUM;
    s                               = ZEPHYRUM;
    per (k = ZEPHYRUM; k < INDEX_STRIARUM; k++)
    {
        s32 t = (s32)(k * (i32)(UNUM / INDEX_STRIARUM));

        dum (s + I < lapis->numerus && lapis->limites[s + I] <= t)
        {
            s++;
        }
        lapis->index[k] = s;
    }
}

/* granum secundum s longum: t in tesseras sectum, quaeque semen suum
 * habet. Suturae ipsae secundum strias iacent */
interior s32
_granum (
    constans Lapis* lapis,
               s32  u,
               s32  t,
               i32  periodus)
{
    i32 tessera = (i32)t / (i32)(UNUM / GRANI_TESSERAE);

    redde fixus_strepitus(u, (t * GRANI_TESSERAE) & (UNUM - I),
        periodus, lapis->semen + RIVUS_GRANI + tessera * 31u);
}

interior vacuum
_fracturam_pingere (
    constans Lapis* lapis,
       Superficies* s,
               i32  x,
               i32  y,
               s32  u,
               s32  v)
{
    s32 flexus;
    s32 t;
    s32 imum;
    s32 lata;
    s32 rima;
    s32 margo;
    s32 tonus;
    s32 granum;
    s32 constantia;
    s32 vis;
    s32 factor;
    s32 color[III];
    i32 k;
    i32 c;

    /* striae alibi clarae, alibi fere nullae: aequales ubique lignum
     * essent */
    vis = fixus_duc(lapis->vis, UNUM / V + (fixus_gradatio(
        (UNUM * XXX) / C, (UNUM * LXX) / C, fixus_moles(u, v, III, II,
            lapis->semen + RIVUS_CATERVAE)) * IV) / V);
    /* flexus lenis: striae undant, sed numquam se secant */
    flexus = fixus_moles(u, v, II, II, lapis->semen + RIVUS_FLEXUS)
        - DIMIDIUM;
    t = (v + flexus / XVI + UNUM) & (UNUM - I);
    k = lapis->index[(i32)t / (i32)(UNUM / INDEX_STRIARUM)];
    dum (k + I < lapis->numerus && lapis->limites[k + I] <= t)
    {
        k++;
    }
    imum = lapis->limites[k];
    lata = lapis->limites[k + I] - imum;
    /* stria alicubi evanescit: linea infinita lignum esset */
    constantia = fixus_gradatio((UNUM * XXII) / C, (UNUM * LX) / C,
        fixus_strepitus(u, (s32)((k * 9973u) & 65535u), IV,
            lapis->semen + RIVUS_LIMITIS + k));
    /* limes imus: rima tenuis inter laminas */
    margo = fixus_coge(lata / III, UNUM / CCLVI, UNUM / LXIV);
    rima  = fixus_duc(fixus_duc(UNUM - fixus_gradatio(ZEPHYRUM, margo,
        t - imum), lapis->rimae[k]), UNUM / IV + (constantia * III)
            / IV);
    granum  = _granum(lapis, u, t, XX);
    tonus   = fixus_misce(DIMIDIUM, lapis->toni[k], constantia);
    /* tonus striae +- XXX centesimae, granum +- IV, rima ad LX */
    factor = UNUM + fixus_duc(vis, fixus_duc(tonus - DIMIDIUM,
        (UNUM * LX) / C));
    factor += fixus_duc(granum - DIMIDIUM, (UNUM * VIII) / C);
    factor = fixus_duc(factor, UNUM - fixus_duc(vis,
        fixus_duc(rima, (UNUM * LX) / C)));
    /* margo fractus obscurior: ad dimidium cum plena obscuritate */
    factor = fixus_duc(factor, UNUM - lapis->obscuritas / II);
    per (c = ZEPHYRUM; c < III; c++)
    {
        color[c] = fixus_duc(lapis->color[c], factor);
    }
    superficies_miscere(s, x, y, color,
        fixus_misce(DIMIDIUM, fixus_coge(lapis->altitudines[k]
            + (granum - DIMIDIUM) / VIII - rima / II, ZEPHYRUM, UNUM),
            vis),
        (UNUM * XCIV) / C,
        UNUM - fixus_duc(vis, rima / II), UNUM);
}

interior vacuum
_laminam_pingere (
    constans Lapis* lapis,
       Superficies* s,
               i32  x,
               i32  y,
               s32  u,
               s32  v)
{
    s32 campus;
    s32 gradus;
    s32 pars;
    s32 margo;
    s32 macula;
    s32 granum;
    s32 factor;
    s32 mica;
    s32 prima;
    s32 secunda;
    s32 a_x;
    s32 a_y;
    i32 signum;
    s32 asperitas;
    s32 color[III];
    i32 c;

    /* gradus: campus lentus in plana sectus, ut laminae tenues
     * alia super aliam defractae */
    campus  = fixus_moles(u, v, III, IV, lapis->semen + RIVUS_LAMINAE);
    gradus  = (campus * GRADUS_LAMINAE) / UNUM;
    pars    = campus * GRADUS_LAMINAE - gradus * UNUM;
    margo   = UNUM - fixus_gradatio(ZEPHYRUM, UNUM / X, pars);
    macula  = fixus_moles(u, v, V, III, lapis->semen + RIVUS_NITORIS);
    granum = fixus_strepitus(u, v, CXXVIII,
        lapis->semen + RIVUS_GRANI);
    factor = (UNUM * CV) / C
        + fixus_duc(macula - DIMIDIUM, (UNUM * XIV) / C)
        + fixus_duc(granum - DIMIDIUM, (UNUM * V) / C)
        + (gradus - II) * (UNUM / L)
        - fixus_duc(margo, UNUM / X);
    per (c = ZEPHYRUM; c < III; c++)
    {
        color[c] = fixus_duc(lapis->color[c], factor);
    }
    /* nitor maculosus est (2.3.3): hic lucet, illic hebet */
    asperitas = (UNUM * XC) / C - fixus_duc(lapis->nitor, fixus_duc(
        UNUM / IV + (fixus_gradatio(UNUM / III, (UNUM * II) / III,
            macula) * III) / IV, (UNUM * LX) / C));
    /* squamae micae: rarae, in maculis nitidis solis (10.2.6) */
    fixus_cellulae(u, v, LXXX, lapis->semen + RIVUS_MICAE, &prima,
        &secunda, &signum, &a_x, &a_y);
    mica = fixus_fortuitum(signum, I, lapis->semen + RIVUS_MICAE)
            < fixus_duc(macula, UNUM / III) && prima < UNUM / III
        ? lapis->nitor : ZEPHYRUM;
    per (c = ZEPHYRUM; c < III; c++)
    {
        color[c] = fixus_duc(color[c], UNUM + mica / IV);
    }
    asperitas = fixus_misce(asperitas, (UNUM * XXII) / C, mica);
    superficies_miscere(s, x, y, color,
        fixus_coge((gradus * II * UNUM) / (GRADUS_LAMINAE * III)
            + fixus_duc(UNUM - margo, UNUM / X)
            + (macula - DIMIDIUM) / VI + UNUM / X, ZEPHYRUM, UNUM),
        asperitas, UNUM - margo / X, UNUM);
}

b32
schistus_superficies_generare (
    constans SchistusSuperficiesPetitio* petitio,
                                Piscina* piscina,
                          TexturaGenita* exitus)
{
          Lapis  lapis;
    Superficies* s;
            s32  passus;
            i32  x;
            i32  y;

    si (   !petitio || !petitio->valores || !piscina || !exitus
        || petitio->facies >= SCHISTUS_FACIERUM)
    {
        redde FALSUM;
    }
    /* latus pravum hic recusatur */
    s = superficies_creare(piscina, petitio->latus);
    si (!s)
    {
        redde FALSUM;
    }
    _lapidem_parare(petitio, &lapis);
    passus = UNUM / (s32)petitio->latus;
    per (y = ZEPHYRUM; y < petitio->latus; y++)
    {
        per (x = ZEPHYRUM; x < petitio->latus; x++)
        {
            s32 u = (s32)x * passus + passus / II;
            s32 v = (s32)y * passus + passus / II;

            si (petitio->facies == SCHISTUS_FACIES_FRACTURA)
            {
                _fracturam_pingere(&lapis, s, x, y, u, v);
            }
            alioquin
            {
                _laminam_pingere(&lapis, s, x, y, u, v);
            }
        }
    }
    /* eminentia plena: striae pollex fere, gradus laminarum minus */
    redde superficies_finire(s, petitio->facies
        == SCHISTUS_FACIES_FRACTURA ? _fixum(0.012f) : _fixum(0.005f),
        piscina, exitus);
}
