/* mundus.c - corpora in solo (vide mundus.h) */

#include "mundus.h"
#include <math.h>

/* gradus in radiano uno (180 / pi) */
#define GRADUS_IN_RADIO     57.29577951308232
#define LONGITUDO_MINIMA    0.000001f
#define DIRECTIO_MINIMA     0.00001f
#define TEMPUS_MINIMUM      0.00001f

interior vacuum
_scansionem_purgare (
    MundusCorpus* c)
{
    c->scandit            = FALSUM;
    c->prosilire_vult     = FALSUM;
    c->prehensio_restat   = 0.0f;
    c->prosilitio_restat  = 0.0f;
    c->emersio_restat     = 0.0f;
}

i32
mundus_ictuum_summa (
    constans MundusCorpus* c)
{
    redde MUNDUS_ICTUS_COPIA + c->auctus.ictus;
}

vacuum
mundus_corpus_augere (
             MundusCorpus* c,
    constans MundusAuctus* auctus)
{
    si (auctus->ictus > c->auctus.ictus)
    {
        c->ictus_copia += (f32)(auctus->ictus - c->auctus.ictus);
    }
    c->auctus = *auctus;
    si (c->ictus_copia > (f32)mundus_ictuum_summa(c))
    {
        c->ictus_copia = (f32)mundus_ictuum_summa(c);
    }
}

b32
mundus_corpus_ponere (

    constans Mundus* m,
       MundusCorpus* c,
                f32  x,
                f32  z)
{
    f32 y = 0.0f;

    si (   !m || !c || !m->solum
        || !mundus_solum_stare(m->solum, x, z, c->radius)
        || !mundus_solum_altitudo(m->solum, x, z, &y))
    {
        redde FALSUM;
    }
    c->x                 = x;
    c->z                 = z;
    c->y                 = y;
    c->movetur           = FALSUM;
    c->celeritas         = 0.0f;
    c->salire_vult       = FALSUM;
    c->icere_vult        = FALSUM;
    c->ictus_copia       = (f32)mundus_ictuum_summa(c);
    c->ictus_restat      = 0.0f;
    c->ictus_quies       = 0.0f;
    c->in_aere           = FALSUM;
    c->celeritas_y       = 0.0f;
    c->tempus_aeris      = 0.0f;
    c->saltus_aeris      = ZEPHYRUM;
    c->descensus_restat  = 0.0f;
    c->tempus_status     = 0.0f;
    c->status            = MUNDUS_STATUS_QUIES;
    c->status_prior      = MUNDUS_STATUS_QUIES;
    c->tempus_motus      = 0.0f;
    c->tempus_quietis    = 0.0f;
    c->transitus_restat  = 0.0f;
    c->tempus_prius      = 0.0f;
    c->fertur            = FALSUM;
    _scansionem_purgare(c);
    redde VERUM;
}

/* angulum in [0, 360) cogere */
interior f32
_angulum_cogere (
    f32 angulus)
{
    angulus = angulus - 360.0f * (f32)floor((f64)(angulus / 360.0f));
    redde angulus >= 360.0f ? 0.0f : angulus;
}

/* faciem ad metam vertere, via breviore, non ultra 'maximum' gradus */
interior f32
_faciem_vertere (
    f32 facies,
    f32 meta,
    f32 maximum)
{
    f32 differentia = _angulum_cogere(meta - facies);

    si (differentia > 180.0f)
    {
        differentia -= 360.0f;
    }
    si (differentia > maximum)
    {
        differentia = maximum;
    }
    si (differentia < -maximum)
    {
        differentia = -maximum;
    }
    redde _angulum_cogere(facies + differentia);
}

/* statum motus gradu peracto scribere: tempora cyclorum et
 * transitus (mutatio 'status' eum incipit) */
interior vacuum
_statum_scribere (
    MundusCorpus* c,
             s32  status,
             f32  dt)
{
    b32 motum = status != MUNDUS_STATUS_QUIES;

    si (status != c->status)
    {
        c->tempus_prius      = c->status >= MUNDUS_STATUS_SALIT
            ? c->tempus_status
            : c->movetur ? c->tempus_motus : c->tempus_quietis;
        c->status_prior      = c->status;
        c->transitus_restat  = MUNDUS_TRANSITUS;
        c->tempus_status     = 0.0f;
    }
    alioquin
    {
        c->transitus_restat  -= dt;
        si (!(c->transitus_restat > 0.0f))
        {
            c->transitus_restat = 0.0f;
        }
        c->tempus_status += dt;
    }
    c->status   = status;
    c->movetur  = motum;
    si (   !motum || (status >= MUNDUS_STATUS_SALIT && !c->intendit
        && !c->currere_vult && !(c->celeritas > MUNDUS_CELERITAS)))
    {
        c->celeritas = 0.0f;
    }
    c->tempus_motus    = motum ? c->tempus_motus + dt : 0.0f;
    c->tempus_quietis  = motum ? 0.0f : c->tempus_quietis + dt;
}

