/* probatio_moderamen_stml.c - plagulae inscriptae (moderamen_stml.h)
 *
 * circuitus: scripta et lecta eadem capta dat, et iterum scripta
 * octetos eosdem. forma: quid in plagula stet. manu: plagula manu
 * scripta. ludus: plagula duorum moderaminum per moderamen_accipere
 * ducta sedes et anulum exspectatos dat. fines: valores extremi
 * accepti. recusat: plagula mala tota recusatur.
 */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "internamentum.h"
#include "moderamen.h"
#include "moderamen_sedes.h"
#include "moderamen_introitus.h"
#include "moderamen_stml.h"
#include "credo.h"
#include <string.h>

#define LECTIO_NULLA \
    "bullae=\"0\" sinister_x=\"0\" sinister_y=\"0\" dexter_x=\"0\" " \
    "dexter_y=\"0\" trahens_sinister=\"0\" trahens_dexter=\"0\""
#define LECTIO_SINE_SX \
    "bullae=\"0\" sinister_y=\"0\" dexter_x=\"0\" " \
    "dexter_y=\"0\" trahens_sinister=\"0\" trahens_dexter=\"0\""
#define LECTIO_SINE_TS \
    "bullae=\"0\" sinister_x=\"0\" sinister_y=\"0\" dexter_x=\"0\" " \
    "dexter_y=\"0\" trahens_dexter=\"0\""
#define CAPUT_MUTATAE  "genus=\"mutata\" tempus=\"5\" manubrium=\"1\" "
#define CAPUT_CONEXAE  "genus=\"conexa\" tempus=\"5\" manubrium=\"1\" "

interior ModeramenCaptum*
_addere (
                      Xar* capta,
    ModeramenNotitiaGenus  genus,
                      i32  manubrium,
                      s64  tempus)
{
    ModeramenCaptum* c = (ModeramenCaptum*)xar_addere(capta);

    memset(c, ZEPHYRUM, magnitudo(*c));
    c->genus      = genus;
    c->manubrium  = manubrium;
    c->tempus_ms  = tempus;
    redde c;
}

interior vacuum
_nominare (
       ModeramenCaptum* c,
      ModeramenFamilia  familia,
    constans character* titulus)
{
    i32 longitudo = (i32)strlen(titulus);

    c->identitas.familia           = familia;
    c->identitas.tituli_longitudo  = longitudo;
    memcpy(c->identitas.titulus, titulus, (size_t)longitudo);
}

/* plagula unius capti cum attributis datis */
interior Xar*
_unum (
         CredoContextus* c,
    InternamentumChorda* intern,
     constans character* attributa)
{
    character* textus = (character*)piscina_allocare(c->piscina,
        strlen(attributa) + LXIV);

    strcpy(textus, "<moderamen_index><captum ");
    strcat(textus, attributa);
    strcat(textus, "/></moderamen_index>");
    redde moderamen_legere_stml(textus, c->piscina, intern);
}

interior Xar*
_exemplar (
    CredoContextus* c)
{
                Xar* capta = xar_creare(c->piscina,
                    (i32)magnitudo(ModeramenCaptum));
    ModeramenCaptum* p;

    p = _addere(capta, MODERAMEN_NOTITIA_CONEXA, ZEPHYRUM,
        (s64)ZEPHYRUM);
    _nominare(p, MODERAMEN_FAMILIA_XBOX, "Xbox Wireless Controller");
    p = _addere(capta, MODERAMEN_NOTITIA_CONEXA, VII, (s64)III);
    _nominare(p, MODERAMEN_FAMILIA_ALIA,
        "a \"b\" 100% \n\t\x7f <c> \xc3\xa9");
    p->identitas.signum_adest  = VERUM;
    p->identitas.signum        = ((i64)0xFEDCBA98 << XXXII)
        | (i64)0x76543210;
    p->lectio.bullae = 0x10001;
    p->lectio.dexter_x = (s16)-5;
    p = _addere(capta, MODERAMEN_NOTITIA_CONEXA, IX, (s64)IV);
    _nominare(p, MODERAMEN_FAMILIA_IGNOTA, "");
    p->identitas.signum_adest = VERUM;
    p = _addere(capta, MODERAMEN_NOTITIA_MUTATA, ZEPHYRUM,
        (s64)XVI);
    p->lectio.bullae            = 0xFFFFFFFF;
    p->lectio.sinister_x        = (s16)-32767;
    p->lectio.sinister_y        = (s16)32767;
    p->lectio.dexter_x          = (s16)-1234;
    p->lectio.dexter_y          = (s16)I;
    p->lectio.trahens_sinister  = (i8)CCLV;
    p->lectio.trahens_dexter    = (i8)LXIV;
    /* tempus ultra 2^53 (f64 id non ferret) et negativum */
    p = _addere(capta, MODERAMEN_NOTITIA_MUTATA, 0xFFFFFFFF,
        ((s64)I << LX) + (s64)I);
    p->lectio.trahens_dexter = (i8)I;
    p = _addere(capta, MODERAMEN_NOTITIA_SEIUNCTA, VII,
        -(s64)XLII);
    p = _addere(capta, MODERAMEN_NOTITIA_CONEXA, II, (s64)M);
    _nominare(p, MODERAMEN_FAMILIA_PLAYSTATION, "p");
    p = _addere(capta, MODERAMEN_NOTITIA_CONEXA, III, (s64)M);
    _nominare(p, MODERAMEN_FAMILIA_NINTENDO, "n");
    redde capta;
}

interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    InternamentumChorda* intern  = internamentum_creare(c->piscina);
                    Xar* capta   = _exemplar(c);
                    b32  pulchrum;

    per (pulchrum = FALSUM; pulchrum <= VERUM; pulchrum++)
    {
        chorda  textus;
        chorda  iterum;
           Xar* lecta;
           i32  k;

        textus = moderamen_scribere_stml(capta, c->piscina, intern,
            pulchrum);
        CREDO_VERUM (textus.mensura > C);
        /* octeti regiminis in plagula numquam nudi: linea una per
         * captum manet legibilis */
        CREDO_CHORDA_CONTINET (textus,
            chorda_ex_literis("a %22b%22 100%25 %0A%09%7F <c>",
            c->piscina));
        lecta = moderamen_legere_stml(chorda_ut_cstr(textus,
            c->piscina), c->piscina, intern);
        CREDO_VERUM (lecta != NIHIL);
        si (lecta == NIHIL)
        {
            redde;
        }
        CREDO_AEQUALIS_I32 (xar_numerus(lecta), xar_numerus(capta));
        per (k = ZEPHYRUM; k < xar_numerus(lecta)
            && k < xar_numerus(capta); k++)
        {
            CREDO_VERUM (memcmp(xar_obtinere(lecta, k),
                xar_obtinere(capta, k), magnitudo(ModeramenCaptum))
                == ZEPHYRUM);
        }
        iterum = moderamen_scribere_stml(lecta, c->piscina, intern,
            pulchrum);
        CREDO_CHORDA_AEQUALIS (iterum, textus);
    }
}

