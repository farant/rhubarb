/* granitum_superficies.c - vide granitum_superficies.h */
#include "granitum_superficies.h"
#include "granitum.h"
#include "superficies.h"
#include "fixus.h"

#define UNUM      FIXUS_UNUM
#define DIMIDIUM  FIXUS_DIMIDIUM

#define RIVUS_GRANA      I
#define RIVUS_MAGNA      II
#define RIVUS_MINERALE   III
#define RIVUS_CRYSTALLI  IV
#define RIVUS_TONI       V
#define RIVUS_MINORA     VI

#define TEGULA_MINIMA  6.0f
#define TEGULA_MAXIMA  480.0f

/* grana obscura et mica MINORA sunt quam clara: in cellulis
 * dimidiae mensurae sedent (laminae angulosae), et cellula minor
 * electa clarum sub se tegit. Pars superficiei = pars electionis.
 * Prisma viride breve in cellula minore: dimidia longitudo et
 * latitudo; electio tanto crebrior quanto prisma cellula minus */
#define PRISMA_LONGUM    ((UNUM * XLVIII) / C)
#define PRISMA_LATUM     ((UNUM * XXIV) / C)
#define AREA_PRISMATIS   0.44f

/* crystallus magnus: tabula longa. Dimidia longitudo in cellulis;
 * cellula 1.1 mensurae crystalli lata est. AREA: pars cellulae quam
 * tabula media tenet (cum variatione mensurae et forma; mensum in
 * imaginibus). Cellula tabulam unam capit, ergo DUO ordines
 * crystallorum pinguntur, quisque dimidia parte petita: ita pars
 * 0.4 documenti attingitur */
#define CRYSTALLUS_DIMIDIUS  ((UNUM * XLV) / C)
#define CRYSTALLI_SPATIUM    1.1f
#define AREA_CRYSTALLI       0.30f

/* cosinus XXXII directionum; sinus est cosinus VIII ante */
hic_manens constans s32 COSINUS[XXXII] = {
    65536, 64277, 60547, 54491, 46341, 36410, 25080, 12785, 0,
    -12785, -25080, -36410, -46341, -54491, -60547, -64277, -65536,
    -64277, -60547, -54491, -46341, -36410, -25080, -12785, 0, 12785,
    25080, 36410, 46341, 54491, 60547, 64277
};

/* asperitas et altitudo cuiusque mineralis (ordo
 * GRANITUM_MINERALE_*): quarzum vitreum et eminens, feldspata
 * hebetia, obscura depressa, mica nitens */
hic_manens constans s32 ASPERITAS[GRANITUM_MINERALIA_COLORATA] = {
    19661, 45875, 49152, 36045, 36045, 14418
};

hic_manens constans s32 ALTITUDO[GRANITUM_MINERALIA_COLORATA] = {
    40632, 32768, 30802, 23593, 24904, 27525
};

nomen structura {
    s32 colores[GRANITUM_MINERALIA_COLORATA][III];
    s32 medius[III];
    s32 asperitas_media;
    s32 limen_obscurum;      /* electio cellulae: infra hoc obscura */
    s32 limen_micae;         /* infra hoc mica */
    s32 limen_quarzi;        /* inter clara: infra hoc quarzum */
    s32 limen_orthoclasii;   /* infra hoc orthoclasium */
    i32 genus;               /* 2.2.4 */
    i32 periodus;            /* grana per tegulam */
    i32 periodus_magna;      /* grana maiora (aequalitas minor) */
    i32 periodus_minor;      /* laminae obscurae et mica */
    s32 mixtura;             /* pars cellularum magnarum electarum */
    s32 discrimen;           /* [0, UNUM] */
    i32 periodus_crystallorum;
    s32 probabilitas;        /* cellula crystallum tenet */
    s32 ordo;                /* 2.3.5 */
    b32 orae;                /* 2.3.6 */
    i32 directio;            /* directio communis, 0 .. XXXI */
    i32 semen;
    i32 latus;
} Petra;

