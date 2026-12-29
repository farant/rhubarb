/*
 * corpora_mobile_interna.h - PRIVATUM solutorum: corpus dum movetur
 *
 * Solutor tactuum (corpora_solutor.c) et articulorum
 * (corpora_articuli_solutor.c) eadem mobilia movent. Utrumque totum
 * hoc caput adhibet.
 */

#ifndef CORPORA_MOBILE_INTERNA_H
#define CORPORA_MOBILE_INTERNA_H

#include "latina.h"
#include "corpora.h"
#include "corpora_solutor_interna.h"
#include "corpora_vector_interna.h"
#include "stereometria.h"

#include <math.h>
#include <string.h>

#define BIS_PI              6.28318531f

/* vector in quattuor numeris (quartus ZEPHYRUM), ut simul tractetur */
nomen structura {
    f32 e[IV];
} Quadruplex;

/* corpus dum movetur. Fixa unum commune habent, ducta suum cuique
 * iunctioni: impulsus ea non mutant */
nomen structura {
               Quadruplex velocitas;
               Quadruplex angularis;
               Quadruplex motus;          /* ab initio gradus */
               Quadruplex rotatio;
                      f32 moles_inversa;
     StereometriaTernaria inversa;        /* in mundo */
    StereometriaQuaternio versio;
} Mobile;

/* elastrum lentum pro subgradu */
nomen structura {
    f32 celeritas;
    f32 moles;
    f32 impulsus;
} Lentor;

interior StereometriaVector
_ex_quadruplici (
    constans Quadruplex* q)
{
    redde _vector(q->e[ZEPHYRUM], q->e[I], q->e[II]);
}

interior Quadruplex
_quadruplicare (
    StereometriaVector v)
{
    Quadruplex q;

    q.e[ZEPHYRUM]  = v.x;
    q.e[I]         = v.y;
    q.e[II]        = v.z;
    q.e[III]       = 0.0f;
    redde q;
}

interior StereometriaVector
_applicare (
    constans StereometriaTernaria* m,
               StereometriaVector  v)
{
    redde _vector(m->e[ZEPHYRUM] * v.x + m->e[III] * v.y
        + m->e[VI] * v.z,
        m->e[I] * v.x + m->e[IV] * v.y + m->e[VII] * v.z,
        m->e[II] * v.x + m->e[V] * v.y + m->e[VIII] * v.z);
}

interior Lentor
_lentor (
    f32 frequentia,
    f32 lentor,
    f32 h)
{
    Lentor l;
       f32 omega  = BIS_PI * frequentia;
       f32 a      = 2.0f * lentor + h * omega;
       f32 b      = h * omega * a;
       f32 c      = 1.0f / (1.0f + b);

    l.celeritas  = omega / a;
    l.moles      = b * c;
    l.impulsus   = c;
    redde l;
}

/* directiones duae ad normalem rectae, certae */
interior vacuum
_tangentes_ponere (
    StereometriaVector  n,
    StereometriaVector* t)
{
    StereometriaVector u;

    si (fabs((f64)n.x) < 0.57735)
    {
        u = _vector(0.0f, n.z, -n.y);
    }
    alioquin
    {
        u = _vector(n.y, -n.x, 0.0f);
    }
    t[ZEPHYRUM] = _scalare(u, 1.0f
        / (f32)sqrt((f64)_productum(u, u)));
    t[I] = _crux(n, t[ZEPHYRUM]);
}

interior vacuum
_mobile_parare (
                    Mobile* q,
    constans CorporaCorpus* c)
{
    StereometriaTernaria r;

    memset(q, ZEPHYRUM, magnitudo(*q));
    q->velocitas  = _quadruplicare(c->velocitas);
    q->angularis  = _quadruplicare(c->angularis);
    q->versio     = c->versio;
    si (c->genus != (i32)CORPORA_MOBILE)
    {
        redde;
    }
    q->moles_inversa  = c->moles_inversa;
    r                 = stereometria_ternaria_ex_quaternione(c->versio);
    q->inversa        = stereometria_ternaria_multiplicare(
        stereometria_ternaria_multiplicare(r, c->inversa),
        stereometria_ternaria_transponere(r));
}

#endif /* CORPORA_MOBILE_INTERNA_H */
