/* oppidum_specula.c - vide oppidum_specula.h */
#include "oppidum_specula.h"
#include "fixus.h"
#include <string.h>

#define U                 OPPIDUM_UNITAS
#define FRONS_MINIMA      (U * VI)
#define PROFUNDUM_MINIMUM (U * V)
#define CLIVUS_MAXIMUS    (U * IV / V)
#define A_PORTA           (U * XIV)
#define ARCUS_MARGO       (U * II)
#define IUNCTURA          (U / II)
#define OCULUS            (U * XVII / X)
#define RADII             IX
#define RADIUS_PRIMUS     (U * XII)
#define RADIUS_ULTIMUS    (U * 150)
#define RADII_GRADUS      (U * VI)
#define PONDUS_AQUAE      IV
#define SECUS             700        /* tangens extremi radii / IV */
#define CLIVUS_IMUS       (-1400)    /* oculus altius non deicitur */
#define DESPECTUS_TANGENS 2144       /* LXV gradus */
#define DESPECTUS_OCULUS  (U * III)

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
_absolutum (
    s32 a)
{
    redde a < ZEPHYRUM ? -a : a;
}

interior s32
_longitudo (
    s32 x,
    s32 z)
{
    redde (s32)fixus_radix((i64)((s64)x * x + (s64)z * z));
}

/* radius unus: quae solum prius non celat, @aqua aut @terra numerata */
interior s32
_radius (
    constans Oppidum* o,
                 s32  x,
                 s32  y,
                 s32  z,
                 s32  r_x,
                 s32  r_z,
                 s32  pondus_aquae,
                 s32  pondus_terrae)
{
    s32 summa   = ZEPHYRUM;
    s32 m       = _maior(I, _longitudo(r_x, r_z));
    s64 clivus  = CLIVUS_IMUS;
    s32 r;

    per (r = RADIUS_PRIMUS; r <= RADIUS_ULTIMUS; r += RADII_GRADUS)
    {
        s32 p_x   = x + (s32)((s64)r_x * r / m);
        s32 p_z   = z + (s32)((s64)r_z * r / m);
        s32 h     = o->altitudo(o->datum, p_x, p_z);
        b32 aqua  = FALSUM;
        s64 c;

        si (o->praecepta.aqua)
        {
            s32 a = o->praecepta.aqua(o->datum, p_x, p_z);

            aqua  = a > h;
            h     = _maior(a, h);
        }
        c = (s64)(h - y) * 1000 / r;
        si (c >= clivus)
        {
            clivus  = c;
            summa   += aqua ? pondus_aquae : pondus_terrae;
        }
    }
    redde summa;
}

s32
oppidum_prospectus (
    constans Oppidum* o,
                 s32  x,
                 s32  y,
                 s32  z,
                 s32  d_x,
                 s32  d_z)
{
    s32 summa  = ZEPHYRUM;
    s32 l      = _maior(I, _longitudo(d_x, d_z));
    s32 k;

    si (!o)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < RADII; k++)
    {
        /* ad latus: usque ad LXX fere gradus */
        s32 secus  = (k - RADII / II) * SECUS;
        s32 r_x    = (s32)(((s64)d_x * 1000 - (s64)d_z * secus) / l);
        s32 r_z    = (s32)(((s64)d_z * 1000 + (s64)d_x * secus) / l);

        summa += _radius(o, x, y, z, r_x, r_z, PONDUS_AQUAE, I);
    }
    redde summa;
}

/* domus vicina quae angulum @m eiusdem parietis tenet */
interior constans OppidumAedificium*
_vicina (
    constans Oppidum* o,
                 s32  index,
                 b32  dextra)
{
    constans OppidumAedificium* a = &o->aedificia[index];
                           s32  m = dextra ? II : III;
                           s32  n = dextra ? I : ZEPHYRUM;
                           s32  k;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* b = &o->aedificia[k];

        si (   k         != index && b->genus == OPPIDUM_DOMUS
            && b->series == a->series
            && _absolutum(b->x[V - m] - a->x[m]) < IUNCTURA
            && _absolutum(b->x[I - n] - a->x[n]) < IUNCTURA)
        {
            redde b;
        }
    }
    redde NIHIL;
}

interior constans OppidumTaenia*
_viam_quaerere (
    constans Oppidum* o,
                 s32  series)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->taeniarum; k++)
    {
        si (   o->taeniae[k].genus  == OPPIDUM_VIA
            && o->taeniae[k].series == series)
        {
            redde &o->taeniae[k];
        }
    }
    redde NIHIL;
}

