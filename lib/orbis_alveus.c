/* orbis_alveus.c - alvei et ripae fluminum; vide orbis_alveus.h et
 * lib/orbis_alveus.worklog.md */
#include "orbis_alveus.h"
#include <math.h>

/* fundus: profunditas media = basis + pars semilatitudinis */
#define FUNDI_BASIS     0.35f
#define FUNDI_PARS      0.12f
#define FUNDI_SUMMUM    2.6f
/* libra lacus tantum supra flumen: cella sicca aquam planam amittit */
#define LIBRAE_DISCRIMEN 0.10f

nomen structura {
    f32 x;
    f32 z;
    f32 d_x;            /* ad punctum proximum */
    f32 d_z;
    f32 inversum;       /* 1 / longitudo quadrata; 0: punctum */
    f32 semi;
    f32 d_semi;
    f32 libra;
    f32 d_libra;
    b32 aperta;
} Segmentum;

structura OrbisAlvei {
          s32  x0;
          s32  z0;
          s32  latus;
    Segmentum* segmenta;
          s32  segmentorum;
          s32* primum;      /* per cellam (latus * latus + I) */
          s32* index;       /* segmenta cellarum, ordine cellarum */
};

interior f32
_dimidium (
    constans OrbisFluminisPunctum* p)
{
    f32 s = (f32)p->latitudo / (f32)FIXUS_UNUM * 0.5f;

    redde s < ORBIS_ALVEI_DIMIDIUM ? ORBIS_ALVEI_DIMIDIUM : s;
}

interior s32
_coercere (
    s32 v,
    s32 imum,
    s32 summum)
{
    redde v < imum ? imum : v > summum ? summum : v;
}

interior s32
_cellam (
    f32 v,
    s32 initium,
    s32 latus)
{
    redde _coercere((s32)floor((f64)v / (f64)ORBIS_CELLA) - initium,
        ZEPHYRUM, latus - I);
}

/* cellae quas segmentum cum spatio ripae tangit */
interior vacuum
_fines (
    constans OrbisAlvei* a,
     constans Segmentum* s,
                    s32* fines)
{
    f32 spatium = ORBIS_RIPAE_SPATIUM + s->semi
        + (s->d_semi > 0.0f ? s->d_semi : 0.0f);
    f32 x_a = s->d_x < 0.0f ? s->x + s->d_x : s->x;
    f32 x_b = s->d_x < 0.0f ? s->x : s->x + s->d_x;
    f32 z_a = s->d_z < 0.0f ? s->z + s->d_z : s->z;
    f32 z_b = s->d_z < 0.0f ? s->z : s->z + s->d_z;

    fines[ZEPHYRUM]  = _cellam(x_a - spatium, a->x0, a->latus);
    fines[I]         = _cellam(x_b + spatium, a->x0, a->latus);
    fines[II]        = _cellam(z_a - spatium, a->z0, a->latus);
    fines[III]       = _cellam(z_b + spatium, a->z0, a->latus);
}

/* distantia a ripa segmenti; *t pars segmenti proxima */
interior f32
_ripa_segmenti (
    constans Segmentum* s,
                   f32  x,
                   f32  z,
                   f32* t)
{
    f32 p_x  = x - s->x;
    f32 p_z  = z - s->z;
    f32 v    = (p_x * s->d_x + p_z * s->d_z) * s->inversum;

    v    = v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
    p_x  -= s->d_x * v;
    p_z  -= s->d_z * v;
    *t   = v;
    redde (f32)sqrt((f64)(p_x * p_x + p_z * p_z)) - s->semi
        - s->d_semi * v;
}

interior b32
_corpus_est (
    constans OrbisAqua* aqua,
                   s32  q)
{
    redde aqua->lacus[q] != ZEPHYRUM
        || aqua->aqua[q] - aqua->altitudo[q] > ORBIS_STAGNI_ALTITUDO;
}

