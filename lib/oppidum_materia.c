/* oppidum_materia.c - vide oppidum_materia.h */
#include "oppidum_materia.h"
#include "fixus.h"
#include "superficies.h"
#include <string.h>

#define LATUS          OPPIDUM_MATERIA_LATUS
#define PIXELUM        (FIXUS_UNUM / LATUS)
#define LIGNI_LATUS    CCLVI

#define ORDINES        VIII    /* ordines lapidum in tegula */
#define ORDO_ALTUS     (LATUS / ORDINES)
#define LAPIDES        VI      /* per ordinem */

#define RIVUS_LAPIDUM  97u
#define RIVUS_LAPSUS   101u
#define RIVUS_SORDIUM  103u
#define RIVUS_UNDARUM    131u
#define RIVUS_TEGULAE  107u
#define RIVUS_LICHEN   109u
#define RIVUS_VIAE     113u
#define RIVUS_LIGNI    127u
#define RIVUS_TESTAE   137u
#define RIVUS_CALCIS   139u

#define TESTAE_LATUS   CXXVIII

/* pars centesima FIXUS_UNUM */
#define C_PARTES(n)    ((s32)(n) * FIXUS_UNUM / C)

interior s32
_minor (
    s32 a,
    s32 b)
{
    redde a < b ? a : b;
}

