/* oppidum_ripa.c - vide oppidum_ripa.h */
#include "oppidum_ripa.h"
#include <math.h>
#include "fixus.h"
#include "oppidum_materia.h"
#include "stereometria.h"
#include <string.h>

#define U            OPPIDUM_UNITAS
#define PASSUS       (U * II)
#define LATUS        81              /* cellae craticulae */
#define CELLAE       (LATUS * LATUS)
#define GRADUS_Y     (U / II)        /* altitudinum gradus */
#define LIBRAE       XX
#define DIRECTIONES  XVI
#define STATUS       (CELLAE * LIBRAE * DIRECTIONES)
#define SEMI         (U * VII / V)
#define DISCUS       (U * VII / IV)
#define A_DOMO       (U * V / II)     /* medium viae ab operibus */
#define A_VIA        (U * III / II)    /* ultra marginem eius */
#define A_MURO       (U * V / II)
#define FLEXUS       II              /* summus per passum */
#define INFINITUM    0x3FFFFFFF
#define PES_MERSUS   U
#define RIPA_SUPRA   (U * III / II)

hic_manens constans s32 D_X[DIRECTIONES] = {
    0, 1, 1, 2, 1, 2, 1, 1, 0, -1, -1, -2, -1, -2, -1, -1
};
hic_manens constans s32 D_Z[DIRECTIONES] = {
    1, 2, 1, 1, 0, -1, -1, -2, -1, -2, -1, -1, 0, 1, 1, 2
};

nomen structura {
    s32 basis;           /* solum altissimum sub via, in GRADIBUS_Y,
                          * sursum rotundatum */
    s32 solum;           /* infimum, partes */
    b32 libera;
    b32 ripa;
} Cella;

nomen structura {
    constans Oppidum* o;
    constans OppidumSubstructio* murus;
                 s32  x0;
                 s32  z0;
               Cella* cellae;
                 s32* pretia;
                 s32* ab;        /* status prior; -I initium */
                 s32* acervus;   /* acervus binarius statuum */
                 s32* loci;      /* status in acervo; -I: abest */
                 s32  numerus;
} Iter;

interior s32
_minor (
    s32 a,
    s32 b)
{
    redde a < b ? a : b;
}

interior s32
_maior (
    s32 a,
    s32 b)
{
    redde a > b ? a : b;
}

interior s32
_longitudo (
    s32 x,
    s32 z)
{
    redde (s32)fixus_radix((i64)((s64)x * x + (s64)z * z));
}

/* ordo totus: pretium, deinde index: exitus unus in omni machina */
interior b32
_prior (
    constans Iter* t,
              s32  a,
              s32  b)
{
    redde t->pretia[a] < t->pretia[b] || (t->pretia[a] == t->pretia[b]
        && a < b);
}

interior vacuum
_in_acervo_ponere (
    Iter* t,
     s32  locus,
     s32  status)
{
    t->acervus[locus]  = status;
    t->loci[status]    = locus;
}

interior vacuum
_sursum (
    Iter* t,
     s32  locus)
{
    s32 status = t->acervus[locus];

    dum (   locus > ZEPHYRUM && _prior(t, status, t->acervus[(locus - I)
                / II]))
    {
        _in_acervo_ponere(t, locus, t->acervus[(locus - I) / II]);
        locus = (locus - I) / II;
    }
    _in_acervo_ponere(t, locus, status);
}

interior s32
_minimum_tollere (
    Iter* t)
{
    s32 minimum  = t->acervus[ZEPHYRUM];
    s32 status   = t->acervus[--t->numerus];
    s32 locus    = ZEPHYRUM;

    t->loci[minimum] = -I;
    si (t->numerus == ZEPHYRUM)
    {
        redde minimum;
    }
    per (;;)
    {
        s32 k = locus * II + I;

        si (k >= t->numerus)
        {
            frange;
        }
        si (   k + I < t->numerus && _prior(t, t->acervus[k + I],
                t->acervus[k]))
        {
            k++;
        }
        si (!_prior(t, t->acervus[k], status))
        {
            frange;
        }
        _in_acervo_ponere(t, locus, t->acervus[k]);
        locus = k;
    }
    _in_acervo_ponere(t, locus, status);
    redde minimum;
}

interior vacuum
_proponere (
    Iter* t,
     s32  status,
     s32  pretium,
     s32  ab)
{
    si (pretium >= t->pretia[status])
    {
        redde;
    }
    t->pretia[status]  = pretium;
    t->ab[status]      = ab;
    si (t->loci[status] < ZEPHYRUM)
    {
        t->acervus[t->numerus]  = status;
        t->loci[status]         = t->numerus++;
    }
    _sursum(t, t->loci[status]);
}

