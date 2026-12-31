/* probatio_optiones_ludi.c - optiones initii per tabulas */
#include "latina.h"
#include "chorda.h"
#include "credo.h"
#include "optiones_ludi.h"
#include "piscina.h"
#include <stddef.h>
#include <string.h>

nomen structura {
                   b32  occulta;
                   b32  pluit;
                   s32  oves;
                   f32  hora;
    constans character* via;
                   i32  latera[II];
        OptionumSeries  additamenta;
                   s32  manens;
                   s64  semen;
                   s64  grex;
} Mores;

#define GREX_MAXIMUS XVI
#define GREX_SUMMA   (XVI + I)

hic_manens constans OptioLudi FENESTRAE[] = {
    { "-occulta", OPTIO_VEXILLUM, offsetof(Mores, occulta), NIHIL,
      NIHIL, NIHIL, NIHIL, "keep the window hidden" },
    { "-magnitudo", OPTIO_MAGNITUDO, offsetof(Mores, latera), "90",
      "7680", "1280x720", "WxH", "window size" },
    { "-visibilis", OPTIO_NEGATIO, offsetof(Mores, occulta), NIHIL,
      NIHIL, NIHIL, NIHIL, "show the window after all" }
};
hic_manens constans OptioLudi LUDI[] = {
    { "-pluit", OPTIO_VERITAS, offsetof(Mores, pluit), NIHIL, NIHIL,
      "1", "0|1", "rain" },
    { "-oves", OPTIO_NUMERUS, offsetof(Mores, oves), "0", "64", "12",
      "N", "how many sheep there are" },
    { "-hora", OPTIO_FRACTUS, offsetof(Mores, hora), "0", "24", "9.5",
      "H", "hour of the day" },
    { "-via", OPTIO_TEXTUS, offsetof(Mores, via), NIHIL, NIHIL, "",
      "FILE", "a file" },
    { "-additamentum", OPTIO_SERIES, offsetof(Mores, additamenta),
      NIHIL, NIHIL, NIHIL, "FILE", "a plugin; may be repeated" },
    { "-manens", OPTIO_NUMERUS, offsetof(Mores, manens), NIHIL, NIHIL,
      NIHIL, "N", "keeps what the caller stored" },
    { "-semen", OPTIO_LONGUS, offsetof(Mores, semen), NIHIL, NIHIL,
      "9007199254740993", "N", "seed of the world" },
    { "-grex", OPTIO_LONGUS, offsetof(Mores, grex), "0",
      OPTIONES_TEXTUS(GREX_MAXIMUS), "4", "N", "size of the flock" }
};

interior vacuum
_partes (
    OptionesPars* partes,
           Mores* mores)
{
    partes[ZEPHYRUM].titulus  = "Window";
    partes[ZEPHYRUM].tabula   = FENESTRAE;
    partes[ZEPHYRUM].numerus  = OPTIONES_NUMERUS(FENESTRAE);
    partes[ZEPHYRUM].sedes    = mores;
    partes[I].titulus         = "Game";
    partes[I].tabula          = LUDI;
    partes[I].numerus         = OPTIONES_NUMERUS(LUDI);
    partes[I].sedes           = mores;
}

/* verba spatiis divisa; manent dum probatio currit */
interior b32
_legere (
    constans character* linea,
                 Mores* mores,
         OptionesCausa* causa)
{
    hic_manens character  copia[DXII];
            OptionesPars  partes[II];
               character* argv[XL];
                 integer  argc = I;
               character* p;

    strcpy(copia, linea);
    argv[ZEPHYRUM] = copia + D;
    per (p = strtok(copia, " "); p && argc < XL; p = strtok(NIHIL, " "))
    {
        argv[argc++] = p;
    }
    _partes(partes, mores);
    redde optiones_ludi_legere(partes, II, argc, argv, causa);
}