interior s32
_maior (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

/* sRGB 0 .. 255 in punctum fixum */
interior s32
_octetus (
    s32 v)
{
    redde v * FIXUS_UNUM / CCLV;
}

interior b32
_imaginem_transcribere (
            Piscina* piscina,
     constans Imago* fons,
              Imago* exitus)
{
    memoriae_index n = (memoriae_index)fons->latitudo * fons->altitudo
        * IV;

    *exitus         = *fons;
    exitus->pixela  = (i8*)piscina_allocare(piscina, n);
    si (!exitus->pixela)
    {
        redde FALSUM;
    }
    memcpy(exitus->pixela, fons->pixela, n);
    redde VERUM;
}

interior b32
_texturam_transcribere (
                   Piscina* piscina,
    constans TexturaGenita* fons,
             TexturaGenita* exitus)
{
    redde _imaginem_transcribere(piscina, &fons->color, &exitus->color)
        && _imaginem_transcribere(piscina, &fons->normales,
            &exitus->normales)
        && _imaginem_transcribere(piscina, &fons->physica,
            &exitus->physica);
}


/* ==================================================
 * Opus: lapides secti iuncturis tenuibus
 *
 * muri_materia.h idem facit, sed iuncturam latam et calcem canam habet
 * (granitum); tofus serra sectus paene sine calce iacet.
 * ================================================== */

/* petra loci ad medium I normalizata, contrarietas dimidia; sine petra
 * strepitus */
interior vacuum
_petram_legere (
    constans Imago* petra,
      constans s32* medius,
               s32  x,
               s32  y,
               i32  signum,
               s32* color)
{
    s32 c;

    si (!petra)
    {
        s32 g = C_PARTES(94) + fixus_moles(x * PIXELUM, y * PIXELUM,
            XVI, III, signum & VII) / VIII;

        color[ZEPHYRUM] = color[I] = color[II] = g;
        redde;
    }
    {
        /* s tegulae sesquialter est: tot pixela petrae plura */
        i32 p_x = ((i32)(x * III / II) + (signum & 0x3FFu))
            % petra->latitudo;
        i32 p_y = ((i32)y + ((signum >> X) & 0x3FFu))
            % petra->altitudo;
        constans i8* p = petra->pixela + ((memoriae_index)p_y
            * petra->latitudo + p_x) * IV;

        per (c = ZEPHYRUM; c < III; c++)
        {
            color[c] = FIXUS_DIMIDIUM + (s32)p[c] * FIXUS_DIMIDIUM
                / medius[c];
        }
    }
}

/* fines lapidum ordinis in pixelis; redde motum ordinis */
interior s32
_fines_ordinis (
    i32  semen,
    s32  ordo,
    s32* fines)
{
    s32 c;

    /* aequales, quisque suo motu */
    per (c = ZEPHYRUM; c <= LAPIDES; c++)
    {
        fines[c] = c * LATUS / LAPIDES;
        si (c > ZEPHYRUM && c < LAPIDES)
        {
            fines[c] += (s32)(fixus_dispersio((i32)ordo, (i32)c, semen
                + RIVUS_LAPIDUM) % XXXVI) - XVIII;
        }
    }
    redde (s32)(fixus_dispersio((i32)ordo, XCIX, semen + RIVUS_LAPIDUM)
        % XL) + (ordo & I ? XLII : ZEPHYRUM);
}

vacuum
oppidum_operis_lapidem (
     i32  semen,
     s32  ordo,
     f32  latitudo,
     i32  sors,
     f32* s0,
     f32* s1)
{
    s32 fines[LAPIDES + I];
    s32 motus;
    s32 minima   = (s32)(latitudo / OPPIDUM_OPERIS_TEGULA_S
        * (f32)LATUS);
    s32 electus  = ZEPHYRUM;
    s32 satis    = ZEPHYRUM;
    s32 c;

    ordo   = (ordo % ORDINES + ORDINES) % ORDINES;
    motus  = _fines_ordinis(semen, ordo, fines);
    per (c = ZEPHYRUM; c < LAPIDES; c++)
    {
        s32 lata = fines[c + I] - fines[c];

        satis += lata >= minima ? I : ZEPHYRUM;
        si (lata > fines[electus + I] - fines[electus])
        {
            electus = c;
        }
    }
    si (satis > ZEPHYRUM)
    {
        s32 k = (s32)(sors % (i32)satis);

        per (c = ZEPHYRUM; c < LAPIDES; c++)
        {
            si (fines[c + I] - fines[c] >= minima && k-- == ZEPHYRUM)
            {
                electus = c;
            }
        }
    }
    *s0 = (f32)(fines[electus] - motus) / (f32)LATUS;
    *s1 = (f32)(fines[electus + I] - motus) / (f32)LATUS;
}

interior b32
_opus_generare (

           Piscina* piscina,
    constans Imago* petra,
               i32  semen,
     TexturaGenita* exitus,
              s32** eminentiae)
{
    Superficies* s = superficies_creare(piscina, LATUS);
            s32  medius[III];
            s32  x;
            s32  y;
            s32  c;

    si (!s)
    {
        redde FALSUM;
    }
    medius[ZEPHYRUM] = medius[I] = medius[II] = CC;
    si (petra)
    {
        memoriae_index n = (memoriae_index)petra->latitudo
            * petra->altitudo;
        memoriae_index k;
                   s64 summa[III];

        si (!petra->pixela || n == ZEPHYRUM)
        {
            redde FALSUM;
        }
        summa[ZEPHYRUM] = summa[I] = summa[II] = ZEPHYRUM;
        per (k = ZEPHYRUM; k < n * IV; k++)
        {
            si ((k & III) != III)
            {
                summa[k & III] += (s64)petra->pixela[k];
            }
        }
        per (c = ZEPHYRUM; c < III; c++)
        {
            medius[c] = _maior((s32)(summa[c] / (s64)n), I);
        }
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        s32 ordo  = y / ORDO_ALTUS;
        s32 v     = y % ORDO_ALTUS;
        s32 fines[LAPIDES + I];
        s32 motus = _fines_ordinis(semen, ordo, fines);

        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            s32 u      = (x + motus) & (LATUS - I);
            s32 lapis  = ZEPHYRUM;
            s32 ora;
            s32 semi;
            s32 tegit;
            s32 tonus;
            s32 calor;
            s32 color[III];
            i32 signum;

            dum (lapis < LAPIDES - I && u >= fines[lapis + I])
            {
                lapis++;
            }
            signum  = fixus_dispersio((i32)(ordo * C + lapis), VII,
                semen + RIVUS_LAPIDUM);
            /* distantia ab ora, octavae pixeli; angulus paulum
             * detritus, ora strepitu mota */
            ora     = _minor(u - fines[lapis], fines[lapis + I] - I
                - u) * VIII + IV;
            semi  = _minor(v, ORDO_ALTUS - I - v) * VIII + IV;
            c     = _minor(ora, semi);
            si (ora < LVI && semi < LVI)
            {
                c = _minor(c, (ora + semi) / II - X);
            }
            c      -= fixus_moles(x * PIXELUM, y * PIXELUM, XXIV, II,
                semen + RIVUS_LAPIDUM) * XIV / FIXUS_UNUM;
            tegit   = fixus_gradatio(II, XIV, c);
            tonus   = C_PARTES(80) + (s32)((signum >> XX) & 0xFFFu)
                * III;
            calor   = C_PARTES(94) + (s32)((signum >> XII) & 0xFFu)
                * XX;
            _petram_legere(petra, medius, x, y, signum, color);
            per (c = ZEPHYRUM; c < III; c++)
            {
                color[c] = fixus_duc(color[c], tonus);
            }
            color[II] = fixus_duc(color[II], calor);
            {
                /* iunctura: eiusdem coloris, paulo obscurior */
                s32 calx[III];

                calx[ZEPHYRUM]  = C_PARTES(74);
                calx[I]         = C_PARTES(69);
                calx[II]        = C_PARTES(64);
                superficies_miscere(s, (i32)x, (i32)y, calx,
                    C_PARTES(30), FIXUS_UNUM, C_PARTES(80), FIXUS_UNUM);
            }
            per (c = ZEPHYRUM; c < III; c++)
            {
                color[c] = _minor(color[c], FIXUS_UNUM);
            }
            superficies_miscere(s, (i32)x, (i32)y, color, C_PARTES(56)
                + tegit / VIII + (color[ZEPHYRUM] - tonus) / IV
                + (s32)((signum >> IV) & 0xFFu) * XX, C_PARTES(95),
                FIXUS_UNUM, tegit);
        }
    }
    *eminentiae = s->altitudo;
    redde superficies_finire(s, FIXUS_UNUM * V / M, piscina, exitus);
}


