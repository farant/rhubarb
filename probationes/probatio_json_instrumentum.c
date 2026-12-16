/* probatio_json_instrumentum.c - quae bin/ferramenta json agit: legere
 * per viam, condere ex paribus (json_instrumentum.h). Formae probatae
 * eae sunt quas unci (.claude/hooks) vocant. */
#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "json_instrumentum.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

interior chorda
_textus (
    constans character* literae,
               Piscina* piscina)
{
    redde chorda_ex_literis(literae, piscina);
}

/* legere: status reddit, exitum in 'exitus' */
interior s32
_legere (
    constans character* introitus,
    constans character* via,
    constans character* ordinarium,
                chorda* exitus,
               Piscina* piscina)
{
    chorda causa;

    redde json_instrumentum_legere(_textus(introitus, piscina), via,
        ordinarium, exitus, &causa, piscina);
}

interior vacuum
_sectio_legere (
    CredoContextus* c)
{
    constans character* hamus =
        "{\"tool_name\":\"Edit\",\"tool_input\":{\"file_path\":"
        "\"/a/b c.c\",\"linea\":\"una\\nduae \\\"x\\\"\","
        "\"numerus\":42,\"verum\":true,\"nihil\":null,"
        "\"index\":[\"p\",\"q\"]}}";
     chorda  exitus;
    Piscina* p;

    p = c->piscina;

    /* forma uncorum: via duorum graduum, chorda cruda + linea nova */
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.file_path", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "/a/b c.c\n");

    /* effugia soluta */
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.linea", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "una\nduae \"x\"\n");

    /* absens: nihil scribitur ('// empty') */
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.deest", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_S32(_legere(hamus, "deest.omnino.via", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);

    /* null ut absens; ordinarium utrumque implet */
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.nihil", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.nihil", "vice",
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "vice\n");
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.deest", "vice",
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "vice\n");

    /* ordinarium praesentem non vincit */
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_name", "vice", &exitus,
        p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "Edit\n");

    /* non chordae ut JSON */
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.numerus", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "42\n");
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.verum", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "true\n");
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.index", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "[\"p\",\"q\"]\n");
    CREDO_AEQUALIS_S32(_legere(hamus, "tool_input.index.1", NIHIL,
        &exitus, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "q\n");
}

interior vacuum
_sectio_legere_recusat (
    CredoContextus* c)
{
     chorda  exitus;
     chorda  causa;
    Piscina* p;

    p = c->piscina;

    /* JSON invalidum: defectus cum causa, nihil scribitur */
    CREDO_AEQUALIS_S32(json_instrumentum_legere(_textus("{\"a\":", p),
        "a", NIHIL, &exitus, &causa, p), JSON_INSTRUMENTUM_DEFECTUS);
    CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);
    CREDO_VERUM(causa.mensura > ZEPHYRUM);

    /* introitus vacuus (uncus sine introitu): defectus, non ruina */
    CREDO_AEQUALIS_S32(json_instrumentum_legere(_textus("", p), "a",
        "vice", &exitus, &causa, p), JSON_INSTRUMENTUM_DEFECTUS);
    CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);
}

interior s32
_condere (
                        integer   numerus,
    constans character* constans* paria,
                         chorda*  exitus,
                        Piscina*  piscina)
{
    chorda causa;

    redde json_instrumentum_condere(numerus, paria, exitus, &causa,
        piscina);
}

interior vacuum
_sectio_condere (
    CredoContextus* c)
{
     chorda  exitus;
    Piscina* p;

    p = c->piscina;

    /* forma uncorum: objectum duorum graduum, duo campi */
    {
        constans character* constans paria[] = {
            "hookSpecificOutput.hookEventName=PostToolUse",
            "hookSpecificOutput.additionalContext=nuntius"
        };

        CREDO_AEQUALIS_S32(_condere(II, paria, &exitus, p),
            JSON_INSTRUMENTUM_BENE);
        CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
            "{\"hookSpecificOutput\":{\"hookEventName\":"
            "\"PostToolUse\",\"additionalContext\":\"nuntius\"}}\n");
    }
    /* tres campi (generata-custos) */
    {
        constans character* constans paria[] = {
            "hookSpecificOutput.hookEventName=PreToolUse",
            "hookSpecificOutput.permissionDecision=deny",
            "hookSpecificOutput.permissionDecisionReason=causa"
        };

        CREDO_AEQUALIS_S32(_condere(III, paria, &exitus, p),
            JSON_INSTRUMENTUM_BENE);
        CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
            "{\"hookSpecificOutput\":{\"hookEventName\":"
            "\"PreToolUse\",\"permissionDecision\":\"deny\","
            "\"permissionDecisionReason\":\"causa\"}}\n");
    }
    /* valor: '=' in valore manet; valor vacuus licet; numerus chorda */
    {
        constans character* constans paria[] = {
            "a=x=y", "b=", "n=42"
        };

        CREDO_AEQUALIS_S32(_condere(III, paria, &exitus, p),
            JSON_INSTRUMENTUM_BENE);
        CREDO_CHORDA_AEQUALIS_LITERIS(exitus,
            "{\"a\":\"x=y\",\"b\":\"\",\"n\":\"42\"}\n");
    }
    /* nulla paria: objectum vacuum */
    CREDO_AEQUALIS_S32(_condere(ZEPHYRUM, NIHIL, &exitus, p),
        JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(exitus, "{}\n");
}

