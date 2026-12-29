/* vehiculum.c - motus vehiculi ludicri; caput include/vehiculum.h
 *
 * Fluitantia stricta (vide caput): nullae functiones math.h praeter
 * radicem.
 */

#include "vehiculum.h"
#include "mathematica.h"

#include <math.h>
#include <string.h>

#define PI_VEHICULI     3.14159265f
#define ELATERIS_CURSUS 0.35f   /* compressio summa */
#define PRONUM_SUMMUM   0.9f
#define CLIVUS_MINIMUS  0.35f   /* normalis y infra quam murus est */
#define CONTORSIO_QUIES 1.5f    /* deinde immune */
#define CELERITAS_CLAVI 5.0f    /* ex qua clavus totus valet */

interior f32
_radix (
    f32 x)
{
    redde x > 0.0f ? (f32)sqrt((f64)x) : 0.0f;
}

interior f32
_abs (
    f32 x)
{
    redde x < 0.0f ? -x : x;
}

interior f32
_inter (
    f32 x,
    f32 minimum,
    f32 maximum)
{
    redde x < minimum ? minimum : x > maximum ? maximum : x;
}

/* ad @finem, summum @gradus */
interior f32
_ad (
    f32 x,
    f32 finis,
    f32 gradus)
{
    redde x < finis ? (x + gradus > finis ? finis : x + gradus)
        : (x - gradus < finis ? finis : x - gradus);
}

interior f32
_angulum_reducere (
    f32 a)
{
    dum (a > PI_VEHICULI)
    {
        a -= 2.0f * PI_VEHICULI;
    }
    dum (a < -PI_VEHICULI)
    {
        a += 2.0f * PI_VEHICULI;
    }
    redde a;
}

interior vacuum
_directiones (
    f32  gyrus,
    f32* s,
    f32* c)
{
    f64 sinus;
    f64 cosinus;

    mathematica_sinus_cosinus((f64)gyrus, &sinus, &cosinus);
    *s = (f32)sinus;
    *c = (f32)cosinus;
}

vacuum
vehiculi_mores_ordinarii (
    VehiculiMores* mores)
{
    memset(mores, ZEPHYRUM, magnitudo(*mores));
    mores->celeritas              = 26.0f;
    mores->acceleratio            = 17.0f;
    mores->frenum                 = 36.0f;
    mores->retro                  = 9.0f;
    mores->tractus                = 7.0f;
    mores->mollis                 = 0.55f;
    mores->glandis                = 0.008f;
    mores->gyrus                  = 2.5f;
    mores->gyrus_celer            = 1.55f;
    mores->gyri_alacritas         = 11.0f;
    mores->tenacitas              = 12.0f;
    mores->tenacitas_lapsus       = 3.6f;
    mores->lapsus_gyrus           = 1.25f;
    mores->lapsus_regimen         = 0.85f;
    mores->lapsus_minimum         = 9.0f;
    mores->gradus[ZEPHYRUM]       = 0.8f;
    mores->gradus[I]              = 1.8f;
    mores->gradus[II]             = 3.0f;
    mores->praemia[ZEPHYRUM]      = 0.7f;
    mores->praemia[I]             = 1.25f;
    mores->praemia[II]            = 2.0f;
    mores->impulsus               = 1.35f;
    mores->impulsus_vis           = 60.0f;
    mores->laminae                = 1.0f;
    mores->saltus                 = 4.4f;
    mores->volatus                = 0.55f;
    mores->gravitas               = 24.0f;
    mores->elater                 = 22.0f;
    mores->lenimen                = 0.6f;
    mores->pondus_motum           = 1.6f;
    mores->moles                  = 1.0f;
    mores->resultus               = 0.35f;
    mores->muri_damnum            = 0.12f;
    mores->clivus                 = 0.5f;
    mores->dimidium_longitudinis  = 0.8f;
    mores->dimidium_latitudinis   = 0.62f;
    mores->radius                 = 0.95f;
    mores->rota                   = 0.3f;
}

