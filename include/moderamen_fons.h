/*
 * moderamen_fons.h - fons platformae: moderamina viva in Moderamen
 *
 * SUTURA SUGGESTUS (project-specs/moderamen-spec.md, decretum 19,
 * unitas V): supra hanc nemo platformam novit. Fons conexiones,
 * seiunctiones et mutationes platformae in CAPTA vertit et per
 * moderamen_accipere (moderamen_introitus.h) ducit - viam EANDEM qua
 * plagula inscripta relegitur. Corpora, variantes aedilis (macos
 * posix; windows):
 *   - macOS (lib/moderamen_fons_macos.m): GameController. Captum
 *     intrat cum ansa cursus fili principalis vertitur; colligere
 *     eam vertit. Tempus horologii nostri (fenestra_tempus_ms) in
 *     momento quo platforma nuntiat. Signum stabile nullum; bulla
 *     DOMUS solum si systema eam dat (in Xbox non dat).
 *   - Windows (lib/moderamen_fons_windows.c): XInput, interrogata.
 *     colligere de quoque loco quaerit (pars pura:
 *     moderamen_fons_xinput.h); locus vacuus semel per secundam.
 *     in_fundo neglegitur (semper legit). Titulus "XInput", signum
 *     stabile nullum, bulla DOMUS numquam.
 *   - ceteri (lib/moderamen_fons_posix.c): aperire NIHIL reddit.
 *
 * FILUM: omnia in filo principali vocanda. Anulus in filo vocantis
 * solo scribitur.
 *
 * UNUS fons per processum; aperire alterum NIHIL reddit.
 *
 * USUS:
 *   Moderamen m;
 *   moderamen_initiare(&m);
 *   fons = moderamen_fons_aperire(&m, piscina, VERUM);
 *   quoque quadro:
 *     moderamen_fons_colligere(fons);
 *     dum (moderamen_anulus_haurire(&m.anulus, &notitia)) { ... }
 *   moderamen_fons_claudere(fons);
 */

#ifndef MODERAMEN_FONS_H
#define MODERAMEN_FONS_H

#include "latina.h"
#include "piscina.h"
#include "moderamen_introitus.h"

nomen structura ModeramenFons ModeramenFons;

/* Captum quodque, ANTE moderamen_accipere (inscriptor capta ante
 * sedes servat) */
nomen vacuum (*ModeramenAuscultator) (
    constans ModeramenCaptum* captum,
                      vacuum* contextus);

/*
 * moderamen_fons_aperire - fontem platformae aperire
 *
 * @moderamen: quo capta ducuntur; vivere debet donec fons clauditur
 * @piscina:   fons ex ea allocatur (semel; postea nulla allocatio)
 * @in_fundo:  VERUM = legit etiam cum alia applicatio ante est
 *
 * Nihil hic ducitur: moderamina iam conexa in colligere primo
 * intrant (ut auscultator prius poni possit).
 *
 * Redde: fons, aut NIHIL si platforma moderamina non legit, fons
 * iam apertus est, aut argumentum NIHIL
 */
ModeramenFons*
moderamen_fons_aperire (
    Moderamen* moderamen,
      Piscina* piscina,
          b32  in_fundo);

/*
 * moderamen_fons_colligere - quidquid platforma habet in moderamen
 * ducere
 *
 * Semel per quadrum, ante anulum hauriendum. Numquam exspectat.
 */
vacuum
moderamen_fons_colligere (
    ModeramenFons* fons);

/*
 * moderamen_fons_auscultare - auscultatorem ponere (NIHIL = tollere)
 *
 * Unus solus; novus priorem substituit.
 */
vacuum
moderamen_fons_auscultare (
           ModeramenFons* fons,
    ModeramenAuscultator  auscultator,
                  vacuum* contextus);

/*
 * moderamen_fons_claudere - fontem claudere
 *
 * Moderamina adhuc conexa SEIUNCTA nuntiantur (per auscultatorem et
 * in moderamen), ne sedes occupatae sine fonte maneant. Memoria
 * piscinae manet.
 */
vacuum
moderamen_fons_claudere (
    ModeramenFons* fons);

#endif /* MODERAMEN_FONS_H */
