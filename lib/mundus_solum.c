/* mundus_solum.c - tabula gressus loci (vide mundus_solum.h)
 *
 * Structio: matrices quietis -> fines verticum nodorum signatorum ->
 * craticula -> quodque triangulum desuper in cellas (centrum cellae
 * intra triangulum in plano x z; altitudo per coordinatas
 * barycentricas) -> summum vincit.
 */

#include "mundus_solum.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

/* altitudines intra hoc pares habentur (aqua in solo iacens) */
#define PARITAS_ALTITUDINIS 0.0001f
#define AREA_MINIMA         0.000001f

nomen structura {
    f32 x;
    f32 y;
    f32 z;
} PunctumSoli;

interior MundusSoliGenus
_genus_signorum (
    i32 signa)
{
    si (signa & STATUA_SIGNUM_GRESSIBILE)
    {
        redde MUNDUS_SOLUM_GRESSIBILE;
    }
    si (signa & STATUA_SIGNUM_AQUA)
    {
        redde MUNDUS_SOLUM_AQUA;
    }
    si (signa & STATUA_SIGNUM_SOLIDUM)
    {
        redde MUNDUS_SOLUM_SOLIDUM;
    }
    redde MUNDUS_SOLUM_NIHIL;
}

interior PunctumSoli
_vertex (
       constans Statua* s,
    StereometriaMatrix  m,
                   i32  vertex)
{
        StereometriaVector v;
               PunctumSoli p;

    v = stereometria_punctum_transformare(m,
        stereometria_vector(s->positiones[vertex * III],
            s->positiones[vertex * III + I],
            s->positiones[vertex * III + II]), NIHIL);
    p.x = v.x;
    p.y = v.y;
    p.z = v.z;
    redde p;
}

/* cella in qua coordinata iacet; negativa si ante originem */
interior s32
_cella (
    f32 coordinata,
    f32 origo)
{
    redde (s32)floor((f64)((coordinata - origo)
        * (f32)MUNDUS_CELLAE_PER_UNITATEM));
}

/* centrum cellae in mundo */
interior f32
_centrum (
    s32 cella,
    f32 origo)
{
    redde origo + ((f32)cella + 0.5f) / (f32)MUNDUS_CELLAE_PER_UNITATEM;
}

interior b32
_intra (
    constans MundusSolum* s,
                     s32  cella_x,
                     s32  cella_z)
{
    redde cella_x >= ZEPHYRUM && cella_z >= ZEPHYRUM
        && cella_x < (s32)s->latitudo
        && cella_z < (s32)s->altitudo;
}

interior memoriae_index
_index (
    constans MundusSolum* s,
                     s32  cella_x,
                     s32  cella_z)
{
    redde (memoriae_index)cella_z * s->latitudo
        + (memoriae_index)cella_x;
}

/* tegmen quod corpori notum solum est */
interior b32
_in_tegmine (
    constans MundusSolum* s,
          memoriae_index  cella)
{
    redde s->tegmina && s->pedes_noti
        && s->tegmina[cella] > MUNDUS_TEGMEN_NULLUM
        && s->tegmina[cella] <= s->pedes + s->limen
        && (   s->genera[cella] == (i8)MUNDUS_SOLUM_NIHIL
            || s->tegmina[cella] > s->altitudines[cella]);
}

interior MundusSoliGenus
_genus_cellae (
    constans MundusSolum* s,
          memoriae_index  cella)
{
    redde _in_tegmine(s, cella) ? MUNDUS_SOLUM_GRESSIBILE
        : (MundusSoliGenus)s->genera[cella];
}

interior f32
_altitudo_cellae (
    constans MundusSolum* s,
          memoriae_index  cella)
{
    redde _in_tegmine(s, cella) ? s->tegmina[cella]
        : s->altitudines[cella];
}

interior b32
_gressibilis (
    constans MundusSolum* s,
                     s32  cella_x,
                     s32  cella_z)
{
    redde _intra(s, cella_x, cella_z)
        && _genus_cellae(s, _index(s, cella_x, cella_z))
            == MUNDUS_SOLUM_GRESSIBILE;
}

