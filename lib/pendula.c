/* pendula.c - vide pendula.h */

#include "pendula.h"
#include <math.h>
#include <string.h>

#define GRADUS        (STEREOMETRIA_PI / 180.0f)
#define MINUTIA       (1.0f / 240.0f)
#define MINUTIAE_MAX  LX          /* quadrum longius secatur */

nomen structura {
    constans character* titulus;  /* initium tituli */
                   f32  rigor;
                   f32  mora;
                   f32  gravitas;
                   f32  ventus;
                   f32  limes;
} PendulumMos;

/* mensurae ex vulpe domus (heros_motus.c) natae */
hic_manens constans PendulumMos MORES[] = {
    { "cauda_apex", 70.0f, 7.0f, 0.10f, 1.0f, 50.0f },
    { "cauda", 90.0f, 9.0f, 0.35f, 1.0f, 70.0f },
    { "tail", 90.0f, 9.0f, 0.35f, 1.0f, 70.0f },
    { "sarcina", 420.0f, 16.0f, 0.03f, 0.10f, 7.0f },
    { "pack", 420.0f, 16.0f, 0.03f, 0.10f, 7.0f },
    { "backpack", 420.0f, 16.0f, 0.03f, 0.10f, 7.0f },
    { "saccus", 60.0f, 4.0f, 0.75f, 0.35f, 50.0f },
    { "pouch", 60.0f, 4.0f, 0.75f, 0.35f, 50.0f },
    { "satchel", 60.0f, 4.0f, 0.75f, 0.35f, 50.0f },
    { "patina", 75.0f, 2.2f, 0.75f, 0.10f, 38.0f },
    { "lacinia", 120.0f, 11.0f, 0.15f, 0.45f, 32.0f },
    { "focale", 110.0f, 8.0f, 0.55f, 0.55f, 60.0f },
    { "scarf", 110.0f, 8.0f, 0.55f, 0.55f, 60.0f },
    { "auris", 500.0f, 20.0f, 0.0f, 0.45f, 22.0f },
    { "ear_", 500.0f, 20.0f, 0.0f, 0.45f, 22.0f },
    { "pilleus", 900.0f, 26.0f, 0.0f, 0.10f, 5.0f },
    { "hat", 900.0f, 26.0f, 0.0f, 0.10f, 5.0f }
};

interior constans PendulumMos*
_mos (
    chorda titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)(magnitudo(MORES)
        / magnitudo(MORES[ZEPHYRUM])); k++)
    {
        memoriae_index l = strlen(MORES[k].titulus);

        si (   (memoriae_index)titulus.mensura >= l
            && memcmp(titulus.datum,
            MORES[k].titulus, l) == ZEPHYRUM)
        {
            redde &MORES[k];
        }
    }
    redde NIHIL;
}

interior StereometriaVector
_cardo (
    constans StereometriaMatrix* m)
{
    redde stereometria_vector(m->e[XII], m->e[XIII], m->e[XIV]);
}

/* nodus @n in parte est cuius radix @r */
interior b32
_intra (
    constans Statua* s,
                s32  n,
                s32  r)
{
    dum (n >= ZEPHYRUM && n != r)
    {
        n = s->nodi[n].parens;
    }
    redde n == r;
}

/* medium partis cum liberis, a cardine, in spatio nodi quietis */
interior b32
_brachium (
     constans Sceletus* s,
                   s32  nodus,
    StereometriaVector* exitus)
{
    constans StereometriaMatrix* e = &s->quies[nodus];
             StereometriaVector  g = stereometria_vector(0.0f, 0.0f,
                 0.0f);
             StereometriaVector axes[III];
                            f32 pondus = 0.0f;
                            f32 l[III];
                            i32 k;

    per (k = ZEPHYRUM; k < s->statua->nodorum; k++)
    {
        si (s->pondera[k] > 0.0f && _intra(s->statua, (s32)k, nodus))
        {
            g = stereometria_addere(g, stereometria_scalare(
                stereometria_punctum_transformare(s->quies[k],
                    s->media[k], NIHIL), s->pondera[k]));
            pondus += s->pondera[k];
        }
    }
    si (pondus <= 0.0f)
    {
        redde FALSUM;
    }
    g = stereometria_subtrahere(stereometria_scalare(g, 1.0f / pondus),
        _cardo(e));
    si (stereometria_longitudo(g) < 0.01f * s->altitudo)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < III; k++)
    {
        axes[k] = stereometria_vector(e->e[k * IV], e->e[k * IV + I],
            e->e[k * IV + II]);
        l[k] = stereometria_productum(axes[k], axes[k]);
        si (l[k] <= 0.0f)
        {
            redde FALSUM;
        }
    }
    *exitus = stereometria_vector(stereometria_productum(g,
        axes[ZEPHYRUM]) / l[ZEPHYRUM], stereometria_productum(g,
        axes[I])
            / l[I], stereometria_productum(g, axes[II]) / l[II]);
    redde VERUM;
}

