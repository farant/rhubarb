/* mercatura.c - vide mercatura.h */

#include "mercatura.h"
#include <stdio.h>
#include <string.h>

#define PROPE      1.6f        /* a medio mercis */
#define NUNTIUS    2.5f        /* secundae */

vacuum
mercatura_aperire (
           Mercatura* m,
    constans Taberna* taberna)
{
    memset(m, ZEPHYRUM, magnitudo(*m));
    m->taberna    = *taberna;
    m->ad_mercem  = MERCATURA_NULLA;
}

interior s32
_proxima (
    constans Mercatura* m,
          constans f32  loca[PECULIUM_MERCES][II],
                   f32  x,
                   f32  z)
{
    s32 proxima  = MERCATURA_NULLA;
    f32 minima   = PROPE * PROPE;
    i32 k;

    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        f32 d_x  = loca[k][ZEPHYRUM] - x;
        f32 d_z  = loca[k][I] - z;
        f32 d    = d_x * d_x + d_z * d_z;

        si (!m->taberna.vendita[k] && d < minima)
        {
            minima   = d;
            proxima  = (s32)k;
        }
    }
    redde proxima;
}

b32
mercatura_gradui (
     Mercatura* m,
  constans f32  loca[PECULIUM_MERCES][II],
           f32  x,
           f32  z,
           f32  dt)
{
    b32 nuntius  = m->nuntii_tempus > 0.0f;
    s32 prior    = m->ad_mercem;

    m->nuntii_tempus  = m->nuntii_tempus > dt ? m->nuntii_tempus - dt
        : 0.0f;
    m->ad_mercem      = _proxima(m, loca, x, z);
    redde prior != m->ad_mercem
        || nuntius != (m->nuntii_tempus > 0.0f);
}

b32
mercatura_emere (
                 Mercatura* m,
                  Peculium* peculium,
    constans PeculiumMores* mores,
                       s32* vita,
                       s32  plena)
{
    PeculiumRes res;

    si (   m->ad_mercem == MERCATURA_NULLA
        || m->taberna.vendita[m->ad_mercem])
    {
        redde FALSUM;
    }
    res               = m->taberna.merx[m->ad_mercem];
    m->res            = res;
    m->nuntii_tempus  = NUNTIUS;
    m->sanus          = res == PECULIUM_REMEDIUM
        && (!vita || *vita >= plena);
    si (m->sanus)
    {
        m->exitus = PECULIUM_NIHIL_EMPTUM;
        redde FALSUM;
    }
    m->desunt  = mores->pretium[res] - peculium->nummi;
    m->exitus  = peculium_emere(peculium, mores, &m->taberna,
        (i32)m->ad_mercem);
    si (m->exitus != PECULIUM_EMPTUM)
    {
        redde FALSUM;
    }
    m->ad_mercem = MERCATURA_NULLA;
    si (res == PECULIUM_REMEDIUM)
    {
        *vita = *vita + mores->remedii_vita > plena ? plena
            : *vita + mores->remedii_vita;
    }
    redde VERUM;
}

i32
mercatura_venditae (
    constans Mercatura* m)
{
    i32 summa = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < PECULIUM_MERCES; k++)
    {
        summa += m->taberna.vendita[k] ? I : ZEPHYRUM;
    }
    redde summa;
}

interior i32
_nuntium (
     constans Mercatura* m,
        MercaturaTextus* textus)
{
    character* linea = textus->lineae[ZEPHYRUM];

    textus->colores[ZEPHYRUM] = MERCATURA_COLOR_MALUS;
    si (m->sanus)
    {
        sprintf(linea, "You are not hurt. Keep your %s.",
            peculium_nummi_titulus(II));
        redde I;
    }
    commutatio (m->exitus)
    {
        casus PECULIUM_EMPTUM:
            textus->colores[ZEPHYRUM] = MERCATURA_COLOR_BONUS;
            sprintf(linea, "%s! %s", peculium_titulus(m->res),
                peculium_descriptio(m->res));
            redde I;
        casus PECULIUM_PAUPER:
            sprintf(linea, "You need %d more %s", m->desunt,
                peculium_nummi_titulus(m->desunt));
            redde I;
        casus PECULIUM_PLENUM:
            strcpy(linea, m->res >= PECULIUM_SPINA
                && m->res <= PECULIUM_FLOS
                ? "You have no pet left to change"
                : "You cannot carry another one");
            redde I;
        casus PECULIUM_NIHIL_EMPTUM:
        ordinarius:
            redde ZEPHYRUM;
    }
}

i32
mercatura_textus (
        constans Mercatura* m,
         constans Peculium* peculium,
    constans PeculiumMores* mores,
           MercaturaTextus* textus)
{
    PeculiumRes res;
            s32 pretium;

    si (m->nuntii_tempus > 0.0f)
    {
        redde _nuntium(m, textus);
    }
    si (m->ad_mercem == MERCATURA_NULLA)
    {
        redde ZEPHYRUM;
    }
    res      = m->taberna.merx[m->ad_mercem];
    pretium  = mores->pretium[res];
    sprintf(textus->lineae[ZEPHYRUM], "%s: %d %s",
        peculium_titulus(res), pretium,
        peculium_nummi_titulus(pretium));
    strcpy(textus->lineae[I], peculium_descriptio(res));
    textus->colores[ZEPHYRUM] = peculium->nummi >= pretium
        ? MERCATURA_COLOR_PRETIUM : MERCATURA_COLOR_MALUS;
    textus->colores[I] = MERCATURA_COLOR_TEXTUS;
    redde II;
}
