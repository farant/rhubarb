/*
 * moderamen_introitus.h - via una qua omne captum fontis intrat
 *
 * Fons platformae (et lector plagulae inscriptae) CAPTA tradit: quid
 * moderamen fecerit, ANTE sedes. moderamen_accipere captum in
 * notitiam anuli vertit: conexo sedem dat (moderamen_sedes.h),
 * mutationem sedi eius tribuit, seiuncto sedem vacat. Fons verus et
 * plagula inscripta per hanc viam EANDEM eunt
 * (project-specs/moderamen-spec.md, decretum 19).
 *
 * MANUBRIUM: numerus quo fons moderamen suum nominat (qualiscumque;
 * in macOS locus in tabula fontis). Valet a conexione ad
 * seiunctionem; postea fons eum alii dare potest.
 *
 * Identitas sedis: moderamen_sedilia_identitas(&m->sedilia, sedes).
 *
 * NEGLECTA: captum moderaminis quod sedem non accepit (quintum) aut
 * manubrii ignoti praeteritur; conexio manubrii iam ligati item.
 */

#ifndef MODERAMEN_INTROITUS_H
#define MODERAMEN_INTROITUS_H

/* <aedilis corpus="lib/moderamen_introitus.c"/> */

#include "latina.h"
#include "moderamen.h"
#include "moderamen_sedes.h"

/* quod fons tradit, ante sedes */
nomen structura {
                      s64 tempus_ms;
                      i32 manubrium; /* numerus fontis pro moderamine */
    ModeramenNotitiaGenus genus;
          ModeramenLectio lectio;
       ModeramenIdentitas identitas; /* in CONEXA sola */
} ModeramenCaptum;

nomen structura {
     ModeramenAnulus anulus;
    ModeramenSedilia sedilia;
                 i32 manubria[MODERAMEN_SEDES_MAXIMAE]; /* sedis
                                                         * occupatae */
} Moderamen;

vacuum
moderamen_initiare (
    Moderamen* moderamen);

/*
 * moderamen_accipere - captum unum per sedes in anulum ducere
 *
 * Redde: VERUM si captum sedem habuit et notitia anulo oblata est
 * (anulus plenus eam secundum regulas suas tractat); FALSUM si
 * neglectum
 */
b32
moderamen_accipere (
                   Moderamen* moderamen,
    constans ModeramenCaptum* captum);

#endif /* MODERAMEN_INTROITUS_H */