interior f32
_valor (
    constans f32* valores,
             i32  index)
{
    constans GenitorParametrum* p = &GRANITUM_FAMILIA.parametra[index];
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

interior b32
_latus_bonum (
    i32 latus)
{
    redde latus >= TEXTURA_GENITA_LATUS_MINIMUM
        && latus <= TEXTURA_GENITA_LATUS_MAXIMUM
        && (latus & (latus - I)) == ZEPHYRUM;
}

interior f32
_tegula (
    f32 tegula)
{
    si (!(tegula > TEGULA_MINIMA))
    {
        redde TEGULA_MINIMA;
    }
    redde tegula > TEGULA_MAXIMA ? TEGULA_MAXIMA : tegula;
}

/* cellulae per tegulam pro re 'mensura' pollicum lata, intra
 * [imum, summum]; *vera quot essent sine finibus */
interior i32
_periodus (
    f32  tegula,
    f32  mensura,
    i32  imum,
    i32  summum,
    f32* vera)
{
    f32 p = tegula / mensura;
    i32 n = (i32)(p + 0.5f);

    *vera = p;
    si (n < imum)
    {
        redde imum;
    }
    redde n > summum ? summum : n;
}

vacuum
granitum_superficies_ordinaria (
                  constans f32* valores,
    GranitumSuperficiesPetitio* petitio)
{
    si (!petitio)
    {
        redde;
    }
    petitio->valores  = valores;
    petitio->semen    = ZEPHYRUM;
    petitio->latus    = GRANITUM_SUPERFICIES_LATUS;
    petitio->tegula   = GRANITUM_SUPERFICIES_TEGULA;
    petitio->strata   = GRANITUM_STRATA_OMNIA;
}

i32
granitum_superficies_grana (
    constans GranitumSuperficiesPetitio* petitio,
                                    f32* discrimen)
{
    f32 vera;
    i32 n;

    si (!petitio || !petitio->valores || !_latus_bonum(petitio->latus))
    {
        redde ZEPHYRUM;
    }
    n = _periodus(_tegula(petitio->tegula),
        _valor(petitio->valores, GRANITUM_GRANUM), II,
        petitio->latus / II, &vera);
    si (discrimen)
    {
        *discrimen = (f32)n < vera ? (f32)n / vera : 1.0f;
    }
    redde n;
}

interior vacuum
_petram_parare (
    constans GranitumSuperficiesPetitio* p,
                                  Petra* petra)
{
    constans f32* v = p->valores;
             f32  derivata[GENITOR_DERIVATA_MAXIMA];
             f32  colores[GRANITUM_MINERALIA_COLORATA][III];
             f32  medius[III];
             f32  valores[GRANITUM_PARAMETRA];
             f32  obscura;
             f32  mica;
             f32  clara;
             f32  discrimen;
             f32  vera;
             f32  tegula = _tegula(p->tegula);
             i32  k;
             i32  n;

    per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA; k++)
    {
        valores[k] = _valor(v, k);
    }
    GRANITUM_FAMILIA.derivare(valores, derivata);
    granitum_colores(valores, colores);
    granitum_color_medius(valores, medius);
    petra->asperitas_media = ZEPHYRUM;
    per (n = ZEPHYRUM; n < GRANITUM_MINERALIA_COLORATA; n++)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            petra->colores[n][k] = _fixum(colores[n][k] / 255.0f);
        }
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        petra->medius[k] = _fixum(medius[k] / 255.0f);
    }
    per (k = ZEPHYRUM; k < GRANITUM_MINERALIA; k++)
    {
        /* obscura ambo eandem asperitatem habent: index III valet */
        petra->asperitas_media += fixus_duc(_fixum(derivata[k]),
            ASPERITAS[k < IV ? k : GRANITUM_MINERALE_MICA]);
    }

    /* electio cellularum minorum: pars ipsa; prisma viride minus
     * est quam cellula, ergo crebrius eligitur. Genus mixtum: dimidia
     * obscurorum prismata */
    petra->genus  = (i32)(valores[GRANITUM_GENUS_OBSCURORUM] + 0.5f);
    obscura       = derivata[GRANITUM_OBSCURA];
    si (petra->genus == I)
    {
        obscura /= AREA_PRISMATIS;
    }
    alioquin si (petra->genus >= II)
    {
        obscura = obscura * 0.5f + obscura * 0.5f / AREA_PRISMATIS;
    }
    mica     = derivata[GRANITUM_MICA];
    clara = derivata[GRANITUM_QUARZUM] + derivata[GRANITUM_ORTHOCLASIUM]
        + derivata[GRANITUM_PLAGIOCLASIUM];
    petra->limen_obscurum  = _fixum(obscura);
    petra->limen_micae     = _fixum(obscura + mica);
    petra->limen_quarzi       = _fixum(derivata[GRANITUM_QUARZUM]
        / clara);
    petra->limen_orthoclasii  = _fixum((derivata[GRANITUM_QUARZUM]
        + derivata[GRANITUM_ORTHOCLASIUM]) / clara);

    petra->periodus   = (i32)granitum_superficies_grana(p, &discrimen);
    petra->discrimen  = _fixum(discrimen);
    petra->periodus_magna  = petra->periodus / III < II ? II
        : petra->periodus / III;
    petra->mixtura = _fixum((1.0f - valores[GRANITUM_AEQUALITAS])
        * 0.5f);
    petra->periodus_minor  = petra->periodus * II > p->latus / II
        ? petra->periodus : petra->periodus * II;

    petra->periodus_crystallorum = _periodus(tegula,
        valores[GRANITUM_CRYSTALLI_MENSURA] * CRYSTALLI_SPATIUM, I,
        p->latus / IV, &vera);
    petra->probabilitas = _fixum(valores[GRANITUM_CRYSTALLI]
        / (AREA_CRYSTALLI * 2.0f));
    petra->ordo   = _fixum(valores[GRANITUM_CRYSTALLI_ORDO]);
    petra->orae   = valores[GRANITUM_ORAE] >= 0.5f;
    petra->semen  = p->semen * 7919u;
    petra->directio  = fixus_dispersio(petra->semen, XLI,
        RIVUS_CRYSTALLI) & 31u;
    petra->latus     = p->latus;
}

