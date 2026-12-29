/* saltator_mores.h - MORES SALTATORIS: omnes numeri quibus motus et
 * oculus ludi temperantur
 *
 * Unitates mundi (corpus lusoris circa 1.6 altum) et secundae. Saltus
 * per id quod videtur datur - altitudo et tempus ad summum - non per
 * gravitatem: gravitas et vis initialis inde sequuntur.
 * In tabula communi: saltator_constitutio.h.
 */
#ifndef SALTATOR_MORES_H
#define SALTATOR_MORES_H

/* <aedilis corpus="lib/saltator_mores.c"/> */

#include "latina.h"

nomen structura {
    /* cursus */
    f32 celeritas;            /* summa in plano */
    f32 acceleratio;          /* in solo, versus voluntatem */
    f32 frictio;              /* in solo, sine voluntate aut contra */
    f32 acceleratio_aeris;
    f32 frictio_aeris;
    /* saltus */
    f32 saltus_altitudo;      /* clave tenta */
    f32 saltus_tempus;        /* a solo ad summum */
    f32 saltus_incisio;       /* 0 .. 1: pars vis quae manet cum clavis
                               * ante summum liberatur */
    f32 lapsus_gravitas;      /* gravitas descendentis, multiplicator */
    f32 lapsus_maximus;       /* celeritas descendendi summa */
    f32 summi_celeritas;      /* infra hanc 'ad summum' est */
    f32 summi_gravitas;       /* ibi gravitas, clave tenta */
    f32 mora_marginis;        /* post marginem saltus adhuc licet */
    f32 mora_saltus;          /* clavis paulo ante solum pressa valet */
    s32 saltus_aeris;         /* quot in aere, antequam solum tangat */
    /* venia: 0 nihil condonat */
    f32 venia_anguli;         /* caput angulum tangit: tantum latus
                               * datur */
    f32 venia_marginis;       /* pes tantum infra marginem: ascendit */
    f32 venia_soli;           /* secundae: solum tam prope est ut clavis
                               * illud exspectet, non in aere saliat */
    f32 venia_periculi;       /* pericula tanto angustiora */
    f32 venia_nummi;          /* nummi tanto latiores */
    f32 vectoris_impetus;     /* pars motus vectoris quam saltus fert */
    /* oculus lateralis */
    f32 oculi_distantia;
    f32 oculi_campus;         /* angulus verticalis, gradus */
    f32 oculi_altitudo;       /* supra pedes lusoris */
    f32 oculi_zona;           /* dimidium spatii sine motu */
    f32 oculi_praevisio;      /* quantum ante lusorem spectet */
    f32 oculi_celeritas;      /* sequendi, per secundam: horizontalis */
    f32 oculi_celeritas_verticalis;
    f32 oculi_limes_verticalis;  /* ultra hoc et volantem sequitur */
    f32 oculi_despectus;      /* deorsum tenta in solo: tantum infra */
} SaltatorMores;

SaltatorMores
saltator_mores_ordinarii (vacuum);

#endif /* SALTATOR_MORES_H */
