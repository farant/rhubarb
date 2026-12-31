/* terrenum_viae.c - vide terrenum_viae.h */
#include "terrenum_viae.h"
#include <math.h>

#define CELLA            XVI
#define STATIO           4.0f      /* unitates inter stationes, circiter */
#define FOSSUM_SUMMUM    3.0f
#define AGGER_SUMMUS     1.6f
#define ITERATIONES      LXIV
#define TRANSITUS_ORA    0.3f      /* via supra aquam vicinam */

/* per genus (ORBIS_VIA_*) */
nomen structura {
    f32 dimidium;
    f32 clivus;                    /* supra hunc libra lenitur */
    f32 pondus;                    /* 0: pingitur, solum manet */
    i32 rotae;
} Forma;

hic_manens constans Forma FORMAE[ORBIS_VIARUM_GENERA] = {
    { 0.55f, 0.60f, 0.0f, TERRENUM_VIAE_SEMITA },
    { 1.10f, 0.40f, 1.0f, TERRENUM_VIAE_CALLIS },
    { 2.10f, 0.22f, 1.0f, TERRENUM_VIAE_HERBOSA },
    { 2.50f, 0.20f, 1.0f, TERRENUM_VIAE_TRITA }
};

nomen structura {
    f32 x;
    f32 z;
    f32 d_x;
    f32 d_z;
    f32 inversum;                  /* 1 / longitudo quadrata */
    f32 y;
    f32 d_y;
    f32 pondus;
    f32 d_pondus;
    s32 genus;
} Segmentum;

structura TerrenumVias {
          f32  x0;
          f32  z0;
          s32  latus;              /* cellae */
    Segmentum* segmenta;
          s32  segmentorum;
          s32* primum;             /* per cellam, + I */
          s32* index;
          s32* via_primum;         /* segmentum primum viae, + I */
          f32* solum;              /* ante vias, per segmentum (caput) */
          s32  viarum;
};

nomen structura {
    f32 x;
    f32 z;
    f32 solum;
    f32 y;
    f32 pondus;
    b32 fixa;
} Statio;


/* ==================================================
 * Libra viae
 * ================================================== */

interior f32
_altitudo_lata (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       f32  radius)
{
    redde (terrenum_altitudo_nuda(regio, x, z) * 2.0f
        + terrenum_altitudo_nuda(regio, x + radius, z)
        + terrenum_altitudo_nuda(regio, x - radius, z)
        + terrenum_altitudo_nuda(regio, x, z + radius)
        + terrenum_altitudo_nuda(regio, x, z - radius)) / 6.0f;
}

interior vacuum
_stationem_ponere (
    constans TerrenumRegio* regio,
            constans Forma* forma,
                    Statio* s,
                       f32  x,
                       f32  z)
{
    f32 aqua = terrenum_aqua_loci(regio, x, z);

    s->x       = x;
    s->z       = z;
    s->solum   = _altitudo_lata(regio, x, z, forma->dimidium);
    s->fixa    = FALSUM;
    s->pondus  = forma->pondus;
    /* vadum aut pons: ripa et alveus manent, via super aquam it */
    si (aqua > s->solum - TRANSITUS_ORA)
    {
        s->solum   = s->solum > aqua ? s->solum : aqua;
        s->solum   += TRANSITUS_ORA;
        s->pondus  = 0.0f;
        s->fixa    = VERUM;
    }
    s->y = s->solum;
}

interior f32
_intra_modum (
    constans Statio* s,
                f32  y)
{
    redde y < s->solum - FOSSUM_SUMMUM ? s->solum - FOSSUM_SUMMUM
        : y > s->solum + AGGER_SUMMUS ? s->solum + AGGER_SUMMUS : y;
}

/* PRIMUM lenitas, DEINDE clivus: par nimis arduum aequaliter movetur,
 * quantum fossa et agger sinunt */
interior vacuum
_libram_lenire (
    Statio* s,
       s32  n,
       f32  clivus)
{
    s32 i;
    s32 k;

    per (i = ZEPHYRUM; i < ITERATIONES; i++)
    {
        per (k = I; k + I < n; k++)
        {
            si (!s[k].fixa)
            {
                s[k].y = _intra_modum(&s[k], s[k].y * 0.5f
                    + (s[k - I].y + s[k + I].y) * 0.25f);
            }
        }
    }
    per (i = ZEPHYRUM; i < ITERATIONES * II; i++)
    {
        per (k = ZEPHYRUM; k + I < n; k++)
        {
            f32 d_x    = s[k + I].x - s[k].x;
            f32 d_z    = s[k + I].z - s[k].z;
            f32 licet  = clivus * (f32)sqrt((f64)(d_x * d_x + d_z
                * d_z));
            f32 d      = s[k + I].y - s[k].y;
            f32 nimium = d > licet ? d - licet : d < -licet ? d + licet
                : 0.0f;

            si (nimium == 0.0f)
            {
                perge;
            }
            nimium *= s[k].fixa || s[k + I].fixa ? 1.0f : 0.5f;
            si (!s[k].fixa)
            {
                s[k].y = _intra_modum(&s[k], s[k].y + nimium);
            }
            si (!s[k + I].fixa)
            {
                s[k + I].y = _intra_modum(&s[k + I], s[k + I].y
                    - nimium);
            }
        }
    }
}