/* ==================================================
 * Tectorium: calx super opus, passim lapsa
 * ================================================== */

/* eminentiae: altitudines in partibus FIXUS_UNUM ut operis (iunctura
 * 0.30, lapis 0.56 .. 0.85); calx crassitudinem suam supra lapidem
 * habet. Declivitas per eundem factorem ac superficies_finire operi
 * dat, ergo lapides nudi iidem intra et extra calcem videntur */
#define CALCIS_SUMMUM      C_PARTES(130)
#define CALCIS_UNDA        C_PARTES(70)
#define EMINENTIAE_FACTOR      (FIXUS_UNUM * V / M * (LATUS / II))

/* CAMPUS LENTUS: strepitus latus in craticula (pixelum quartum quodque)
 * computatus, inter puncta linearis: pars magna temporis servatur */
#define CAMPI_PASSUS   IV
#define CAMPI_LATUS    (OPPIDUM_TECTORII_LATITUDO / CAMPI_PASSUS)
#define CAMPI_ALTUS    (OPPIDUM_TECTORII_ALTITUDO / CAMPI_PASSUS)

interior s32*
_campum_struere (
    Piscina* labor,
        i32  periodus,
        i32  octavae,
        i32  semen)
{
    s32* campus = (s32*)piscina_allocare(labor,
        (memoriae_index)(CAMPI_LATUS * CAMPI_ALTUS) * magnitudo(s32));
    s32 x;
    s32 y;

    per (y = ZEPHYRUM; campus && y < CAMPI_ALTUS; y++)
    {
        per (x = ZEPHYRUM; x < CAMPI_LATUS; x++)
        {
            campus[y * CAMPI_LATUS + x] = fixus_moles(x * (FIXUS_UNUM
                / CAMPI_LATUS), y * (FIXUS_UNUM / CAMPI_ALTUS),
                periodus, octavae, semen);
        }
    }
    redde campus;
}

