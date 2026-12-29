/* compages.c - vide compages.h */

#include "compages.h"
#include "mathematica.h"
#include "sors.h"
#include <math.h>
#include <string.h>

#define PI_BIS        6.28318530717958647692
#define ANGULI_CONI   (II * COMPAGES_LATERA_MAXIMA)
#define ICO_ANGULI    XII
#define ICO_FACIES    XX
#define RIVUS         29u
/* infra hoc radius cuspis est */
#define CUSPIS        0.0001f
#define PASSUS_SPHAERAE  CC

/* anguli (0, +-1, +-phi) ad longitudinem I redacti */
#define A             0.52573111f
#define B             0.85065081f

hic_manens constans f32 ICOSAEDRON[ICO_ANGULI][III] = {
    { -A, B, 0.0f }, { A, B, 0.0f }, { -A, -B, 0.0f }, { A, -B, 0.0f },
    { 0.0f, -A, B }, { 0.0f, A, B }, { 0.0f, -A, -B }, { 0.0f, A, -B },
    { B, 0.0f, -A }, { B, 0.0f, A }, { -B, 0.0f, -A }, { -B, 0.0f, A }
};
hic_manens constans i8 FACIES[ICO_FACIES][III] = {
    { 0, 11, 5 }, { 0, 5, 1 }, { 0, 1, 7 }, { 0, 7, 10 }, { 0, 10, 11 },
    { 1, 5, 9 }, { 5, 11, 4 }, { 11, 10, 2 }, { 10, 7, 6 }, { 7, 1, 8 },
    { 3, 9, 4 }, { 3, 4, 2 }, { 3, 2, 6 }, { 3, 6, 8 }, { 3, 8, 9 },
    { 4, 9, 5 }, { 2, 4, 11 }, { 6, 2, 10 }, { 8, 6, 7 }, { 9, 8, 1 }
};

interior StereometriaVector
_icosaedri_punctum (
    i32 k)
{
    redde stereometria_vector(ICOSAEDRON[k][ZEPHYRUM], ICOSAEDRON[k][I],
        ICOSAEDRON[k][II]);
}


/* ==================================================
 * Partes
 * ================================================== */

/* locus partis novae; NIHIL si plures non capit */
interior CompagesPars*
_partem_novam (
    CompagesStructor* s)
{
    CompagesPars* p;

    si (s->partium == COMPAGES_PARTES_MAXIMAE)
    {
        s->fracta = VERUM;
        redde NIHIL;
    }
    p = &s->partes[s->partium++];
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->densitas = s->densitas;
    redde p;
}

/* anguli soli servantur: structura iterata eadem est */
interior vacuum
_solidum_addere (
              CompagesStructor* s,
    constans StereometriaVector* puncta,
                            i32  numerus)
{
    CorporaConvexum  convexum;
       CompagesPars* p = _partem_novam(s);

    si (!p)
    {
        redde;
    }
    si (corpora_convexum_struere(puncta, numerus, &convexum)
        != CORPORA_CONVEXUM_BONUM)
    {
        s->fracta = VERUM;
        redde;
    }
    p->genus    = CORPORA_CONVEXUM;
    p->numerus  = convexum.angulorum;
    memcpy(p->puncta, convexum.anguli,
        convexum.angulorum * magnitudo(p->puncta[ZEPHYRUM]));
}

b32
compages_incipere (
    CompagesStructor* s,
             Piscina* piscina)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->piscina   = piscina;
    s->densitas  = 1.0f;
    s->structor  = statua_structor_creare(piscina);
    s->fracta    = !s->structor;
    redde !s->fracta;
}

s32
compages_materia (
    CompagesStructor* s,
                 f32  rubrum,
                 f32  viride,
                 f32  caeruleum)
{
    redde statua_structor_materia(s->structor, rubrum, viride,
        caeruleum, FALSUM);
}

vacuum
compages_densitatem (
    CompagesStructor* s,
                 f32  densitas)
{
    s->densitas = densitas;
}

