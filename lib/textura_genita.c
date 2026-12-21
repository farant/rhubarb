/* textura_genita.c - vide textura_genita.h
 *
 * PUNCTUM FIXUM (fixus.h): numeri in s32 ubi UNUM = 65536.
 * Coordinatae tegulae in [0, UNUM). Producta per s64. Nullum
 * fluitans post introitum, nulla functio mathematica machinae:
 * octeti iidem ubique. */
#include "textura_genita.h"
#include "fixus.h"
#include <string.h>

#define UNUM      FIXUS_UNUM
#define DIMIDIUM  FIXUS_DIMIDIUM

#define RIVUS_MOLES     I
#define RIVUS_CELLULAE  II
#define RIVUS_FACIES    III
#define RIVUS_STRATA    IV
#define RIVUS_FLEXUS    V
#define RIVUS_GRANUM    VI
#define RIVUS_COLOR     VII
#define RIVUS_MACULAE   VIII
#define RIVUS_RIMAE     IX


interior s32
_valor (
    constans TexturaGenitaPetitio* p,
                              i32  index)
{
    f32 v = p->valores[index];

    /* NaN quoque in ZEPHYRUM cadit */
    si (!(v > 0.0f))
    {
        redde ZEPHYRUM;
    }
    si (v >= 1.0f)
    {
        redde UNUM;
    }
    redde (s32)(v * 65536.0f);
}


/* ==================================================
 * Lapis
 * ================================================== */

nomen structura {
    s32 altitudo;   /* [0, UNUM] */
    s32 rima;       /* 0 extra rimam .. UNUM in rima */
    s32 facies;     /* fortuitum fragmenti */
} Punctum;

nomen structura {
    s32 scala;
    s32 asperitas;
    s32 rimae;
    s32 strata;
    s32 granum;
    s32 claritas;
    s32 calor;
    s32 maculae;
    s32 nitor;
    i32 periodus;
    i32 semen;
} Lapis;

interior vacuum
_lapidis_punctum (
    constans Lapis* l,
               s32  x,
               s32  y,
           Punctum* exitus)
{
    s32 moles = fixus_moles(x, y, l->periodus, IV, l->semen
        + RIVUS_MOLES);
    s32 flexus = fixus_moles(x, y, l->periodus, II,
        l->semen + RIVUS_FLEXUS);
    s32 granum = (fixus_strepitus(x, y, l->periodus * XVI,
        l->semen + RIVUS_GRANUM) * II + fixus_strepitus(x, y,
        l->periodus * XXXII, l->semen + RIVUS_GRANUM + 31u)) / III;
    s32 velum = fixus_strepitus(x, y, l->periodus * II,
        l->semen + RIVUS_RIMAE);
    s32 flexa_x = (s32)(((i32)x + (i32)(flexus / VIII)) & 0xFFFFu);
    s32 flexa_y = (s32)(((i32)y + (i32)(moles / VIII)) & 0xFFFFu);
    s32 prima;
    s32 secunda;
    i32 signum;
    s32 a_x;
    s32 a_y;
    s32 facies;
    s32 planum;
    s32 rima;
    s32 fissura;
    s32 latitudo  = UNUM / XL + fixus_duc(l->rimae, UNUM / XVI);
    i32 strata    = l->periodus * II;
    s32 sv;
    i32 stratum;
    s32 intra;
    s32 gradus;
    s32 sulcus;
    s32 h;

    /* fragmenta magna: cellulae per strepitum flexae. Quodque
     * fragmentum PLANUM INCLINATUM est (facies caesa), ergo inter
     * fragmenta altitudo salit etiam ubi rima deest */
    fixus_cellulae(flexa_x, flexa_y, l->periodus,
        l->semen + RIVUS_CELLULAE, &prima, &secunda, &signum, &a_x,
        &a_y);
    facies  = fixus_fortuitum(signum, VII, l->semen + RIVUS_FACIES);
    planum  = fixus_duc(fixus_fortuitum(signum, XIII, l->semen
        + RIVUS_FACIES)
            - DIMIDIUM, a_x)
        + fixus_duc(fixus_fortuitum(signum, XVII, l->semen
        + RIVUS_FACIES)
            - DIMIDIUM, a_y);
    /* rima non ubique: velum latum eam hic aperit, illic claudit */
    rima    = UNUM - fixus_gradatio(ZEPHYRUM, latitudo, secunda
        - prima);
    rima    = fixus_duc(fixus_duc(rima, l->rimae), UNUM / IV
        + fixus_duc(fixus_gradatio((UNUM * III) / X, (UNUM * VI) / X,
        velum),
            (UNUM * III) / IV));
    /* fissurae minores intra fragmenta, rarae */
    fixus_cellulae(flexa_x, flexa_y, l->periodus * III,
        l->semen + RIVUS_CELLULAE + 53u, &prima, &secunda, &signum,
        &a_x, &a_y);
    fissura  = UNUM - fixus_gradatio(ZEPHYRUM, UNUM / XVI,
        secunda - prima);
    fissura  = fixus_duc(fixus_duc(fissura, l->rimae), fixus_gradatio(
        (UNUM * LV) / C, (UNUM * LXXV) / C, UNUM - velum));
    rima     = fixus_coge(rima + fissura / II, ZEPHYRUM, UNUM);

    /* strata: gradus iacentes strepitu flexi; sulcus tenuis sub
     * quoque gradu */
    sv       = y * (s32)strata + (flexus - DIMIDIUM) * II
        + UNUM * IV;
    stratum  = (i32)(sv / UNUM) % strata;
    intra    = sv % UNUM;
    gradus   = fixus_fortuitum(stratum, XI, l->semen + RIVUS_STRATA);
    sulcus   = fixus_duc(UNUM - fixus_gradatio(ZEPHYRUM, UNUM / X,
        intra),
        fixus_gradatio(UNUM / V, UNUM / II, moles + velum / II));

    h = fixus_duc(moles, (UNUM * XXXV) / C);
    h += fixus_duc(facies, UNUM / IV);
    h += fixus_duc(planum, (UNUM * XLV) / C);
    h += fixus_duc(fixus_duc(gradus, l->strata), (UNUM * XL) / C);
    h += fixus_duc(fixus_duc(granum - DIMIDIUM, l->granum), UNUM / X);
    h -= fixus_duc(rima, UNUM / II);
    h -= fixus_duc(fixus_duc(sulcus, l->strata), UNUM / V);
    exitus->altitudo = fixus_coge(h + UNUM / V, ZEPHYRUM, UNUM);
    exitus->rima      = fixus_coge(rima + fixus_duc(fixus_duc(sulcus,
        l->strata),
        UNUM / III), ZEPHYRUM, UNUM);
    exitus->facies    = facies;
}