/* locus in coordinatas directionis 'index' versus */
interior vacuum
_vertere (
    s32  a_x,
    s32  a_y,
    i32  index,
    s32* longe,
    s32* late)
{
    s32 c = COSINUS[index & 31u];
    s32 s = COSINUS[(index + XXIV) & 31u];

    *longe  = fixus_duc(a_x, c) + fixus_duc(a_y, s);
    *late   = fixus_duc(a_y, c) - fixus_duc(a_x, s);
}

interior s32
_absolutum (
    s32 v)
{
    redde v < ZEPHYRUM ? -v : v;
}

/* stratum mineralium: granum sub loco (u, v) */
interior vacuum
_stratum_mineralium (
    constans Petra* petra,
       Superficies* s,
               i32  x,
               i32  y,
               s32  u,
               s32  v)
{
    i32 semen = petra->semen;
    s32 prima;
    s32 secunda;
    i32 signum;
    s32 a_x;
    s32 a_y;
    s32 electio;
    s32 inter_clara;
    s32 tonus;
    s32 margo;
    s32 color[III];
    s32 altitudo;
    s32 asperitas;
    i32 minerale;
    i32 k;

    fixus_cellulae(u, v, petra->periodus, semen + RIVUS_GRANA, &prima,
        &secunda, &signum, &a_x, &a_y);
    si (petra->mixtura > ZEPHYRUM)
    {
        s32 prima_m;
        s32 secunda_m;
        i32 signum_m;
        s32 m_x;
        s32 m_y;

        fixus_cellulae(u, v, petra->periodus_magna,
            semen + RIVUS_MAGNA, &prima_m, &secunda_m, &signum_m, &m_x,
            &m_y);
        si (fixus_fortuitum(signum_m, I, semen + RIVUS_MAGNA)
            < petra->mixtura)
        {
            prima    = prima_m;
            secunda  = secunda_m;
            signum   = signum_m + 0x40000000u;
            a_x      = m_x;
            a_y      = m_y;
        }
    }
    inter_clara  = fixus_fortuitum(signum, IX, semen + RIVUS_MINERALE);
    minerale     = inter_clara < petra->limen_quarzi
        ? GRANITUM_MINERALE_QUARZUM
        : inter_clara < petra->limen_orthoclasii
            ? GRANITUM_MINERALE_ORTHOCLASIUM
            : GRANITUM_MINERALE_PLAGIOCLASIUM;
    si (petra->limen_micae > ZEPHYRUM)
    {
        s32 prima_m;
        s32 secunda_m;
        i32 signum_m;
        s32 m_x;
        s32 m_y;

        fixus_cellulae(u, v, petra->periodus_minor,
            semen + RIVUS_MINORA, &prima_m, &secunda_m, &signum_m,
            &m_x, &m_y);
        electio = fixus_fortuitum(signum_m, III,
            semen + RIVUS_MINERALE);
        si (electio < petra->limen_obscurum)
        {
            b32 viride = petra->genus == I || (petra->genus >= II
                && (fixus_dispersio(signum_m, XXXI,
                    semen + RIVUS_MINERALE) & I));

            si (!viride)
            {
                minerale = GRANITUM_MINERALE_NIGRUM_FOLIATUM;
            }
            alioquin
            {
                /* prisma breve directione fortuita */
                s32 longe;
                s32 late;

                _vertere(m_x, m_y, fixus_dispersio(signum_m, XXXIII,
                    semen + RIVUS_MINERALE), &longe, &late);
                si (   _absolutum(longe) < PRISMA_LONGUM
                    && _absolutum(late) < PRISMA_LATUM)
                {
                    minerale = GRANITUM_MINERALE_NIGRUM_VIRIDE;
                }
            }
        }
        alioquin si (electio < petra->limen_micae)
        {
            minerale = GRANITUM_MINERALE_MICA;
        }
        si (minerale > GRANITUM_MINERALE_PLAGIOCLASIUM)
        {
            /* granum minus suum marginem et tonum habet */
            prima    = prima_m;
            secunda  = secunda_m;
            signum   = signum_m + 0x20000000u;
        }
    }

    tonus = fixus_fortuitum(signum, V, semen + RIVUS_MINERALE)
        - DIMIDIUM;
    /* margo grani paulo obscurior et depressus */
    margo = UNUM - fixus_gradatio(ZEPHYRUM, UNUM / VI,
        secunda - prima);
    per (k = ZEPHYRUM; k < III; k++)
    {
        /* tonus cuiusque grani: +- 7 centesimae; quarzum, quod
         * translucet, +- 12 */
        s32 c = fixus_duc(petra->colores[minerale][k], UNUM
            + fixus_duc(tonus, minerale == GRANITUM_MINERALE_QUARZUM
                ? (UNUM * XXIV) / C : (UNUM * XIV) / C));

        c         = fixus_duc(c, UNUM - fixus_duc(margo, UNUM / X));
        color[k]  = fixus_misce(petra->medius[k], c, petra->discrimen);
    }
    altitudo   = ALTITUDO[minerale] + fixus_duc(tonus, UNUM / X)
        - fixus_duc(margo, (UNUM * XII) / C);
    altitudo   = fixus_misce(DIMIDIUM, altitudo, petra->discrimen);
    asperitas  = fixus_misce(petra->asperitas_media,
        ASPERITAS[minerale], petra->discrimen);
    superficies_miscere(s, x, y, color, altitudo, asperitas,
        UNUM - fixus_duc(fixus_duc(margo, UNUM / IV),
            petra->discrimen), UNUM);
}