vacuum
compages_triangulum (
      CompagesStructor* s,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  intus)
{
    statua_structor_triangulum(s->structor, materia, a, b, c, intus,
        NIHIL);
}

/* octo anguli: bit I latus primum, II alterum, IV finis */
interior vacuum
_molem_addere (
               CompagesStructor* s,
                  CompagesModus  modus,
                            s32  materia,
    constans StereometriaVector* p)
{
    hic_manens constans i8 LATERA[VI][IV] = {
        { 0, 1, 3, 2 }, { 4, 5, 7, 6 }, { 0, 1, 5, 4 }, { 2, 3, 7, 6 },
        { 0, 2, 6, 4 }, { 1, 3, 7, 5 }
    };
    StereometriaVector medium = stereometria_miscere(p[ZEPHYRUM],
        p[VII], 0.5f);
    i32 k;

    si (modus != COMPAGES_PICTA)
    {
        _solidum_addere(s, p, VIII);
    }
    per (k = ZEPHYRUM; k < VI && modus != COMPAGES_OCCULTA; k++)
    {
        constans i8* l = LATERA[k];

        compages_triangulum(s, materia, p[l[ZEPHYRUM]], p[l[I]],
            p[l[II]], medium);
        compages_triangulum(s, materia, p[l[ZEPHYRUM]], p[l[II]],
            p[l[III]], medium);
    }
}

vacuum
compages_capsam (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  imum,
    StereometriaVector  mensura)
{
    StereometriaVector p[VIII];
                   i32 k;

    per (k = ZEPHYRUM; k < VIII; k++)
    {
        p[k] = stereometria_vector(
            imum.x + (k & I ? 0.5f : -0.5f) * mensura.x,
            imum.y + (k & IV ? mensura.y : 0.0f),
            imum.z + (k & II ? 0.5f : -0.5f) * mensura.z);
    }
    _molem_addere(s, modus, materia, p);
}

vacuum
compages_trabem (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  latus,
                   f32  latitudo,
                   f32  crassitudo)
{
    StereometriaVector axis = stereometria_normalizare(
        stereometria_subtrahere(b, a));
    StereometriaVector w = stereometria_normalizare(
        stereometria_crux(axis, latus));
    StereometriaVector u = stereometria_scalare(
        stereometria_crux(w, axis), latitudo * 0.5f);
    StereometriaVector p[VIII];
                   i32 k;

    w = stereometria_scalare(w, crassitudo * 0.5f);
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        p[k] = stereometria_addere(k & IV ? b : a,
            stereometria_scalare(u, k & I ? 1.0f : -1.0f));
        p[k] = stereometria_addere(p[k], stereometria_scalare(w,
            k & II ? 1.0f : -1.0f));
    }
    _molem_addere(s, modus, materia, p);
}

/* anulus circa punctum; cuspis punctum unum est */
interior i32
_anulum_struere (
    StereometriaVector* p,
    StereometriaVector  centrum,
    StereometriaVector  u,
    StereometriaVector  w,
                   f32  radius,
                   i32  latera)
{
    i32 k;

    si (radius < CUSPIS)
    {
        p[ZEPHYRUM] = centrum;
        redde I;
    }
    per (k = ZEPHYRUM; k < latera; k++)
    {
        f64 sinus;
        f64 cosinus;

        mathematica_sinus_cosinus(PI_BIS * (f64)k / (f64)latera, &sinus,
            &cosinus);
        p[k] = stereometria_addere(centrum, stereometria_addere(
            stereometria_scalare(u, (f32)cosinus * radius),
            stereometria_scalare(w, (f32)sinus * radius)));
    }
    redde latera;
}

