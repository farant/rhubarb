/* probatio_vehiculum.c - vehiculum ludicrum: elateres, celeritas,
 * gyrus, lapsus et praemia, muri, saltus, concursus, bita */

#include "latina.h"
#include "credo.h"
#include "vehiculum.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRADUS_DT (1.0f / 60.0f)

/* campus probationis: planum aut clivus, murus ad x = 20 */
nomen structura {
              f32 clivus;             /* y per z */
              f32 finis;              /* z ultra quam nulla terra */
              b32 murus;
    VehiculiSolum solum;
} Planum;

interior b32
_terra (
    constans vacuum* datum,
                f32  x,
                f32  y,
                f32  z,
                s32* vestigium,
     VehiculiTactus* tactus)
{
    constans Planum* p = (constans Planum*)datum;

    (vacuum)x;
    *vestigium = ZEPHYRUM;
    si (z > p->finis || y < p->clivus * z - 1.5f)
    {
        redde FALSUM;
    }
    tactus->altitudo  = p->clivus * z;
    tactus->normalis  = stereometria_normalizare(stereometria_vector(
        0.0f, 1.0f, -p->clivus));
    tactus->solum     = p->solum;
    redde VERUM;
}

interior b32
_murus (
        constans vacuum* datum,
                    f32  x,
                    f32  y,
                    f32  z,
                    f32  radius,
                    s32* vestigium,
     StereometriaVector* normalis,
                    f32* profunditas)
{
    constans Planum* p = (constans Planum*)datum;

    (vacuum)y;
    (vacuum)z;
    (vacuum)vestigium;
    si (!p->murus || x < 20.0f - radius)
    {
        redde FALSUM;
    }
    *normalis     = stereometria_vector(-1.0f, 0.0f, 0.0f);
    *profunditas  = x - 20.0f + radius;
    redde VERUM;
}

nomen structura {
           Planum planum;
   VehiculiCampus campus;
    VehiculiMores mores;
 VehiculiVoluntas w;
        Vehiculum v;
              i32 eventus;            /* omnes */
} Res;

interior vacuum
_parare (
    Res* r)
{
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->planum.finis = 100000.0f;
    r->campus.terra = _terra;
    r->campus.murus = _murus;
    r->campus.datum = &r->planum;
    vehiculi_mores_ordinarii(&r->mores);
    vehiculum_ponere(&r->v, 0.0f, 0.0f, 0.0f, 0.0f);
}

interior vacuum
_agere (
    Res* r,
    f32  secundae)
{
    i32 n = (i32)(secundae * 60.0f + 0.5f);

    r->eventus = ZEPHYRUM;
    per (; n > ZEPHYRUM; n--)
    {
        r->eventus |= vehiculum_gradi(&r->v, &r->mores, &r->campus,
            &r->w, GRADUS_DT);
    }
}

interior vacuum
_sectio_elateres (
    CredoContextus* c)
{
    Res r;

    (vacuum)c;
    _parare(&r);
    r.v.locus.y = 1.0f;
    _agere(&r, 3.0f);
    CREDO_F32_PROXIMUS(r.v.locus.y, 0.0f, 0.002f);
    CREDO_F32_PROXIMUS(r.v.velocitas.y, 0.0f, 0.002f);
    CREDO_AEQUALIS_I32(r.v.tactae, IV);
    /* clivus: corpus eum sequitur */
    r.planum.clivus  = 0.3f;
    r.w.pedale       = 1.0f;
    _agere(&r, 2.0f);
    CREDO_F32_PROXIMUS(r.v.pronum, 0.3f, 0.06f);
    CREDO_F32_PROXIMUS(r.v.locus.y, 0.3f * r.v.locus.z, 0.05f);
}

interior vacuum
_sectio_celeritas (
    CredoContextus* c)
{
    Res r;
    f32 libera;

    (vacuum)c;
    _parare(&r);
    r.w.pedale = 1.0f;
    _agere(&r, 1.0f);
    CREDO_VERUM(vehiculi_celeritas(&r.v) > 12.0f);
    _agere(&r, 5.0f);
    libera = vehiculi_celeritas(&r.v);
    CREDO_VERUM(libera > r.mores.celeritas * 0.97f);
    CREDO_VERUM(libera <= r.mores.celeritas * 1.001f);
    r.v.glandes = VEHICULI_GLANDES;
    _agere(&r, 4.0f);
    CREDO_VERUM(vehiculi_celeritas(&r.v) > libera * 1.05f);
    r.v.glandes     = ZEPHYRUM;
    r.planum.solum  = VEHICULI_SOLUM_MOLLE;
    _agere(&r, 3.0f);
    CREDO_VERUM(vehiculi_celeritas(&r.v) < libera * 0.62f);
    /* impulsus et in molli valet */
    vehiculum_impellere(&r.v, 1.0f);
    _agere(&r, 0.7f);
    CREDO_VERUM(vehiculi_celeritas(&r.v) > libera * 1.25f);
    r.w.pedale = 0.0f;
    r.w.frenum = 1.0f;
    _agere(&r, 4.0f);
    CREDO_F32_PROXIMUS(vehiculi_celeritas(&r.v), -r.mores.retro, 0.2f);
}

