/* statua_concursus.h - facies fere coplanares quae se tegunt
 *
 * Duae facies eodem spectantes, in eodem fere plano et altera super
 * alteram, in pictura CONTENDUNT: profunditates earum aequales sunt,
 * ergo pixela inter eas vacillant dum oculus movetur. Hic ex
 * triangulis ipsis quaeruntur, non oculo.
 *
 * Area communis exacte secatur: triangula in planum axis dominantis
 * proiciuntur, alterum altero secatur, deinde ad fasciam ubi
 * distantia minor data est. Facies quae se in angulo secant ergo
 * fasciam tenuem solam dant, quam area minima excludit.
 *
 * TECTUS est concursus cuius locus intra solidum aliquod iacet: radius a
 * facie exiens faciem eodem spectantem primam offendit (e solido exit).
 * Facies arduae in proiectione, plus XLV gradus versae, hic non
 * numerantur.
 *
 * Statuae in QUIETE sumuntur, nodis non versis (ut statua_structor
 * eas facit): positiones ipsae leguntur.
 */
#ifndef STATUA_CONCURSUS_H
#define STATUA_CONCURSUS_H

/* <aedilis corpus="lib/statua_concursus.c"/> */

#include "latina.h"
#include "piscina.h"
#include "statua.h"
#include "stereometria.h"

nomen structura {
    StereometriaVector locus;      /* medium areae communis */
                   f32 area;       /* in plano axis dominantis */
                   f32 distantia;  /* inter facies, ad locum */
                   s32 axis;       /* 0 x, I y, II z */
                   b32 positiva;   /* secundum axem spectant (axis I:
                                    * sursum) */
                   i32 statuae[II];
                   s32 materiae[II];
                   b32 tectus;     /* intra solidum aut sub solo:
                                    * nemo videt */
} StatuaConcursus;

/*
 * statua_concursus_quaerere - omnes concursus inter statuas et intra
 * eas
 *
 * @statuae:      numerus earum; NIHIL inter eas praeteritur
 * @distantia:    facies propiores contendunt (unitates mundi, > 0)
 * @area_minima:  minores neglegantur (> 0)
 * @exitus:       capacitas eorum; NIHIL licet si capacitas 0
 * @memoria:      FALSUM hic si piscina defecit (numerus tunc nihil
 *                valet); NIHIL non licet
 *
 * Redde: numerus omnium, etiam eorum quos exitus non capit
 */
i32
statua_concursus_quaerere (
                       Piscina* piscina,
      constans Statua* constans* statuae,
                           i32  numerus,
                           f32  distantia,
                           f32  area_minima,
               StatuaConcursus* exitus,
                           i32  capacitas,
                           b32* memoria);

#endif /* STATUA_CONCURSUS_H */
