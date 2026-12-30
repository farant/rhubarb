/* aliger.c - vide aliger.h */

#include "aliger.h"
#include "mathematica.h"
#include <math.h>
#include <string.h>

#define TEMPUS_MAXIMUM     0.25f
#define CELERITAS_MINIMA   3.0f      /* in aere */
#define CELERITAS_MAXIMA   60.0f
#define CLIVI_CELERITAS    110.0f    /* gradus per s: via flectitur */
/* tarditas: infra eam prora ad CASUM cadit, supra PLENAM libera est */
#define TARDITATIS_CASUS   -38.0f
#define TARDITATIS_PLENA   1.45f
#define TARDA              0.6f
#define TARDAE_CLIVUS      7.0f      /* gradus supra lapsum: tota */
#define TARDAE_PRORA       0.1f      /* baculum ad se tractum: tota */
#define TARDAE_MAXIMA      2.5f      /* minor quam pondus in casu */
#define IMPULSUS_MINIMUS   0.4f      /* pars impulsus, celeriter */
#define IMPULSUS_MAXIMUS   1.7f      /* ... tarde volantis */
#define CELERIS_POTENTIA   0.70      /* quadrati celeritatis */
#define FRENI_TRACTUS      3.0f      /* in aere */
#define VIGORIS_MORA       0.4f
#define VIGORIS_REFECTUS   0.25f     /* fessus eousque quiescit */
#define ALARUM_LENITAS     7.0f
#define PROPE_TEMPUS       0.45f     /* secundae ante: solum */
#define PROPE_MINIMUM      1.4f      /* descensus licitus iuxta solum */
#define PROPE_ALTITUDO     2.4f      /* additus per unitatem alti */
#define PROPE_LENITAS      9.0f
#define PI_A               3.14159265f
#define MURI_LATERIS_GRADUS 45.0f
#define MURI_VERSURA       100.0f    /* gradus per s, in solo haerens */
#define MURI_ANTE          1.1f      /* unitates ante rotas */
#define MURI_ALTITUDO      1.25f     /* tantum surgens murus est */
#define MURI_CELERITAS     0.5f      /* pars quae post ictum manet */
#define MURI_MORA          0.7f      /* secundae titubationis */
#define MURI_CLIVUS        8.0f
#define MOLLIS_MEDIUM      1.0f      /* unitates supra rotas */
#define MOLLIS_REDITUS     0.15f     /* pars celeritatis quae resilit */
#define MOLLIS_IMPULSUS    9.0f      /* unitates per s: foras */
#define MOLLIS_TRACTUS     0.8f      /* per s, dum folia raduntur */
#define MOLLIS_MORA        0.35f
#define MOLLIS_CLIVUS      45.0f
#define TACTUS_DURUS       8.0f      /* sic tangens resilit */
#define EMISSAE_MORA       0.25f     /* secundae sine tactu novo */
#define EMISSAE_CLIVUS     12.0f
#define HIATUS             0.3f      /* solum infra viam: volat */
#define SOLI_VERSURA       100.0f    /* gradus per s */
#define SOLI_TRACTUS       0.9f
#define AQUAE_TRACTUS      1.8f
#define FRENUM             16.0f
#define CLIVI_BASIS        0.6f      /* unitates: rotae ante et post */

interior f32
_sinus (
    f32 gradus)
{
    redde (f32)mathematica_sinus((f64)(gradus * PI_A / 180.0f));
}

interior f32
_cosinus (
    f32 gradus)
{
    redde (f32)mathematica_cosinus((f64)(gradus * PI_A / 180.0f));
}

interior f32
_arcus (
    f32 y,
    f32 x)
{
    redde (f32)mathematica_arcus_tangens((f64)y, (f64)x) * 180.0f
        / PI_A;
}

interior f32
_cogere (
    f32 v,
    f32 minimum,
    f32 maximum)
{
    redde v < minimum ? minimum : v > maximum ? maximum : v;
}

