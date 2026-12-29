/*
 * corpora_articuli_tabula.c - tabula articulorum (vide
 * corpora_articuli_tabula_interna.h)
 */

#include "corpora_articuli_tabula_interna.h"

#include "mathematica.h"
#include <math.h>
#include <string.h>

#define SIGNUM_TABULAE       0x54524155u    /* "UART" */
#define CAPACITAS_MAXIMA     1000000u
#define GYRUS_DIMIDIUS         3.14159265f

interior memoriae_index
_ad_octo (
    memoriae_index octeti)
{
    redde (octeti + VII) / VIII * VIII;
}

CorporaArticuli*
corpora_tabula_creare (
    Piscina* piscina,
        i32  capacitas,
        i32  corpora)
{
    CorporaArticuli* t;
          character* frustum;
          character* regimina;
     memoriae_index  sedes[III];
     memoriae_index  summa;

    si (   !piscina || capacitas == ZEPHYRUM
        || capacitas > CAPACITAS_MAXIMA)
    {
        redde NIHIL;
    }
    sedes[ZEPHYRUM] = _ad_octo(magnitudo(CorporaArticuliCaput));
    sedes[I]   = sedes[ZEPHYRUM]
        + _ad_octo(capacitas * magnitudo(CorporaArticulus));
    sedes[II]  = sedes[I] + _ad_octo(corpora * magnitudo(s32));
    summa      = sedes[II]
        + _ad_octo(capacitas * magnitudo(CorporaRuptura));
    t        = (CorporaArticuli*)piscina_allocare(piscina,
        magnitudo(CorporaArticuli));
    frustum  = (character*)piscina_allocare(piscina, summa);
    regimina = (character*)piscina_allocare(piscina, VIII + capacitas
        * magnitudo(CorporaRegimen));
    si (!t || !frustum || !regimina)
    {
        redde NIHIL;
    }
    memset(frustum, ZEPHYRUM, summa);
    t->caput     = (CorporaArticuliCaput*)(vacuum*)frustum;
    t->articuli  = (CorporaArticulus*)(vacuum*)(frustum
        + sedes[ZEPHYRUM]);
    t->primi     = (s32*)(vacuum*)(frustum + sedes[I]);
    t->rupturae  = (CorporaRuptura*)(vacuum*)(frustum + sedes[II]);
    t->octeti    = summa;
    t->octeti_regiminum  = VIII + capacitas
        * magnitudo(CorporaRegimen);
    memset(regimina, ZEPHYRUM, t->octeti_regiminum);
    t->adhibita          = (i32*)(vacuum*)regimina;
    t->regimina          = (CorporaRegimen*)(vacuum*)(regimina + VIII);
    t->caput->signum     = SIGNUM_TABULAE;
    t->caput->octeti     = (i32)summa;
    t->caput->capacitas  = capacitas;
    t->caput->corpora    = corpora;
    corpora_tabula_vacare(t);
    redde t;
}

vacuum
corpora_tabula_vacare (
    CorporaArticuli* t)
{
    CorporaArticuliCaput* c = t->caput;
                     i32  i;

    per (i = ZEPHYRUM; i < c->capacitas; i++)
    {
        i32 generatio = t->articuli[i].generatio;

        memset(&t->articuli[i], ZEPHYRUM, magnitudo(CorporaArticulus));
        t->articuli[i].generatio = generatio;
    }
    per (i = ZEPHYRUM; i < c->corpora; i++)
    {
        t->primi[i] = -I;
    }
    memset(t->rupturae, ZEPHYRUM, c->capacitas
        * magnitudo(CorporaRuptura));
    memset(t->adhibita, ZEPHYRUM, t->octeti_regiminum);
    c->vivi         = ZEPHYRUM;
    c->summa        = ZEPHYRUM;
    c->liber        = -I;
    c->seiungentes  = ZEPHYRUM;
    c->recusati     = ZEPHYRUM;
    c->rupti        = ZEPHYRUM;
    c->rupturae     = ZEPHYRUM;
}

s32
corpora_tabula_inserere (
              CorporaArticuli* t,
    constans CorporaArticulus* novus)
{
    CorporaArticuliCaput* c = t->caput;
        CorporaArticulus* a;
                     i32  index;
                     i32  generatio;
                     i32  k;

    si (c->liber >= ZEPHYRUM)
    {
        index     = (i32)c->liber;
        c->liber  = t->articuli[index].sequentes[ZEPHYRUM];
    }
    alioquin si (c->summa < c->capacitas)
    {
        index = c->summa++;
    }
    alioquin
    {
        c->recusati++;
        redde -I;
    }
    a             = &t->articuli[index];
    generatio     = a->generatio + I;
    *a            = *novus;
    a->generatio  = generatio == ZEPHYRUM ? I : generatio;
    a->vivus      = I;
    per (k = ZEPHYRUM; k < II; k++)
    {
        a->sequentes[k] = -I;
        si (a->corpora[k] != CORPUS_MUNDI)
        {
            a->sequentes[k]          = t->primi[a->corpora[k]];
            t->primi[a->corpora[k]]  = (s32)(index * II + k);
        }
    }
    c->vivi++;
    c->seiungentes += a->collidunt ? ZEPHYRUM : I;
    redde (s32)index;
}