vacuum
compages_conum (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  a,
                   f32  radius_a,
    StereometriaVector  b,
                   f32  radius_b,
                   i32  latera)
{
    StereometriaVector axis = stereometria_normalizare(
        stereometria_subtrahere(b, a));
    StereometriaVector u = stereometria_normalizare(stereometria_crux(
        axis.y * axis.y > 0.5f ? stereometria_vector(0.0f, 0.0f, 1.0f)
        : stereometria_vector(0.0f, 1.0f, 0.0f), axis));
    StereometriaVector w       = stereometria_crux(axis, u);
    StereometriaVector medium  = stereometria_miscere(a, b, 0.5f);
    StereometriaVector p[ANGULI_CONI];
    StereometriaVector* q;
                   i32 na;
                   i32 nb;
                   i32 k;

    si (latera < III || latera > COMPAGES_LATERA_MAXIMA
        || (radius_a < CUSPIS && radius_b < CUSPIS))
    {
        s->fracta = VERUM;
        redde;
    }
    na  = _anulum_struere(p, a, u, w, radius_a, latera);
    q   = p + na;
    nb  = _anulum_struere(q, b, u, w, radius_b, latera);
    si (modus != COMPAGES_PICTA)
    {
        _solidum_addere(s, p, na + nb);
    }
    per (k = ZEPHYRUM; k < latera && modus != COMPAGES_OCCULTA; k++)
    {
        i32 n = (k + I) % latera;

        si (na > I)
        {
            compages_triangulum(s, materia, p[k], p[n], q[k % nb],
                medium);
            compages_triangulum(s, materia, p[k], p[n], a, medium);
        }
        si (nb > I)
        {
            compages_triangulum(s, materia, p[n % na], q[n], q[k],
                medium);
            compages_triangulum(s, materia, q[k], q[n], b, medium);
        }
    }
}

vacuum
compages_glebam (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  centrum,
    StereometriaVector  radii,
                   f32  asperitas,
                   i32  semen)
{
    StereometriaVector p[ICO_ANGULI];
                  Sors sors;
                   i32 k;

    sors_seminare(&sors, (i64)semen, RIVUS);
    per (k = ZEPHYRUM; k < ICO_ANGULI; k++)
    {
        f32 m = 1.0f + asperitas * (sors_f32(&sors) - 0.5f);

        p[k]  = _icosaedri_punctum(k);
        p[k]  = stereometria_vector(centrum.x + p[k].x * m * radii.x,
            centrum.y + p[k].y * m * radii.y,
            centrum.z + p[k].z * m * radii.z);
    }
    si (modus != COMPAGES_PICTA)
    {
        _solidum_addere(s, p, ICO_ANGULI);
    }
    per (k = ZEPHYRUM; k < ICO_FACIES && modus != COMPAGES_OCCULTA; k++)
    {
        compages_triangulum(s, materia, p[FACIES[k][ZEPHYRUM]],
            p[FACIES[k][I]], p[FACIES[k][II]], centrum);
    }
}

vacuum
compages_sphaeram (
      CompagesStructor* s,
         CompagesModus  modus,
                   s32  materia,
    StereometriaVector  centrum,
                   f32  radius)
{
    CompagesPars* p;
             i32  k;
             i32  j;

    si (!(radius > CUSPIS))
    {
        s->fracta = VERUM;
        redde;
    }
    si (modus != COMPAGES_PICTA)
    {
        p = _partem_novam(s);
        si (p)
        {
            p->genus             = CORPORA_SPHAERA;
            p->puncta[ZEPHYRUM]  = centrum;
            p->numerus           = I;
            p->radius            = radius;
        }
    }
    per (k = ZEPHYRUM; k < ICO_FACIES && modus != COMPAGES_OCCULTA; k++)
    {
        StereometriaVector a[III];
        StereometriaVector m[III];

        per (j = ZEPHYRUM; j < III; j++)
        {
            a[j] = _icosaedri_punctum((i32)FACIES[k][j]);
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            m[j] = stereometria_addere(centrum, stereometria_scalare(
                stereometria_normalizare(stereometria_addere(a[j],
                a[(j + I) % III])), radius));
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            a[j] = stereometria_addere(centrum, stereometria_scalare(
                a[j], radius));
        }
        per (j = ZEPHYRUM; j < III; j++)
        {
            compages_triangulum(s, materia, a[j], m[j],
                m[(j + II) % III], centrum);
        }
        compages_triangulum(s, materia, m[ZEPHYRUM], m[I], m[II],
            centrum);
    }
}