interior b32
_lapidem_generare (
    constans TexturaGenitaPetitio* p,
                          Piscina* piscina,
                    TexturaGenita* exitus)
{
    hic_manens constans s32  FRIGIDUS[III]  = { 60293, 63569, 68812 };
    hic_manens constans s32  CALIDUS[III]   = { 73400, 64225, 51118 };
    hic_manens constans s32  LICHEN[III]    = { 34078, 39321, 22282 };
                      Lapis  l;
                        s32* altitudines;
                        s32* rimae;
                        i32  latus   = p->latus;
             memoriae_index  pixela  = (memoriae_index)latus * latus;
                        i32  x;
                        i32  y;
                        s32  passus = (s32)(UNUM / (s32)latus);
                        s32  vis;

    l.scala      = _valor(p, TEXTURA_LAPIS_SCALA);
    l.asperitas  = _valor(p, TEXTURA_LAPIS_ASPERITAS);
    l.rimae      = _valor(p, TEXTURA_LAPIS_RIMAE);
    l.strata     = _valor(p, TEXTURA_LAPIS_STRATA);
    l.granum     = _valor(p, TEXTURA_LAPIS_GRANUM);
    l.claritas   = _valor(p, TEXTURA_LAPIS_CLARITAS);
    l.calor      = _valor(p, TEXTURA_LAPIS_CALOR);
    l.maculae    = _valor(p, TEXTURA_LAPIS_MACULAE);
    l.nitor      = _valor(p, TEXTURA_LAPIS_NITOR);
    l.periodus   = II + (i32)((l.scala * VI + DIMIDIUM) / UNUM);
    l.semen      = p->semen * 7919u;

    altitudines = (s32*)piscina_allocare(piscina,
        pixela * magnitudo(s32));
    rimae       = (s32*)piscina_allocare(piscina,
        pixela * magnitudo(s32));
    exitus->color.pixela     = (i8*)piscina_allocare(piscina,
        pixela * IV);
    exitus->normales.pixela  = (i8*)piscina_allocare(piscina,
        pixela * IV);
    exitus->physica.pixela   = (i8*)piscina_allocare(piscina,
        pixela * IV);
    si (   !altitudines || !rimae || !exitus->color.pixela
        || !exitus->normales.pixela || !exitus->physica.pixela)
    {
        redde FALSUM;
    }
    exitus->color.latitudo     = exitus->color.altitudo     = latus;
    exitus->normales.latitudo  = exitus->normales.altitudo  = latus;
    exitus->physica.latitudo   = exitus->physica.altitudo   = latus;

    /* transitus I: altitudo, rima, color, tabula physica */
    per (y = ZEPHYRUM; y < latus; y++)
    {
        per (x = ZEPHYRUM; x < latus; x++)
        {
            memoriae_index  locus  = (memoriae_index)y * latus + x;
                       s32  u      = (s32)x * passus + passus / II;
                       s32  v      = (s32)y * passus + passus / II;
                   Punctum  q;
                       s32  lumen;
                       s32  variatio;
                       s32  macula;
                       s32  asper;
                       s32  obscuratio;
                        i8* c = &exitus->color.pixela[locus * IV];
                        i8* f = &exitus->physica.pixela[locus * IV];
                       i32  k;

            _lapidis_punctum(&l, u, v, &q);
            altitudines[locus]  = q.altitudo;
            rimae[locus]        = q.rima;

            /* claritas basis 0.22 .. 0.78; variatio lata et per
             * fragmentum; cava et rimae obscuriores */
            lumen     = (UNUM * XXII) / C
                + fixus_duc(l.claritas, (UNUM * LVI) / C);
            variatio  = fixus_moles(u, v, l.periodus, III,
                l.semen + RIVUS_COLOR);
            lumen     = fixus_duc(lumen, (UNUM * LXXXII) / C
                + fixus_duc(variatio, (UNUM * XXII) / C)
                + fixus_duc(q.facies, (UNUM * XIV) / C));
            lumen     = fixus_duc(lumen, (UNUM * LXX) / C
                + fixus_duc(q.altitudo, (UNUM * XXX) / C));
            lumen     = fixus_duc(lumen, UNUM - fixus_duc(q.rima,
                DIMIDIUM));
            /* maculae: ubi strepitus latus limen superat, in summis
             * magis quam in cavis */
            macula    = fixus_moles(u, v, l.periodus * II, III,
                l.semen + RIVUS_MACULAE);
            macula    = fixus_duc(fixus_gradatio(UNUM
                - fixus_duc(l.maculae,
                (UNUM * LX) / C) - UNUM / XX, UNUM
                    - fixus_duc(l.maculae,
                (UNUM * XXXV) / C), macula + q.altitudo / VIII),
                l.maculae > ZEPHYRUM ? UNUM : ZEPHYRUM);
            per (k = ZEPHYRUM; k < III; k++)
            {
                s32 color = fixus_duc(lumen, fixus_misce(FRIGIDUS[k],
                    CALIDUS[k],
                    l.calor));

                color = fixus_misce(color, fixus_duc(LICHEN[k], UNUM
                    / II
                    + lumen), fixus_duc(macula, (UNUM * LXX) / C));
                c[k] = fixus_octetus(color);
            }
            c[III] = CCLV;

            obscuratio = UNUM - fixus_duc(q.rima, (UNUM * LV) / C)
                - fixus_duc(UNUM - q.altitudo, UNUM / IV);
            asper      = (UNUM * XCV) / C
                - fixus_duc(fixus_duc(l.nitor, (UNUM * LXX) / C),
                    fixus_gradatio(UNUM / V, (UNUM * IV) / V,
                    q.altitudo))
                + fixus_duc(q.rima, UNUM / V)
                + fixus_duc(macula, UNUM / X);
            f[ZEPHYRUM]  = fixus_octetus(fixus_coge(obscuratio,
                (UNUM * XXX) / C,
                UNUM));
            f[I]         = fixus_octetus(fixus_coge(asper, (UNUM * XV)
                / C,
                UNUM));
            f[II]   = CCLV;
            f[III]  = CCLV;
        }
    }

    /* transitus II: relevum ex differentiis altitudinis (cum
     * repetitione). Altitudo tegulae 0.02 .. 0.12 lateris */
    vis = (UNUM * II) / C + fixus_duc(l.asperitas, UNUM / X);
    per (y = ZEPHYRUM; y < latus; y++)
    {
        per (x = ZEPHYRUM; x < latus; x++)
        {
            i32 x_post = (x + I) % latus;
            i32 x_ante = (x + latus - I) % latus;
            i32 y_post = (y + I) % latus;
            i32 y_ante = (y + latus - I) % latus;
            s32 clivus_x
                = altitudines[(memoriae_index)y * latus + x_post]
                - altitudines[(memoriae_index)y * latus + x_ante];
            s32 clivus_y
                = altitudines[(memoriae_index)y_post * latus + x]
                - altitudines[(memoriae_index)y_ante * latus + x];
            /* declivitas: differentia per II pixela, in lateribus */
            s32  nx = -fixus_duc(clivus_x * (s32)(latus / II), vis);
            s32  ny = fixus_duc(clivus_y * (s32)(latus / II), vis);
            i32  longitudo;
             i8* n = &exitus->normales.pixela[
                 ((memoriae_index)y * latus + x) * IV];

            nx = fixus_coge(nx, -UNUM * IV, UNUM * IV);
            ny = fixus_coge(ny, -UNUM * IV, UNUM * IV);
            longitudo = fixus_radix((i64)((s64)nx * nx + (s64)ny * ny
                + (s64)UNUM * UNUM));
            n[ZEPHYRUM]  = fixus_octetus((s32)(((s64)nx * DIMIDIUM)
                / (s64)longitudo) + DIMIDIUM);
            n[I]         = fixus_octetus((s32)(((s64)ny * DIMIDIUM)
                / (s64)longitudo) + DIMIDIUM);
            n[II]        = fixus_octetus((s32)(((s64)UNUM * DIMIDIUM)
                / (s64)longitudo) + DIMIDIUM);
            n[III]       = CCLV;
        }
    }
    redde VERUM;
}