interior s32
_campum_legere (
    constans s32* campus,
             s32  x,
             s32  y)
{
    s32 i = x / CAMPI_PASSUS;
    s32 k = y / CAMPI_PASSUS;
    s32 j = (i + I) % CAMPI_LATUS;
    s32 m = (k + I) % CAMPI_ALTUS;
    s32 u = x % CAMPI_PASSUS;
    s32 v = y % CAMPI_PASSUS;

    redde ((campus[k * CAMPI_LATUS + i] * (CAMPI_PASSUS - u)
        + campus[k * CAMPI_LATUS + j] * u) * (CAMPI_PASSUS - v)
        + (campus[m * CAMPI_LATUS + i] * (CAMPI_PASSUS - u)
        + campus[m * CAMPI_LATUS + j] * u) * v)
        / (CAMPI_PASSUS * CAMPI_PASSUS);
}

interior b32
_tectorium_generare (
                Piscina* labor,
         constans Imago* opus,
           constans s32* eminentiae,
                    i32  semen,
                Piscina* piscina,
         OppidumMateria* exitus)
{
    /* lacteus, ochra, rosa pallida */
    hic_manens constans s32 COLORES[OPPIDUM_TECTORII_COLORES][III] = {
        { 224, 198, 150 }, { 214, 162, 92 }, { 210, 150, 116 }
    };
    /* opus nudum sub calce: tofus */
    hic_manens constans s32 TOFUS[III] = { 224, 170, 108 };
             memoriae_index pixela
                 = (memoriae_index)(OPPIDUM_TECTORII_LATITUDO
                 * OPPIDUM_TECTORII_ALTITUDO);
                        s32* altitudo;
                        s32* sordida;
                        s32* undae;
                      Imago* imagines[OPPIDUM_TECTORII_COLORES + II];
                        s32  x;
                        s32  y;
                        s32  k;
                        s32  c;

    per (k = ZEPHYRUM; k < OPPIDUM_TECTORII_COLORES; k++)
    {
        imagines[k] = &exitus->tectorium[k];
    }
    imagines[OPPIDUM_TECTORII_COLORES] =
        &exitus->tectorium_normales;
    imagines[OPPIDUM_TECTORII_COLORES + I] =
        &exitus->tectorium_physica;
    per (k = ZEPHYRUM; k < OPPIDUM_TECTORII_COLORES + II; k++)
    {
        imagines[k]->latitudo = OPPIDUM_TECTORII_LATITUDO;
        imagines[k]->altitudo = OPPIDUM_TECTORII_ALTITUDO;
        imagines[k]->pixela    = (i8*)piscina_allocare(piscina,
            pixela * IV);
        si (!imagines[k]->pixela)
        {
            redde FALSUM;
        }
    }
    sordida   = _campum_struere(labor, IV, IV, semen + RIVUS_SORDIUM);
    undae     = _campum_struere(labor, XVI, II, semen + RIVUS_UNDARUM);
    altitudo  = (s32*)piscina_allocare(labor, pixela * magnitudo(s32));
    si (!altitudo || !sordida || !undae)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < OPPIDUM_TECTORII_ALTITUDO; y++)
    {
        s32 v = y * (FIXUS_UNUM / OPPIDUM_TECTORII_ALTITUDO);

        per (x = ZEPHYRUM; x < OPPIDUM_TECTORII_LATITUDO; x++)
        {
            memoriae_index locus = (memoriae_index)y
                * OPPIDUM_TECTORII_LATITUDO + (memoriae_index)x;
            memoriae_index lapis = (memoriae_index)(y % LATUS) * LATUS
                + (memoriae_index)(x % LATUS);
            constans i8* p = opus->pixela + lapis * IV;
            s32 u = x * (FIXUS_UNUM / OPPIDUM_TECTORII_LATITUDO);
            s32 lapsus  = fixus_moles(u, v, III, VI,
                semen + RIVUS_LAPSUS);
            /* calx ubi lapsus parvus est; ora acuta */
            s32 calx    = FIXUS_UNUM - fixus_gradatio(C_PARTES(56),
                C_PARTES(57), lapsus);
            s32 ora     = fixus_gradatio(C_PARTES(50), C_PARTES(56),
                lapsus);
            s32 sordes  = _campum_legere(sordida, x, y);
            s32 stria   = fixus_strepitus(u, ZEPHYRUM, LXIV,
                semen + RIVUS_SORDIUM);
            /* manus tectoris: undae lenes et granum minutum */
            s32 unda    = _campum_legere(undae, x, y);
            s32 granum  = fixus_strepitus(u, v, CCLVI, semen
                + RIVUS_UNDARUM);
            s32 tonus   = C_PARTES(82) + fixus_duc(C_PARTES(22),
                sordes) + fixus_duc(C_PARTES(8), stria)
                    - fixus_duc(C_PARTES(9), ora)
                    + fixus_duc(C_PARTES(5), granum);
            s32  apertura;
             i8* f = exitus->tectorium_physica.pixela + locus * IV;

            altitudo[locus] = fixus_misce(eminentiae[lapis],
                CALCIS_SUMMUM + fixus_duc(CALCIS_UNDA, unda)
                    + fixus_duc(C_PARTES(6), granum), calx);
            per (k = ZEPHYRUM; k < OPPIDUM_TECTORII_COLORES; k++)
            {
                i8* q = exitus->tectorium[k].pixela + locus * IV;

                per (c = ZEPHYRUM; c < III; c++)
                {
                    s32 nudus    = _octetus((s32)p[c] * TOFUS[c]
                        / CCLV);
                    s32 tinctus  = fixus_duc(_octetus(COLORES[k][c]),
                        tonus);

                    q[c] = fixus_octetus(fixus_coge(fixus_misce(nudus,
                        tinctus, calx), ZEPHYRUM, FIXUS_UNUM));
                }
                q[III] = CCLV;
            }
            /* sub labro calcis umbra */
            apertura = FIXUS_UNUM - fixus_duc(fixus_duc(C_PARTES(45),
                FIXUS_UNUM - calx), FIXUS_UNUM - fixus_gradatio(
                    C_PARTES(57), C_PARTES(61), lapsus));
            f[ZEPHYRUM]  = fixus_octetus(apertura);
            f[I]         = fixus_octetus(C_PARTES(95));
            f[II]        = CCLV;
            f[III]       = CCLV;
        }
    }
    per (y = ZEPHYRUM; y < OPPIDUM_TECTORII_ALTITUDO; y++)
    {
        memoriae_index medius = (memoriae_index)y
            * OPPIDUM_TECTORII_LATITUDO;
        memoriae_index post   = (memoriae_index)((y + I)
            % OPPIDUM_TECTORII_ALTITUDO) * OPPIDUM_TECTORII_LATITUDO;
        memoriae_index ante   = (memoriae_index)((y
            + OPPIDUM_TECTORII_ALTITUDO - I)
            % OPPIDUM_TECTORII_ALTITUDO) * OPPIDUM_TECTORII_LATITUDO;

        per (x = ZEPHYRUM; x < OPPIDUM_TECTORII_LATITUDO; x++)
        {
            memoriae_index i = (memoriae_index)x;
            memoriae_index d = (memoriae_index)((x + I)
                % OPPIDUM_TECTORII_LATITUDO);
            memoriae_index s = (memoriae_index)((x
                + OPPIDUM_TECTORII_LATITUDO - I)
                % OPPIDUM_TECTORII_LATITUDO);
            /* ut superficies_finire: viride sursum */
            s32 nx = -fixus_duc(altitudo[medius + d]
                - altitudo[medius + s], EMINENTIAE_FACTOR);
            s32 ny = fixus_duc(altitudo[post + i] - altitudo[ante + i],
                EMINENTIAE_FACTOR);
            s32 longitudo = (s32)fixus_radix((i64)((s64)nx * nx
                + (s64)ny * ny + (s64)FIXUS_UNUM * FIXUS_UNUM));
            i8* n = exitus->tectorium_normales.pixela
                + (medius + i) * IV;

            n[ZEPHYRUM]  = fixus_octetus((s32)((s64)nx * FIXUS_DIMIDIUM
                / longitudo) + FIXUS_DIMIDIUM);
            n[I]         = fixus_octetus((s32)((s64)ny * FIXUS_DIMIDIUM
                / longitudo) + FIXUS_DIMIDIUM);
            n[II]        = fixus_octetus((s32)((s64)FIXUS_UNUM
                * FIXUS_DIMIDIUM / longitudo) + FIXUS_DIMIDIUM);
            n[III]       = CCLV;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Tegulae: imbrices convexi, inter eos canales
 * ================================================== */

interior b32
_tegulas_generare (
          Piscina* piscina,
              i32  semen,
    TexturaGenita* exitus)
{
    hic_manens constans s32 COLORES[IV][III] = {
        { 208, 126, 82 }, { 184, 98, 62 }, { 224, 164, 116 },
        { 196, 140, 104 }
    };
    hic_manens constans s32  LICHEN[III] = { 176, 164, 132 };
                Superficies* s = superficies_creare(piscina, LATUS);
                        s32  x;
                        s32  y;
                        s32  c;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            s32 columna = x >> VI;
            s32 a_medio = (x & LXIII) - XXXII;
            s32 convexus;
            s32 mota;
            s32 ordo;
            s32 v;
            s32 semi;
            s32 altitudo;
            s32 tonus;
            s32 maculae  = fixus_moles(x * PIXELUM, y * PIXELUM, III,
                IV, semen + RIVUS_LICHEN);
            s32 color[III];
            i32 signum;

            a_medio   = a_medio < ZEPHYRUM ? -a_medio : a_medio;
            /* imbrices non ad lineam iacent */
            mota      = (y + (s32)(fixus_dispersio((i32)columna, VII,
                semen + RIVUS_TEGULAE) % XX)) & (LATUS - I);
            v         = mota & (CXXVIII - I);
            semi      = XX + v * V / CXXVIII;
            convexus  = a_medio < semi ? I : ZEPHYRUM;
            si (!convexus)
            {
                /* canalis: ordines dimidio moti */
                mota  = (y + LXIV) & (LATUS - I);
                v     = mota & (CXXVIII - I);
            }
            ordo    = mota >> VII;
            signum  = fixus_dispersio((i32)(columna * II + convexus),
                (i32)ordo, semen + RIVUS_TEGULAE);
            tonus   = C_PARTES(78) + (s32)((signum >> VIII) & 0x3FFFu);
            si (convexus)
            {
                s32 u = a_medio * FIXUS_UNUM / semi;
                s32 r = (s32)fixus_radix((i64)(FIXUS_UNUM
                    - fixus_duc(u, u)) << XVI);

                altitudo  = C_PARTES(42) + r * XLV / C + v * C_PARTES(8)
                    / CXXVIII;
                tonus     = fixus_duc(tonus, C_PARTES(70) + r * XXX
                    / C);
            }
            alioquin
            {
                altitudo  = C_PARTES(12);
                tonus     = fixus_duc(tonus, C_PARTES(46));
            }
            /* sub labro tegulae superioris umbra */
            si (v < XIV)
            {
                tonus = fixus_duc(tonus, C_PARTES(56)
                    + v * C_PARTES(3));
            }
            per (c = ZEPHYRUM; c < III; c++)
            {
                color[c] = fixus_coge(fixus_duc(_octetus(
                    COLORES[signum & III][c]), tonus), ZEPHYRUM,
                        FIXUS_UNUM);
            }
            superficies_miscere(s, (i32)x, (i32)y, color, altitudo,
                C_PARTES(94), convexus ? FIXUS_UNUM : C_PARTES(55),
                    FIXUS_UNUM);
            per (c = ZEPHYRUM; c < III; c++)
            {
                color[c] = fixus_duc(_octetus(LICHEN[c]), tonus);
            }
            superficies_miscere(s, (i32)x, (i32)y, color, altitudo,
                FIXUS_UNUM, convexus ? FIXUS_UNUM : C_PARTES(55),
                    fixus_duc(C_PARTES(60), fixus_gradatio(
                        C_PARTES(55), C_PARTES(72), maculae)));
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * XXVI / M, piscina, exitus);
}


/* ==================================================
 * Via et lignum
 * ================================================== */

/* opus ipsum ut stratum: color per locum mutatur */
interior b32
_viam_generare (
           Piscina* piscina,
    constans Imago* opus,
               i32  semen,
             Imago* exitus)
{
    s32 x;
    s32 y;
    s32 c;

    si (!_imaginem_transcribere(piscina, opus, exitus))
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            i8* p = exitus->pixela + ((memoriae_index)y * LATUS
                + (memoriae_index)x) * IV;
            s32 a_medio = x < LATUS / II ? LATUS / II - x : x - LATUS
                / II;
            s32 flexus  = fixus_moles(x * PIXELUM, y * PIXELUM, IV, III,
                semen + RIVUS_VIAE);
            s32 tritum  = FIXUS_UNUM - fixus_gradatio(C_PARTES(14),
                C_PARTES(78), a_medio * PIXELUM * II + (flexus
                    - FIXUS_DIMIDIUM) / II);
            s32 tonus   = C_PARTES(84) + flexus / VI
                - fixus_duc(C_PARTES(30), tritum);

            per (c = ZEPHYRUM; c < III; c++)
            {
                p[c] = (i8)fixus_coge(fixus_duc((s32)p[c], tonus),
                    ZEPHYRUM, CCLV);
            }
        }
    }
    redde VERUM;
}