/* ==================================================
 * Index
 * ================================================== */

interior s32
_cella (
    f32 v,
    s32 latus)
{
    s32 c = (s32)floor((f64)v / (f64)CELLA);

    redde c < ZEPHYRUM ? ZEPHYRUM : c >= latus ? latus - I : c;
}

interior b32
_indicem_struere (
         Piscina* piscina,
    TerrenumVias* v)
{
    s32 cellae  = v->latus * v->latus;
    s32 summa   = ZEPHYRUM;
    s32 transitus;
    s32 k;

    v->primum = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(cellae + I) * magnitudo(s32), VIII);
    si (!v->primum)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k <= cellae; k++)
    {
        v->primum[k] = ZEPHYRUM;
    }
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        per (k = v->segmentorum - I; k >= ZEPHYRUM; k--)
        {
            constans Segmentum* s = &v->segmenta[k];
            f32 r = TERRENUM_VIAE_SPATIUM + FORMAE[s->genus].dimidium;
            f32 a = s->x - v->x0;
            f32 b = s->z - v->z0;
            s32 x_a = _cella((s->d_x < 0.0f ? a + s->d_x : a) - r,
                v->latus);
            s32 x_b = _cella((s->d_x < 0.0f ? a : a + s->d_x) + r,
                v->latus);
            s32 z_a = _cella((s->d_z < 0.0f ? b + s->d_z : b) - r,
                v->latus);
            s32 z_b = _cella((s->d_z < 0.0f ? b : b + s->d_z) + r,
                v->latus);
            s32 x;
            s32 z;

            per (z = z_a; z <= z_b; z++)
            {
                per (x = x_a; x <= x_b; x++)
                {
                    s32* p = &v->primum[z * v->latus + x];

                    si (transitus == ZEPHYRUM)
                    {
                        (*p)++;
                    }
                    alioquin
                    {
                        v->index[--*p] = k;
                    }
                }
            }
        }
        si (transitus == ZEPHYRUM)
        {
            per (k = ZEPHYRUM; k <= cellae; k++)
            {
                summa         += v->primum[k];
                v->primum[k]  = summa;
            }
            v->index = (s32*)piscina_allocare_ordinatum(piscina,
                (memoriae_index)(summa + I) * magnitudo(s32), VIII);
            si (!v->index)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}


/* ==================================================
 * Vocationes
 * ================================================== */

interior s32
_partes (
    constans OrbisViaePunctum* a)
{
    f32 d_x = (f32)(a[I].x - a->x) / (f32)ORBIS_VIARUM_UNITAS;
    f32 d_z = (f32)(a[I].z - a->z) / (f32)ORBIS_VIARUM_UNITAS;
    s32 n = (s32)ceil(sqrt((f64)(d_x * d_x + d_z * d_z))
        / (f64)STATIO);

    redde n < I ? I : n;
}

