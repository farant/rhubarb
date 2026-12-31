/* heros_sagittarius.c - vide heros_sagittarius.h */

#include "heros_sagittarius.h"
#include "membrum_flexum.h"
#include <math.h>
#include <string.h>

#define ORIENS        16.0f     /* celeritates lenitatum, per s */
#define OCCIDENS      7.0f
#define MANET         0.22f     /* s: habitus post emissionem */
#define RESILIT       0.16f     /* s: dextra post emissionem retro */
#define TREMOR        0.006f    /* unitates fabricae */
#define CIRCUITUS     1.2f      /* unitates fabricae; quarta pars
                                 * medio itinere */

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
    StereometriaVector bc  = stereometria_crux(b, c);
                   f32 d   = stereometria_productum(a, bc);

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

/* rotatio quae axes @m ad @sursum et @frontem ferat */
interior StereometriaQuaternio
_ad_axes (
    constans StereometriaMatrix* m,
             StereometriaVector  sursum,
             StereometriaVector  frons)
{
    StereometriaQuaternio q = _inter(stereometria_vector(m->e[IV],
        m->e[V], m->e[VI]), sursum);
    StereometriaVector f = stereometria_normalizare(
        stereometria_quaternio_vertere(q, stereometria_vector(
            m->e[VIII], m->e[IX], m->e[X])));

    redde stereometria_quaternio_multiplicare(
        stereometria_quaternio_ex_axe(sursum, (f32)atan2(
            (f64)stereometria_productum(stereometria_crux(f, frons),
                sursum), (f64)stereometria_productum(f, frons))), q);
}

/* directiones @corporis cum bracchio e pendente ad @membrum verso */
interior StereometriaVector
_cum_membro (
    constans StereometriaMatrix* corpus,
             StereometriaVector  membrum,
             StereometriaVector  v)
{
    redde stereometria_quaternio_vertere(_inter(stereometria_vector(
        -corpus->e[IV], -corpus->e[V], -corpus->e[VI]), membrum),
        stereometria_normalizare(v));
}

/* quo cubitus spectet, sicut SCELETUS_CUBITUS_POLUS: 0 retro bracchio
 * pendente, + foras */
interior f32
_cubiti_angulus (
    constans StereometriaMatrix* corpus,
                            i32  latus,
             StereometriaVector  membrum,
             StereometriaVector  spectat)
{
    StereometriaVector foras = _cum_membro(corpus, membrum,
        stereometria_scalare(stereometria_vector(corpus->e[ZEPHYRUM],
            corpus->e[I], corpus->e[II]), latus ? -1.0f : 1.0f));
    StereometriaVector retro = _cum_membro(corpus, membrum,
        stereometria_vector(-corpus->e[VIII], -corpus->e[IX],
            -corpus->e[X]));

    redde (f32)atan2((f64)stereometria_productum(spectat, foras),
        (f64)stereometria_productum(spectat, retro));
}

/* Polus inter cubitum cycli et cubitum arcus: angulus miscetur, non
 * directio. Directio per summum transiret, quo umerus non sinit */