interior b32
_lignum_generare (
          Piscina* piscina,
              i32  semen,
    TexturaGenita* exitus)
{
    Superficies* s = superficies_creare(piscina, LIGNI_LATUS);
            s32  x;
            s32  y;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LIGNI_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LIGNI_LATUS; x++)
        {
            /* octo asseres in tegula */
            s32 asser = x >> V;
            s32 in_eo = x & XXXI;
            s32 vena   = (fixus_strepitus(x * (FIXUS_UNUM
                / LIGNI_LATUS),
                ZEPHYRUM, CXXVIII, semen + RIVUS_LIGNI) + fixus_moles(x
                    * (FIXUS_UNUM / LIGNI_LATUS), y * (FIXUS_UNUM
                        / LIGNI_LATUS), IV, III, semen + RIVUS_LIGNI))
                            / II;
            s32 rima   = in_eo < II ? FIXUS_UNUM : ZEPHYRUM;
            s32 tonus  = C_PARTES(72) + (s32)(fixus_dispersio(
                (i32)asser, III, semen + RIVUS_LIGNI) >> XX) * II
                    + vena / VI;
            s32 color[III];

            tonus            = rima ? tonus / III : tonus;
            color[ZEPHYRUM]  = tonus;
            color[I]         = tonus;
            color[II]        = tonus;
            superficies_miscere(s, (i32)x, (i32)y, color, rima
                ? C_PARTES(20) : C_PARTES(60) + vena / X, C_PARTES(86),
                    FIXUS_UNUM, FIXUS_UNUM);
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * VIII / M, piscina, exitus);
}


