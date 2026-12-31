/* probatio_eruditio.c - index litterarum et verborum quae lusor
 * didicit */
#include "latina.h"
#include "eruditio.h"
#include "piscina.h"
#include "credo.h"
#include <string.h>

#define CH(t)  chorda_ex_literis((t), c->piscina)

interior vacuum
_sectio_signa (
    CredoContextus* c)
{
     Eruditio e;
     Eruditio altera;
    KanaScita kana;
    character textus[ERUDITIO_LITTERAE];
          i32 k;

    eruditio_incipere(&e);
    CREDO_GRADUS("ordo inventionis et exercitia");
    CREDO_VERUM(eruditio_signum_discere(&e, LINGUA_IAPONICA, 17u));
    CREDO_VERUM(eruditio_signum_discere(&e, LINGUA_IAPONICA, 5u));
    CREDO_VERUM(eruditio_signum_discere(&e, LINGUA_IAPONICA, 191u));
    CREDO_FALSUM(eruditio_signum_discere(&e, LINGUA_IAPONICA, 5u));
    CREDO_FALSUM(eruditio_signum_discere(&e, LINGUA_IAPONICA, 256u));
    CREDO_AEQUALIS_I32(eruditio_signa_numerare(&e, LINGUA_IAPONICA),
        III);
    CREDO_AEQUALIS_I32(eruditio_signum_ordine(&e, LINGUA_IAPONICA,
        ZEPHYRUM), 17u);
    CREDO_AEQUALIS_I32(eruditio_signum_ordine(&e, LINGUA_IAPONICA, I),
        5u);
    CREDO_AEQUALIS_I32(eruditio_signum_ordine(&e, LINGUA_IAPONICA,
        III), ERUDITIO_NULLUM);
    CREDO_FALSUM(eruditio_signum_notum(&e, LINGUA_GRAECA, 5u));
    CREDO_FALSUM(eruditio_signum_notum(&e, LINGUA_IAPONICA, ZEPHYRUM));
    CREDO_AEQUALIS_I32(eruditio_signi_exercitia(&e, LINGUA_IAPONICA,
        5u), ZEPHYRUM);
    CREDO_VERUM(eruditio_signum_exercere(&e, LINGUA_IAPONICA, 5u));
    CREDO_VERUM(eruditio_signum_exercere(&e, LINGUA_IAPONICA, 5u));
    CREDO_FALSUM(eruditio_signum_exercere(&e, LINGUA_IAPONICA, 6u));
    CREDO_AEQUALIS_I32(eruditio_signi_exercitia(&e, LINGUA_IAPONICA,
        5u), II);

    CREDO_GRADUS("textus et reditus");
    eruditio_signa_scribere(&e, LINGUA_IAPONICA, textus);
    CREDO_VERUM(strcmp(textus, "17,5:2,191") == ZEPHYRUM);
    eruditio_incipere(&altera);
    eruditio_signa_legere(&altera, LINGUA_IAPONICA, CH(textus));
    CREDO_VERUM(memcmp(&e, &altera, magnitudo(e)) == ZEPHYRUM);
    eruditio_signa_legere(&altera, LINGUA_IAPONICA,
        CH("17,x,,5:2,300,7:999,17,191,8z,99999999999"));
    CREDO_VERUM(memcmp(&e, &altera, magnitudo(e)) == ZEPHYRUM);
    eruditio_signa_legere(&altera, LINGUA_IAPONICA, CH(""));
    CREDO_AEQUALIS_I32(eruditio_signa_numerare(&altera,
        LINGUA_IAPONICA), ZEPHYRUM);

    kana = eruditio_kana(&e);
    per (k = ZEPHYRUM; k < KANA_SIGNA; k++)
    {
        si (kana_scita(&kana, k) != eruditio_signum_notum(&e,
            LINGUA_IAPONICA, k))
        {
            CREDO_CULPA("kana discrepant");
        }
    }

    CREDO_GRADUS("exercitia in maximo sistunt; textus plenus capitur");
    per (k = ZEPHYRUM; k < CCC; k++)
    {
        (vacuum)eruditio_signum_exercere(&e, LINGUA_IAPONICA, 5u);
    }
    CREDO_AEQUALIS_I32(eruditio_signi_exercitia(&e, LINGUA_IAPONICA,
        5u), ERUDITIO_EXERCITIA_MAXIMA);
}

