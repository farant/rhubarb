/* probatio_ambulator_iussum.c - iussa portus rogationum: verba,
 * numeri, limites; visus ut optiones initii. */

#include "latina.h"
#include "credo.h"
#include "ambulator_iussum.h"
#include <stdio.h>
#include <string.h>

interior b32
_valet (
    constans character* linea,
                   s32  genus,
                   s32  numerorum,
                   f32  primus,
                   f32  alter)
{
    AmbulatorIussum i;

    redde ambulator_iussum_legere(linea, &i) && !i.error
        && i.genus == genus && i.numerorum == numerorum
        && i.numeri[ZEPHYRUM] == primus && i.numeri[I] == alter;
}

/* verbum agnitum sed recusatum, cum causa */
interior b32
_recusatur (
    constans character* linea,
                   s32  genus)
{
    AmbulatorIussum i;

    redde ambulator_iussum_legere(linea, &i) && i.error != NIHIL
        && i.genus == genus && strncmp(i.error, "error: ", VII)
            == ZEPHYRUM;
}

interior b32
_non_iussum (
    constans character* linea)
{
    AmbulatorIussum i;

    i.genus = AMBULATOR_IUSSUM_IRE;
    redde !ambulator_iussum_legere(linea, &i)
        && i.genus == AMBULATOR_IUSSUM_NULLUM && !i.error;
}

interior vacuum
_sectio_verba (
    CredoContextus* c)
{
    AmbulatorIussum i;

    (vacuum)c;
    CREDO_GRADUS("verbum quodque cum numeris suis");
    CREDO_VERUM(_valet("i 750 -202", AMBULATOR_IUSSUM_IRE, II,
        750.0f, -202.0f));
    CREDO_VERUM(_valet("specta 90", AMBULATOR_IUSSUM_SPECTARE, I,
        90.0f, 0.0f));
    CREDO_VERUM(_valet("specta 90 12.5", AMBULATOR_IUSSUM_SPECTARE,
        II, 90.0f, 12.5f));
    CREDO_VERUM(_valet("hora 11.5", AMBULATOR_IUSSUM_HORA, I, 11.5f,
        0.0f));
    CREDO_VERUM(_valet("tempus-anni 3", AMBULATOR_IUSSUM_TEMPUS_ANNI,
        I, 3.0f, 0.0f));
    CREDO_VERUM(_valet("aura 2", AMBULATOR_IUSSUM_AURA, I, 2.0f,
        0.0f));
    CREDO_VERUM(_valet("aura 2 1", AMBULATOR_IUSSUM_AURA, II, 2.0f,
        1.0f));
    CREDO_VERUM(_valet("aura -1", AMBULATOR_IUSSUM_AURA, I, -1.0f,
        0.0f));
    CREDO_VERUM(_valet("nubes 50", AMBULATOR_IUSSUM_NUBES, I, 50.0f,
        0.0f));
    CREDO_VERUM(_valet("nubes -1", AMBULATOR_IUSSUM_NUBES, I, -1.0f,
        0.0f));

    CREDO_GRADUS("spatia circa verba et numeros nihil mutant");
    CREDO_VERUM(_valet("  i   750\t-202  ", AMBULATOR_IUSSUM_IRE, II,
        750.0f, -202.0f));

    CREDO_GRADUS("rogationes legentes et verba ignota iussa non sunt");
    CREDO_VERUM(_non_iussum("locus"));
    CREDO_VERUM(_non_iussum("status"));
    CREDO_VERUM(_non_iussum("castella"));
    CREDO_VERUM(_non_iussum("mandatum"));
    CREDO_VERUM(_non_iussum("imago a.png"));
    CREDO_VERUM(_non_iussum(""));
    CREDO_VERUM(_non_iussum("   "));
    CREDO_VERUM(_non_iussum("ire 1 2"));
    CREDO_VERUM(_non_iussum("horae 3"));
    CREDO_VERUM(_non_iussum("I 1 2"));
    CREDO_VERUM(_non_iussum(
        "verbumlongissimumquodnullummandatumestetcapacitatemsuperat"));

    CREDO_GRADUS("argumenta NIHIL");
    CREDO_FALSUM(ambulator_iussum_legere(NIHIL, &i));
    CREDO_VERUM(i.genus == AMBULATOR_IUSSUM_NULLUM);
    CREDO_FALSUM(ambulator_iussum_legere("i 1 2", NIHIL));
}

