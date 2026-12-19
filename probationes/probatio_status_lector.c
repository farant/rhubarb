/* probatio_status_lector.c - facta plagularum verarum
 * (status_lector.h): mensura, tempus, identitas, absentia. Valores
 * contra 'stat' systematis comparati in tools/ferramenta.worklog.md. */
#include "latina.h"
#include "status_lector.h"
#include "credo.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

interior b32
_legere (
    constans character* via,
        StatusPlagulae* status)
{
    constans character* causa;

    causa = NIHIL;
    redde status_lector_legere(via, status, &causa);
}

interior vacuum
_sectio_plagulae (
    CredoContextus* c)
{
         StatusPlagulae  a;
         StatusPlagulae  b;
         StatusPlagulae  iterum;
              character  via_a[MXXIV];
              character  via_b[MXXIV];
     constans character* area;
                    s64  nunc;

    area = credo_area(c);
    CREDO_NECESSE_NON_NIHIL(area);
    sprintf(via_a, "%.900s/a.txt", area);
    sprintf(via_b, "%.900s/b.txt", area);
    /* finis lineae octetus UNUS manet, etiam in Windows */
    CREDO_NECESSE(filum_scribere_literis(via_a, "salve\nmunde\n"));
    CREDO_NECESSE(filum_scribere_literis(via_b, ""));

    CREDO_NECESSE(_legere(via_a, &a));
    CREDO_NECESSE(_legere(via_b, &b));
    CREDO_VERUM(a.mensura == (i64)XII);
    CREDO_VERUM(b.mensura == (i64)ZEPHYRUM);
    CREDO_VERUM(a.inodus != (i64)ZEPHYRUM);
    CREDO_VERUM(a.inodus != b.inodus);
    CREDO_VERUM((a.modus & (i32)0400) != ZEPHYRUM);

    /* modo scripta: intra horam */
    nunc = (s64)time(NIHIL);
    CREDO_VERUM(a.tempus > nunc - (s64)3600);
    CREDO_VERUM(a.tempus < nunc + (s64)3600);

    /* identitas manet contento in loco mutato */
    CREDO_NECESSE(filum_appendere_literis(via_a, "!"));
    CREDO_NECESSE(_legere(via_a, &iterum));
    CREDO_VERUM(iterum.inodus == a.inodus);
    CREDO_VERUM(iterum.mensura == (i64)XIII);
}

interior vacuum
_sectio_directorii (
    CredoContextus* c)
{
         StatusPlagulae  status;
     constans character* area;

    area = credo_area(c);
    CREDO_NECESSE_NON_NIHIL(area);
    CREDO_NECESSE(_legere(area, &status));
    CREDO_VERUM(status.inodus != (i64)ZEPHYRUM);
}

interior vacuum
_sectio_absens (
    CredoContextus* c)
{
         StatusPlagulae  status;
              character  via[MXXIV];
     constans character* causa;

    status.mensura  = (i64)VII;
    causa           = NIHIL;
    sprintf(via, "%.900s/nusquam.txt", credo_area(c));
    CREDO_FALSUM(status_lector_legere(via, &status, &causa));
    CREDO_NON_NIHIL(causa);
    CREDO_VERUM(status.mensura == (i64)VII);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "plagulae", _sectio_plagulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "directorium", _sectio_directorii, NIHIL, NIHIL, NIHIL, NIHIL },
    { "absens", _sectio_absens, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("status_lector", SECTIONES);
}