interior s32
_viae_altitudo (
    constans OppidumTaenia* t,
                       s32  x)
{
    s32 k;

    per (k = I; k < t->puncta - I; k++)
    {
        si ((t->a_x[k] + t->b_x[k]) / II >= x)
        {
            frange;
        }
    }
    {
        s32 x0 = (t->a_x[k - I] + t->b_x[k - I]) / II;
        s32 x1 = (t->a_x[k] + t->b_x[k]) / II;

        redde t->y[k - I] + (s32)((s64)(t->y[k] - t->y[k - I])
            * fixus_coge(x - x0, ZEPHYRUM, _maior(I, x1 - x0))
            / _maior(I, x1 - x0));
    }
}

/* frons ab utraque vicina non prominet: latera earum speculam claudunt */
interior vacuum
_frontem_aptare (
             OppidumAedificium* a,
    constans OppidumAedificium* sinistra,
    constans OppidumAedificium* dextra)
{
    si (sinistra->z[II] < a->z[III])
    {
        a->x[III] = sinistra->x[II];
        a->z[III] = sinistra->z[II];
    }
    si (dextra->z[III] < a->z[II])
    {
        a->x[II] = dextra->x[III];
        a->z[II] = dextra->z[III];
    }
}

/* frons ultra vicinas, lateribus productis */
interior vacuum
_proicere (
    OppidumAedificium* a)
{
    s32 k;

    per (k = ZEPHYRUM; k < II; k++)
    {
        s32 e    = III - k;            /* III sinistra, II dextra */
        s32 d_x  = a->x[e] - a->x[k];
        s32 d_z  = a->z[e] - a->z[k];
        s32 l    = _maior(I, _longitudo(d_x, d_z));

        a->x[e] += d_x * OPPIDUM_SPECULAE_PROIECTURA / l;
        a->z[e] += d_z * OPPIDUM_SPECULAE_PROIECTURA / l;
    }
}