interior vacuum
_sectio_gyrus (
    CredoContextus* c)
{
    Res r;
    f32 radius;

    (vacuum)c;
    /* dextra est -x cum +z ante */
    _parare(&r);
    r.w.pedale = 1.0f;
    _agere(&r, 3.0f);
    r.w.directio = 1.0f;
    _agere(&r, 0.5f);
    CREDO_VERUM(r.v.locus.x < -0.5f);
    _agere(&r, 2.0f);
    radius = vehiculi_celeritas(&r.v) / r.mores.gyrus_celer;
    CREDO_VERUM(radius > 10.0f && radius < 20.0f);
    /* gyrus celeritatem non perdit */
    CREDO_VERUM(vehiculi_celeritas(&r.v) > r.mores.celeritas * 0.9f);
}

interior vacuum
_sectio_lapsus (
    CredoContextus* c)
{
    Res r;
    f32 latus;
    i32 k;

    (vacuum)c;
    _parare(&r);
    r.w.pedale = 1.0f;
    _agere(&r, 3.0f);
    r.w.directio  = 1.0f;
    r.w.lapsus    = VERUM;
    _agere(&r, 0.7f);
    CREDO_VERUM((r.eventus & VEHICULUM_SALUIT) != ZEPHYRUM);
    CREDO_VERUM((r.eventus & VEHICULUM_LABITUR) != ZEPHYRUM);
    CREDO_AEQUALIS_S32(r.v.lapsus, I);
    /* contra clavum: partem non mutat */
    r.w.directio = -1.0f;
    _agere(&r, 0.4f);
    CREDO_AEQUALIS_S32(r.v.lapsus, I);
    CREDO_VERUM(r.v.gyri_celeritas < 0.0f);
    r.w.directio = 0.5f;
    per (k = ZEPHYRUM; k < 240u && r.v.lapsus_gradus < II; k++)
    {
        _agere(&r, GRADUS_DT);
    }
    CREDO_AEQUALIS_I32(r.v.lapsus_gradus, II);
    /* extrorsum labitur */
    latus = -r.v.velocitas.x * (f32)cos((f64)r.v.gyrus)
        + r.v.velocitas.z * (f32)sin((f64)r.v.gyrus);
    CREDO_VERUM(latus < -1.0f);
    r.w.lapsus = FALSUM;
    _agere(&r, GRADUS_DT);
    CREDO_VERUM((r.eventus & VEHICULUM_PRAEMIUM) != ZEPHYRUM);
    CREDO_VERUM(r.v.impulsus > r.mores.praemia[I] * 0.95f);
    r.w.directio = 0.0f;
    _agere(&r, 0.8f);
    CREDO_VERUM(vehiculi_celeritas(&r.v) > r.mores.celeritas * 1.2f);
}

interior vacuum
_sectio_murus (
    CredoContextus* c)
{
    Res r;
    f32 ante;

    (vacuum)c;
    /* tactus obliquus: pergit secundum murum */
    _parare(&r);
    r.planum.murus  = VERUM;
    r.v.gyrus       = 0.35f;
    r.w.pedale      = 1.0f;
    _agere(&r, 6.0f);
    CREDO_VERUM((r.eventus & VEHICULUM_MURUS) != ZEPHYRUM);
    CREDO_VERUM(r.v.locus.x <= 20.0f - r.mores.radius + 0.01f);
    CREDO_VERUM(vehiculi_celeritas(&r.v) > r.mores.celeritas * 0.8f);
    CREDO_VERUM(r.v.gyrus < 0.2f);
    /* ictus rectus: resilit, non haeret in muro */
    _parare(&r);
    r.planum.murus  = VERUM;
    r.v.gyrus       = 1.5707963f;
    r.w.pedale      = 1.0f;
    _agere(&r, 1.0f);
    ante = vehiculi_celeritas(&r.v);
    _agere(&r, 0.6f);
    CREDO_VERUM(vehiculi_celeritas(&r.v) < ante);
    CREDO_VERUM(r.v.locus.x < 19.1f);
}