interior StereometriaVector
_polum_miscere (
    constans StereometriaMatrix* corpus,
                            i32  latus,
             StereometriaVector  cycli,      /* umerus ad carpum */
             StereometriaVector  cubitus,    /* ab umero */
             StereometriaVector  arcus,      /* umerus ad metam */
             StereometriaVector  polus,
             StereometriaVector  membrum,    /* umerus ad finem */
                            f32  pondus)
{
    f32 a = _cubiti_angulus(corpus, latus, cycli, cubitus);
    f32 b = _cubiti_angulus(corpus, latus, arcus, polus);
    f32 g = a + (b - a) * pondus;

    redde stereometria_addere(stereometria_scalare(_cum_membro(corpus,
        membrum, stereometria_vector(-corpus->e[VIII], -corpus->e[IX],
            -corpus->e[X])), (f32)cos((f64)g)), stereometria_scalare(
                _cum_membro(corpus, membrum, stereometria_scalare(
                    stereometria_vector(corpus->e[ZEPHYRUM],
                        corpus->e[I], corpus->e[II]), latus ? -1.0f
                            : 1.0f)), (f32)sin((f64)g)));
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
    /* via manus a latere ad arcum circa corpus it, non per id */
    StereometriaVector foras = stereometria_scalare(
        stereometria_normalizare(stereometria_vector(
            m[HEROIS_CORPUS].e[ZEPHYRUM], m[HEROIS_CORPUS].e[I],
            m[HEROIS_CORPUS].e[II])), (latus ? -1.0f : 1.0f) * CIRCUITUS
                * scala * pondus * (1.0f - pondus));
    s32 superior = (s32)HEROIS_BRACCHIUM_SINISTRUM + (s32)(II * latus);
    s32 manus = (s32)HEROIS_MANUS_SINISTRA + (s32)latus;
    StereometriaVector umerus = _locus(&m[superior]);
    StereometriaVector cubitus = _locus(&m[superior + I]);
    StereometriaVector carpus = _locus(&m[manus]);
    StereometriaVector meta = stereometria_subtrahere(pugnus,
        stereometria_scalare(ante, palma * scala));
    StereometriaVector digiti;
    StereometriaVector finis;
    MembrumFlexum flexum;
    f32 a = stereometria_longitudo(stereometria_subtrahere(cubitus,
        umerus));
    f32 b = stereometria_longitudo(stereometria_subtrahere(carpus,
        cubitus));

    si (a < 0.00001f || b < 0.00001f)
    {
        redde;
    }
    finis = stereometria_addere(_miscere(carpus, meta, pondus), foras);
    flexum = membrum_flectere(umerus, finis, a, b,
        _polum_miscere(&m[HEROIS_CORPUS], latus,
            stereometria_subtrahere(carpus, umerus),
            stereometria_subtrahere(cubitus, umerus),
            stereometria_subtrahere(meta, umerus), polus,
            stereometria_subtrahere(finis, umerus), pondus));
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
    s->tendebat = arcus->tendit;
    s->tractus = arcus->tendit ? _ad_unum(arcus->tensio) : s->tractus;
    agit = arcus->intentus && (arcus->tendit || s->manet > 0.0f);
    lenitas    = 1.0f - (f32)exp(-(f64)(dt * (agit ? ORIENS
        : OCCIDENS)));
    s->pondus  += ((agit ? 1.0f : 0.0f) - s->pondus) * lenitas;
}

/* articulus ad directionem stantis redit, circa axem y per @gyrum
 * versus, quantum pondus vult */
interior vacuum
_erigere (
           StereometriaMatrix* m,
                          s32  articulus,
    constans HerosSagittarius* s,
                          i32  index,
                          f32  gyrus)
{
    StereometriaQuaternio q = stereometria_quaternio_ex_axe(
        stereometria_vector(0.0f, 1.0f, 0.0f), gyrus);

    _vertere(m, articulus, stereometria_quaternio_slerp(
        stereometria_quaternio_identitas(), _ad_axes(&m[articulus],
            stereometria_quaternio_vertere(q, s->corpus.sursum[index]),
            stereometria_quaternio_vertere(q, s->corpus.frons[index])),
        s->pondus));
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
                   f32  scala;
    HerosTractusGradus  gradus;

    si (!s || !arcus || !locata || !heros_figura_est(locata->statua))
    {
        redde;
    }
    si (arcus->tractus.valet)
    {
        s->corpus = arcus->tractus;
    }
    si (!s->corpus.valet)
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
        nervus.y += tremor * (f32)sin((f64)(mundi * 43.0f));
        nervus.x += tremor * (f32)sin((f64)(mundi * 31.0f));
    }
    alioquin
    {
        /* nervus abiit: dextra unde solvit retro et extra resilit */
        f32 t = _ad_unum((MANET - s->manet) / RESILIT);

        scala = (f32)sqrt((f64)(locata->locatio.e[IV]
            * locata->locatio.e[IV] + locata->locatio.e[V]
            * locata->locatio.e[V] + locata->locatio.e[VI]
            * locata->locatio.e[VI]));
        scala = scala > 0.0001f ? scala : 1.0f;
        nervus = stereometria_addere(nervus, stereometria_scalare(ante,
            -s->corpus.via * s->tractus / scala));
        /* foras, ne in pectus resiliat */
        nervus = stereometria_addere(nervus, stereometria_scalare(
            stereometria_crux(ante, stereometria_vector(0.0f, 1.0f,
                0.0f)), 0.05f * t * (0.35f + s->tractus) / scala));
    }
    /* umerus sinister ante venit, caput metam spectat; truncus rectus
     * stat etiam in cursu, nam arcus ad corpus stans mensus est */
    heros_tractus_gradum(&s->corpus, s->tractus, &gradus);
    versio = (f32)atan2((f64)ante.x, (f64)ante.z);
    _erigere(m, HEROIS_CORPUS, s, ZEPHYRUM, versio - gradus.versio);
    _erigere(m, HEROIS_CAPUT, s, I, versio);
    _bracchium_ducere(m, ZEPHYRUM, manubrium, ante, s->corpus.poli[
        ZEPHYRUM], s->pondus, mensurae.scala,
        mensurae.pugnus);
    _bracchium_ducere(m, I, nervus, ante, s->corpus.poli[I],
        s->pondus, mensurae.scala, mensurae.pugnus);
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
