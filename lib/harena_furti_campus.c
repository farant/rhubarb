/* harena_furti_campus.c - vide harena_furti_campus.h */

#include "harena_furti_campus.h"
#include <math.h>
#include <string.h>

#define DIMIDIUM_X      (FURTI_COLUMNAE * 0.5f)
#define DIMIDIUM_Z      (FURTI_ORDINES * 0.5f)
#define ANGULI_ORDINES  5
#define ANGULI_LAEVA    9
#define ANGULI_DEXTRA   20
#define ARMARII_ITER    2.2f
#define PROSPECTUS      XII      /* cellae ante quas via recta temptatur */
#define VIAE_RADIUS     0.36f

hic_manens constans character* constans
MAPPAE[FURTI_MAPPAE][FURTI_ORDINES] = {
    {
        "bb......#........SS..#......bb",
        "b1......#.....c......#.....2.b",
        "...tt...#...k.k.k....#..tt....",
        "...tt...#............#..tt....",
        "........#.....@......#.b......",
        "........###......#####........",
        "..vv......................vv..",
        "..vv...........b..........vv..",
        "......b.......bb....b.........",
        "..........................b...",
        "####..####..........####..####",
        "..........tt......tt..........",
        "..........tt......tt..........",
        "...b......................b...",
        "..vvv........vvvv........vv...",
        "..vvv........vvvv........vv...",
        "......#..............#........",
        "......#....tt........#...b....",
        "b.....#....tt.3......#.....b..",
        "bb....#..............#...bb..."
    },
    {
        "b.......#........SS..#.......1",
        "..tt....#.....c......#....tt..",
        "..tt....#...k.k.k....#....tt..",
        "........#............#........",
        ".b......#.....@......#......b.",
        "........###......#####........",
        "vv..........................vv",
        "vv.....bb..........bb.......vv",
        ".............vvv..............",
        ".............vvv..............",
        "..#######............#######..",
        "..#........................#..",
        "..#..tt................tt..#..",
        ".....tt.......bb.......tt.....",
        "..#...........bb...........#..",
        "..#2.......................#..",
        "..#######....vvvv....#######..",
        ".............vvvv.............",
        "b.....tt..............tt....3b",
        "bb....tt..............tt....bb"
    }
};

/* columna, ordo; locus primus domus est (circumitori: quartus) */
hic_manens constans i32
ITINERA[FURTI_MAPPAE][FURTI_RES + I][FURTI_LOCI][II] = {
    {
        { { 0, 0 }, { 1, 8 }, { 1, 11 }, { 7, 14 } },
        { { 0, 0 }, { 28, 8 }, { 24, 11 }, { 22, 15 } },
        { { 0, 0 }, { 12, 13 }, { 3, 17 }, { 24, 17 } },
        { { 8, 8 }, { 21, 8 }, { 20, 13 }, { 9, 13 } }
    },
    {
        { { 0, 0 }, { 24, 4 }, { 28, 9 }, { 20, 16 } },
        { { 0, 0 }, { 8, 13 }, { 11, 16 }, { 5, 18 } },
        { { 0, 0 }, { 19, 18 }, { 19, 12 }, { 10, 18 } },
        { { 11, 7 }, { 18, 7 }, { 20, 11 }, { 9, 11 } }
    }
};

/* columna, ordo: procul a rebus, ne custos ad eas vocetur */
hic_manens constans i32 SEDES[FURTI_MAPPAE][FURTI_SEDES][II] = {
    { { 5, 5 }, { 24, 5 }, { 15, 12 }, { 2, 16 }, { 27, 14 } },
    { { 5, 4 }, { 26, 5 }, { 14, 11 }, { 14, 19 }, { 21, 8 } }
};


/* ==================================================
 * Cellae
 * ================================================== */

interior FurtiPunctum
_medium (
    s32 columna,
    s32 ordo)
{
    FurtiPunctum p;

    p.x = (f32)columna + 0.5f - DIMIDIUM_X;
    p.z = (f32)ordo + 0.5f - DIMIDIUM_Z;
    redde p;
}

/* ad infimum, ut -0.5 cella -1 sit */
interior s32
_cella (
    f32 locus)
{
    s32 n = (s32)locus;

    redde (f32)n > locus ? n - 1 : n;
}

interior s32
_columna (
    f32 x)
{
    redde _cella(x + DIMIDIUM_X);
}

