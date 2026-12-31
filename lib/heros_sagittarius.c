/* heros_sagittarius.c - vide heros_sagittarius.h */

#include "heros_sagittarius.h"
#include "membrum_flexum.h"
#include <math.h>
#include <string.h>

#define GRADUS        (STEREOMETRIA_PI / 180.0f)
#define VERSIO        38.0f     /* gradus trunci, arcu pleno */
#define VERSIO_PRIMA  0.55f     /* pars eius arcu laxo */
#define ORIENS        16.0f     /* celeritates lenitatum, per s */
#define OCCIDENS      7.0f
#define MANET         0.22f     /* s: habitus post emissionem */
#define RESILIT       0.16f     /* s: dextra post emissionem retro */
#define TREMOR        0.006f    /* unitates fabricae */

interior f32
_ad_unum (
    f32 v)
{
    redde v < 0.0f ? 0.0f : v > 1.0f ? 1.0f : v;
}

b32
heros_figura_est (
    constans Statua* statua)
{
    i32 k;

    si (!statua || statua->nodorum != (i32)HEROIS_ARTICULI)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        si (statua->nodi[k].parens != heros_articuli_parens(k))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior StereometriaVector
_locus (
    constans StereometriaMatrix* m)
{
    redde stereometria_vector(m->e[XII], m->e[XIII], m->e[XIV]);
}

interior StereometriaVector
_miscere (
    StereometriaVector a,
    StereometriaVector b,
                   f32 t)
{
    redde stereometria_addere(a, stereometria_scalare(
        stereometria_subtrahere(b, a), t));
}

/* punctum mundi in spatium statuae; matrix affinis quaevis */
interior StereometriaVector
_revocare (
    constans StereometriaMatrix* m,
             StereometriaVector  v,
                            b32  punctum)
{
    StereometriaVector a  = stereometria_vector(m->e[ZEPHYRUM], m->e[I],
        m->e[II]);
    StereometriaVector b  = stereometria_vector(m->e[IV], m->e[V],
        m->e[VI]);
    StereometriaVector c  = stereometria_vector(m->e[VIII], m->e[IX],
        m->e[X]);
    StereometriaVector bc = stereometria_crux(b, c);
                   f32 d  = stereometria_productum(a, bc);

    si (d > -0.0000001f && d < 0.0000001f)
    {
        redde stereometria_vector(0.0f, 0.0f, 0.0f);
    }
    si (punctum)
    {
        v = stereometria_subtrahere(v, _locus(m));
    }
    redde stereometria_vector(stereometria_productum(v, bc) / d,
        stereometria_productum(v, stereometria_crux(c, a)) / d,
        stereometria_productum(v, stereometria_crux(a, b)) / d);
}

interior b32
_sub_articulo (
    s32 k,
    s32 radix)
{
    dum (k >= ZEPHYRUM && k != radix)
    {
        k = heros_articuli_parens((i32)k);
    }
    redde k == radix;
}

/* articulus @radix cum omnibus quae ab eo pendent circa locum suum
 * vertitur */
interior vacuum
_vertere (
       StereometriaMatrix* m,
                      s32  radix,
    StereometriaQuaternio  q)
{
    StereometriaVector o = _locus(&m[radix]);
    StereometriaMatrix d = stereometria_ex_trs(stereometria_subtrahere(
        o, stereometria_quaternio_vertere(q, o)), q,
        stereometria_vector(1.0f, 1.0f, 1.0f));
    i32 k;

    per (k = ZEPHYRUM; k < (i32)HEROIS_ARTICULI; k++)
    {
        si (_sub_articulo((s32)k, radix))
        {
            m[k] = stereometria_multiplicare(d, m[k]);
        }
    }
}

/* rotatio minima ab @a ad @b */
interior StereometriaQuaternio
_inter (
    StereometriaVector a,
    StereometriaVector b)
{
    StereometriaQuaternio q;
       StereometriaVector c;

    a    = stereometria_normalizare(a);
    b    = stereometria_normalizare(b);
    c    = stereometria_crux(a, b);
    q.x  = c.x;
    q.y  = c.y;
    q.z  = c.z;
    q.w  = 1.0f + stereometria_productum(a, b);
    si (q.w < 0.0001f)
    {
        redde stereometria_quaternio_ex_axe(stereometria_vector(0.0f,
            1.0f, 0.0f), STEREOMETRIA_PI);
    }
    redde stereometria_quaternio_normalizare(q);
}

/* @pugnus: quo medium pugni perveniat; manus secundum @ante iacet */
interior vacuum
_bracchium_ducere (
    StereometriaMatrix* m,
                   i32  latus,
    StereometriaVector  pugnus,
    StereometriaVector  ante,
    StereometriaVector  polus,
                   f32  pondus,
                   f32  scala,
                   f32  palma)
{
    s32 superior = (s32)HEROIS_BRACCHIUM_SINISTRUM + (s32)(II * latus);
    s32 manus    = (s32)HEROIS_MANUS_SINISTRA + (s32)latus;
    StereometriaVector umerus   = _locus(&m[superior]);
    StereometriaVector cubitus  = _locus(&m[superior + I]);
    StereometriaVector carpus   = _locus(&m[manus]);
    StereometriaVector meta = stereometria_subtrahere(pugnus,
        stereometria_scalare(ante, palma * scala));
    StereometriaVector digiti;
    MembrumFlexum flexum;
    f32 a = stereometria_longitudo(stereometria_subtrahere(cubitus,
        umerus));
    f32 b = stereometria_longitudo(stereometria_subtrahere(carpus,
        cubitus));

    si (a < 0.00001f || b < 0.00001f)
    {
        redde;
    }
    flexum = membrum_flectere(umerus, _miscere(carpus, meta, pondus), a,
        b, _miscere(stereometria_scalare(stereometria_subtrahere(
            cubitus, _miscere(umerus, carpus, 0.5f)), 1.0f / a), polus,
            pondus));
    _vertere(m, superior, _inter(stereometria_subtrahere(cubitus,
        umerus), stereometria_subtrahere(flexum.medium, umerus)));
    cubitus  = _locus(&m[superior + I]);
    carpus   = _locus(&m[manus]);
    _vertere(m, superior + I, _inter(stereometria_subtrahere(carpus,
        cubitus), stereometria_subtrahere(flexum.finis, cubitus)));
    /* os manus -y tendit */
    digiti = stereometria_normalizare(stereometria_vector(
        -m[manus].e[IV], -m[manus].e[V], -m[manus].e[VI]));
    _vertere(m, manus, _inter(digiti, _miscere(digiti, ante, pondus)));
}

interior vacuum
_tempus_agere (
    HerosSagittarius* s,
 constans HerosArcus* arcus,
                 f32  mundi)
{
    f32 dt = mundi - s->mundi;
    b32 agit;
    f32 lenitas;

    s->mundi  = mundi;
    dt        = dt < 0.0f || dt > 0.1f ? 0.0f : dt;
    s->manet  = arcus->tendit ? 0.0f : s->tendebat ? MANET
        : s->manet > dt ? s->manet - dt : 0.0f;
    s->tendebat  = arcus->tendit;
    s->tractus   = arcus->tendit ? _ad_unum(arcus->tensio) : s->tractus;
    agit = arcus->intentus && (arcus->tendit || s->manet > 0.0f);
    lenitas    = 1.0f - (f32)exp(-(f64)(dt * (agit ? ORIENS
        : OCCIDENS)));
    s->pondus  += ((agit ? 1.0f : 0.0f) - s->pondus) * lenitas;
}

vacuum
heros_sagittarium_locare (
    HerosSagittarius* s,
 constans HerosArcus* arcus,
                 f32  mundi,
        StatuaLocata* locata)
{
    StereometriaMatrix* m;
         HerosMensurae  mensurae;
    StereometriaVector  ante;
    StereometriaVector  manubrium;
    StereometriaVector  nervus;
                   f32  versio;
                   f32  tremor;

    si (!s || !arcus || !locata || !heros_figura_est(locata->statua))
    {
        redde;
    }
    _tempus_agere(s, arcus, mundi);
    si (s->pondus < 0.01f)
    {
        redde;
    }
    heros_mensurae(&mensurae);
    m = s->matrices;
    memcpy(m, locata->matrices, magnitudo(s->matrices));
    si (arcus->intentus)
    {
        s->ante       = stereometria_normalizare(_revocare(
            &locata->locatio, arcus->ante, FALSUM));
        s->manubrium  = _revocare(&locata->locatio, arcus->manubrium,
            VERUM);
        s->nervus     = _revocare(&locata->locatio, arcus->nervus,
            VERUM);
    }
    ante       = s->ante;
    manubrium  = s->manubrium;
    nervus     = s->nervus;
    si (arcus->tendit)
    {
        /* arcu pleno manus paulum tremit */
        tremor    = arcus->tensio >= 1.0f ? TREMOR * mensurae.scala
            : 0.0f;
        nervus.y  += tremor * (f32)sin((f64)(mundi * 43.0f));
        nervus.x  += tremor * (f32)sin((f64)(mundi * 31.0f));
    }
    alioquin
    {
        /* nervus abiit: dextra unde solvit retro et extra resilit */
        f32 t = _ad_unum((MANET - s->manet) / RESILIT);

        nervus = stereometria_addere(nervus, stereometria_scalare(ante,
            -mensurae.scala * (0.95f * s->tractus + 0.22f * t
                * (0.35f + s->tractus))));
        nervus.x -= 0.14f * mensurae.scala * t;
    }
    /* umerus sinister ante venit, caput metam spectat */
    versio = -VERSIO * GRADUS * s->pondus * (VERSIO_PRIMA + (1.0f
        - VERSIO_PRIMA) * s->tractus);
    _vertere(m, HEROIS_CORPUS, stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 1.0f, 0.0f), versio));
    _vertere(m, HEROIS_CAPUT, stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 1.0f, 0.0f), -versio));
    _bracchium_ducere(m, ZEPHYRUM, manubrium, ante, stereometria_vector(
        0.7f, -0.7f, -0.2f), s->pondus, mensurae.scala,
        mensurae.pugnus);
    _bracchium_ducere(m, I, nervus, ante, stereometria_vector(-0.8f,
        0.25f, -0.6f), s->pondus, mensurae.scala, mensurae.pugnus);
    /* manus nervum tenet: baculum in ea latet, in sarcina manet */
    si (s->pondus > 0.3f)
    {
        memset(&m[HEROIS_BACULUM], ZEPHYRUM, magnitudo(*m));
        memset(&m[HEROIS_SCINTILLA], ZEPHYRUM, magnitudo(*m));
        m[HEROIS_BACULUM].e[XV]    = 1.0f;
        m[HEROIS_SCINTILLA].e[XV]  = 1.0f;
    }
    locata->matrices = m;
}