/* ==================================================
 * Finis
 * ================================================== */

/* Centrum ad punctum remotissimum gradatim it, passibus minoribus */
interior vacuum
_sphaeram_quaerere (
    Compages* c)
{
    StereometriaVector o = stereometria_vector(0.0f, c->altitudo * 0.5f,
        0.0f);
                   i32 n;
                   i32 k;
                   i32 j;

    c->ambitus = 1.0e30f;
    per (n = I; n <= PASSUS_SPHAERAE; n++)
    {
        StereometriaVector remotum = o;
                       f32 maxima  = -1.0f;

        per (k = ZEPHYRUM; k < c->partium; k++)
        {
            per (j = ZEPHYRUM; j < c->partes[k].numerus; j++)
            {
                f32 d = stereometria_longitudo(stereometria_subtrahere(
                    c->partes[k].puncta[j], o)) + c->partes[k].radius;

                si (d > maxima)
                {
                    maxima   = d;
                    remotum  = c->partes[k].puncta[j];
                }
            }
        }
        si (maxima < c->ambitus)
        {
            c->ambitus  = maxima;
            c->medium   = o;
        }
        o = stereometria_miscere(o, remotum, 1.0f / (f32)(n + I));
    }
}

interior vacuum
_metiri (
    Compages* c)
{
    f32 plana  = 0.0f;
    f32 tota   = 0.0f;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < c->partium; k++)
    {
        constans CompagesPars* p = &c->partes[k];

        per (j = ZEPHYRUM; j < p->numerus; j++)
        {
            StereometriaVector v = p->puncta[j];
                           f32 d = (f32)sqrt((f64)(v.x * v.x
                               + v.z * v.z)) + p->radius;
            f32 e = stereometria_longitudo(v) + p->radius;

            plana        = d > plana ? d : plana;
            tota         = e > tota ? e : tota;
            c->altitudo  = v.y + p->radius > c->altitudo
                ? v.y + p->radius : c->altitudo;
        }
    }
    c->latitudo  = plana;
    c->extensio  = tota;
    _sphaeram_quaerere(c);
}

b32
compages_finire (
    CompagesStructor* s,
            Compages* c)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
    si (s->fracta || s->partium == ZEPHYRUM)
    {
        redde FALSUM;
    }
    c->statua   = statua_structor_finire(s->structor);
    c->partium  = s->partium;
    c->partes   = (CompagesPars*)piscina_allocare_ordinatum(s->piscina,
        s->partium * magnitudo(CompagesPars), VIII);
    si (!c->partes || !c->statua)
    {
        redde FALSUM;
    }
    memcpy(c->partes, s->partes, s->partium * magnitudo(CompagesPars));
    _metiri(c);
    redde VERUM;
}

CorporaConvexumExitus
compages_pars_forma (
    constans CompagesPars* p,
                      f32  mensura,
          CorporaConvexum* convexum,
             CorporaForma* forma)
{
       StereometriaVector puncta[CORPORA_ANGULI_MAXIMI];
    CorporaConvexumExitus exitus;
                      i32 k;

    per (k = ZEPHYRUM; k < p->numerus; k++)
    {
        puncta[k] = stereometria_scalare(p->puncta[k], mensura);
    }
    si (p->genus == CORPORA_SPHAERA)
    {
        *forma = corpora_forma_sphaera(puncta[ZEPHYRUM],
            p->radius * mensura);
        redde CORPORA_CONVEXUM_BONUM;
    }
    exitus  = corpora_convexum_struere(puncta, p->numerus, convexum);
    *forma  = corpora_forma_convexum(convexum);
    redde exitus;
}