interior vacuum
_sectio_forma (
    CredoContextus* c)
{
    InternamentumChorda* intern = internamentum_creare(c->piscina);
                    Xar* capta  = xar_creare(c->piscina,
                        (i32)magnitudo(ModeramenCaptum));
        ModeramenCaptum* p;
                 chorda  textus;

    /* index vacuus */
    textus = moderamen_scribere_stml(capta, c->piscina, intern,
        FALSUM);
    CREDO_CHORDA_CONTINET (textus,
        chorda_ex_literis("moderamen_index", c->piscina));
    CREDO_FALSUM (chorda_continet(textus,
        chorda_ex_literis("captum", c->piscina)));
    p = _addere(capta, MODERAMEN_NOTITIA_CONEXA, III, (s64)XII);
    _nominare(p, MODERAMEN_FAMILIA_XBOX, "Xbox Wireless Controller");
    textus = moderamen_scribere_stml(capta, c->piscina, intern,
        FALSUM);
    CREDO_CHORDA_INCIPIT (textus,
        chorda_ex_literis("<moderamen_index><captum genus=\"conexa\""
        " tempus=\"12\" manubrium=\"3\" familia=\"xbox\""
        " titulus=\"Xbox Wireless Controller\" bullae=\"0\"",
        c->piscina));
    CREDO_FALSUM (chorda_continet(textus,
        chorda_ex_literis("signum", c->piscina)));
    p->identitas.signum_adest = VERUM;
    p->identitas.signum = (i64)XLII;
    p = _addere(capta, MODERAMEN_NOTITIA_MUTATA, III, (s64)XX);
    p->lectio.sinister_y = (s16)-1234;
    p->lectio.trahens_dexter = (i8)CCLV;
    (vacuum)_addere(capta, MODERAMEN_NOTITIA_SEIUNCTA, III,
        (s64)XXX);
    textus = moderamen_scribere_stml(capta, c->piscina, intern,
        FALSUM);
    CREDO_CHORDA_CONTINET (textus,
        chorda_ex_literis(" signum=\"42\" bullae=\"0\"",
        c->piscina));
    CREDO_CHORDA_CONTINET (textus,
        chorda_ex_literis("<captum genus=\"mutata\" tempus=\"20\""
        " manubrium=\"3\" bullae=\"0\" sinister_x=\"0\""
        " sinister_y=\"-1234\" dexter_x=\"0\" dexter_y=\"0\""
        " trahens_sinister=\"0\" trahens_dexter=\"255\"/>",
        c->piscina));
    CREDO_CHORDA_TERMINATUR (textus,
        chorda_ex_literis("<captum genus=\"seiuncta\" tempus=\"30\""
        " manubrium=\"3\"/></moderamen_index>", c->piscina));
    /* genus aut familia ignota: nihil scribitur */
    p->genus  = (ModeramenNotitiaGenus)IX;
    textus    = moderamen_scribere_stml(capta, c->piscina, intern,
        FALSUM);
    CREDO_AEQUALIS_I32 ((i32)textus.mensura, ZEPHYRUM);
    p->genus  = (ModeramenNotitiaGenus)ZEPHYRUM;
    textus    = moderamen_scribere_stml(capta, c->piscina, intern,
        FALSUM);
    CREDO_AEQUALIS_I32 ((i32)textus.mensura, ZEPHYRUM);
    p->genus = MODERAMEN_NOTITIA_MUTATA;
    p = (ModeramenCaptum*)xar_obtinere(capta, ZEPHYRUM);
    p->identitas.familia = (ModeramenFamilia)V;
    textus = moderamen_scribere_stml(capta, c->piscina, intern,
        FALSUM);
    CREDO_AEQUALIS_I32 ((i32)textus.mensura, ZEPHYRUM);
    textus = moderamen_scribere_stml(NIHIL, c->piscina, intern,
        FALSUM);
    CREDO_AEQUALIS_I32 ((i32)textus.mensura, ZEPHYRUM);
}

