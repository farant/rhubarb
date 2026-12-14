/* r2_instrumentum.h - instrumentum bin/r2_situla (aerarium-plan T7):
 * situlae R2 et serae earum ex descriptione.
 *
 *   r2_situla condere VIA      quae desunt creat
 *   r2_situla inspicere VIA    legit et comparat solum
 *
 * VIA: descriptio STML (r2_descriptionem_legere), sine secreto.
 * SIGNUM (tessera administrationis Cloudflare) ex descriptore dato
 * (instrumentum: introitus ordinarius) usque ad finem legitur, spatio
 * albo circumdante dempto; numquam ex argumentis aut ambitu. Usus:
 *
 *   aerarium aperire cloudflare-r2-admin -- r2_situla inspicere VIA
 *
 * EXITUS: 0 omnia congruunt; I differentia aut defectus; II usus malus
 * (verbum ignotum, signum vacuum, nimium aut cum charactere
 * illicito). Usu malo et descriptione mala NULLA petitio mittitur.
 *
 * Logica hic stat (non in tools/r2_situla.c) ut probatio eam cum
 * vectura scripta in processu ipso currat. */
#ifndef R2_INSTRUMENTUM_H
#define R2_INSTRUMENTUM_H

/* <aedilis corpus="lib/r2_instrumentum.c"/> */

#include "latina.h"
#include "chorda_aedificator.h"
#include "piscina.h"
#include "http.h"

#define R2_EXITUS_BENE     ZEPHYRUM
#define R2_EXITUS_DIFFERT  I
#define R2_EXITUS_USUS     II

/* argv[0] nomen instrumenti est. lineae = exitus ordinarius, monita =
 * exitus erroris; vocator ea imprimit. */
integer
r2_instrumentum_currere (
              integer   argc,
            character** argv,
              integer   descriptor_signi,
          HttpVectura   vectura,
    ChordaAedificator*  lineae,
    ChordaAedificator*  monita,
              Piscina*  p);

#endif /* R2_INSTRUMENTUM_H */
