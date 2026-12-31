/* muri_materia.c - texturae operis lapidei; vide caput */

#include "muri_materia.h"
#include "fixus.h"
#include "superficies.h"
#include <math.h>
#include <string.h>

#define LATUS        MURI_MATERIA_LATUS
#define ORDO_ALTUS   (LATUS / MURI_MATERIA_ORDINES)
#define LAPIDES_MAXIMI  XVI     /* lapides per ordinem */
#define IUNCTURA     3.0        /* dimidia iunctura, pixela */
#define ROTUNDITAS   8.0        /* radius angulorum lapidis */
#define CLIVUS       6.0        /* latitudo marginis declivis */
#define CAEMENTA     CCXXX      /* caementa tegulae rudis */

/* fortuitum [0, 1) */
interior f64
_sors (
    s32 a,
    s32 b,
    i32 s)
{
    redde (f64)(fixus_dispersio((i32)a, (i32)b, s) >> XVI) / 65536.0;
}

interior s32
_fixus (
    f64 v)
{
    si (v <= 0.0)
    {
        redde ZEPHYRUM;
    }
    si (v >= 1.0)
    {
        redde FIXUS_UNUM;
    }
    redde (s32)(v * (f64)FIXUS_UNUM);
}

/* fons lapidis: petra loci normalizata, aut cinereus granosus */
nomen structura {
    constans Imago* petra;
               f64  ratio;       /* pixela petrae per pixelum tegulae */
               s32  gradus;      /* pixela petrae per latus lecta */
               f64  medius[III];
               i32  semen;
} Fons;

/* color lapidis in pixelo tegulae (x, y), loco fortuito (o_x, o_y)
 * imaginis petrae motus: tres numeri 0 .. 1, medio prope 0.96 */
interior vacuum
_lapidem_legere (
    constans Fons* f,
              s32  x,
              s32  y,
              s32  o_x,
              s32  o_y,
              f64* color)
{
    s32 summa[III];
    s32 lata;
    s32 alta;
    s32 p_x;
    s32 p_y;
    s32 i;
    s32 j;
    s32 c;

    si (!f->petra)
    {
        /* grana: duae mensurae strepitus */
        f64 g = 0.93 + 0.05 * _sors(x >> I, y >> I, f->semen + CI)
            + 0.03 * _sors(x, y, f->semen + CII);

        color[ZEPHYRUM]  = g;
        color[I]         = g;
        color[II]        = g;
        redde;
    }
    lata             = (s32)f->petra->latitudo;
    alta             = (s32)f->petra->altitudo;
    p_x              = (s32)((f64)x * f->ratio) + o_x;
    p_y              = (s32)((f64)y * f->ratio) + o_y;
    summa[ZEPHYRUM]  = summa[I] = summa[II] = ZEPHYRUM;
    per (j = ZEPHYRUM; j < f->gradus; j++)
    {
        per (i = ZEPHYRUM; i < f->gradus; i++)
        {
            constans i8* p = f->petra->pixela
                + ((memoriae_index)((p_y + j) % alta)
                    * (memoriae_index)lata
                    + (memoriae_index)((p_x + i) % lata)) * IV;

            summa[ZEPHYRUM]  += (s32)p[ZEPHYRUM];
            summa[I]         += (s32)p[I];
            summa[II]        += (s32)p[II];
        }
    }
    per (c = ZEPHYRUM; c < III; c++)
    {
        f64 v = (f64)summa[c] / (f64)(f->gradus * f->gradus)
            / f->medius[c] * 0.96;

        color[c] = v > 1.0 ? 1.0 : v;
    }
}

interior vacuum
_fontem_parare (
              Fons* f,
    constans Imago* petra,
               f32  tegula,
               i32  semen)
{
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->semen             = semen;
    f->medius[ZEPHYRUM]  = f->medius[I] = f->medius[II] = 200.0;
    si (petra)
    {
        memoriae_index n = (memoriae_index)petra->latitudo
            * petra->altitudo;
        memoriae_index i;
                   f64 summa[III];
                   s32 c;

        summa[ZEPHYRUM] = summa[I] = summa[II] = 0.0;
        per (i = ZEPHYRUM; i < n; i++)
        {
            summa[ZEPHYRUM]  += (f64)petra->pixela[i * IV];
            summa[I]         += (f64)petra->pixela[i * IV + I];
            summa[II]        += (f64)petra->pixela[i * IV + II];
        }
        per (c = ZEPHYRUM; c < III; c++)
        {
            f->medius[c] = summa[c] / (f64)n;
            si (f->medius[c] < 1.0)
            {
                f->medius[c] = 1.0;
            }
        }
        f->petra   = petra;
        f->ratio   = ((f64)petra->latitudo / (f64)tegula)
            / ((f64)LATUS / MURI_MATERIA_TEGULA);
        f->gradus  = (s32)(f->ratio + 0.5);
        si (f->gradus < I)
        {
            f->gradus = I;
        }
        si (f->gradus > IV)
        {
            f->gradus = IV;
        }
    }
}

