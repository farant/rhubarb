/* harena_bellum_campus.c - vide harena_bellum_campus.h */

#include "harena_bellum_campus.h"
#include "sors.h"
#include <string.h>

#define SERIES          78u
#define LATITUDO        2.4f     /* tramitis, dimidia */
#define TRAMITIS_Z      10.0f
#define RUPIS_Z         5.0f
#define SIGNI_LATUS     3.0f     /* via media signum circumit */

interior f32
_inter (
    Sors* sors,
     f32  a,
     f32  b)
{
    redde a + (b - a) * sors_f32(sors);
}

interior vacuum
_tramites (
    HarenaBellumCampus* c,
                  Sors* sors)
{
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_BELLI_TRAMITES; k++)
    {
        Trames* t       = &c->tramites[k];
           f32  signum  = (f32)k - 1.0f;
           f32  z       = signum * TRAMITIS_Z;
           f32  latus   = sors_casu(sors, I, II) ? 1.0f : -1.0f;

        trames_incipere(t, LATITUDO);
        (vacuum)trames_addere(t, HARENA_BELLI_NIDUS, z);
        (vacuum)trames_addere(t, 24.0f, z + _inter(sors, -1.0f, 1.0f));
        (vacuum)trames_addere(t, 14.0f, z * 0.95f
            + _inter(sors, -0.8f, 0.8f));
        si (k == I)
        {
            (vacuum)trames_addere(t, 6.0f, 0.0f);
            (vacuum)trames_addere(t, 2.0f, latus * SIGNI_LATUS);
            (vacuum)trames_addere(t, -2.0f, latus * SIGNI_LATUS);
            (vacuum)trames_addere(t, -6.0f, 0.0f);
        }
        alioquin
        {
            (vacuum)trames_addere(t, 5.0f, signum * 6.5f);
            (vacuum)trames_addere(t, -5.0f, signum * 6.5f);
        }
        (vacuum)trames_addere(t, -14.0f, z * 0.95f
            + _inter(sors, -0.8f, 0.8f));
        (vacuum)trames_addere(t, -23.0f, z + _inter(sors, -1.0f, 1.0f));
        (vacuum)trames_addere(t, -31.0f, z * 0.9f);
    }
}

interior vacuum
_turrim (
    HarenaBellumCampus* c,
           TurrisGenus  genus,
                   b32  vigil,
                   f32  x,
                   f32  y,
                   f32  z)
{
    HarenaBellumTurris* t = &c->turres[c->turrium++];

    t->genus  = genus;
    t->vigil  = vigil;
    t->x      = x;
    t->y      = y;
    t->z      = z;
}

/* rupes binae in latere utroque areae et supra et infra viam mediam;
 * genera turrium alternant, semen primum eligit */
interior vacuum
_rupes_et_turres (
    HarenaBellumCampus* c,
                  Sors* sors)
{
    hic_manens constans f32 MEDIA[IV] = { -23.5f, -13.5f, 15.0f, 24.5f };
    f32 summum  = (f32)HARENA_RUPIS_ALTA * 0.25f;
    i32 genus   = sors_intra(sors, II);
    i32 k;

    /* ante castra */
    _turrim(c, TURRIS_SIMPLEX, VERUM, -30.5f, 0.0f, -5.0f);
    _turrim(c, TURRIS_SIMPLEX, VERUM, -30.5f, 0.0f, 5.0f);
    per (k = ZEPHYRUM; k < HARENA_BELLI_RUPES; k++)
    {
        HarenaRupes* r       = &c->rupes[k];
                b32  dextra  = k % II != ZEPHYRUM;

        r->x         = MEDIA[k / II] + _inter(sors, -0.8f, 0.8f);
        r->z         = (dextra ? RUPIS_Z : -RUPIS_Z)
            + _inter(sors, -0.4f, 0.4f);
        r->varietas  = sors_intra(sors, IV);
        _turrim(c, (genus + k / II + k) % II ? TURRIS_DISPLODENS
            : TURRIS_SIMPLEX, k < II, r->x, summum, r->z);
    }
    /* area: ambae dormiunt donec lusor adit */
    _turrim(c, TURRIS_DISPLODENS, FALSUM, -4.2f, 0.0f, genus ? 3.6f
        : -3.6f);
    _turrim(c, TURRIS_SIMPLEX, FALSUM, 4.2f, 0.0f, genus ? -3.6f
        : 3.6f);
}

/* ad margines tantum et iuxta rupes: nihil corpus habet */
interior vacuum
_ornare (
    HarenaBellumCampus* c,
                  Sors* sors)
{
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_BELLI_ORNATUS; k++)
    {
        HarenaBellumOrnatus* o = &c->ornatus[c->ornatuum++];

        o->x = -HARENA_BELLI_LONGUM + 2.0f + ((f32)(k / II)
            + _inter(sors, 0.2f, 0.8f)) * (2.0f * HARENA_BELLI_LONGUM
            - 4.0f) / (f32)(HARENA_BELLI_ORNATUS / II);
        o->z         = (k % II ? 1.0f : -1.0f) * (HARENA_BELLI_LATUM
            - _inter(sors, 0.8f, 1.6f));
        o->varietas  = sors_proximum(sors) >> II;
    }
}

vacuum
harena_bellum_campum_generare (
                   i64  semen,
                   s32  profunditas,
    HarenaBellumCampus* campus)
{
    Sors basis;
    Sors sors;

    memset(campus, ZEPHYRUM, magnitudo(*campus));
    sors_seminare(&basis, semen, SERIES);
    sors = sors_derivare(&basis, (i64)(i32)profunditas);
    _tramites(campus, &sors);
    _rupes_et_turres(campus, &sors);
    _ornare(campus, &sors);
    campus->scala_z = sors_casu(&sors, I, II) ? RUPIS_Z : -RUPIS_Z;
}