b32
pendula_initiare (
                   Pendula* p,
           constans Statua* statua,
    constans PendulumRatio* rationes,
                       i32  numerus,
                   Piscina* piscina)
{
    StereometriaMatrix* quies;
                   i32  k;

    memset(p, ZEPHYRUM, magnitudo(*p));
    p->statua = statua;
    per (k = ZEPHYRUM; k < numerus && p->numerus < PENDULA_MAXIMA; k++)
    {
        si (   rationes[k].nodus >= ZEPHYRUM
            && (i32)rationes[k].nodus < statua->nodorum)
        {
            p->rationes[p->numerus++] = rationes[k];
        }
    }
    quies = (StereometriaMatrix*)piscina_conari_allocare(piscina,
        (memoriae_index)statua->nodorum * magnitudo(StereometriaMatrix));
    si (!quies)
    {
        redde FALSUM;
    }
    statua_positura(statua, -I, 0.0f, quies);
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        constans f32* e = quies[p->rationes[k].nodus].e;

        /* transposita: directio sola, scala aequa */
        p->frontes[k]    = stereometria_normalizare(stereometria_vector(
            e[II], e[VI], e[X]));
        p->pendentes[k]  = stereometria_normalizare(
            stereometria_directionem_transformare(quies[
                p->rationes[k].nodus], p->rationes[k].brachium));
    }
    redde VERUM;
}

b32
pendula_ex_sceleto (
              Pendula* p,
    constans Sceletus* sceletus,
              Piscina* piscina)
{
     constans Statua* s = sceletus->statua;
       PendulumRatio  r[PENDULA_MAXIMA];
                 i32  n = ZEPHYRUM;
                 i32  k;

    per (k = ZEPHYRUM; k < s->nodorum && n < PENDULA_MAXIMA; k++)
    {
                       i32  nodus  = s->ordo[k];
      constans PendulumMos* mos    = _mos(sceletus->tituli[nodus]);
                       s32  q      = s->nodi[nodus].parens;

        si (!mos)
        {
            perge;
        }
        /* rete sub osse titulum ossis saepe iterat: os solum pendet */
        dum (q >= ZEPHYRUM && _mos(sceletus->tituli[q]) != mos)
        {
            q = s->nodi[q].parens;
        }
        si (   q >= ZEPHYRUM || !_brachium(sceletus, (s32)nodus,
            &r[n].brachium))
        {
            perge;
        }
        r[n].nodus     = (s32)nodus;
        r[n].rigor     = mos->rigor;
        r[n].mora      = mos->mora;
        r[n].gravitas  = mos->gravitas;
        r[n].ventus    = mos->ventus;
        r[n].limes     = mos->limes;
        n++;
    }
    redde pendula_initiare(p, s, r, n, piscina);
}

vacuum
pendula_quiescere (
    Pendula* p)
{
    p->incepta = FALSUM;
}

/* rotatio brevissima ab @a ad @b (normales), non ultra @limitem */
interior StereometriaQuaternio
_arcus (
    StereometriaVector a,
    StereometriaVector b,
                   f32 limes)
{
    StereometriaVector axis = stereometria_crux(a, b);
                   f32 angulus = (f32)atan2((f64)stereometria_longitudo(
                       axis), (f64)stereometria_productum(a, b));

    limes *= GRADUS;
    redde stereometria_quaternio_ex_axe(axis, angulus > limes ? limes
        : angulus);
}

/* partem cum liberis circa cardinem vertit */
interior vacuum
_partem_vertere (
                  Pendula* p,
       StereometriaMatrix* matrices,
                      s32  nodus,
    StereometriaQuaternio  q)
{
    StereometriaVector c = _cardo(&matrices[nodus]);
    StereometriaMatrix r = stereometria_ex_trs(stereometria_subtrahere(
        c, stereometria_quaternio_vertere(q, c)), q,
        stereometria_vector(
            1.0f, 1.0f, 1.0f));

    sceletus_partem_movere(p->statua, matrices, nodus, r);
}