interior vacuum
_sectio_manu (
    CredoContextus* c)
{
    InternamentumChorda* intern = internamentum_creare(c->piscina);
        ModeramenCaptum* p;
                    Xar* lecta;

    lecta = moderamen_legere_stml(
        "<moderamen_index>\n"
        "  <captum genus=\"conexa\" tempus=\"0\" manubrium=\"4\"\n"
        "          familia=\"playstation\" titulus=\"a%22b%25c\"\n"
        "          signum=\"-7\" ignotum=\"x\" " LECTIO_NULLA "/>\n"
        "  <captum genus=\"mutata\" tempus=\"16\" manubrium=\"4\"\n"
        "          bullae=\"65537\" sinister_x=\"1\"\n"
        "          sinister_y=\"-2\" dexter_x=\"3\" dexter_y=\"-4\"\n"
        "          trahens_sinister=\"5\" trahens_dexter=\"6\"/>\n"
        "  <captum genus=\"seiuncta\" tempus=\"900\"\n"
        "          manubrium=\"4\"/>\n"
        "</moderamen_index>\n", c->piscina, intern);
    CREDO_VERUM (lecta != NIHIL);
    si (lecta == NIHIL)
    {
        redde;
    }
    CREDO_AEQUALIS_I32 (xar_numerus(lecta), III);
    p = (ModeramenCaptum*)xar_obtinere(lecta, ZEPHYRUM);
    CREDO_AEQUALIS_I32 ((i32)p->genus, (i32)MODERAMEN_NOTITIA_CONEXA);
    CREDO_AEQUALIS_I32 (p->manubrium, IV);
    CREDO_AEQUALIS_I32 ((i32)p->identitas.familia,
        (i32)MODERAMEN_FAMILIA_PLAYSTATION);
    CREDO_AEQUALIS_I32 (p->identitas.tituli_longitudo, V);
    CREDO_VERUM (memcmp(p->identitas.titulus, "a\"b%c", V)
        == ZEPHYRUM);
    CREDO_VERUM (p->identitas.signum_adest);
    CREDO_VERUM (p->identitas.signum == (i64)(-(s64)VII));
    p = (ModeramenCaptum*)xar_obtinere(lecta, I);
    CREDO_AEQUALIS_I32 ((i32)p->genus, (i32)MODERAMEN_NOTITIA_MUTATA);
    CREDO_VERUM (p->tempus_ms == (s64)XVI);
    CREDO_AEQUALIS_I32 (p->lectio.bullae, 65537);
    CREDO_AEQUALIS_S32 ((s32)p->lectio.sinister_x, I);
    CREDO_AEQUALIS_S32 ((s32)p->lectio.sinister_y, -2);
    CREDO_AEQUALIS_S32 ((s32)p->lectio.dexter_x, III);
    CREDO_AEQUALIS_S32 ((s32)p->lectio.dexter_y, -4);
    CREDO_AEQUALIS_I32 ((i32)p->lectio.trahens_sinister, V);
    CREDO_AEQUALIS_I32 ((i32)p->lectio.trahens_dexter, VI);
    CREDO_FALSUM (p->identitas.signum_adest);
    p = (ModeramenCaptum*)xar_obtinere(lecta, II);
    CREDO_AEQUALIS_I32 ((i32)p->genus,
        (i32)MODERAMEN_NOTITIA_SEIUNCTA);
    CREDO_VERUM (p->tempus_ms == (s64)CM);
    CREDO_AEQUALIS_I32 (p->manubrium, IV);
    /* index vacuus: Xar vacuum, non NIHIL */
    lecta = moderamen_legere_stml("<moderamen_index/>", c->piscina,
        intern);
    CREDO_VERUM (lecta != NIHIL && xar_numerus(lecta) == ZEPHYRUM);
}

/* duo moderamina eadem; primum cadit et redit manubrio novo */
interior vacuum
_sectio_ludus (
    CredoContextus* c)
{
    InternamentumChorda* intern = internamentum_creare(c->piscina);
              Moderamen* m = (Moderamen*)piscina_allocare(c->piscina,
                  magnitudo(Moderamen));
       ModeramenNotitia  n;
                    Xar* lecta;
                    i32  accepta = ZEPHYRUM;
                    i32  k;

    lecta = moderamen_legere_stml(
        "<moderamen_index>"
        "<captum genus=\"conexa\" tempus=\"10\" manubrium=\"0\""
        " familia=\"xbox\" titulus=\"pad\" " LECTIO_NULLA "/>"
        "<captum genus=\"conexa\" tempus=\"20\" manubrium=\"1\""
        " familia=\"xbox\" titulus=\"pad\" " LECTIO_NULLA "/>"
        "<captum genus=\"mutata\" tempus=\"30\" manubrium=\"1\""
        " bullae=\"2\" sinister_x=\"0\" sinister_y=\"0\""
        " dexter_x=\"0\" dexter_y=\"0\" trahens_sinister=\"0\""
        " trahens_dexter=\"0\"/>"
        "<captum genus=\"seiuncta\" tempus=\"40\" manubrium=\"0\"/>"
        "<captum genus=\"mutata\" tempus=\"50\" manubrium=\"0\" "
        LECTIO_NULLA "/>"
        "<captum genus=\"conexa\" tempus=\"60\" manubrium=\"2\""
        " familia=\"xbox\" titulus=\"pad\" " LECTIO_NULLA "/>"
        "<captum genus=\"mutata\" tempus=\"70\" manubrium=\"2\""
        " bullae=\"1\" sinister_x=\"9000\" sinister_y=\"0\""
        " dexter_x=\"0\" dexter_y=\"0\" trahens_sinister=\"0\""
        " trahens_dexter=\"0\"/>"
        "</moderamen_index>", c->piscina, intern);
    CREDO_VERUM (lecta != NIHIL);
    si (lecta == NIHIL)
    {
        redde;
    }
    moderamen_initiare(m);
    per (k = ZEPHYRUM; k < xar_numerus(lecta); k++)
    {
        si (moderamen_accipere(m,
            (constans ModeramenCaptum*)xar_obtinere(lecta, k)))
        {
            accepta++;
        }
    }
    /* mutatio manubrii seiuncti neglecta */
    CREDO_AEQUALIS_I32 (xar_numerus(lecta), VII);
    CREDO_AEQUALIS_I32 (accepta, VI);
    CREDO_VERUM (moderamen_sedilia_occupata(&m->sedilia, ZEPHYRUM));
    CREDO_VERUM (moderamen_sedilia_occupata(&m->sedilia, I));
    CREDO_FALSUM (moderamen_sedilia_occupata(&m->sedilia, II));
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus,
        ZEPHYRUM)->bullae, I);
    CREDO_AEQUALIS_S32 ((s32)moderamen_anulus_lectio(&m->anulus,
        ZEPHYRUM)->sinister_x, 9000);
    CREDO_AEQUALIS_I32 (moderamen_anulus_lectio(&m->anulus, I)
        ->bullae, II);
    /* sedes notitiarum: 0 I I 0 0 0; tempora ex plagula */
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.sedes == ZEPHYRUM && n.tempus_ms == (s64)X);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.sedes == I && n.tempus_ms == (s64)XX);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.sedes == I && n.tempus_ms == (s64)XXX);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.sedes == ZEPHYRUM && n.tempus_ms == (s64)XL);
    CREDO_AEQUALIS_I32 ((i32)n.genus,
        (i32)MODERAMEN_NOTITIA_SEIUNCTA);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.sedes == ZEPHYRUM && n.tempus_ms == (s64)LX);
    CREDO_VERUM (moderamen_anulus_haurire(&m->anulus, &n));
    CREDO_VERUM (n.sedes == ZEPHYRUM && n.tempus_ms == (s64)LXX);
    CREDO_FALSUM (moderamen_anulus_haurire(&m->anulus, &n));
}