/* triangulum desuper in cellas */
interior vacuum
_triangulum (
            MundusSolum* s,
        MundusSoliGenus  genus,
            PunctumSoli  a,
            PunctumSoli  b,
            PunctumSoli  d)
{
    memoriae_index locus;
               f32 area;
               f32 punctum_x;
               f32 punctum_z;
               f32 l0;
               f32 l1;
               f32 l2;
               f32 y;
               f32 minimum;
               f32 maximum;
               s32 x_min;
               s32 x_max;
               s32 z_min;
               s32 z_max;
               s32 cella_x;
               s32 cella_z;

    area = (b.z - d.z) * (a.x - d.x) + (d.x - b.x) * (a.z - d.z);
    si (area < AREA_MINIMA && area > -AREA_MINIMA)
    {
        redde;
    }
    minimum  = a.x < b.x ? a.x : b.x;
    minimum  = minimum < d.x ? minimum : d.x;
    maximum  = a.x > b.x ? a.x : b.x;
    maximum  = maximum > d.x ? maximum : d.x;
    x_min    = _cella(minimum, s->origo_x);
    x_max    = _cella(maximum, s->origo_x);
    minimum  = a.z < b.z ? a.z : b.z;
    minimum  = minimum < d.z ? minimum : d.z;
    maximum  = a.z > b.z ? a.z : b.z;
    maximum  = maximum > d.z ? maximum : d.z;
    z_min    = _cella(minimum, s->origo_z);
    z_max    = _cella(maximum, s->origo_z);
    si (x_min < ZEPHYRUM)
    {
        x_min = ZEPHYRUM;
    }
    si (z_min < ZEPHYRUM)
    {
        z_min = ZEPHYRUM;
    }
    si (x_max > (s32)s->latitudo - I)
    {
        x_max = (s32)s->latitudo - I;
    }
    si (z_max > (s32)s->altitudo - I)
    {
        z_max = (s32)s->altitudo - I;
    }
    per (cella_z = z_min; cella_z <= z_max; cella_z++)
    {
        per (cella_x = x_min; cella_x <= x_max; cella_x++)
        {
            punctum_x = _centrum(cella_x, s->origo_x);
            punctum_z = _centrum(cella_z, s->origo_z);
            l0  = ((b.z - d.z) * (punctum_x - d.x) + (d.x
                - b.x) * (punctum_z - d.z))
                / area;
            l1  = ((d.z - a.z) * (punctum_x - d.x) + (a.x
                - d.x) * (punctum_z - d.z))
                / area;
            l2  = 1.0f - l0 - l1;
            si (l0 < 0.0f || l1 < 0.0f || l2 < 0.0f)
            {
                perge;
            }
            y      = l0 * a.y + l1 * b.y + l2 * d.y;
            locus  = _index(s, cella_x, cella_z);
            si (   s->genera[locus] == MUNDUS_SOLUM_NIHIL
                || y > s->altitudines[locus] + PARITAS_ALTITUDINIS
                || (   y >= s->altitudines[locus] - PARITAS_ALTITUDINIS
                    && genus != MUNDUS_SOLUM_GRESSIBILE
                    && s->genera[locus] == MUNDUS_SOLUM_GRESSIBILE))
            {
                s->genera[locus]       = (i8)genus;
                s->altitudines[locus]  = y;
            }
        }
    }
}

/* nodos signatos percurrere: gradus 0 fines colligit, gradus I
 * triangula in tabulam mittit */
interior b32
_percurrere (
                constans Statua* locus,
    constans StereometriaMatrix* matrices,
                    MundusSolum* s,
                            f32* fines)
{
        constans StatuaRete* rete;
        constans StatuaPars* pars;
            MundusSoliGenus  genus;
                PunctumSoli  v[III];
                        b32  aliquid = FALSUM;
                        i32  n;
                        i32  j;
                        i32  k;
                        i32  i;

    per (n = ZEPHYRUM; n < locus->nodorum; n++)
    {
        genus = _genus_signorum(locus->nodi[n].signa);
        si (   genus == MUNDUS_SOLUM_NIHIL
            || locus->nodi[n].rete < ZEPHYRUM)
        {
            perge;
        }
        rete = &locus->retia[locus->nodi[n].rete];
        per (j = ZEPHYRUM; j < rete->partium; j++)
        {
            pars = &locus->partes[rete->pars_prima + j];
            per (k = ZEPHYRUM; k + II < pars->indicum; k += III)
            {
                per (i = ZEPHYRUM; i < III; i++)
                {
                    v[i] = _vertex(locus, matrices[n],
                        locus->indices[pars->index_primus + k + i]);
                    si (fines)
                    {
                        si (!aliquid || v[i].x < fines[ZEPHYRUM])
                        {
                            fines[ZEPHYRUM] = v[i].x;
                        }
                        si (!aliquid || v[i].x > fines[I])
                        {
                            fines[I] = v[i].x;
                        }
                        si (!aliquid || v[i].z < fines[II])
                        {
                            fines[II] = v[i].z;
                        }
                        si (!aliquid || v[i].z > fines[III])
                        {
                            fines[III] = v[i].z;
                        }
                        aliquid = VERUM;
                    }
                }
                si (!fines)
                {
                    _triangulum(s, genus, v[ZEPHYRUM], v[I], v[II]);
                    aliquid = VERUM;
                }
            }
        }
    }
    redde aliquid;
}