vacuum
vehiculum_ponere (
    Vehiculum* v,
          f32  x,
          f32  y,
          f32  z,
          f32  gyrus)
{
    memset(v, ZEPHYRUM, magnitudo(*v));
    v->locus      = stereometria_vector(x, y, z);
    v->gyrus      = gyrus;
    v->vestigium  = -I;
}

vacuum
vehiculum_impellere (
    Vehiculum* v,
          f32  tempus)
{
    si (tempus > v->impulsus)
    {
        v->impulsus        = tempus;
        v->impulsus_totus  = tempus;
    }
}

b32
vehiculum_contorquere (
    Vehiculum* v,
          f32  tempus)
{
    si (v->contorsio > 0.0f || v->immune > 0.0f)
    {
        redde FALSUM;
    }
    v->contorsio       = tempus;
    v->contorsio_tota  = tempus;
    v->immune          = tempus + CONTORSIO_QUIES;
    v->impulsus        = 0.0f;
    v->lapsus          = ZEPHYRUM;
    v->lapsus_tempus   = 0.0f;
    v->lapsus_gradus   = ZEPHYRUM;
    redde VERUM;
}

f32
vehiculi_celeritas (
    constans Vehiculum* v)
{
    f32 s;
    f32 c;

    _directiones(v->gyrus, &s, &c);
    redde v->velocitas.x * s + v->velocitas.z * c;
}

f32
vehiculi_celeritas_summa (
        constans Vehiculum* v,
    constans VehiculiMores* mores)
{
    i32 glandes = v->glandes < VEHICULI_GLANDES ? v->glandes
        : VEHICULI_GLANDES;
    f32 summa = mores->celeritas * (1.0f + mores->glandis
        * (f32)glandes);

    si (v->impulsus > 0.0f)
    {
        redde summa * mores->impulsus;
    }
    redde v->solum == VEHICULI_SOLUM_MOLLE && v->tactae > ZEPHYRUM
        ? summa * mores->mollis : summa;
}


/* ==================================================
 * Lapsus lateralis et saltus
 * ================================================== */

interior i32
_lapsum_solvere (
                 Vehiculum* v,
    constans VehiculiMores* mores,
                       b32  praemium)
{
    i32 eventus = ZEPHYRUM;

    si (praemium && v->lapsus_gradus > ZEPHYRUM)
    {
        vehiculum_impellere(v, mores->praemia[v->lapsus_gradus - I]);
        eventus = VEHICULUM_PRAEMIUM;
    }
    v->lapsus         = ZEPHYRUM;
    v->lapsus_tempus  = 0.0f;
    v->lapsus_gradus  = ZEPHYRUM;
    redde eventus;
}

interior i32
_bullam_curare (
                    Vehiculum* v,
       constans VehiculiMores* mores,
    constans VehiculiVoluntas* voluntas,
                          f32  celeritas,
                          f32  dt)
{
    i32 eventus  = ZEPHYRUM;
    b32 pressa   = voluntas->lapsus && !v->bulla;
    b32 in_solo  = v->tactae >= II;
    f32 intus;

    v->bulla = voluntas->lapsus;
    si (pressa)
    {
        v->paratum = VERUM;
        si (in_solo)
        {
            v->velocitas.y  += mores->saltus;
            eventus         |= VEHICULUM_SALUIT;
        }
        alioquin si (!v->gestus)
        {
            v->gestus  = VERUM;
            eventus    |= VEHICULUM_GESTUS;
        }
    }
    si (!voluntas->lapsus)
    {
        v->paratum = FALSUM;
        redde v->lapsus != ZEPHYRUM
            ? eventus | _lapsum_solvere(v, mores, VERUM) : eventus;
    }
    si (celeritas < mores->lapsus_minimum)
    {
        (vacuum)_lapsum_solvere(v, mores, FALSUM);
        redde eventus;
    }
    si (   v->lapsus == ZEPHYRUM && v->paratum && in_solo && !pressa
        && _abs(voluntas->directio) > 0.25f)
    {
        v->lapsus         = voluntas->directio > 0.0f ? I : -I;
        v->lapsus_tempus  = 0.0f;
        eventus           |= VEHICULUM_LABITUR;
    }
    si (v->lapsus != ZEPHYRUM && in_solo)
    {
        /* introrsus versum citius colligit */
        intus             = voluntas->directio * (f32)v->lapsus;
        v->lapsus_tempus  += dt * (0.8f + 0.35f * intus);
        si (   v->lapsus_gradus < VEHICULI_GRADUS
            && v->lapsus_tempus >= mores->gradus[v->lapsus_gradus])
        {
            v->lapsus_gradus++;
            eventus |= VEHICULUM_GRADUM_CEPIT;
        }
    }
    redde eventus;
}