TerrenumVias*
terrenum_vias_parare (
                   Piscina* piscina,
    constans TerrenumRegio* regio,
        constans OrbisViae* o,
                       s32  x0,
                       s32  z0,
                       s32  latus)
{
    TerrenumVias* v;
          Statio* stationes;
             s32  summa     = ZEPHYRUM;
             s32  longissima = ZEPHYRUM;
             s32  k;
             s32  j;

    si (!piscina || !regio || !o || latus < CELLA)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < o->viarum; k++)
    {
        s32 n = I;

        per (j = ZEPHYRUM; j + I < o->viae[k].numerus; j++)
        {
            n += _partes(&o->puncta[o->viae[k].primum + j]);
        }
        summa       += n;
        longissima  = n > longissima ? n : longissima;
    }
    v = (TerrenumVias*)piscina_allocare_ordinatum(piscina,
        magnitudo(TerrenumVias), VIII);
    si (!v)
    {
        redde NIHIL;
    }
    v->x0           = (f32)x0;
    v->z0           = (f32)z0;
    v->latus        = (latus + CELLA - I) / CELLA;
    v->viarum       = o->viarum;
    v->segmentorum  = ZEPHYRUM;
    v->segmenta = (Segmentum*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(summa + I) * magnitudo(Segmentum), VIII);
    v->solum = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(summa + I) * magnitudo(f32), VIII);
    v->via_primum = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(o->viarum + I) * magnitudo(s32), VIII);
    stationes = (Statio*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(longissima + I) * magnitudo(Statio), VIII);
    si (!v->segmenta || !v->solum || !v->via_primum || !stationes)
    {
        redde NIHIL;
    }
    per (k = ZEPHYRUM; k < o->viarum; k++)
    {
        constans OrbisVia* w     = &o->viae[k];
           constans Forma* forma = &FORMAE[w->genus];
                      s32  n     = ZEPHYRUM;
                      s32  i;

        v->via_primum[k] = v->segmentorum;
        per (j = ZEPHYRUM; j + I < w->numerus; j++)
        {
            constans OrbisViaePunctum* a = &o->puncta[w->primum + j];
            s32 partes = _partes(a);

            per (i = ZEPHYRUM; i < partes + (j + II == w->numerus);
                i++)
            {
                f32 t = (f32)i / (f32)partes;

                _stationem_ponere(regio, forma, &stationes[n++],
                    ((f32)a->x + (f32)(a[I].x - a->x) * t)
                        / (f32)ORBIS_VIARUM_UNITAS,
                    ((f32)a->z + (f32)(a[I].z - a->z) * t)
                        / (f32)ORBIS_VIARUM_UNITAS);
            }
        }
        si (n < II)
        {
            perge;
        }
        /* bivium: libra non a genere pendet, ut omnes congruant */
        per (i = ZEPHYRUM; i < n; i += n - I)
        {
            Statio* s = &stationes[i];

            si (!s->fixa)
            {
                s->solum = _altitudo_lata(regio, s->x, s->z,
                    FORMAE[ORBIS_VIA_STRATA].dimidium);
                s->y     = s->solum;
                s->fixa  = VERUM;
            }
        }
        _libram_lenire(stationes, n, forma->clivus);
        per (i = ZEPHYRUM; i + I < n; i++)
        {
            constans Statio* a  = &stationes[i];
                  Segmentum* s  = &v->segmenta[v->segmentorum];
                        f32  q;

            v->solum[v->segmentorum++]  = a->solum;
            s->x                        = a->x;
            s->z                        = a->z;
            s->d_x                      = a[I].x - a->x;
            s->d_z                      = a[I].z - a->z;
            s->y                        = a->y;
            s->d_y                      = a[I].y - a->y;
            s->pondus                   = a->pondus;
            s->d_pondus                 = a[I].pondus - a->pondus;
            s->genus                    = (s32)w->genus;
            q = s->d_x * s->d_x + s->d_z * s->d_z;
            s->inversum = q > 1.0e-6f ? 1.0f / q : 0.0f;
        }
    }
    v->via_primum[o->viarum] = v->segmentorum;
    redde _indicem_struere(piscina, v) ? v : NIHIL;
}

b32
terrenum_vias_quaerere (
       constans vacuum* datum,
                   f32  x,
                   f32  z,
     TerrenumViaeLocus* locus)
{
    constans TerrenumVias* v     = (constans TerrenumVias*)datum;
                      f32  optima = TERRENUM_VIAE_SPATIUM;
                      f32  a;
                      f32  b;
                      s32  q;
                      s32  k;
                      b32  inventa = FALSUM;

    si (!v || !locus)
    {
        redde FALSUM;
    }
    a = (x - v->x0) / (f32)CELLA;
    b = (z - v->z0) / (f32)CELLA;
    si (   a < 0.0f || b < 0.0f || a >= (f32)v->latus
        || b >= (f32)v->latus)
    {
        redde FALSUM;
    }
    q = (s32)b * v->latus + (s32)a;
    per (k = v->primum[q]; k < v->primum[q + I]; k++)
    {
        constans Segmentum* s = &v->segmenta[v->index[k]];
            constans Forma* f = &FORMAE[s->genus];
        f32 p_x = x - s->x;
        f32 p_z = z - s->z;
        f32 t   = (p_x * s->d_x + p_z * s->d_z) * s->inversum;
        f32 d;

        t    = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
        p_x  -= s->d_x * t;
        p_z  -= s->d_z * t;
        d    = (f32)sqrt((f64)(p_x * p_x + p_z * p_z));
        si (d - f->dimidium < optima)
        {
            optima           = d - f->dimidium;
            inventa          = VERUM;
            locus->spatium   = optima;
            locus->a_media   = d;
            locus->dimidium  = f->dimidium;
            locus->altitudo  = s->y + s->d_y * t;
            locus->pondus    = s->pondus + s->d_pondus * t;
            locus->genus     = f->rotae;
        }
    }
    redde inventa;
}

b32
terrenum_vias_mensurare (
    constans TerrenumVias* v,
                      s32  index,
                      f32* fossum,
                      f32* aggeratum,
                      f32* clivus)
{
    s32 k;

    si (   !v || index < ZEPHYRUM || index >= v->viarum || !fossum
        || !aggeratum || !clivus)
    {
        redde FALSUM;
    }
    *fossum     = 0.0f;
    *aggeratum  = 0.0f;
    *clivus     = 0.0f;
    per (k = v->via_primum[index]; k < v->via_primum[index + I]; k++)
    {
        constans Segmentum* s = &v->segmenta[k];
                       f32  d = s->y - v->solum[k];
                       f32  c = (f32)fabs((f64)s->d_y)
                           * (f32)sqrt((f64)s->inversum);

        *fossum     = -d > *fossum ? -d : *fossum;
        *aggeratum  = d > *aggeratum ? d : *aggeratum;
        si (s->pondus > 0.0f && s->pondus + s->d_pondus > 0.0f)
        {
            *clivus = c > *clivus ? c : *clivus;
        }
    }
    redde VERUM;
}