vacuum
corpora_tabula_tollere (
    CorporaArticuli* t,
                i32  articulus)
{
    CorporaArticulus* a = &t->articuli[articulus];
                 i32  generatio;
                 i32  k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        s32* p;

        si (a->corpora[k] == CORPUS_MUNDI)
        {
            perge;
        }
        p = &t->primi[a->corpora[k]];
        dum (*p >= ZEPHYRUM && *p != (s32)(articulus * II + k))
        {
            p = &t->articuli[(i32)*p / II].sequentes[(i32)*p % II];
        }
        si (*p >= ZEPHYRUM)
        {
            *p = a->sequentes[k];
        }
    }
    t->caput->vivi--;
    t->caput->seiungentes  -= a->collidunt ? ZEPHYRUM : I;
    generatio              = a->generatio;
    memset(a, ZEPHYRUM, magnitudo(*a));
    memset(&t->regimina[articulus], ZEPHYRUM,
        magnitudo(CorporaRegimen));
    a->generatio            = generatio;
    a->sequentes[ZEPHYRUM]  = t->caput->liber;
    t->caput->liber         = (s32)articulus;
}

s32
corpora_tabula_invenire (
      constans CorporaArticuli* t,
     CorporaArticulusManubrium  h)
{
    redde !t || h.generatio == ZEPHYRUM || h.index >= t->caput->summa
        || !t->articuli[h.index].vivus
        || t->articuli[h.index].generatio != h.generatio ? -I
        : (s32)h.index;
}

b32
corpora_tabula_seiungit (
    constans CorporaArticuli* t,
                         i32  corpus_a,
                         i32  corpus_b)
{
    s32 n;

    si (!t || t->caput->seiungentes == ZEPHYRUM)
    {
        redde FALSUM;
    }
    n = t->primi[corpus_a];
    dum (n >= ZEPHYRUM)
    {
        constans CorporaArticulus* a      = &t->articuli[(i32)n / II];
                              i32  latus  = (i32)n % II;

        si (!a->collidunt && a->corpora[I - latus] == corpus_b)
        {
            redde VERUM;
        }
        n = a->sequentes[latus];
    }
    redde FALSUM;
}

b32
corpora_tabula_sana (
    constans CorporaArticuli* t)
{
    constans CorporaArticuliCaput* c            = t->caput;
                              i32  vivi         = ZEPHYRUM;
                              i32  seiungentes  = ZEPHYRUM;
                              i32  nexus        = ZEPHYRUM;
                              i32  liberi       = ZEPHYRUM;
                              i32  i;
                              i32  k;
                              s32  n;

    per (i = ZEPHYRUM; i < c->summa; i++)
    {
        si (!t->articuli[i].vivus)
        {
            si (t->regimina[i].activum != ZEPHYRUM)
            {
                redde FALSUM;
            }
            perge;
        }
        vivi++;
        seiungentes += t->articuli[i].collidunt ? ZEPHYRUM : I;
        per (k = ZEPHYRUM; k < II; k++)
        {
            nexus += t->articuli[i].corpora[k] == CORPUS_MUNDI
                ? ZEPHYRUM : I;
        }
    }
    per (i = ZEPHYRUM; i < c->corpora; i++)
    {
        per (n = t->primi[i]; n >= ZEPHYRUM;
            n = t->articuli[(i32)n / II].sequentes[(i32)n % II])
        {
            si (   (i32)n / II >= c->summa || nexus == ZEPHYRUM
                || !t->articuli[(i32)n / II].vivus
                || t->articuli[(i32)n / II].corpora[(i32)n % II] != i)
            {
                redde FALSUM;
            }
            nexus--;
        }
    }
    per (n = c->liber; n >= ZEPHYRUM;
        n = t->articuli[n].sequentes[ZEPHYRUM])
    {
        si (   (i32)n >= c->summa || t->articuli[n].vivus
            || ++liberi > c->summa)
        {
            redde FALSUM;
        }
    }
    redde nexus == ZEPHYRUM && vivi == c->vivi
        && vivi + liberi == c->summa && seiungentes == c->seiungentes
        && c->rupturae <= c->capacitas;
}

f32
corpora_articuli_torsio (
    StereometriaQuaternio  basis_a,
    StereometriaQuaternio  basis_b,
                      f32* conus)
{
    StereometriaQuaternio q = stereometria_quaternio_multiplicare(
        stereometria_quaternio_coniugare(basis_a), basis_b);
                      f64 x = (f64)q.x;
                      f64 y = (f64)q.y;
                      f64 z = (f64)q.z;
                      f64 w = (f64)q.w;

    si (conus)
    {
        *conus = (f32)(2.0 * mathematica_arcus_tangens(sqrt(x * x
            + y * y), sqrt(z * z + w * w)));
    }
    /* q et -q idem situs: w positivum angulum in [-pi, pi] dat */
    redde (f32)(2.0 * mathematica_arcus_tangens(w < 0.0 ? -z : z,
        w < 0.0 ? -w : w));
}

s32
corpora_articuli_gyri (
    f32 prior,
    f32 novus,
    s32 gyri)
{
    redde novus - prior > GYRUS_DIMIDIUS ? gyri - I
        : novus - prior < -GYRUS_DIMIDIUS ? gyri + I : gyri;
}

i32
corpora_tabula_exacti (
    constans CorporaRegimen* regimina,
                        i32  numerus)
{
    i32 exacti = ZEPHYRUM;
    i32 i;

    per (i = ZEPHYRUM; i < numerus; i++)
    {
        exacti += (regimina[i].activum & REGIMEN_EXACTUM) != ZEPHYRUM
            ? I : ZEPHYRUM;
    }
    redde exacti;
}
