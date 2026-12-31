/* probatio_passus_fixus.c - Passus fixus: tempus ex quadris, index
 * capturarum, finis cursus, viae imaginum. */

#include "latina.h"
#include "credo.h"
#include "passus_fixus.h"
#include <stdio.h>
#include <string.h>

interior vacuum
_sectio_tempus (
    CredoContextus* c)
{
    PassusFixus p;
            i32 k;

    (vacuum)c;
    CREDO_GRADUS("ante quadrum primum: initium");
    CREDO_VERUM(passus_fixus_initiare(&p, PASSUS_FIXUS_ORDINARIUS));
    CREDO_VERUM(p.activus);
    CREDO_VERUM(p.quadrum == ZEPHYRUM);
    CREDO_VERUM(p.nunc == PASSUS_FIXUS_INITIUM);

    CREDO_GRADUS("quadrum quodque idem addit");
    per (k = I; k <= M; k++)
    {
        CREDO_VERUM(passus_fixus_promovere(&p) == XVI);
        CREDO_VERUM(p.quadrum == k);
        CREDO_VERUM(p.nunc == PASSUS_FIXUS_INITIUM + (s64)k * XVI);
    }

    CREDO_GRADUS("passus alius");
    CREDO_VERUM(passus_fixus_initiare(&p, XXXIII));
    CREDO_VERUM(passus_fixus_promovere(&p) == XXXIII);
    CREDO_VERUM(p.nunc == PASSUS_FIXUS_INITIUM + XXXIII);

    CREDO_GRADUS("limites passus");
    CREDO_VERUM(passus_fixus_initiare(&p, I));
    CREDO_VERUM(passus_fixus_initiare(&p, PASSUS_FIXUS_MAXIMUS));
    CREDO_FALSUM(passus_fixus_initiare(&p, ZEPHYRUM));
    CREDO_FALSUM(p.activus);
    CREDO_FALSUM(passus_fixus_initiare(&p, -I));
    CREDO_FALSUM(passus_fixus_initiare(&p, PASSUS_FIXUS_MAXIMUS + I));
    CREDO_FALSUM(p.activus);

    CREDO_GRADUS("structura nullata non agit");
    memset(&p, ZEPHYRUM, magnitudo(p));
    CREDO_VERUM(passus_fixus_promovere(&p) == ZEPHYRUM);
    CREDO_VERUM(p.quadrum == ZEPHYRUM);
    CREDO_FALSUM(passus_fixus_capiendum(&p));
    CREDO_FALSUM(passus_fixus_finitum(&p));
}

interior vacuum
_sectio_capturae (
    CredoContextus* c)
{
    PassusFixus p;
      character textus[VIII * M];
            i32 captae = ZEPHYRUM;
            i32 k;

    (vacuum)c;
    CREDO_GRADUS("index lectus: haec quadra sola capiuntur");
    CREDO_VERUM(passus_fixus_initiare(&p, XVI));
    CREDO_VERUM(passus_fixus_capturas_legere(&p, "1,30,120"));
    CREDO_VERUM(p.capturarum == III);
    CREDO_FALSUM(passus_fixus_capiendum(&p));
    per (k = I; k <= CXX; k++)
    {
        (vacuum)passus_fixus_promovere(&p);
        CREDO_VERUM(passus_fixus_capiendum(&p)
            == (k == I || k == XXX || k == CXX));
        captae += passus_fixus_capiendum(&p) ? I : ZEPHYRUM;
    }
    CREDO_VERUM(captae == III);

    CREDO_GRADUS("textus pravus: index prior manet");
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, ""));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "0"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "-3"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "5,"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, ",5"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "5,,6"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "5, 6"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "5;6"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "6,5"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "5,5"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "1000001"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p,
        "99999999999999999999"));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, NIHIL));
    CREDO_VERUM(p.capturarum == III);
    CREDO_VERUM(p.capturae[II] == CXX);

    CREDO_GRADUS("maxima intrant, una plus non");
    textus[ZEPHYRUM] = '\0';
    per (k = I; k <= PASSUS_FIXUS_CAPTURAE_MAXIMAE; k++)
    {
        sprintf(textus + strlen(textus), k == I ? "%u" : ",%u",
            (insignatus integer)k);
    }
    CREDO_VERUM(passus_fixus_capturas_legere(&p, textus));
    CREDO_VERUM(p.capturarum == PASSUS_FIXUS_CAPTURAE_MAXIMAE);
    strcat(textus, ",999999");
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, textus));
}

