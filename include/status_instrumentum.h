/* status_instrumentum.h - quae bin/ferramenta status AGIT: quae
 * systema de plagulis novit, campis nominatis loco formae 'stat' (quae
 * in BSD et GNU differt).
 *
 *   ferramenta status -inodus -via plagula...
 *   ferramenta status -via -inodus -tempus -mensura plagula...
 *
 * Campi ordine dato, spatio divisi, linea una per plagulam, ordine
 * argumentorum:
 *   -via      via ut data est
 *   -inodus   numerus inodi
 *   -tempus   tempus mutationis (secundae ab epocha)
 *   -mensura  octeti
 *   -modus    licentiae, octalis sine zephyro praeeunte ("600")
 *
 * Nexus symbolici sequuntur (plagula ipsa, non nexus). Plagula absens
 * in nuntio nominatur, ceterae scribuntur, reditus NON. */
#ifndef STATUS_INSTRUMENTUM_H
#define STATUS_INSTRUMENTUM_H

/* <aedilis corpus="lib/status_instrumentum.c"/> */

#include "latina.h"
#include "chorda.h"
#include "piscina.h"

#define STATUS_INSTRUMENTUM_BENE  ZEPHYRUM
#define STATUS_INSTRUMENTUM_NON   I
#define STATUS_INSTRUMENTUM_USUS  II

nomen structura {
    i64 inodus;
    i64 mensura;
    s64 tempus;
    i32 modus;      /* licentiae solae, sine genere plagulae */
} StatusPlagulae;

/* FALSUM cum causa si via legi nequit */
nomen b32 (*StatusLector)(
    constans character*  via,
         StatusPlagulae* status,
    constans character** causa);

s32
status_instrumentum_exsequi (
                        integer   numerus,
    constans character* constans* verba,
                   StatusLector   lector,
                          chorda* exitus,
                          chorda* nuntius,
                         Piscina* piscina);

#endif /* STATUS_INSTRUMENTUM_H */
