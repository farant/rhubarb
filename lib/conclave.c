/* conclave.c - vide conclave.h */

#include "conclave.h"
#include "fixus.h"
#include <string.h>

#define RIVUS_CONCLAVIS   167u

#define SPATIUM_IANUAE    112      /* intus vacuum ante limen */
#define SCALAE_SEMI       56
#define GRADUS_ALTITUDO   26
#define GRADUS_LATITUDO   36
#define SUGGESTUS_LATUS   184      /* a margine ad fundum */
#define TABERNAE_ORA      VIII     /* mensa ultra aperturam */
#define TABERNAE_SEMI_MINIMA XXIV

interior s32
_fors (
    constans Conclave* c,
                  i32  index,
                  s32  quot)
{
    redde (s32)(((i64)fixus_fortuitum(index, RIVUS_CONCLAVIS,
        c->petitio.semen) * (i64)quot) >> XVI);
}

interior s32
_cogere (
    s32 v,
    s32 minimum,
    s32 maximum)
{
    redde v < minimum ? minimum : v > maximum ? maximum : v;
}

interior vacuum
_rem (
    Conclave* c,
         s32  genus,
         s32  x,
         s32  y,
         s32  z,
         s32  gyrus,
         s32  semi,
         s32  profunda,
         s32  altitudo,
         b32  solida)
{
    ConclaveRes* r;

    si (c->rerum < CONCLAVE_RES_MAXIMAE)
    {
        r            = &c->res[c->rerum];
        r->genus     = genus;
        r->x         = x;
        r->y         = y;
        r->z         = z;
        r->gyrus     = gyrus;
        r->semi      = semi;
        r->profunda  = profunda;
        r->altitudo  = altitudo;
        r->solida    = solida;
        r->semen     = (i32)fixus_fortuitum((i32)c->rerum,
            RIVUS_CONCLAVIS + I, c->petitio.semen);
    }
    c->rerum++;
}

interior vacuum
_lucem (
    Conclave* c,
         s32  genus,
         s32  x,
         s32  y,
         s32  z,
         s32  radius)
{
    /* rubrum, viride, caeruleum, quantum vacillet */
    hic_manens constans s32 FLAMMAE[IV][IV] = {
        { 2600, 1250, 460, 90 },
        { 1700, 1050, 500, 60 },
        { 550, 240, 100, 40 },
        { 0, 0, 0, 0 }
    };
     ConclaveLux* l;
             s32  k;

    si (c->lucum < CONCLAVE_LUCES_MAXIMAE)
    {
        l          = &c->luces[c->lucum++];
        l->genus   = genus;
        l->x       = x;
        l->y       = y;
        l->z       = z;
        l->radius  = radius;
        l->micat   = FLAMMAE[genus][III];
        per (k = ZEPHYRUM; k < III; k++)
        {
            l->color[k] = FLAMMAE[genus][k];
        }
    }
}

/* PISTRINUM. Paries qui videtur (latus) furnum et pluteos habet; res
 * humiles ad parietem sectum stant. Furnus in angulo ad viam: idem qui
 * foris in facie videtur */