interior vacuum
_sectio_fines (
    CredoContextus* c)
{
    InternamentumChorda* intern = internamentum_creare(c->piscina);
                    Xar* lecta;

    /* baculi extremi */
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE
        "sinister_x=\"-32767\" " LECTIO_SINE_SX) != NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE
        "sinister_x=\"32767\" " LECTIO_SINE_SX) != NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE
        "trahens_sinister=\"255\" " LECTIO_SINE_TS) != NIHIL);
    /* titulus LXIV octetorum, unus per %XX */
    lecta = _unum(c, intern, CAPUT_CONEXAE "familia=\"alia\" "
        "titulus=\"%410123456789012345678901234567890123456789"
        "01234567890123456789012\" " LECTIO_NULLA);
    CREDO_VERUM (lecta != NIHIL);
    si (lecta != NIHIL)
    {
        ModeramenCaptum* p = (ModeramenCaptum*)xar_obtinere(lecta,
            ZEPHYRUM);

        CREDO_AEQUALIS_I32 (p->identitas.tituli_longitudo, LXIV);
        CREDO_VERUM (p->identitas.titulus[ZEPHYRUM] == 'A');
        CREDO_VERUM (p->identitas.titulus[LXIII] == '2');
    }
    /* %XX minusculum et in fine */
    lecta = _unum(c, intern, CAPUT_CONEXAE "familia=\"alia\" "
        "titulus=\"x%7f\" " LECTIO_NULLA);
    CREDO_VERUM (lecta != NIHIL);
    si (lecta != NIHIL)
    {
        ModeramenCaptum* p = (ModeramenCaptum*)xar_obtinere(lecta,
            ZEPHYRUM);

        CREDO_AEQUALIS_I32 (p->identitas.tituli_longitudo, II);
        CREDO_VERUM (p->identitas.titulus[I] == (character)0x7F);
    }
    /* titulus absens = vacuus */
    lecta = _unum(c, intern, CAPUT_CONEXAE "familia=\"alia\" "
        LECTIO_NULLA);
    CREDO_VERUM (lecta != NIHIL);
    si (lecta != NIHIL)
    {
        ModeramenCaptum* p = (ModeramenCaptum*)xar_obtinere(lecta,
            ZEPHYRUM);

        CREDO_AEQUALIS_I32 (p->identitas.tituli_longitudo, ZEPHYRUM);
    }
}