/* pars viae ad metam per @dt; stabilis quantacumque alacritate */
interior f32
_pars (
    f32 alacritas,
    f32 dt)
{
    redde alacritas * dt / (1.0f + alacritas * dt);
}

interior f32
_in_gyro (
    f32 angulus)
{
    angulus -= 360.0f * (f32)floor((f64)(angulus / 360.0f));
    redde angulus >= 360.0f ? 0.0f : angulus;
}

AligerMores
aliger_mores_ordinarii (
    vacuum)
{
    AligerMores m;

    m.celeritas               = 16.0f;
    m.gravitas                = 20.0f;
    m.lapsus                  = 7.0f;
    m.ascensus                = 50.0f;
    m.descensus               = 62.0f;
    m.alacritas               = 3.2f;
    m.volutatio               = 52.0f;
    m.volutationis_alacritas  = 4.0f;
    m.versura                 = 85.0f;
    m.versurae_tractus        = 0.8f;
    m.tarditas                = 7.0f;
    m.impulsus                = 8.0f;
    m.pedalis_ascensus        = 4.0f;
    m.ictus                   = 1.5f;
    m.vigoris_tempus          = 0.0f;
    m.vigoris_reditus         = 11.0f;
    m.lenitas                 = 1.0f;
    m.soli_celeritas          = 15.0f;
    m.soli_acceleratio        = 7.0f;
    m.levatio                 = 10.5f;
    redde m;
}

vacuum
aliger_initiare (
                  Aliger* a,
    constans AligerMores* mores)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->mores = mores ? *mores : aliger_mores_ordinarii();
    a->vigor = 1.0f;
}

vacuum
aliger_ponere (
    Aliger* a,
       f32  x,
       f32  y,
       f32  z,
       f32  facies)
{
    AligerMores mores = a->mores;

    aliger_initiare(a, &mores);
    a->x       = x;
    a->y       = y;
    a->z       = z;
    a->facies  = _in_gyro(facies);
}

vacuum
aliger_emittere (
    Aliger* a,
       f32  celeritas)
{
    a->celeritas     = _cogere(celeritas, CELERITAS_MINIMA,
        CELERITAS_MAXIMA);
    a->clivus        = 0.0f;
    a->volat         = VERUM;
    a->aeris_tempus  = 0.0f;
}


/* ==================================================
 * Solum
 * ================================================== */

interior f32
_solum (
          constans Aliger* a,
    constans AligerCampus* campus,
                      f32  x,
                      f32  z,
                      b32* aqua)
{
    f32 y = a->y;
    b32 q = FALSUM;

    si (!campus->terra(campus->datum, x, z, &y, &q))
    {
        y = a->y - a->altitudo;
        q = FALSUM;
    }
    si (aqua)
    {
        *aqua = q;
    }
    redde y;
}

/* clivus soli secundum faciem (gradus) */
interior f32
_soli_clivus (
          constans Aliger* a,
    constans AligerCampus* campus)
{
    f32 dx   = _sinus(a->facies) * CLIVI_BASIS;
    f32 d_z  = _cosinus(a->facies) * CLIVI_BASIS;

    redde _cogere(_arcus(_solum(a, campus, a->x + dx, a->z + d_z,
        NIHIL) - _solum(a, campus, a->x - dx, a->z - d_z, NIHIL),
        2.0f * CLIVI_BASIS), -50.0f, 50.0f);
}

/* rupes aut truncus ante machinam: repellitur, non frangitur. Redde:
 * tacta est */