interior vacuum
_pistrinum (
    Conclave* c)
{
    constans ConclavePetitio* p      = &c->petitio;
                         s32  lata   = p->latitudo;
                         s32  latus  = c->latus;
    /* x parietis visi et secti; a pariete viso 'intro' crescit */
                         s32 visus  = latus < ZEPHYRUM ? ZEPHYRUM
                             : lata;
                         s32 sectus  = lata - visus;
                         s32 intro   = -latus;
                         s32 ad      = latus < ZEPHYRUM ? I : III;
                         s32 contra  = IV - ad;
                         s32 fundus  = -p->profunditas;
                         s32 y       = c->suggestus_y;
                         s32 medium;
                         s32 z;

    _rem(c, CONCLAVE_FURNUS, visus + intro * 76, ZEPHYRUM, -88, ad, 80,
        72, 170, VERUM);
    _lucem(c, CONCLAVE_LUX_IGNIS, visus + intro * 172, 84, -88, 448);

    /* paries visus: ligna, plutei */
    _rem(c, CONCLAVE_LIGNA, visus + intro * 22, ZEPHYRUM, -212, ad, 36,
        20, 80, VERUM);
    z = (c->suggestus_z - 252) / II;
    _rem(c, CONCLAVE_PLUTEI, visus + intro * 16, ZEPHYRUM, z, ad,
        _cogere((-252 - c->suggestus_z) / II - VI, XL, 72), XIV, 160,
        VERUM);
    _rem(c, CONCLAVE_PALA, visus + intro * XII, ZEPHYRUM, -180, ad, XII,
        XII, 170, FALSUM);

    /* mensa in medio, paulum ad parietem sectum */
    medium  = lata / II + intro * (XX + _fors(c, I, XVI));
    z       = -230 - _fors(c, II, XX);
    _rem(c, CONCLAVE_MENSA, medium, ZEPHYRUM, z, ZEPHYRUM, 76, 34, 60,
        VERUM);
    _lucem(c, CONCLAVE_LUX_LUCERNA, medium + intro * 56, 86, z, 400);
    _rem(c, CONCLAVE_SCAMNUM, medium - intro * 30, ZEPHYRUM, z - 56,
        ZEPHYRUM, XII, XII, XXX, VERUM);

    /* paries sectus: sacci, dolium, alveus */
    _rem(c, CONCLAVE_SACCI, sectus - intro * 26, ZEPHYRUM, -150, contra,
        44, 24, 58, VERUM);
    _rem(c, CONCLAVE_DOLIUM, sectus - intro * 26, ZEPHYRUM, -46, contra,
        22, 22, 66, VERUM);
    _rem(c, CONCLAVE_ALVEUS, visus + intro * 150, ZEPHYRUM,
        c->suggestus_z + XXIV, ZEPHYRUM, 56, XXII, 52, VERUM);
    _rem(c, CONCLAVE_CORBIS, visus + intro * 74, ZEPHYRUM,
        c->suggestus_z + XXII, ZEPHYRUM, XVI, XVI, XXVIII, VERUM);

    si (p->taberna.semi > ZEPHYRUM)
    {
        _rem(c, CONCLAVE_TABERNA, p->taberna.x, ZEPHYRUM, -XVI, II,
            p->taberna.semi + VIII, XVI, p->taberna.imum, VERUM);
    }

    /* suggestus: lectus, arca, crux */
    _rem(c, CONCLAVE_LECTUS, visus + intro * 74, y, fundus + 40, ad, 34,
        68, 50, VERUM);
    _rem(c, CONCLAVE_ARCA, visus + intro * 196, y, fundus + XVIII,
        ZEPHYRUM, XXXII, XVI, XXXII, VERUM);
    _lucem(c, CONCLAVE_LUX_LUCERNA, visus + intro * 212, y + 56, fundus
        + XVIII, 256);
    _rem(c, CONCLAVE_TAPETE, visus + intro * 210, y, fundus + 104,
        ZEPHYRUM, 60, 32, I, FALSUM);
    _rem(c, CONCLAVE_CRUX, visus + intro * 196, y + 92, fundus,
        ZEPHYRUM, XIV, IV, 44, FALSUM);
    _lucem(c, CONCLAVE_LUX_PERPETUA, visus + intro * 196, y + 84, fundus
        + XVI, 192);
    _rem(c, CONCLAVE_OLLAE, visus + intro * 300, y + 70, fundus,
        ZEPHYRUM, 52, VIII, 44, FALSUM);
    _rem(c, CONCLAVE_ALLIUM, visus, 120, z - 20, ad, XII, VI, 60,
        FALSUM);
    _rem(c, CONCLAVE_SCOPAE, sectus - intro * XII, y, fundus + XII,
        contra, VIII, VIII, 100, FALSUM);
}

/* TABERNA inter ianuam et furnum, aut inter ianuam et dolium: quam proxime
 * loco quo foris videtur; angustior fit si opus est, aut deest */