interior s32
_status (
    s32 cella,
    s32 libra,
    s32 directio)
{
    redde (cella * LIBRAE + libra) * DIRECTIONES + directio;
}

/* distantia a segmento */
interior s32
_a_segmento (
    s32 x,
    s32 z,
    s32 a_x,
    s32 a_z,
    s32 b_x,
    s32 b_z)
{
    s32 d_x  = b_x - a_x;
    s32 d_z  = b_z - a_z;
    s64 l    = (s64)d_x * d_x + (s64)d_z * d_z;
    s64 p    = (s64)(x - a_x) * d_x + (s64)(z - a_z) * d_z;

    p = p < ZEPHYRUM ? ZEPHYRUM : p > l ? l : p;
    si (l > ZEPHYRUM)
    {
        a_x += (s32)(p * d_x / l);
        a_z += (s32)(p * d_z / l);
    }
    redde _longitudo(x - a_x, z - a_z);
}

/* opera oppidi via occupata: domus, viae, moenia, murus sustinens.
 * (oppidum_spatium iuxta vias spatium non dicit) */
interior b32
_obstat (
    constans Iter* t,
              s32  x,
              s32  z,
              s32  y)
{
    constans Oppidum* o = t->o;
                 s32  k;
                 s32  i;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a      = &o->aedificia[k];
                               b32  intus  = VERUM;

        si (   x < a->x[ZEPHYRUM] - U * XXX || x > a->x[ZEPHYRUM] + U
                * XXX
            || z < a->z[ZEPHYRUM] - U * XXX || z > a->z[ZEPHYRUM] + U
                * XXX)
        {
            perge;
        }
        per (i = ZEPHYRUM; i < IV; i++)
        {
            s32 j = (i + I) & III;

            si (_a_segmento(x, z, a->x[i], a->z[i], a->x[j], a->z[j])
                < A_DOMO)
            {
                redde VERUM;
            }
            intus = intus && (s64)(a->x[j] - a->x[i]) * (z - a->z[i])
                - (s64)(a->z[j] - a->z[i]) * (x - a->x[i]) >= ZEPHYRUM;
        }
        si (intus)
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        constans OppidumTaenia* v = &o->taeniae[k];

        per (i = ZEPHYRUM; i + I < v->puncta; i++)
        {
            s32 semi = _longitudo(v->a_x[i] - v->b_x[i], v->a_z[i]
                - v->b_z[i]) / II;

            si (_a_segmento(x, z, (v->a_x[i] + v->b_x[i]) / II,
                    (v->a_z[i] + v->b_z[i]) / II, (v->a_x[i + I]
                        + v->b_x[i + I]) / II, (v->a_z[i + I]
                        + v->b_z[i + I]) / II) < semi + A_VIA)
            {
                redde VERUM;
            }
        }
    }
    per (k = ZEPHYRUM; k < o->murorum; k++)
    {
        constans OppidumMurus* w = &o->muri[k];

        si (_a_segmento(x, z, w->x[ZEPHYRUM], w->z[ZEPHYRUM], w->x[I],
                w->z[I]) < w->crassitudo / II + A_MURO)
        {
            redde VERUM;
        }
    }
    per (k = ZEPHYRUM; t->murus && k < t->murus->camporum; k++)
    {
        constans OppidumCampus* c = &t->murus->campi[k];
          constans OppidumPila* a = &t->murus->pilae[c->a];
          constans OppidumPila* b = &t->murus->pilae[c->b];

        si (_a_segmento(x, z, a->x, a->z, b->x, b->z)
            < oppidum_substructionis_foras(c->summum, y,
                OPPIDUM_SUBSTRUCTIO_PILA) + A_MURO)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_cellas_legere (
               Iter* t,
    OppidumAltitudo  aqua,
    constans vacuum* datum)
{
    s32 c;

    per (c = ZEPHYRUM; c < CELLAE; c++)
    {
         Cella* q       = &t->cellae[c];
           s32  x       = t->x0 + c % LATUS * PASSUS;
           s32  z       = t->z0 + c / LATUS * PASSUS;
           s32  summum  = -INFINITUM;
           s32  vicina  = OPPIDUM_RIPA_SICCA;
           s32  k;

        q->solum = INFINITUM;
        per (k = ZEPHYRUM; k < IX; k++)
        {
            s32 a = (k % III - I) * DISCUS;
            s32 b = (k / III - I) * DISCUS;
            s32 y;

            si (a != ZEPHYRUM && b != ZEPHYRUM)
            {
                a = a * V / VII;
                b = b * V / VII;
            }
            y         = oppidum_solum(t->o, x + a, z + b);
            summum    = _maior(summum, y);
            q->solum  = _minor(q->solum, y);
            /* aqua intra unitates VI */
            y = aqua(datum, x + (k % III - I) * U * VI, z + (k / III
                    - I) * U * VI);
            si (y > oppidum_solum(t->o, x + (k % III - I) * U * VI, z
                    + (k / III - I) * U * VI))
            {
                vicina = _maior(vicina, y);
            }
        }
        /* altitudines negativae quoque sursum rotundantur */
        q->basis = -((-summum + 1024 * GRADUS_Y) / GRADUS_Y - 1024);
        q->libera = !_obstat(t, x, z, summum)
            && summum > aqua(datum, x, z);
        q->ripa = q->libera && vicina > OPPIDUM_RIPA_SICCA
            && summum - vicina <= RIPA_SUPRA && summum >= vicina;
    }
}

/* a margine viae carrariae foras: ubi solum viae aequum est */
interior vacuum
_initia_ponere (
                      Iter* t,
    constans OppidumTaenia* v)
{
    s32 i;

    per (i = VI; i < v->puncta - II; i++)
    {
        s32 latus;

        per (latus = -I; latus <= I; latus += II)
        {
            s32 a_x  = latus < ZEPHYRUM ? v->a_x[i] : v->b_x[i];
            s32 a_z  = latus < ZEPHYRUM ? v->a_z[i] : v->b_z[i];
            s32 d_x  = latus * (v->b_x[i] - v->a_x[i]);
            s32 d_z  = latus * (v->b_z[i] - v->a_z[i]);
            s32 l    = _maior(I, _longitudo(d_x, d_z));
            s32 x    = (a_x + d_x * II * U / l - t->x0 + PASSUS / II)
                / PASSUS;
            s32 z    = (a_z + d_z * II * U / l - t->z0 + PASSUS / II)
                / PASSUS;
            s32 k;
            s32 d;

            si (   x < ZEPHYRUM || z < ZEPHYRUM || x >= LATUS || z
                >= LATUS)
            {
                perge;
            }
            k = (v->y[i] + GRADUS_Y / II) / GRADUS_Y - t->cellae[z
                * LATUS + x].basis;
            /* terra iuxta viam paulo altior: gradus unus aut duo */
            si (k < -II || k >= LIBRAE - I)
            {
                perge;
            }
            k = _maior(ZEPHYRUM, k);
            /* exit a via foras, non per eam */
            per (d = ZEPHYRUM; d < DIRECTIONES; d++)
            {
                si ((s64)D_X[d] * d_x + (s64)D_Z[d] * d_z >= ZEPHYRUM)
                {
                    _proponere(t, _status(z * LATUS + x, k, d),
                        ZEPHYRUM, -I);
                }
            }
        }
    }
}

interior vacuum
_ab_statu (
    Iter* t,
     s32  status)
{
    s32 cella  = status / (LIBRAE * DIRECTIONES);
    s32 libra  = status / DIRECTIONES % LIBRAE;
    s32 prior  = status % DIRECTIONES;
    s32 y      = t->cellae[cella].basis + libra;
    s32 f;

    per (f = -FLEXUS; f <= FLEXUS; f++)
    {
        s32 d         = (prior + f + DIRECTIONES) % DIRECTIONES;
        s32 x         = cella % LATUS + D_X[d];
        s32 z         = cella / LATUS + D_Z[d];
        s32 quadrata  = D_X[d] * D_X[d] + D_Z[d] * D_Z[d];
        /* longitudo in XVI partibus passus; casus summus in GRADIBUS */
        s32 longa   = quadrata == I ? XVI : quadrata == II ? 23 : 36;
        s32 casus_summus = quadrata == I ? II : quadrata == II ? III
            : V;
        constans Cella* q;
                   s32  k;

        si (x < ZEPHYRUM || z < ZEPHYRUM || x >= LATUS || z >= LATUS)
        {
            perge;
        }
        q = &t->cellae[z * LATUS + x];
        si (!q->libera)
        {
            perge;
        }
        /* saltus longus: cellae mediae quoque infra viam */
        si (quadrata > I)
        {
                       s32  h_x = D_X[d] / (quadrata == V ? II : I);
                       s32  h_z = D_Z[d] / (quadrata == V ? II : I);
            constans Cella* i;
            constans Cella* j;

            si (quadrata == V)
            {
                i = &t->cellae[(cella / LATUS + h_z) * LATUS + cella
                    % LATUS + h_x];
                j = &t->cellae[(z - h_z) * LATUS + x - h_x];
            }
            alioquin
            {
                i = &t->cellae[(cella / LATUS + D_Z[d]) * LATUS + cella
                    % LATUS];
                j = &t->cellae[cella / LATUS * LATUS + x];
            }
            si (!i->libera || !j->libera || i->basis > y + I || j->basis
                > y + I)
            {
                perge;
            }
        }
        per (k = _maior(ZEPHYRUM, y - casus_summus - q->basis);
             k < LIBRAE && k <= y + casus_summus - q->basis; k++)
        {
            s32 cadit    = y - (q->basis + k);
            s32 fulcrum  = (q->basis + k) * GRADUS_Y - q->solum;

            _proponere(t, _status(z * LATUS + x, k, d),
                t->pretia[status] + longa * (VIII + fulcrum / U * II)
                + (f < ZEPHYRUM ? -f : f) * XL + (cadit < ZEPHYRUM
                    ? -cadit * L : ZEPHYRUM), status);
        }
    }
}

/* margines, pedes murorum */
interior vacuum
_taeniam_implere (
    constans Oppidum* o,
        constans s32* x,
        constans s32* z,
         OppidumRipa* r)
{
    OppidumTaenia* v = &r->via;
              s32  i;

    per (i = ZEPHYRUM; i < v->puncta; i++)
    {
        s32 j    = _minor(i + I, v->puncta - I);
        s32 h    = _maior(i - I, ZEPHYRUM);
        s32 d_x  = x[j] - x[h];
        s32 d_z  = z[j] - z[h];
        s32 l    = _maior(I, _longitudo(d_x, d_z));

        v->a_x[i] = x[i] + d_z * SEMI / l;
        v->a_z[i] = z[i] - d_x * SEMI / l;
        v->b_x[i] = x[i] - d_z * SEMI / l;
        v->b_z[i] = z[i] + d_x * SEMI / l;
        r->imum_a[i]  = _minor(v->y[i], oppidum_solum(o, v->a_x[i]
                + (v->a_x[i] - x[i]) / II, v->a_z[i] + (v->a_z[i]
                    - z[i]) / II)) - PES_MERSUS;
        r->imum_b[i]  = _minor(v->y[i], oppidum_solum(o, v->b_x[i]
                + (v->b_x[i] - x[i]) / II, v->b_z[i] + (v->b_z[i]
                    - z[i]) / II)) - PES_MERSUS;
        r->longitudo  += i > ZEPHYRUM ? _longitudo(x[i] - x[i - I],
            z[i] - z[i - I]) : ZEPHYRUM;
    }
}

/* locus in via carraria cui scalae iunguntur: punctum medii proximum,
 * inde ad scalas usque prope marginem. Cellae scalarum extra viam
 * incipiunt; sine hoc rima inter eas et viam patet, quae in rupe alta
 * est. FALSUM: via nimis longe est */
interior b32
_limen_viae (
    constans OppidumTaenia* v,
                       s32* x,
                       s32* z,
                       s32* y)
{
    s32 optimum   = A_VIA * XII;
    s32 p_x       = *x;
    s32 p_z       = *z;
    b32 inventum  = FALSUM;
    s32 i;

    per (i = ZEPHYRUM; i + I < v->puncta; i++)
    {
        s32 m_x  = (v->a_x[i] + v->b_x[i]) / II;
        s32 m_z  = (v->a_z[i] + v->b_z[i]) / II;
        s32 d_x  = (v->a_x[i + I] + v->b_x[i + I]) / II - m_x;
        s32 d_z  = (v->a_z[i + I] + v->b_z[i + I]) / II - m_z;
        s32 qq   = _maior(I, d_x * d_x + d_z * d_z);
        s32 t    = _maior(ZEPHYRUM, _minor(qq, (p_x - m_x) * d_x + (p_z
            - m_z) * d_z));
        s32 c_x  = m_x + (s32)((s64)d_x * t / qq);
        s32 c_z  = m_z + (s32)((s64)d_z * t / qq);
        s32 l    = _longitudo(p_x - c_x, p_z - c_z);
        s32 semi = _longitudo(v->b_x[i] - v->a_x[i], v->b_z[i]
            - v->a_z[i]) / II;

        si (l >= optimum || l <= semi)
        {
            perge;
        }
        optimum   = l;
        inventum  = VERUM;
        *x        = c_x + (p_x - c_x) * _maior(ZEPHYRUM, semi - U) / l;
        *z        = c_z + (p_z - c_z) * _maior(ZEPHYRUM, semi - U) / l;
        /* paulo supra pavimentum viae, ne facies eaedem micent */
        *y  = v->y[i] + (s32)((s64)(v->y[i + I] - v->y[i]) * t / qq)
            + II;
    }
    redde inventum;
}

interior vacuum
_iter_legere (
                      Iter* t,
    constans OppidumTaenia* carraria,
                       s32  finis,
               OppidumRipa* r)
{
    s32 x[OPPIDUM_TAENIAE_PUNCTA];
    s32 z[OPPIDUM_TAENIAE_PUNCTA];
    s32 n = I;       /* limen viae */
    s32 s;
    s32 i;

    per (s = finis; s >= ZEPHYRUM; s = t->ab[s])
    {
        n++;
    }
    si (n < III || n > OPPIDUM_TAENIAE_PUNCTA)
    {
        redde;
    }
    r->adest       = VERUM;
    r->via.genus   = OPPIDUM_SCALAE;
    r->via.gradus  = OPPIDUM_GRADUS_SUBURBIUM;
    r->via.series  = -I;
    r->via.puncta  = n;
    r->via.strata  = n;
    i              = n - I;
    per (s = finis; s >= ZEPHYRUM; s = t->ab[s])
    {
        s32 c = s / (LIBRAE * DIRECTIONES);

        x[i] = t->x0 + c % LATUS * PASSUS;
        z[i] = t->z0 + c / LATUS * PASSUS;
        r->via.y[i]  = (t->cellae[c].basis + s / DIRECTIONES % LIBRAE)
            * GRADUS_Y;
        i--;
    }
    x[ZEPHYRUM] = x[I];
    z[ZEPHYRUM] = z[I];
    si (!_limen_viae(carraria, &x[ZEPHYRUM], &z[ZEPHYRUM],
        &r->via.y[ZEPHYRUM]))
    {
        s32 k;

        per (k = I; k < n; k++)
        {
            x[k - I]         = x[k];
            z[k - I]         = z[k];
            r->via.y[k - I]  = r->via.y[k];
        }
        r->via.puncta = n - I;
        r->via.strata = n - I;
    }
    _taeniam_implere(t->o, x, z, r);
}

/* series quaestionis in @opus, quae post eam perit. Redde: FALSUM si
 * memoria deficit; iter non inventum: r->adest FALSUM */
interior b32
_quaerere (
                       Piscina* opus,
                          Iter* t,
        constans OppidumTaenia* v,
               OppidumAltitudo  aqua,
               constans vacuum* datum,
                   OppidumRipa* r)
{
    s32 k;

    t->cellae   = (Cella*)piscina_conari_allocare(opus, CELLAE
        * magnitudo(Cella));
    t->pretia   = (s32*)piscina_conari_allocare(opus, STATUS
        * magnitudo(s32));
    t->ab       = (s32*)piscina_conari_allocare(opus, STATUS
        * magnitudo(s32));
    t->acervus  = (s32*)piscina_conari_allocare(opus, STATUS
        * magnitudo(s32));
    t->loci     = (s32*)piscina_conari_allocare(opus, STATUS
        * magnitudo(s32));
    si (!t->cellae || !t->pretia || !t->ab || !t->acervus || !t->loci)
    {
        redde FALSUM;
    }
    k      = _minor(v->puncta - I, XXIV);
    t->x0  = (v->a_x[k] / PASSUS - LATUS / II) * PASSUS;
    t->z0  = (v->a_z[k] / PASSUS - LATUS / II + XVI) * PASSUS;
    per (k = ZEPHYRUM; k < STATUS; k++)
    {
        t->pretia[k]  = INFINITUM;
        t->ab[k]      = -I;
        t->loci[k]    = -I;
    }
    _cellas_legere(t, aqua, datum);
    _initia_ponere(t, v);
    dum (t->numerus > ZEPHYRUM)
    {
        s32 s = _minimum_tollere(t);

        si (   t->cellae[s / (LIBRAE * DIRECTIONES)].ripa
            && s / DIRECTIONES % LIBRAE == ZEPHYRUM)
        {
            _iter_legere(t, v, s, r);
            frange;
        }
        _ab_statu(t, s);
    }
    redde VERUM;
}

OppidumRipa*
oppidum_viam_ripae_ducere (
                        Piscina* piscina,
               constans Oppidum* o,
    constans OppidumSubstructio* murus,
                OppidumAltitudo  aqua,
                constans vacuum* datum)
{
    constans OppidumTaenia* v = NIHIL;
               OppidumRipa* r;
                   Piscina* opus;
                      Iter  t;
                       s32  k;
                       b32  bene;

    si (!piscina || !o || !aqua)
    {
        redde NIHIL;
    }
    r = (OppidumRipa*)piscina_conari_allocare(piscina,
        magnitudo(OppidumRipa));
    si (!r)
    {
        redde NIHIL;
    }
    memset(r, ZEPHYRUM, magnitudo(*r));
    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        si (o->taeniae[k].genus == OPPIDUM_VIA_PORTAE)
        {
            v = &o->taeniae[k];
        }
    }
    si (!v || v->puncta < X)
    {
        redde r;
    }
    opus = piscina_generare_dynamicum("oppidum_ripa",
        (memoriae_index)STATUS * magnitudo(s32) * V);
    si (!opus)
    {
        redde NIHIL;
    }
    t.o        = o;
    t.murus    = murus;
    t.numerus  = ZEPHYRUM;
    bene       = _quaerere(opus, &t, v, aqua, datum, r);
    piscina_destruere(opus);
    redde bene ? r : NIHIL;
}