interior vacuum
_sectio_limites (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("numeri desunt");
    CREDO_VERUM(_recusatur("i", AMBULATOR_IUSSUM_IRE));
    CREDO_VERUM(_recusatur("i 5", AMBULATOR_IUSSUM_IRE));
    CREDO_VERUM(_recusatur("specta", AMBULATOR_IUSSUM_SPECTARE));
    CREDO_VERUM(_recusatur("hora", AMBULATOR_IUSSUM_HORA));
    CREDO_VERUM(_recusatur("tempus-anni",
        AMBULATOR_IUSSUM_TEMPUS_ANNI));
    CREDO_VERUM(_recusatur("aura", AMBULATOR_IUSSUM_AURA));
    CREDO_VERUM(_recusatur("nubes", AMBULATOR_IUSSUM_NUBES));

    CREDO_GRADUS("numeri superflui");
    CREDO_VERUM(_recusatur("i 1 2 3", AMBULATOR_IUSSUM_IRE));
    CREDO_VERUM(_recusatur("specta 1 2 3",
        AMBULATOR_IUSSUM_SPECTARE));
    CREDO_VERUM(_recusatur("hora 1 2", AMBULATOR_IUSSUM_HORA));
    CREDO_VERUM(_recusatur("nubes 1 2", AMBULATOR_IUSSUM_NUBES));

    CREDO_GRADUS("non numeri");
    CREDO_VERUM(_recusatur("i x 2", AMBULATOR_IUSSUM_IRE));
    CREDO_VERUM(_recusatur("i 1 2z", AMBULATOR_IUSSUM_IRE));
    CREDO_VERUM(_recusatur("hora meridies", AMBULATOR_IUSSUM_HORA));
    CREDO_VERUM(_recusatur("hora nan", AMBULATOR_IUSSUM_HORA));
    CREDO_VERUM(_recusatur("i inf 0", AMBULATOR_IUSSUM_IRE));

    CREDO_GRADUS("limites loci");
    CREDO_VERUM(_valet("i 100000 -100000", AMBULATOR_IUSSUM_IRE, II,
        100000.0f, -100000.0f));
    CREDO_VERUM(_recusatur("i 100001 0", AMBULATOR_IUSSUM_IRE));
    CREDO_VERUM(_recusatur("i 0 -100001", AMBULATOR_IUSSUM_IRE));

    CREDO_GRADUS("limites oculi");
    CREDO_VERUM(_valet("specta 0 -80", AMBULATOR_IUSSUM_SPECTARE, II,
        0.0f, -80.0f));
    CREDO_VERUM(_recusatur("specta 0 -81",
        AMBULATOR_IUSSUM_SPECTARE));
    CREDO_VERUM(_valet("specta 359 60", AMBULATOR_IUSSUM_SPECTARE,
        II, 359.0f, 60.0f));
    CREDO_VERUM(_recusatur("specta 360", AMBULATOR_IUSSUM_SPECTARE));
    CREDO_VERUM(_recusatur("specta -1", AMBULATOR_IUSSUM_SPECTARE));
    CREDO_VERUM(_recusatur("specta 10 61",
        AMBULATOR_IUSSUM_SPECTARE));
    CREDO_VERUM(_recusatur("specta 10 -81",
        AMBULATOR_IUSSUM_SPECTARE));

    CREDO_GRADUS("limites horae");
    CREDO_VERUM(_valet("hora 0", AMBULATOR_IUSSUM_HORA, I, 0.0f,
        0.0f));
    CREDO_VERUM(_recusatur("hora 24", AMBULATOR_IUSSUM_HORA));
    CREDO_VERUM(_recusatur("hora -0.5", AMBULATOR_IUSSUM_HORA));

    CREDO_GRADUS("tempus anni, aura, nubes: integri in limitibus");
    CREDO_VERUM(_valet("tempus-anni 0", AMBULATOR_IUSSUM_TEMPUS_ANNI,
        I, 0.0f, 0.0f));
    CREDO_VERUM(_recusatur("tempus-anni 4",
        AMBULATOR_IUSSUM_TEMPUS_ANNI));
    CREDO_VERUM(_recusatur("tempus-anni -1",
        AMBULATOR_IUSSUM_TEMPUS_ANNI));
    CREDO_VERUM(_recusatur("tempus-anni 1.5",
        AMBULATOR_IUSSUM_TEMPUS_ANNI));
    CREDO_VERUM(_valet("aura 4", AMBULATOR_IUSSUM_AURA, I, 4.0f,
        0.0f));
    CREDO_VERUM(_recusatur("aura 5", AMBULATOR_IUSSUM_AURA));
    CREDO_VERUM(_recusatur("aura -2", AMBULATOR_IUSSUM_AURA));
    CREDO_VERUM(_recusatur("aura 2 2", AMBULATOR_IUSSUM_AURA));
    CREDO_VERUM(_recusatur("aura 0.5", AMBULATOR_IUSSUM_AURA));
    CREDO_VERUM(_valet("nubes 100", AMBULATOR_IUSSUM_NUBES, I,
        100.0f, 0.0f));
    CREDO_VERUM(_recusatur("nubes 101", AMBULATOR_IUSSUM_NUBES));
    CREDO_VERUM(_recusatur("nubes -2", AMBULATOR_IUSSUM_NUBES));
    CREDO_VERUM(_recusatur("nubes 12.5", AMBULATOR_IUSSUM_NUBES));
    CREDO_GRADUS("persona proxima et prior");
    CREDO_VERUM(_valet("persona -1", AMBULATOR_IUSSUM_PERSONA, I,
        -1.0f, 0.0f));
    CREDO_VERUM(_recusatur("persona 2", AMBULATOR_IUSSUM_PERSONA));
    CREDO_VERUM(_valet("clavis 116", AMBULATOR_IUSSUM_CLAVIS, I,
        116.0f, 0.0f));
    CREDO_VERUM(_recusatur("clavis 7", AMBULATOR_IUSSUM_CLAVIS));
}

