/* focus_electio.h - ex multis IGNIBUS ET LUCERNIS pauci qui hoc quadro
 * lucent, et quomodo flamma MICET
 *
 * Oppidum aut hypogeum centum lucernas habere potest; pictura octo
 * focos capit (STATUA_PICTRIX_FOCI) et paucorum umbras. Electio per
 * vim ad locum spectatum datam ordinat: fortissimus primus, ergo umbrae
 * (primis datae) fortissimis cadunt. Qui post lusorem abit non saltat:
 * extremi electorum evanescunt dum proximus non electus eos assequitur.
 *
 * Elige per lucem QUIETAM, deinde mica: aliter ordo cum flamma saltat.
 *
 * Purum: tempus et locum vocans dat; idem semper idem.
 *
 * USUS:
 *   n = focus_eligere(omnes, numerus, locus, STATUA_PICTRIX_FOCI,
 *           lux.foci, indices);
 *   per (k ...) focus_micare(&lux.foci[k], FOCUS_CANDELA, indices[k],
 *           tempus);
 *   lux.foci_numerus = n;
 */
#ifndef FOCUS_ELECTIO_H
#define FOCUS_ELECTIO_H

/* <aedilis corpus="lib/focus_electio.c"/> */

#include "latina.h"
#include "statua_pictrix.h"

/* quomodo flamma micet */
enumeratio {
    FOCUS_QUIETUS = 0,   /* fenestra, luna: nihil movetur */
    FOCUS_CANDELA,       /* fere quieta, interdum subsidit */
    FOCUS_TAEDA,         /* fax: ventus eam agitat */
    FOCUS_IGNIS          /* furnus, caminus: lente spirat et crepat */
};

/*
 * focus_eligere
 *
 * @locus: xyz mundi quem lusor spectat (persona, non oculus)
 * @maximum: quot; supra STATUA_PICTRIX_FOCI_MAXIMI cogitur
 * @electi: exitus, maximum loci
 * @indices: unde quisque venerit; NIHIL licet
 *
 * Redde: numerus electorum. Focus sine luce, sine radio aut ultra
 * quadruplum radii a loco non eligitur
 */
i32
focus_eligere (
    constans StatuaPictrixFocus* omnes,
                            i32  numerus,
                   constans f32* locus,
                            i32  maximum,
             StatuaPictrixFocus* electi,
                            i32* indices);

/* vis flammae circa I. @semen: quaeque lucerna suum habeat */
f32
focus_vis (
    s32 genus,
    i32 semen,
    f64 tempus);

/* lucem focus per vim multiplicare et locum eius paulum movere: umbrae
 * cum flamma tremunt */
vacuum
focus_micare (
    StatuaPictrixFocus* focus,
                   s32  genus,
                   i32  semen,
                   f64  tempus);

#endif /* FOCUS_ELECTIO_H */
