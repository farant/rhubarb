/* probatio_strata.c - STRATA MACHINAE: lector inclusionum et iudicium,
 * per suturam fictam (arbores parvae in memoria): inclusio licita,
 * stratum superius, modulus non declaratus, exceptio, exceptio vana,
 * usus familiarum, partes hospitum, declaratio prava. */

#include "latina.h"
#include "piscina.h"
#include "chorda.h"
#include "xar.h"
#include "credo.h"
#include "strata.h"
#include <string.h>

#define CONTINET(s, litterae) \
    CREDO_CHORDA_CONTINET((s), \
        chorda_ex_literis((litterae), c->piscina))


/* ==================================================
 * Arbor ficta
 * ================================================== */

nomen structura {
    constans character* via;      /* NIHIL: terminus */
    constans character* textus;   /* NIHIL: enumerata, sed deleta */
} PlagulaFicta;

interior Xar*
_enumerare (
     vacuum* datum,
    Piscina* piscina)
{
    constans PlagulaFicta* p    = (constans PlagulaFicta*)datum;
                      Xar* viae = xar_creare(piscina,
                          (i32)magnitudo(chorda));

    per (; p->via != NIHIL; p++)
    {
        *(chorda*)xar_addere(viae) = chorda_ex_literis(p->via,
            piscina);
    }
    redde viae;
}

