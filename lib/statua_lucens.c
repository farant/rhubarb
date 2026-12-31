/* statua_lucens.c - vide statua_lucens.h */

#include "statua_lucens.h"
#include <math.h>
#include <string.h>

#define ACERVI_LATUS    0.9f     /* triangula propiora unum fontem agunt */
#define ALTITUDO_MINIMA 0.08f    /* infra: signum planum */
#define AREA_LUCERNAE   0.36f    /* huius vis I est */
#define VIS_MINIMA      0.6f     /* flores, oculi: ornatus manent */
#define VIS_MAXIMA      1.7f
#define LUX             3.8f
#define RADIUS_MINIMUS  4.0f
#define RADIUS_PER_VIM  3.0f

nomen structura {
    f32 summa[III];      /* media triangulorum per areas */
    f32 color[III];
    f32 imum;
    f32 summum;
} Acervus;

interior vacuum
_triangulum_addere (
     constans Statua* s,
        constans i32* indices,
        constans f32* color,
                 i32  nodus,
          StatuaFons* fontes,
             Acervus* acervi,
                 i32* numerus)
{
    constans f32* p[III];
             f32  medium[III];
             f32  a[III];
             f32  b[III];
             f32  area;
             f32  proximum  = 0.0f;
             i32  quis      = *numerus;
             i32  k;
             i32  j;

    per (k = ZEPHYRUM; k < III; k++)
    {
        p[k] = s->positiones + indices[k] * III;
    }
    per (j = ZEPHYRUM; j < III; j++)
    {
        medium[j]  = (p[ZEPHYRUM][j] + p[I][j] + p[II][j]) / 3.0f;
        a[j]       = p[I][j] - p[ZEPHYRUM][j];
        b[j]       = p[II][j] - p[ZEPHYRUM][j];
    }
    area = 0.5f * (f32)sqrt((f64)((a[I] * b[II] - a[II] * b[I])
        * (a[I] * b[II] - a[II] * b[I]) + (a[II] * b[ZEPHYRUM]
        - a[ZEPHYRUM] * b[II]) * (a[II] * b[ZEPHYRUM] - a[ZEPHYRUM]
        * b[II]) + (a[ZEPHYRUM] * b[I] - a[I] * b[ZEPHYRUM])
        * (a[ZEPHYRUM] * b[I] - a[I] * b[ZEPHYRUM])));
    si (!(area > 1.0e-9f))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < *numerus; k++)
    {
        f32 d = 0.0f;

        per (j = ZEPHYRUM; j < III; j++)
        {
            f32 q = acervi[k].summa[j] / fontes[k].area - medium[j];

            d += q * q;
        }
        si (fontes[k].nodus != nodus)
        {
            /* spatia nodorum diversa sunt: solum si locus deest */
            d += 1.0e6f;
        }
        si (quis == *numerus || d < proximum)
        {
            quis      = k;
            proximum  = d;
        }
    }
    si (   *numerus < STATUA_LUCENS_FONTES && (quis == *numerus
        || proximum > ACERVI_LATUS * ACERVI_LATUS))
    {
        quis = *numerus;
        memset(&fontes[quis], ZEPHYRUM, magnitudo(fontes[quis]));
        memset(&acervi[quis], ZEPHYRUM, magnitudo(acervi[quis]));
        fontes[quis].nodus   = nodus;
        acervi[quis].imum    = medium[I];
        acervi[quis].summum  = medium[I];
        (*numerus)++;
    }
    si (fontes[quis].nodus != nodus)
    {
        redde;
    }
    fontes[quis].area += area;
    per (j = ZEPHYRUM; j < III; j++)
    {
        f32 y = p[j][I];

        acervi[quis].summa[j] += medium[j] * area;
        acervi[quis].color[j] += color[j] * area;
        acervi[quis].imum      = y < acervi[quis].imum ? y
            : acervi[quis].imum;
        acervi[quis].summum = y > acervi[quis].summum ? y
            : acervi[quis].summum;
    }
}

i32
statua_lucens_legere (
    constans Statua* s,
         StatuaFons* fontes)
{
    Acervus acervi[STATUA_LUCENS_FONTES];
        i32 numerus  = ZEPHYRUM;
        i32 manent   = ZEPHYRUM;
        i32 nodus;
        i32 k;
        i32 j;

    si (!s || !fontes)
    {
        redde ZEPHYRUM;
    }
    per (nodus = ZEPHYRUM; nodus < s->nodorum; nodus++)
    {
        constans StatuaRete* rete;

        si (s->nodi[nodus].rete < ZEPHYRUM)
        {
            perge;
        }
        rete = &s->retia[s->nodi[nodus].rete];
        per (k = ZEPHYRUM; k < rete->partium; k++)
        {
            constans StatuaPars* pars = &s->partes[rete->pars_prima
                + k];

            si (   pars->materia < ZEPHYRUM
                || !s->materiae[pars->materia].emissiva)
            {
                perge;
            }
            per (j = ZEPHYRUM; j + II < pars->indicum; j += III)
            {
                _triangulum_addere(s, s->indices + pars->index_primus
                    + j, s->materiae[pars->materia].color, nodus,
                    fontes, acervi, &numerus);
            }
        }
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 maximus = 0.0f;

        si (   fontes[k].area <= 0.0f
            || acervi[k].summum - acervi[k].imum < ALTITUDO_MINIMA)
        {
            perge;
        }
        fontes[manent].nodus  = fontes[k].nodus;
        fontes[manent].area   = fontes[k].area;
        per (j = ZEPHYRUM; j < III; j++)
        {
            fontes[manent].medium[j] = acervi[k].summa[j]
                / fontes[manent].area;
            maximus = acervi[k].color[j] > maximus
                ? acervi[k].color[j] : maximus;
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            fontes[manent].color[j] = maximus > 0.0f
                ? acervi[k].color[j] / maximus : 0.0f;
        }
        manent += maximus > 0.0f ? I : ZEPHYRUM;
    }
    redde manent;
}

b32
statua_lucens_focus (
         constans StatuaFons* fons,
       constans StatuaLocata* locata,
          StatuaPictrixFocus* focus)
{
    StereometriaMatrix m = locata->matrices
        ? stereometria_multiplicare(locata->locatio,
            locata->matrices[fons->nodus]) : locata->locatio;
    StereometriaVector p = stereometria_punctum_transformare(m,
        stereometria_vector(fons->medium[ZEPHYRUM], fons->medium[I],
        fons->medium[II]), NIHIL);
    StereometriaVector u = stereometria_punctum_transformare(m,
        stereometria_vector(fons->medium[ZEPHYRUM],
        fons->medium[I] + 1.0f, fons->medium[II]), NIHIL);
    f32 x = u.x - p.x;
    f32 y = u.y - p.y;
    f32 z = u.z - p.z;
    /* scala quadrata areae sufficit */
    f32 vis = (f32)sqrt((f64)(fons->area * (x * x + y * y + z * z)
        / AREA_LUCERNAE));
    i32 k;

    si (vis < VIS_MINIMA)
    {
        redde FALSUM;
    }
    vis = vis < VIS_MAXIMA ? vis : VIS_MAXIMA;
    memset(focus, ZEPHYRUM, magnitudo(*focus));
    focus->locus[ZEPHYRUM]  = p.x;
    focus->locus[I]         = p.y;
    focus->locus[II]        = p.z;
    focus->radius           = RADIUS_MINIMUS + RADIUS_PER_VIM * vis;
    per (k = ZEPHYRUM; k < III; k++)
    {
        focus->lux[k] = LUX * vis * fons->color[k];
    }
    redde VERUM;
}
