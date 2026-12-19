/* probatio_ferramenta.c - quae bin/ferramenta agit: ferramentum verbo
 * primo eligere, argumenta tradere, usum et defectus nuntiare
 * (ferramenta.h). Ferramenta ipsa probationes suas habent. */
#include "latina.h"
#include "ferramenta.h"
#include "credo.h"
#include <string.h>

#define NUNC_FIXUM  ((s64)1234567890)

hic_manens constans character* INTROITUS   = "{\"a\":{\"b\":\"c d\"}}";
hic_manens                 i32 LECTIONES   = ZEPHYRUM;

interior b32
_introitum_dare (
     chorda* introitus,
    Piscina* piscina)
{
    LECTIONES++;
    *introitus = chorda_ex_literis(INTROITUS, piscina);
    redde VERUM;
}

interior b32
_introitum_negare (
     chorda* introitus,
    Piscina* piscina)
{
    (vacuum)introitus;
    (vacuum)piscina;
    redde FALSUM;
}

interior b32
_fluxus_vacuus (
     constans character*  via,
       SigillumReceptor   receptor,
                 vacuum*  contextus,
     constans character** causa)
{
    (vacuum)receptor;
    (vacuum)contextus;
    *causa = "deest";
    redde via == NIHIL;
}

interior b32
_statum_fingere (
     constans character*  via,
         StatusPlagulae*  status,
     constans character** causa)
{
    memset(status, ZEPHYRUM, magnitudo(*status));
    status->mensura  = (i64)strlen(via);
    *causa           = "deest";
    redde via[ZEPHYRUM] != 'x';
}

interior vacuum
_parare (
    CredoContextus* c)
{
    (vacuum)c;
    LECTIONES = ZEPHYRUM;
}

interior s32
_vocare (
                        integer   numerus,
    constans character* constans* verba,
             FerramentaIntroitus  introitum_legere,
             FerramentaResponsum* responsum,
                         Piscina* piscina)
{
    FerramentaVocatio vocatio;

    vocatio.numerus           = numerus;
    vocatio.verba             = verba;
    vocatio.introitum_legere  = introitum_legere;
    vocatio.fluxus            = _fluxus_vacuus;
    vocatio.statum_legere     = _statum_fingere;
    vocatio.tempus_nunc       = NUNC_FIXUM;
    redde ferramenta_exsequi(&vocatio, responsum, piscina);
}

interior b32
_continet (
                chorda  textus,
    constans character* pars,
               Piscina* piscina)
{
    redde strstr(chorda_ut_cstr(textus, piscina), pars) != NIHIL;
}

interior vacuum
_sectio_json (
    CredoContextus* c)
{
    constans character* constans legere[]      = { "json", "legere",
        "a.b" };
    constans character* constans absens[]      = { "json", "legere",
        "a.x", "-ordinarium", "nihil" };
    constans character* constans condere[]     = { "json", "condere",
        "a.b=c", "a.d=" };
    constans character* constans condere_o[]   = { "json", "condere" };
    constans character* constans mala[]        = { "json", "condere",
        "sine" };
    FerramentaResponsum  r;
                Piscina* p;

    p = c->piscina;
    CREDO_AEQUALIS_S32(_vocare(III, legere, _introitum_dare, &r, p),
        FERRAMENTA_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.exitus, "c d\n");
    CREDO_AEQUALIS_I32(r.nuntius.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_S32(_vocare(V, absens, _introitum_dare, &r, p),
        FERRAMENTA_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.exitus, "nihil\n");
    CREDO_AEQUALIS_I32(LECTIONES, II);

    /* condere introitum NON legit: alioquin in testa penderet */
    CREDO_AEQUALIS_S32(_vocare(IV, condere, _introitum_dare, &r, p),
        FERRAMENTA_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.exitus,
        "{\"a\":{\"b\":\"c\",\"d\":\"\"}}\n");
    CREDO_AEQUALIS_S32(_vocare(II, condere_o, _introitum_dare, &r, p),
        FERRAMENTA_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.exitus, "{}\n");
    CREDO_AEQUALIS_I32(LECTIONES, II);

    /* defectus: exitus vacuus, nuntius verbum nominat */
    CREDO_AEQUALIS_S32(_vocare(III, mala, _introitum_dare, &r, p),
        FERRAMENTA_NON);
    CREDO_AEQUALIS_I32(r.exitus.mensura, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.nuntius,
        "json condere: par sine '=': sine\n");
    CREDO_AEQUALIS_S32(_vocare(III, legere, _introitum_negare, &r, p),
        FERRAMENTA_NON);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.nuntius,
        "json legere: introitus nimis magnus\n");
}