interior b32
_arcus_iuxta (
              constans Oppidum* o,
    constans OppidumAedificium* a)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->arcuum; k++)
    {
        constans OppidumArcus* c = &o->arcus[k];

        si (   c->x[I] > a->x[ZEPHYRUM] - ARCUS_MARGO
            && c->x[ZEPHYRUM] < a->x[I] + ARCUS_MARGO
            && c->z[II] > a->z[ZEPHYRUM] - IV * U
            && c->z[ZEPHYRUM] < a->z[ZEPHYRUM] + II * U)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior b32
_porta_iuxta (
              constans Oppidum* o,
    constans OppidumAedificium* a)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* b = &o->aedificia[k];

        si (   b->genus == OPPIDUM_PORTA
            && _longitudo((b->x[ZEPHYRUM] + b->x[II] - a->x[ZEPHYRUM]
                - a->x[II]) / II, (b->z[ZEPHYRUM] + b->z[II]
                - a->z[ZEPHYRUM] - a->z[II]) / II) < A_PORTA)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* Redde: 0 si locus non idoneus; @locus: aedificium frontibus aptatis */
interior s32
_aestimare (
            constans Oppidum* o,
      constans OppidumTaenia* via,
                         s32  index,
           OppidumAedificium* locus,
                         s32* vicina)
{
    constans OppidumAedificium* a = &o->aedificia[index];
    constans OppidumAedificium* sinistra;
    constans OppidumAedificium* dextra;
                           s32  d_x;
                           s32  d_z;

    si (a->genus != OPPIDUM_DOMUS || a->series != o->praecepta.viae)
    {
        redde ZEPHYRUM;
    }
    sinistra  = _vicina(o, index, FALSUM);
    dextra    = _vicina(o, index, VERUM);
    si (   !sinistra || !dextra || _arcus_iuxta(o, a)
        || _porta_iuxta(o, a))
    {
        redde ZEPHYRUM;
    }
    *locus            = *a;
    vicina[ZEPHYRUM]  = (s32)(sinistra - o->aedificia);
    vicina[I]         = (s32)(dextra - o->aedificia);
    _frontem_aptare(locus, sinistra, dextra);
    d_x = locus->x[II] - locus->x[III];
    d_z = locus->z[II] - locus->z[III];
    si (   _longitudo(d_x, d_z) < FRONS_MINIMA
        || locus->z[III] - locus->z[ZEPHYRUM] < PROFUNDUM_MINIMUM
        || locus->z[II] - locus->z[I] < PROFUNDUM_MINIMUM
        || _absolutum(_viae_altitudo(via, a->x[ZEPHYRUM])
               - _viae_altitudo(via, a->x[I])) > CLIVUS_MAXIMUS)
    {
        redde ZEPHYRUM;
    }
    _proicere(locus);
    redde oppidum_prospectus(o, (locus->x[II] + locus->x[III]) / II,
        a->limen_superum + OCULUS, (locus->z[II] + locus->z[III]) / II,
        -d_z, d_x);
}

/* punctum in specula: s ab latere sinistro, t a via ad frontem,
 * centesimae */
interior vacuum
_punctum (
    constans OppidumAedificium* a,
                           s32  s,
                           s32  t,
                           s32* x,
                           s32* z)
{
    s32 x0 = a->x[ZEPHYRUM] + (a->x[I] - a->x[ZEPHYRUM]) * s / C;
    s32 z0 = a->z[ZEPHYRUM] + (a->z[I] - a->z[ZEPHYRUM]) * s / C;
    s32 x1 = a->x[III] + (a->x[II] - a->x[III]) * s / C;
    s32 z1 = a->z[III] + (a->z[II] - a->z[III]) * s / C;

    *x = x0 + (x1 - x0) * t / C;
    *z = z0 + (z1 - z0) * t / C;
}

/* quo oculus spectet: secundum flumen, ubi plus aquae patet; sine aqua
 * recte ad vallem */
interior vacuum
_despicere (
    constans Oppidum* o,
      OppidumSpecula* q,
                 s32  y)
{
    s32 optima = ZEPHYRUM;
    s32 k;

    q->despectus_x = q->d_x;
    q->despectus_z = q->d_z;
    per (k = -I; k <= I; k += II)
    {
        s32 summa  = ZEPHYRUM;
        s32 x      = q->d_x * 1000 - q->d_z * k * DESPECTUS_TANGENS;
        s32 z      = q->d_z * 1000 + q->d_x * k * DESPECTUS_TANGENS;
        s32 l      = _maior(I, _longitudo(x / 1000, z / 1000));
        s32 n;

        x = x / 1000 * 1024 / l;
        z = z / 1000 * 1024 / l;
        per (n = -II; n <= II; n++)
        {
            summa += _radius(o, q->x, y, q->z, x - z * n / VIII, z + x
                * n / VIII, I, ZEPHYRUM);
        }
        si (summa > optima)
        {
            optima          = summa;
            q->despectus_x  = x;
            q->despectus_z  = z;
        }
    }
    q->aqua_visa = optima > ZEPHYRUM;
}

/* murus humilis inter duo puncta, paulo introrsum */
interior vacuum
_pluteum_addere (
                       Oppidum* o,
    constans OppidumAedificium* a,
                           s32  x0,
                           s32  z0,
                           s32  x1,
                           s32  z1)
{
             s32  l      = _maior(I, _longitudo(x1 - x0, z1 - z0));
             s32  intus  = OPPIDUM_SPECULAE_CRASSITUDO / II;
             s32  n_x    = (z1 - z0) * intus / l;
             s32  n_z    = -(x1 - x0) * intus / l;
    OppidumMurus* m;

    si (o->murorum >= OPPIDUM_MURI_MAXIMI)
    {
        redde;
    }
    m                  = &o->muri[o->murorum++];
    m->genus           = OPPIDUM_PLUTEUS;
    m->gradus          = a->gradus;
    m->x[ZEPHYRUM]     = x0 + n_x;
    m->z[ZEPHYRUM]     = z0 + n_z;
    m->x[I]            = x1 + n_x;
    m->z[I]            = z1 + n_z;
    m->imum[ZEPHYRUM]  = m->imum[I] = a->cornix - U / II;
    m->summum[ZEPHYRUM]  = m->summum[I] = a->cornix
        + OPPIDUM_SPECULAE_PLUTEUS;
    m->crassitudo        = OPPIDUM_SPECULAE_CRASSITUDO;
}

interior vacuum
_instruere (
                      Oppidum* o,
       constans OppidumTaenia* via,
                          s32  index)
{
    OppidumAedificium* a    = &o->aedificia[index];
       OppidumSpecula* q    = &o->specula;
                  s32  d_x  = a->x[II] - a->x[III];
                  s32  d_z  = a->z[II] - a->z[III];
                  s32  l    = _maior(I, _longitudo(d_x,
                      d_z));
                  s32 k;

    a->genus           = OPPIDUM_SPECULA;
    a->ianua_superior  = FALSUM;
    a->ianua_inferior  = FALSUM;
    a->caminus         = FALSUM;
    a->tectum          = OPPIDUM_TECTUM_PLANUM;
    a->fastigium       = ZEPHYRUM;
    a->cornix          = a->limen_superum;

    q->adest        = VERUM;
    q->aedificium   = index;
    q->y[ZEPHYRUM]  = _viae_altitudo(via, a->x[ZEPHYRUM]);
    q->y[I]         = _viae_altitudo(via, a->x[I]);
    q->y[II]        = a->cornix;
    q->y[III]       = a->cornix;
    /* foras: ad vallem */
    q->d_x = (s32)((s64)-d_z * 1024 / l);
    q->d_z = (s32)((s64)d_x * 1024 / l);
    _punctum(a, L, C, &q->x, &q->z);
    q->x -= q->d_x * U * V / IV / 1024;
    q->z -= q->d_z * U * V / IV / 1024;
    /* scamnum a sinistra: dextra via libera ad murum */
    _punctum(a, XXXV, LV, &q->scamnum_x[ZEPHYRUM],
        &q->scamnum_z[ZEPHYRUM]);
    per (k = I; k >= ZEPHYRUM; k--)
    {
        s32 semi = k ? U * XI / X : -U * XI / X;

        q->scamnum_x[k] = q->scamnum_x[ZEPHYRUM] + d_x * semi / l;
        q->scamnum_z[k] = q->scamnum_z[ZEPHYRUM] + d_z * semi / l;
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        s32 e    = III - k;
        s32 v_x  = a->x[e] - a->x[k];
        s32 v_z  = a->z[e] - a->z[k];
        s32 v_l  = _maior(I, _longitudo(v_x, v_z));

        q->angulus_x[k] = a->x[e] - v_x * OPPIDUM_SPECULAE_PROIECTURA
            / v_l;
        q->angulus_z[k] = a->z[e] - v_z * OPPIDUM_SPECULAE_PROIECTURA
            / v_l;
    }
    _despicere(o, q, a->cornix + DESPECTUS_OCULUS);
    /* sinistrum, frons, dextrum: interius semper a dextra euntis */
    _pluteum_addere(o, a, q->angulus_x[ZEPHYRUM], q->angulus_z[
        ZEPHYRUM], a->x[III], a->z[III]);
    _pluteum_addere(o, a, a->x[III], a->z[III], a->x[II], a->z[II]);
    _pluteum_addere(o, a, a->x[II], a->z[II], q->angulus_x[I],
        q->angulus_z[I]);
}

b32
oppidum_speculam_ponere (
    Oppidum* o)
{
    constans OppidumTaenia* via;
         OppidumAedificium  optimum;
         OppidumAedificium  a;
                       s32  index = -I;
                       s32  visus = ZEPHYRUM;
                       s32  vicina[II];
                       s32  k;

    si (!o || !o->praecepta.specula || !o->altitudo)
    {
        redde FALSUM;
    }
    via = _viam_quaerere(o, o->praecepta.viae - I);
    si (!via || via->puncta < II)
    {
        redde FALSUM;
    }
    memset(&optimum, ZEPHYRUM, magnitudo(optimum));
    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        s32 v = _aestimare(o, via, k, &a, vicina);

        si (v > visus)
        {
            visus                        = v;
            index                        = k;
            optimum                      = a;
            o->specula.vicina[ZEPHYRUM]  = vicina[ZEPHYRUM];
            o->specula.vicina[I]         = vicina[I];
        }
    }
    si (index < ZEPHYRUM)
    {
        redde FALSUM;
    }
    o->aedificia[index]  = optimum;
    o->specula.visus     = visus;
    _instruere(o, via, index);
    redde VERUM;
}

