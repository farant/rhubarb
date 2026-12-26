/* diurnum.h - Dies et nox: ex HORA diei lux scaenae
 *
 * Functio pura: hora (0 ad 24) dat situm solis in caelo et ex eo
 * omnes colores quos pictor lucis (statua_pictrix) per quadrum
 * accipit - lux solis aut lunae, lux caeli et humi, caelum pictum,
 * nebula, expositio, stellae. Nullus status, nulla machina graphica.
 *
 * CAELUM: sol hora VI ad orientem (+x) oritur, meridie altissimus
 * (ad meridiem, +z, inclinatus), hora XVIII ad occidentem occidit.
 * Luna soli semper opposita est. Dies et nox pares.
 *
 * MERIDIE lux eadem est ac statua_pictrix_lux_ordinaria (praeter
 * discum caeli), ut scaena sine horologio et scaena meridiana
 * colores eosdem habeant.
 *
 * USUS:
 *   DiurnumStatus d = diurnum_status(hora);
 *   oculus.lux = d.ad_lucem;
 *   statua_pictrix_scaenam_pingere(sp, ..., &d.lux, &numeri);
 *   hora = diurnum_promovere(hora, secundae, DC);
 */
/* <aedilis corpus="lib/diurnum.c"/> */
#ifndef DIURNUM_H
#define DIURNUM_H

#include "latina.h"
#include "statua_pictrix.h"
#include "stereometria.h"

/* sinus altitudinis infra quem directio LUCIS non descendit: sol
 * humilis umbras sine fine extenderet. Discus caeli locum verum
 * tenet (lux.astrum) */
#define DIURNUM_LUCIS_INFIMA 0.2f

nomen structura {
      StatuaPictrixLux lux;
    /* ad lucem quae facies illuminat (sol aut luna), in mundo,
     * longitudo I, y saltem DIURNUM_LUCIS_INFIMA */
    StereometriaVector ad_lucem;
    /* ad solem verum, longitudo I; nocte sub horizonte */
    StereometriaVector ad_solem;
    /* sinus altitudinis solis: I summo, 0 in horizonte */
                   f32 elevatio;
    /* VERUM: luna lucet, non sol */
                   b32 nox;
} DiurnumStatus;

/* hora quaelibet (etiam negativa aut supra XXIV) in [0, XXIV)
 * reducitur */
DiurnumStatus
diurnum_status (
    f32 hora);

/* hora post 'secundae' temporis veri, si dies totus 'dies_secundae'
 * durat; in [0, XXIV) reducta. dies_secundae non positivae: hora
 * immutata (reducta) */
f32
diurnum_promovere (
    f32 hora,
    f32 secundae,
    f32 dies_secundae);

#endif /* DIURNUM_H */