MundusSolum*
mundus_solum_struere (
    constans Statua* locus,
            Piscina* piscina)
{
    StereometriaMatrix* matrices;
           MundusSolum* s;
        memoriae_index  cellae;
        memoriae_index  k;
                   f32  fines[IV];
                   f64  latitudo;
                   f64  altitudo;

    si (!locus || !piscina)
    {
        redde NIHIL;
    }
    s = (MundusSolum*)piscina_allocare(piscina, magnitudo(MundusSolum));
    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(MundusSolum));
    matrices = (StereometriaMatrix*)piscina_allocare(piscina,
        ((memoriae_index)locus->nodorum + I)
            * magnitudo(StereometriaMatrix));
    si (!matrices)
    {
        redde NIHIL;
    }
    statua_positura(locus, -I, 0.0f, matrices);
    memset(fines, ZEPHYRUM, magnitudo(fines));
    si (!_percurrere(locus, matrices, NIHIL, fines))
    {
        redde s;
    }
    s->origo_x = (f32)floor((f64)fines[ZEPHYRUM]);
    s->origo_z = (f32)floor((f64)fines[II]);
    latitudo    = ceil((f64)(fines[I] - s->origo_x)
        * MUNDUS_CELLAE_PER_UNITATEM);
    altitudo    = ceil((f64)(fines[III] - s->origo_z)
        * MUNDUS_CELLAE_PER_UNITATEM);
    si (   !(latitudo <= (f64)MUNDUS_SOLI_LATUS_MAXIMUM)
        || !(altitudo <= (f64)MUNDUS_SOLI_LATUS_MAXIMUM))
    {
        redde NIHIL;
    }
    s->latitudo  = latitudo < 1.0 ? I : (i32)latitudo;
    s->altitudo  = altitudo < 1.0 ? I : (i32)altitudo;
    cellae       = (memoriae_index)s->latitudo * s->altitudo;
    s->genera    = (i8*)piscina_allocare(piscina, cellae);
    s->altitudines = (f32*)piscina_allocare(piscina,
        cellae * magnitudo(f32));
    si (!s->genera || !s->altitudines)
    {
        redde NIHIL;
    }
    memset(s->genera, MUNDUS_SOLUM_NIHIL, cellae);
    per (k = ZEPHYRUM; k < cellae; k++)
    {
        s->altitudines[k] = 0.0f;
    }
    (vacuum)_percurrere(locus, matrices, s, NIHIL);
    redde s;
}

MundusSoliGenus
mundus_solum_genus (
    constans MundusSolum* s,
                     f32  x,
                     f32  z)
{
    s32 cella_x;
    s32 cella_z;

    si (!s || !s->genera)
    {
        redde MUNDUS_SOLUM_NIHIL;
    }
    cella_x = _cella(x, s->origo_x);
    cella_z = _cella(z, s->origo_z);
    si (!_intra(s, cella_x, cella_z))
    {
        redde MUNDUS_SOLUM_NIHIL;
    }
    redde _genus_cellae(s, _index(s, cella_x, cella_z));
}

/* altitudo cellae vicinae si gressibilis et gradu ab 'basis'
 * attingitur; aliter basis ipsa */
interior f32
_altitudo_iuncta (
    constans MundusSolum* s,
                     s32  cella_x,
                     s32  cella_z,
                     f32  basis)
{
    f32 a;
    f32 differentia;

    si (!_gressibilis(s, cella_x, cella_z))
    {
        redde basis;
    }
    a            = _altitudo_cellae(s, _index(s, cella_x, cella_z));
    differentia  = a > basis ? a - basis : basis - a;
    redde differentia <= MUNDUS_ASCENSUS_MAXIMUS ? a : basis;
}

b32
mundus_solum_altitudo (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* y)
{
    f32 basis;
    f32 reticuli_x;
    f32 reticuli_z;
    f32 pars_x;
    f32 pars_z;
    f32 a00;
    f32 a10;
    f32 a01;
    f32 a11;
    s32 cella_x;
    s32 cella_z;
    s32 x0;
    s32 z0;

    si (!s || !s->genera || !y)
    {
        redde FALSUM;
    }
    cella_x = _cella(x, s->origo_x);
    cella_z = _cella(z, s->origo_z);
    si (!_gressibilis(s, cella_x, cella_z))
    {
        redde FALSUM;
    }
    basis = _altitudo_cellae(s, _index(s, cella_x, cella_z));
    /* coordinatae in craticula centrorum */
    reticuli_x  = (x - s->origo_x) * (f32)MUNDUS_CELLAE_PER_UNITATEM
        - 0.5f;
    reticuli_z  = (z - s->origo_z) * (f32)MUNDUS_CELLAE_PER_UNITATEM
        - 0.5f;
    x0      = (s32)floor((f64)reticuli_x);
    z0      = (s32)floor((f64)reticuli_z);
    pars_x  = reticuli_x - (f32)x0;
    pars_z  = reticuli_z - (f32)z0;
    a00     = _altitudo_iuncta(s, x0, z0, basis);
    a10     = _altitudo_iuncta(s, x0 + I, z0, basis);
    a01     = _altitudo_iuncta(s, x0, z0 + I, basis);
    a11     = _altitudo_iuncta(s, x0 + I, z0 + I, basis);
    *y = (a00 * (1.0f - pars_x) + a10 * pars_x) * (1.0f - pars_z)
        + (a01 * (1.0f - pars_x) + a11 * pars_x) * pars_z;
    redde VERUM;
}

