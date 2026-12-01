/* probatio_arca_anulus.c - anulus clavium arcae (arca-plan-1 T2)
 *
 * Claves derivatae contra valores Python (hmac, hashlib) computatos:
 *   m1 = bytes((16 + i) & 255 for i in range(32))
 *   m2 = bytes((32 + i) & 255 for i in range(32))
 *   nomina = bytes(0xA0 + i for i in range(32))
 *   hmac.new(m1, b'arca/involucrum/1', sha256).hexdigest()
 *   hmac.new(nomina, b'arca/massa/1:' + sha256(b'abc').hexdigest()
 *       .encode(), sha256).hexdigest()
 * Omnes claves hic octeti numerantes sunt, numquam verae. */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "filum.h"
#include "moneta.h"
#include "sigillum.h"
#include "credo.h"
#include "arca_anulus.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

#define INVOLUCRUM_I \
    "e5fb14dea4b331307d597bec6998744cf0798bfaac57547d5677601b14b20ed7"
#define INVOLUCRUM_II \
    "7fca45f618becc7a037fb7263930408a9a7d40fc517a81fcf38591c077158fdd"
#define SIGILLUM_FIXUM \
    "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad"
#define TITULUS_FIXUS \
    "5d848ea6d2ac5cd44685d85303a32087e74ab81a5f5d9412503093015d505bd5"

#define ARCA_FIXA "01M7K0QRG4AW6EX0XFECK5RV6M"

/* anulus octetorum numerantium cum 'numerus' magistris */
interior vacuum
_anulus_fixus (
    ArcaAnulus* a,
           i32  numerus)
{
    i32 m;
    i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    memcpy(a->arca, ARCA_FIXA, XXVI);
    per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
    {
        a->nomina[k] = (i8)(0xA0 + k);
    }
    a->numerus = numerus;
    per (m = ZEPHYRUM; m < numerus; m++)
    {
        per (k = ZEPHYRUM; k < ARCA_CLAVIS; k++)
        {
            a->magistrae[m][k] = (i8)(((m + I) * XVI + k) & 0xff);
        }
    }
}