/* ==================================================
 * Testa: argilla tornata et cocta. Levis, paulum inaequalis; digiti
 * figuli lineas tenues librata reliquerunt (textura proiecta: t
 * deorsum), calx ex aqua maculas pallidas
 * ================================================== */

interior b32
_testam_generare (
          Piscina* piscina,
              i32  semen,
    TexturaGenita* exitus)
{
    Superficies* s = superficies_creare(piscina, TESTAE_LATUS);
            s32  x;
            s32  y;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < TESTAE_LATUS; y++)
    {
        /* lineae: sulci inaequaliter alti */
        s32 sulcus = fixus_dispersio((i32)(y / IV), V, semen
            + RIVUS_TESTAE) % III == ZEPHYRUM && y % IV == ZEPHYRUM
            ? FIXUS_UNUM : ZEPHYRUM;

        per (x = ZEPHYRUM; x < TESTAE_LATUS; x++)
        {
            s32 p_x = x * (FIXUS_UNUM / TESTAE_LATUS);
            s32 p_y = y * (FIXUS_UNUM / TESTAE_LATUS);
            s32 unda  = fixus_moles(p_x, p_y, IV, III, semen
                + RIVUS_TESTAE);
            s32 calx  = fixus_gradatio(C_PARTES(58), C_PARTES(82),
                fixus_moles(p_x, p_y, III, III, semen + RIVUS_CALCIS));
            s32 tonus = C_PARTES(92) + unda / X - sulcus / XIV;
            s32 color[III];

            color[ZEPHYRUM]  = fixus_duc(C_PARTES(82), tonus);
            color[I]         = fixus_duc(C_PARTES(72), tonus);
            color[II]        = fixus_duc(C_PARTES(68), tonus);
            superficies_miscere(s, (i32)x, (i32)y, color, C_PARTES(50)
                + unda / V - sulcus / V, C_PARTES(88), FIXUS_UNUM,
                FIXUS_UNUM);
            color[ZEPHYRUM]  = C_PARTES(90);
            color[I]         = C_PARTES(96);
            color[II]        = FIXUS_UNUM;
            superficies_miscere(s, (i32)x, (i32)y, color, C_PARTES(50)
                + unda / V - sulcus / V, C_PARTES(96), FIXUS_UNUM,
                calx * V / X);
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * VI / M, piscina, exitus);
}