/* ==================================================
 * Pictura
 * ================================================== */

#define GRADUS_ALTITUDO  0.25f
#define PLUTEUS          1.4f
#define PLUTEI_LATITUDO  0.4f
#define CASUS_PLUTEI     2.0f

interior f32
_f (
    s32 v)
{
    redde (f32)v / (f32)U;
}

/* quadrangulum a b c d; s per unitates, t deorsum aut secundum viam */
interior vacuum
_quadrangulum (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
                   f32  s0,
                   f32  s1,
    StereometriaVector  intus)
{
    f32 st[VI];

    st[0] = s0 / OPPIDUM_OPERIS_TEGULA_S;
    st[1] = -a.y / OPPIDUM_OPERIS_TEGULA_T;
    st[2] = s1 / OPPIDUM_OPERIS_TEGULA_S;
    st[3] = -b.y / OPPIDUM_OPERIS_TEGULA_T;
    st[4] = s1 / OPPIDUM_OPERIS_TEGULA_S;
    st[5] = -c.y / OPPIDUM_OPERIS_TEGULA_T;
    statua_structor_triangulum(s, materia, a, b, c, intus, st);
    st[2] = st[4];
    st[3] = st[5];
    st[4] = s0 / OPPIDUM_OPERIS_TEGULA_S;
    st[5] = -d.y / OPPIDUM_OPERIS_TEGULA_T;
    statua_structor_triangulum(s, materia, a, c, d, intus, st);
}