interior b32
_nullus (
    constans ArcaAnulus* a)
{
    constans i8* o = (constans i8*)a;
            i32  k;

    per (k = ZEPHYRUM; k < (i32)magnitudo(*a); k++)
    {
        si (o[k] != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_aequales (
    constans ArcaAnulus* a,
    constans ArcaAnulus* b)
{
    i32 m;

    si (   strcmp(a->arca, b->arca)                  != ZEPHYRUM
        || memcmp(a->nomina, b->nomina, ARCA_CLAVIS) != ZEPHYRUM
        || a->numerus                                != b->numerus)
    {
        redde FALSUM;
    }
    per (m = ZEPHYRUM; m < a->numerus; m++)
    {
        si (memcmp(a->magistrae[m], b->magistrae[m], ARCA_CLAVIS)
            != ZEPHYRUM)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_hex (
    constans i8* octeti,
      character* exitus)
{
    Sigillum s;

    memcpy(s.octeti, octeti, SIGILLUM_OCTETI);
    sigillum_hex(&s, exitus);
}

interior vacuum
_sectio_creare (
    CredoContextus* c)
{
    ArcaAnulus a;
    ArcaAnulus b;
    ArcaAnulus lectus;
        chorda textus;

    CREDO_GRADUS("creare");
    CREDO_NECESSE(arca_anulum_creare(&a));
    CREDO_NECESSE(arca_anulum_creare(&b));
    CREDO_AEQUALIS_I32(a.numerus, I);
    CREDO_AEQUALIS_I32((i32)strlen(a.arca), XXVI);
    CREDO_VERUM(strcmp(a.arca, b.arca) != ZEPHYRUM);
    CREDO_VERUM(memcmp(a.nomina, b.nomina, ARCA_CLAVIS) != ZEPHYRUM);
    CREDO_VERUM(memcmp(a.magistrae[0], b.magistrae[0], ARCA_CLAVIS)
        != ZEPHYRUM);
    CREDO_VERUM(memcmp(a.nomina, a.magistrae[0], ARCA_CLAVIS)
        != ZEPHYRUM);

    CREDO_GRADUS("iter");
    textus = arca_anulum_scribere(&a, c->piscina);
    CREDO_NECESSE(textus.mensura > ZEPHYRUM);
    CREDO_NECESSE(arca_anulum_legere(textus, &lectus));
    CREDO_VERUM(_aequales(&a, &lectus));

    CREDO_GRADUS("delere");
    arca_anulum_delere(&a);
    CREDO_VERUM(_nullus(&a));
    CREDO_AEQUALIS_I32(arca_anulum_scribere(&a, c->piscina).mensura,
        ZEPHYRUM);
}

interior vacuum
_sectio_magistrae (
    CredoContextus* c)
{
    ArcaAnulus a;
    ArcaAnulus ante;
    ArcaAnulus lectus;
        chorda textus;
           i32 k;

    _anulus_fixus(&a, I);
    CREDO_GRADUS("addere II et III");
    ante = a;
    CREDO_NECESSE(arca_anulum_magistram_addere(&a));
    CREDO_AEQUALIS_I32(a.numerus, II);
    CREDO_VERUM(memcmp(a.magistrae[0], ante.magistrae[0], ARCA_CLAVIS)
        == ZEPHYRUM);
    CREDO_VERUM(memcmp(a.magistrae[1], a.magistrae[0], ARCA_CLAVIS)
        != ZEPHYRUM);
    CREDO_NECESSE(arca_anulum_magistram_addere(&a));
    CREDO_AEQUALIS_I32(a.numerus, III);
    CREDO_VERUM(memcmp(a.magistrae[2], a.magistrae[1], ARCA_CLAVIS)
        != ZEPHYRUM);
    CREDO_VERUM(memcmp(a.nomina, ante.nomina, ARCA_CLAVIS)
        == ZEPHYRUM);
    CREDO_VERUM(strcmp(a.arca, ante.arca) == ZEPHYRUM);

    CREDO_GRADUS("textus ordine");
    textus = arca_anulum_scribere(&a, c->piscina);
    CREDO_CHORDA_INCIPIT(textus,
        chorda_ex_literis("arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        "a0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebf"
        "\nmagistra 1 "
        "101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f"
        "\nmagistra 2 ", c->piscina));
    CREDO_CHORDA_CONTINET(textus,
        chorda_ex_literis("\nmagistra 3 ", c->piscina));
    CREDO_VERUM(textus.datum[textus.mensura - I] == '\n');
    CREDO_NECESSE(arca_anulum_legere(textus, &lectus));
    CREDO_VERUM(_aequales(&a, &lectus));

    CREDO_GRADUS("plenus");
    _anulus_fixus(&a, I);
    per (k = I; k < ARCA_MAGISTRAE_MAXIMAE; k++)
    {
        CREDO_NECESSE(arca_anulum_magistram_addere(&a));
    }
    CREDO_AEQUALIS_I32(a.numerus, ARCA_MAGISTRAE_MAXIMAE);
    ante = a;
    CREDO_FALSUM(arca_anulum_magistram_addere(&a));
    CREDO_VERUM(memcmp(&a, &ante, magnitudo(a)) == ZEPHYRUM);
    textus = arca_anulum_scribere(&a, c->piscina);
    CREDO_NECESSE(arca_anulum_legere(textus, &lectus));
    CREDO_VERUM(_aequales(&a, &lectus));
}

#define NOMINA_FIXA \
    "a0a1a2a3a4a5a6a7a8a9aaabacadaeafb0b1b2b3b4b5b6b7b8b9babbbcbdbebf"
#define MAGISTRA_FIXA_I \
    "101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2f"
#define MAGISTRA_FIXA_II \
    "202122232425262728292a2b2c2d2e2f303132333435363738393a3b3c3d3e3f"

interior vacuum
_recusatur (
               Piscina* p,
    constans character* textus)
{
    ArcaAnulus a;

    _anulus_fixus(&a, II);
    CREDO_FALSUM(arca_anulum_legere(chorda_ex_literis(textus, p), &a));
    CREDO_VERUM(_nullus(&a));
}

interior vacuum
_sectio_lectio_stricta (
    CredoContextus* c)
{
       Piscina* p = c->piscina;
    ArcaAnulus  a;

    CREDO_GRADUS("bonus");
    CREDO_NECESSE(arca_anulum_legere(chorda_ex_literis(
        "arca-anulus 1\narca " ARCA_FIXA "\nnomina " NOMINA_FIXA
        "\nmagistra 1 " MAGISTRA_FIXA_I "\nmagistra 2 "
        MAGISTRA_FIXA_II "\n", p), &a));
    CREDO_AEQUALIS_I32(a.numerus, II);

    CREDO_GRADUS("linea prima");
    _recusatur(p, "arca-anulus 2\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I "\n");
    CREDO_GRADUS("magistra II ante I");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 2 " MAGISTRA_FIXA_II "\nmagistra 1 "
        MAGISTRA_FIXA_I "\n");
    CREDO_GRADUS("lacuna");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I "\nmagistra 3 "
        MAGISTRA_FIXA_II "\n");
    CREDO_GRADUS("nulla magistra");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\n");
    CREDO_GRADUS("hex LXIII");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 "
        "101112131415161718191a1b1c1d1e1f202122232425262728292a2b2c2d2e2"
        "\n");
    CREDO_GRADUS("hex LXV");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I "0\n");
    CREDO_GRADUS("hex maiusculum");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 "
        "101112131415161718191A1b1c1d1e1f202122232425262728292a2b2c2d2e2f"
        "\n");
    CREDO_GRADUS("linea post ultimam");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I "\n\n");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I "\nvale\n");
    CREDO_GRADUS("sine linea ultima finita");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I);
    CREDO_GRADUS("identitas mala");
    _recusatur(p, "arca-anulus 1\narca 01M7K0QRG4AW6EX0XFECK5RV6\n"
        "nomina " NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I "\n");
    _recusatur(p, "arca-anulus 1\narca 01M7K0QRG4AW6EX0XFECK5RVUL\n"
        "nomina " NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I "\n");
    CREDO_GRADUS("numerus cum zephyro praevio");
    _recusatur(p, "arca-anulus 1\narca " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 01 " MAGISTRA_FIXA_I "\n");
    CREDO_GRADUS("spatia duo");
    _recusatur(p, "arca-anulus 1\narca  " ARCA_FIXA "\nnomina "
        NOMINA_FIXA "\nmagistra 1 " MAGISTRA_FIXA_I "\n");
    CREDO_GRADUS("vacuus");
    _recusatur(p, "");
}