b32
oppidum_materiam_generare (

            Piscina* piscina,
     constans Imago* petra,
                i32  semen,
     OppidumMateria* exitus)
{
          TexturaGenita  opus;
    MuriMateriaQuadrata  arcuum;
                    s32* eminentiae = NIHIL;
          TexturaGenita  t;
                Piscina* labor;
                    b32  bene;

    si (!piscina || !exitus)
    {
        redde FALSUM;
    }
    /* tabulae laboris magnae sunt: in piscina sua pereunt */
    labor = piscina_generare_dynamicum("oppidum_materia", M * M * IV);
    si (!labor)
    {
        redde FALSUM;
    }
    arcuum.lapides        = IV;
    arcuum.iunctura       = 0.025;
    arcuum.cellula        = 1.0;
    arcuum.ordo_altitudo  = 0.5;
    arcuum.inaequalitas   = 0.6;
    bene = _opus_generare(labor, petra, semen, &opus, &eminentiae)
        && _texturam_transcribere(piscina, &opus, &exitus->opus)
        && muri_materia_quadrata_generare(piscina, petra,
            petra ? 4.0f : 0.0f, semen, &arcuum, &exitus->arcuum)
        && _viam_generare(piscina, &opus.color, semen,
            &exitus->via);
    bene = bene && _tectorium_generare(labor, &opus.color, eminentiae,
        semen, piscina, exitus);
    bene = bene && _tegulas_generare(labor, semen, &t)
        && _texturam_transcribere(piscina, &t, &exitus->tegulae)
        && _lignum_generare(labor, semen, &t)
        && _texturam_transcribere(piscina, &t, &exitus->lignum)
        && _testam_generare(labor, semen, &t)
        && _texturam_transcribere(piscina, &t, &exitus->testa);
    exitus->semen = semen;
    piscina_destruere(labor);
    redde bene;
}
