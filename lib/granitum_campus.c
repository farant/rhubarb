/* granitum_campus.c - vide granitum_campus.h
 *
 * Strata eadem ac lib/granitum_superficies.c (tegula plana), in
 * spatium translata: cellulae Worley trium dimensionum, tabulae
 * crystallorum ut parallelepipeda, prisma viride ut cylindrus. */
#include "granitum_campus.h"
#include "fixus.h"

#define UNUM      FIXUS_UNUM
#define DIMIDIUM  FIXUS_DIMIDIUM
#define POLLEX    GRANITUM_CAMPUS_POLLEX

#define RIVUS_GRANA      I
#define RIVUS_MAGNA      II
#define RIVUS_MINERALE   III
#define RIVUS_CRYSTALLI  IV
#define RIVUS_TONI       V
#define RIVUS_MINORA     VI

#define TEXELLUM_MINIMUM  0.01f
#define TEXELLUM_MAXIMUM  24.0f

/* prisma viride: cylindrus brevis in cellula minore (dimidia
 * longitudo et radius, in cellulis). PARS: pars voluminis cellulae
 * quam tenet (mensa in probatione); electio tanto crebrior */
#define PRISMA_LONGUM   ((UNUM * L) / C)
#define PRISMA_RADIUS   ((UNUM * XXX) / C)
#define PARS_PRISMATIS  0.24f

/* crystallus magnus: tabula. Dimidia longitudo in cellulis; cellula
 * 1.1 mensurae crystalli lata est. PARS: pars voluminis cellulae
 * quam tabula media tenet (mensa in probatione) */
#define CRYSTALLUS_DIMIDIUS  ((UNUM * L) / C)
#define CRYSTALLI_SPATIUM    1.1f
#define PARS_CRYSTALLI       0.14f

/* tonus latus: periodus prima XVI pollicum (macula circa pedem) */
#define TONUS_POLLICES  16.0f

/* discrimen plenum: maculae paulo sub colores puros mineralium
 * (index Frani 5.1: maculae nimis acres saxum punctatum reddunt) */
#define DISCRIMEN_PLENUM  0.8f

/* discrimen minimum granorum texello minorum: sine eo saxum magnum
 * graniti subtilis colore uno pingitur (ut gypsum). Maculae tum
 * maiores vero sunt, sed saxum granitum manet */
#define DISCRIMEN_MINIMUM  0.4f

hic_manens constans s32 ASPERITAS[GRANITUM_MINERALIA_COLORATA] = {
    19661, 45875, 49152, 36045, 36045, 14418
};

hic_manens constans s32 ALTITUDO[GRANITUM_MINERALIA_COLORATA] = {
    40632, 32768, 30802, 23593, 24904, 27525
};

interior f32
_valor (
    constans f32* valores,
             i32  index)
{
    constans GenitorParametrum* p = &GRANITUM_FAMILIA.parametra[index];
                           f32  v = valores[index];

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

s32
granitum_campus_partes (
    f32 pollices)
{
    f32 v = pollices * (f32)POLLEX;

    si (!(v > -2.0e9f))
    {
        redde -2000000000;
    }
    si (v > 2.0e9f)
    {
        redde 2000000000;
    }
    redde (s32)(v < 0.0f ? v - 0.5f : v + 0.5f);
}

/* latus cellulae pro re 'pollices' lata: saltem I pars */
interior s32
_latus (
    f32 pollices)
{
    s32 v = granitum_campus_partes(pollices);

    redde v < I ? I : v;
}

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

interior s32
_productum (
    constans s32* a,
    constans s32* b)
{
    redde fixus_duc(a[ZEPHYRUM], b[ZEPHYRUM]) + fixus_duc(a[I], b[I])
        + fixus_duc(a[II], b[II]);
}

/* vectorem unitarium reddere; FALSUM (et nihil mutatum) si brevior
 * quam pars millesima */
interior b32
_normalizare (
    s32* v)
{
    s32 longitudo = (s32)fixus_radix((i64)((s64)v[ZEPHYRUM]
        * v[ZEPHYRUM] + (s64)v[I] * v[I] + (s64)v[II] * v[II]));
    i32 k;

    si (longitudo < UNUM / M)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        v[k] = (s32)(((s64)v[k] * UNUM) / longitudo);
    }
    redde VERUM;
}

/* vector fortuitus, quaeque pars in [-UNUM, UNUM) */
interior vacuum
_vector (
    i32  signum,
    i32  rivus,
    i32  semen,
    s32* v)
{
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        v[k] = fixus_fortuitum(signum, rivus + k, semen) * II - UNUM;
    }
}