vacuum
oppidum_speculam_incidere (
    Oppidum* o)
{
    constans OppidumAedificium* a;
                           s32  i;
                           s32  k;

    si (!o || !o->specula.adest || !o->altitudines)
    {
        redde;
    }
    a = &o->aedificia[o->specula.aedificium];
    per (k = ZEPHYRUM; k < OPPIDUM_SOLI_LONGITUDO; k++)
    {
        per (i = ZEPHYRUM; i < OPPIDUM_SOLI_LATITUDO; i++)
        {
            s32 x      = (i + OPPIDUM_SOLI_SINISTRA) * U;
            s32 z      = (k + OPPIDUM_SOLI_SUMMUM) * U;
            b32 intra  = VERUM;
            s32 n;

            si (   x < a->x[ZEPHYRUM] - IV * U || x > a->x[I] + IV * U
                || z < a->z[ZEPHYRUM] - IV * U || z > a->z[II] + IV * U)
            {
                perge;
            }
            per (n = ZEPHYRUM; n < IV; n++)
            {
                s32 j = (n + I) & III;

                intra = intra && (s64)(a->x[j] - a->x[n]) * (z
                    - a->z[n]) - (s64)(a->z[j] - a->z[n]) * (x
                    - a->x[n]) >= ZEPHYRUM;
            }
            si (intra)
            {
                s32* h = &o->altitudines[k * OPPIDUM_SOLI_LATITUDO + i];

                *h = _minor(*h, a->cornix - U);
            }
        }
    }
}