/* quo pars sola gravitate pendeat: ut in quiete, cum figura versa.
 * Figura prona frontem horizontalem non habet: recta deorsum */
interior StereometriaVector
_pendens (
               constans Pendula* p,
                            i32  k,
    constans StereometriaMatrix* m)
{
    StereometriaVector f = stereometria_normalizare(
        stereometria_directionem_transformare(*m, p->frontes[k]));
    StereometriaVector q = p->pendentes[k];
                   f32 l;

    f.y  = 0.0f;
    l    = stereometria_longitudo(f);
    si (l < 0.3f)
    {
        redde stereometria_vector(0.0f, -1.0f, 0.0f);
    }
    f = stereometria_scalare(f, 1.0f / l);
    redde stereometria_vector(f.z * q.x + f.x * q.z, q.y, f.z * q.z
        - f.x * q.x);
}

vacuum
pendula_agere (
                        Pendula* p,
             StereometriaMatrix* matrices,
    constans StereometriaMatrix* locatio,
             StereometriaVector  ventus,
                            f32  dt)
{
    i32 gradus = dt > 0.0f ? (i32)(dt / MINUTIA) + I : ZEPHYRUM;
    f32 h;
    i32 k;

    gradus  = gradus > MINUTIAE_MAX ? MINUTIAE_MAX : gradus;
    h       = gradus ? dt / (f32)gradus : 0.0f;
    h       = h > MINUTIA ? MINUTIA : h;
    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        constans PendulumRatio* r = &p->rationes[k];
            StereometriaMatrix  m = locatio ? stereometria_multiplicare(
                *locatio, matrices[r->nodus]) : matrices[r->nodus];
            StereometriaVector cardo = _cardo(&m);
            StereometriaVector brachium =
                stereometria_directionem_transformare(m, r->brachium);
                           f32 l = stereometria_longitudo(brachium);
            StereometriaVector meta;
            StereometriaVector a;
            StereometriaVector b;
                           i32 j;

        si (l <= 0.0f)
        {
            perge;
        }
        meta = stereometria_normalizare(stereometria_miscere(brachium,
            stereometria_scalare(_pendens(p, k, &m), l), r->gravitas));
        meta = stereometria_addere(cardo, stereometria_scalare(meta,
            l));
        si (!p->incepta)
        {
            p->loci[k]         = meta;
            p->metae[k]        = meta;
            p->velocitates[k]  = stereometria_vector(0.0f, 0.0f, 0.0f);
        }
        per (j = I; j <= gradus; j++)
        {
            StereometriaVector vis = stereometria_scalare(
                stereometria_subtrahere(stereometria_miscere(p->metae[k],
                    meta, (f32)j / (f32)gradus), p->loci[k]), r->rigor);

            vis = stereometria_addere(vis, stereometria_scalare(ventus,
                r->ventus));
            vis = stereometria_subtrahere(vis, stereometria_scalare(
                p->velocitates[k], r->mora));
            p->velocitates[k] = stereometria_addere(p->velocitates[k],
                stereometria_scalare(vis, h));
            p->loci[k] = stereometria_addere(p->loci[k],
                stereometria_scalare(p->velocitates[k], h));
        }
        p->metae[k]  = meta;
        a            = stereometria_normalizare(brachium);
        b            = stereometria_subtrahere(p->loci[k], cardo);
        si (stereometria_longitudo(b) < 0.05f * l)
        {
            perge;
        }
        b = stereometria_normalizare(b);
        si (locatio)
        {
            /* transposita: longitudo non refert */
            constans f32* e = locatio->e;

            a = stereometria_normalizare(stereometria_vector(a.x
                * e[ZEPHYRUM] + a.y * e[I] + a.z * e[II], a.x * e[IV]
                    + a.y * e[V] + a.z * e[VI], a.x * e[VIII] + a.y
                        * e[IX] + a.z * e[X]));
            b = stereometria_normalizare(stereometria_vector(b.x
                * e[ZEPHYRUM] + b.y * e[I] + b.z * e[II], b.x * e[IV]
                    + b.y * e[V] + b.z * e[VI], b.x * e[VIII] + b.y
                        * e[IX] + b.z * e[X]));
        }
        _partem_vertere(p, matrices, r->nodus, _arcus(a, b, r->limes));
    }
    p->incepta = VERUM;
}