/* ==================================================
 * Interfacies
 * ================================================== */

hic_manens constans TexturaGenitaParametrum
    PARAMETRA_LAPIDIS[TEXTURA_GENITA_PARAMETRA] = {
    { "scala", "size of the pieces (0 large .. 1 small)", 0.35f },
    { "asperitas", "depth of the relief", 0.6f },
    { "rimae", "cracks between the pieces", 0.6f },
    { "strata", "horizontal layering", 0.2f },
    { "granum", "fine grain", 0.5f },
    { "claritas", "brightness (0 dark .. 1 light)", 0.5f },
    { "calor", "tint (0 cool grey .. 1 warm sand)", 0.35f },
    { "maculae", "lichen patches", 0.15f },
    { "nitor", "polish of the raised parts", 0.2f }
};

constans character*
textura_genita_titulus (
    i32 genus)
{
    redde genus == TEXTURA_GENITA_LAPIS ? "lapis" : NIHIL;
}

s32
textura_genita_genus_invenire (
    constans character* titulus)
{
    i32 k;

    per (k = ZEPHYRUM; titulus && k < TEXTURA_GENITA_GENERA; k++)
    {
        si (strcmp(titulus, textura_genita_titulus(k)) == ZEPHYRUM)
        {
            redde (s32)k;
        }
    }
    redde -I;
}

