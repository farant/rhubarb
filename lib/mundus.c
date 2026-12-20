/* mundus.c - corpora in solo (vide mundus.h) */

#include "mundus.h"
#include <math.h>

/* gradus in radiano uno (180 / pi) */
#define GRADUS_IN_RADIO     57.29577951308232
#define LONGITUDO_MINIMA    0.000001f
#define DIRECTIO_MINIMA     0.00001f
#define TEMPUS_MINIMUM      0.00001f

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
    c->ictus_copia       = (f32)MUNDUS_ICTUS_COPIA;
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
    si (!c->salire_vult)
    {
        redde;
    }
    c->salire_vult = FALSUM;
    si (c->in_aere)
    {
        si (c->saltus_aeris >= MUNDUS_SALTUS_AERIS)
        {
            redde;
        }
        c->saltus_aeris++;
    }
    c->celeritas_y       = natat && !c->in_aere
        ? MUNDUS_SALTUS_AQUAE : MUNDUS_SALTUS_CELERITAS;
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
    alioquin si (c->ictus_copia < (f32)MUNDUS_ICTUS_COPIA)
    {
        /* otium: refectio celerior */
        c->ictus_copia += dt / (c->ictus_quies < MUNDUS_ICTUS_OTIUM
            ? MUNDUS_ICTUS_REFECTIO : MUNDUS_ICTUS_REFECTIO_OTII);
        si (c->ictus_quies < MUNDUS_ICTUS_OTIUM)
        {
            c->ictus_quies += dt;
        }
        si (c->ictus_copia > (f32)MUNDUS_ICTUS_COPIA)
        {
            c->ictus_copia = (f32)MUNDUS_ICTUS_COPIA;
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
        c->celeritas     = c->currere_vult ? MUNDUS_CELERITAS_CURSUS
            : MUNDUS_CELERITAS;
    }
    redde tempus;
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
    _saltum_incipere(c, aqua == II);
    si (c->descensus_restat > 0.0f)
    {
        c->descensus_restat -= dt;
    }
    si (habet)
    {
        directio_x = c->intentum_x / longitudo;
        directio_z = c->intentum_z / longitudo;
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
            /* secundum faciem, non secundum intentum */
            _directio_faciei(c->facies, &directio_x, &directio_z);
            si (c->currere_vult)
            {
                si (c->celeritas < MUNDUS_CELERITAS)
                {
                    c->celeritas = MUNDUS_CELERITAS;
                }
                c->celeritas += MUNDUS_CURSUS_ACCELERATIO * dt;
                si (c->celeritas > MUNDUS_CELERITAS_CURSUS)
                {
                    c->celeritas = MUNDUS_CELERITAS_CURSUS;
                }
                si (   aqua == I
                    && c->celeritas > MUNDUS_CELERITAS_CURSUS_VADI)
                {
                    c->celeritas = MUNDUS_CELERITAS_CURSUS_VADI;
                }
            }
            alioquin
            {
                c->celeritas -= MUNDUS_CURSUS_RETARDATIO * dt;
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
        _corpus_gradi(m->solum, &m->corpora[k], dt);
    }
}