interior vacuum
_tabernam_aptare (
    Conclave* c)
{
     ConclavePetitio* p     = &c->petitio;
    ConclaveApertura* t     = &p->taberna;
                 s32  a     = p->ianua.x - p->ianua.semi - VIII;
                 s32  b     = p->ianua.x + p->ianua.semi + VIII;
                 b32  laeva = t->x < p->ianua.x;
                 s32  imum;
                 s32  summum;

    si (t->semi <= ZEPHYRUM)
    {
        redde;
    }
    imum    = laeva ? c->latus < ZEPHYRUM ? 152 : 52 : b;
    summum  = laeva ? a : p->latitudo - (c->latus < ZEPHYRUM ? 52
        : 152);
    si ((summum - imum) / II - TABERNAE_ORA < TABERNAE_SEMI_MINIMA)
    {
        /* ab altero latere ianuae */
        laeva   = !laeva;
        imum    = laeva ? c->latus < ZEPHYRUM ? 152 : 52 : b;
        summum  = laeva ? a : p->latitudo - (c->latus < ZEPHYRUM ? 52
            : 152);
    }
    si ((summum - imum) / II - TABERNAE_ORA < TABERNAE_SEMI_MINIMA)
    {
        t->semi = ZEPHYRUM;
        redde;
    }
    t->semi = _cogere(t->semi, TABERNAE_SEMI_MINIMA, (summum - imum)
        / II - TABERNAE_ORA);
    t->x    = _cogere(t->x, imum + t->semi + TABERNAE_ORA, summum
        - t->semi - TABERNAE_ORA);
}

vacuum
conclave_petitio_ordinaria (
    ConclavePetitio* p)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->semen                       = I;
    p->munus                       = CONCLAVE_PISTRINUM;
    p->latitudo                    = 544;
    p->profunditas                 = 608;
    p->altitudo                    = 256;
    p->ianua.x                     = 262;
    p->ianua.semi                  = 48;
    p->ianua.summum                = 168;
    p->fenestrarum                 = I;
    p->fenestrae[ZEPHYRUM].x       = 150;
    p->fenestrae[ZEPHYRUM].semi    = 27;
    p->fenestrae[ZEPHYRUM].imum    = 148;
    p->fenestrae[ZEPHYRUM].summum  = 226;
    p->furnus_x                    = 80;
    p->taberna.x                   = 408;
    p->taberna.semi                = 42;
    p->taberna.imum                = 65;
    p->taberna.summum              = 146;
}

b32
conclave_disponere (
    constans ConclavePetitio* petitio,
                    Conclave* exitus)
{
    ConclavePetitio* p;
                s32  k;

    si (   !petitio || !exitus || petitio->munus < ZEPHYRUM
        || petitio->munus >= CONCLAVE_MUNERUM
        || petitio->fenestrarum < ZEPHYRUM
        || petitio->fenestrarum > CONCLAVE_APERTURAE_MAXIMAE)
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    exitus->petitio  = *petitio;
    p                = &exitus->petitio;
    p->latitudo      = _cogere(p->latitudo, CONCLAVE_LATITUDO_MINIMA,
        CONCLAVE_LATITUDO_MAXIMA);
    p->profunditas   = _cogere(p->profunditas,
        CONCLAVE_PROFUNDITAS_MINIMA, CONCLAVE_PROFUNDITAS_MAXIMA);
    p->altitudo      = _cogere(p->altitudo, 240, 320);
    /* furnus angulum tenet, ab eodem latere ianuae ac foris */
    exitus->latus    = p->furnus_x < ZEPHYRUM
        ? (p->ianua.x > p->latitudo / II ? -I : I)
        : p->furnus_x < p->ianua.x ? -I : I;
    /* domus angustior quam conclave: ianua intra spatium liberum
     * inter furnum et dolium manet */
    p->ianua.x = exitus->latus < ZEPHYRUM
        ? _cogere(p->ianua.x, 156 + p->ianua.semi, p->latitudo - 60
            - p->ianua.semi)
        : _cogere(p->ianua.x, 60 + p->ianua.semi, p->latitudo - 156
            - p->ianua.semi);
    _tabernam_aptare(exitus);
    exitus->suggestus_z  = -p->profunditas + SUGGESTUS_LATUS;
    exitus->graduum      = III;
    exitus->suggestus_y  = exitus->graduum * GRADUS_ALTITUDO;
    exitus->scalae_semi  = SCALAE_SEMI;
    exitus->scalae_x     = exitus->latus < ZEPHYRUM ? p->latitudo
        - SCALAE_SEMI - VIII : SCALAE_SEMI + VIII;
    exitus->scalae_z     = exitus->suggestus_z + (exitus->graduum - I)
        * GRADUS_LATITUDO;
    exitus->introitus_x = p->ianua.x;
    exitus->introitus_z = -XL;
    _pistrinum(exitus);
    per (k = ZEPHYRUM; k < p->fenestrarum; k++)
    {
        constans ConclaveApertura* a = &p->fenestrae[k];

        _lucem(exitus, CONCLAVE_LUX_FENESTRAE, a->x, (a->imum
            + a->summum) / II, -XXIV, 320);
    }
    si (p->taberna.semi > ZEPHYRUM)
    {
        _lucem(exitus, CONCLAVE_LUX_FENESTRAE, p->taberna.x,
            (p->taberna.imum + p->taberna.summum) / II, -XXIV, 320);
    }
    redde exitus->rerum <= CONCLAVE_RES_MAXIMAE;
}