vacuum
mundus_corpus_ferre (
    MundusCorpus* c,
             f32  x,
             f32  y,
             f32  z,
             f32  facies,
             s32  status,
             f32  dt)
{
    si (!c)
    {
        redde;
    }
    c->fertur            = VERUM;
    _scansionem_purgare(c);
    c->x                 = x;
    c->y                 = y;
    c->z                 = z;
    c->facies            = _angulum_cogere(facies);
    c->in_aere           = VERUM;
    c->celeritas_y       = 0.0f;
    c->celeritas         = 0.0f;
    c->salire_vult       = FALSUM;
    c->icere_vult        = FALSUM;
    c->ictus_restat      = 0.0f;
    c->descensus_restat  = 0.0f;
    c->tempus_aeris      += dt > 0.0f ? dt : 0.0f;
    _statum_scribere(c, status, dt > 0.0f ? dt : 0.0f);
}

vacuum
mundus_corpus_dimittere (
    MundusCorpus* c)
{
    si (c)
    {
        c->fertur = FALSUM;
    }
}

/* particulas motus secundum directionem temptare (tota, deinde x
 * solum, deinde z solum). *impeditum VERUM fit si qua particula tota
 * ire non potuit. Redde: VERUM si corpus locum mutavit */
/* ab loco corporis ad (x, z) ire licet? In solo: regula gradus
 * (mundus_solum_licet). In aere: locus patet, aut corpus iam in loco
 * non patenti est et centrum novi gressibile (exire licet) */
interior b32
_ire_licet (
     constans MundusSolum* solum,
    constans MundusCorpus* c,
                      f32  x,
                      f32  z)
{
    f32 y;

    b32 tangit = FALSUM;

    si (!c->in_aere)
    {
        si (mundus_solum_licet(solum, c->x, c->z, x, z, c->radius))
        {
            redde VERUM;
        }
        /* natans, aut in aquam intrans: regula natandi */
        redde mundus_solum_natandi(solum, x, z, c->radius, &tangit)
            && (   tangit
                || mundus_solum_aqua(solum, c->x, c->z, NIHIL, NIHIL));
    }
    si (mundus_solum_patet(solum, x, z, c->radius, c->y))
    {
        redde VERUM;
    }
    redde !mundus_solum_patet(solum, c->x, c->z, c->radius, c->y)
        && mundus_solum_altitudo(solum, x, z, &y)
        && y <= c->y + MUNDUS_ASCENSUS_MAXIMUS;
}

/* de margine: particula quae in solo ire non potest, sed in aere
 * patet (vestigium super solum humilius pendet). Dum centrum in solo
 * suo manet corpus statim iterum descendit; centro ultra marginem
 * moto cadit */
interior b32
_cadere_licet (
     constans MundusSolum* solum,
    constans MundusCorpus* c,
                      f32  x,
                      f32  z)
{
    redde !c->in_aere
        && mundus_solum_patet(solum, x, z, c->radius, c->y);
}

interior b32
_particulas_ire (
    constans MundusSolum* solum,
            MundusCorpus* c,
                     f32  directio_x,
                     f32  directio_z,
                     f32  restat,
                     b32* impeditum)
{
    f32 passus;
    b32 motum = FALSUM;

    dum (restat > LONGITUDO_MINIMA)
    {
        passus = restat < MUNDUS_PASSUS ? restat : MUNDUS_PASSUS;
        si (_ire_licet(solum, c, c->x + directio_x * passus,
                c->z + directio_z * passus))
        {
            c->x += directio_x * passus;
            c->z += directio_z * passus;
        }
        alioquin si (_cadere_licet(solum, c,
                         c->x + directio_x * passus,
                         c->z + directio_z * passus))
        {
            c->x        += directio_x * passus;
            c->z        += directio_z * passus;
            c->in_aere  = VERUM;
        }
        alioquin si (   directio_x != 0.0f
                     && _ire_licet(solum, c,
                            c->x + directio_x * passus, c->z))
        {
            c->x        += directio_x * passus;
            *impeditum  = VERUM;
        }
        alioquin si (   directio_z != 0.0f
                     && _ire_licet(solum, c, c->x,
                            c->z + directio_z * passus))
        {
            c->z        += directio_z * passus;
            *impeditum  = VERUM;
        }
        alioquin
        {
            *impeditum = VERUM;
            frange;
        }
        motum   = VERUM;
        restat  -= passus;
    }
    redde motum;
}