/* ==================================================
 * In plano: clavus, machina, rotae in latus
 * ================================================== */

interior vacuum
_in_plano (
                    Vehiculum* v,
       constans VehiculiMores* mores,
    constans VehiculiVoluntas* voluntas,
                          f32  dt,
                          f32* acceleratio_ante,
                          f32* acceleratio_dextra)
{
    f32 s;
    f32 c;
    f32 ante;
    f32 dextra;
    f32 ante_prius;
    f32 dextra_prius;
    f32 summa;
    f32 pars;
    f32 conversio;
    f32 tenacitas;
    f32 directio  = _inter(voluntas->directio, -1.0f, 1.0f);
    f32 pedale    = _inter(voluntas->pedale, 0.0f, 1.0f);
    f32 frenum    = _inter(voluntas->frenum, 0.0f, 1.0f);
    b32 in_solo   = v->tactae >= II;
    b32 tortum    = v->contorsio > 0.0f;

    /* clavus */
    ante = vehiculi_celeritas(v);
    pars = _inter(ante / mores->celeritas, 0.0f, 1.0f);
    si (tortum)
    {
        conversio = 0.0f;
    }
    alioquin si (v->lapsus != ZEPHYRUM)
    {
        conversio = (f32)v->lapsus * mores->lapsus_gyrus
            + directio * mores->lapsus_regimen;
        /* numquam in partem alteram */
        si (conversio * (f32)v->lapsus < 0.15f)
        {
            conversio = 0.15f * (f32)v->lapsus;
        }
    }
    alioquin
    {
        conversio = directio * _inter(ante / CELERITAS_CLAVI, -1.0f,
            1.0f)
            * (mores->gyrus + (mores->gyrus_celer - mores->gyrus)
            * pars);
        conversio = in_solo ? conversio : conversio * 0.55f;
    }
    /* dextrorsum: gyrus minuitur */
    v->gyri_celeritas += (-conversio - v->gyri_celeritas)
        * mores->gyri_alacritas * dt
        / (1.0f + mores->gyri_alacritas * dt);
    v->gyrus   = _angulum_reducere(v->gyrus + v->gyri_celeritas * dt);
    v->clavus += (directio - v->clavus) * 14.0f * dt
        / (1.0f + 14.0f * dt);

    *acceleratio_ante    = 0.0f;
    *acceleratio_dextra  = 0.0f;
    si (!in_solo)
    {
        redde;
    }
    _directiones(v->gyrus, &s, &c);
    ante          = v->velocitas.x * s + v->velocitas.z * c;
    dextra        = -v->velocitas.x * c + v->velocitas.z * s;
    ante_prius    = ante;
    dextra_prius  = dextra;

    /* rotae in latus: quod lateri demitur, fere totum ante additur */
    tenacitas = v->lapsus != ZEPHYRUM ? mores->tenacitas_lapsus
        : mores->tenacitas;
    si (v->solum == VEHICULI_SOLUM_LUBRICUM)
    {
        tenacitas *= 0.25f;
    }
    dextra /= 1.0f + tenacitas * dt;
    si (ante > 1.0f && !tortum)
    {
        ante = _radix(ante * ante + 0.92f * (dextra_prius
            * dextra_prius - dextra * dextra));
    }

    /* machina */
    summa = vehiculi_celeritas_summa(v, mores);
    si (tortum)
    {
        ante = _ad(ante, 0.0f, mores->frenum * 0.45f * dt);
    }
    alioquin si (v->impulsus > 0.0f)
    {
        si (ante < summa)
        {
            ante = _ad(ante, summa, mores->impulsus_vis * dt);
        }
    }
    alioquin si (frenum > 0.0f && frenum >= pedale)
    {
        ante = ante > 0.0f
            ? _ad(ante, 0.0f, mores->frenum * frenum * dt)
            : _ad(ante, -mores->retro * frenum,
                  mores->acceleratio * frenum * dt);
    }
    alioquin si (ante > summa)
    {
        /* post impulsum lente residit, in molli cito */
        ante -= (ante - summa) * dt
            * (v->solum == VEHICULI_SOLUM_MOLLE ? 4.0f : 1.6f);
    }
    alioquin si (pedale > 0.0f)
    {
        pars = ante > 0.0f ? ante / summa : 0.0f;
        ante += mores->acceleratio * pedale * dt
            * (1.0f - pars * pars * pars);
        ante = ante > summa ? summa : ante;
    }
    alioquin
    {
        ante = _ad(ante, 0.0f, mores->tractus * dt);
    }

    *acceleratio_ante    = (ante - ante_prius) / dt;
    *acceleratio_dextra  = (dextra - dextra_prius) / dt;
    v->velocitas.x       = ante * s - dextra * c;
    v->velocitas.z       = ante * c + dextra * s;
}