interior vacuum
_sectio_praestituta (
    CredoContextus* c)
{
            Mores mores;
    OptionesCausa causa;

    (vacuum)c;
    memset(&mores, 0xFF, magnitudo(mores));
    mores.manens = VII;
    CREDO_VERUM(_legere("", &mores, &causa));
    CREDO_FALSUM(mores.occulta);
    CREDO_VERUM(mores.pluit == VERUM);
    CREDO_AEQUALIS_S32(mores.oves, 12);
    CREDO_VERUM(mores.hora == 9.5f);
    CREDO_VERUM(mores.via && !mores.via[ZEPHYRUM]);
    CREDO_AEQUALIS_I32(mores.latera[ZEPHYRUM], 1280u);
    CREDO_AEQUALIS_I32(mores.latera[I], 720u);
    CREDO_AEQUALIS_I32(mores.additamenta.numerus, ZEPHYRUM);
    CREDO_GRADUS("longus ultra LIII bitos integer manet");
    CREDO_VERUM(mores.semen == (s64)9007199 * 1000000000 + 254740993);
    CREDO_VERUM(mores.grex == 4);
    CREDO_GRADUS("sine praestituto manet quod vocans posuit");
    CREDO_AEQUALIS_S32(mores.manens, 7);
}

interior vacuum
_sectio_lectio (
    CredoContextus* c)
{
            Mores mores;
    OptionesCausa causa;

    (vacuum)c;
    memset(&mores, ZEPHYRUM, magnitudo(mores));
    CREDO_VERUM(_legere("-occulta -pluit 0 -oves 3 -hora 21.25 -via a.b"
        " -magnitudo 640x360 -additamentum p -additamentum q -manens -4",
        &mores, &causa));
    CREDO_VERUM(mores.occulta);
    CREDO_FALSUM(mores.pluit);
    CREDO_AEQUALIS_S32(mores.oves, 3);
    CREDO_VERUM(mores.hora == 21.25f);
    CREDO_VERUM(strcmp(mores.via, "a.b") == ZEPHYRUM);
    CREDO_AEQUALIS_I32(mores.latera[ZEPHYRUM], 640u);
    CREDO_AEQUALIS_I32(mores.latera[I], 360u);
    CREDO_AEQUALIS_I32(mores.additamenta.numerus, II);
    CREDO_VERUM(strcmp(mores.additamenta.valores[I], "q") == ZEPHYRUM);
    CREDO_AEQUALIS_S32(mores.manens, -4);

    CREDO_GRADUS("longi, et finis e constante");
    CREDO_VERUM(_legere("-semen -9223372036854775807 -grex 16", &mores,
        &causa));
    CREDO_VERUM(mores.semen == -(s64)(~(i64)ZEPHYRUM >> I));
    CREDO_VERUM(mores.grex == XVI);

    CREDO_GRADUS("negatio vexillum prius tollit, posterius non");
    CREDO_VERUM(_legere("-occulta -visibilis", &mores, &causa));
    CREDO_FALSUM(mores.occulta);
    CREDO_VERUM(_legere("-visibilis -occulta", &mores, &causa));
    CREDO_VERUM(mores.occulta);

    CREDO_GRADUS("verbum posterius vincit");
    CREDO_VERUM(_legere("-oves 3 -oves 5", &mores, &causa));
    CREDO_AEQUALIS_S32(mores.oves, 5);
}

interior vacuum
_sectio_recusata (
    CredoContextus* c)
{
    hic_manens constans character* constans PRAVA[] = {
        "-capra 1", "-oves", "-oves 65", "-oves -1", "-oves 3x",
        "-pluit 2", "-hora 24.5", "-hora nan", "-hora inf",
        "-magnitudo 640", "-magnitudo 640x", "-magnitudo 8000x720",
        "-magnitudo 99999999999999999999x100", "-oves 99999999999",
        "oves 3", "-oves 2147483648", "-oves 4294967297",
        "-semen 9223372036854775808", "-semen -", "-semen 1.5",
        "-grex 17", "-grex -1"
    };
            Mores mores;
    OptionesCausa causa;
              i32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < OPTIONES_NUMERUS(PRAVA); k++)
    {
        CREDO_GRADUS(PRAVA[k]);
        CREDO_FALSUM(_legere(PRAVA[k], &mores, &causa));
        CREDO_FALSUM(causa.usus);
        CREDO_VERUM(causa.textus[ZEPHYRUM] != '\0');
    }
    CREDO_GRADUS("causa fines nominat");
    (vacuum)_legere("-oves 65", &mores, &causa);
    CREDO_VERUM(strcmp(causa.textus,
        "-oves: takes N from 0 to 64, not 65") == ZEPHYRUM);

    CREDO_GRADUS("auxilium petitum error non est");
    CREDO_FALSUM(_legere("-oves 3 -usus", &mores, &causa));
    CREDO_VERUM(causa.usus);
}