/* stratum crystallorum magnorum: tabula orthoclasii (aut rotundus
 * cum ora) in cellula sua, si cellula electa est */
interior vacuum
_stratum_crystallorum (
    constans Petra* petra,
       Superficies* s,
               i32  x,
               i32  y,
               s32  u,
               s32  v,
               i32  ordo)
{
    i32 semen = petra->semen + RIVUS_CRYSTALLI + ordo * 1009u;
    s32 prima;
    s32 secunda;
    i32 signum;
    s32 a_x;
    s32 a_y;
    s32 longa;
    s32 lata;
    s32 longe;
    s32 late;
    s32 intus;
    s32 velum;
    s32 tonus;
    s32 pixelum;
    s32 color[III];
    i32 fortuita;
    i32 media;
    i32 minerale = GRANITUM_MINERALE_ORTHOCLASIUM;
    i32 k;

    fixus_cellulae(u, v, petra->periodus_crystallorum, semen, &prima,
        &secunda, &signum, &a_x, &a_y);
    si (fixus_fortuitum(signum, XXI, semen) >= petra->probabilitas)
    {
        redde;
    }
    /* mensura cuiusque: 0.7 .. 1.1; tabula 0.45 .. 0.65 lata quam
     * longa */
    longa = fixus_duc(CRYSTALLUS_DIMIDIUS, (UNUM * LXX) / C
        + fixus_duc(fixus_fortuitum(signum, XXII, semen),
            (UNUM * XL) / C));
    lata  = petra->orae ? (longa * IV) / V
        : fixus_duc(longa, (UNUM * XLV) / C
            + fixus_duc(fixus_fortuitum(signum, XXIV, semen),
                UNUM / V));
    /* directio: fortuita circum communem, ordine artata */
    fortuita  = (i32)((fixus_fortuitum(signum, XXIII, semen) >> XI)
        * (UNUM - petra->ordo)) / UNUM;
    media     = (i32)(XVI * (UNUM - petra->ordo)) / UNUM;
    _vertere(a_x, a_y, petra->directio + fortuita + XXXII - media,
        &longe, &late);
    /* latitudo pixeli in cellulis: margo lenis */
    pixelum = (s32)((UNUM * petra->periodus_crystallorum)
        / petra->latus);
    pixelum = pixelum < I ? I : pixelum;
    si (petra->orae)
    {
        s64 r_x     = ((s64)longe * UNUM) / longa;
        s64 r_y     = ((s64)late * UNUM) / lata;
        s32 radius  = (s32)fixus_radix((i64)(r_x * r_x + r_y * r_y));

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

        intus = d_x < d_y ? d_x : d_y;
        /* anguli molles: prope angulum distantia ad arcum */
        si (d_x < lata / III && d_y < lata / III && intus > ZEPHYRUM)
        {
            s32 r    = lata / III;
            s32 c_x  = r - d_x;
            s32 c_y  = r - d_y;

            intus = r - (s32)fixus_radix((i64)((s64)c_x * c_x
                + (s64)c_y * c_y));
        }
    }
    /* margo inaequalis: grana vicina in crystallum mordent */
    intus -= fixus_duc(fixus_strepitus(u, v,
        petra->periodus_crystallorum * VIII, semen + 71u),
        lata / VI);
    si (intus <= ZEPHYRUM)
    {
        redde;
    }
    velum  = fixus_gradatio(ZEPHYRUM, pixelum, intus);
    tonus  = (UNUM * CII) / C + fixus_duc(fixus_fortuitum(signum, XXV,
        semen) - DIMIDIUM, UNUM / X);
    /* geminus: dimidium alterum paulo obscurius */
    si (!petra->orae && late > ZEPHYRUM)
    {
        tonus = fixus_duc(tonus, (UNUM * XCIV) / C);
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        color[k] = fixus_duc(petra->colores[minerale][k], tonus);
    }
    superficies_miscere(s, x, y, color, (UNUM * LVIII) / C,
        (UNUM * LV) / C, UNUM, velum);
}