/* ==================================================
 * Elateres
 * ================================================== */

interior i32
_elateres (
                 Vehiculum* v,
    constans VehiculiMores* mores,
   constans VehiculiCampus* campus,
                       f32  a_ante,
                       f32  a_dextra,
                       f32  dt)
{
    VehiculiTactus tactus;
               f32 s;
               f32 c;
               f32 f;
               f32 r;
               f32 x;
               f32 z;
               f32 y;
               f32 ascensus;
               f32 compressio;
               f32 vis;
               f32 vires     = 0.0f;
               f32 vis_x     = 0.0f;
               f32 vis_z     = 0.0f;
               f32 torsio_f  = 0.0f;
               f32 torsio_r  = 0.0f;
               f32 excessus  = 0.0f;
               f32 terrae_v  = 0.0f;
               f32 rigor     = mores->elater * mores->elater;
               f32 lenis     = 2.0f * mores->lenimen * mores->elater;
               f32 quies     = mores->gravitas / rigor;
               f32 celeritas;
               f32 finis;
               i32 k;
               i32 tactae    = ZEPHYRUM;
               i32 prius     = v->tactae;
               i32 molles    = ZEPHYRUM;
               i32 lubricae  = ZEPHYRUM;
               i32 laminae   = ZEPHYRUM;
               i32 eventus   = ZEPHYRUM;

    _directiones(v->gyrus, &s, &c);
    per (k = ZEPHYRUM; k < VEHICULI_ROTAE; k++)
    {
        f = (k < II ? 1.0f : -1.0f) * mores->dimidium_longitudinis;
        r = ((k & I) != ZEPHYRUM ? 1.0f : -1.0f)
            * mores->dimidium_latitudinis;
        x = v->locus.x + s * f - c * r;
        z = v->locus.z + c * f + s * r;
        y = v->locus.y + v->pronum * f + v->volutatio * r;
        v->compressiones[k] = 0.0f;
        si (   !campus->terra(campus->datum, x, y, z, &v->vestigium,
                   &tactus)
            || tactus.normalis.y < CLIVUS_MINIMUS)
        {
            perge;
        }
        /* locus.y = altitudo soli cum corpus quiescit */
        compressio = tactus.altitudo - y + quies;
        si (compressio < -0.02f)
        {
            perge;
        }
        tactae++;
        molles   += tactus.solum == VEHICULI_SOLUM_MOLLE ? I : ZEPHYRUM;
        lubricae += tactus.solum == VEHICULI_SOLUM_LUBRICUM ? I
            : ZEPHYRUM;
        laminae  += tactus.solum == VEHICULI_SOLUM_IMPULSUS ? I
            : ZEPHYRUM;
        ascensus  = -(tactus.normalis.x * v->velocitas.x
            + tactus.normalis.z * v->velocitas.z) / tactus.normalis.y;
        si (compressio > ELATERIS_CURSUS)
        {
            si (compressio - ELATERIS_CURSUS > excessus)
            {
                excessus = compressio - ELATERIS_CURSUS;
                terrae_v = ascensus;
            }
            compressio = ELATERIS_CURSUS;
        }
        compressio           = compressio > 0.0f ? compressio : 0.0f;
        v->compressiones[k]  = compressio;
        vis = rigor * compressio + lenis * (ascensus
            - v->velocitas.y - v->proni_celeritas * f
            - v->volutationis_celeritas * r);
        vis       = vis > 0.0f ? vis * 0.25f : 0.0f;
        vires     += vis;
        vis_x     += vis * tactus.normalis.x / tactus.normalis.y;
        vis_z     += vis * tactus.normalis.z / tactus.normalis.y;
        torsio_f  += vis * f;
        torsio_r  += vis * r;
    }
    v->tactae = tactae;

    v->velocitas.x += vis_x * mores->clivus * dt;
    v->velocitas.z += vis_z * mores->clivus * dt;
    v->velocitas.y += (vires - mores->gravitas) * dt;
    si (tactae > ZEPHYRUM)
    {
        f = mores->dimidium_longitudinis;
        r = mores->dimidium_latitudinis;
        v->proni_celeritas += (torsio_f / (f * f)
            + a_ante * mores->pondus_motum) * dt;
        v->volutationis_celeritas += (torsio_r / (r * r)
            + a_dextra * mores->pondus_motum * 0.6f) * dt;
    }
    alioquin
    {
        /* in aere frons viam volatus sequitur */
        celeritas = _radix(v->velocitas.x * v->velocitas.x
            + v->velocitas.z * v->velocitas.z);
        finis = _inter(v->velocitas.y / (celeritas + 6.0f), -0.5f,
            0.5f);
        v->proni_celeritas += ((finis - v->pronum) * 30.0f
            - v->proni_celeritas * 9.0f) * dt;
        v->volutationis_celeritas += (-v->volutatio * 30.0f
            - v->volutationis_celeritas * 9.0f) * dt;
    }
    v->pronum = _inter(v->pronum + v->proni_celeritas * dt,
        -PRONUM_SUMMUM, PRONUM_SUMMUM);
    v->volutatio = _inter(v->volutatio
        + v->volutationis_celeritas * dt, -PRONUM_SUMMUM,
        PRONUM_SUMMUM);
    v->locus.x += v->velocitas.x * dt;
    v->locus.y += v->velocitas.y * dt;
    v->locus.z += v->velocitas.z * dt;
    si (excessus > 0.0f)
    {
        v->locus.y += excessus;
        si (v->velocitas.y < terrae_v)
        {
            v->velocitas.y = terrae_v;
        }
    }

    si (tactae > ZEPHYRUM)
    {
        v->solum = lubricae >= II ? VEHICULI_SOLUM_LUBRICUM
            : molles >= III ? VEHICULI_SOLUM_MOLLE : VEHICULI_SOLUM_VIA;
    }
    si (laminae > ZEPHYRUM)
    {
        si (v->impulsus < mores->laminae * 0.8f)
        {
            eventus |= VEHICULUM_LAMINA;
        }
        vehiculum_impellere(v, mores->laminae);
    }
    si (tactae >= II)
    {
        si (prius < II && v->aer > 0.12f)
        {
            eventus |= VEHICULUM_TETIGIT;
            si (v->gestus && v->aer >= mores->volatus)
            {
                vehiculum_impellere(v, mores->praemia[ZEPHYRUM]);
                eventus |= VEHICULUM_GESTUS_BONUS;
            }
        }
        v->aer     = 0.0f;
        v->gestus  = FALSUM;
    }
    alioquin
    {
        v->aer += dt;
    }
    redde eventus;
}