/* calx: color (ad album tegulae relatus) cum strepitu */
interior vacuum
_calcem_ponere (
     Superficies* s,
             s32  x,
             s32  y,
    constans f64* color,
             i32  semen)
{
    s32 c[III];
    f64 g = 0.94 + 0.12 * _sors(x >> I, y >> I, semen);

    c[ZEPHYRUM]  = _fixus(color[ZEPHYRUM] * g);
    c[I]         = _fixus(color[I] * g);
    c[II]        = _fixus(color[II] * g);
    superficies_miscere(s, (i32)x, (i32)y, c, _fixus(0.2 + 0.06 * g),
        FIXUS_UNUM, _fixus(0.6), FIXUS_UNUM);
}


/* ==================================================
 * Strata: lapides in ordinibus
 * ================================================== */

interior b32
_stratam_generare (
          Piscina* piscina,
    constans Fons* f,
    constans MuriMateriaQuadrata* forma,
    TexturaGenita* exitus)
{
    hic_manens constans f64  CALX[III] = { 0.553, 0.529, 0.502 };
                Superficies* s = superficies_creare(piscina, LATUS);
                        s32  r;
                        /* dimidia iunctura, et tonus infimus */
                        f64 iunctura_x  = IUNCTURA;
                        f64 iunctura_y  = IUNCTURA;
                        f64 rotunditas  = ROTUNDITAS;
                        f64 varietas    = 0.16;

    si (!s)
    {
        redde FALSUM;
    }
    si (forma)
    {
        iunctura_x = forma->iunctura * 0.5 * (f64)LATUS
            / (f64)forma->lapides / forma->cellula;
        iunctura_y = forma->iunctura * 0.5 * (f64)ORDO_ALTUS
            / forma->ordo_altitudo;
        rotunditas  = 3.0;
        varietas    = 0.3 * forma->inaequalitas;
    }
    per (r = ZEPHYRUM; r < MURI_MATERIA_ORDINES; r++)
    {
        s32 fines[LAPIDES_MAXIMI + I];
        s32 numerus = ZEPHYRUM;
        s32 initium = (r & I) ? XXXIV : XII;
        s32 x;
        s32 y;
        s32 i;

        si (forma)
        {
            numerus = forma->lapides;
            initium = (r & I) ? LATUS / forma->lapides / II : ZEPHYRUM;
            per (i = ZEPHYRUM; i <= numerus; i++)
            {
                fines[i] = i * LATUS / numerus;
            }
        }
        /* latitudines 60 .. 112 pixelorum; ultimus reliquum capit */
        fines[ZEPHYRUM] = ZEPHYRUM;
        dum (!forma && numerus < LAPIDES_MAXIMI)
        {
            s32 lata = LX + (s32)(_sors(r, numerus, f->semen + III)
                * 53.0);
            s32 finis = fines[numerus] + lata;

            si (LATUS - finis < LX || numerus + I == LAPIDES_MAXIMI)
            {
                finis = LATUS;
            }
            fines[++numerus] = finis;
            si (finis >= LATUS)
            {
                frange;
            }
        }
        per (y = r * ORDO_ALTUS; y < (r + I) * ORDO_ALTUS; y++)
        {
            per (x = ZEPHYRUM; x < LATUS; x++)
            {
                s32 in_ordine = (x - initium + LATUS) % LATUS;
                f64 medium_x;
                f64 dimidia_x;
                f64 dimidia_y = (f64)ORDO_ALTUS / 2.0 - iunctura_y;
                f64 q_x;
                f64 q_y;
                f64 extra;
                f64 distantia;
                f64 tegit;
                f64 tonus;
                f64 color[III];
                s32 c[III];
                f64 alta;

                _calcem_ponere(s, x, y, CALX, f->semen + VII);
                per (i = ZEPHYRUM; i + I < numerus; i++)
                {
                    si (in_ordine < fines[i + I])
                    {
                        frange;
                    }
                }
                medium_x   = (f64)(fines[i] + fines[i + I]) / 2.0;
                dimidia_x  = (f64)(fines[i + I] - fines[i]) / 2.0
                    - iunctura_x;
                /* distantia signata a rectangulo rotundo */
                q_x = fabs((f64)in_ordine + 0.5 - medium_x)
                    - (dimidia_x - rotunditas);
                q_y = fabs((f64)(y - r * ORDO_ALTUS) + 0.5
                    - (f64)ORDO_ALTUS / 2.0) - (dimidia_y - rotunditas);
                extra = sqrt((q_x > 0.0 ? q_x * q_x : 0.0)
                    + (q_y > 0.0 ? q_y * q_y : 0.0));
                distantia = extra + (q_x > q_y
                    ? (q_x < 0.0 ? q_x : 0.0)
                    : (q_y < 0.0 ? q_y : 0.0)) - rotunditas;
                tegit = 0.5 - distantia;
                si (tegit <= 0.0)
                {
                    perge;
                }
                si (tegit > 1.0)
                {
                    tegit = 1.0;
                }
                tonus = 1.0 - varietas + varietas * _sors(r, i, f->semen
                    + IV);
                _lapidem_legere(f, x, y,
                    (s32)(_sors(r, i, f->semen + V) * 4096.0),
                    (s32)(_sors(r, i, f->semen + VI) * 4096.0), color);
                c[ZEPHYRUM]  = _fixus(color[ZEPHYRUM] * tonus);
                c[I]         = _fixus(color[I] * tonus);
                c[II]        = _fixus(color[II] * tonus);
                /* margo declivis, facies paulum inclinata et granosa */
                alta = -distantia / CLIVUS;
                si (alta > 1.0)
                {
                    alta = 1.0;
                }
                alta = 0.5 + 0.34 * alta
                    + 0.08 * (_sors(r, i, f->semen + VIII) - 0.5)
                        * ((f64)in_ordine - medium_x) / dimidia_x
                    + 0.25 * (color[I] - 0.9);
                superficies_miscere(s, (i32)x, (i32)y, c, _fixus(alta),
                    _fixus(0.9), FIXUS_UNUM, _fixus(tegit));
            }
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * VII / M, piscina, exitus);
}


/* ==================================================
 * Rudis: caementa in calce
 * ================================================== */

interior b32
_rudem_generare (
          Piscina* piscina,
    constans Fons* f,
    TexturaGenita* exitus)
{
    hic_manens constans f64 CALX[III] = { 0.639, 0.604, 0.565 };
    /* octo versiones (cosinus, sinus): sine functionibus circuli */
    hic_manens constans f64 VERSIONES[VIII][II] = {
        { 1.0, 0.0 }, { 0.9239, 0.3827 }, { 0.7071, 0.7071 },
        { 0.3827, 0.9239 }, { 0.0, 1.0 }, { -0.3827, 0.9239 },
        { -0.7071, 0.7071 }, { -0.9239, 0.3827 }
    };
               Superficies* s = superficies_creare(piscina, LATUS);
                       s32  x;
                       s32  y;
                       s32  i;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < LATUS; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            _calcem_ponere(s, x, y, CALX, f->semen + XI);
        }
    }
    per (i = ZEPHYRUM; i < CAEMENTA; i++)
    {
        f64 medium_x  = _sors(i, I, f->semen + IX) * (f64)LATUS;
        f64 medium_y  = _sors(i, II, f->semen + IX) * (f64)LATUS;
        f64 radius    = 14.0 + _sors(i, III, f->semen + IX) * 22.0;
        f64 minor     = radius * 0.7;
        f64 tonus     = 0.73 + 0.27 * _sors(i, IV, f->semen + IX);
        s32 versio    = (s32)(_sors(i, V, f->semen + IX) * 8.0) & VII;
        s32 o_x       = (s32)(_sors(i, VI, f->semen + IX) * 4096.0);
        s32 o_y       = (s32)(_sors(i, VII, f->semen + IX) * 4096.0);
        s32 ambitus   = (s32)radius + II;
        s32 d_x;
        s32 d_y;

        per (d_y = -ambitus; d_y <= ambitus; d_y++)
        {
            per (d_x = -ambitus; d_x <= ambitus; d_x++)
            {
                s32 p_x = (s32)medium_x + d_x;
                s32 p_y = (s32)medium_y + d_y;
                f64 a_x = (f64)p_x + 0.5 - medium_x;
                f64 a_y = (f64)p_y + 0.5 - medium_y;
                f64 u = (a_x * VERSIONES[versio][ZEPHYRUM]
                    + a_y * VERSIONES[versio][I]) / radius;
                f64 v = (a_y * VERSIONES[versio][ZEPHYRUM]
                    - a_x * VERSIONES[versio][I]) / minor;
                f64 q = u * u + v * v;
                f64 tegit;
                f64 color[III];
                s32 c[III];

                si (q >= 1.0)
                {
                    perge;
                }
                tegit = (1.0 - q) * minor / 2.0;
                si (tegit > 1.0)
                {
                    tegit = 1.0;
                }
                p_x = (p_x % LATUS + LATUS) % LATUS;
                p_y = (p_y % LATUS + LATUS) % LATUS;
                _lapidem_legere(f, p_x, p_y, o_x, o_y, color);
                c[ZEPHYRUM]  = _fixus(color[ZEPHYRUM] * tonus);
                c[I]         = _fixus(color[I] * tonus);
                c[II]        = _fixus(color[II] * tonus);
                superficies_miscere(s, (i32)p_x, (i32)p_y, c,
                    _fixus(0.4 + 0.5 * sqrt(1.0 - q)), _fixus(0.95),
                    FIXUS_UNUM, _fixus(tegit));
            }
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * XII / M, piscina, exitus);
}