b32
mundus_solum_lamina (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* y)
{
    s32 cella_x;
    s32 cella_z;
    f32 lamina;

    si (!s || !s->tegmina || !y)
    {
        redde FALSUM;
    }
    cella_x = _cella(x, s->origo_x);
    cella_z = _cella(z, s->origo_z);
    si (!_intra(s, cella_x, cella_z))
    {
        redde FALSUM;
    }
    lamina = s->tegmina[_index(s, cella_x, cella_z)];
    si (!(lamina > MUNDUS_TEGMEN_NULLUM))
    {
        redde FALSUM;
    }
    *y = lamina;
    redde VERUM;
}

b32
mundus_solum_summum (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* y)
{
    s32 cella_x;
    s32 cella_z;

    si (!s || !s->genera || !s->altitudines || !y)
    {
        redde FALSUM;
    }
    cella_x = _cella(x, s->origo_x);
    cella_z = _cella(z, s->origo_z);
    si (   !_intra(s, cella_x, cella_z)
        || _genus_cellae(s, _index(s, cella_x, cella_z))
               == MUNDUS_SOLUM_NIHIL)
    {
        redde FALSUM;
    }
    *y = _altitudo_cellae(s, _index(s, cella_x, cella_z));
    redde VERUM;
}

b32
mundus_solum_stare (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius)
{
    f32 basis;
    f32 delta_x;
    f32 delta_z;
    f32 distantia;
    f32 differentia;
    s32 cella_x;
    s32 cella_z;
    s32 ambitus;
    s32 i;
    s32 j;

    si (!s || !s->genera || !(radius >= 0.0f))
    {
        redde FALSUM;
    }
    cella_x = _cella(x, s->origo_x);
    cella_z = _cella(z, s->origo_z);
    si (!_gressibilis(s, cella_x, cella_z))
    {
        redde FALSUM;
    }
    basis    = _altitudo_cellae(s, _index(s, cella_x, cella_z));
    ambitus  = (s32)ceil((f64)(radius
        * (f32)MUNDUS_CELLAE_PER_UNITATEM)) + I;
    per (j = cella_z - ambitus; j <= cella_z + ambitus; j++)
    {
        per (i = cella_x - ambitus; i <= cella_x + ambitus; i++)
        {
            /* a centro CELLAE corporis, non a puncto ipso: iudicium
             * intra cellam idem manet, ergo paries rectus corpori
             * labenti levis est (a puncto mensum, paries dentatus
             * fit et corpus haeret) */
            delta_x = (f32)(i - cella_x)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            delta_z = (f32)(j - cella_z)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            distantia = (f32)sqrt((f64)(delta_x * delta_x
                + delta_z * delta_z));
            si (distantia > radius)
            {
                perge;
            }
            si (!_gressibilis(s, i, j))
            {
                redde FALSUM;
            }
            differentia = _altitudo_cellae(s, _index(s, i, j)) - basis;
            si (differentia < 0.0f)
            {
                differentia = -differentia;
            }
            si (differentia > MUNDUS_ASCENSUS_MAXIMUS
                    + MUNDUS_CLIVUS_MAXIMUS * distantia)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

b32
mundus_solum_patet (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius,
                     f32  y)
{
    MundusSoliGenus genus;
                f32 margo;
                f32 delta_x;
                f32 delta_z;
                s32 cella_x;
                s32 cella_z;
                s32 ambitus;
                s32 i;
                s32 j;

    si (!s || !s->genera || !(radius >= 0.0f))
    {
        redde FALSUM;
    }
    cella_x = _cella(x, s->origo_x);
    cella_z = _cella(z, s->origo_z);
    ambitus  = (s32)ceil((f64)(radius
        * (f32)MUNDUS_CELLAE_PER_UNITATEM)) + I;
    per (j = cella_z - ambitus; j <= cella_z + ambitus; j++)
    {
        per (i = cella_x - ambitus; i <= cella_x + ambitus; i++)
        {
            delta_x = (f32)(i - cella_x)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            delta_z = (f32)(j - cella_z)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            si (delta_x * delta_x + delta_z * delta_z
                > radius * radius)
            {
                perge;
            }
            si (!_intra(s, i, j))
            {
                redde FALSUM;
            }
            genus = _genus_cellae(s, _index(s, i, j));
            si (genus == MUNDUS_SOLUM_GRESSIBILE)
            {
                margo = MUNDUS_ASCENSUS_MAXIMUS;
            }
            alioquin si (genus == MUNDUS_SOLUM_SOLIDUM)
            {
                margo = MUNDUS_SOLIDI_MARGO;
            }
            alioquin si (genus == MUNDUS_SOLUM_AQUA && s->fundi)
            {
                /* aqua natabilis numquam obstat */
                perge;
            }
            alioquin
            {
                redde FALSUM;
            }
            si (_altitudo_cellae(s, _index(s, i, j)) > y + margo)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

b32
mundus_solum_aqua (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32* superficies,
                     f32* fundus)
{
    s32 cella_x;
    s32 cella_z;

    si (!s || !s->genera || !s->altitudines || !s->fundi)
    {
        redde FALSUM;
    }
    cella_x = _cella(x, s->origo_x);
    cella_z = _cella(z, s->origo_z);
    si (   !_intra(s, cella_x, cella_z)
        || _genus_cellae(s, _index(s, cella_x, cella_z))
               != MUNDUS_SOLUM_AQUA)
    {
        redde FALSUM;
    }
    si (superficies)
    {
        *superficies = _altitudo_cellae(s, _index(s, cella_x, cella_z));
    }
    si (fundus)
    {
        *fundus = s->fundi[_index(s, cella_x, cella_z)];
    }
    redde VERUM;
}

b32
mundus_solum_natandi (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius,
                     b32* aquam_tangit)
{
    MundusSoliGenus genus;
                f32 delta_x;
                f32 delta_z;
                f32 superficies;
                f32 terrae  = 0.0f;
                b32 terra   = FALSUM;
                b32 tangit  = FALSUM;
                s32 cella_x;
                s32 cella_z;
                s32 ambitus;
                s32 i;
                s32 j;

    si (   !s || !s->genera || !s->altitudines || !s->fundi
        || !(radius >= 0.0f))
    {
        redde FALSUM;
    }
    superficies  = s->aquae_altitudo;
    cella_x      = _cella(x, s->origo_x);
    cella_z      = _cella(z, s->origo_z);
    ambitus  = (s32)ceil((f64)(radius
        * (f32)MUNDUS_CELLAE_PER_UNITATEM)) + I;
    per (j = cella_z - ambitus; j <= cella_z + ambitus; j++)
    {
        per (i = cella_x - ambitus; i <= cella_x + ambitus; i++)
        {
            delta_x = (f32)(i - cella_x)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            delta_z = (f32)(j - cella_z)
                / (f32)MUNDUS_CELLAE_PER_UNITATEM;
            si (delta_x * delta_x + delta_z * delta_z
                > radius * radius)
            {
                perge;
            }
            si (!_intra(s, i, j))
            {
                redde FALSUM;
            }
            genus = _genus_cellae(s, _index(s, i, j));
            si (genus == MUNDUS_SOLUM_AQUA)
            {
                f32 h = _altitudo_cellae(s, _index(s, i, j));

                /* lacus altus supra mare: libra eius, non maris */
                superficies  = h > superficies ? h : superficies;
                tangit       = VERUM;
            }
            alioquin si (genus != MUNDUS_SOLUM_GRESSIBILE)
            {
                redde FALSUM;
            }
            alioquin
            {
                f32 h = _altitudo_cellae(s, _index(s, i, j));

                terrae  = !terra || h > terrae ? h : terrae;
                terra   = VERUM;
            }
        }
    }
    si (terra && terrae > superficies + MUNDUS_ASCENSUS_MAXIMUS)
    {
        redde FALSUM;
    }
    si (aquam_tangit)
    {
        *aquam_tangit = tangit;
    }
    redde VERUM;
}

b32
mundus_solum_licet (
    constans MundusSolum* s,
                     f32  x0,
                     f32  z0,
                     f32  x1,
                     f32  z1,
                     f32  radius)
{
    f32 differentia;
    f32 distantia;
    s32 cella_x;
    s32 cella_z;
    s32 delta_x;
    s32 delta_z;

    si (!s || !s->genera)
    {
        redde FALSUM;
    }
    cella_x = _cella(x0, s->origo_x);
    cella_z = _cella(z0, s->origo_z);
    delta_x = _cella(x1, s->origo_x);
    delta_z = _cella(z1, s->origo_z);
    si (   !_gressibilis(s, cella_x, cella_z)
        || !mundus_solum_stare(s, x1, z1, radius))
    {
        redde FALSUM;
    }
    differentia = _altitudo_cellae(s, _index(s, delta_x, delta_z))
        - _altitudo_cellae(s, _index(s, cella_x, cella_z));
    si (differentia < 0.0f)
    {
        differentia = -differentia;
    }
    distantia = (f32)sqrt((f64)((x1 - x0) * (x1 - x0)
        + (z1 - z0) * (z1 - z0)));
    redde differentia <= MUNDUS_ASCENSUS_MAXIMUS
        + MUNDUS_CLIVUS_MAXIMUS * distantia;
}

b32
mundus_solum_initium (
    constans MundusSolum* s,
                     f32  radius,
                     f32* x,
                     f32* z)
{
    f32 medium_x;
    f32 medium_z;
    f32 punctum_x;
    f32 punctum_z;
    f32 distantia;
    f32 optima    = 0.0f;
    b32 inventum  = FALSUM;
    s32 cella_x;
    s32 cella_z;

    si (!s || !s->genera || !x || !z)
    {
        redde FALSUM;
    }
    medium_x  = s->origo_x + (f32)s->latitudo * 0.5f
        / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    medium_z  = s->origo_z + (f32)s->altitudo * 0.5f
        / (f32)MUNDUS_CELLAE_PER_UNITATEM;
    per (cella_z = ZEPHYRUM; cella_z < (s32)s->altitudo; cella_z++)
    {
        per (cella_x = ZEPHYRUM; cella_x < (s32)s->latitudo; cella_x++)
        {
            punctum_x = _centrum(cella_x, s->origo_x);
            punctum_z = _centrum(cella_z, s->origo_z);
            distantia = (punctum_x - medium_x) * (punctum_x - medium_x)
                + (punctum_z - medium_z) * (punctum_z - medium_z);
            si (   (!inventum || distantia < optima)
                && mundus_solum_stare(s, punctum_x, punctum_z, radius))
            {
                inventum  = VERUM;
                optima    = distantia;
                *x        = punctum_x;
                *z        = punctum_z;
            }
        }
    }
    redde inventum;
}

/* cellae vicinae: IV directiones (x, z) */
hic_manens constans s32 VICINI[VIII] = {
    1, 0, -1, 0, 0, 1, 0, -1
};

#define PROXIMI_PASSUS  0.5f      /* inter anulos et inter cellas */
#define EXITUS_LATUS    XXXIII    /* octo unitates utrimque */
#define EXITUS_MEDIUM   XVI
#define GRADUS_EXITUS   0.6f      /* inter cellas: clivus vere ambulandus */
#define APERTI_PASSUS   VI        /* tres unitates */

/* ab (x, z) ambulando usque ad marginem quadrati exitur */
interior b32
_exitur (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius)
{
     i8 visa[EXITUS_LATUS * EXITUS_LATUS];
    s32 agmen[EXITUS_LATUS * EXITUS_LATUS];
    s32 caput = ZEPHYRUM;
    s32 cauda = I;

    memset(visa, ZEPHYRUM, magnitudo(visa));
    agmen[ZEPHYRUM] = EXITUS_MEDIUM * EXITUS_LATUS
        + EXITUS_MEDIUM;
    visa[agmen[ZEPHYRUM]] = I;
    dum (caput < cauda)
    {
        s32 q    = agmen[caput++];
        s32 a    = q % EXITUS_LATUS;
        s32 b    = q / EXITUS_LATUS;
        f32 a_x  = x + (f32)(a - EXITUS_MEDIUM) * PROXIMI_PASSUS;
        f32 a_z  = z + (f32)(b - EXITUS_MEDIUM) * PROXIMI_PASSUS;
        f32 y    = 0.0f;
        s32 d;

        si (   a == ZEPHYRUM || b == ZEPHYRUM
            || a == EXITUS_LATUS - I || b == EXITUS_LATUS - I)
        {
            redde VERUM;
        }
        (vacuum)mundus_solum_altitudo(s, a_x, a_z, &y);
        per (d = ZEPHYRUM; d < VIII; d += II)
        {
            s32 p    = q + VICINI[d] + VICINI[d + I] * EXITUS_LATUS;
            f32 p_x  = a_x + (f32)VICINI[d] * PROXIMI_PASSUS;
            f32 p_z  = a_z + (f32)VICINI[d + I] * PROXIMI_PASSUS;
            f32 h    = 0.0f;

            si (   !visa[p]
                && mundus_solum_stare(s, p_x, p_z, radius)
                && mundus_solum_altitudo(s, p_x, p_z, &h)
                && fabs((f64)(h - y)) < GRADUS_EXITUS)
            {
                visa[p]         = I;
                agmen[cauda++]  = p;
            }
        }
    }
    redde FALSUM;
}

/* circum (x, z) spatium patet: in directiones saltem IV ex VIII
 * APERTI_LONGE recte ambulatur. Rima obliqua exitum habet, sed
 * ambulans eum vix invenit */
interior b32
_apertum (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius)
{
    i32 patent = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        f64 angulus  = (f64)k * 2.0 * 3.14159265358979 / 8.0;
        f32 d_x      = (f32)sin(angulus) * PROXIMI_PASSUS;
        f32 d_z      = (f32)cos(angulus) * PROXIMI_PASSUS;
        f32 y        = 0.0f;
        f32 h        = 0.0f;
        i32 j;

        (vacuum)mundus_solum_altitudo(s, x, z, &y);
        per (j = I; j <= APERTI_PASSUS; j++)
        {
            f32 p_x = x + d_x * (f32)j;
            f32 p_z = z + d_z * (f32)j;

            si (   !mundus_solum_stare(s, p_x, p_z, radius)
                || !mundus_solum_altitudo(s, p_x, p_z, &h)
                || fabs((f64)(h - y)) >= GRADUS_EXITUS)
            {
                frange;
            }
            y = h;
        }
        patent += j > APERTI_PASSUS ? I : ZEPHYRUM;
    }
    redde patent >= IV;
}

b32
mundus_solum_proximum (
    constans MundusSolum* s,
                     f32  radius,
                     f32* x,
                     f32* z)
{
    f32 clausus_x  = 0.0f;
    f32 clausus_z  = 0.0f;
    b32 clausus    = FALSUM;
    b32 exitus     = FALSUM;
    i32 anulus;

    si (!s || !s->genera || !x || !z)
    {
        redde FALSUM;
    }
    per (anulus = ZEPHYRUM;
         (f32)anulus * PROXIMI_PASSUS <= MUNDUS_SOLUM_PROXIMUM;
         anulus++)
    {
        /* puncta in anulo fere semiunitate distant */
        i32 n = anulus * VII + I;
        f32 r = (f32)anulus * PROXIMI_PASSUS;
        i32 k;

        per (k = ZEPHYRUM; k < n; k++)
        {
            f64 angulus  = (f64)k * 2.0 * 3.14159265358979 / (f64)n;
            f32 p_x      = *x + (f32)sin(angulus) * r;
            f32 p_z      = *z + (f32)cos(angulus) * r;

            si (!mundus_solum_stare(s, p_x, p_z, radius))
            {
                perge;
            }
            si (   _apertum(s, p_x, p_z, radius)
                && _exitur(s, p_x, p_z, radius))
            {
                *x = p_x;
                *z = p_z;
                redde VERUM;
            }
            /* minus bonum: primum unde saltem exitur, aut primum */
            si (!exitus && _exitur(s, p_x, p_z, radius))
            {
                exitus     = VERUM;
                clausus    = VERUM;
                clausus_x  = p_x;
                clausus_z  = p_z;
            }
            si (!clausus)
            {
                clausus    = VERUM;
                clausus_x  = p_x;
                clausus_z  = p_z;
            }
        }
    }
    si (clausus)
    {
        *x = clausus_x;
        *z = clausus_z;
    }
    redde clausus;
}

i32
mundus_solum_attingere (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius,
                      i8* visa,
                 Piscina* piscina)
{
    memoriae_index  cellae;
               s32* acervus;
               i32  attactae  = ZEPHYRUM;
               i32  n         = ZEPHYRUM;
               s32  cella_x;
               s32  cella_z;
               s32  d;

    si (!s || !visa || !s->genera)
    {
        redde ZEPHYRUM;
    }
    cellae = (memoriae_index)s->latitudo * s->altitudo;
    memset(visa, ZEPHYRUM, cellae);
    cella_x = _cella(x, s->origo_x);
    cella_z = _cella(z, s->origo_z);
    si (   !piscina || !_intra(s, cella_x, cella_z)
        || !mundus_solum_stare(s, x, z, radius))
    {
        redde ZEPHYRUM;
    }
    acervus = (s32*)piscina_allocare(piscina,
        cellae * II * magnitudo(s32));
    si (!acervus)
    {
        redde ZEPHYRUM;
    }
    visa[_index(s, cella_x, cella_z)]  = I;
    acervus[n++]                       = cella_x;
    acervus[n++]                       = cella_z;
    dum (n > ZEPHYRUM)
    {
        f32 punctum_x;
        f32 punctum_z;

        cella_z    = acervus[--n];
        cella_x    = acervus[--n];
        punctum_x  = _centrum(cella_x, s->origo_x);
        punctum_z  = _centrum(cella_z, s->origo_z);
        attactae++;
        per (d = ZEPHYRUM; d < IV; d++)
        {
            s32 vicina_x = cella_x + VICINI[d * II];
            s32 vicina_z = cella_z + VICINI[d * II + I];

            si (   !_intra(s, vicina_x, vicina_z)
                || visa[_index(s, vicina_x, vicina_z)]
                || !mundus_solum_licet(s, punctum_x, punctum_z,
                       _centrum(vicina_x, s->origo_x),
                       _centrum(vicina_z, s->origo_z), radius))
            {
                perge;
            }
            visa[_index(s, vicina_x, vicina_z)]  = I;
            acervus[n++]                         = vicina_x;
            acervus[n++]                         = vicina_z;
        }
    }
    redde attactae;
}

/* murus inclinatus: gradus progressionis ultra cellam proximam,
 * quousque, quantum cella priorem superare debet, et quantum crepido
 * finem faciei */
#define MURI_PASSUS      0.25f
#define MURI_PROGRESSUS  4.0f
#define MURI_ASCENSUS    0.2f
#define MURI_CREPIDO     2.5f

b32
mundus_solum_murus (
    constans MundusSolum* s,
                     f32  x,
                     f32  z,
                     f32  radius,
                     f32  y,
                     f32  directio_x,
                     f32  directio_z,
             MundusMurus* murus)
{
    f32 attingit;
    f32 limen;
    f32 summa_x  = 0.0f;
    f32 summa_z  = 0.0f;
    f32 proxima  = -1.0f;
    f32 summum   = 0.0f;
    f32 ultra;
    f32 initium  = 0.0f;
    f32 longitudo;
    f32 normalis_x;
    f32 normalis_z;
    s32 cella_x;
    s32 cella_z;
    s32 i;
    s32 k;

    si (   !s || !s->genera || !s->altitudines || !s->scandibilia
        || !murus || !(radius > 0.0f))
    {
        redde FALSUM;
    }
    attingit  = radius + MUNDUS_MURI_SPATIUM;
    limen     = y + MUNDUS_ASCENSUS_MAXIMUS;
    per (cella_z = _cella(z - attingit, s->origo_z);
        cella_z <= _cella(z + attingit, s->origo_z); cella_z++)
    {
        per (cella_x = _cella(x - attingit, s->origo_x);
            cella_x <= _cella(x + attingit, s->origo_x); cella_x++)
        {
            memoriae_index q;
                       f32 spatium_x;
                       f32 spatium_z;
                       f32 distantia;

            si (!_intra(s, cella_x, cella_z))
            {
                perge;
            }
            q = _index(s, cella_x, cella_z);
            si (!s->scandibilia[q] || !(s->altitudines[q] > limen))
            {
                perge;
            }
            spatium_x = _centrum(cella_x, s->origo_x) - x;
            spatium_z = _centrum(cella_z, s->origo_z) - z;
            distantia  = (f32)sqrt((f64)(spatium_x * spatium_x
                + spatium_z * spatium_z));
            si (distantia > attingit || distantia < 0.0001f)
            {
                perge;
            }
            summa_x += spatium_x / distantia;
            summa_z += spatium_z / distantia;
            si (proxima < 0.0f || distantia < proxima)
            {
                proxima  = distantia;
                summum   = s->altitudines[q];
            }
        }
    }
    longitudo = (f32)sqrt((f64)(summa_x * summa_x
        + summa_z * summa_z));
    si (proxima < 0.0f || longitudo < 0.0001f)
    {
        redde FALSUM;
    }
    normalis_x = -summa_x / longitudo;
    normalis_z = -summa_z / longitudo;
    longitudo = (f32)sqrt((f64)(directio_x * directio_x
        + directio_z * directio_z));
    si (   longitudo > 0.0001f
        && -(directio_x * normalis_x + directio_z * normalis_z)
            < 0.5f * longitudo)
    {
        redde FALSUM;
    }
    /* crepido supra murum: cella paulo ultra proximam */
    i = _cella(x - normalis_x * (proxima + 0.35f), s->origo_x);
    k = _cella(z - normalis_z * (proxima + 0.35f), s->origo_z);
    si (_intra(s, i, k))
    {
        ultra = s->altitudines[_index(s, i, k)];
        si (s->scandibilia[_index(s, i, k)] && ultra > limen)
        {
            summum   = ultra;
            initium  = 0.35f;
        }
    }
    /* MURUS INCLINATUS (rupes terrae: facies quae per cellas plures
     * ascendit): summum est ubi ascensus desinit. Per cellas
     * scandibiles ultra progredimur dum quaeque priorem superat;
     * crepido NON scandibilis proxime supra finem (non plus quam
     * MURI_CREPIDO altior) summum est. Murus rectus (cellae eiusdem
     * altitudinis, ultra eas humus) hic non mutatur */
    {
        f32 passus;

        per (passus = proxima + initium + MURI_PASSUS;
            passus <= proxima + MURI_PROGRESSUS; passus += MURI_PASSUS)
        {
            i = _cella(x - normalis_x * passus, s->origo_x);
            k = _cella(z - normalis_z * passus, s->origo_z);
            si (!_intra(s, i, k))
            {
                frange;
            }
            ultra = s->altitudines[_index(s, i, k)];
            si (   s->scandibilia[_index(s, i, k)]
                && ultra >= summum + MURI_ASCENSUS)
            {
                summum = ultra;
                perge;
            }
            si (   !s->scandibilia[_index(s, i, k)]
                && ultra > summum && ultra <= summum + MURI_CREPIDO)
            {
                summum = ultra;
            }
            frange;
        }
    }
    murus->summum      = summum;
    murus->normalis_x  = normalis_x;
    murus->normalis_z  = normalis_z;
    murus->distantia   = proxima;
    redde VERUM;
}

MundusSolum
mundus_solum_corporis (
    constans MundusSolum* s,
                     f32  y,
                     f32  limen)
{
    MundusSolum copia;

    si (!s)
    {
        memset(&copia, ZEPHYRUM, magnitudo(copia));
        redde copia;
    }
    copia             = *s;
    copia.pedes_noti  = VERUM;
    copia.pedes       = y;
    copia.limen       = limen;
    redde copia;
}