/* altitudo in quam corpus descendit sub (x, z): solum gressibile,
 * aut summum cellae solidae (saxum) */
interior b32
_solum_sub (
    constans MundusSolum* solum,
                     f32  x,
                     f32  z,
                     f32* y)
{
    f32 superficies;
    f32 fundus;

    si (mundus_solum_altitudo(solum, x, z, y))
    {
        redde VERUM;
    }
    si (mundus_solum_aqua(solum, x, z, &superficies, &fundus))
    {
        /* natans: pedes sub superficie, aut in fundo */
        *y = superficies - MUNDUS_NATANDI_PROFUNDUM;
        si (*y < fundus)
        {
            *y = fundus;
        }
        redde VERUM;
    }
    redde mundus_solum_genus(solum, x, z) == MUNDUS_SOLUM_SOLIDUM
        && mundus_solum_summum(solum, x, z, y);
}

/* aqua sub corpore quod non in aere est: 0 nulla, I vadat, II natat */
interior s32
_aqua (
     constans MundusSolum* solum,
    constans MundusCorpus* c)
{
    si (c->in_aere || !solum || !solum->fundi)
    {
        redde ZEPHYRUM;
    }
    si (mundus_solum_aqua(solum, c->x, c->z, NIHIL, NIHIL))
    {
        redde II;
    }
    redde c->y < solum->aquae_altitudo - MUNDUS_VADI_LIMEN
        ? I : ZEPHYRUM;
}

/* saltus petitus: in solo primus, in aere alter (si restat) */
interior vacuum
_saltum_incipere (
    MundusCorpus* c,
             b32  natat)
{
    f32 celeritas = MUNDUS_SALTUS_CELERITAS;

    si (!c->salire_vult)
    {
        redde;
    }
    c->salire_vult = FALSUM;
    si (c->in_aere)
    {
        si (c->saltus_aeris >= (s32)(MUNDUS_SALTUS_AERIS
            + c->auctus.saltus_aeris))
        {
            redde;
        }
        c->saltus_aeris++;
    }
    si (c->auctus.saltus > 0.0f)
    {
        /* altitudo quadratum celeritatis sequitur */
        celeritas *= (f32)sqrt((f64)(1.0f + c->auctus.saltus));
    }
    c->celeritas_y       = natat && !c->in_aere
        ? MUNDUS_SALTUS_AQUAE : celeritas;
    c->in_aere           = VERUM;
    c->descensus_restat  = 0.0f;
}

/* corpus in aere: curva exacta; solum sub centro tactum = descensus.
 * Redde: VERUM si descendit */
interior b32
_aerem_gradi (
    constans MundusSolum* solum,
            MundusCorpus* c,
                     f32  dt)
{
    f32 y = c->y;

    si (c->saltum_dimisit && c->celeritas_y > MUNDUS_SALTUS_BREVIS)
    {
        c->celeritas_y = MUNDUS_SALTUS_BREVIS;
    }
    c->y            += c->celeritas_y * dt
        - 0.5f * MUNDUS_GRAVITAS * dt * dt;
    c->celeritas_y   -= MUNDUS_GRAVITAS * dt;
    c->tempus_aeris  += dt;
    si (_solum_sub(solum, c->x, c->z, &y) && c->y <= y)
    {
        si (c->tempus_aeris > MUNDUS_CASUS_BREVIS)
        {
            c->descensus_restat = MUNDUS_DESCENSUS;
        }
        c->y             = y;
        c->in_aere       = FALSUM;
        c->celeritas_y   = 0.0f;
        c->tempus_aeris  = 0.0f;
        c->saltus_aeris  = ZEPHYRUM;
        redde VERUM;
    }
    redde FALSUM;
}

/* directio faciei; pars minima nulla fit (sinus anguli recti non
 * exacte nullus: corpus recta in parietem currens ne labatur) */
interior vacuum
_directio_faciei (
    f32  facies,
    f32* directio_x,
    f32* directio_z)
{
    f32 radii = facies / (f32)GRADUS_IN_RADIO;

    *directio_x = (f32)sin((f64)radii);
    *directio_z = (f32)cos((f64)radii);
    si (*directio_x < DIRECTIO_MINIMA && *directio_x > -DIRECTIO_MINIMA)
    {
        *directio_x = 0.0f;
    }
    si (*directio_z < DIRECTIO_MINIMA && *directio_z > -DIRECTIO_MINIMA)
    {
        *directio_z = 0.0f;
    }
}

