/* probatio_status_instrumentum.c - quae bin/ferramenta status agit:
 * campi plagularum nominati (status_instrumentum.h). Systema hic fictum
 * est; valores veri contra 'stat' comparantur (worklog). */
#include "latina.h"
#include "status_instrumentum.h"
#include "credo.h"
#include <string.h>

/* 'a' valores parvi; 'b' ultra XXXII bitos et ante epocham; ceterae
 * desunt */
interior b32
_lector_fictus (
     constans character*  via,
         StatusPlagulae*  status,
     constans character** causa)
{
    si (strcmp(via, "a") == ZEPHYRUM)
    {
        status->inodus   = (i64)XLII;
        status->mensura  = (i64)ZEPHYRUM;
        status->tempus   = (s64)1765800000;
        status->modus    = (i32)0600;
        redde VERUM;
    }
    si (strcmp(via, "b") == ZEPHYRUM)
    {
        /* 2^64 - 1 et 3 * 2^32 */
        status->inodus   = ~(i64)ZEPHYRUM;
        status->mensura  = (i64)III << XXXII;
        status->tempus   = -(s64)V;
        status->modus    = (i32)04755;
        redde VERUM;
    }
    *causa = "deest";
    redde FALSUM;
}

interior vacuum
_sectio_campi (
    CredoContextus* c)
{
    constans character* constans omnes[]   = { "-via", "-inodus",
        "-tempus", "-mensura", "-modus", "a", "b" };
    constans character* constans ordine[]  = { "-inodus", "-via", "b",
        "a" };
    constans character* constans solus[]   = { "-modus", "a" };
                        chorda  exitus;
                        chorda  nuntius;
                       Piscina* p;

    p = c->piscina;
    CREDO_AEQUALIS_S32(status_instrumentum_exsequi(VII, omnes,
        _lector_fictus, &exitus, &nuntius, p),
        STATUS_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
        "a 42 1765800000 0 600\n"
        "b 18446744073709551615 -5 12884901888 4755\n");
    CREDO_AEQUALIS_I32(nuntius.mensura, ZEPHYRUM);

    CREDO_AEQUALIS_S32(status_instrumentum_exsequi(IV, ordine,
        _lector_fictus, &exitus, &nuntius, p),
        STATUS_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
        "18446744073709551615 b\n42 a\n");

    CREDO_AEQUALIS_S32(status_instrumentum_exsequi(II, solus,
        _lector_fictus, &exitus, &nuntius, p),
        STATUS_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "600\n");
}

interior vacuum
_sectio_defectus (
    CredoContextus* c)
{
    constans character* constans mixta[]        = { "-via", "deest.o",
        "a" };
    constans character* constans sine_campo[]  = { "a" };
    constans character* constans sine_via[]    = { "-via" };
    constans character* constans ignotus[]     = { "-forma", "a" };
                        chorda  exitus;
                        chorda  nuntius;
                       Piscina* p;

    p = c->piscina;
    /* ceterae scribuntur, reditus tamen NON */
    CREDO_AEQUALIS_S32(status_instrumentum_exsequi(III, mixta,
        _lector_fictus, &exitus, &nuntius, p),
        STATUS_INSTRUMENTUM_NON);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "a\n");
    CREDO_CHORDA_AEQUALIS_LITERIS(nuntius, "status: deest.o: deest\n");

    CREDO_AEQUALIS_S32(status_instrumentum_exsequi(I, sine_campo,
        _lector_fictus, &exitus, &nuntius, p),
        STATUS_INSTRUMENTUM_USUS);
    CREDO_AEQUALIS_S32(status_instrumentum_exsequi(I, sine_via,
        _lector_fictus, &exitus, &nuntius, p),
        STATUS_INSTRUMENTUM_USUS);
    CREDO_AEQUALIS_S32(status_instrumentum_exsequi(II, ignotus,
        _lector_fictus, &exitus, &nuntius, p),
        STATUS_INSTRUMENTUM_USUS);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "campi", _sectio_campi, NIHIL, NIHIL, NIHIL, NIHIL },
    { "defectus", _sectio_defectus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("status_instrumentum", SECTIONES);
}