interior b32
_murum_curare (
                   Aliger* a,
    constans AligerCampus* campus)
{
    f32 dx      = _sinus(a->facies);
    f32 d_z     = _cosinus(a->facies);
    f32 clivus  = a->clivus > 0.0f ? a->clivus : 0.0f;
    f32 summum   = a->y + MURI_ALTITUDO + MURI_ANTE * _sinus(clivus)
        / _cosinus(clivus);
    f32 n_x;
    f32 n_z;
    f32 n;
    f32 contra;

    si (_solum(a, campus, a->x + dx * MURI_ANTE, a->z + d_z * MURI_ANTE,
        NIHIL) <= summum)
    {
        redde FALSUM;
    }
    /* normalis: quo superficies descendit */
    n_x  = _solum(a, campus, a->x - MURI_ANTE, a->z, NIHIL)
        - _solum(a, campus, a->x + MURI_ANTE, a->z, NIHIL);
    n_z  = _solum(a, campus, a->x, a->z - MURI_ANTE, NIHIL)
        - _solum(a, campus, a->x, a->z + MURI_ANTE, NIHIL);
    n    = (f32)sqrt((f64)(n_x * n_x + n_z * n_z));
    si (n < 0.01f)
    {
        n_x  = -dx;
        n_z  = -d_z;
        n    = 1.0f;
    }
    n_x     /= n;
    n_z     /= n;
    contra  = dx * n_x + d_z * n_z;
    si (contra > -0.2f)
    {
        /* solum angulus tangitur: recta retro */
        n_x     = -dx;
        n_z     = -d_z;
        contra  = -1.0f;
    }
    a->repulsa = a->celeritas > CELERITAS_MINIMA;
    si (!a->volat && a->celeritas <= CELERITAS_MINIMA)
    {
        a->celeritas = 0.0f;
        si (a->quatit)
        {
            /* pedes instant: rota prior ad latus humilius vertitur,
             * donec via pateat; aliter machina ante saxum haereret */
            f32 l = _solum(a, campus,
                a->x + _sinus(a->facies - 50.0f) * MURI_ANTE,
                a->z + _cosinus(a->facies - 50.0f) * MURI_ANTE, NIHIL);
            f32 r = _solum(a, campus,
                a->x + _sinus(a->facies + 50.0f) * MURI_ANTE,
                a->z + _cosinus(a->facies + 50.0f) * MURI_ANTE, NIHIL);

            si (a->muri_latus == 0.0f)
            {
                a->muri_latus = l < r ? -1.0f : 1.0f;
            }
            a->facies = _in_gyro(a->facies
                + a->muri_latus * MURI_VERSURA
                * ALIGER_GRADUS);
        }
        redde VERUM;
    }
    /* celeritas in murum ex parte tertia redit: machina secundum rupem
     * potius labitur quam ab ea resilit */
    dx            -= 1.35f * contra * n_x;
    d_z           -= 1.35f * contra * n_z;
    a->facies     = _in_gyro(_arcus(dx, d_z));
    a->x          += n_x * 0.25f;
    a->z          += n_z * 0.25f;
    a->celeritas  *= 1.0f - (1.0f - MURI_CELERITAS) * -contra;
    a->titubatio  = MURI_MORA;
    si (a->volat)
    {
        a->celeritas = a->celeritas < CELERITAS_MINIMA
            ? CELERITAS_MINIMA : a->celeritas;
        a->clivus = a->clivus < MURI_CLIVUS ? MURI_CLIVUS : a->clivus;
    }
    redde VERUM;
}


/* ==================================================
 * Pedes et vigor
 * ================================================== */