interior f32
_celeritas_cursus (
    constans MundusCorpus* c)
{
    redde MUNDUS_CELERITAS_CURSUS * (1.0f + c->auctus.cursus);
}

/* ictus: copia reficitur; petitio ictum incipit si ictus integer
 * paratus est; ictus currens corpus secundum faciem fert, sine
 * gravitate. Redde: secundae gradus quas ictus consumpsit */
interior f32
_ictum_gradi (
    constans MundusSolum* solum,
            MundusCorpus* c,
                     f32  dt)
{
    f32 directio_x;
    f32 directio_z;
    f32 tempus;
    f32 y;
    f32 iter_x;
    f32 iter_z;
    f32 iter;
    b32 impeditum = FALSUM;

    si (c->ictus_quies < MUNDUS_ICTUS_MORA)
    {
        c->ictus_quies += dt;
    }
    alioquin si (c->ictus_copia < (f32)mundus_ictuum_summa(c))
    {
        /* otium: refectio celerior */
        c->ictus_copia += dt / (c->ictus_quies < MUNDUS_ICTUS_OTIUM
            ? MUNDUS_ICTUS_REFECTIO : MUNDUS_ICTUS_REFECTIO_OTII);
        si (c->ictus_quies < MUNDUS_ICTUS_OTIUM)
        {
            c->ictus_quies += dt;
        }
        si (c->ictus_copia > (f32)mundus_ictuum_summa(c))
        {
            c->ictus_copia = (f32)mundus_ictuum_summa(c);
        }
    }
    si (c->icere_vult)
    {
        c->icere_vult = FALSUM;
        si (   !(c->ictus_restat > 0.0f) && c->ictus_copia >= 1.0f
            && _aqua(solum, c) != II)
        {
            c->ictus_copia       -= 1.0f;
            c->ictus_restat      = MUNDUS_ICTUS_TEMPUS;
            c->ictus_quies       = 0.0f;
            c->celeritas_y       = 0.0f;
            c->descensus_restat  = 0.0f;
        }
    }
    si (!(c->ictus_restat > 0.0f))
    {
        redde 0.0f;
    }
    tempus = dt < c->ictus_restat ? dt : c->ictus_restat;
    _directio_faciei(c->facies, &directio_x, &directio_z);
    c->celeritas  = MUNDUS_ICTUS_CELERITAS;
    iter_x        = c->x;
    iter_z        = c->z;
    iter          = MUNDUS_ICTUS_CELERITAS * tempus;
    (vacuum)_particulas_ire(solum, c, directio_x, directio_z, iter,
        &impeditum);
    iter_x = c->x - iter_x;
    iter_z = c->z - iter_z;
    /* obstaculum strictum (labitur) ictum non finit; sistens finit */
    impeditum = impeditum
        && iter_x * iter_x + iter_z * iter_z < 0.25f * iter * iter;
    c->ictus_restat -= tempus;
    si (c->in_aere)
    {
        c->tempus_aeris += tempus;
    }
    si (_solum_sub(solum, c->x, c->z, &y))
    {
        si (c->in_aere)
        {
            /* planum fertur: solum surgens sub pedibus = descensus */
            si (c->y <= y)
            {
                c->y             = y;
                c->in_aere       = FALSUM;
                c->tempus_aeris  = 0.0f;
                c->saltus_aeris  = ZEPHYRUM;
            }
        }
        alioquin si (mundus_solum_genus(solum, c->x, c->z)
                     != MUNDUS_SOLUM_SOLIDUM)
        {
            c->y = y;
        }
    }
    si (   impeditum || _aqua(solum, c) == II
        || !(c->ictus_restat > TEMPUS_MINIMUM))
    {
        c->ictus_restat  = 0.0f;
        c->celeritas     = c->currere_vult ? _celeritas_cursus(c)
            : MUNDUS_CELERITAS;
    }
    redde tempus;
}

/* murum dimittere: corpus in aere manet et cadit */
interior vacuum
_murum_dimittere (
    MundusCorpus* c)
{
    _scansionem_purgare(c);
    c->in_aere       = VERUM;
    c->celeritas_y   = 0.0f;
    c->celeritas     = 0.0f;
    c->tempus_aeris  = 0.0f;
}

/* quantum inter corpus scandens et cellam muri proximam manet */
#define SCANSIO_SPATIUM 0.3f

/* quantum infra limitem manuum murus inclinatus desinere potest ut
 * corpus tamen emergat */
#define SCANSIO_FINIS   1.0f

