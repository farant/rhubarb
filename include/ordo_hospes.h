/* ordo_hospes.h - quod ordo cursuum (ordo_cursuum.h) a systemate
 * poscit: custos a vocante solutus, cursus cum arbore processuum sua,
 * sera vetus communis.
 *
 * Corpora: lib/ordo_hospes_posix.c, lib/ordo_hospes_windows.c.
 *
 * LEX PRINCIPALIS: si custos moritur, quacumque causa, cursus eius cum
 * omni prole moritur et tessera eius TUM demum libera videtur.
 *   Windows  objectum operis KILL_ON_JOB_CLOSE (nucleus ipse).
 *   POSIX    cursus sessionem propriam habet (setsid); processus parvus
 *            'vigil' fistulam custodis audit: fistula clausa sine verbo
 *            = custos periit, vigil sessionem occidit. Vigil seras
 *            custodis per fork tenet, ergo tessera viva manet donec
 *            finierit. Proles quae ipsa setsid vocavit effugit. */
#ifndef ORDO_HOSPES_H
#define ORDO_HOSPES_H

#include "latina.h"
#include "piscina.h"

nomen structura OrdoProles OrdoProles;

/* Flumina nuda octetorum (Windows: nullus CR additur) */
vacuum
ordo_hospes_parare (
    vacuum);

/* Programma hoc ipsum cum argumentis datis incipere, a vocante, a
 * terminali, a nexu ssh solutum, fluminibus vacuis; directorium et
 * ambitus hereditantur. FALSUM si defecit. *solutus_out FALSUM: currit
 * quidem, sed opus vocantis (job) eum tenet et cum eo mori potest. */
b32
ordo_hospes_solvere (
    constans character* via_programmatis,
    constans character* mandatum,
    constans character* argumentum,
                   b32* solutus_out);

/* Processus MEDIUS (Windows solum; mandatum '-medius' programmatis):
 * custodem gignit et statim exit. Exitus: ZEPHYRUM solutus, I in opere
 * manet quod eum occidere potest, II defectus. */
s32
ordo_hospes_medius (
    constans character* via_programmatis,
    constans character* mandatum,
    constans character* argumentum);

/* Cursum incipere; stdin vacuus. argumenta: viae et verba sine
 * virgulis duplicibus. opus: nomen quo custodes ceteri arborem cursus
 * agnoscunt (ordo_hospes_ludum_quaerere; POSIX neglegit). NIHIL si
 * defecit. */
OrdoProles*
ordo_hospes_incipere (
    constans character* constans* argumenta,
             constans character*  via_effusionis,
             constans character*  via_errati,
             constans character*  opus,
                         Piscina* piscina);

/* VERUM cum finivit; *codex_out exitus (signo occisus: 128 + signum) */
b32
ordo_hospes_finitum (
    OrdoProles* proles,
           i32* codex_out);

/* Tempus processoris quod arbor cursus adhuc consumpsit (finiti
 * inclusi), in millesimis secundae; -I si ignotum (POSIX semper). */
s64
ordo_hospes_labor (
    OrdoProles* proles);

/* Arborem monere (POSIX: SIGTERM) aut, si vi, occidere. Windows
 * monitum non habet: semper vi. */
vacuum
ordo_hospes_terminare (
    OrdoProles* proles,
           b32  vi);

/* Post finem: reliqui arboris (ad I secundam exspectati) occiduntur;
 * numerus eorum redditur. Vigil dimittitur. */
i32
ordo_hospes_claudere (
    OrdoProles* proles);

/* SERA VETUS (tools/sera_machinae.sh, flock): cursus gravis eam solus
 * tenet, leves communiter, ergo vocantes veteres et novi se excludunt.
 * Reddit descriptorem, -I si alius tenet. In Windows sera vetus
 * numquam cucurrit (python deest): semper ZEPHYRUM. */
integer
ordo_hospes_veterem_capere (
    constans character* via,
                   b32  communis,
    constans character* textus);

vacuum
ordo_hospes_veterem_solvere (
    integer descriptor,
        b32 communis);

/* Plagula quae crescit: aperire (-I defectus), partem novam legere
 * (ZEPHYRUM = nihil adhuc), in stdout (I) aut stderr (II) scribere. */
integer
ordo_hospes_plagulam_aperire (
    constans character* via);

s32
ordo_hospes_partem_legere (
      integer  descriptor,
    character* capsa,
          i32  capax);

b32
ordo_hospes_scribere (
               integer  flumen,
    constans character* capsa,
                   i32  numerus);

/* classis fenestrarum domus (lib/fenestra_windows.c) */
#define ORDO_LUDORUM_CLASSIS "rhubarb_fenestra"

/* programma, NUL incluso */
#define ORDO_PROGRAMMA_MAXIMUM LXIV

/* Estne fenestra VISIBILIS classis datae, cuius processus in nullo
 * operum (nomina, NIHIL-terminata) currit? Solum spectat: nullus
 * nuntius fenestrae mittitur, focus non mutatur. In filo proprio, ad
 * II secundas. FALSUM = inspectio defecit aut (POSIX) non est. */
b32
ordo_hospes_ludum_quaerere (
             constans character*  classis,
    constans character* constans* opera,
                             b32* apertus_out,
                             b32* in_fronte_out,
                       character* programma_out);

#endif /* ORDO_HOSPES_H */