interior s32
_ordo (
    f32 z)
{
    redde _cella(z + DIMIDIUM_Z);
}

interior b32
_intra (
    s32 columna,
    s32 ordo)
{
    redde columna >= 0 && ordo >= 0 && columna < FURTI_COLUMNAE
        && ordo < FURTI_ORDINES;
}

character
furti_campi_littera (
    constans FurtiCampus* c,
                     f32  x,
                     f32  z)
{
    s32 columna  = _columna(x);
    s32 ordo     = _ordo(z);

    redde _intra(columna, ordo) ? c->cellae[ordo][columna] : '#';
}

interior b32
_angulus (
    constans FurtiCampus* c,
                     s32  columna,
                     s32  ordo)
{
    columna = c->inversus ? FURTI_COLUMNAE - 1 - columna : columna;
    redde ordo < ANGULI_ORDINES && columna >= ANGULI_LAEVA
        && columna <= ANGULI_DEXTRA;
}

b32
furti_in_angulo (
    constans FurtiCampus* c,
                     f32  x,
                     f32  z)
{
    redde _angulus(c, _columna(x), _ordo(z));
}

b32
furti_in_tapeto (
    constans FurtiCampus* c,
                     f32  x,
                     f32  z)
{
    f32 a = x - c->tapetum[I].x;
    f32 b = z - c->tapetum[I].z;

    redde a > -3.0f && a < 3.0f && b > -1.0f && b < 1.2f;
}

b32
furti_campus_impedit (
    constans FurtiCampus* c,
                     s32  columna,
                     s32  ordo,
                     b32  custos)
{
    character littera;

    si (!_intra(columna, ordo))
    {
        redde VERUM;
    }
    littera = c->cellae[ordo][columna];
    si (   littera == '#' || littera == 'b' || littera == 'S'
        || littera == 'm')
    {
        redde VERUM;
    }
    redde custos && (littera == 't' || _angulus(c, columna, ordo));
}

vacuum
furti_campum_facere (
    FurtiCampus* c,
            i32  mappa,
            b32  inversus)
{
    s32 columna;
    s32 ordo;
    i32 tapeta = ZEPHYRUM;
    i32 j;
    i32 k;

    memset(c, ZEPHYRUM, magnitudo(*c));
    mappa        %= FURTI_MAPPAE;
    c->inversus  = inversus;
    per (ordo = 0; ordo < FURTI_ORDINES; ordo++)
    {
        per (columna = 0; columna < FURTI_COLUMNAE; columna++)
        {
            character littera = MAPPAE[mappa][ordo][inversus
                ? FURTI_COLUMNAE - 1 - columna : columna];
            FurtiPunctum p = _medium(columna, ordo);

            si (littera == 'S')
            {
                /* cellae binae: medium earum */
                c->armarium.x += p.x * 0.5f;
                c->armarium.z = p.z;
            }
            alioquin si (littera == 'k')
            {
                c->tapetum[tapeta++ % FURTI_RES]  = p;
                littera                           = '.';
            }
            alioquin si (littera == 'c')
            {
                c->corvus  = p;
                littera    = '.';
            }
            alioquin si (littera == '@')
            {
                c->initium  = p;
                littera     = '.';
            }
            alioquin si (littera >= '1' && littera <= '3')
            {
                c->itinera[littera - '1'][ZEPHYRUM]  = p;
                littera                              = '.';
            }
            c->cellae[ordo][columna] = littera;
        }
    }
    c->armarii_iter = inversus ? ARMARII_ITER : -ARMARII_ITER;
    per (k = ZEPHYRUM; k < FURTI_RES + I; k++)
    {
        per (j = k < FURTI_RES ? I : ZEPHYRUM; j < FURTI_LOCI; j++)
        {
            columna = (s32)ITINERA[mappa][k][j][ZEPHYRUM];
            c->itinera[k][j] = _medium(inversus ? FURTI_COLUMNAE - 1
                - columna : columna, (s32)ITINERA[mappa][k][j][I]);
        }
    }
    per (k = ZEPHYRUM; k < FURTI_SEDES; k++)
    {
        columna = (s32)SEDES[mappa][k][ZEPHYRUM];
        c->sedes[k] = _medium(inversus ? FURTI_COLUMNAE - 1 - columna
            : columna, (s32)SEDES[mappa][k][I]);
    }
}