b32
granitum_superficies_generare (
    constans GranitumSuperficiesPetitio* petitio,
                                Piscina* piscina,
                          TexturaGenita* exitus)
{
          Petra  petra;
    Superficies* s;
            f32  derivata[GENITOR_DERIVATA_MAXIMA];
            f32  valores[GRANITUM_PARAMETRA];
            s32  passus;
            s32  vis;
            i32  x;
            i32  y;
            i32  k;

    si (   !petitio || !petitio->valores || !piscina || !exitus
        || !_latus_bonum(petitio->latus))
    {
        redde FALSUM;
    }
    s = superficies_creare(piscina, petitio->latus);
    si (!s)
    {
        redde FALSUM;
    }
    _petram_parare(petitio, &petra);
    passus = (s32)(UNUM / (s32)petitio->latus);
    per (y = ZEPHYRUM; y < petitio->latus; y++)
    {
        per (x = ZEPHYRUM; x < petitio->latus; x++)
        {
            s32 u = (s32)x * passus + passus / II;
            s32 v = (s32)y * passus + passus / II;

            si (petitio->strata & GRANITUM_STRATUM_MINERALIA)
            {
                _stratum_mineralium(&petra, s, x, y, u, v);
            }
            alioquin
            {
                superficies_miscere(s, x, y, petra.medius, DIMIDIUM,
                    petra.asperitas_media, UNUM, UNUM);
            }
            si (   (petitio->strata & GRANITUM_STRATUM_CRYSTALLI)
                && petra.probabilitas > ZEPHYRUM)
            {
                _stratum_crystallorum(&petra, s, x, y, u, v,
                    ZEPHYRUM);
                _stratum_crystallorum(&petra, s, x, y, u, v, I);
            }
            si (petitio->strata & GRANITUM_STRATUM_TONUS)
            {
                superficies_illuminare(s, x, y, UNUM + fixus_duc(
                    fixus_moles(u, v, III, III,
                        petra.semen + RIVUS_TONI) - DIMIDIUM,
                    (UNUM * VII) / C));
            }
        }
    }
    /* relevum: grana maiora asperiora (2.3.1) */
    per (k = ZEPHYRUM; k < GRANITUM_PARAMETRA; k++)
    {
        valores[k] = _valor(petitio->valores, k);
    }
    GRANITUM_FAMILIA.derivare(valores, derivata);
    vis = _fixum(0.004f + 0.012f
        * (1.0f - derivata[GRANITUM_DERIVATUM_ACIES]));
    redde superficies_finire(s, vis, piscina, exitus);
}
