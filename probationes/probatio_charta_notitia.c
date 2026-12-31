/* probatio_charta_notitia.c - notitia insulae in lineam et retro;
 * linea laesa nihil dat */

#include "latina.h"
#include "charta_notitia.h"
#include "credo.h"
#include <string.h>

hic_manens character linea[CHARTA_MEMORIAE_LITTERAE];

interior chorda
_ch (
    character* textus)
{
    chorda c;

    c.datum    = (i8*)textus;
    c.mensura  = (i32)strlen(textus);
    redde c;
}

/* notitia -> memoria -> linea -> memoria -> notitia */
interior b32
_redit (
    constans ChartaNotitia* n)
{
    ChartaMemoria a;
    ChartaMemoria b;
    ChartaNotitia m;

    charta_memoriam_condere(&a, n, VII, -512);
    charta_memoriam_scribere(&a, linea);
    redde strlen(linea) < CHARTA_MEMORIAE_LITTERAE
        && charta_memoriam_legere(&b, _ch(linea))
        && memcmp(&a, &b, magnitudo(a)) == ZEPHYRUM
        && charta_memoriam_reddere(&b, VII, -512, &m)
        && memcmp(n, &m, magnitudo(m)) == ZEPHYRUM;
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    ChartaNotitia n;
              i32 k;
              i32 semen = 12345u;

    (vacuum)c;
    charta_notitiam_vacare(&n);
    CREDO_VERUM(_redit(&n));
    CREDO_VERUM(strlen(linea) < XXXII);
    /* nihil bis idem: linea longissima */
    per (k = ZEPHYRUM; k < CHARTA_NOTITIAE_QUADRATA; k++)
    {
        n.quadrata[k] = (i8)(k & III);
    }
    CREDO_VERUM(_redit(&n));
    per (k = ZEPHYRUM; k < CHARTA_NOTITIAE_QUADRATA; k++)
    {
        semen          = semen * 1103515245u + 12345u;
        n.quadrata[k]  = (i8)((semen >> XVI) % 5u > II ? CHARTA_VISUM
            : (semen >> XX) & III);
    }
    CREDO_VERUM(_redit(&n));
}

interior vacuum
_sectio_aliena (
    CredoContextus* c)
{
    ChartaNotitia n;
    ChartaMemoria m;
    ChartaMemoria vacua;
    ChartaNotitia nulla;

    (vacuum)c;
    memset(&vacua, ZEPHYRUM, magnitudo(vacua));
    charta_notitiam_vacare(&nulla);
    charta_notitiam_vacare(&n);
    n.quadrata[C] = CHARTA_INVENTUM;
    charta_memoriam_condere(&m, &n, I, II);
    CREDO_FALSUM(charta_memoriam_reddere(&m, II, II, &n));
    CREDO_VERUM(memcmp(&n, &nulla, magnitudo(n)) == ZEPHYRUM);
    CREDO_FALSUM(charta_memoriam_reddere(&m, I, III, &n));
    CREDO_FALSUM(charta_memoriam_reddere(&vacua, ZEPHYRUM, ZEPHYRUM,
        &n));
    /* sine notis linea vacua */
    charta_memoriam_scribere(&vacua, linea);
    CREDO_VERUM(linea[ZEPHYRUM] == '\0');
}

interior vacuum
_sectio_laesa (
    CredoContextus* c)
{
    hic_manens character pravae[VIII][LXIV] = {
        "", "1 7", "2 7 256 18496a", "1 7 256 18495a", "1 7 256 18497a",
        "1 7 256 18495ae", "1 7 256 99999999999999a", "1 7 256 18496"
    };
    ChartaMemoria m;
    ChartaMemoria vacua;
              i32 k;

    (vacuum)c;
    memset(&vacua, ZEPHYRUM, magnitudo(vacua));
    per (k = ZEPHYRUM; k < VIII; k++)
    {
        memset(&m, 0x5a, magnitudo(m));
        CREDO_FALSUM(charta_memoriam_legere(&m, _ch(pravae[k])));
        CREDO_VERUM(memcmp(&m, &vacua, magnitudo(m)) == ZEPHYRUM);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aliena", _sectio_aliena, NIHIL, NIHIL, NIHIL, NIHIL },
    { "laesa", _sectio_laesa, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("charta_notitia", SECTIONES);
}