/* ==================================================
 * Lapis: lapis solus
 * ================================================== */

interior b32
_lapidem_generare (
          Piscina* piscina,
    constans Fons* f,
    TexturaGenita* exitus)
{
    Superficies* s = superficies_creare(piscina,
        MURI_MATERIA_LAPIDIS_LATUS);
            s32 x;
            s32 y;

    si (!s)
    {
        redde FALSUM;
    }
    per (y = ZEPHYRUM; y < MURI_MATERIA_LAPIDIS_LATUS; y++)
    {
        per (x = ZEPHYRUM; x < MURI_MATERIA_LAPIDIS_LATUS; x++)
        {
            f64 color[III];
            s32 c[III];

            _lapidem_legere(f, x, y, ZEPHYRUM, ZEPHYRUM, color);
            c[ZEPHYRUM]  = _fixus(color[ZEPHYRUM]);
            c[I]         = _fixus(color[I]);
            c[II]        = _fixus(color[II]);
            superficies_miscere(s, (i32)x, (i32)y, c,
                _fixus(0.5 + 0.8 * (color[I] - 0.9)), _fixus(0.9),
                FIXUS_UNUM, FIXUS_UNUM);
        }
    }
    redde superficies_finire(s, FIXUS_UNUM * VII / M, piscina, exitus);
}