/* directio fortuita unitaria */
interior vacuum
_directio (
    i32  signum,
    i32  rivus,
    i32  semen,
    s32* v)
{
    _vector(signum, rivus, semen, v);
    si (!_normalizare(v))
    {
        v[ZEPHYRUM]  = UNUM;
        v[I]         = v[II] = ZEPHYRUM;
    }
}

interior vacuum
_crux (
    constans s32* a,
    constans s32* b,
             s32* c)
{
    c[ZEPHYRUM]  = fixus_duc(a[I], b[II]) - fixus_duc(a[II], b[I]);
    c[I]         = fixus_duc(a[II], b[ZEPHYRUM])
        - fixus_duc(a[ZEPHYRUM], b[II]);
    c[II]        = fixus_duc(a[ZEPHYRUM], b[I])
        - fixus_duc(a[I], b[ZEPHYRUM]);
}

b32
granitum_campus_parare (
      constans f32* v,
               i32  semen,
               f32  texellum,
               i32  strata,
    GranitumCampus* campus)
{
    f32 derivata[GENITOR_DERIVATA_MAXIMA];
    f32 colores[GRANITUM_MINERALIA_COLORATA][III];
    f32 medius[III];
    f32 valores[GRANITUM_PARAMETRA];
    f32 obscura;
    f32 clara;
    f32 granum;
    f32 pictum;
    i32 k;
    i32 n;

    si (!v || !campus)
    {
        redde FALSUM;
    }
    si (!(texellum > TEXELLUM_MINIMUM))
    {
        texellum = TEXELLUM_MINIMUM;
    }
    si (texellum > TEXELLUM_MAXIMUM)
    {
        texellum = TEXELLUM_MAXIMUM;
    }
    per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA; k++)
    {
        valores[k] = _valor(v, k);
    }
    GRANITUM_FAMILIA.derivare(valores, derivata);
    granitum_colores(valores, colores);
    granitum_color_medius(valores, medius);
    campus->asperitas_media = ZEPHYRUM;
    per (n = ZEPHYRUM; n < GRANITUM_MINERALIA_COLORATA; n++)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            campus->colores[n][k] = _fixum(colores[n][k] / 255.0f);
        }
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        campus->medius[k] = _fixum(medius[k] / 255.0f);
    }
    per (k = ZEPHYRUM; k < GRANITUM_MINERALIA; k++)
    {
        campus->asperitas_media += fixus_duc(_fixum(derivata[k]),
            ASPERITAS[k < IV ? k : GRANITUM_MINERALE_MICA]);
    }

    campus->genus  = (i32)(valores[GRANITUM_GENUS_OBSCURORUM] + 0.5f);
    obscura        = derivata[GRANITUM_OBSCURA];
    si (campus->genus == I)
    {
        obscura /= PARS_PRISMATIS;
    }
    alioquin si (campus->genus >= II)
    {
        obscura = obscura * 0.5f + obscura * 0.5f / PARS_PRISMATIS;
    }
    clara = derivata[GRANITUM_QUARZUM] + derivata[GRANITUM_ORTHOCLASIUM]
        + derivata[GRANITUM_PLAGIOCLASIUM];
    campus->limen_obscurum  = _fixum(obscura);
    campus->limen_micae     = _fixum(obscura + derivata[GRANITUM_MICA]);
    campus->limen_quarzi       = _fixum(derivata[GRANITUM_QUARZUM]
        / clara);
    campus->limen_orthoclasii  = _fixum((derivata[GRANITUM_QUARZUM]
        + derivata[GRANITUM_ORTHOCLASIUM]) / clara);

    /* granum pictum: saltem duo texella */
    granum = valores[GRANITUM_GRANUM];
    pictum = granum < texellum * 2.0f ? texellum * 2.0f : granum;
    campus->granum = _latus(pictum);
    campus->discrimen = _fixum(DISCRIMEN_PLENUM
        * (granum / pictum < DISCRIMEN_MINIMUM ? DISCRIMEN_MINIMUM
            : granum / pictum));
    campus->granum_magnum = _latus(pictum * 3.0f);
    campus->granum_minus   = _latus(pictum * 0.5f < texellum * 2.0f
        ? pictum : pictum * 0.5f);
    campus->mixtura = _fixum((1.0f - valores[GRANITUM_AEQUALITAS])
        * 0.5f);

    campus->crystallus = _latus(valores[GRANITUM_CRYSTALLI_MENSURA]
        * CRYSTALLI_SPATIUM);
    campus->probabilitas = _fixum(valores[GRANITUM_CRYSTALLI]
        / (PARS_CRYSTALLI * (f32)GRANITUM_CAMPUS_ORDINES));
    campus->ordo   = _fixum(valores[GRANITUM_CRYSTALLI_ORDO]);
    campus->orae   = valores[GRANITUM_ORAE] >= 0.5f;
    campus->semen  = semen * 7919u;
    _directio(campus->semen, XLI, RIVUS_CRYSTALLI, campus->directio);
    campus->tonus    = _latus(TONUS_POLLICES);
    campus->pixelum  = _latus(texellum);
    campus->strata   = strata;
    campus->eminentia  = (0.004f + 0.012f
        * (1.0f - derivata[GRANITUM_DERIVATUM_ACIES])) * 48.0f;
    redde VERUM;
}