/* ==================================================
 * Muri
 * ================================================== */

interior i32
_muros (
                 Vehiculum* v,
    constans VehiculiMores* mores,
   constans VehiculiCampus* campus)
{
    StereometriaVector n;
                   f32 profunditas;
                   f32 in_murum;
                   f32 s;
                   f32 c;
                   f32 pars;
                   f32 crux;

    si (   !campus->murus
        || !campus->murus(campus->datum, v->locus.x, v->locus.y,
               v->locus.z, mores->radius, &v->vestigium, &n,
               &profunditas))
    {
        redde ZEPHYRUM;
    }
    v->locus.x  += n.x * profunditas;
    v->locus.z  += n.z * profunditas;
    in_murum    = -(v->velocitas.x * n.x + v->velocitas.z * n.z);
    si (in_murum <= 0.0f)
    {
        redde ZEPHYRUM;
    }
    v->velocitas.x += n.x * in_murum * (1.0f + mores->resultus);
    v->velocitas.z += n.z * in_murum * (1.0f + mores->resultus);
    /* ictus rectus multum aufert, tactus obliquus paene nihil */
    pars            = _inter(in_murum / mores->celeritas, 0.0f, 1.0f);
    pars            = 1.0f - mores->muri_damnum * (0.25f + 2.0f * pars);
    pars            = pars > 0.0f ? pars : 0.0f;
    v->velocitas.x  *= pars;
    v->velocitas.z  *= pars;
    /* frons secundum murum vertitur */
    _directiones(v->gyrus, &s, &c);
    si (s * n.x + c * n.z < 0.0f)
    {
        /* gyro crescente frons ad (c, -s) it */
        crux      = c * n.x - s * n.z;
        v->gyrus  = _angulum_reducere(v->gyrus
            + (crux >= 0.0f ? 1.0f : -1.0f)
            * _inter(-(s * n.x + c * n.z), 0.0f, 0.12f));
    }
    v->ictus_muri = in_murum;
    si (in_murum < 2.5f)
    {
        redde ZEPHYRUM;
    }
    si (in_murum > mores->celeritas * 0.45f)
    {
        (vacuum)_lapsum_solvere(v, mores, FALSUM);
        v->paratum = FALSUM;
    }
    redde VEHICULUM_MURUS;
}