interior vacuum
_sectio_horologium (
    CredoContextus* c)
{
    constans character* constans nunc[]   = { "horologium", "nunc" };
    constans character* constans minor[]  = { "horologium", "minor",
        "1.5", "2" };
    constans character* constans maior[]  = { "horologium", "minor",
        "2", "1.5" };
    FerramentaResponsum  r;
                Piscina* p;

    p = c->piscina;
    CREDO_AEQUALIS_S32(_vocare(II, nunc, _introitum_dare, &r, p),
        FERRAMENTA_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.exitus, "1234.567890\n");
    CREDO_AEQUALIS_S32(_vocare(IV, minor, _introitum_dare, &r, p),
        FERRAMENTA_BENE);
    CREDO_AEQUALIS_I32(r.exitus.mensura, ZEPHYRUM);
    /* negatum: nec exitus nec nuntius, status solus */
    CREDO_AEQUALIS_S32(_vocare(IV, maior, _introitum_dare, &r, p),
        FERRAMENTA_NON);
    CREDO_AEQUALIS_I32(r.exitus.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.nuntius.mensura, ZEPHYRUM);
}

interior vacuum
_sectio_infigere (
    CredoContextus* c)
{
    constans character* constans verba[] = { "infigere" };
    FerramentaResponsum  r;
                Piscina* p;

    p = c->piscina;
    CREDO_AEQUALIS_S32(_vocare(I, verba, _introitum_dare, &r, p),
        FERRAMENTA_BENE);
    CREDO_AEQUALIS_I32(LECTIONES, I);
    CREDO_VERUM(_continet(r.exitus, "    0x7b, 0x22, 0x61, 0x22,", p));
    CREDO_AEQUALIS_I32(r.nuntius.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_S32(_vocare(I, verba, _introitum_negare, &r, p),
        FERRAMENTA_NON);
    CREDO_AEQUALIS_I32(r.exitus.mensura, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.nuntius,
        "infigere: introitus nimis magnus\n");
}

interior vacuum
_sectio_sigillum (
    CredoContextus* c)
{
    constans character* constans nuda[]   = { "sigillum", "-5",
        "-nudum" };
    constans character* constans deest[] = { "sigillum", "x" };
    constans character* constans malum[] = { "sigillum", "-2" };
            FerramentaResponsum  r;
                        Piscina* p;

    p = c->piscina;
    CREDO_AEQUALIS_S32(_vocare(III, nuda, _introitum_negare, &r, p),
        FERRAMENTA_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.exitus,
        "d41d8cd98f00b204e9800998ecf8427e\n");
    CREDO_AEQUALIS_S32(_vocare(II, deest, _introitum_negare, &r, p),
        FERRAMENTA_NON);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.nuntius, "sigillum: x: deest\n");
    CREDO_AEQUALIS_S32(_vocare(II, malum, _introitum_negare, &r, p),
        FERRAMENTA_USUS);
    CREDO_VERUM(_continet(r.nuntius, "ferramenta sigillum", p));
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
    constans character* constans duae[]   = { "status", "-mensura",
        "xyz", "ab" };
    constans character* constans malum[]  = { "status", "ab" };
            FerramentaResponsum  r;
                        Piscina* p;

    p = c->piscina;
    CREDO_AEQUALIS_S32(_vocare(IV, duae, _introitum_negare, &r, p),
        FERRAMENTA_NON);
    CREDO_CHORDA_AEQUALIS_LITERIS(r.exitus, "2\n");
    CREDO_CHORDA_AEQUALIS_LITERIS(r.nuntius, "status: xyz: deest\n");
    CREDO_AEQUALIS_S32(_vocare(II, malum, _introitum_negare, &r, p),
        FERRAMENTA_USUS);
    CREDO_VERUM(_continet(r.nuntius, "ferramenta status", p));
}