interior vacuum
_pedes_curare (
                     Aliger* a,
    constans AligerVoluntas* v,
                        f32  dt)
{
    constans AligerMores* m      = &a->mores;
                     b32  prius  = a->quatit;
                     f32  ictus;

    a->quatit = v->pedalat && !a->fessus;
    si (!(m->vigoris_tempus > 0.0f))
    {
        /* pedes numquam fessi: motus solus ascensum regit */
        a->vigor   = 1.0f;
        a->fessus  = FALSUM;
    }
    alioquin si (a->quatit && a->volat)
    {
        a->vigor         -= dt / m->vigoris_tempus;
        a->vigoris_mora  = VIGORIS_MORA;
        si (a->vigor <= 0.0f)
        {
            a->vigor   = 0.0f;
            a->fessus  = VERUM;
        }
    }
    alioquin si (a->vigoris_mora > 0.0f)
    {
        a->vigoris_mora -= dt;
    }
    alioquin
    {
        /* in solo duplo citius reficitur */
        a->vigor += (a->volat ? 1.0f : 2.0f) * dt
            / (m->vigoris_reditus > 0.1f ? m->vigoris_reditus : 0.1f);
        a->vigor = a->vigor > 1.0f ? 1.0f : a->vigor;
        si (a->vigor >= VIGORIS_REFECTUS)
        {
            a->fessus = FALSUM;
        }
    }
    a->alarum_vis += ((a->quatit ? 1.0f : 0.0f) - a->alarum_vis)
        * _pars(ALARUM_LENITAS, dt);
    si (a->quatit)
    {
        si (!prius && a->alarum_vis < 0.3f)
        {
            /* ictus primus statim valet */
            a->ictus   = 0.0f;
            a->pulsat  = VERUM;
        }
        ictus = a->ictus + m->ictus * dt;
        si (ictus >= 1.0f)
        {
            ictus      -= 1.0f;
            a->pulsat  = VERUM;
        }
        a->ictus   = ictus;
        a->pedale  = _in_gyro(a->pedale + 360.0f * m->ictus * dt);
    }
    alioquin si (a->ictus != 0.0f)
    {
        /* ala ictum suum finit */
        a->ictus += m->ictus * dt;
        a->ictus = a->ictus >= 1.0f ? 0.0f : a->ictus;
    }
}


/* ==================================================
 * In aere
 * ================================================== */

/* quo via tendat (gradus): iussum, pedes, tarditas */
interior f32
_clivus_petitus (
            constans Aliger* a,
    constans AligerVoluntas* v)
{
    constans AligerMores* m = &a->mores;
                     f32  medius = a->quatit ? m->pedalis_ascensus
                         : -m->lapsus;
                     f32 meta;
                     f32 pars;
                     f32 summus;

    meta = v->prora >= 0.0f
        ? medius + v->prora * (m->ascensus - medius)
        : medius + v->prora * (m->descensus + medius);
    pars = _cogere((a->celeritas - m->tarditas)
        / (m->tarditas * (TARDITATIS_PLENA - 1.0f) + 0.01f), 0.0f,
        1.0f);
    pars    = pars * pars * (3.0f - 2.0f * pars);
    summus  = TARDITATIS_CASUS + pars * (m->ascensus
        - TARDITATIS_CASUS);
    redde meta < summus ? meta : summus;
}

/* tractus ita aptatus ut sine iussis celeritas ordinaria maneat. Alae
 * tardae SURSUM TRACTAE (baculo aut via ipsa) plus trahunt: aliter
 * prora sublata lente volans sine pedibus paene nihil amitteret, et
 * penderet. In clivo lapsus ipso additur nihil: ibi tractus infra
 * celeritatem ordinariam semper minor est quam pondus, ergo qui baculum
 * dimittit SEMPER ad celeritatem redit */
interior f32
_tractus (
            constans Aliger* a,
    constans AligerVoluntas* v)
{
    constans AligerMores* m = &a->mores;
                     f32  pars = a->celeritas / (m->celeritas > 1.0f
                         ? m->celeritas : 1.0f);
                     f32 tarda;
                     f32 sursum = (a->clivus + m->lapsus)
                         / TARDAE_CLIVUS;

    sursum = v->prora / TARDAE_PRORA > sursum
        ? v->prora / TARDAE_PRORA : sursum;
    pars *= pars;
    pars = pars < 0.05f ? 0.05f : pars;
    tarda  = pars < 1.0f && !a->quatit
        ? _cogere(TARDA * (1.0f / pars - pars), 0.0f, TARDAE_MAXIMA)
        * _cogere(sursum, 0.0f, 1.0f)
        : 0.0f;
    /* celeris minus quam per quadratum trahitur: quod descensus dedit
     * diu manet et in altitudinem reddi potest */
    si (pars > 1.0f)
    {
        pars = (f32)pow((f64)pars, CELERIS_POTENTIA);
    }
    redde m->gravitas * _sinus(m->lapsus) * (pars + tarda);
}