i32
vehiculum_gradi (
                 Vehiculum* v,
    constans VehiculiMores* mores,
   constans VehiculiCampus* campus,
 constans VehiculiVoluntas* voluntas,
                       f32  dt)
{
    VehiculiVoluntas inermis;
                 f32 a_ante;
                 f32 a_dextra;
                 f32 ante;
                 i32 eventus;

    si (v->contorsio > 0.0f)
    {
        memset(&inermis, ZEPHYRUM, magnitudo(inermis));
        inermis.lapsus  = v->bulla;
        voluntas        = &inermis;
        v->contorsio    = _ad(v->contorsio, 0.0f, dt);
    }
    v->immune    = _ad(v->immune, 0.0f, dt);
    v->impulsus  = _ad(v->impulsus, 0.0f, dt);
    ante         = vehiculi_celeritas(v);
    eventus      = _bullam_curare(v, mores, voluntas, ante, dt);
    _in_plano(v, mores, voluntas, dt, &a_ante, &a_dextra);
    eventus     |= _elateres(v, mores, campus,
        (eventus & VEHICULUM_SALUIT) != ZEPHYRUM ? 0.0f
        : _inter(a_ante, -40.0f, 40.0f), _inter(a_dextra, -40.0f,
        40.0f), dt);
    eventus     |= _muros(v, mores, campus);
    v->rotae_angulus = _angulum_reducere(v->rotae_angulus
        + _inter(ante * dt / mores->rota, -3.0f, 3.0f));
    redde eventus;
}