interior StereometriaVector
_inter (
    StereometriaVector a,
    StereometriaVector b,
                   f32 t,
                   f32 y)
{
    redde stereometria_vector(a.x + (b.x - a.x) * t, y, a.z + (b.z
            - a.z) * t);
}

interior StereometriaVector
_ad_altitudinem (
    StereometriaVector a,
                   f32 y)
{
    redde stereometria_vector(a.x, y, a.z);
}

#define PLUTEI_FENESTRA  III       /* segmenta utrimque quibus summum
                                    * plutei lenitur */
#define LORICA_SUPRA     0.18f
#define LORICA_FORAS     0.07f

/* latus lapidis operculi: s secundum viam, t intra ordinem unum, ne
 * iuncturae ordinum per clivum currant */
interior vacuum
_loricam_pingere (
        StatuaStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d,
                   f32  s0,
                   f32  s1,
    StereometriaVector  intus)
{
    f32 st[VI];

    st[0] = s0 / OPPIDUM_OPERIS_TEGULA_S;
    st[1] = 0.15f / OPPIDUM_OPERIS_TEGULA_T;
    st[2] = s1 / OPPIDUM_OPERIS_TEGULA_S;
    st[3] = st[1];
    st[4] = st[2];
    st[5] = 0.35f / OPPIDUM_OPERIS_TEGULA_T;
    statua_structor_triangulum(s, materia, a, b, c, intus, st);
    st[2] = st[4];
    st[3] = st[5];
    st[4] = st[0];
    statua_structor_triangulum(s, materia, a, c, d, intus, st);
}