constans TexturaGenitaParametrum*
textura_genita_parametra (
    i32  genus,
    i32* numerus)
{
    b32 notum = genus == TEXTURA_GENITA_LAPIS;

    si (numerus)
    {
        *numerus = notum ? TEXTURA_GENITA_PARAMETRA : ZEPHYRUM;
    }
    redde notum ? PARAMETRA_LAPIDIS : NIHIL;
}

vacuum
textura_genita_ordinaria (
                     i32  genus,
    TexturaGenitaPetitio* petitio)
{
    i32 k;

    si (!petitio || genus != TEXTURA_GENITA_LAPIS)
    {
        redde;
    }
    memset(petitio, ZEPHYRUM, magnitudo(*petitio));
    petitio->genus = genus;
    petitio->latus = CCLVI;
    per (k = ZEPHYRUM; k < TEXTURA_GENITA_PARAMETRA; k++)
    {
        petitio->valores[k] = PARAMETRA_LAPIDIS[k].initialis;
    }
}

b32
textura_genita_generare (
    constans TexturaGenitaPetitio* petitio,
                          Piscina* piscina,
                    TexturaGenita* exitus)
{
    si (   !petitio || !piscina || !exitus
        || petitio->latus < TEXTURA_GENITA_LATUS_MINIMUM
        || petitio->latus > TEXTURA_GENITA_LATUS_MAXIMUM
        || (petitio->latus & (petitio->latus - I)) != ZEPHYRUM)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    si (petitio->genus == TEXTURA_GENITA_LAPIS)
    {
        redde _lapidem_generare(petitio, piscina, exitus);
    }
    redde FALSUM;
}