f32
vehicula_collidere (
                 Vehiculum* a,
    constans VehiculiMores* mores_a,
                 Vehiculum* b,
    constans VehiculiMores* mores_b)
{
    f32 x        = b->locus.x - a->locus.x;
    f32 z        = b->locus.z - a->locus.z;
    f32 spatium  = mores_a->radius + mores_b->radius;
    f32 q        = x * x + z * z;
    f32 d;
    f32 pars_a;
    f32 pars_b;
    f32 vis;
    f32 resultus;

    si (   q >= spatium * spatium
        || _abs(a->locus.y - b->locus.y) > 1.2f)
    {
        redde 0.0f;
    }
    d = _radix(q);
    si (d < 0.001f)
    {
        x = 1.0f;
        z = 0.0f;
        d = 0.0f;
    }
    alioquin
    {
        x /= d;
        z /= d;
    }
    pars_a      = mores_b->moles / (mores_a->moles + mores_b->moles);
    pars_b      = 1.0f - pars_a;
    a->locus.x  -= x * (spatium - d) * pars_a;
    a->locus.z  -= z * (spatium - d) * pars_a;
    b->locus.x  += x * (spatium - d) * pars_b;
    b->locus.z  += z * (spatium - d) * pars_b;
    vis = (a->velocitas.x - b->velocitas.x) * x
        + (a->velocitas.z - b->velocitas.z) * z;
    si (vis <= 0.0f)
    {
        redde 0.0f;
    }
    resultus = 1.0f + (mores_a->resultus + mores_b->resultus) * 0.5f;
    a->velocitas.x -= x * vis * resultus * pars_a;
    a->velocitas.z -= z * vis * resultus * pars_a;
    b->velocitas.x += x * vis * resultus * pars_b;
    b->velocitas.z += z * vis * resultus * pars_b;
    redde vis;
}

StereometriaMatrix
vehiculi_locatio (
    constans Vehiculum* v)
{
    StereometriaVector ante;
    StereometriaVector dextra;
    StereometriaVector sursum;
    StereometriaMatrix m      = stereometria_identitas();
                   f32 gyrus  = v->gyrus;
                   f32 s;
                   f32 c;
                   f32 pars;

    si (v->contorsio > 0.0f && v->contorsio_tota > 0.0f)
    {
        /* gyri duo pleni, in fine tardiores */
        pars   = v->contorsio / v->contorsio_tota;
        gyrus  += 4.0f * PI_VEHICULI * pars * pars;
    }
    _directiones(gyrus, &s, &c);
    ante    = stereometria_normalizare(stereometria_vector(s,
        v->pronum, c));
    dextra  = stereometria_vector(-c, v->volutatio, s);
    dextra  = stereometria_normalizare(stereometria_subtrahere(dextra,
        stereometria_scalare(ante, stereometria_productum(dextra,
        ante))));
    sursum  = stereometria_crux(dextra, ante);
    /* columnae: +x sinistra est cum +z ante, +y sursum */
    m.e[ZEPHYRUM]  = -dextra.x;
    m.e[I]         = -dextra.y;
    m.e[II]        = -dextra.z;
    m.e[IV]        = sursum.x;
    m.e[V]         = sursum.y;
    m.e[VI]        = sursum.z;
    m.e[VIII]      = ante.x;
    m.e[IX]        = ante.y;
    m.e[X]         = ante.z;
    m.e[XII]       = v->locus.x;
    m.e[XIII]      = v->locus.y;
    m.e[XIV]       = v->locus.z;
    redde m;
}

interior f32
_miscere (
    f32 a,
    f32 b,
    f32 pars)
{
    redde a + (b - a) * pars;
}

Vehiculum
vehiculum_inter (
    constans Vehiculum* prius,
    constans Vehiculum* nunc,
                   f32  pars)
{
    Vehiculum v = *nunc;

    v.locus  = stereometria_miscere(prius->locus, nunc->locus, pars);
    v.gyrus  = prius->gyrus + _angulum_reducere(nunc->gyrus
        - prius->gyrus) * pars;
    v.pronum     = _miscere(prius->pronum, nunc->pronum, pars);
    v.volutatio  = _miscere(prius->volutatio, nunc->volutatio,
        pars);
    v.clavus     = _miscere(prius->clavus, nunc->clavus, pars);
    v.rotae_angulus  = prius->rotae_angulus + _angulum_reducere(
        nunc->rotae_angulus - prius->rotae_angulus) * pars;
    si (prius->contorsio >= nunc->contorsio)
    {
        v.contorsio = _miscere(prius->contorsio, nunc->contorsio, pars);
    }
    redde v;
}
