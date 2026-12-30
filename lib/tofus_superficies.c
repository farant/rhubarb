/* tofus_superficies.c - vide tofus_superficies.h */
#include "tofus_superficies.h"
#include "fixus.h"
#include "superficies.h"
#include "tofus.h"

#define UNUM      FIXUS_UNUM
#define DIMIDIUM  FIXUS_DIMIDIUM

#define RIVUS_MACULAE   I
#define RIVUS_GRANI     II
#define RIVUS_GLEBAE    III
#define RIVUS_PARVAE    IV
#define RIVUS_FRUSTI    V
#define RIVUS_CATERVAE  VI
#define RIVUS_LINEAE    VII
#define RIVUS_FLEXUS    VIII

/* cellulae per tegulam (VIII pedes) */
#define PERIODUS_GLEBAE   XIII
#define PERIODUS_PARVAE   XXXVII
#define PERIODUS_FRUSTI   XXIX
/* harum glebarum tot centesimae ceciderunt: fovea manet */
#define FOVEAE_CENTESIMAE XL

nomen structura {
    s32 pumex;
    s32 laminae;
    s32 planities;   /* quoties gleba latior quam alta, fixus */
    i32 semen;
} Cinis;

interior f32
_valor (
    constans f32* valores,
             i32  index)
{
    constans GenitorParametrum* p = &TOFUS_FAMILIA.parametra[index];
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

interior s32
_centesimae (
    s32 n)
{
    redde (UNUM * n) / C;
}

/* color canus fere, 'calor' paulum ad ocram */
interior vacuum
_canum (
    s32  claritas,
    s32  calor,
    s32* color)
{
    color[ZEPHYRUM]  = claritas + fixus_duc(calor, _centesimae(III));
    color[I]         = claritas;
    color[II]        = claritas - fixus_duc(calor, _centesimae(VI));
}

/*
 * gleba una cellulae: quam plene locus intra eam sit, [0, UNUM]
 *
 * @pars: quot cellulae glebam habeant
 * @signum: numerus glebae
 */
interior s32
_glebam (
    s32  u,
    s32  v,
    i32  periodus,
    i32  semen,
    s32  pars,
    s32  planities,
    i32* signum)
{
    s32 prima;
    s32 secunda;
    s32 a_x;
    s32 a_y;
    s32 radius;
    s32 distantia;
    s32 f;

    fixus_cellulae(u, v, periodus, semen, &prima, &secunda, signum,
        &a_x, &a_y);
    si (fixus_fortuitum(*signum, I, semen) >= pars)
    {
        redde ZEPHYRUM;
    }
    /* multae parvae, paucae magnae */
    f       = fixus_fortuitum(*signum, II, semen);
    radius  = _centesimae(X) + fixus_duc(fixus_duc(f, f),
        _centesimae(XXVI));
    a_y        = fixus_duc(a_y, planities);
    distantia  = (s32)fixus_radix((i64)((s64)a_x * (s64)a_x
        + (s64)a_y * (s64)a_y));
    redde UNUM - fixus_gradatio(fixus_duc(radius, _centesimae(LXX)),
        radius, distantia);
}

/* gleba in superficiem: pallida et eminens, aut fovea obscura */
interior vacuum
_glebam_pingere (
    Superficies* s,
            i32  x,
            i32  y,
            i32  signum,
            i32  semen,
            s32  velum)
{
    s32 color[III];
    s32 tonus;

    si (velum <= ZEPHYRUM)
    {
        redde;
    }
    tonus = fixus_fortuitum(signum, III, semen);
    si (fixus_fortuitum(signum, IV, semen)
        < _centesimae(FOVEAE_CENTESIMAE))
    {
        _canum(_centesimae(XLVI) + tonus / X, UNUM, color);
        superficies_miscere(s, x, y, color, _centesimae(V), UNUM,
            _centesimae(XL), velum);
        redde;
    }
    _canum(_centesimae(LXXXVIII) + tonus / X, ZEPHYRUM, color);
    superficies_miscere(s, x, y, color, _centesimae(LXXII), UNUM, UNUM,
        fixus_duc(velum, _centesimae(LXXX)));
}

interior vacuum
_duram_pingere (
    constans Cinis* cinis,
       Superficies* s,
               i32  x,
               i32  y,
               s32  u,
               s32  v)
{
    s32 macula  = fixus_moles(u, v, III, IV, cinis->semen
        + RIVUS_MACULAE);
    s32 granum  = fixus_moles(u, v, LXIV, II, cinis->semen
        + RIVUS_GRANI);
    s32 caterva;
    s32 pars;
    s32 velum;
    s32 color[III];
    i32 signum;

    _canum(_centesimae(LXXXVI)
        + fixus_duc(macula - DIMIDIUM, _centesimae(XXII))
        + fixus_duc(granum - DIMIDIUM, _centesimae(XVI)), macula,
        color);
    superficies_miscere(s, x, y, color, DIMIDIUM
        + fixus_duc(granum - DIMIDIUM, _centesimae(XXX))
        + fixus_duc(macula - DIMIDIUM, _centesimae(XX)),
        _centesimae(XCVI), UNUM, UNUM);
    /* catervae: alibi densae, alibi fere nullae */
    caterva = fixus_gradatio(_centesimae(XXXVIII), _centesimae(LXVI),
        fixus_moles(u, v, II, III, cinis->semen + RIVUS_CATERVAE));
    pars = fixus_duc(cinis->pumex, _centesimae(VIII)
        + fixus_duc(caterva, _centesimae(XCII)));
    velum = _glebam(u, v, PERIODUS_PARVAE, cinis->semen
        + RIVUS_PARVAE, pars, cinis->planities, &signum);
    _glebam_pingere(s, x, y, signum, cinis->semen + RIVUS_PARVAE,
        velum);
    velum = _glebam(u, v, PERIODUS_GLEBAE, cinis->semen
        + RIVUS_GLEBAE, pars, cinis->planities, &signum);
    _glebam_pingere(s, x, y, signum, cinis->semen + RIVUS_GLEBAE,
        velum);
    /* frusta petrae: parva, obscura, eminent (4.1.3) */
    velum = _glebam(u, v, PERIODUS_FRUSTI, cinis->semen
        + RIVUS_FRUSTI, cinis->pumex / VIII, UNUM, &signum);
    si (velum > ZEPHYRUM)
    {
        _canum(_centesimae(XXXVI), ZEPHYRUM, color);
        superficies_miscere(s, x, y, color, _centesimae(LXXXV),
            _centesimae(LXXXV), UNUM, velum);
    }
}

/* strepitus secundum t solum: linea per totam tegulam iacet */
interior s32
_lineam (
    s32 t,
    i32 periodus,
    i32 semen)
{
    redde fixus_strepitus(ZEPHYRUM, t & (UNUM - I), periodus, semen);
}

interior vacuum
_mollem_pingere (
    constans Cinis* cinis,
       Superficies* s,
               i32  x,
               i32  y,
               s32  u,
               s32  v)
{
    s32 macula  = fixus_moles(u, v, II, IV, cinis->semen
        + RIVUS_MACULAE);
    s32 arena   = fixus_moles(u, v, CXXVIII, I, cinis->semen
        + RIVUS_GRANI);
    s32 flexus;
    s32 t;
    s32 lata;
    s32 tenuis;
    s32 linea;
    s32 velum;
    s32 color[III];
    i32 signum;

    /* lineae paulum undant, numquam se secant */
    flexus  = fixus_moles(u, v, II, II, cinis->semen + RIVUS_FLEXUS)
        - DIMIDIUM;
    t       = v + flexus / XXX + UNUM;
    lata    = _lineam(t, XI, cinis->semen + RIVUS_LINEAE);
    tenuis  = _lineam(t, XLVII, cinis->semen + RIVUS_LINEAE + XXXI);
    linea   = (lata + tenuis) / II - DIMIDIUM;
    /* alibi evanescunt: continuae lignum essent */
    linea   = fixus_duc(linea, fixus_duc(cinis->laminae,
        _centesimae(XXXV) + fixus_duc(fixus_gradatio(
            _centesimae(XXX), _centesimae(LXV), macula),
            _centesimae(LXV))));
    _canum(_centesimae(LXXXIX)
        + fixus_duc(macula - DIMIDIUM, _centesimae(XIV))
        + fixus_duc(arena - DIMIDIUM, _centesimae(X))
        + fixus_duc(linea, _centesimae(LX)), macula, color);
    superficies_miscere(s, x, y, color, fixus_coge(DIMIDIUM + linea
        + fixus_duc(arena - DIMIDIUM, _centesimae(XV)), ZEPHYRUM,
            UNUM), UNUM, UNUM, UNUM);
    velum = _glebam(u, v, PERIODUS_PARVAE, cinis->semen
        + RIVUS_PARVAE, cinis->pumex / X, cinis->planities, &signum);
    _glebam_pingere(s, x, y, signum, cinis->semen + RIVUS_PARVAE,
        velum);
}

b32
tofus_superficies_generare (
    constans TofusSuperficiesPetitio* petitio,
                             Piscina* piscina,
                       TexturaGenita* exitus)
{
          Cinis  cinis;
    Superficies* s;
            f32  durities;
            s32  passus;
            i32  x;
            i32  y;

    si (   !petitio || !petitio->valores || !piscina || !exitus
        || petitio->facies >= TOFUS_FACIERUM)
    {
        redde FALSUM;
    }
    /* latus pravum hic recusatur */
    s = superficies_creare(piscina, petitio->latus);
    si (!s)
    {
        redde FALSUM;
    }
    durities = _valor(petitio->valores, petitio->facies
        == TOFUS_FACIES_DURA ? TOFUS_DURITIES : TOFUS_DURITIES_MOLLIS);
    cinis.semen    = petitio->semen * 7919u + petitio->facies * 97u;
    cinis.pumex    = _fixum(_valor(petitio->valores, TOFUS_PUMEX));
    cinis.laminae  = _fixum(_valor(petitio->valores, TOFUS_LAMINAE));
    /* 4.2.2: rotunda ad 0.4, sexies latior ad 0.9 */
    cinis.planities  = UNUM + X * _fixum(durities - 0.4f);
    passus           = UNUM / (s32)petitio->latus;
    per (y = ZEPHYRUM; y < petitio->latus; y++)
    {
        per (x = ZEPHYRUM; x < petitio->latus; x++)
        {
            s32 u = (s32)x * passus + passus / II;
            s32 v = (s32)y * passus + passus / II;

            si (petitio->facies == TOFUS_FACIES_DURA)
            {
                _duram_pingere(&cinis, s, x, y, u, v);
            }
            alioquin
            {
                _mollem_pingere(&cinis, s, x, y, u, v);
            }
        }
    }
    redde superficies_finire(s, _fixum(petitio->facies
        == TOFUS_FACIES_DURA ? 0.008f : 0.006f), piscina, exitus);
}
