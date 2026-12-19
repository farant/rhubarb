/* probatio_sigillum_instrumentum.c - quae bin/ferramenta sigillum agit:
 * digesta in forma shasum (sigillum_instrumentum.h). Algorithmi ipsi in
 * probatio_sigillum et probatio_friatio probantur; hic electio, forma,
 * partes, defectus. */
#include "latina.h"
#include "sigillum_instrumentum.h"
#include "credo.h"
#include <string.h>

/* 'abc' (exempla FIPS 180 et RFC 1321) et vacuus */
#define EXEMPLAR_256  "ba7816bf8f01cfea414140de5dae2223" \
                 "b00361a396177a9cb410ff61f20015ad"
#define EXEMPLAR_1    "a9993e364706816aba3e25717850c26c9cd0d89d"
#define EXEMPLAR_5    "900150983cd24fb0d6963f7d28e17f72"
#define VACUI_256  "e3b0c44298fc1c149afbf4c8996fb924" \
                 "27ae41e4649b934ca495991b7852b855"

/* plagulae fictae: 'abc' (octetus unus per partem), 'nil', introitus
 * ordinarius 'abc'; ceterae desunt */
interior b32
_fluxus_fictus (
     constans character*  via,
       SigillumReceptor   receptor,
                 vacuum*  contextus,
     constans character** causa)
{
    hic_manens constans i8 OCTETI[III] = { 'a', 'b', 'c' };
                       i32 i;

    si (via != NIHIL && strcmp(via, "nil") == ZEPHYRUM)
    {
        redde VERUM;
    }
    si (   via                 != NIHIL
        && strcmp(via, "abc")  != ZEPHYRUM
        && strcmp(via, "a\\b") != ZEPHYRUM)
    {
        *causa = "deest";
        redde FALSUM;
    }
    per (i = ZEPHYRUM; i < III; i++)
    {
        receptor(contextus, OCTETI + i, I);
    }
    redde VERUM;
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    constans character* constans plagulae[]  = { "abc", "nil" };
    constans character* constans una[]       = { "-1", "abc" };
    constans character* constans quinta[]    = { "-5", "abc" };
    constans character* constans nuda[]      = { "-nudum", "-256",
        "nil", "abc" };
                        chorda  exitus;
                        chorda  nuntius;
                       Piscina* p;

    p = c->piscina;
    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(II, plagulae,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
        EXEMPLAR_256 "  abc\n" VACUI_256 "  nil\n");
    CREDO_AEQUALIS_I32(nuntius.mensura, ZEPHYRUM);

    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(II, una,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, EXEMPLAR_1 "  abc\n");

    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(II, quinta,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, EXEMPLAR_5 "  abc\n");

    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(IV, nuda,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
        VACUI_256 "\n" EXEMPLAR_256 "\n");
}

interior vacuum
_sectio_introitus (
    CredoContextus* c)
{
    constans character* constans nuda[] = { "-nudum" };
                         chorda  exitus;
                         chorda  nuntius;
                        Piscina* p;

    p = c->piscina;
    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(ZEPHYRUM, nuda,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, EXEMPLAR_256 "  -\n");
    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(I, nuda,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, EXEMPLAR_256 "\n");
}

interior vacuum
_sectio_defectus (
    CredoContextus* c)
{
    constans character* constans mixta[]     = { "deest.c", "abc" };
    constans character* constans obliqua[]   = { "a\\b" };
    constans character* constans nuda[]      = { "-nudum", "a\\b" };
    constans character* constans duplex_x[]  = { "a\nb" };
    constans character* constans malum[]     = { "-512", "abc" };
                         chorda  exitus;
                         chorda  nuntius;
                        Piscina* p;

    p = c->piscina;
    /* ceterae sigillantur, reditus tamen NON */
    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(II, mixta,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_NON);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, EXEMPLAR_256 "  abc\n");
    CREDO_CHORDA_AEQUALIS_LITERIS(nuntius,
        "sigillum: deest.c: deest\n");

    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(I, obliqua,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_NON);
    CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);
    /* via non scripta: admittitur */
    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(II, nuda,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, EXEMPLAR_256 "\n");
    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(I, duplex_x,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_NON);
    CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);

    CREDO_AEQUALIS_S32(sigillum_instrumentum_exsequi(II, malum,
        _fluxus_fictus, &exitus, &nuntius, p),
        SIGILLUM_INSTRUMENTUM_USUS);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "introitus", _sectio_introitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "defectus", _sectio_defectus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("sigillum_instrumentum", SECTIONES);
}
