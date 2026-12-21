/* textura_genita.c - vide textura_genita.h
 *
 * PUNCTUM FIXUM: numeri in s32 ubi UNUM = 65536. Coordinatae tegulae
 * in [0, UNUM). Producta per s64. Nullum fluitans post introitum,
 * nulla functio mathematica machinae: octeti iidem ubique. */
#include "textura_genita.h"
#include <string.h>

#define UNUM      65536
#define DIMIDIUM  32768

#define RIVUS_MOLES     I
#define RIVUS_CELLULAE  II
#define RIVUS_FACIES    III
#define RIVUS_STRATA    IV
#define RIVUS_FLEXUS    V
#define RIVUS_GRANUM    VI
#define RIVUS_COLOR     VII
#define RIVUS_MACULAE   VIII
#define RIVUS_RIMAE     IX


/* ==================================================
 * Adiutoria integra
 * ================================================== */

interior s32
_duc (
    s32 a,
    s32 b)
{
    redde (s32)(((s64)a * (s64)b) / UNUM);
}

interior s32
_coge (
    s32 v,
    s32 imum,
    s32 summum)
{
    redde v < imum ? imum : (v > summum ? summum : v);
}

/* a + (b - a) * t */
interior s32
_misce (
    s32 a,
    s32 b,
    s32 t)
{
    redde a + _duc(b - a, t);
}

/* 0 infra a, UNUM supra b, lenis inter */
interior s32
_gradatio (
    s32 a,
    s32 b,
    s32 v)
{
    s32 t;

    si (v <= a)
    {
        redde ZEPHYRUM;
    }
    si (v >= b)
    {
        redde UNUM;
    }
    t = (s32)(((s64)(v - a) * UNUM) / (b - a));
    redde _duc(_duc(t, t), III * UNUM - II * t);
}

/* dispersio trium numerorum in XXXII bita */
interior i32
_dispersio (
    i32 x,
    i32 y,
    i32 s)
{
    i32 h = x * 0x9E3779B1u ^ y * 0x85EBCA77u ^ s * 0xC2B2AE3Du;

    h ^= h >> XV;
    h *= 0x2C1B3C6Du;
    h ^= h >> XII;
    h *= 0x297A2D39u;
    h ^= h >> XV;
    redde h;
}

/* [0, UNUM) */
interior s32
_fortuitum (
    i32 x,
    i32 y,
    i32 s)
{
    redde (s32)(_dispersio(x, y, s) >> XVI);
}

/* radix quadrata integra (pavimentum) */
interior i32
_radix (
    i64 v)
{
    i64 r    = ZEPHYRUM;
    i64 bit  = (i64)I << 62;

    dum (bit > v)
    {
        bit >>= II;
    }
    dum (bit != ZEPHYRUM)
    {
        si (v >= r + bit)
        {
            v -= r + bit;
            r = (r >> I) + bit;
        }
        alioquin
        {
            r >>= I;
        }
        bit >>= II;
    }
    redde (i32)r;
}

/* strepitus valoris repetens: 'periodus' cellulae per tegulam */
interior s32
_strepitus (
    s32 x,
    s32 y,
    i32 periodus,
    i32 semen)
{
    i32 fx   = (i32)x * periodus;
    i32 f_y  = (i32)y * periodus;
    i32 ix   = (fx >> XVI) % periodus;
    i32 i_y  = (f_y >> XVI) % periodus;
    i32 jx   = (ix + I) % periodus;
    i32 j_y  = (i_y + I) % periodus;
    s32 tx   = (s32)(fx & 0xFFFFu);
    s32 ty   = (s32)(f_y & 0xFFFFu);
    s32 a;
    s32 b;

    tx = _duc(_duc(tx, tx), III * UNUM - II * tx);
    ty = _duc(_duc(ty, ty), III * UNUM - II * ty);
    a   = _misce(_fortuitum(ix, i_y, semen), _fortuitum(jx, i_y, semen),
        tx);
    b   = _misce(_fortuitum(ix, j_y, semen), _fortuitum(jx, j_y, semen),
        tx);
    redde _misce(a, b, ty);
}

/* summa octavarum (periodus duplicatur, pondus dimidiatur):
 * [0, UNUM) */
interior s32
_moles (
    s32 x,
    s32 y,
    i32 periodus,
    i32 octavae,
    i32 semen)
{
    s32 summa   = ZEPHYRUM;
    s32 pondus  = DIMIDIUM;
    s32 totum   = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < octavae; k++)
    {
        summa   += _duc(_strepitus(x, y, periodus, semen + k * 131u),
            pondus);
        totum     += pondus;
        pondus    /= II;
        periodus  *= II;
    }
    redde (s32)(((s64)summa * UNUM) / totum);
}