interior vacuum
_sectio_finis (
    CredoContextus* c)
{
    PassusFixus p;
            i32 k;

    (vacuum)c;
    CREDO_GRADUS("sine fine et capturis numquam finitur");
    CREDO_VERUM(passus_fixus_initiare(&p, XVI));
    per (k = ZEPHYRUM; k < M; k++)
    {
        CREDO_FALSUM(passus_fixus_finitum(&p));
        (vacuum)passus_fixus_promovere(&p);
    }

    CREDO_GRADUS("captura ultima finis est");
    CREDO_VERUM(passus_fixus_initiare(&p, XVI));
    CREDO_VERUM(passus_fixus_capturas_legere(&p, "2,3"));
    (vacuum)passus_fixus_promovere(&p);
    (vacuum)passus_fixus_promovere(&p);
    CREDO_FALSUM(passus_fixus_finitum(&p));
    (vacuum)passus_fixus_promovere(&p);
    CREDO_VERUM(passus_fixus_finitum(&p));

    CREDO_GRADUS("finis datus post capturam ultimam valet");
    CREDO_VERUM(passus_fixus_finem_ponere(&p, V));
    CREDO_FALSUM(passus_fixus_finitum(&p));
    (vacuum)passus_fixus_promovere(&p);
    (vacuum)passus_fixus_promovere(&p);
    CREDO_VERUM(passus_fixus_finitum(&p));

    CREDO_GRADUS("finis ante capturam recusatur, utroque ordine");
    CREDO_FALSUM(passus_fixus_finem_ponere(&p, II));
    CREDO_VERUM(p.finis == V);
    CREDO_VERUM(passus_fixus_finem_ponere(&p, III));
    CREDO_FALSUM(passus_fixus_capturas_legere(&p, "2,4"));
    CREDO_VERUM(p.capturae[I] == III);

    CREDO_GRADUS("limites finis");
    CREDO_FALSUM(passus_fixus_finem_ponere(&p, ZEPHYRUM));
    CREDO_FALSUM(passus_fixus_finem_ponere(&p, -I));
    CREDO_FALSUM(passus_fixus_finem_ponere(&p,
        PASSUS_FIXUS_QUADRUM_MAXIMUM + I));
    CREDO_VERUM(passus_fixus_finem_ponere(&p,
        PASSUS_FIXUS_QUADRUM_MAXIMUM));
}

interior vacuum
_sectio_via (
    CredoContextus* c)
{
    PassusFixus p;
      character via[XX];

    (vacuum)c;
    CREDO_GRADUS("numerus quadri in via");
    CREDO_VERUM(passus_fixus_initiare(&p, XVI));
    (vacuum)passus_fixus_promovere(&p);
    CREDO_VERUM(passus_fixus_viam_scribere(&p, "a/b", via,
        magnitudo(via)));
    CREDO_VERUM(strcmp(via, "a/b_000001.png") == ZEPHYRUM);

    CREDO_GRADUS("capacitas exacta sufficit, una plus non");
    CREDO_VERUM(passus_fixus_viam_scribere(&p, "abcd", via,
        magnitudo(via)));
    CREDO_FALSUM(passus_fixus_viam_scribere(&p, "abcde", via,
        magnitudo(via)));
    CREDO_VERUM(via[ZEPHYRUM] == '\0');
    CREDO_FALSUM(passus_fixus_viam_scribere(&p, NIHIL, via,
        magnitudo(via)));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "tempus", _sectio_tempus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "capturae", _sectio_capturae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "finis", _sectio_finis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "via", _sectio_via, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("passus_fixus", SECTIONES);
}