interior b32
_generare (
                         Piscina* piscina,
                  constans Imago* petra,
                             f32  tegula,
                             i32  semen,
    constans MuriMateriaQuadrata* forma,
                     MuriMateria* exitus)
{
    Fons fons;

    si (   !piscina || !exitus
        || (petra && (   !petra->pixela || petra->latitudo < I
                      || petra->altitudo < I || !(tegula > 0.0f))))
    {
        redde FALSUM;
    }
    memset(exitus, ZEPHYRUM, magnitudo(*exitus));
    _fontem_parare(&fons, petra, tegula, semen);
    si (   !_stratam_generare(piscina, &fons, forma, &exitus->strata)
        || !_rudem_generare(piscina, &fons, &exitus->rudis)
        || !_lapidem_generare(piscina, &fons, &exitus->lapis))
    {
        redde FALSUM;
    }
    exitus->medius[ZEPHYRUM]  = (f32)fons.medius[ZEPHYRUM];
    exitus->medius[I]         = (f32)fons.medius[I];
    exitus->medius[II]        = (f32)fons.medius[II];
    exitus->petra             = petra != NIHIL;
    exitus->lapides           = forma ? forma->lapides : ZEPHYRUM;
    redde VERUM;
}

b32
muri_materia_generare (
            Piscina* piscina,
     constans Imago* petra,
                f32  tegula,
                i32  semen,
        MuriMateria* exitus)
{
    redde _generare(piscina, petra, tegula, semen, NIHIL, exitus);
}

b32
muri_materia_quadrata_generare (
                         Piscina* piscina,
                  constans Imago* petra,
                             f32  tegula,
                             i32  semen,
    constans MuriMateriaQuadrata* forma,
                     MuriMateria* exitus)
{
    si (   !forma || forma->lapides < II
        || forma->lapides > LAPIDES_MAXIMI || !(forma->cellula > 0.0)
        || !(forma->ordo_altitudo > 0.0) || forma->iunctura < 0.0
        || forma->iunctura > 0.4 * forma->ordo_altitudo
        || forma->iunctura > 0.4 * forma->cellula
        || forma->inaequalitas < 0.0 || forma->inaequalitas > 1.0)
    {
        redde FALSUM;
    }
    redde _generare(piscina, petra, tegula, semen, forma, exitus);
}
