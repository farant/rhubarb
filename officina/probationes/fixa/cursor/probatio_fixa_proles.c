/* probatio_fixa_proles.c - fixtura cursoris (M5b I.4)
 *
 * Halitus in prole furcata honeste finiri debet (spec B2): numquam
 * transitus falsus. Suita CONSULTO FRACTA est - nativa et
 * interpretata eodem modo:
 *   - CREDO_RUIT_CUM scriptionis ad NIHIL, SIGSEGV: transit;
 *   - CREDO_RUIT_CUM abort(), SIGABRT: transit;
 *   - CREDO_NON_RUIT exit(III): transit (exitus normalis);
 *   - CREDO_NON_RUIT scriptionis ad NIHIL: FRACTA (Receptus SEGV).
 * Linea in filio impressa ('in filio') numquam apparet: filius sine
 * purgatione fluminum finitur. Effusio nativa:
 * probatio_fixa_proles.stdout iuxta (./officina/captare.sh -fixa).
 */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include <stdio.h>
#include <stdlib.h>
#include <signal.h>

/* volatilis: optimizator scriptionem indefinitam delere nequit
 * (vide probationes/probatio_credo_processus.c) */
interior vacuum
_scribere_ad_nihil (
    integer* p)
{
    integer* volatilis opacus = p;

    imprimere("in filio\n");
    *opacus = XI;
}

interior vacuum
_sectio_ruinae_exspectatae (
    CredoContextus* c)
{
    (vacuum)c;
    imprimere("ante ruinam\n");
    CREDO_RUIT_CUM (_scribere_ad_nihil((integer*)NIHIL), SIGSEGV);
    CREDO_RUIT_CUM (abort(), SIGABRT);
    imprimere("post ruinam\n");
}

interior vacuum
_sectio_exitus (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_NON_RUIT (exit(III));
    CREDO_NON_RUIT (exit(ZEPHYRUM));
}

interior vacuum
_sectio_ruinae_inopinatae (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_NON_RUIT (_scribere_ad_nihil((integer*)NIHIL));
    imprimere("post fracturam\n");
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "ruinae exspectatae", _sectio_ruinae_exspectatae, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "exitus", _sectio_exitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ruina inopinata", _sectio_ruinae_inopinatae, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("fixa_proles", SECTIONES);
}