interior vacuum
_sectio_volatus (
    CredoContextus* c)
{
    Res r;
    f32 summa = 0.0f;
    i32 k;

    (vacuum)c;
    /* salticulus in plano gestum non praemiat */
    _parare(&r);
    r.w.pedale = 1.0f;
    _agere(&r, 2.0f);
    r.w.lapsus = VERUM;
    per (k = ZEPHYRUM; k < XXX; k++)
    {
        _agere(&r, GRADUS_DT);
        summa       = r.v.locus.y > summa ? r.v.locus.y : summa;
        r.w.lapsus  = k % IV == ZEPHYRUM;
    }
    CREDO_VERUM(summa > 0.25f && summa < 0.6f);
    CREDO_VERUM(r.v.impulsus <= 0.0f);
    /* a colle: in aere bulla gestum parat, in solo impulsus */
    _parare(&r);
    r.planum.clivus  = 0.25f;
    r.planum.finis   = 60.0f;
    r.w.pedale       = 1.0f;
    dum (r.v.locus.z < 62.0f)
    {
        _agere(&r, GRADUS_DT);
    }
    CREDO_VERUM(r.v.velocitas.y > 2.0f);
    r.w.lapsus = VERUM;
    _agere(&r, GRADUS_DT);
    CREDO_VERUM((r.eventus & VEHICULUM_GESTUS) != ZEPHYRUM);
    r.w.lapsus       = FALSUM;
    r.planum.clivus  = 0.0f;
    r.planum.finis   = 100000.0f;
    k                = ZEPHYRUM;
    per (; k < 240u && r.v.tactae < II; k++)
    {
        _agere(&r, GRADUS_DT);
    }
    CREDO_VERUM((r.eventus & VEHICULUM_GESTUS_BONUS) != ZEPHYRUM);
    CREDO_VERUM(r.v.impulsus > 0.0f);
}

interior vacuum
_sectio_contorsio (
    CredoContextus* c)
{
    Res r;

    (vacuum)c;
    _parare(&r);
    r.w.pedale = 1.0f;
    _agere(&r, 3.0f);
    CREDO_VERUM(vehiculum_contorquere(&r.v, 1.0f));
    CREDO_FALSUM(vehiculum_contorquere(&r.v, 1.0f));
    _agere(&r, 1.0f);
    CREDO_VERUM(vehiculi_celeritas(&r.v) < r.mores.celeritas * 0.6f);
    CREDO_FALSUM(vehiculum_contorquere(&r.v, 1.0f));
    _agere(&r, 2.0f);
    CREDO_VERUM(vehiculum_contorquere(&r.v, 1.0f));
}

interior vacuum
_sectio_concursus (
    CredoContextus* c)
{
    Res r;
    Res q;
    f32 vis;
    f32 ante;

    (vacuum)c;
    _parare(&r);
    _parare(&q);
    q.v.locus.z = 1.0f;
    q.mores.moles = 3.0f;
    r.v.velocitas.z = 10.0f;
    ante = r.v.velocitas.z * r.mores.moles;
    vis = vehicula_collidere(&r.v, &r.mores, &q.v, &q.mores);
    CREDO_F32_PROXIMUS(vis, 10.0f, 0.001f);
    /* motus servatur; grave minus movetur */
    CREDO_F32_PROXIMUS(r.v.velocitas.z + 3.0f * q.v.velocitas.z, ante,
        0.001f);
    CREDO_VERUM(q.v.locus.z - 1.0f < -r.v.locus.z);
    CREDO_F32_PROXIMUS(q.v.locus.z - r.v.locus.z,
        r.mores.radius + q.mores.radius, 0.001f);
    q.v.locus.y = 3.0f;
    q.v.locus.z = r.v.locus.z;
    CREDO_F32_PROXIMUS(vehicula_collidere(&r.v, &r.mores, &q.v,
        &q.mores), 0.0f, 0.0f);
}

/* bita eadem in omni systemate: digestum in Windows, Linux, macOS */
interior vacuum
_sectio_bita (
    CredoContextus* c)
{
    Res r;
    i32 digestum = 2166136261u;
    i32 k;
    i32 j;
     i8 octeti[XVI];

    (vacuum)c;
    _parare(&r);
    r.planum.murus  = VERUM;
    r.w.pedale      = 1.0f;
    per (k = ZEPHYRUM; k < 1200u; k++)
    {
        r.w.directio  = (f32)((s32)(k * XXXVII % CI) - L) / 50.0f;
        r.w.lapsus    = k % CL > XC;
        _agere(&r, GRADUS_DT);
        memcpy(octeti, &r.v.locus, XII);
        memcpy(octeti + XII, &r.v.gyrus, IV);
        per (j = ZEPHYRUM; j < XVI; j++)
        {
            digestum = (digestum ^ octeti[j]) * 16777619u;
        }
    }
    printf("  digestum vehiculi: %08x\n", digestum);
    CREDO_AEQUALIS_I32(digestum, 0x644c4133u);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "elateres", _sectio_elateres, NIHIL, NIHIL, NIHIL, NIHIL },
    { "celeritas", _sectio_celeritas, NIHIL, NIHIL, NIHIL, NIHIL },
    { "gyrus", _sectio_gyrus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lapsus", _sectio_lapsus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "murus", _sectio_murus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "volatus", _sectio_volatus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "contorsio", _sectio_contorsio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "concursus", _sectio_concursus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bita", _sectio_bita, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("vehiculum", SECTIONES);
}
