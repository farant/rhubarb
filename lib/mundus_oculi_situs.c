/* mundus_oculi_situs.c - vide mundus_oculi_situs.h */

#include "mundus_oculi_situs.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

MundusOculiSitus
mundus_oculi_situs (
    f32 gyrus)
{
    MundusOculiSitus s;

    s.gyrus       = gyrus;
    s.inclinatio  = MUNDUS_OCULI_INCLINATIO;
    s.distantia   = MUNDUS_OCULI_DISTANTIA;
    s.campus      = MUNDUS_OCULI_CAMPUS;
    s.umerus      = 0.0f;
    s.elatio      = 0.0f;
    s.lenitur     = FALSUM;
    redde s;
}

f32
mundus_oculi_gyrus_post (
    f32 facies)
{
    /* facies f spectat (sin f, 0, cos f); oculus gyri g spectat
     * (sin g, 0, -cos g) */
    redde 180.0f - facies;
}

/* VERUM si punctum minus quam SUPRA_SOLUM supra superficiem cellae
 * suae iacet; *superficies scribitur */
interior b32
_impeditum (
    constans MundusSolum* solum,
      StereometriaVector  p,
                     f32* superficies)
{
    f32 y = 0.0f;

    /* lamina (tectum super viam, subgrunda): neque in ea neque per eam */
    si (   mundus_solum_lamina(solum, p.x, p.z, &y)
        && p.y > y - MUNDUS_OCULI_SUB_LAMINA
        && p.y < y + MUNDUS_OCULI_SUPRA_SOLUM)
    {
        *superficies = y;
        redde VERUM;
    }
    si (!mundus_solum_summum(solum, p.x, p.z, &y))
    {
        redde FALSUM;
    }
    *superficies = y;
    redde p.y < y + MUNDUS_OCULI_SUPRA_SOLUM;
}

/* visus sursum: @directa ad scopum, @petita infra IMAM. Quam partem
 * itineris ab IMA ad -MAXIMAM petita emensa est, eandem partem a
 * directa ad -MAXIMAM emetitur */
