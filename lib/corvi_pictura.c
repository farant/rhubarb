/* corvi_pictura.c - vide corvi_pictura.h
 *
 * Mensurae in unitatibus mundi (persona II alta): alae extentae circa
 * II, corpus cum cauda I. Volantis origo in medio corpore, sedentis
 * sub pedibus; frons +z, ala sinistra +x. */

#include "corvi_pictura.h"
#include "mathematica.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PI            3.14159265f
#define GRADUS        (PI / 180.0f)
#define HUMERUS_X     0.07f
#define HUMERUS_Y     0.05f
#define BRACHIUM      0.46f      /* ab humero ad flexum */
#define MANUS         0.34f      /* a flexu ad radices pinnarum */
#define PINNAE        IV
#define PINNA         0.27f

nomen structura {
    StatuaStructor* s;
               s32  corpus;
               s32  ala;
               s32  pinna;
               s32  rostrum;
} Faber;

/* punctum alae: @longe ab humero secundum angulos, @ante in z */
interior StereometriaVector
_in_ala (
    f32 latus,
    f32 flexus,
    f32 extremus,
    f32 longe,
    f32 ante)
{
    f32 intus = longe < BRACHIUM ? longe : BRACHIUM;
    f32 foris = longe - intus;

    redde stereometria_vector(latus * (HUMERUS_X
            + intus * (f32)mathematica_cosinus((f64)flexus)
            + foris * (f32)mathematica_cosinus((f64)extremus)),
        HUMERUS_Y + intus * (f32)mathematica_sinus((f64)flexus)
            + foris * (f32)mathematica_sinus((f64)extremus), ante);
}

interior vacuum
_quadratum (
                 Faber* f,
                   s32  materia,
    StereometriaVector  a,
    StereometriaVector  b,
    StereometriaVector  c,
    StereometriaVector  d)
{
    StereometriaVector infra = stereometria_vector(a.x, -9.0f, a.z);

    statua_structor_triangulum(f->s, materia, a, b, c, infra, NIHIL);
    statua_structor_triangulum(f->s, materia, a, c, d, infra, NIHIL);
}

/* anguli alarum a plano, radiani; sursum positivi */
interior vacuum
_alas (
    Faber* f,
      f32  flexus,
      f32  extremus)
{
    s32 k;
    i32 j;

    per (k = -I; k <= I; k += II)
    {
        f32 l = (f32)k;

        /* brachium latum, deinde manus angustior paulum retro */
        _quadratum(f, f->ala,
            _in_ala(l, flexus, extremus, -0.05f, 0.17f),
            _in_ala(l, flexus, extremus, BRACHIUM, 0.21f),
            _in_ala(l, flexus, extremus, BRACHIUM, -0.17f),
            _in_ala(l, flexus, extremus, -0.05f, -0.15f));
        _quadratum(f, f->ala,
            _in_ala(l, flexus, extremus, BRACHIUM, 0.21f),
            _in_ala(l, flexus, extremus, BRACHIUM + MANUS, 0.13f),
            _in_ala(l, flexus, extremus, BRACHIUM + MANUS * 0.8f,
                -0.17f),
            _in_ala(l, flexus, extremus, BRACHIUM, -0.17f));
        /* pinnae extremae ut digiti patent */
        per (j = ZEPHYRUM; j < PINNAE; j++)
        {
            f32 t        = (f32)j / (f32)(PINNAE - I);
            f32 radix    = BRACHIUM + MANUS * (1.0f - 0.2f * t);
            f32 ante     = 0.13f - 0.22f * t;
            f32 angulus  = (4.0f - 52.0f * t) * GRADUS;
            f32 longa    = PINNA * (1.0f - 0.22f * t);
            f32 apex     = radix + longa
                * (f32)mathematica_cosinus((f64)angulus);
            f32 apex_z   = ante - 0.03f + longa
                * (f32)mathematica_sinus((f64)angulus);

            statua_structor_triangulum(f->s, f->pinna,
                _in_ala(l, flexus, extremus, radix - 0.02f, ante),
                _in_ala(l, flexus, extremus, radix - 0.02f,
                    ante - 0.085f),
                _in_ala(l, flexus, extremus, apex, apex_z),
                stereometria_vector(l * apex, -9.0f, 0.0f), NIHIL);
        }
    }
}

/* corpus secundum axem a cauda ad caput; @o medium, @axis longitudinis
 * unius in plano yz, @caput directio rostri */