interior vacuum
_tangere (
                   Aliger* a,
    constans AligerCampus* campus,
                      f32  y,
                      b32  aqua)
{
    f32 clivus  = _soli_clivus(a, campus);
    f32 vis     = -a->celeritas * _sinus(a->clivus - clivus);

    a->y              = y;
    a->altitudo       = 0.0f;
    a->descendit      = VERUM;
    a->descensus_vis  = vis > 0.0f ? vis : 0.0f;
    a->celeritas      *= _cogere(_cosinus(a->clivus - clivus), 0.4f,
        1.0f);
    si (vis > TACTUS_DURUS)
    {
        /* resilit semel, humilius */
        a->clivus        = clivus + 9.0f;
        a->aeris_tempus  = 0.0f;
        redde;
    }
    a->volat    = FALSUM;
    a->in_aqua  = aqua;
    a->clivus   = clivus;
}

/* MOLLIA (comae): via secundum superficiem flectitur, machina foras
 * premitur, folia celeritatem parum minuunt. Oblique tacta vix nocent;
 * recta petita paene sistunt */
interior vacuum
_mollia_curare (
                   Aliger* a,
    constans AligerCampus* campus,
                      f32  dt)
{
    f32 n[III];
    f32 v[III];
    f32 altum;
    f32 contra;
    f32 planum;
    f32 tota;
    i32 k;

    a->mollis_mora -= a->mollis_mora > 0.0f ? dt : 0.0f;
    si (   !campus->molle
        || !campus->molle(campus->molle_datum, a->x, a->y
            + MOLLIS_MEDIUM, a->z, n, &altum))
    {
        redde;
    }
    planum       = a->celeritas * _cosinus(a->clivus);
    v[ZEPHYRUM]  = _sinus(a->facies) * planum;
    v[I]         = a->celeritas * _sinus(a->clivus);
    v[II]        = _cosinus(a->facies) * planum;
    contra       = v[ZEPHYRUM] * n[ZEPHYRUM] + v[I] * n[I]
        + v[II] * n[II];
    si (contra < 0.0f)
    {
        per (k = ZEPHYRUM; k < III; k++)
        {
            v[k] -= (1.0f + MOLLIS_REDITUS) * contra * n[k];
        }
        si (!(a->mollis_mora > 0.0f))
        {
            a->frondes = _cogere(-contra / 10.0f, 0.1f, 1.0f);
        }
        planum  = (f32)sqrt((f64)(v[ZEPHYRUM] * v[ZEPHYRUM] + v[II]
            * v[II]));
        tota    = (f32)sqrt((f64)(planum * planum + v[I] * v[I]));
        si (planum > 0.05f)
        {
            a->facies = _in_gyro(_arcus(v[ZEPHYRUM], v[II]));
        }
        si (tota > 0.05f)
        {
            a->clivus = _cogere(_arcus(v[I], planum), -MOLLIS_CLIVUS,
                MOLLIS_CLIVUS);
        }
        si (-contra > 0.4f * a->celeritas)
        {
            a->titubatio = MURI_MORA;
        }
        a->celeritas = tota;
    }
    a->mollis_mora  = MOLLIS_MORA;
    a->celeritas    = _cogere(a->celeritas * (1.0f - MOLLIS_TRACTUS
        * dt), CELERITAS_MINIMA, CELERITAS_MAXIMA);
    altum           = altum < MOLLIS_IMPULSUS * dt ? altum
        : MOLLIS_IMPULSUS * dt;
    a->x += n[ZEPHYRUM] * altum;
    a->y += n[I] * altum;
    a->z += n[II] * altum;
}