interior vacuum
_sectio_verba (
    CredoContextus* c)
{
     Eruditio e;
     Eruditio altera;
    character id[VIII];
       chorda verbum;
          i32 k;
          i32 n = ZEPHYRUM;

    eruditio_incipere(&e);
    CREDO_VERUM(eruditio_verbum_discere(&e, LINGUA_IAPONICA,
        CH("glans")));
    CREDO_VERUM(eruditio_verbum_discere(&e, LINGUA_IAPONICA,
        CH("ave")));
    CREDO_VERUM(eruditio_verbum_discere(&e, LINGUA_IAPONICA,
        CH("emere")));
    CREDO_VERUM(eruditio_verbum_discere(&e, LINGUA_IAPONICA,
        CH("gl")));
    CREDO_FALSUM(eruditio_verbum_discere(&e, LINGUA_IAPONICA,
        CH("glans")));
    CREDO_FALSUM(eruditio_verbum_discere(&e, LINGUA_IAPONICA,
        CH("a,b")));
    CREDO_FALSUM(eruditio_verbum_discere(&e, LINGUA_IAPONICA, CH("")));
    CREDO_VERUM(strcmp(e.linguae[LINGUA_IAPONICA].verba,
        "ave,emere,gl,glans") == ZEPHYRUM);
    CREDO_AEQUALIS_I32(eruditio_verba_numerare(&e, LINGUA_IAPONICA),
        IV);
    CREDO_VERUM(eruditio_verbum_notum(&e, LINGUA_IAPONICA, CH("gl")));
    CREDO_FALSUM(eruditio_verbum_notum(&e, LINGUA_IAPONICA, CH("g")));
    CREDO_FALSUM(eruditio_verbum_notum(&e, LINGUA_LATINA, CH("gl")));

    CREDO_GRADUS("legere: ordo nihil refert, prava cadunt");
    eruditio_incipere(&altera);
    eruditio_verba_legere(&altera, LINGUA_IAPONICA,
        CH("glans,,emere,AVE,gl,ave,emere,"));
    CREDO_VERUM(memcmp(&e, &altera, magnitudo(e)) == ZEPHYRUM);

    CREDO_GRADUS("unire");
    eruditio_incipere(&altera);
    (vacuum)eruditio_verbum_discere(&altera, LINGUA_IAPONICA,
        CH("tentorium"));
    (vacuum)eruditio_signum_discere(&altera, LINGUA_IAPONICA, VII);
    (vacuum)eruditio_signum_exercere(&altera, LINGUA_IAPONICA, VII);
    eruditio_unire(&e, &altera);
    CREDO_AEQUALIS_I32(eruditio_verba_numerare(&e, LINGUA_IAPONICA), V);
    CREDO_AEQUALIS_I32(eruditio_signi_exercitia(&e, LINGUA_IAPONICA,
        VII), I);

    CREDO_GRADUS("plena: negat, nihil frangit");
    verbum.datum    = (i8*)id;
    verbum.mensura  = IV;
    per (k = ZEPHYRUM; k < 2000u; k++)
    {
        i32 v = (k * 7u) % 2000u;

        id[ZEPHYRUM]  = (character)('a' + (integer)(v / 1000u));
        id[I]         = (character)('0' + (integer)(v / C % X));
        id[II]        = (character)('0' + (integer)(v / X % X));
        id[III]       = (character)('0' + (integer)(v % X));
        n += eruditio_verbum_discere(&e, LINGUA_IAPONICA, verbum)
            ? I : ZEPHYRUM;
    }
    CREDO_AEQUALIS_I32(eruditio_verba_numerare(&e, LINGUA_IAPONICA),
        V + n);
    CREDO_VERUM(strlen(e.linguae[LINGUA_IAPONICA].verba)
        < ERUDITIO_VERBA);
    altera = e;
    eruditio_verba_legere(&altera, LINGUA_IAPONICA,
        CH(e.linguae[LINGUA_IAPONICA].verba));
    CREDO_VERUM(memcmp(&e, &altera, magnitudo(e)) == ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "signa", _sectio_signa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "verba", _sectio_verba, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("eruditio", SECTIONES);
}