/* cellulae Worley lateris 'latus' sub loco */
interior vacuum
_cellulae (
    constans s32* locus,
             s32  latus,
             i32  semen,
             s32* prima,
             s32* secunda,
             i32* signum,
             s32* a)
{
    s32 cella[III];
    s32 pars[III];
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        fixus_cellam(locus[k], latus, &cella[k], &pars[k]);
    }
    fixus_cellulae_spatii(cella, pars, semen, prima, secunda, signum,
        a);
}

interior s32
_strepitus (
    constans s32* locus,
             s32  latus,
             i32  semen)
{
    s32 cella[III];
    s32 pars[III];
    i32 k;

    per (k = ZEPHYRUM; k < III; k++)
    {
        fixus_cellam(locus[k], latus, &cella[k], &pars[k]);
    }
    redde fixus_strepitus_spatii(cella, pars, semen);
}

/* stratum mineralium: granum sub loco */
interior vacuum
_stratum_mineralium (
    constans GranitumCampus* campus,
               constans s32* locus,
        GranitumCampusValor* valor)
{
    i32 semen = campus->semen;
    s32 prima;
    s32 secunda;
    i32 signum;
    s32 a[III];
    s32 electio;
    s32 inter_clara;
    s32 tonus;
    s32 margo;
    i32 minerale;
    i32 k;

    _cellulae(locus, campus->granum, semen + RIVUS_GRANA, &prima,
        &secunda, &signum, a);
    si (campus->mixtura > ZEPHYRUM)
    {
        s32 prima_m;
        s32 secunda_m;
        i32 signum_m;
        s32 m[III];

        _cellulae(locus, campus->granum_magnum, semen + RIVUS_MAGNA,
            &prima_m, &secunda_m, &signum_m, m);
        si (fixus_fortuitum(signum_m, I, semen + RIVUS_MAGNA)
            < campus->mixtura)
        {
            prima    = prima_m;
            secunda  = secunda_m;
            signum   = signum_m ^ 0x40000000u;
        }
    }
    inter_clara  = fixus_fortuitum(signum, IX, semen + RIVUS_MINERALE);
    minerale     = inter_clara < campus->limen_quarzi
        ? GRANITUM_MINERALE_QUARZUM
        : inter_clara < campus->limen_orthoclasii
            ? GRANITUM_MINERALE_ORTHOCLASIUM
            : GRANITUM_MINERALE_PLAGIOCLASIUM;
    si (campus->limen_micae > ZEPHYRUM)
    {
        s32 prima_m;
        s32 secunda_m;
        i32 signum_m;
        s32 m[III];

        _cellulae(locus, campus->granum_minus, semen + RIVUS_MINORA,
            &prima_m, &secunda_m, &signum_m, m);
        electio = fixus_fortuitum(signum_m, III,
            semen + RIVUS_MINERALE);
        si (electio < campus->limen_obscurum)
        {
            b32 viride = campus->genus == I || (campus->genus >= II
                && (fixus_dispersio(signum_m, XXXI,
                    semen + RIVUS_MINERALE) & I));

            si (!viride)
            {
                minerale = GRANITUM_MINERALE_NIGRUM_FOLIATUM;
            }
            alioquin
            {
                /* prisma breve directione fortuita: cylindrus */
                s32 d[III];
                s32 longe;
                s64 radius;

                _directio(signum_m, XXXIII, semen + RIVUS_MINERALE, d);
                longe   = _productum(m, d);
                radius  = (s64)m[ZEPHYRUM] * m[ZEPHYRUM]
                    + (s64)m[I] * m[I] + (s64)m[II] * m[II]
                    - (s64)longe * longe;
                si (   _absolutum(longe) < PRISMA_LONGUM
                    && radius < (s64)PRISMA_RADIUS * PRISMA_RADIUS)
                {
                    minerale = GRANITUM_MINERALE_NIGRUM_VIRIDE;
                }
            }
        }
        alioquin si (electio < campus->limen_micae)
        {
            minerale = GRANITUM_MINERALE_MICA;
        }
        si (minerale > GRANITUM_MINERALE_PLAGIOCLASIUM)
        {
            prima    = prima_m;
            secunda  = secunda_m;
            signum   = signum_m ^ 0x20000000u;
        }
    }

    tonus = fixus_fortuitum(signum, V, semen + RIVUS_MINERALE)
        - DIMIDIUM;
    margo = UNUM - fixus_gradatio(ZEPHYRUM, UNUM / VI,
        secunda - prima);
    per (k = ZEPHYRUM; k < III; k++)
    {
        s32 c = fixus_duc(campus->colores[minerale][k], UNUM
            + fixus_duc(tonus, minerale == GRANITUM_MINERALE_QUARZUM
                ? (UNUM * XXIV) / C : (UNUM * XIV) / C));

        c = fixus_duc(c, UNUM - fixus_duc(margo, UNUM / X));
        valor->color[k] = fixus_misce(campus->medius[k], c,
            campus->discrimen);
    }
    valor->altitudo = fixus_misce(DIMIDIUM, ALTITUDO[minerale]
        + fixus_duc(tonus, UNUM / X) - fixus_duc(margo,
            (UNUM * XII) / C), campus->discrimen);
    valor->asperitas  = fixus_misce(campus->asperitas_media,
        ASPERITAS[minerale], campus->discrimen);
    valor->apertura   = UNUM - fixus_duc(fixus_duc(margo, UNUM / IV),
        campus->discrimen);
}