interior vacuum
_volare (
                     Aliger* a,
      constans AligerCampus* campus,
    constans AligerVoluntas* v,
                        f32  dt)
{
    constans AligerMores* m = &a->mores;
                     f32  d;
                     f32  finis;
                     f32  versio;
                     f32  y;
                     f32  prope;
                     f32  minimus;
                     b32  aqua;

    a->aeris_tempus += dt;
    /* volutatio et versura: tarda acrius vertitur */
    a->volutatio += (v->latus * m->volutatio - a->volutatio)
        * _pars(m->volutationis_alacritas, dt);
    versio = m->volutatio > 1.0f ? a->volutatio / m->volutatio : 0.0f;
    a->facies = _in_gyro(a->facies - versio * m->versura * dt
        * _cogere(0.55f + 0.45f * m->celeritas / a->celeritas, 0.6f,
            1.3f));

    /* via flectitur */
    d      = (_clivus_petitus(a, v) - a->clivus)
        * _pars(m->alacritas, dt);
    finis      = CLIVI_CELERITAS * dt;
    a->clivus  += _cogere(d, -finis, finis);
    y      = _solum(a, campus,
        a->x + _sinus(a->facies) * a->celeritas * PROPE_TEMPUS,
        a->z + _cosinus(a->facies) * a->celeritas * PROPE_TEMPUS,
        NIHIL);
    prope    = _solum(a, campus, a->x, a->z, NIHIL);
    prope    = a->y - (y > prope ? y : prope);
    prope    = prope > 0.0f ? prope : 0.0f;
    minimus  = PROPE_MINIMUM + PROPE_ALTITUDO * prope;
    si (minimus < a->celeritas)
    {
        minimus = -_arcus(minimus, (f32)sqrt((f64)(a->celeritas
            * a->celeritas - minimus * minimus)));
        si (a->clivus < minimus)
        {
            a->clivus += (minimus - a->clivus) * m->lenitas
                * _pars(PROPE_LENITAS, dt);
        }
    }

    /* celeritas */
    d = -m->gravitas * _sinus(a->clivus) - _tractus(a, v) * (1.0f
        + m->versurae_tractus * versio * versio);
    si (v->frenat)
    {
        d -= FRENI_TRACTUS;
    }
    si (a->quatit)
    {
        /* pedes POTENTIAM dant: tarda alis plus trahitur quam cita,
         * ergo et ascensus et cursus planus celeritatem suam
         * inveniunt. Vis AEQUABILIS est: ictus alarum in pictura sola pulsat
         * (aliger_statua), ne oculus viam sequens tremat */
        d += m->impulsus * _cogere(m->celeritas / a->celeritas,
            IMPULSUS_MINIMUS, IMPULSUS_MAXIMUS);
    }
    a->celeritas = _cogere(a->celeritas + d * dt, CELERITAS_MINIMA,
        CELERITAS_MAXIMA);

    si (!_murum_curare(a, campus))
    {
        f32 planum = a->celeritas * _cosinus(a->clivus) * dt;

        a->x += _sinus(a->facies) * planum;
        a->z += _cosinus(a->facies) * planum;
    }
    a->y += a->celeritas * _sinus(a->clivus) * dt;
    _mollia_curare(a, campus, dt);
    y            = _solum(a, campus, a->x, a->z, &aqua);
    a->altitudo  = a->y - y;
    si (a->y > y)
    {
        redde;
    }
    si (a->aeris_tempus < EMISSAE_MORA)
    {
        a->y         = y;
        a->altitudo  = 0.0f;
        redde;
    }
    _tangere(a, campus, y, aqua);
}


/* ==================================================
 * In solo
 * ================================================== */