/* murus sustinens lateris unius et pluteus super eum */
interior vacuum
_latus_pingere (
          StatuaStructor* s,
                     s32  materia,
    constans OppidumRipa* r,
                     b32  latus_a)
{
     constans OppidumTaenia* v      = &r->via;
               constans s32* imum   = latus_a ? r->imum_a : r->imum_b;
               constans s32* p_x    = latus_a ? v->a_x : v->b_x;
               constans s32* p_z    = latus_a ? v->a_z : v->b_z;
               constans s32* o_x    = latus_a ? v->b_x : v->a_x;
               constans s32* o_z    = latus_a ? v->b_z : v->a_z;
                        s32  n      = v->puncta - I;
                        f32  longa  = 0.0f;
                        f32  summum[OPPIDUM_TAENIAE_PUNCTA];
                        b32  pluteus[OPPIDUM_TAENIAE_PUNCTA];
                        s32  ultimum = -I;
                        s32  i;
                        s32  j;

    per (i = ZEPHYRUM; i <= n; i++)
    {
        f32 y = _f(v->y[i]);
        f32 h = 0.0f;
        s32 q = ZEPHYRUM;

        per (j = i - PLUTEI_FENESTRA; j <= i + PLUTEI_FENESTRA; j++)
        {
            si (j >= ZEPHYRUM && j <= n)
            {
                h += _f(v->y[j]);
                q++;
            }
        }
        h           = h / (f32)q + PLUTEUS;
        h           = h < y + PLUTEUS - 0.35f ? y + PLUTEUS - 0.35f : h;
        summum[i]   = h > y + PLUTEUS + 0.6f ? y + PLUTEUS + 0.6f : h;
        pluteus[i]  = FALSUM;
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        si (   _f(v->y[i] - imum[i]) > CASUS_PLUTEI + 1.0f
            || _f(v->y[i + I] - imum[i + I]) > CASUS_PLUTEI + 1.0f)
        {
            /* hiatus breves clauduntur */
            per (j = ultimum + I; ultimum >= ZEPHYRUM && i - ultimum
                <= PLUTEI_FENESTRA + I && j < i; j++)
            {
                pluteus[j] = VERUM;
            }
            pluteus[i]  = VERUM;
            ultimum     = i;
        }
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
                       f32 y0 = _f(v->y[i]);
                       f32 y1 = _f(v->y[i + I]);
                       f32 i0 = _f(imum[i]);
                       f32 i1 = _f(imum[i + I]);
        StereometriaVector p0 = stereometria_vector(_f(p_x[i]), y0,
            _f(p_z[i]));
        StereometriaVector p1 = stereometria_vector(_f(p_x[i + I]), y1,
            _f(p_z[i + I]));
        StereometriaVector o0 = stereometria_vector(_f(o_x[i]), y0,
            _f(o_z[i]));
        StereometriaVector o1 = stereometria_vector(_f(o_x[i + I]), y1,
            _f(o_z[i + I]));
        StereometriaVector m = _inter(p0, o1, 0.5f, (y0 + y1) * 0.5f
            - 6.0f);
        /* pes foras: pars octava altitudinis */
        StereometriaVector q0 = _inter(p0, o0, -(y0 - i0) / 22.4f, i0);
        StereometriaVector q1 = _inter(p1, o1, -(y1 - i1) / 22.4f, i1);
        /* longitudo lateris ipsius, media inter summum et pedem: in
         * flexu interiore summum fere punctum est, pes latus */
        f32 l = ((f32)sqrt((f64)((p1.x - p0.x) * (p1.x - p0.x) + (p1.z
            - p0.z) * (p1.z - p0.z))) + (f32)sqrt((f64)((q1.x - q0.x)
            * (q1.x - q0.x) + (q1.z - q0.z) * (q1.z - q0.z)))) * 0.5f;

        _quadrangulum(s, materia, q0, q1, p1, p0, longa, longa + l, m);
        si (pluteus[i])
        {
                           f32 w   = PLUTEI_LATITUDO
                               / 2.8f;
                           f32 f   = LORICA_FORAS / 2.8f;
                           f32 h0  = summum[i];
                           f32 h1  = summum[i + I];
            StereometriaVector e0  = _inter(p0, o0, w, y0);
            StereometriaVector e1  = _inter(p1, o1, w, y1);
            StereometriaVector c = _inter(p0, e1, 0.5f, (y0 + y1)
                * 0.5f);
            StereometriaVector u0 = _inter(p0, o0, -f, h0);
            StereometriaVector u1 = _inter(p1, o1, -f, h1);
            StereometriaVector w0 = _inter(p0, o0, w + f, h0);
            StereometriaVector w1 = _inter(p1, o1, w + f, h1);
            StereometriaVector g = _inter(u0, w1, 0.5f, (h0 + h1) * 0.5f
                + LORICA_SUPRA * 0.5f);

            _quadrangulum(s, materia, p0, p1, _ad_altitudinem(p1, h1),
                _ad_altitudinem(p0, h0), longa, longa + l, c);
            _quadrangulum(s, materia, _ad_altitudinem(e0, y0 - 0.3f),
                _ad_altitudinem(e1, y1 - 0.3f), _ad_altitudinem(e1, h1),
                _ad_altitudinem(e0, h0), longa, longa + l, c);
            /* operculum: latera, summum, infra */
            _loricam_pingere(s, materia, u0, u1, _ad_altitudinem(u1, h1
                    + LORICA_SUPRA), _ad_altitudinem(u0, h0
                    + LORICA_SUPRA), longa, longa + l, g);
            _loricam_pingere(s, materia, w0, w1, _ad_altitudinem(w1, h1
                    + LORICA_SUPRA), _ad_altitudinem(w0, h0
                    + LORICA_SUPRA), longa, longa + l, g);
            _loricam_pingere(s, materia, _ad_altitudinem(u0, h0
                    + LORICA_SUPRA), _ad_altitudinem(u1, h1
                    + LORICA_SUPRA), _ad_altitudinem(w1, h1
                    + LORICA_SUPRA), _ad_altitudinem(w0, h0
                    + LORICA_SUPRA), longa, longa + l, g);
            _loricam_pingere(s, materia, u0, u1, w1, w0, longa, longa
                + l, g);
            /* fines: facies transversae */
            si (i == ZEPHYRUM || !pluteus[i - I])
            {
                _quadrangulum(s, materia, _ad_altitudinem(p0, y0
                    - 0.3f),
                    _ad_altitudinem(e0, y0 - 0.3f), _ad_altitudinem(e0,
                        h0), _ad_altitudinem(p0, h0), 0.0f,
                    PLUTEI_LATITUDO, c);
                _loricam_pingere(s, materia, u0, w0, _ad_altitudinem(w0,
                        h0 + LORICA_SUPRA), _ad_altitudinem(u0, h0
                        + LORICA_SUPRA), 0.0f, PLUTEI_LATITUDO, g);
            }
            si (i + I == n || !pluteus[i + I])
            {
                _quadrangulum(s, materia, _ad_altitudinem(p1, y1
                    - 0.3f),
                    _ad_altitudinem(e1, y1 - 0.3f), _ad_altitudinem(e1,
                        h1), _ad_altitudinem(p1, h1), 0.0f,
                    PLUTEI_LATITUDO, c);
                _loricam_pingere(s, materia, u1, w1, _ad_altitudinem(w1,
                        h1 + LORICA_SUPRA), _ad_altitudinem(u1, h1
                        + LORICA_SUPRA), 0.0f, PLUTEI_LATITUDO, g);
            }
        }
        longa += l;
    }
}