interior vacuum
_corpus (
                 Faber* f,
    StereometriaVector  o,
    StereometriaVector  axis,
    StereometriaVector  caput)
{
    hic_manens constans f32 LOCI[V]   = { -0.30f, -0.14f, 0.06f, 0.22f,
        0.31f };
    hic_manens constans f32 RADII[V]  = { 0.035f, 0.095f, 0.125f,
        0.095f, 0.07f };
    StereometriaVector p[V];
    StereometriaVector c;
    StereometriaVector sursum;
                   i32 k;

    per (k = ZEPHYRUM; k < V; k++)
    {
        p[k] = stereometria_addere(o, stereometria_scalare(axis,
            LOCI[k]));
    }
    per (k = ZEPHYRUM; k < IV; k++)
    {
        statua_structor_tubus(f->s, f->corpus, p[k], RADII[k], p[k + I],
            RADII[k + I], VI, 0.0f, 1.0f, FALSUM);
    }
    c = stereometria_addere(p[IV], stereometria_scalare(caput, 0.04f));
    statua_structor_gleba(f->s, f->corpus, c,
        stereometria_vector(0.082f, 0.085f, 0.10f), 0.04f, VII);
    statua_structor_tubus(f->s, f->rostrum,
        stereometria_addere(c, stereometria_scalare(caput, 0.06f)),
        0.036f, stereometria_addere(c, stereometria_scalare(caput,
            0.22f)), 0.0f, IV, 0.0f, 1.0f, FALSUM);

    /* cauda: flabellum breve */
    sursum = stereometria_vector(0.0f, axis.z * 0.02f,
        -axis.y * 0.02f);
    c = stereometria_addere(o, stereometria_scalare(axis, -0.24f));
    c = stereometria_addere(c, sursum);
    per (k = ZEPHYRUM; k < III; k++)
    {
        StereometriaVector a = stereometria_addere(c,
            stereometria_scalare(axis, k == I ? -0.36f : -0.33f));
        StereometriaVector b = a;

        a.x = ((f32)k - 1.5f) * 0.085f;
        b.x = ((f32)k - 0.5f) * 0.085f;
        statua_structor_triangulum(f->s, f->pinna, c, a, b,
            stereometria_vector(0.0f, -9.0f, 0.0f), NIHIL);
    }
}

interior b32
_fabrum_parare (
      Faber* f,
    Piscina* piscina)
{
    s32 k;

    f->s = statua_structor_creare(piscina);
    si (!f->s)
    {
        redde FALSUM;
    }
    f->corpus   = statua_structor_materia(f->s, 30.0f, 30.0f, 37.0f,
        FALSUM);
    f->ala      = statua_structor_materia(f->s, 34.0f, 34.0f, 43.0f,
        VERUM);
    f->pinna    = statua_structor_materia(f->s, 24.0f, 24.0f, 30.0f,
        VERUM);
    f->rostrum  = statua_structor_materia(f->s, 56.0f, 54.0f, 54.0f,
        FALSUM);
    per (k = ZEPHYRUM; k <= f->rostrum; k++)
    {
        (vacuum)statua_structor_materia_nivalis(f->s, k, FALSUM);
        (vacuum)statua_structor_materia_ubique(f->s, k, VERUM);
    }
    redde VERUM;
}

interior vacuum
_volantem (
    Faber* f,
      f32  flexus,
      f32  extremus)
{
    _corpus(f, stereometria_vector(0.0f, 0.0f, 0.0f),
        stereometria_vector(0.0f, 0.0f, 1.0f),
        stereometria_vector(0.0f, 0.0f, 1.0f));
    _alas(f, flexus * GRADUS, extremus * GRADUS);
}