interior b32
_legere (
      vacuum* datum,
      chorda  via,
     Piscina* piscina,
      chorda* textus)
{
    constans PlagulaFicta* p = (constans PlagulaFicta*)datum;

    per (; p->via != NIHIL; p++)
    {
        si (   chorda_aequalis_literis(via, p->via)
            && p->textus != NIHIL)
        {
            *textus = chorda_ex_literis(p->textus, piscina);
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* declaratio communis: radix (systema), statua (nucleus), herba et
 * saxum (supellex), arx (ludus), tabula (extra). Pars prima;
 * exceptiones et clausura post eam */
#define CAPUT_DECLARATIONIS \
    "<strata><partes suffixa=\"_windows _macos\"/>" \
    "<stratum titulus=\"systema\">" \
    "<familia titulus=\"radix\" moduli=\"radix\"/></stratum>" \
    "<stratum titulus=\"nucleus\">" \
    "<familia titulus=\"statua\" moduli=\"statua\"/></stratum>"
#define SUPELLEX(usus) \
    "<stratum titulus=\"supellex\" familiae=\"declarandae\">" \
    "<familia titulus=\"herba\" moduli=\"herba\"" usus "/>" \
    "<familia titulus=\"saxum\" moduli=\"saxum\"/></stratum>"
#define CAUDA_DECLARATIONIS \
    "<stratum titulus=\"ludus\">" \
    "<familia titulus=\"arx\" moduli=\"arx\"" \
    " plagulae=\"tools/cursor.c\"/></stratum>" \
    "<externum titulus=\"applicationes\" patet=\"ludus\">" \
    "<familia titulus=\"tabula\" moduli=\"tabula\"/></externum>"

hic_manens constans character DECLARATIO[] =
    CAPUT_DECLARATIONIS SUPELLEX("") CAUDA_DECLARATIONIS "</strata>";
hic_manens constans character DECLARATIO_USUS[] =
    CAPUT_DECLARATIONIS SUPELLEX(" utitur=\"saxum\"")
    CAUDA_DECLARATIONIS "</strata>";
hic_manens constans character DECLARATIO_EXCEPTA[] =
    CAPUT_DECLARATIONIS SUPELLEX("") CAUDA_DECLARATIONIS
    "\n<exceptio ex=\"herba\" ad=\"arx\" gradus=\"VIII\""
    " causa=\"debitum\"/></strata>";

/* arbor licita: plagulae quas casus quisque mutat hic mutantur */
nomen structura {
    PlagulaFicta plagulae[XVI];
} ArborFicta;

interior vacuum
_arborem_parare (
             ArborFicta* a,
     constans character* declaratio)
{
    hic_manens constans PlagulaFicta LICITA[] = {
        { "strata.stml", NIHIL },
        { "lib/herba.c", "#include \"herba.h\"\n#include <stdio.h>\n" },
        { "include/radix.h", "/* nihil */\n" },
        { "include/statua.h", "#include \"radix.h\"\n" },
        { "include/herba.h", "#include \"statua.h\"\n" },
        { "include/saxum.h", "#include \"radix.h\"\n" },
        { "include/arx.h", "#include \"herba.h\"\n"
            "#include \"tabula.h\"\n" },
        { "tools/cursor.c", "#include \"arx.h\"\n" },
        { "include/tabula.h", "#include \"alienissima.h\"\n" },
        { "include/ignota.h", "#include \"arx.h\"\n" },
        { NIHIL, NIHIL }
    };

    memset(a, ZEPHYRUM, magnitudo(*a));
    memcpy(a->plagulae, LICITA, magnitudo(LICITA));
    a->plagulae[ZEPHYRUM].textus = declaratio;
}

/* textum plagulae mutare, aut plagulam novam addere */
interior vacuum
_ponere (
             ArborFicta* a,
     constans character* via,
     constans character* textus)
{
    i32 i = ZEPHYRUM;

    dum (   a->plagulae[i].via              != NIHIL
         && strcmp(a->plagulae[i].via, via) != ZEPHYRUM)
    {
        i++;
    }
    a->plagulae[i].via     = via;
    a->plagulae[i].textus  = textus;
}

interior StrataIudicium*
_iudicare (
    ArborFicta* a,
       Piscina* piscina,
        chorda* causa)
{
    UnitatesSutura sutura;

    sutura.datum               = a->plagulae;
    sutura.plagulas_enumerare  = _enumerare;
    sutura.plagulam_legere     = _legere;
    causa->datum               = NIHIL;
    causa->mensura             = ZEPHYRUM;
    redde strata_iudicare(&sutura, STRATA_DECLARATIO, piscina, causa);
}

/* vitium unum exspectatum: genus, via, linea */
interior constans StrataVitium*
_vitium_unum (
    constans StrataIudicium* j,
          StrataVitiumGenus  genus,
         constans character* via,
                        i32  linea)
{
    constans StrataVitium* v;

    CREDO_NECESSE_NON_NIHIL(j);
    CREDO_NECESSE(xar_numerus(j->vitia) == I);
    v = (constans StrataVitium*)xar_obtinere(j->vitia, ZEPHYRUM);
    CREDO_AEQUALIS_S32((s32)v->genus, (s32)genus);
    CREDO_CHORDA_AEQUALIS_LITERIS(v->via, via);
    CREDO_AEQUALIS_I32(v->linea, linea);
    redde v;
}


/* ==================================================
 * Sectiones
 * ================================================== */

interior vacuum
_sectio_lectio (
    CredoContextus* c)
{
    hic_manens constans character TEXTUS[] =
        "#include \"a.h\"\n"
        "/* #include \"non.h\"\n"
        "#include \"non.h\" */ # /* x */ include /* y */ <b.h>\n"
        "// longum \\\n"
        "#include \"non.h\"\n"
        "#ifdef _WIN32\n"
        "\t#  include \"c.h\"\r\n"
        "#endif\n"
        "#import <Cocoa/Cocoa.h>\n"
        "s = \"\\\"\\n\\\n"
        "#include \\\"non.h\\\"\"; x = '\"';\n"
        "y #include \"non.h\"\n"
        "#\\\n"
        "include \"d.h\"\n"
        "#include CAPUT\n"
        "#includere \"non.h\"\n"
        "#include \"e.h\"";
    hic_manens constans character* constans TITULI[] = {
        "a.h", "b.h", "c.h", "Cocoa/Cocoa.h", "d.h", "CAPUT", "e.h"
    };
    hic_manens constans i32 LINEAE[] = { I, III, VII, IX, XIII, XV,
        XVII };
    Xar* inclusiones = strata_inclusiones_legere(
        chorda_ex_literis(TEXTUS, c->piscina), c->piscina);
    i32 i;

    CREDO_NECESSE(xar_numerus(inclusiones) == VII);
    per (i = ZEPHYRUM; i < VII; i++)
    {
        constans StrataInclusio* n = (constans StrataInclusio*)
            xar_obtinere(inclusiones, i);

        CREDO_CHORDA_AEQUALIS_LITERIS(n->titulus, TITULI[i]);
        CREDO_AEQUALIS_I32(n->linea, LINEAE[i]);
        CREDO_VERUM(n->angulata == (i == I || i == III));
        CREDO_VERUM(n->obscura == (i == V));
    }
}

interior vacuum
_sectio_licita (
    CredoContextus* c)
{
        ArborFicta  a;
    StrataIudicium* j;
            chorda  causa;

    _arborem_parare(&a, DECLARATIO);
    j = _iudicare(&a, c->piscina, &causa);
    CREDO_NECESSE_NON_NIHIL(j);
    CREDO_AEQUALIS_I32(xar_numerus(j->vitia), ZEPHYRUM);
    CREDO_AEQUALIS_I32(xar_numerus(j->exceptiones), ZEPHYRUM);
    CREDO_AEQUALIS_I32(j->moduli, VII);
    /* tabula (extra) et ignota (non declarata, a nullo inclusa) non
     * leguntur */
    CREDO_AEQUALIS_I32(j->plagulae, VII);
    /* caput <stdio.h> non numeratur */
    CREDO_AEQUALIS_I32(j->inclusiones, VII);
}

interior vacuum
_sectio_superius (
    CredoContextus* c)
{
               ArborFicta  a;
    constans StrataVitium* v;
                   chorda  causa;

    CREDO_GRADUS("supellex ludum includit");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "lib/herba.c", "\n#include \"arx.h\"\n");
    v = _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_SUPERIUS, "lib/herba.c", II);
    CONTINET(v->causa, "herba (stratum 3 supellex)");
    CONTINET(v->causa, "arx (stratum 4 ludus)");

    CREDO_GRADUS("pars hospitis, ramus alterius hospitis, .m");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "lib/statua_macos.m",
        "#if defined(__APPLE__)\n#import \"herba.h\"\n#endif\n");
    v = _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_SUPERIUS, "lib/statua_macos.m", II);
    CONTINET(v->causa, "statua (stratum 2 nucleus)");

    CREDO_GRADUS("caput domesticum inter angulos non latet");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "include/statua.h", "#include <herba.h>\n");
    (vacuum)_vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_SUPERIUS, "include/statua.h", I);

    CREDO_GRADUS("externum supellectili clausum, ludo patet");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "include/herba.h",
        "#include \"../include/tabula.h\"\n");
    v = _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_SUPERIUS, "include/herba.h", I);
    CONTINET(v->causa, "tabula (extra strata: applicationes)");
}