interior vacuum
_sectio_tabulae (
    CredoContextus* c)
{
    hic_manens constans OptioLudi EXTRA[] = {
        { "-oves", OPTIO_NUMERUS, ZEPHYRUM, "0", "9", "10", "N", "x" }
    };
    hic_manens constans OptioLudi PRAVAE[] = {
        { "-a", OPTIO_LONGUS, ZEPHYRUM, "0",
          OPTIONES_TEXTUS(GREX_SUMMA), NIHIL, "N", "x" },
        { "-a", OPTIO_NUMERUS, ZEPHYRUM, "GREX", NIHIL, NIHIL, "N",
          "x" },
        { "-a", OPTIO_NUMERUS, ZEPHYRUM, "9", "0", NIHIL, "N", "x" },
        { "-a", OPTIO_FRACTUS, ZEPHYRUM, "0", "1x", NIHIL, "H", "x" },
        { "-a", OPTIO_TEXTUS, ZEPHYRUM, "0", NIHIL, NIHIL, "T", "x" }
    };
    hic_manens constans OptioLudi NEGATA[] = {
        { "-a", OPTIO_NEGATIO, ZEPHYRUM, NIHIL, NIHIL, "1", NIHIL,
          "x" }
    };
              i32 k;
     OptionesPars partes[III];
            Mores mores;
    OptionesCausa causa;

    (vacuum)c;
    _partes(partes, &mores);
    CREDO_VERUM(optiones_ludi_probare(partes, II, &causa));
    partes[II]          = partes[I];
    partes[II].tabula   = EXTRA;
    partes[II].numerus  = I;
    CREDO_GRADUS("titulus bis declaratus");
    CREDO_FALSUM(optiones_ludi_probare(partes, III, &causa));
    CREDO_VERUM(strstr(causa.textus, "twice") != NIHIL);
    CREDO_GRADUS("praestitutum extra fines");
    CREDO_FALSUM(optiones_ludi_probare(partes + II, I, &causa));
    CREDO_VERUM(strstr(causa.textus, "default") != NIHIL);
    CREDO_GRADUS("negatio praestitutum non habet");
    partes[II].tabula = NEGATA;
    CREDO_FALSUM(optiones_ludi_probare(partes + II, I, &causa));
    CREDO_GRADUS("fines qui legi non possunt aut inversi sunt");
    per (k = ZEPHYRUM; k < OPTIONES_NUMERUS(PRAVAE); k++)
    {
        partes[II].tabula = PRAVAE + k;
        CREDO_FALSUM(optiones_ludi_probare(partes + II, I, &causa));
        CREDO_VERUM(strstr(causa.textus, "limits") != NIHIL);
    }
}

interior vacuum
_sectio_usus (
    CredoContextus* c)
{
     OptionesPars  partes[II];
            Mores  mores;
          Piscina* piscina = piscina_generare_dynamicum("usus", M);
        character* textus;

    (vacuum)c;
    _partes(partes, &mores);
    textus = chorda_ut_cstr(optiones_ludi_usus("tiro", partes, II,
        piscina), piscina);
    CREDO_VERUM(strstr(textus, "usage: tiro [options]\n") == textus);
    CREDO_VERUM(strstr(textus, "\nWindow:\n") != NIHIL);
    CREDO_VERUM(strstr(textus, "\nGame:\n") != NIHIL);
    CREDO_VERUM(strstr(textus,
        "  -oves N                 how many sheep there are (12)\n")
        != NIHIL);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "praestituta", _sectio_praestituta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lectio", _sectio_lectio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusata", _sectio_recusata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabulae", _sectio_tabulae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "usus", _sectio_usus, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("optiones_ludi", SECTIONES);
}