/* cellulae repetentes (Worley): distantia ad punctum proximum et
 * secundum (in cellulis, UNUM = latus cellulae), signum cellulae
 * proximae, et vector a puncto proximo ad locum (a_x, a_y) */
interior vacuum
_cellulae (
    s32  x,
    s32  y,
    i32  periodus,
    i32  semen,
    s32* prima,
    s32* secunda,
    i32* signum,
    s32* a_x,
    s32* a_y)
{
    i32 fx    = (i32)x * periodus;
    i32 f_y   = (i32)y * periodus;
    s32 cx    = (s32)(fx >> XVI);
    s32 cy    = (s32)(f_y >> XVI);
    s32 tx    = (s32)(fx & 0xFFFFu);
    s32 ty    = (s32)(f_y & 0xFFFFu);
    i64 d_i   = (i64)IX * UNUM * UNUM;
    i64 d_ii  = (i64)IX * UNUM * UNUM;
    s32 i;
    s32 j;

    *signum  = ZEPHYRUM;
    *a_x     = ZEPHYRUM;
    *a_y     = ZEPHYRUM;
    per (j = -I; j <= I; j++)
    {
        per (i = -I; i <= I; i++)
        {
            i32 qx  = (i32)((cx + i + (s32)periodus) % (s32)periodus);
            i32 qy  = (i32)((cy + j + (s32)periodus) % (s32)periodus);
            s32 px  = i * UNUM + _fortuitum(qx, qy, semen) - tx;
            s32 py  = j * UNUM + _fortuitum(qy, qx, semen + 977u) - ty;
            i64 d   = (i64)((s64)px * px + (s64)py * py);

            si (d < d_i)
            {
                d_ii     = d_i;
                d_i      = d;
                *signum  = qy * periodus + qx;
                *a_x     = -px;
                *a_y     = -py;
            }
            alioquin si (d < d_ii)
            {
                d_ii = d;
            }
        }
    }
    *prima    = (s32)_radix(d_i);
    *secunda  = (s32)_radix(d_ii);
}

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