vacuum
oppidum_ripam_pingere (
          StatuaStructor* s,
                     s32  materia_viae,
                     s32  materia_muri,
    constans OppidumRipa* r,
                     b32  ambulanda)
{
    s32 i;

    si (!s || !r || !r->adest)
    {
        redde;
    }
    per (i = ZEPHYRUM; i + I < r->via.puncta; i++)
    {
        constans OppidumTaenia* v  = &r->via;
        f32 y0                     = _f(v->y[i]);
        f32 y1                     = _f(v->y[i + I]);
        StereometriaVector a0 = stereometria_vector(_f(v->a_x[i]), y0,
            _f(v->a_z[i]));
        StereometriaVector a1 = stereometria_vector(_f(v->a_x[i + I]),
            y1, _f(v->a_z[i + I]));
        StereometriaVector b0 = stereometria_vector(_f(v->b_x[i]), y0,
            _f(v->b_z[i]));
        StereometriaVector b1 = stereometria_vector(_f(v->b_x[i + I]),
            y1, _f(v->b_z[i + I]));
        StereometriaVector m = _inter(a0, b1, 0.5f, (y0 + y1) * 0.5f
            - 6.0f);
        f32 casus_totus = y0 > y1 ? y0 - y1 : y1 - y0;
        s32 n = ambulanda ? I : (s32)(casus_totus / GRADUS_ALTITUDO
            + 0.5f);
        s32 k;

        n = n < I ? I : n;
        per (k = ZEPHYRUM; k < n; k++)
        {
            f32 t0 = (f32)k / (f32)n;
            f32 t1 = (f32)(k + I) / (f32)n;
            /* gradus: planum ad altitudinem partis inferioris, frons ad
             * finem superiorem */
            f32 h0  = y0 + (y1 - y0) * t0;
            f32 h1  = y0 + (y1 - y0) * t1;
            f32 h   = h0 < h1 ? h0 : h1;

            si (!ambulanda)
            {
                f32 t    = h0 > h1 ? t0 : t1;
                f32 h_s  = h0 > h1 ? h0 : h1;
                /* intus sub gradu superiore */
                StereometriaVector q = _inter(m, m, 0.0f, h - 0.1f);

                q.x += (a0.x - a1.x) * (h0 > h1 ? 3.0f : -3.0f);
                q.z += (a0.z - a1.z) * (h0 > h1 ? 3.0f : -3.0f);
                si (h_s - h > 0.01f)
                {
                    _quadrangulum(s, materia_viae, _inter(a0, a1, t, h),
                        _inter(b0, b1, t, h), _inter(b0, b1, t, h_s),
                        _inter(a0, a1, t, h_s), 0.0f, 2.8f, q);
                }
                h0 = h1 = h;
            }
            _quadrangulum(s, materia_viae, _inter(a0, a1, t0, h0),
                _inter(b0, b1, t0, h0), _inter(b0, b1, t1, h1),
                _inter(a0, a1, t1, h1), 0.0f, 2.8f, m);
        }
    }
    per (i = ZEPHYRUM; i < II; i++)
    {
        _latus_pingere(s, materia_muri, r, i == ZEPHYRUM);
    }
}