interior vacuum
_sectio_claves_derivatae (
    CredoContextus* c)
{
    ArcaAnulus a;
            i8 clavis[ARCA_CLAVIS];
            i8 altera[ARCA_CLAVIS];
     character hex[SIGILLUM_HEX_MENSURA];
     character titulus[ARCA_TITULUS_MASSAE_MENSURA];

    (vacuum)c;
    _anulus_fixus(&a, II);

    CREDO_GRADUS("involucrum");
    CREDO_NECESSE(arca_anulum_clavem_involucri(&a, I, clavis));
    _hex(clavis, hex);
    CREDO_LITERAE_AEQUALES(hex, INVOLUCRUM_I);
    CREDO_NECESSE(arca_anulum_clavem_involucri(&a, II, altera));
    _hex(altera, hex);
    CREDO_LITERAE_AEQUALES(hex, INVOLUCRUM_II);

    CREDO_GRADUS("numerus extra anulum");
    memset(clavis, 0x5a, magnitudo(clavis));
    memset(altera, 0x5a, magnitudo(altera));
    CREDO_FALSUM(arca_anulum_clavem_involucri(&a, ZEPHYRUM, clavis));
    CREDO_FALSUM(arca_anulum_clavem_involucri(&a, III, clavis));
    CREDO_VERUM(memcmp(clavis, altera, ARCA_CLAVIS) == ZEPHYRUM);

    CREDO_GRADUS("titulus massae");
    CREDO_NECESSE(arca_anulum_titulum_massae(&a, SIGILLUM_FIXUM,
        titulus));
    CREDO_LITERAE_AEQUALES(titulus, TITULUS_FIXUS);

    CREDO_GRADUS("titulus: sigillum malum");
    CREDO_FALSUM(arca_anulum_titulum_massae(&a, "ba7816bf", titulus));
    CREDO_AEQUALIS_I32((i32)strlen(titulus), ZEPHYRUM);
    CREDO_FALSUM(arca_anulum_titulum_massae(&a,
        "BA7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad",
        titulus));
    CREDO_FALSUM(arca_anulum_titulum_massae(&a,
        "ba7816bf8f01cfea414140de5dae2223b00361a396177a9cb410ff61f20015ad0",
        titulus));
}