interior i8
_octetus (
    s32 v)
{
    v = _coge(v, ZEPHYRUM, UNUM);
    redde (i8)((v * CCLV + DIMIDIUM) / UNUM);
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
    s32 moles = _moles(x, y, l->periodus, IV, l->semen + RIVUS_MOLES);
    s32 flexus = _moles(x, y, l->periodus, II,
        l->semen + RIVUS_FLEXUS);
    s32 granum = (_strepitus(x, y, l->periodus * XVI,
        l->semen + RIVUS_GRANUM) * II + _strepitus(x, y,
        l->periodus * XXXII, l->semen + RIVUS_GRANUM + 31u)) / III;
    s32 velum = _strepitus(x, y, l->periodus * II,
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
    s32 latitudo  = UNUM / XL + _duc(l->rimae, UNUM / XVI);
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
    _cellulae(flexa_x, flexa_y, l->periodus,
        l->semen + RIVUS_CELLULAE, &prima, &secunda, &signum, &a_x,
        &a_y);
    facies  = _fortuitum(signum, VII, l->semen + RIVUS_FACIES);
    planum  = _duc(_fortuitum(signum, XIII, l->semen + RIVUS_FACIES)
            - DIMIDIUM, a_x)
        + _duc(_fortuitum(signum, XVII, l->semen + RIVUS_FACIES)
            - DIMIDIUM, a_y);
    /* rima non ubique: velum latum eam hic aperit, illic claudit */
    rima    = UNUM - _gradatio(ZEPHYRUM, latitudo, secunda - prima);
    rima    = _duc(_duc(rima, l->rimae), UNUM / IV
        + _duc(_gradatio((UNUM * III) / X, (UNUM * VI) / X, velum),
            (UNUM * III) / IV));
    /* fissurae minores intra fragmenta, rarae */
    _cellulae(flexa_x, flexa_y, l->periodus * III,
        l->semen + RIVUS_CELLULAE + 53u, &prima, &secunda, &signum,
        &a_x, &a_y);
    fissura  = UNUM - _gradatio(ZEPHYRUM, UNUM / XVI,
        secunda - prima);
    fissura  = _duc(_duc(fissura, l->rimae), _gradatio(
        (UNUM * LV) / C, (UNUM * LXXV) / C, UNUM - velum));
    rima     = _coge(rima + fissura / II, ZEPHYRUM, UNUM);

    /* strata: gradus iacentes strepitu flexi; sulcus tenuis sub
     * quoque gradu */
    sv       = y * (s32)strata + (flexus - DIMIDIUM) * II
        + UNUM * IV;
    stratum  = (i32)(sv / UNUM) % strata;
    intra    = sv % UNUM;
    gradus   = _fortuitum(stratum, XI, l->semen + RIVUS_STRATA);
    sulcus   = _duc(UNUM - _gradatio(ZEPHYRUM, UNUM / X, intra),
        _gradatio(UNUM / V, UNUM / II, moles + velum / II));

    h = _duc(moles, (UNUM * XXXV) / C);
    h += _duc(facies, UNUM / IV);
    h += _duc(planum, (UNUM * XLV) / C);
    h += _duc(_duc(gradus, l->strata), (UNUM * XL) / C);
    h += _duc(_duc(granum - DIMIDIUM, l->granum), UNUM / X);
    h -= _duc(rima, UNUM / II);
    h -= _duc(_duc(sulcus, l->strata), UNUM / V);
    exitus->altitudo = _coge(h + UNUM / V, ZEPHYRUM, UNUM);
    exitus->rima      = _coge(rima + _duc(_duc(sulcus, l->strata),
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
                + _duc(l.claritas, (UNUM * LVI) / C);
            variatio  = _moles(u, v, l.periodus, III,
                l.semen + RIVUS_COLOR);
            lumen     = _duc(lumen, (UNUM * LXXXII) / C
                + _duc(variatio, (UNUM * XXII) / C)
                + _duc(q.facies, (UNUM * XIV) / C));
            lumen     = _duc(lumen, (UNUM * LXX) / C
                + _duc(q.altitudo, (UNUM * XXX) / C));
            lumen     = _duc(lumen, UNUM - _duc(q.rima, DIMIDIUM));
            /* maculae: ubi strepitus latus limen superat, in summis
             * magis quam in cavis */
            macula    = _moles(u, v, l.periodus * II, III,
                l.semen + RIVUS_MACULAE);
            macula    = _duc(_gradatio(UNUM - _duc(l.maculae,
                (UNUM * LX) / C) - UNUM / XX, UNUM - _duc(l.maculae,
                (UNUM * XXXV) / C), macula + q.altitudo / VIII),
                l.maculae > ZEPHYRUM ? UNUM : ZEPHYRUM);
            per (k = ZEPHYRUM; k < III; k++)
            {
                s32 color = _duc(lumen, _misce(FRIGIDUS[k], CALIDUS[k],
                    l.calor));

                color = _misce(color, _duc(LICHEN[k], UNUM / II
                    + lumen), _duc(macula, (UNUM * LXX) / C));
                c[k] = _octetus(color);
            }
            c[III] = CCLV;

            obscuratio = UNUM - _duc(q.rima, (UNUM * LV) / C)
                - _duc(UNUM - q.altitudo, UNUM / IV);
            asper      = (UNUM * XCV) / C
                - _duc(_duc(l.nitor, (UNUM * LXX) / C),
                    _gradatio(UNUM / V, (UNUM * IV) / V, q.altitudo))
                + _duc(q.rima, UNUM / V)
                + _duc(macula, UNUM / X);
            f[ZEPHYRUM]  = _octetus(_coge(obscuratio, (UNUM * XXX) / C,
                UNUM));
            f[I]         = _octetus(_coge(asper, (UNUM * XV) / C,
                UNUM));
            f[II]   = CCLV;
            f[III]  = CCLV;
        }
    }

    /* transitus II: relevum ex differentiis altitudinis (cum
     * repetitione). Altitudo tegulae 0.02 .. 0.12 lateris */
    vis = (UNUM * II) / C + _duc(l.asperitas, UNUM / X);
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
            s32  nx = -_duc(clivus_x * (s32)(latus / II), vis);
            s32  ny = _duc(clivus_y * (s32)(latus / II), vis);
            i32  longitudo;
             i8* n = &exitus->normales.pixela[
                 ((memoriae_index)y * latus + x) * IV];

            nx = _coge(nx, -UNUM * IV, UNUM * IV);
            ny = _coge(ny, -UNUM * IV, UNUM * IV);
            longitudo = _radix((i64)((s64)nx * nx + (s64)ny * ny
                + (s64)UNUM * UNUM));
            n[ZEPHYRUM]  = _octetus((s32)(((s64)nx * DIMIDIUM)
                / (s64)longitudo) + DIMIDIUM);
            n[I]         = _octetus((s32)(((s64)ny * DIMIDIUM)
                / (s64)longitudo) + DIMIDIUM);
            n[II]        = _octetus((s32)(((s64)UNUM * DIMIDIUM)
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