/* aquam planam cellarum siccarum tollere quas flumen inferius secat */
interior vacuum
_aquam_secare (
    constans OrbisAlvei* a,
     constans OrbisAqua* aqua,
             OrbisLibra* libra)
{
    s32 q;

    per (q = ZEPHYRUM; q < a->latus * a->latus; q++)
    {
        f32 x0 = (f32)((a->x0 + q % a->latus) * ORBIS_CELLA);
        f32 z0 = (f32)((a->z0 + q / a->latus) * ORBIS_CELLA);
        f32 plana;
        s32 k;

        si (   libra->aqua[q] == ORBIS_AQUA_NULLA
            || _corpus_est(aqua, q)
            || a->primum[q]   == a->primum[q + I])
        {
            perge;
        }
        plana = (f32)libra->aqua[q] / (f32)FIXUS_UNUM;
        per (k = a->primum[q]; k < a->primum[q + I]; k++)
        {
            constans Segmentum* s = &a->segmenta[a->index[k]];
            /* punctum segmenti medium intra cellam latam alveo */
            f32 x = s->x + s->d_x * 0.5f - x0;
            f32 z = s->z + s->d_z * 0.5f - z0;

            si (   x > -s->semi && x < (f32)ORBIS_CELLA + s->semi
                && z > -s->semi && z < (f32)ORBIS_CELLA + s->semi
                && s->libra + s->d_libra < plana - LIBRAE_DISCRIMEN)
            {
                libra->aqua[q]     = ORBIS_AQUA_NULLA;
                libra->stagnum[q]  = ZEPHYRUM;
                frange;
            }
        }
    }
}

OrbisAlvei*
orbis_alveos_parare (
                  Piscina* piscina,
       constans OrbisAqua* aqua,
               OrbisLibra* libra,
    constans OrbisFlumina* f)
{
    OrbisAlvei* a;
           s32  cellae;
           s32  c;
           s32  k;
           s32  transitus;

    si (   !piscina || !aqua || !libra || !f
        || libra->latus != aqua->latus)
    {
        redde NIHIL;
    }
    cellae = aqua->latus * aqua->latus;
    a = (OrbisAlvei*)piscina_allocare_ordinatum(piscina,
        magnitudo(OrbisAlvei), VIII);
    si (!a)
    {
        redde NIHIL;
    }
    a->x0           = aqua->x0;
    a->z0           = aqua->z0;
    a->latus        = aqua->latus;
    a->segmentorum  = ZEPHYRUM;
    a->index        = NIHIL;
    a->segmenta     = (Segmentum*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(f->punctorum + I) * magnitudo(Segmentum),
        VIII);
    a->primum = (s32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(cellae + I) * magnitudo(s32), VIII);
    si (!a->segmenta || !a->primum)
    {
        redde NIHIL;
    }
    per (c = ZEPHYRUM; c < f->cursuum; c++)
    {
        per (k = ZEPHYRUM; k + I < f->cursus[c].numerus; k++)
        {
            constans OrbisFluminisPunctum* p =
                &f->puncta[f->cursus[c].primum + k];
            Segmentum* s = &a->segmenta[a->segmentorum++];
                  f32  q2;
                  s32  q;

            s->x = (f32)p->x / (f32)ORBIS_FLUMINIS_UNITAS;
            s->z = (f32)p->z / (f32)ORBIS_FLUMINIS_UNITAS;
            s->d_x = (f32)p[I].x / (f32)ORBIS_FLUMINIS_UNITAS
                - s->x;
            s->d_z = (f32)p[I].z / (f32)ORBIS_FLUMINIS_UNITAS
                - s->z;
            s->semi      = _dimidium(p);
            s->d_semi    = _dimidium(p + I) - s->semi;
            s->libra     = (f32)p->libra / (f32)FIXUS_UNUM;
            s->d_libra   = (f32)p[I].libra / (f32)FIXUS_UNUM - s->libra;
            q2           = s->d_x * s->d_x + s->d_z * s->d_z;
            s->inversum  = q2 > 1.0e-6f ? 1.0f / q2 : 0.0f;
            q = _cellam(s->z + s->d_z * 0.5f, a->z0, a->latus)
                * a->latus
                + _cellam(s->x + s->d_x * 0.5f, a->x0, a->latus);
            /* ubi aqua plana ad libram fluminis vere pingitur */
            s->aperta = libra->aqua[q] != ORBIS_AQUA_NULLA
                && libra->aqua[q] >= p->libra - FIXUS_UNUM / XX
                && libra->aqua[q] <= p->libra + FIXUS_UNUM / IV;
        }
    }
    /* INDEX: transitus primus numerat, secundus ponit */
    per (k = ZEPHYRUM; k <= cellae; k++)
    {
        a->primum[k] = ZEPHYRUM;
    }
    per (transitus = ZEPHYRUM; transitus < II; transitus++)
    {
        per (k = a->segmentorum - I; k >= ZEPHYRUM; k--)
        {
            s32 fines[IV];
            s32 x;
            s32 z;

            _fines(a, &a->segmenta[k], fines);
            per (z = fines[II]; z <= fines[III]; z++)
            {
                per (x = fines[ZEPHYRUM]; x <= fines[I]; x++)
                {
                    si (transitus == ZEPHYRUM)
                    {
                        a->primum[z * a->latus + x]++;
                    }
                    alioquin
                    {
                        a->index[--a->primum[z * a->latus + x]] = k;
                    }
                }
            }
        }
        si (transitus == ZEPHYRUM)
        {
            s32 summa = ZEPHYRUM;

            /* primum[q] = finis cellae q; positio retro descendit */
            per (k = ZEPHYRUM; k <= cellae; k++)
            {
                summa         += a->primum[k];
                a->primum[k]  = summa;
            }
            a->index = (s32*)piscina_allocare_ordinatum(piscina,
                (memoriae_index)(summa + I) * magnitudo(s32), VIII);
            si (!a->index)
            {
                redde NIHIL;
            }
        }
    }
    _aquam_secare(a, aqua, libra);
    redde a;
}