interior vacuum
_sectio_usus (
    CredoContextus* c)
{
    constans character* constans ignotum[]  = { "nusquam" };
    constans character* constans json_o[]   = { "json" };
    constans character* constans json_x[]      = { "json", "legere",
        "a", "b" };
    constans character* constans json_via_o[]  = { "json", "legere" };
    constans character* constans nudum[]       = { "horologium" };
    constans character* constans infigere_x[]  = { "infigere", "a" };
    FerramentaResponsum  r;
                Piscina* p;

    p = c->piscina;
    /* sine verbo aut cum ignoto: usus ferramentorum OMNIUM */
    CREDO_AEQUALIS_S32(_vocare(ZEPHYRUM, ignotum, _introitum_dare, &r,
        p), FERRAMENTA_USUS);
    CREDO_VERUM(_continet(r.nuntius, "ferramenta json legere", p));
    CREDO_VERUM(_continet(r.nuntius, "ferramenta horologium nunc", p));
    CREDO_AEQUALIS_S32(_vocare(I, ignotum, _introitum_dare, &r, p),
        FERRAMENTA_USUS);
    CREDO_VERUM(_continet(r.nuntius, "ferramentum ignotum: nusquam\n",
        p));
    /* binarium vetus: remedium nominatur */
    CREDO_VERUM(_continet(r.nuntius,
        "\nsi bin/ferramenta vetus est: ./tools/ferramenta_struere.sh",
        p));
    CREDO_VERUM(_continet(r.nuntius, "ferramenta json legere", p));

    /* ferramentum male vocatum: usus SUUS solus */
    CREDO_AEQUALIS_S32(_vocare(I, json_o, _introitum_dare, &r, p),
        FERRAMENTA_USUS);
    CREDO_VERUM(_continet(r.nuntius, "ferramenta json legere", p));
    CREDO_FALSUM(_continet(r.nuntius, "horologium", p));
    CREDO_AEQUALIS_S32(_vocare(II, json_via_o, _introitum_dare, &r, p),
        FERRAMENTA_USUS);
    CREDO_AEQUALIS_S32(_vocare(IV, json_x, _introitum_dare, &r, p),
        FERRAMENTA_USUS);
    CREDO_AEQUALIS_S32(_vocare(I, nudum, _introitum_dare, &r, p),
        FERRAMENTA_USUS);
    CREDO_VERUM(_continet(r.nuntius, "ferramenta horologium nunc", p));
    CREDO_FALSUM(_continet(r.nuntius, "json", p));
    CREDO_AEQUALIS_S32(_vocare(II, infigere_x, _introitum_dare, &r, p),
        FERRAMENTA_USUS);
    CREDO_AEQUALIS_I32(r.exitus.mensura, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "json", _sectio_json, _parare, NIHIL, NIHIL,
        NIHIL },
    { "horologium", _sectio_horologium, _parare, NIHIL, NIHIL,
        NIHIL },
    { "infigere", _sectio_infigere, _parare, NIHIL, NIHIL, NIHIL },
    { "sigillum", _sectio_sigillum, _parare, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, _parare, NIHIL, NIHIL, NIHIL },
    { "usus", _sectio_usus, _parare, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ferramenta", SECTIONES);
}