interior f32
_visum_attollere (
    f32 directa,
    f32 petita)
{
    f32 pars = (MUNDUS_OCULI_INCLINATIO_INFIMA - petita)
        / (MUNDUS_OCULI_INCLINATIO_INFIMA
            + MUNDUS_OCULI_INCLINATIO_MAXIMA);

    si (!(pars > 0.0f))
    {
        redde directa;
    }
    si (pars >= 1.0f)
    {
        redde -MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    redde directa - (directa + MUNDUS_OCULI_INCLINATIO_MAXIMA) * pars;
}

/* @scopus dextrorsum per situs->umerum, aut quantum liberum est: pars
 * per bisectiones quaeritur, ne oculus ad murum saliat */
interior StereometriaVector
_ad_umerum (
         constans MundusSolum* solum,
           StereometriaVector  scopus,
    constans MundusOculiSitus* situs)
{
                   f64 angulus = (f64)(situs->gyrus * STEREOMETRIA_PI
                       / 180.0f);
    StereometriaVector dextra;
                   f32 superficies  = 0.0f;
                   f32 libera       = 0.0f;
                   f32 impedita     = 1.0f;
                   i32 k;

    si (situs->umerus == 0.0f)
    {
        redde scopus;
    }
    dextra = stereometria_vector((f32)cos(angulus) * situs->umerus,
        0.0f, (f32)sin(angulus) * situs->umerus);
    si (!_impeditum(solum, stereometria_addere(scopus, dextra),
            &superficies))
    {
        redde stereometria_addere(scopus, dextra);
    }
    per (k = ZEPHYRUM; k < MUNDUS_OCULI_BISECTIONES; k++)
    {
        f32 media = (libera + impedita) * 0.5f;

        si (_impeditum(solum, stereometria_addere(scopus,
                stereometria_scalare(dextra, media)), &superficies))
        {
            impedita = media;
        }
        alioquin
        {
            libera = media;
        }
    }
    redde stereometria_addere(scopus, stereometria_scalare(dextra,
        libera));
}

/* y scopi: pars altitudinis supra pedes; natantis supra aquam, pro
 * parte qua pedes infra vadum demersi sunt */
interior f32
_libra_scopi (
     constans MundusSolum* solum,
    constans MundusCorpus* c,
                      f32  altitudo)
{
    f32 y            = c->y + altitudo * MUNDUS_OCULI_SCOPUS;
    f32 superficies  = 0.0f;
    f32 deest;
    f32 pars;

    si (   !solum
        || !mundus_solum_aqua(solum, c->x, c->z, &superficies, NIHIL))
    {
        redde y;
    }
    deest  = superficies + MUNDUS_OCULI_SUPRA_AQUAM - y;
    pars   = (superficies - c->y - MUNDUS_VADUM)
        / (MUNDUS_NATANDI_PROFUNDUM - MUNDUS_VADUM);
    si (!(deest > 0.0f) || !(pars > 0.0f))
    {
        redde y;
    }
    redde y + deest * (pars < 1.0f ? pars : 1.0f);
}

/* scopus et axis lineae oculi; inclinatio LINEAE (inter IMAM et
 * MAXIMAM) redditur */
interior f32
_lineam_parare (
         constans MundusSolum* solum,
        constans MundusCorpus* c,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
           StereometriaVector* scopus,
           StereometriaVector* axis)
{
    f32 inclinatio = situs->inclinatio;

    si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    si (inclinatio < MUNDUS_OCULI_INCLINATIO_INFIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_INFIMA;
    }
    inclinatio += situs->elatio;
    si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    *scopus  = _ad_umerum(solum, stereometria_vector(c->x,
        _libra_scopi(solum, c, altitudo), c->z), situs);
    *axis    = statua_oculi_axis(situs->gyrus, inclinatio);
    redde inclinatio;
}

f32
mundus_oculi_distantia_libera (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs)
{
    StereometriaVector scopus;
    StereometriaVector axis;
                   f32 libera    = 0.0f;
                   f32 impedita  = 0.0f;
                   f32 media;
                   f32 d;
                   f32 superficies  = 0.0f;
                   b32 finis        = FALSUM;
                   b32 obstat       = FALSUM;
                   i32 k;

    si (   !mundus || !mundus->corpora || !situs
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde 0.0f;
    }
    _lineam_parare(mundus->solum, &mundus->corpora[sequens], altitudo,
        situs, &scopus, &axis);
    /* linea a scopo retro: punctum liberum ultimum ante impedimentum
     * primum */
    per (d = MUNDUS_OCULI_GRADUS; !finis; d += MUNDUS_OCULI_GRADUS)
    {
        si (d >= situs->distantia)
        {
            d      = situs->distantia;
            finis  = VERUM;
        }
        si (_impeditum(mundus->solum, stereometria_subtrahere(scopus,
                stereometria_scalare(axis, d)), &superficies))
        {
            impedita  = d;
            obstat    = VERUM;
            frange;
        }
        libera = d;
    }
    si (!obstat)
    {
        redde libera;
    }
    /* locus impedimenti inter liberum et impeditum */
    per (k = ZEPHYRUM; k < MUNDUS_OCULI_BISECTIONES; k++)
    {
        media = (libera + impedita) * 0.5f;
        si (_impeditum(mundus->solum, stereometria_subtrahere(scopus,
                stereometria_scalare(axis, media)), &superficies))
        {
            impedita = media;
        }
        alioquin
        {
            libera = media;
        }
    }
    redde libera;
}

/* oculus ad distantiam minimam SUPRA superficiem sublatus: p; corpus
 * inde videtur? (domus aut rupes alta interposita: FALSUM) */
interior b32
_supra_videt (
         constans MundusSolum* solum,
           StereometriaVector  scopus,
           StereometriaVector  axis,
    constans MundusOculiSitus* situs,
           StereometriaVector* p)
{
    StereometriaVector q;
                   f32 d = situs->distantia
                       < MUNDUS_OCULI_DISTANTIA_MINIMA ? situs->distantia
                       : MUNDUS_OCULI_DISTANTIA_MINIMA;
                   f32 y        = 0.0f;
                   f32 prior_y  = scopus.y;
                   i32 k;

    *p = stereometria_subtrahere(scopus, stereometria_scalare(axis,
        d));
    /* supra laminam moles altior esse potest: iterum */
    per (k = ZEPHYRUM; k < III && _impeditum(solum, *p, &y); k++)
    {
        p->y = y + MUNDUS_OCULI_SUPRA_SOLUM;
    }
    per (k = I; k < LXIV; k++)
    {
        q = stereometria_addere(scopus, stereometria_scalare(
            stereometria_subtrahere(*p, scopus), (f32)k / 64.0f));
        si (mundus_solum_summum(solum, q.x, q.z, &y) && q.y < y)
        {
            redde FALSUM;
        }
        si (   mundus_solum_lamina(solum, q.x, q.z, &y)
            && (prior_y < y) != (q.y < y))
        {
            redde FALSUM;
        }
        prior_y = q.y;
    }
    redde VERUM;
}

f32
mundus_oculi_elatio (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs)
{
      MundusOculiSitus q;
    StereometriaVector scopus;
    StereometriaVector axis;
    StereometriaVector p;
                   f32 necesse;
                   f32 ima;
                   f32 e;
                   f32 d;
                   f32 maxima = 0.0f;
                   f32 optima = 0.0f;

    si (   !mundus || !mundus->corpora || !situs
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde 0.0f;
    }
    q         = *situs;
    q.elatio  = 0.0f;
    necesse   = q.distantia < MUNDUS_OCULI_DISTANTIA_MINIMA
        ? q.distantia : MUNDUS_OCULI_DISTANTIA_MINIMA;
    maxima    = mundus_oculi_distantia_libera(mundus, sequens, altitudo,
        &q);
    si (maxima >= necesse)
    {
        redde 0.0f;
    }
    ima = _lineam_parare(mundus->solum, &mundus->corpora[sequens],
        altitudo, &q, &scopus, &axis);
    si (_supra_videt(mundus->solum, scopus, axis, &q, &p))
    {
        redde 0.0f;
    }
    per (e = MUNDUS_OCULI_ELATIONIS_GRADUS; ima + e
        <= MUNDUS_OCULI_INCLINATIO_MAXIMA; e
        += MUNDUS_OCULI_ELATIONIS_GRADUS)
    {
        q.elatio  = e;
        d         = mundus_oculi_distantia_libera(mundus, sequens,
            altitudo, &q);
        si (d >= necesse)
        {
            redde e;
        }
        si (d > maxima)
        {
            maxima = d;
            optima = e;
        }
    }
    redde optima;
}

f32
mundus_oculi_elationem_lenire (
    f32 praesens,
    f32 petita,
    f32 secundae)
{
    si (!(secundae > 0.0f))
    {
        redde praesens;
    }
    redde praesens + (petita - praesens) * (1.0f
        - (f32)exp(-(f64)secundae / (petita > praesens
            ? (f64)MUNDUS_OCULI_ELATIONIS_ASCENSUS
            : (f64)MUNDUS_OCULI_REDITUS)));
}

f32
mundus_oculi_distantiam_lenire (
    f32 praesens,
    f32 libera,
    f32 secundae)
{
    si (!(libera > praesens))
    {
        redde libera;
    }
    si (!(secundae > 0.0f))
    {
        redde praesens;
    }
    redde praesens + (libera - praesens)
        * (1.0f - (f32)exp(-(f64)secundae
            / (f64)MUNDUS_OCULI_REDITUS));
}

b32
mundus_oculum_ponere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
                 StatuaOculus* oculus)
{
    constans MundusCorpus* c;
         MundusOculiSitus  elatus;
       StereometriaVector  scopus;
       StereometriaVector  axis;
       StereometriaVector  p;
                      f32  inclinatio;
                      f32  libera;
                      f32  planum;

    si (   !mundus || !mundus->corpora || !situs || !oculus
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde FALSUM;
    }
    c           = &mundus->corpora[sequens];
    inclinatio  = _lineam_parare(mundus->solum, c, altitudo, situs,
        &scopus, &axis);
    libera      = mundus_oculi_distantia_libera(mundus, sequens,
        altitudo, situs);
    memset(oculus, ZEPHYRUM, magnitudo(StatuaOculus));
    si (   libera >= MUNDUS_OCULI_DISTANTIA_MINIMA
        || libera >= situs->distantia)
    {
        p = stereometria_subtrahere(scopus, stereometria_scalare(axis,
            libera));
    }
    alioquin
    {
        /* nimis prope: ad distantiam minimam, supra superficiem,
         * denuo ad scopum directus; sed si domus interposita corpus
         * celaret, oculus super corpus scandit */
        si (_supra_videt(mundus->solum, scopus, axis, situs, &p))
        {
            planum = (f32)sqrt((f64)((p.x - scopus.x) * (p.x
                - scopus.x) + (p.z - scopus.z) * (p.z - scopus.z)));
            inclinatio = (f32)(atan2((f64)(p.y - scopus.y),
                (f64)planum) * 180.0 / (f64)STEREOMETRIA_PI);
            si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
            {
                inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
            }
        }
        alioquin
        {
            si (!situs->lenitur)
            {
                elatus         = *situs;
                elatus.elatio  = mundus_oculi_elatio(mundus, sequens,
                    altitudo, situs);
                inclinatio     = _lineam_parare(mundus->solum, c,
                    altitudo, &elatus, &scopus, &axis);
                libera         = mundus_oculi_distantia_libera(mundus,
                    sequens, altitudo, &elatus);
            }
            p = stereometria_subtrahere(scopus,
                stereometria_scalare(axis, libera));
        }
    }
    oculus->locus = p;
    oculus->gyrus = situs->gyrus;
    oculus->inclinatio   = _visum_attollere(inclinatio,
        situs->inclinatio);
    oculus->campus       = situs->campus;
    oculus->prope        = MUNDUS_OCULI_PROPE;
    oculus->illuminatum  = VERUM;
    oculus->lux          = statua_lux_mundi(MUNDUS_GYRUS,
        MUNDUS_INCLINATIO);
    redde VERUM;
}

b32
mundus_oculum_in_punctum (
           StereometriaVector  scopus,
    constans MundusOculiSitus* situs,
                 StatuaOculus* oculus)
{
    f32 inclinatio;

    si (!situs || !oculus || !(situs->distantia > 0.0f))
    {
        redde FALSUM;
    }
    inclinatio = situs->inclinatio;
    si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    si (inclinatio < -MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = -MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    memset(oculus, ZEPHYRUM, magnitudo(StatuaOculus));
    oculus->locus        = stereometria_subtrahere(scopus,
        stereometria_scalare(statua_oculi_axis(situs->gyrus,
            inclinatio), situs->distantia));
    oculus->gyrus        = situs->gyrus;
    oculus->inclinatio   = inclinatio;
    oculus->campus       = situs->campus;
    oculus->prope        = MUNDUS_OCULI_PROPE;
    oculus->illuminatum  = VERUM;
    oculus->lux          = statua_lux_mundi(MUNDUS_GYRUS,
        MUNDUS_INCLINATIO);
    redde VERUM;
}