interior vacuum
_sectio_recusat (
    CredoContextus* c)
{
    InternamentumChorda* intern = internamentum_creare(c->piscina);

    /* casus sanus, ut ceteri vere propter vitium suum cadant */
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE LECTIO_NULLA)
        != NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"xbox\" "
        "titulus=\"p\" " LECTIO_NULLA) != NIHIL);
    CREDO_VERUM (moderamen_legere_stml(NIHIL, c->piscina, intern)
        == NIHIL);
    CREDO_VERUM (moderamen_legere_stml("<moderamen_index>",
        c->piscina, intern) == NIHIL);
    /* radix alia, elementum aliud */
    CREDO_VERUM (moderamen_legere_stml("<eventus_index/>",
        c->piscina, intern) == NIHIL);
    CREDO_VERUM (moderamen_legere_stml("<moderamen_index>"
        "<eventus " CAPUT_MUTATAE LECTIO_NULLA "/>"
        "</moderamen_index>", c->piscina, intern) == NIHIL);
    /* captum malum post bonum: nihil redditur */
    CREDO_VERUM (moderamen_legere_stml("<moderamen_index>"
        "<captum " CAPUT_MUTATAE LECTIO_NULLA "/>"
        "<captum genus=\"mutata\"/>"
        "</moderamen_index>", c->piscina, intern) == NIHIL);
    /* genus */
    CREDO_VERUM (_unum(c, intern, "tempus=\"5\" manubrium=\"1\" "
        LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, "genus=\"pressa\" tempus=\"5\" "
        "manubrium=\"1\" " LECTIO_NULLA) == NIHIL);
    /* tempus et manubrium */
    CREDO_VERUM (_unum(c, intern, "genus=\"mutata\" "
        "manubrium=\"1\" " LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, "genus=\"mutata\" tempus=\"x\" "
        "manubrium=\"1\" " LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, "genus=\"mutata\" tempus=\"5\" "
        LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, "genus=\"mutata\" tempus=\"5\" "
        "manubrium=\"-1\" " LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, "genus=\"mutata\" tempus=\"5\" "
        "manubrium=\"4294967296\" " LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, "genus=\"seiuncta\" tempus=\"5\"")
        == NIHIL);
    /* lectio */
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE LECTIO_SINE_SX)
        == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE LECTIO_SINE_TS)
        == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"xbox\" "
        "titulus=\"p\" " LECTIO_SINE_SX) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE
        "sinister_x=\"32768\" " LECTIO_SINE_SX) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE
        "sinister_x=\"-32768\" " LECTIO_SINE_SX) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE
        "sinister_x=\"1.5\" " LECTIO_SINE_SX) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE
        "trahens_sinister=\"256\" " LECTIO_SINE_TS) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_MUTATAE
        "trahens_sinister=\"-1\" " LECTIO_SINE_TS) == NIHIL);
    CREDO_VERUM (_unum(c, intern, "genus=\"mutata\" tempus=\"5\" "
        "manubrium=\"1\" bullae=\"4294967296\" sinister_x=\"0\" "
        "sinister_y=\"0\" dexter_x=\"0\" dexter_y=\"0\" "
        "trahens_sinister=\"0\" trahens_dexter=\"0\"") == NIHIL);
    /* identitas */
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "titulus=\"p\" "
        LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"sega\" "
        "titulus=\"p\" " LECTIO_NULLA) == NIHIL);

    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"xbox\" "
        "titulus=\"p\" signum=\"abc\" " LECTIO_NULLA) == NIHIL);
    /* titulus LXV octetorum */
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"alia\" "
        "titulus=\"01234567890123456789012345678901234567890123"
        "456789012345678901234\" " LECTIO_NULLA) == NIHIL);
    /* %XX male scriptum: cifra mala, truncatum */
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"alia\" "
        "titulus=\"a%G1\" " LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"alia\" "
        "titulus=\"a%1G\" " LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"alia\" "
        "titulus=\"a%4\" " LECTIO_NULLA) == NIHIL);
    CREDO_VERUM (_unum(c, intern, CAPUT_CONEXAE "familia=\"alia\" "
        "titulus=\"a%\" " LECTIO_NULLA) == NIHIL);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "forma", _sectio_forma, NIHIL, NIHIL, NIHIL, NIHIL },
    { "manu", _sectio_manu, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ludus", _sectio_ludus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "fines", _sectio_fines, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusat", _sectio_recusat, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("moderamen_stml", SECTIONES);
}