interior vacuum
_sedentem (
    Faber* f,
      b32  pronus)
{
                   f32 erectus  = (pronus ? -14.0f : 34.0f) * GRADUS;
                   f32 caput    = (pronus ? -62.0f : -4.0f) * GRADUS;
                   s32 k;
    StereometriaVector o     = stereometria_vector(0.0f, 0.27f, 0.0f);
    StereometriaVector axis  = stereometria_vector(0.0f,
        (f32)mathematica_sinus((f64)erectus),
        (f32)mathematica_cosinus((f64)erectus));

    _corpus(f, o, axis, stereometria_vector(0.0f,
        (f32)mathematica_sinus((f64)caput),
        (f32)mathematica_cosinus((f64)caput)));
    per (k = -I; k <= I; k += II)
    {
                       f32 l = (f32)k;
        StereometriaVector humerus = stereometria_addere(o,
            stereometria_scalare(axis, 0.20f));
        StereometriaVector medium  = stereometria_addere(o,
            stereometria_scalare(axis, -0.05f));
        StereometriaVector apex    = stereometria_addere(o,
            stereometria_scalare(axis, -0.50f));

        /* ala complicata */
        humerus.x  = l * 0.09f;
        medium.x   = l * 0.135f;
        apex.x     = l * 0.05f;
        statua_structor_tubus(f->s, f->ala, humerus, 0.045f, medium,
            0.075f, V, 0.0f, 1.0f, FALSUM);
        statua_structor_tubus(f->s, f->pinna, medium, 0.075f, apex,
            0.0f, V, 0.0f, 1.0f, FALSUM);
        statua_structor_tubus(f->s, f->rostrum,
            stereometria_vector(l * 0.05f, 0.20f, 0.0f), 0.016f,
            stereometria_vector(l * 0.06f, -0.02f, 0.02f), 0.012f, III,
            0.0f, 1.0f, FALSUM);
        statua_structor_capsa(f->s, f->rostrum,
            stereometria_vector(l * 0.06f, -0.02f, 0.05f),
            stereometria_vector(0.04f, 0.025f, 0.13f));
    }
}

b32
corvi_picturam_struere (
    CorviPictura* p,
         Piscina* piscina)
{
    i32 k;

    memset(p, ZEPHYRUM, magnitudo(*p));
    per (k = ZEPHYRUM; k < CORVI_FORMAE; k++)
    {
        Faber f;

        si (!_fabrum_parare(&f, piscina))
        {
            redde FALSUM;
        }
        si (k < CORVI_ICTUS)
        {
            /* phasis 0: alae summae; extremum post brachium venit */
            f64 phasis  = (f64)k / (f64)CORVI_ICTUS * 2.0 * (f64)PI;
            f32 brachii = 10.0f + 36.0f
                * (f32)mathematica_cosinus(phasis);

            _volantem(&f, brachii, brachii * 0.55f + 40.0f
                * (f32)mathematica_cosinus(phasis - 1.0));
        }
        alioquin si (k == CORVI_LABENS)
        {
            _volantem(&f, 13.0f, 5.0f);
        }
        alioquin
        {
            _sedentem(&f, k == CORVI_PRONUS);
        }
        si (!forma_locanda_finire(piscina, f.s, &p->formae[k]))
        {
            redde FALSUM;
        }
        p->sphaerae[k] = statua_sphaerae_partium(p->formae[k].statua,
            piscina);
        si (!p->sphaerae[k])
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

i32
corvi_forma (
    constans Corvus* a)
{
    si (a->status == CORVUS_SEDET)
    {
        redde a->pronus ? CORVI_PRONUS : CORVI_STANS;
    }
    si (!a->quatit)
    {
        redde CORVI_LABENS;
    }
    redde (i32)(a->ala * (f32)CORVI_ICTUS) % CORVI_ICTUS;
}

f32
corvi_scala (
    f32 distantia,
    f32 prope,
    f32 summa)
{
    f32 scala = prope > 0.0f ? distantia / prope : 1.0f;

    redde scala > summa && summa > 1.0f ? summa
        : scala > 1.0f && summa > 1.0f ? scala : 1.0f;
}

vacuum
corvi_picturam_locare (
    constans CorviPictura* p,
          constans Corvus* a,
                      f32  scala,
            StatuaLocatae* index)
{
                      i32 forma     = corvi_forma(a);
             StatuaLocata l;
    StereometriaQuaternio q;

    memset(&l, ZEPHYRUM, magnitudo(l));
    q = stereometria_quaternio_ex_axe(stereometria_vector(0.0f, 1.0f,
        0.0f), a->angulus);
    si (a->status != CORVUS_SEDET)
    {
        f32 planum = (f32)sqrt((f64)(a->vx * a->vx + a->vz * a->vz));
        f32 pronus = (f32)atan2((f64)a->vy, (f64)(planum + 2.0f))
            * 0.6f;

        q = stereometria_quaternio_multiplicare(q,
            stereometria_quaternio_ex_axe(stereometria_vector(1.0f,
                0.0f, 0.0f), -pronus));
        q = stereometria_quaternio_multiplicare(q,
            stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
                0.0f, 1.0f), a->inclinatio));
    }
    l.statua    = p->formae[forma].statua;
    l.matrices  = p->formae[forma].matrices;
    l.sphaerae  = p->sphaerae[forma];
    l.locatio   = stereometria_ex_trs(stereometria_vector(a->x, a->y,
        a->z), q, stereometria_vector(scala, scala, scala));
    (vacuum)statua_locatae_addere(index, &l);
}