interior vacuum
_sectio_visus (
    CredoContextus* c)
{
    AmbulatorVisus v;
         character meta[CCLVI];
               s32 n;

    (vacuum)c;
    memset(&v, ZEPHYRUM, magnitudo(v));
    v.semen        = VII;
    v.x            = 749.6f;
    v.z            = -201.6f;
    v.gyrus        = 123.4f;
    v.inclinatio   = 11.6f;
    v.horologium   = VERUM;
    v.hora         = 11.51f;
    v.tempus_anni  = II;
    v.aura_valet   = VERUM;
    v.aura         = I;
    v.nubes        = 0.194f;

    CREDO_GRADUS("status totus");
    n = ambulator_visus_scribere(&v, meta, (s32)magnitudo(meta));
    CREDO_VERUM(strcmp(meta, "-terrenum 7 -initium-x 750"
        " -initium-z -202 -gyrus 123 -inclinatio 12 -tempus-anni 2"
        " -hora 11 -minuta 31 -aura 1 -nubes 19") == ZEPHYRUM);
    CREDO_VERUM(n == (s32)strlen(meta));

    CREDO_GRADUS("sine horologio hora tacet; sine aura aura et nubes");
    v.horologium = FALSUM;
    v.aura_valet = FALSUM;
    (vacuum)ambulator_visus_scribere(&v, meta, (s32)magnitudo(meta));
    CREDO_VERUM(strcmp(meta, "-terrenum 7 -initium-x 750"
        " -initium-z -202 -gyrus 123 -inclinatio 12 -tempus-anni 2")
        == ZEPHYRUM);

    CREDO_GRADUS("rotundatio: gyrus 359.6 fit 0, hora 23.999 fit 0:00");
    v.horologium  = VERUM;
    v.gyrus       = 359.6f;
    v.hora        = 23.999f;
    v.inclinatio  = -4.6f;
    (vacuum)ambulator_visus_scribere(&v, meta, (s32)magnitudo(meta));
    CREDO_VERUM(strstr(meta, " -gyrus 0 ") != NIHIL);
    CREDO_VERUM(strstr(meta, " -inclinatio -5 ") != NIHIL);
    CREDO_VERUM(strstr(meta, " -hora 0 -minuta 0") != NIHIL);

    CREDO_GRADUS("insula: latus eius scribitur, aliter mundus alius");
    CREDO_VERUM(strstr(meta, "-orbis") == NIHIL);
    v.orbis = CCLVI;
    (vacuum)ambulator_visus_scribere(&v, meta, (s32)magnitudo(meta));
    CREDO_VERUM(strstr(meta, " -orbis 256") != NIHIL);

    CREDO_GRADUS("nubes extra [0, 1] ad limitem");
    v.aura_valet  = VERUM;
    v.nubes       = 1.4f;
    (vacuum)ambulator_visus_scribere(&v, meta, (s32)magnitudo(meta));
    CREDO_VERUM(strstr(meta, " -nubes 100") != NIHIL);
    v.nubes = -0.3f;
    (vacuum)ambulator_visus_scribere(&v, meta, (s32)magnitudo(meta));
    CREDO_VERUM(strstr(meta, " -nubes 0") != NIHIL);

    CREDO_GRADUS("capacitas parva et argumenta NIHIL: meta vacua");
    meta[ZEPHYRUM] = 'x';
    CREDO_VERUM(ambulator_visus_scribere(&v, meta, L) == ZEPHYRUM);
    CREDO_VERUM(meta[ZEPHYRUM] == '\0');
    CREDO_VERUM(ambulator_visus_scribere(NIHIL, meta,
        (s32)magnitudo(meta)) == ZEPHYRUM);
    CREDO_VERUM(ambulator_visus_scribere(&v, NIHIL, CCLVI)
        == ZEPHYRUM);

    CREDO_GRADUS("optiones scriptae iussa valida sunt (circuitus)");
    v.x      = 12.0f;
    v.z      = -7.0f;
    v.gyrus  = 200.0f;
    v.hora   = 6.25f;
    v.nubes  = 0.5f;
    (vacuum)ambulator_visus_scribere(&v, meta, (s32)magnitudo(meta));
    CREDO_VERUM(strstr(meta, "-initium-x 12 -initium-z -7") != NIHIL);
    CREDO_VERUM(strstr(meta, " -hora 6 -minuta 15") != NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "verba", _sectio_verba, NIHIL, NIHIL, NIHIL, NIHIL },
    { "limites", _sectio_limites, NIHIL, NIHIL, NIHIL, NIHIL },
    { "visus", _sectio_visus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_iussum", SECTIONES);
}