interior vacuum
_sectio_non_declaratus (
    CredoContextus* c)
{
               ArborFicta  a;
    constans StrataVitium* v;
                   chorda  causa;

    CREDO_GRADUS("modulus novus sine loco");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "include/saxum.h", "#include \"ignota.h\"\n");
    v = _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_NON_DECLARATUS, "include/saxum.h", I);
    CONTINET(v->causa, "ignota");
    CONTINET(v->causa, "strata.stml");

    CREDO_GRADUS("inclusio per macrum legi nequit: vitium");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "include/saxum.h", "#include CAPUT\n");
    (vacuum)_vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_OBSCURA, "include/saxum.h", I);

    CREDO_GRADUS("modulus declaratus, plagula deleta");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "include/saxum.h", NIHIL);
    v = _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_MODULUS_ABSENS, "strata.stml", I);
    CONTINET(v->causa, "saxum");
}

interior vacuum
_sectio_exceptio (
    CredoContextus* c)
{
                 ArborFicta  a;
             StrataIudicium* j;
    constans StrataExceptio* e;
      constans StrataVitium* v;
                     chorda  causa;

    CREDO_GRADUS("exceptio declarata: nullum vitium, sed nominatur");
    _arborem_parare(&a, DECLARATIO_EXCEPTA);
    _ponere(&a, "lib/herba.c", "#include \"arx.h\"\n");
    j = _iudicare(&a, c->piscina, &causa);
    CREDO_NECESSE_NON_NIHIL(j);
    CREDO_AEQUALIS_I32(xar_numerus(j->vitia), ZEPHYRUM);
    CREDO_NECESSE(xar_numerus(j->exceptiones) == I);
    e = (constans StrataExceptio*)xar_obtinere(j->exceptiones,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(e->usus, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(e->gradus, "VIII");

    CREDO_GRADUS("par suum solum excusat");
    _ponere(&a, "include/saxum.h", "#include \"arx.h\"\n");
    (vacuum)_vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_SUPERIUS, "include/saxum.h", I);

    CREDO_GRADUS("exceptio vana vitium est");
    _arborem_parare(&a, DECLARATIO_EXCEPTA);
    v = _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_EXCEPTIO_VANA, "strata.stml", II);
    CONTINET(v->causa, "herba -> arx");
}