vacuum
conclave_vestigium (
    constans ConclaveRes* r,
                     s32* semi_x,
                     s32* semi_z)
{
    b32 versa = (r->gyrus & I) != ZEPHYRUM;

    *semi_x = versa ? r->profunda : r->semi;
    *semi_z = versa ? r->semi : r->profunda;
}

s32
conclave_pavimentum (
    constans Conclave* c,
                  s32  x,
                  s32  z)
{
    s32 gradus;

    si (z <= c->suggestus_z)
    {
        redde c->suggestus_y;
    }
    si (   z >= c->scalae_z || x < c->scalae_x - c->scalae_semi
        || x > c->scalae_x + c->scalae_semi)
    {
        redde ZEPHYRUM;
    }
    gradus = (c->scalae_z - z) / GRADUS_LATITUDO + I;
    redde gradus * GRADUS_ALTITUDO;
}

/* rectangula se secant: media et semiaxes */
interior b32
_secant (
    s32 x,
    s32 z,
    s32 semi_x,
    s32 semi_z,
    s32 u,
    s32 v,
    s32 semi_u,
    s32 semi_v)
{
    s32 a = x > u ? x - u : u - x;
    s32 b = z > v ? z - v : v - z;

    redde a < semi_x + semi_u && b < semi_z + semi_v;
}

s32
conclave_iudicare (
    constans Conclave* c)
{
    s32 vitia = ZEPHYRUM;
    s32 k;
    s32 j;

    per (k = ZEPHYRUM; k < c->rerum; k++)
    {
        constans ConclaveRes* r = &c->res[k];
                         s32  a;
                         s32  b;

        si (!r->solida)
        {
            perge;
        }
        conclave_vestigium(r, &a, &b);
        si (   r->x - a < ZEPHYRUM || r->x + a > c->petitio.latitudo
            || r->z + b > ZEPHYRUM
            || r->z - b < -c->petitio.profunditas)
        {
            vitia++;
        }
        si (_secant(r->x, r->z, a, b, c->petitio.ianua.x,
            -SPATIUM_IANUAE / II, c->petitio.ianua.semi,
            SPATIUM_IANUAE / II))
        {
            vitia++;
        }
        si (   r->y < c->suggestus_y
            && _secant(r->x, r->z, a, b, c->scalae_x, (c->scalae_z + 64
                   + c->suggestus_z) / II, c->scalae_semi,
                   (c->scalae_z + 64 - c->suggestus_z) / II))
        {
            vitia++;
        }
        si (r->y != conclave_pavimentum(c, r->x, r->z))
        {
            vitia++;
        }
        per (j = k + I; j < c->rerum; j++)
        {
            constans ConclaveRes* q = &c->res[j];
                             s32  u;
                             s32  v;

            conclave_vestigium(q, &u, &v);
            si (   q->solida && _secant(r->x, r->z, a, b, q->x, q->z, u,
                v))
            {
                vitia++;
            }
        }
    }
    redde vitia;
}
