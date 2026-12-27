/* <aedilis corpus="lib/cadentia.c"/> */
/* cadentia.h - res cadentes: mores nivis, pluviae, foliorum et recepta
 * particularum quae ex eis fiunt
 *
 * Numeri soli et functiones purae: particulas vocans ipse creat,
 * emittit, promovet (particulae.h), et ubi quando cadant ipse decernit.
 *
 * USUS:
 *   mores  = cadentia_mores_ordinarii();
 *   recepta = cadentia_nivis_receptum(&mores);
 *   particulae_emittere(particulae, &recepta, x, y, z, n, NIHIL);
 */

#ifndef CADENTIA_H
#define CADENTIA_H

#include "latina.h"
#include "particulae.h"

/* genera particularum: nix, quattuor colores foliorum, pluvia */
#define CADENS_NIX       ZEPHYRUM
#define CADENS_FOLIUM    I
#define CADENS_PLUVIA    V
#define CADENTIA_GENERA  VI

/* campi omnes quattuor octetorum (nullum foramen): mores per memcmp
 * conferri possunt */
nomen structura {
    /* nix */
    i32 nivis_numerus;      /* flocci simul vivi in nive plena */
    f32 nivis_casus;        /* celeritas ultima, unitates per
                             * secundam */
    f32 nivis_mensura;      /* flocci mensura summa */
    f32 nivis_ventus;       /* quam cito ventus floccos trahat */
    f32 nivis_fluctus;      /* celeritas qua huc illuc feruntur */
    f32 nivis_arca;         /* dimidium latus arcae circa personam */
    /* pluvia */
    i32 pluviae_numerus;    /* guttae simul vivae in imbre pleno */
    f32 pluviae_casus;      /* celeritas, unitates per secundam */
    f32 pluviae_latitudo;   /* lineae guttae */
    f32 pluviae_longitudo;
    f32 pluviae_ventus;     /* celeritas lateralis pro vento I */
    f32 pluviae_arca;
    /* folia */
    f32 foliorum_copia;     /* cellae temptatae per secundam */
    f32 foliorum_excussio;  /* copia addita pro vento I (pars copiae) */
    f32 foliorum_casus;     /* celeritas ultima */
    f32 foliorum_mensura;
    f32 foliorum_vita;      /* secundae, maxima; iacentia quoque */
    f32 foliorum_ventus;
    f32 foliorum_gyrus;     /* gradus per secundam, summus */
    f32 foliorum_fluctus;
    f32 foliorum_arca;
} CadentiaMores;

CadentiaMores
cadentia_mores_ordinarii (
    vacuum);

/* floccus */
ParticulaeRecepta
cadentia_nivis_receptum (
    constans CadentiaMores* mores);

/* celeritas lateralis (x, z) guttarum in @ventus scaenae */
vacuum
cadentia_pluviae_tractus (
    constans CadentiaMores* mores,
                       f32  ventus,
                       f32* tractus);

/* gutta: recta et celeriter cadit, @tractu inclinata, sine fluctu; per
 * solum transit et sub eo latet */
ParticulaeRecepta
cadentia_pluviae_receptum (
    constans CadentiaMores* mores,
              constans f32* tractus);

/* folium: in solo sistit et ibi perit. @genus: CADENS_FOLIUM .. + III;
 * @radius: coronae unde cadit */
ParticulaeRecepta
cadentia_folii_receptum (
    constans CadentiaMores* mores,
                       s32  genus,
                       f32  radius);

/* quot cellae arborum his @secundis in hoc @vento temptandae sint */
f32
cadentia_foliorum_cellae (
    constans CadentiaMores* mores,
                       f32  secundae,
                       f32  ventus);

#endif /* CADENTIA_H */