interior vacuum
_surgere (
    Aliger* a,
       f32  clivus)
{
    a->volat         = VERUM;
    a->emissa        = VERUM;
    a->in_aqua       = FALSUM;
    a->aeris_tempus  = 0.0f;
    a->clivus        = clivus;
    a->celeritas     = a->celeritas < CELERITAS_MINIMA
        ? CELERITAS_MINIMA : a->celeritas;
}

interior vacuum
_volvere (
                     Aliger* a,
      constans AligerCampus* campus,
    constans AligerVoluntas* v,
                        f32  dt)
{
    constans AligerMores* m       = &a->mores;
                     f32  clivus  = _soli_clivus(a, campus);
                     f32  d       = -m->gravitas * _sinus(clivus);
                     f32  tenet;
                     f32  planum;
                     f32  y;
                     b32  aqua;

    a->clivus    = clivus;
    a->volutatio += (v->latus * 0.25f * m->volutatio
        * _cogere(a->celeritas / 8.0f, 0.0f, 1.0f) - a->volutatio)
        * _pars(m->volutationis_alacritas, dt);
    a->facies = _in_gyro(a->facies - v->latus * SOLI_VERSURA * dt
        * _cogere(0.45f + a->celeritas / 8.0f, 0.0f, 1.0f)
        * _cogere(1.3f - a->celeritas / 40.0f, 0.5f, 1.0f));
    tenet = v->frenat ? FRENUM : a->in_aqua ? AQUAE_TRACTUS
        : SOLI_TRACTUS;
    si (a->quatit)
    {
        /* pedes etiam clivum vincunt, lente */
        d = d < -0.6f * m->soli_acceleratio
            ? -0.6f * m->soli_acceleratio : d;
        si (a->celeritas < m->soli_celeritas)
        {
            d += m->soli_acceleratio
                * (1.15f - a->celeritas / (m->soli_celeritas
                    > 1.0f ? m->soli_celeritas : 1.0f));
        }
    }
    a->celeritas = _cogere(a->celeritas + (d - tenet) * dt, 0.0f,
        CELERITAS_MAXIMA);
    si (_murum_curare(a, campus))
    {
        redde;
    }
    si (a->muri_latus != 0.0f)
    {
        /* a muro discedens vertitur donec etiam LATUS eius pateat: sic
         * non iterum statim tangitur */
        f32 gradus = a->facies - a->muri_latus * MURI_LATERIS_GRADUS;

        si (_solum(a, campus,
            a->x + _sinus(gradus) * MURI_ANTE * 2.0f,
            a->z + _cosinus(gradus) * MURI_ANTE * 2.0f, NIHIL)
            > a->y + MURI_ALTITUDO + 1.0f)
        {
            a->facies = _in_gyro(a->facies
                + a->muri_latus * MURI_VERSURA
                * dt);
        }
        alioquin
        {
            a->muri_latus = 0.0f;
        }
    }
    planum    = a->celeritas * _cosinus(clivus) * dt;
    a->rotae  += a->celeritas * dt;
    a->x      += _sinus(a->facies) * planum;
    a->z      += _cosinus(a->facies) * planum;
    y         = _solum(a, campus, a->x, a->z, &aqua);
    si (y < a->y + a->celeritas * _sinus(clivus) * dt - HIATUS)
    {
        a->y         += a->celeritas * _sinus(clivus) * dt;
        a->altitudo  = a->y - y;
        _surgere(a, clivus);
        redde;
    }
    a->y        = y;
    a->in_aqua  = aqua;
    si (   a->celeritas >= m->levatio && !v->frenat
        && (a->quatit || v->prora > 0.3f))
    {
        _surgere(a, (clivus > 0.0f ? clivus : 0.0f) + EMISSAE_CLIVUS);
    }
}


/* ==================================================
 * Gradus
 * ================================================== */