interior vacuum
_sectio_usus (
    CredoContextus* c)
{
               ArborFicta  a;
           StrataIudicium* j;
    constans StrataVitium* v;
                   chorda  causa;

    CREDO_GRADUS("familia alia sine utitur=");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "lib/herba.c", "#include \"saxum.h\"\n");
    v = _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_USUS_NON_DECLARATUS, "lib/herba.c", I);
    CONTINET(v->causa, "utitur=\"saxum\"");

    CREDO_GRADUS("cum utitur= licet");
    _arborem_parare(&a, DECLARATIO_USUS);
    _ponere(&a, "lib/herba.c", "#include \"saxum.h\"\n");
    j = _iudicare(&a, c->piscina, &causa);
    CREDO_NECESSE_NON_NIHIL(j);
    CREDO_AEQUALIS_I32(xar_numerus(j->vitia), ZEPHYRUM);

    CREDO_GRADUS("utitur= vanum vitium est");
    _arborem_parare(&a, DECLARATIO_USUS);
    v = _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_USUS_VANUS, "strata.stml", I);
    CONTINET(v->causa, "herba");
}

/* nihil iudicatum: NIHIL cum causa, numquam 'sanum' */
interior vacuum
_recusatur (
        CredoContextus* c,
    constans character* declaratio,
    constans character* causae_pars)
{
    ArborFicta a;
        chorda causa;

    _arborem_parare(&a, declaratio);
    CREDO_NIHIL(_iudicare(&a, c->piscina, &causa));
    CONTINET(causa, causae_pars);
}

interior vacuum
_sectio_recusatio (
    CredoContextus* c)
{
    ArborFicta a;
        chorda causa;

    _recusatur(c, NIHIL, "declaratio abest");
    _recusatur(c, "<strata><stratum", "STML illegibile");
    _recusatur(c, "<alia/>", "non est 'strata'");
    _recusatur(c, "<strata></strata>", "nullum stratum");
    _recusatur(c, "<strata><stratum titulus=\"a\" familae=\"x\">"
        "</stratum></strata>", "attributum ignotum 'familae'");
    _recusatur(c, "<strata><stratum titulus=\"a\" familiae=\"x\">"
        "</stratum></strata>", "familiae= ignotum 'x'");
    _recusatur(c, "<strata><stratum titulus=\"a\">"
        "<familia titulus=\"f\" moduli=\"m m\"/></stratum></strata>",
        "bis declaratus");
    _recusatur(c, "<strata><stratum titulus=\"a\""
        " familiae=\"declarandae\"><familia titulus=\"f\" moduli=\"m\""
        " utitur=\"g\"/></stratum></strata>",
        "familiam ignotam 'g'");
    _recusatur(c, "<strata><stratum titulus=\"a\">"
        "<familia titulus=\"f\" moduli=\"m\"/></stratum>"
        "<exceptio ex=\"m\" ad=\"n\" gradus=\"I\"/></strata>",
        "attributum 'causa' abest");

    CREDO_GRADUS("plagula vacua aut illegibilis");
    _arborem_parare(&a, DECLARATIO);
    _ponere(&a, "include/saxum.h", "");
    CREDO_NIHIL(_iudicare(&a, c->piscina, &causa));
    CONTINET(causa, "include/saxum.h");
}