/* stratum crystallorum magnorum: tabula orthoclasii (aut ovum cum
 * ora) in cellula sua, si cellula electa est */
interior vacuum
_stratum_crystallorum (
    constans GranitumCampus* campus,
               constans s32* locus,
                        i32  ordo,
        GranitumCampusValor* valor)
{
    i32 semen = campus->semen + RIVUS_CRYSTALLI + ordo * 1009u;
    s32 motus[III];
    s32 prima;
    s32 secunda;
    i32 signum;
    s32 a[III];
    s32 d[III];
    s32 e[III];
    s32 f[III];
    s32 fortuitus[III];
    s32 longa;
    s32 lata;
    s32 crassa;
    s32 longe;
    s32 late;
    s32 alte;
    s32 intus;
    s32 velum;
    s32 tonus;
    s32 pixelum;
    i32 minerale = GRANITUM_MINERALE_ORTHOCLASIUM;
    i32 k;

    /* quisque ordo rete suum, dimidia cellula motum */
    per (k = ZEPHYRUM; k < III; k++)
    {
        motus[k] = locus[k] + (s32)(ordo * (i32)(k + I))
            * (campus->crystallus / III);
    }
    _cellulae(motus, campus->crystallus, semen, &prima, &secunda,
        &signum, a);
    si (fixus_fortuitum(signum, XXI, semen) >= campus->probabilitas)
    {
        redde;
    }
    longa = fixus_duc(CRYSTALLUS_DIMIDIUS, (UNUM * LXX) / C
        + fixus_duc(fixus_fortuitum(signum, XXII, semen),
            (UNUM * XL) / C));
    lata = campus->orae ? (longa * IV) / V
        : fixus_duc(longa, (UNUM * L) / C
            + fixus_duc(fixus_fortuitum(signum, XXIV, semen),
                UNUM / V));
    crassa = campus->orae ? lata : (longa * XLV) / C;

    /* axis longus: fortuitus, ordine ad directionem communem
     * tractus */
    _directio(signum, L, semen, fortuitus);
    per (k = ZEPHYRUM; k < III; k++)
    {
        d[k] = fixus_misce(fortuitus[k], campus->directio[k],
            campus->ordo);
    }
    si (!_normalizare(d))
    {
        d[ZEPHYRUM]  = campus->directio[ZEPHYRUM];
        d[I]         = campus->directio[I];
        d[II]        = campus->directio[II];
    }
    _directio(signum, LX, semen, fortuitus);
    _crux(d, fortuitus, e);
    si (!_normalizare(e))
    {
        /* fortuitus axi parallelus: axis alius certe non est */
        fortuitus[ZEPHYRUM]  = d[I];
        fortuitus[I]         = d[II];
        fortuitus[II]        = d[ZEPHYRUM] + UNUM;
        _crux(d, fortuitus, e);
        (vacuum)_normalizare(e);
    }
    _crux(d, e, f);
    longe  = _productum(a, d);
    late   = _productum(a, e);
    alte   = _productum(a, f);

    pixelum = (s32)(((s64)UNUM * campus->pixelum) / campus->crystallus);
    pixelum = pixelum < I ? I : pixelum;
    si (campus->orae)
    {
        s64 r_x = ((s64)longe * UNUM) / longa;
        s64 r_y = ((s64)late * UNUM) / lata;
        s64 r_z = ((s64)alte * UNUM) / crassa;
        s32 radius  = (s32)fixus_radix((i64)(r_x * r_x + r_y * r_y
            + r_z * r_z));

        intus = fixus_duc(UNUM - radius, lata);
        si (radius > (UNUM * LXXII) / C)
        {
            minerale = GRANITUM_MINERALE_PLAGIOCLASIUM;
        }
    }
    alioquin
    {
        s32 d_x = longa - _absolutum(longe);
        s32 d_y = lata - _absolutum(late);
        s32 d_z = crassa - _absolutum(alte);

        intus = d_x < d_y ? d_x : d_y;
        intus = d_z < intus ? d_z : intus;
    }
    /* margo inaequalis: grana vicina in crystallum mordent */
    intus -= fixus_duc(_strepitus(locus, campus->crystallus / VIII
        > I ? campus->crystallus / VIII : I, semen + 71u), lata / VI);
    si (intus <= ZEPHYRUM)
    {
        redde;
    }
    velum  = fixus_gradatio(ZEPHYRUM, pixelum, intus);
    tonus  = (UNUM * CII) / C + fixus_duc(fixus_fortuitum(signum, XXV,
        semen) - DIMIDIUM, UNUM / X);
    /* geminus: dimidium alterum paulo obscurius */
    si (!campus->orae && late > ZEPHYRUM)
    {
        tonus = fixus_duc(tonus, (UNUM * XCIV) / C);
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        valor->color[k] = fixus_misce(valor->color[k],
            fixus_duc(campus->colores[minerale][k], tonus), velum);
    }
    valor->altitudo   = fixus_misce(valor->altitudo,
        (UNUM * LVIII) / C, velum);
    valor->asperitas  = fixus_misce(valor->asperitas,
        (UNUM * LV) / C, velum);
    valor->apertura   = fixus_misce(valor->apertura, UNUM, velum);
}