/* PREHENSIO: corpus in aere, non surgens, bulla tenta, versus murum
 * intendens. Redde: VERUM si murum prehendit */
interior b32
_prehendere (
    constans MundusSolum* solum,
            MundusCorpus* c)
{
    MundusMurus murus;

    si (   !c->scandere_potest || !c->in_aere || c->saltum_dimisit
        || c->celeritas_y > 0.0f
        || !c->intendit || c->ictus_restat > 0.0f
        || !mundus_solum_murus(solum, c->x, c->z, c->radius, c->y,
               c->intentum_x, c->intentum_z, &murus))
    {
        redde FALSUM;
    }
    c->scandit            = VERUM;
    c->muri_x             = murus.normalis_x;
    c->muri_z             = murus.normalis_z;
    c->muri_summum        = murus.summum;
    c->prehensio_restat   = MUNDUS_PREHENSIO;
    c->prosilitio_restat  = 0.0f;
    c->emersio_restat     = 0.0f;
    c->prosilire_vult     = FALSUM;
    c->salire_vult        = FALSUM;
    c->celeritas_y        = 0.0f;
    c->celeritas          = 0.0f;
    c->saltus_aeris       = ZEPHYRUM;
    c->descensus_restat   = 0.0f;
    c->facies = _angulum_cogere((f32)(atan2((f64)-murus.normalis_x,
        (f64)-murus.normalis_z) * GRADUS_IN_RADIO));
    redde VERUM;
}

/* EMERSIO incipere: locus in crepidine ultra murum ubi corpus stare
 * potest. Redde: FALSUM si nullus */
