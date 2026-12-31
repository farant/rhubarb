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
                   b32 scandit;
                   i32 k;

    si (   !mundus || !mundus->corpora || !situs
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde 0.0f;
    }
    _lineam_parare(mundus->solum, &mundus->corpora[sequens], altitudo,
        situs, &scopus, &axis);
    scandit = mundus->corpora[sequens].scandit;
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
            /* scandens muro haeret: scopus ipse sub eo quod prominet
             * esse potest; linea ab aere proximo incipit */
            si (   scandit && !finis && !(libera > 0.0f)
                && d < MUNDUS_OCULI_SCANDENTIS)
            {
                perge;
            }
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
       StereometriaVector  scopus;
       StereometriaVector  axis;
       StereometriaVector  p;
                      f32  inclinatio;
                      f32  libera;
                      f32  d;
                      f32  superficies = 0.0f;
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
         * denuo ad scopum directus */
        d = situs->distantia < MUNDUS_OCULI_DISTANTIA_MINIMA
            ? situs->distantia : MUNDUS_OCULI_DISTANTIA_MINIMA;
        p = stereometria_subtrahere(scopus, stereometria_scalare(axis,
            d));
        si (_impeditum(mundus->solum, p, &superficies))
        {
            p.y = superficies + MUNDUS_OCULI_SUPRA_SOLUM;
        }
        planum = (f32)sqrt((f64)((p.x - scopus.x) * (p.x - scopus.x)
            + (p.z - scopus.z) * (p.z - scopus.z)));
        inclinatio = (f32)(atan2((f64)(p.y - scopus.y), (f64)planum)
            * 180.0 / (f64)STEREOMETRIA_PI);
        si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
        {
            inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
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