interior vacuum
_gradus (
                     Aliger* a,
      constans AligerCampus* campus,
    constans AligerVoluntas* v,
                        f32  dt)
{
    f32 meta;

    _pedes_curare(a, v, dt);
    si (a->titubatio > 0.0f)
    {
        a->titubatio -= dt;
    }
    a->latus += (v->latus - a->latus) * _pars(8.0f, dt);
    si (a->volat)
    {
        _volare(a, campus, v, dt);
    }
    alioquin
    {
        _volvere(a, campus, v, dt);
    }
    /* corpus paulo ante viam spectat: tarda proram tollit */
    meta = a->clivus;
    si (a->volat)
    {
        meta += 5.0f * _cogere(a->mores.celeritas / a->celeritas - 1.0f,
            -0.5f, 1.5f);
    }
    a->prora += (meta - a->prora) * _pars(10.0f, dt);
}

interior vacuum
_priorem_notare (
    Aliger* a)
{
    a->prior.x          = a->x;
    a->prior.y          = a->y;
    a->prior.z          = a->z;
    a->prior.facies     = a->facies;
    a->prior.clivus     = a->clivus;
    a->prior.prora      = a->prora;
    a->prior.volutatio  = a->volutatio;
    a->prior.ictus      = a->ictus;
    a->prior.pedale     = a->pedale;
    a->prior.valet      = VERUM;
}

vacuum
aliger_gradi (
                    Aliger* a,
     constans AligerCampus* campus,
   constans AligerVoluntas* voluntas,
                       f32  secundae)
{
    AligerVoluntas v = *voluntas;

    a->emissa         = FALSUM;
    a->descendit      = FALSUM;
    a->descensus_vis  = 0.0f;
    a->repulsa        = FALSUM;
    a->frondes        = 0.0f;
    a->pulsat         = FALSUM;
    si (!(secundae > 0.0f))
    {
        redde;
    }
    v.latus = _cogere(v.latus, -1.0f, 1.0f);
    v.prora = _cogere(v.prora, -1.0f, 1.0f);
    a->tempus_residuum += secundae > TEMPUS_MAXIMUM ? TEMPUS_MAXIMUM
        : secundae;
    dum (a->tempus_residuum >= ALIGER_GRADUS)
    {
        a->tempus_residuum -= ALIGER_GRADUS;
        _priorem_notare(a);
        _gradus(a, campus, &v, ALIGER_GRADUS);
    }
}

interior f32
_inter (
    f32 ab,
    f32 ad,
    f32 pars)
{
    redde ab + (ad - ab) * pars;
}

/* circulo clauso (gradus 360, phasis 1) via brevior */
interior f32
_inter_circulo (
    f32 ab,
    f32 ad,
    f32 pars,
    f32 circulus)
{
    f32 d = ad - ab;

    si (d > circulus * 0.5f)
    {
        d -= circulus;
    }
    si (d < -circulus * 0.5f)
    {
        d += circulus;
    }
    d = ab + d * pars;
    redde d < 0.0f ? d + circulus : d >= circulus ? d - circulus : d;
}

vacuum
aliger_pingendam_implere (
    constans Aliger* a,
             Aliger* picta)
{
    constans AligerPrior* p = &a->prior;
                     f32  pars;

    *picta = *a;
    si (!p->valet)
    {
        redde;
    }
    pars              = _cogere(a->tempus_residuum / ALIGER_GRADUS,
        0.0f,
        1.0f);
    picta->x          = _inter(p->x, a->x, pars);
    picta->y          = _inter(p->y, a->y, pars);
    picta->z          = _inter(p->z, a->z, pars);
    picta->clivus     = _inter(p->clivus, a->clivus, pars);
    picta->prora      = _inter(p->prora, a->prora, pars);
    picta->volutatio  = _inter(p->volutatio, a->volutatio, pars);
    picta->facies     = _inter_circulo(p->facies, a->facies, pars,
        360.0f);
    picta->pedale     = _inter_circulo(p->pedale, a->pedale, pars,
        360.0f);
    picta->ictus      = _inter_circulo(p->ictus, a->ictus, pars, 1.0f);
}
