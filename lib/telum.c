/* telum.c - vide telum.h */

#include "telum.h"
#include <string.h>

#define SERIEI_MORA    0.09f
#define ARCUS_MORA     0.12f     /* post sagittam ultimam */
#define TENSIO_VIVA    0.12f     /* ictus brevissimus tantum tendit */
#define DEBILIS_CELER  0.55f     /* partes arcus vix tenti */
#define DEBILIS_LONGA  0.45f
#define DEBILIS_DAMNUM 0.5f
#define TRABIS_DAMNUM  2.0f
#define TRABIS_AREA    0.5f

TelumMores
telum_mores_ordinarii (vacuum)
{
    TelumMores m;

    m.copia     = III;
    m.refectio  = 1.2f;
    m.mora      = 0.3f;
    m.tensio    = 0.6f;
    redde m;
}

constans character*
telum_titulus (
    Telum telum)
{
    redde telum == TELUM_ARCUS ? "Bow" : "Acorn";
}

IactusForma
telum_forma (
    Telum telum,
      i32 modi)
{
    IactusForma f;

    si (telum == TELUM_ARCUS)
    {
        f = arcus_sagitta();
        arcus_componere(&f, modi, &f);
        redde f;
    }
    f = iactus_glandis();
    iactus_componere(&f, modi, &f);
    redde f;
}

constans character*
telum_modi_titulus (
    Telum telum,
      i32 modus)
{
    redde telum == TELUM_ARCUS ? arcus_modi_titulus((ArcusModus)modus)
        : iactus_modi_titulus((IactusModus)modus);
}

constans character*
telum_modi_descriptio (
    Telum telum,
      i32 modus)
{
    redde telum == TELUM_ARCUS
        ? arcus_modi_descriptio((ArcusModus)modus)
        : iactus_modi_descriptio((IactusModus)modus);
}

vacuum
telum_manum_laxare (
    TelumManus* manus)
{
    manus->tensio  = 0.0f;
    manus->tendit  = FALSUM;
    manus->series  = ZEPHYRUM;
}

vacuum
telum_manum_implere (
             TelumManus* manus,
    constans TelumMores* mores)
{
    manus->glandes   = mores->copia;
    manus->refectio  = 0.0f;
    manus->mora      = 0.0f;
    telum_manum_laxare(manus);
}

vacuum
telum_mutare (
    TelumManus* manus,
         Telum  telum)
{
    si (telum != manus->telum && (i32)telum < TELA)
    {
        manus->telum = telum;
        telum_manum_laxare(manus);
    }
}

IactusForma
telum_tensa (
    constans IactusForma* forma,
                     f32  tensio)
{
    IactusForma f     = *forma;
            f32 trabs = forma->campi[IACTUS_TRABS];

    si (tensio < 1.0f)
    {
        f.campi[IACTUS_CELERITAS]  *= DEBILIS_CELER
            + (1.0f - DEBILIS_CELER) * tensio;
        f.campi[IACTUS_PORTATA]    *= DEBILIS_LONGA
            + (1.0f - DEBILIS_LONGA) * tensio;
        f.campi[IACTUS_DAMNUM]     *= DEBILIS_DAMNUM;
        redde f;
    }
    si (trabs > 0.0f)
    {
        f.campi[IACTUS_CORPUS]    *= trabs;
        f.campi[IACTUS_IMPULSUS]  *= trabs;
        f.campi[IACTUS_AREA]      += TRABIS_AREA;
        f.campi[IACTUS_DAMNUM]    += TRABIS_DAMNUM;
    }
    redde f;
}

/* copia glandium redit, quodcumque telum tenetur */
interior vacuum
_reficere (
             TelumManus* m,
    constans TelumMores* mores,
                    f32  dt)
{
    si (m->glandes >= mores->copia)
    {
        m->glandes   = mores->copia;
        m->refectio  = 0.0f;
        redde;
    }
    m->refectio += dt / (mores->refectio > 0.05f ? mores->refectio
        : 0.05f);
    si (m->refectio >= 1.0f)
    {
        m->glandes++;
        m->refectio = m->glandes < mores->copia ? m->refectio - 1.0f
            : 0.0f;
    }
}

interior b32
_arcum_gradi (
              TelumManus* m,
     constans TelumMores* mores,
    constans IactusForma* forma,
                     b32  tenet,
                     f32  dt,
             IactusForma* emissa)
{
    si (m->series)
    {
        si (m->mora > 0.0f)
        {
            redde FALSUM;
        }
        *emissa  = m->emissa;
        m->mora  = --m->series ? SERIEI_MORA : ARCUS_MORA;
        redde VERUM;
    }
    si (tenet)
    {
        f32 tempus = mores->tensio > 0.05f ? mores->tensio : 0.05f;

        si (m->mora > 0.0f)
        {
            redde FALSUM;
        }
        m->tensio  += dt * forma->campi[IACTUS_TENDIT] / tempus;
        m->tensio  = m->tensio < 1.0f ? m->tensio : 1.0f;
        m->tendit  = VERUM;
        redde FALSUM;
    }
    si (!m->tendit)
    {
        redde FALSUM;
    }
    m->series = m->tensio >= 1.0f ? iactus_numerus(forma, IACTUS_SERIES)
        : ZEPHYRUM;
    m->emissa  = telum_tensa(forma, m->tensio > TENSIO_VIVA ? m->tensio
        : TENSIO_VIVA);
    *emissa    = m->emissa;
    m->mora    = m->series ? SERIEI_MORA : ARCUS_MORA;
    m->tensio  = 0.0f;
    m->tendit  = FALSUM;
    redde VERUM;
}

b32
telum_manum_gradi (
              TelumManus* manus,
     constans TelumMores* mores,
    constans IactusForma* forma,
                     b32  tenet,
                     f32  dt,
             IactusForma* emissa)
{
    _reficere(manus, mores, dt);
    manus->mora = manus->mora > dt ? manus->mora - dt : 0.0f;
    si (manus->telum == TELUM_ARCUS)
    {
        redde _arcum_gradi(manus, mores, forma, tenet, dt, emissa);
    }
    si (!tenet || manus->glandes <= ZEPHYRUM || manus->mora > 0.0f)
    {
        redde FALSUM;
    }
    manus->glandes--;
    manus->mora  = mores->mora;
    *emissa      = *forma;
    redde VERUM;
}