#define CONSPECTUS_RECTUS \
    "# Titulus\n\n## `nucleus`\n\n### `statua`\n\n" \
    "| Modulus | Quid | Exemplum |\n|---|---|---|\n" \
    "| `statua` | simulacrum | `statua_ponere(&s, x)` |\n"
#define CAPUT_STATUAE \
    "#include \"radix.h\"\nvacuum\nstatua_ponere (\n    s32 x);\n"

/* arbor cuius nucleus documentum habet */
interior constans StrataVitium*
_conspectus_vitium_unum (
        CredoContextus* c,
    constans character* documentum,
                   i32  linea)
{
    hic_manens constans character DECLARATA[] =
        "<strata><stratum titulus=\"systema\">"
        "<familia titulus=\"radix\" moduli=\"radix\"/></stratum>"
        "<stratum titulus=\"nucleus\" conspectus=\"docs/index.md\">"
        "<familia titulus=\"statua\" moduli=\"statua\"/></stratum>"
        "</strata>";
    ArborFicta a;
        chorda causa;

    _arborem_parare(&a, DECLARATA);
    _ponere(&a, "include/statua.h", CAPUT_STATUAE);
    _ponere(&a, "docs/index.md", documentum);
    si (linea == MXXIV)   /* sanum exspectatur */
    {
        StrataIudicium* j = _iudicare(&a, c->piscina, &causa);

        CREDO_NON_NIHIL(j);
        CREDO_AEQUALIS_I32(xar_numerus(j->vitia), ZEPHYRUM);
        redde NIHIL;
    }
    redde _vitium_unum(_iudicare(&a, c->piscina, &causa),
        STRATA_CONSPECTUS, "docs/index.md", linea);
}

interior vacuum
_sectio_conspectus (
    CredoContextus* c)
{
    constans StrataVitium* v;

    CREDO_GRADUS("documentum rectum; systema non poscitur");
    (vacuum)_conspectus_vitium_unum(c, CONSPECTUS_RECTUS, MXXIV);

    CREDO_GRADUS("modulus abest");
    v = _conspectus_vitium_unum(c, "## `nucleus`\n", ZEPHYRUM);
    CONTINET(v->causa, "statua in conspectu abest");

    CREDO_GRADUS("modulus bis scriptus");
    v = _conspectus_vitium_unum(c, CONSPECTUS_RECTUS
        "| `statua` | iterum | `statua_ponere(x)` |\n", X);
    CONTINET(v->causa, "bis scriptus");

    CREDO_GRADUS("modulus ignotus");
    v = _conspectus_vitium_unum(c, CONSPECTUS_RECTUS
        "| `sttua` | error scripturae | `statua_ponere(x)` |\n", X);
    CONTINET(v->causa, "sttua non declaratus");

    CREDO_GRADUS("sub familia aliena");
    v = _conspectus_vitium_unum(c, "## `nucleus`\n### `radix`\n"
        "| `statua` | simulacrum | `statua_ponere(x)` |\n", III);
    CONTINET(v->causa, "aliena");

    CREDO_GRADUS("exemplum functionem quae abiit vocat");
    v = _conspectus_vitium_unum(c, "## `nucleus`\n### `statua`\n"
        "| `statua` | simulacrum | `statua_pone(x)` |\n", III);
    CONTINET(v->causa, "statua_pone");

    CREDO_GRADUS("ordo sine exemplo");
    v = _conspectus_vitium_unum(c, "## `nucleus`\n### `statua`\n"
        "| `statua` | simulacrum | |\n", III);
    CONTINET(v->causa, "nihil ex capite");
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "lectio", _sectio_lectio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "licita", _sectio_licita, NIHIL, NIHIL, NIHIL, NIHIL },
    { "superius", _sectio_superius, NIHIL, NIHIL, NIHIL, NIHIL },
    { "non_declaratus", _sectio_non_declaratus, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "exceptio", _sectio_exceptio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "usus", _sectio_usus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "conspectus", _sectio_conspectus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recusatio", _sectio_recusatio, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("strata", SECTIONES);
}