interior b32
_emergere (
    constans MundusSolum* solum,
            MundusCorpus* c)
{
    f32 distantia;
    f32 x;
    f32 z;
    f32 y;

    per (distantia = c->radius + 0.25f;
        distantia <= c->radius + 1.5f; distantia += 0.125f)
    {
        x = c->x - c->muri_x * distantia;
        z = c->z - c->muri_z * distantia;
        si (   mundus_solum_stare(solum, x, z, c->radius)
            && mundus_solum_altitudo(solum, x, z, &y)
            && y > c->y && y <= c->y + MUNDUS_MANUS + 0.5f)
        {
            c->emersio_restat        = MUNDUS_EMERSIO;
            c->emersio_ab[ZEPHYRUM]  = c->x;
            c->emersio_ab[I]         = c->y;
            c->emersio_ab[II]        = c->z;
            c->emersio_ad[ZEPHYRUM]  = x;
            c->emersio_ad[I]         = y;
            c->emersio_ad[II]        = z;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* corpus quod murum tenet promovere. Redde: status */
interior s32
_scandere (
    constans MundusSolum* solum,
            MundusCorpus* c,
                     f32  dt)
{
    MundusMurus murus;
            f32 sursum  = 0.0f;
            f32 latus   = 0.0f;
            f32 dextra_x;
            f32 dextra_z;
            f32 motus_y = 0.0f;
            f32 limes;
            f32 humus;
            s32 status  = MUNDUS_STATUS_PENDET;

    c->salire_vult  = FALSUM;
    c->icere_vult   = FALSUM;
    (vacuum)_ictum_gradi(solum, c, dt);
    si (c->emersio_restat > 0.0f)
    {
        /* pars prior (tres quintae): sursum; posterior: intro */
        f32 pars;

        c->emersio_restat  -= dt;
        pars               = 1.0f - c->emersio_restat / MUNDUS_EMERSIO;
        si (!(pars < 1.0f))
        {
            c->x = c->emersio_ad[ZEPHYRUM];
            c->y = c->emersio_ad[I];
            c->z = c->emersio_ad[II];
            _scansionem_purgare(c);
            c->in_aere       = FALSUM;
            c->celeritas_y   = 0.0f;
            c->tempus_aeris  = 0.0f;
            redde MUNDUS_STATUS_QUIES;
        }
        si (pars < 0.6f)
        {
            c->y = c->emersio_ab[I] + (c->emersio_ad[I]
                - c->emersio_ab[I]) * (pars / 0.6f);
        }
        alioquin
        {
            f32 intro = (pars - 0.6f) / 0.4f;

            c->y = c->emersio_ad[I];
            c->x = c->emersio_ab[ZEPHYRUM] + (c->emersio_ad[ZEPHYRUM]
                - c->emersio_ab[ZEPHYRUM]) * intro;
            c->z = c->emersio_ab[II] + (c->emersio_ad[II]
                - c->emersio_ab[II]) * intro;
        }
        redde MUNDUS_STATUS_EMERGIT;
    }
    si (   c->saltum_dimisit
        || !mundus_solum_murus(solum, c->x, c->z, c->radius, c->y,
               -c->muri_x, -c->muri_z, &murus))
    {
        /* murus inclinatus sub summo desinit (cellae eius ultimae
         * corpus non satis superant): manus iam prope marginem
         * sunt - in crepidinem emergit, si locus est */
        si (   !c->saltum_dimisit && c->prehensio_restat <= 0.0f
            && c->y >= c->muri_summum - MUNDUS_MANUS
                - SCANSIO_FINIS
            && _emergere(solum, c))
        {
            c->prosilitio_restat = 0.0f;
            redde MUNDUS_STATUS_EMERGIT;
        }
        _murum_dimittere(c);
        redde MUNDUS_STATUS_CADIT;
    }
    c->muri_x       = murus.normalis_x;
    c->muri_z       = murus.normalis_z;
    c->muri_summum  = murus.summum;
    c->facies = _angulum_cogere((f32)(atan2((f64)-murus.normalis_x,
        (f64)-murus.normalis_z) * GRADUS_IN_RADIO));
    c->celeritas_y  = 0.0f;
    c->celeritas    = 0.0f;
    /* murus inclinatus a corpore ascendente recedit: corpus eum
     * sequitur, ne manus murum amittant */
    si (murus.distantia > c->radius + SCANSIO_SPATIUM)
    {
        f32 accessus = murus.distantia - c->radius - SCANSIO_SPATIUM;
        f32 x;
        f32 z;

        si (accessus > MUNDUS_SCANSIO_CELERITAS * dt)
        {
            accessus = MUNDUS_SCANSIO_CELERITAS * dt;
        }
        x = c->x - c->muri_x * accessus;
        z = c->z - c->muri_z * accessus;
        si (mundus_solum_patet(solum, x, z, c->radius, c->y))
        {
            c->x = x;
            c->z = z;
        }
    }
    si (c->prehensio_restat > 0.0f)
    {
        c->prehensio_restat  -= dt;
        c->prosilire_vult    = FALSUM;
        redde MUNDUS_STATUS_PREHENDIT;
    }
    /* dextra corporis muro obversi: facies XC gradibus aucta */
    dextra_x = -c->muri_z;
    dextra_z = c->muri_x;
    si (c->intendit)
    {
        f32 longitudo = (f32)sqrt((f64)(c->intentum_x * c->intentum_x
            + c->intentum_z * c->intentum_z));

        si (longitudo > LONGITUDO_MINIMA)
        {
            sursum = -(c->intentum_x * c->muri_x
                + c->intentum_z * c->muri_z) / longitudo;
            latus = (c->intentum_x * dextra_x
                + c->intentum_z * dextra_z) / longitudo;
        }
    }
    si (c->prosilire_vult)
    {
        c->prosilire_vult = FALSUM;
        si (!(c->prosilitio_restat > 0.0f))
        {
            c->prosilitio_restat = MUNDUS_PROSILITIO_TEMPUS;
        }
    }
    limes = c->muri_summum - MUNDUS_MANUS;
    si (c->prosilitio_restat > 0.0f)
    {
        f32 tempus = dt < c->prosilitio_restat ? dt
            : c->prosilitio_restat;

        c->prosilitio_restat  -= tempus;
        motus_y  = MUNDUS_PROSILITIO / MUNDUS_PROSILITIO_TEMPUS
            * tempus;
        sursum = 1.0f;
        status = MUNDUS_STATUS_PROSILIT;
    }
    alioquin si (   (sursum > 0.3f || sursum < -0.3f)
                 && (sursum >= latus || sursum <= -latus)
                 && (sursum >= -latus || sursum <= latus))
    {
        motus_y  = (sursum > 0.0f ? MUNDUS_SCANSIO_CELERITAS
            : -MUNDUS_SCANSIO_CELERITAS) * dt;
        status   = MUNDUS_STATUS_SCANDIT;
    }
    alioquin si (latus > 0.3f || latus < -0.3f)
    {
        f32 gressus = (latus > 0.0f ? MUNDUS_SCANSIO_LATERIS
            : -MUNDUS_SCANSIO_LATERIS) * dt;
        f32 x = c->x + dextra_x * gressus;
        f32 z = c->z + dextra_z * gressus;

        si (   mundus_solum_patet(solum, x, z, c->radius, c->y)
            && mundus_solum_murus(solum, x, z, c->radius, c->y,
                   -c->muri_x, -c->muri_z, &murus))
        {
            c->x          = x;
            c->z          = z;
            c->celeritas  = MUNDUS_SCANSIO_LATERIS;
            status = latus > 0.0f ? MUNDUS_STATUS_REPIT_DEXTRA
                : MUNDUS_STATUS_REPIT_SINISTRA;
        }
    }
    si (motus_y > 0.0f)
    {
        si (c->y + motus_y >= limes)
        {
            /* manus in margine: in crepidinem, si locus est */
            c->y = c->y > limes ? c->y : limes;
            si (_emergere(solum, c))
            {
                c->prosilitio_restat = 0.0f;
                redde MUNDUS_STATUS_EMERGIT;
            }
            si (status == MUNDUS_STATUS_SCANDIT)
            {
                status = MUNDUS_STATUS_PENDET;
            }
        }
        alioquin
        {
            c->y            += motus_y;
            c->celeritas_y  = motus_y / dt;
        }
    }
    alioquin si (motus_y < 0.0f)
    {
        c->y            += motus_y;
        c->celeritas_y  = motus_y / dt;
        si (_solum_sub(solum, c->x, c->z, &humus) && c->y <= humus)
        {
            /* pedes in solo: stat */
            c->y = humus;
            _scansionem_purgare(c);
            c->in_aere       = FALSUM;
            c->celeritas_y   = 0.0f;
            c->tempus_aeris  = 0.0f;
            redde MUNDUS_STATUS_QUIES;
        }
    }
    redde status;
}

/* status gradu peracto */
interior s32
_status_eligere (

    constans MundusCorpus* c,
                      b32  motum,
                      b32  natat)
{
    si (c->in_aere)
    {
        si (   c->saltus_aeris > ZEPHYRUM
            && (   c->status != MUNDUS_STATUS_VOLVIT
                || c->tempus_status < MUNDUS_VOLUTIO)
            && (   c->celeritas_y > 0.0f
                || c->status == MUNDUS_STATUS_VOLVIT))
        {
            redde MUNDUS_STATUS_VOLVIT;
        }
        si (c->celeritas_y > 0.0f)
        {
            redde MUNDUS_STATUS_SALIT;
        }
        si (   c->tempus_aeris > MUNDUS_CASUS_BREVIS
            || c->status == MUNDUS_STATUS_SALIT
            || c->status == MUNDUS_STATUS_VOLVIT)
        {
            redde MUNDUS_STATUS_CADIT;
        }
        /* casus brevis: status soli manet */
    }
    alioquin si (natat)
    {
        redde motum ? MUNDUS_STATUS_NATAT : MUNDUS_STATUS_FLUITAT;
    }
    alioquin si (c->descensus_restat > 0.0f)
    {
        redde MUNDUS_STATUS_DESCENDIT;
    }
    redde !motum ? MUNDUS_STATUS_QUIES
        : c->celeritas > MUNDUS_CURSUS_LIMEN ? MUNDUS_STATUS_CURRIT
        : MUNDUS_STATUS_AMBULAT;
}

/* corpus unum promovere */
interior vacuum
_corpus_gradi (
    constans MundusSolum* solum,
            MundusCorpus* c,
                     f32  dt)
{
    f32 longitudo;
    f32 directio_x = 0.0f;
    f32 directio_z = 0.0f;
    f32 y;
    f32 ictus;
    b32 habet;
    b32 cursus;
    b32 impeditum  = FALSUM;
    b32 motum      = FALSUM;
    s32 aqua;

    si (c->fertur)
    {
        /* ab extra fertur: mundus_corpus_ferre omnia scribit */
        redde;
    }
    longitudo = c->intendit
        ? (f32)sqrt((f64)(c->intentum_x * c->intentum_x
              + c->intentum_z * c->intentum_z))
        : 0.0f;
    habet = longitudo > LONGITUDO_MINIMA;
    si (!(dt > 0.0f))
    {
        _statum_scribere(c, c->in_aere ? c->status
            : MUNDUS_STATUS_QUIES, dt);
        redde;
    }
    si (c->scandit)
    {
        _statum_scribere(c, _scandere(solum, c, dt), dt);
        redde;
    }
    /* ictus gradum totum aut partem eius consumit; reliquum more
     * solito agitur */
    ictus = _ictum_gradi(solum, c, dt);
    si (   ictus > 0.0f
        && (c->ictus_restat > 0.0f || dt - ictus < TEMPUS_MINIMUM))
    {
        _statum_scribere(c, MUNDUS_STATUS_ICIT, dt);
        redde;
    }
    dt    -= ictus;
    aqua  = _aqua(solum, c);
    /* cursus: petitus, aut impetus eius nondum consumptus */
    cursus = aqua != II
        && (c->currere_vult || c->celeritas > MUNDUS_CELERITAS);
    si (c->spectat && cursus && !habet)
    {
        /* facies alio spectat: impetus sine intento nullus est */
        cursus        = FALSUM;
        c->celeritas  = MUNDUS_CELERITAS;
    }
    _saltum_incipere(c, aqua == II);
    si (c->descensus_restat > 0.0f)
    {
        c->descensus_restat -= dt;
    }
    si (habet)
    {
        directio_x = c->intentum_x / longitudo;
        directio_z = c->intentum_z / longitudo;
    }
    si (c->spectat && aqua != II)
    {
        c->facies = _faciem_vertere(c->facies, c->spectandum,
            MUNDUS_VERSURA * dt);
    }
    alioquin si (habet)
    {
        c->facies   = _faciem_vertere(c->facies,
            (f32)(atan2((f64)directio_x, (f64)directio_z)
                * GRADUS_IN_RADIO),
            (cursus ? MUNDUS_VERSURA_CURSUS
                : aqua == II ? MUNDUS_VERSURA_NATANDI
                : MUNDUS_VERSURA) * dt);
    }
    si (habet || cursus)
    {
        si (!cursus)
        {
            c->celeritas = aqua == II ? MUNDUS_CELERITAS_NATANDI
                : aqua == I ? MUNDUS_CELERITAS_VADI
                : MUNDUS_CELERITAS;
        }
        alioquin
        {
            /* secundum faciem, non secundum intentum, nisi alio
             * spectat */
            si (!c->spectat)
            {
                _directio_faciei(c->facies, &directio_x, &directio_z);
            }
            si (c->currere_vult)
            {
                si (c->celeritas < MUNDUS_CELERITAS)
                {
                    c->celeritas = MUNDUS_CELERITAS;
                }
                c->celeritas += MUNDUS_CURSUS_ACCELERATIO
                    * (1.0f + c->auctus.cursus) * dt;
                si (c->celeritas > _celeritas_cursus(c))
                {
                    c->celeritas = _celeritas_cursus(c);
                }
                si (   aqua == I
                    && c->celeritas > MUNDUS_CELERITAS_CURSUS_VADI)
                {
                    c->celeritas = MUNDUS_CELERITAS_CURSUS_VADI;
                }
            }
            alioquin
            {
                c->celeritas -= MUNDUS_CURSUS_RETARDATIO
                    * (1.0f + c->auctus.cursus) * dt;
                si (c->celeritas < MUNDUS_CELERITAS)
                {
                    c->celeritas = MUNDUS_CELERITAS;
                }
            }
        }
        motum = _particulas_ire(solum, c, directio_x, directio_z,
            c->celeritas * dt, &impeditum);
        si (cursus && impeditum)
        {
            c->celeritas = MUNDUS_CELERITAS;
        }
    }
    si (c->in_aere)
    {
        (vacuum)_aerem_gradi(solum, c, dt);
    }
    alioquin si (   _solum_sub(solum, c->x, c->z, &y)
                 && mundus_solum_genus(solum, c->x, c->z)
                 != MUNDUS_SOLUM_SOLIDUM)
    {
        c->y = y;
    }
    c->prosilire_vult = FALSUM;
    si (_prehendere(solum, c))
    {
        _statum_scribere(c, MUNDUS_STATUS_PREHENDIT, dt);
        redde;
    }
    aqua = _aqua(solum, c);
    si (aqua == II)
    {
        /* in aquam descensus cyclum descensus non habet */
        c->descensus_restat = 0.0f;
    }
    _statum_scribere(c, _status_eligere(c, motum, aqua == II), dt);
}

vacuum
mundus_gradi (
    Mundus* m,
       f32  dt)
{
    i32 k;

    si (!m || !m->solum || !m->corpora)
    {
        redde;
    }
    si (!(dt > 0.0f))
    {
        dt = 0.0f;
    }
    si (dt > MUNDUS_GRADUS_MAXIMUS)
    {
        dt = MUNDUS_GRADUS_MAXIMUS;
    }
    per (k = ZEPHYRUM; k < m->corporum; k++)
    {
        MundusCorpus* c = &m->corpora[k];

        si (m->solum->tegmina)
        {
            MundusSolum solum = mundus_solum_corporis(m->solum, c->y,
                !c->in_aere ? MUNDUS_ASCENSUS_MAXIMUS
                : c->celeritas_y > 0.0f ? 0.0f : MUNDUS_TEGMINIS_LIMEN);

            _corpus_gradi(&solum, c, dt);
        }
        alioquin
        {
            _corpus_gradi(m->solum, c, dt);
        }
    }
}