FurtiPunctum
furti_machinam_ponere (
    FurtiCampus* c,
            i32  sedes)
{
    FurtiPunctum p = c->sedes[sedes % FURTI_SEDES];

    c->cellae[_ordo(p.z)][_columna(p.x)] = 'm';
    redde p;
}


/* ==================================================
 * Visus et corpora
 * ================================================== */

b32
furti_campus_videt (
    constans FurtiCampus* c,
                     f32  x,
                     f32  z,
                     f32  ad_x,
                     f32  ad_z)
{
    f32 d_x     = ad_x - x;
    f32 d_z     = ad_z - z;
    s32 partes  = (s32)(sqrt((f64)(d_x * d_x + d_z * d_z)) * 4.0) + 1;
    s32 k;

    per (k = 1; k < partes; k++)
    {
        f32 t        = (f32)k / (f32)partes;
        s32 columna  = _columna(x + d_x * t);
        s32 ordo     = _ordo(z + d_z * t);

        si (   furti_campus_impedit(c, columna, ordo, FALSUM)
            && (!_intra(columna, ordo)
            || c->cellae[ordo][columna] != 'm'))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* corpus custodis recta ire potest */
interior b32
_recta (
    constans FurtiCampus* c,
                     b32  custos,
                     f32  x,
                     f32  z,
                     f32  ad_x,
                     f32  ad_z)
{
    f32 d_x     = ad_x - x;
    f32 d_z     = ad_z - z;
    f32 l       = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    s32 partes  = (s32)(l * 4.0f) + 1;
    f32 latus_x;
    f32 latus_z;
    s32 k;
    s32 j;

    si (l < 0.01f)
    {
        redde VERUM;
    }
    latus_x = -d_z / l * VIAE_RADIUS;
    latus_z = d_x / l * VIAE_RADIUS;
    per (k = 1; k <= partes; k++)
    {
        f32 t = (f32)k / (f32)partes;

        per (j = -1; j <= 1; j++)
        {
            si (furti_campus_impedit(c, _columna(x + d_x * t + latus_x
                * (f32)j), _ordo(z + d_z * t + latus_z * (f32)j),
                custos))
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

vacuum
furti_corpus_coercere (
    constans FurtiCampus* c,
                     b32  custos,
                     f32  radius,
                     f32* x,
                     f32* z)
{
    f32 summum_x = DIMIDIUM_X - radius;
    f32 summum_z = DIMIDIUM_Z - radius;
    s32 columna;
    s32 ordo;
    s32 j;
    s32 k;

    *x = *x < -summum_x ? -summum_x : *x
        > summum_x ? summum_x : *x;
    *z = *z < -summum_z ? -summum_z : *z
        > summum_z ? summum_z : *z;
    columna  = _columna(*x);
    ordo     = _ordo(*z);
    per (j = ordo - 1; j <= ordo + 1; j++)
    {
        per (k = columna - 1; k <= columna + 1; k++)
        {
            FurtiPunctum p = _medium(k, j);
                     f32 a = *x - p.x;
                     f32 b = *z - p.z;
                     f32 l;
                     f32 m;

            si (!_intra(k, j) || !furti_campus_impedit(c, k, j, custos))
            {
                perge;
            }
            si (a > -0.5f && a < 0.5f && b > -0.5f && b < 0.5f)
            {
                /* intus: per latus proximum exit */
                si (a * a > b * b)
                {
                    *x = p.x + (a < 0.0f ? -0.5f - radius : 0.5f
                        + radius);
                }
                alioquin
                {
                    *z = p.z + (b < 0.0f ? -0.5f - radius : 0.5f
                        + radius);
                }
                perge;
            }
            /* ab ora proxima */
            a -= a < -0.5f ? -0.5f : a > 0.5f ? 0.5f : a;
            b -= b < -0.5f ? -0.5f : b > 0.5f ? 0.5f : b;
            m = a * a + b * b;
            si (m < radius * radius && m > 0.000001f)
            {
                l   = (f32)sqrt((f64)m);
                *x  += a / l * (radius - l);
                *z  += b / l * (radius - l);
            }
        }
    }
}


/* ==================================================
 * Viae
 * ================================================== */

interior b32
_transit (
    constans FurtiCampus* c,
                     b32  custos,
                     s32  columna,
                     s32  ordo,
                     s32  d_c,
                     s32  d_o)
{
    si (furti_campus_impedit(c, columna + d_c, ordo + d_o, custos))
    {
        redde FALSUM;
    }
    /* angulos non secat */
    redde !d_c || !d_o
        || (!furti_campus_impedit(c, columna + d_c, ordo, custos)
        && !furti_campus_impedit(c, columna, ordo + d_o, custos));
}

/* recti ante obliquos */
hic_manens constans s32 VICINI[VIII][II] = {
    { 1, 0 }, { -1, 0 }, { 0, 1 }, { 0, -1 },
    { 1, 1 }, { -1, 1 }, { 1, -1 }, { -1, -1 }
};

interior vacuum
_undare (
    constans FurtiCampus* c,
                FurtiVia* via,
                     b32  custos,
                     i32  meta)
{
    i16 agmen[FURTI_CELLAE];
    i32 caput = ZEPHYRUM;
    i32 cauda = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < FURTI_CELLAE; k++)
    {
        via->distantiae[k] = (i16)FURTI_INVIA;
    }
    via->valet             = VERUM;
    via->meta              = meta;
    via->distantiae[meta]  = ZEPHYRUM;
    agmen[cauda++]         = (i16)meta;
    dum (caput < cauda)
    {
        i32 cella    = agmen[caput++];
        s32 columna  = (s32)(cella % FURTI_COLUMNAE);
        s32 ordo     = (s32)(cella / FURTI_COLUMNAE);

        per (k = ZEPHYRUM; k < VIII; k++)
        {
            s32 d_c = VICINI[k][ZEPHYRUM];
            s32 d_o = VICINI[k][I];
            i32 alia;

            si (!_transit(c, custos, columna, ordo, d_c, d_o))
            {
                perge;
            }
            alia = (i32)((ordo + d_o) * FURTI_COLUMNAE + columna + d_c);
            si (via->distantiae[alia] == (i16)FURTI_INVIA)
            {
                via->distantiae[alia]  = (i16)(via->distantiae[cella]
                    + I);
                agmen[cauda++]         = (i16)alia;
            }
        }
    }
}

b32
furti_viam_petere (
    constans FurtiCampus* c,
                FurtiVia* via,
                     b32  custos,
                     f32  x,
                     f32  z,
                     f32  meta_x,
                     f32  meta_z,
                     f32* ad_x,
                     f32* ad_z)
{
    s32 columna  = _columna(meta_x);
    s32 ordo     = _ordo(meta_z);
    i32 meta;
    i32 k;
    i32 j;
    b32 inventa = FALSUM;

    *ad_x = meta_x;
    *ad_z = meta_z;
    si (!_intra(columna, ordo))
    {
        redde FALSUM;
    }
    si (_recta(c, custos, x, z, meta_x, meta_z))
    {
        redde VERUM;
    }
    meta = (i32)(ordo * FURTI_COLUMNAE + columna);
    si (!via->valet || via->meta != meta)
    {
        _undare(c, via, custos, meta);
    }
    columna  = _columna(x);
    ordo     = _ordo(z);
    si (!_intra(columna, ordo))
    {
        redde FALSUM;
    }
    per (j = ZEPHYRUM; j < PROSPECTUS; j++)
    {
        i32 minima = via->distantiae[ordo * FURTI_COLUMNAE + columna];
        s32 electa = -1;
        FurtiPunctum p;

        per (k = ZEPHYRUM; k < VIII; k++)
        {
            s32 d_c = VICINI[k][ZEPHYRUM];
            s32 d_o = VICINI[k][I];
            i32 distantia;

            si (!_transit(c, custos, columna, ordo, d_c, d_o))
            {
                perge;
            }
            distantia = via->distantiae[(ordo + d_o) * FURTI_COLUMNAE
                + columna + d_c];
            si (distantia < minima)
            {
                minima = distantia;
                electa = (s32)k;
            }
        }
        si (electa < 0)
        {
            frange;
        }
        columna  += VICINI[electa][ZEPHYRUM];
        ordo     += VICINI[electa][I];
        p        = _medium(columna, ordo);
        /* quam longissime recta pateat */
        si (inventa && !_recta(c, custos, x, z, p.x, p.z))
        {
            frange;
        }
        *ad_x    = p.x;
        *ad_z    = p.z;
        inventa  = VERUM;
    }
    redde inventa;
}