/* quod condere scribit, legere idem reddit - effugia in utramque
 * partem. Hoc est cur unci instrumento utuntur: nuntii lineas novas,
 * virgulas et litteras non ASCII ferunt. */
interior vacuum
_sectio_circuitus (
    CredoContextus* c)
{
    constans character* durus =
        "linea prima\nsecunda \"citata\" \\ obliqua\ttabula"
        " 'simplex' $x `y` \xC3\xA6 \xE2\x9C\x93 finis";
              character  par[DXII];
     constans character* paria[I];
                 chorda  conditum;
                 chorda  lectum;
                 chorda  causa;
              character  exspectatum[DXII];
                Piscina* p;

    p = c->piscina;
    sprintf(par, "a.b=%s", durus);
    paria[ZEPHYRUM] = par;
    CREDO_AEQUALIS_S32(json_instrumentum_condere(I,
        (constans character* constans*)paria, &conditum, &causa, p),
        JSON_INSTRUMENTUM_BENE);
    CREDO_AEQUALIS_S32(json_instrumentum_legere(conditum, "a.b",
        NIHIL, &lectum, &causa, p), JSON_INSTRUMENTUM_BENE);
    sprintf(exspectatum, "%s\n", durus);
    CREDO_CHORDA_AEQUALIS_LITERIS(lectum, exspectatum);

    /* octetus UTF-8 invalidus in U+FFFD vertitur, JSON validum manet */
    paria[ZEPHYRUM] = "a=ante \xFF post \xC3";
    CREDO_AEQUALIS_S32(json_instrumentum_condere(I,
        (constans character* constans*)paria, &conditum, &causa, p),
        JSON_INSTRUMENTUM_BENE);
    CREDO_AEQUALIS_S32(json_instrumentum_legere(conditum, "a", NIHIL,
        &lectum, &causa, p), JSON_INSTRUMENTUM_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(lectum,
        "ante \xEF\xBF\xBD post \xEF\xBF\xBD\n");
}

interior vacuum
_sectio_condere_recusat (
    CredoContextus* c)
{
    constans character* constans mala[] = {
        "sine_aequali",
        "=valor",
        "a..b=x",
        ".a=x",
        "a.=x"
    };
     chorda  exitus;
     chorda  causa;
    integer  i;
    Piscina* p;

    p = c->piscina;
    per (i = ZEPHYRUM; i < V; i++)
    {
        CREDO_AEQUALIS_S32(json_instrumentum_condere(I, &mala[i],
            &exitus, &causa, p), JSON_INSTRUMENTUM_DEFECTUS);
        CREDO_AEQUALIS_I32(exitus.mensura, ZEPHYRUM);
        CREDO_VERUM(causa.mensura > ZEPHYRUM);
    }
    /* clavis bis; clavis quae et valorem et filios haberet */
    {
        constans character* constans bis[]       = { "a=x", "a=y" };
        constans character* constans mixta[]     = { "a=x", "a.b=y" };
        constans character* constans mixta_ii[]  = { "a.b=y", "a=x" };

        CREDO_AEQUALIS_S32(json_instrumentum_condere(II, bis, &exitus,
            &causa, p), JSON_INSTRUMENTUM_DEFECTUS);
        CREDO_AEQUALIS_S32(json_instrumentum_condere(II, mixta,
            &exitus, &causa, p), JSON_INSTRUMENTUM_DEFECTUS);
        CREDO_AEQUALIS_S32(json_instrumentum_condere(II, mixta_ii,
            &exitus, &causa, p), JSON_INSTRUMENTUM_DEFECTUS);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "legere", _sectio_legere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "legere recusat", _sectio_legere_recusat, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "condere", _sectio_condere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "circuitus", _sectio_circuitus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "condere recusat", _sectio_condere_recusat, NIHIL, NIHIL,
        NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("json_instrumentum", SECTIONES);
}