interior vacuum
_sectio_filum (
    CredoContextus* c)
{
        ArcaAnulus a;
        ArcaAnulus lectus;
         character n[MONETA_NANOID_PLAGULAE_MENSURA];
         character via[CXXVIII];
         character nova[CLX];
         character nexus[CLX];
       FilumStatus st;

    (vacuum)c;
    (vacuum)moneta_nanoid_plagulae(n);
    sprintf(via, "/tmp/arca_anulus_%s", n);
    sprintf(nova, "%s.novum", via);
    sprintf(nexus, "%s.nexus", via);

    CREDO_GRADUS("scribere et legere");
    _anulus_fixus(&a, II);
    CREDO_NECESSE(arca_anulum_in_filum(&a, via));
    CREDO_NECESSE(filum_status(via, &st));
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0600);
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_VERUM(_aequales(&a, &lectus));
    CREDO_FALSUM(filum_existit(nova));

    CREDO_GRADUS("super filum vetus");
    _anulus_fixus(&a, III);
    CREDO_NECESSE(arca_anulum_in_filum(&a, via));
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_AEQUALIS_I32(lectus.numerus, III);
    CREDO_NECESSE(filum_status(via, &st));
    CREDO_AEQUALIS_I32((i32)(st.modus & 0777), (i32)0600);

    CREDO_GRADUS("ruina: '.novum' relictum");
    CREDO_NECESSE(filum_scribere_literis(nova, "fragmentum"));
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_AEQUALIS_I32(lectus.numerus, III);
    _anulus_fixus(&a, IV);
    CREDO_NECESSE(arca_anulum_in_filum(&a, via));
    CREDO_NECESSE(arca_anulum_ex_filo(via, &lectus));
    CREDO_AEQUALIS_I32(lectus.numerus, IV);
    CREDO_FALSUM(filum_existit(nova));

    CREDO_GRADUS("nexus symbolicus");
    /* <tolera codex="SCRIPTURA_PRAETERITA" (>nexus symbolicus ut
     * fixura probationis (filum nexum non creat) */
    CREDO_NECESSE(symlink(via, nexus) == ZEPHYRUM);
    _anulus_fixus(&lectus, I);
    CREDO_FALSUM(arca_anulum_ex_filo(nexus, &lectus));
    CREDO_VERUM(_nullus(&lectus));
    (vacuum)filum_delere(nexus);

    CREDO_GRADUS("modus latior");
    CREDO_NECESSE(filum_modum_ponere(via, 0644));
    _anulus_fixus(&lectus, I);
    CREDO_FALSUM(arca_anulum_ex_filo(via, &lectus));
    CREDO_VERUM(_nullus(&lectus));
    CREDO_NECESSE(filum_modum_ponere(via, 0640));
    CREDO_FALSUM(arca_anulum_ex_filo(via, &lectus));
    CREDO_NECESSE(filum_modum_ponere(via, 0600));
    CREDO_VERUM(arca_anulum_ex_filo(via, &lectus));

    CREDO_GRADUS("textus malus in filo");
    (vacuum)filum_delere(via);
    CREDO_NECESSE(filum_scribere_literis(via, "arca-anulus 1\n"));
    CREDO_NECESSE(filum_modum_ponere(via, 0600));
    _anulus_fixus(&lectus, I);
    CREDO_FALSUM(arca_anulum_ex_filo(via, &lectus));
    CREDO_VERUM(_nullus(&lectus));

    CREDO_GRADUS("filum absens; directorium absens");
    (vacuum)filum_delere(via);
    CREDO_FALSUM(arca_anulum_ex_filo(via, &lectus));
    _anulus_fixus(&a, I);
    CREDO_FALSUM(arca_anulum_in_filum(&a,
        "/tmp/arca_anulus_directorium_absens/anulus"));

    CREDO_GRADUS("anulus malus non scribitur");
    memset(&a, ZEPHYRUM, magnitudo(a));
    CREDO_FALSUM(arca_anulum_in_filum(&a, via));
    CREDO_FALSUM(filum_existit(via));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "creare et iter", _sectio_creare, NIHIL, NIHIL, NIHIL, NIHIL },
    { "magistrae", _sectio_magistrae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "lectio stricta", _sectio_lectio_stricta, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "claves derivatae", _sectio_claves_derivatae, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { "filum", _sectio_filum, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("arca_anulus", SECTIONES);
}
