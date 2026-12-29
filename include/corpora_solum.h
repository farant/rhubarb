/*
 * corpora_solum.h - corpora rigida: solum planum cum foramine rotundo
 *
 * Planum infinitum y = altitudo, in quo circulus unus patet. Infra
 * oram paries est qui deorsum paulum recedit, ne quid ibi haereat.
 * Nihil in partes secatur: tactus ex centro et radio circuli
 * computantur, ideo nullae commissurae sunt quibus corpus offendat.
 *
 * TRES TACTUS, quodque punctum per se:
 *   PLANUM  angulus extra circulum: sursum pellitur. Terra stat etiam
 *           cum foramen movetur, ergo foramen nihil frictione trahit.
 *   ORA     costa super oram transiens: pellitur ad costam et ad oram
 *           recta, inter sursum et medium versus.
 *   PARIES  angulus infra oram: medium versus; paries cum foramine
 *           movetur.
 * Angulus intra terram iuxta oram via breviore expellitur.
 *
 * Ora a corpore visa cava est: solidum planum eam angulis et costis
 * solis tangit, numquam media facie. Ideo tactus hi omnes sunt.
 *
 * Modulus nescit cur foramen pateat: ludus id regit.
 *
 * ARITHMETICA: + - * / sqrt solum. Nulla allocatio.
 */

#ifndef CORPORA_SOLUM_H
#define CORPORA_SOLUM_H

/* <aedilis corpus="lib/corpora_solum.c"/> */

#include "latina.h"
#include "corpora_forma.h"
#include "stereometria.h"

#define CORPORA_SOLI_PLANA_MAXIMA    VIII
#define CORPORA_SOLI_LATERA_MAXIMA   VIII    /* ora et paries */
#define CORPORA_SOLI_PUNCTA_MAXIMA   XVI

/* foramen nunc, et quo eat */
nomen structura {
    f32 x;             /* centrum */
    f32 z;
    f32 radius;        /* ZEPHYRUM: clausum */
    f32 velocitas_x;   /* metra per secundam */
    f32 velocitas_z;
    f32 accretio;      /* radii, metra per secundam */
} CorporaForamen;

nomen structura {
              f32 altitudo;
              f32 recessus;  /* paries: metra per metrum altitudinis */
   CorporaForamen foramen;
} CorporaSolum;

/* ordo in fructu: plana prima */
nomen enumeratio {
    CORPORA_SOLI_PLANUM = ZEPHYRUM,
    CORPORA_SOLI_ORA,
    CORPORA_SOLI_PARIES,
    CORPORA_SOLI_CLIVUS       /* corpora_clivus.h */
} CorporaSoliPars;

/* motus corporis: tactus proximi gradus praevidentur */
nomen structura {
    StereometriaVector centrum;
    StereometriaVector velocitas;
    StereometriaVector angularis;
                   f32 tempus;      /* gradus */
} CorporaSoliMotus;

nomen structura {
     StereometriaVector locus;
     StereometriaVector normalis;      /* unitaria, a solo ad corpus */
                    f32 profunditas;   /* negativa: spatium */
                    f32 celeritas;     /* soli secundum normalem */
                    i32 vestigium;     /* idem dum partes eaedem */
        CorporaSoliPars pars;
                    i32 genus;         /* CLIVI: superficiei */
} CorporaSoliPunctum;

nomen structura {
                   i32 punctorum;
                   i32 planorum;       /* prima tot PLANA sunt */
    CorporaSoliPunctum puncta[CORPORA_SOLI_PUNCTA_MAXIMA];
} CorporaSoliTactus;

/*
 * corpora_solum_quaerere - ubi forma solum tangat
 *
 * @margo: puncta longius distantia abiciuntur, nisi motu intra
 *         gradum perveniunt
 * @motus: NIHIL = quietum
 *
 * Redde: VERUM si punctum unum aut plura
 */
b32
corpora_solum_quaerere (
        constans CorporaSolum* solum,
        constans CorporaForma* forma,
        constans CorporaSitus* situs,
    constans CorporaSoliMotus* motus,
                          f32  margo,
            CorporaSoliTactus* tactus);

/* capsa foramen eiusque oram attingit? (altitudine neglecta infra) */
b32
corpora_solum_attingit (
     constans CorporaSolum* solum,
     constans CorporaCapsa* capsa,
                       f32  margo);

/* ex punctis plani unius summum CORPORA_SOLI_PLANA_MAXIMA eligere quae
 * corpus tenent: indices in @electa. Redde: numerum */
i32
corpora_soli_plana_eligere (
    constans CorporaSoliPunctum* plana,
                            i32  planorum,
                            i32* electa);

#endif /* CORPORA_SOLUM_H */