b32
orbis_ripam_quaerere (
    constans OrbisAlvei* a,
                    f32  x,
                    f32  z,
              OrbisRipa* ripa)
{
    f32 optima   = ORBIS_RIPAE_SPATIUM;
    f32 pars     = 0.0f;
    s32 inventa  = -I;
    s32 q;
    s32 k;
    f32 u;
    f32 w;

    si (!a || !ripa)
    {
        redde FALSUM;
    }
    u = x / (f32)ORBIS_CELLA - (f32)a->x0;
    w = z / (f32)ORBIS_CELLA - (f32)a->z0;
    si (   u < 0.0f || w < 0.0f || u >= (f32)a->latus
        || w >= (f32)a->latus)
    {
        redde FALSUM;
    }
    q = (s32)w * a->latus + (s32)u;
    per (k = a->primum[q]; k < a->primum[q + I]; k++)
    {
        f32 t;
        f32 d = _ripa_segmenti(&a->segmenta[a->index[k]], x, z, &t);

        si (d < optima)
        {
            optima   = d;
            pars     = t;
            inventa  = a->index[k];
        }
    }
    si (inventa < ZEPHYRUM)
    {
        redde FALSUM;
    }
    {
        constans Segmentum* s = &a->segmenta[inventa];

        ripa->ripa      = optima;
        ripa->dimidium  = s->semi + s->d_semi * pars;
        ripa->libra     = s->libra + s->d_libra * pars;
        ripa->aperta    = s->aperta;
    }
    redde VERUM;
}

f32
orbis_alvei_solum (
    constans OrbisRipa* r,
                   f32  solum,
                   f32  libra_lenis)
{
    f32 d;
    f32 summum;
    f32 formatum;
    f32 tutum;
    f32 pondus;

    si (!r || r->ripa >= ORBIS_RIPAE_SPATIUM)
    {
        redde solum;
    }
    d = r->ripa;
    si (d <= 0.0f)
    {
        f32 altum  = FUNDI_BASIS + FUNDI_PARS * r->dimidium;
        f32 pars   = 1.0f + d / r->dimidium;
        f32 fundus;

        altum   = altum > FUNDI_SUMMUM ? FUNDI_SUMMUM : altum;
        fundus  = r->libra - altum * (1.0f - pars * pars);
        redde r->aperta && solum < fundus ? solum : fundus;
    }
    /* RIPA: clivus a flumine crescit, ut in ORBIS_RIPAE_SPATIUM solum
     * integrum attingatur */
    summum    = r->libra + 0.5f * d + 0.1f * d * d;
    formatum  = solum > summum ? summum : solum;
    si (!r->aperta)
    {
        f32 e = d - 1.0f;
        f32 agger = r->libra + (e <= 0.0f ? 0.25f * d
            : 0.25f - 0.35f * e - 0.10f * e * e);

        formatum = formatum < agger ? agger : formatum;
    }
    /* litus lacus vicini manet */
    tutum = libra_lenis + 0.3f < solum ? libra_lenis + 0.3f : solum;
    si (tutum > formatum)
    {
        pondus    = (d - 0.5f) / 3.5f;
        pondus    = pondus < 0.0f ? 0.0f : pondus > 1.0f ? 1.0f
            : pondus;
        formatum  += (tutum - formatum) * pondus;
    }
    redde formatum;
}