vacuum
granitum_campus_legere (
    constans GranitumCampus* campus,
               constans s32* locus,
        GranitumCampusValor* valor)
{
    i32 k;

    si (!campus || !locus || !valor)
    {
        redde;
    }
    si (campus->strata & GRANITUM_CAMPUS_MINERALIA)
    {
        _stratum_mineralium(campus, locus, valor);
    }
    alioquin
    {
        valor->color[ZEPHYRUM]  = campus->medius[ZEPHYRUM];
        valor->color[I]         = campus->medius[I];
        valor->color[II]        = campus->medius[II];
        valor->altitudo         = DIMIDIUM;
        valor->asperitas        = campus->asperitas_media;
        valor->apertura         = UNUM;
    }
    si (   (campus->strata & GRANITUM_CAMPUS_CRYSTALLI)
        && campus->probabilitas > ZEPHYRUM)
    {
        per (k = ZEPHYRUM; k < GRANITUM_CAMPUS_ORDINES; k++)
        {
            _stratum_crystallorum(campus, locus, k, valor);
        }
    }
    si (campus->strata & GRANITUM_CAMPUS_TONUS)
    {
        /* tres octavae: periodus dimidiatur, pondus dimidiatur */
        s32 summa = fixus_duc(_strepitus(locus, campus->tonus,
            campus->semen + RIVUS_TONI), (UNUM * IV) / VII)
            + fixus_duc(_strepitus(locus, campus->tonus / II > I
                ? campus->tonus / II : I,
                campus->semen + RIVUS_TONI + 131u), (UNUM * II) / VII)
            + fixus_duc(_strepitus(locus, campus->tonus / IV > I
                ? campus->tonus / IV : I,
                campus->semen + RIVUS_TONI + 262u), UNUM / VII);
        s32 factor = UNUM + fixus_duc(summa - DIMIDIUM,
            (UNUM * VII) / C);

        per (k = ZEPHYRUM; k < III; k++)
        {
            valor->color[k] = fixus_coge(fixus_duc(valor->color[k],
                factor), ZEPHYRUM, UNUM);
        }
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        valor->color[k] = fixus_coge(valor->color[k], ZEPHYRUM, UNUM);
    }
    valor->altitudo   = fixus_coge(valor->altitudo, ZEPHYRUM, UNUM);
    valor->asperitas  = fixus_coge(valor->asperitas, ZEPHYRUM, UNUM);
    valor->apertura   = fixus_coge(valor->apertura, ZEPHYRUM, UNUM);
}
