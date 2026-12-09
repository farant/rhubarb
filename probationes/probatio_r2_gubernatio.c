/* probatio_r2_gubernatio.c - r2_gubernatio: petitiones et responsa
 * Cloudflare pro situlis et seris (aerarium-plan T6).
 *
 * Nulla rete: petitiones per http_petitio_visus inspiciuntur, responsa
 * manu scripta sunt forma documentorum Cloudflare. Signum et
 * rationarium hic FICTA sunt, numquam vera. */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "chorda.h"
#include "xar.h"
#include "http.h"
#include "r2_gubernatio.h"
#include <string.h>

#define RATIONARIUM_FICTUM  "0123456789abcdef0123456789abcdef"
#define SIGNUM_FICTUM       "signum-fictum-0123456789"
#define VIA_SITULARUM \
    "/client/v4/accounts/" RATIONARIUM_FICTUM "/r2/buckets"

#define INVOLUCRUM_ANTE \
    "{\"success\":true,\"errors\":[],\"messages\":[],\"result\":"

interior chorda
_l (
    constans character* litterae,
               Piscina* p)
{
    redde chorda_ex_literis(litterae, p);
}

interior R2Situla
_situla (
    constans character* titulus,
    constans character* iurisdictio,
    constans character* locus,
           R2SeraGenus  genus,
                   i32  dies,
               Piscina* p)
{
    R2Situla s;

    memset(&s, ZEPHYRUM, magnitudo(s));
    s.titulus      = _l(titulus, p);
    s.iurisdictio  = _l(iurisdictio, p);
    si (locus)
    {
        s.locus = _l(locus, p);
    }
    s.sera.genus  = genus;
    s.sera.dies   = dies;
    redde s;
}

/* valor capitis petitionis; numerus = quot capita eo titulo */
interior chorda
_caput (
      HttpPetitioVisus  visus,
    constans character* titulus,
                   i32* numerus,
               Piscina* p)
{
    chorda valor;
       i32 k;

    valor.datum    = NIHIL;
    valor.mensura  = ZEPHYRUM;
    *numerus       = ZEPHYRUM;
    per (k = ZEPHYRUM; k < visus.capita_numerus; k++)
    {
        si (chorda_aequalis_case_insensitivus(visus.capita[k].titulus,
            chorda_ex_literis(titulus, p)))
        {
            valor = visus.capita[k].valor;
            (*numerus)++;
        }
    }
    redde valor;
}

/* signum in nullo loco petitionis praeter caput Authorization */
interior b32
_signum_solum_in_capite (
    HttpPetitioVisus  visus,
             Piscina* p)
{
    chorda signum = _l(SIGNUM_FICTUM, p);
       i32 k;

    si (   chorda_continet(visus.via, signum)
        || chorda_continet(visus.corpus, signum)
        || chorda_continet(visus.hospes, signum))
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < visus.capita_numerus; k++)
    {
        si (   chorda_continet(visus.capita[k].valor, signum)
            && !chorda_aequalis_literis(visus.capita[k].titulus,
            "Authorization"))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior vacuum
_petitionem_probare (
          HttpPetitio* petitio,
         HttpMethodus  methodus,
    constans character* via,
    constans character* iurisdictio,
    constans character* corpus,
              Piscina* p)
{
    HttpPetitioVisus visus;
              chorda valor;
                 i32 numerus;

    CREDO_NECESSE(petitio != NIHIL);
    visus = http_petitio_visus(petitio);
    CREDO_AEQUALIS_I32((i32)visus.methodus, (i32)methodus);
    CREDO_CHORDA_AEQUALIS_LITERIS(visus.schema, "https");
    CREDO_CHORDA_AEQUALIS_LITERIS(visus.hospes, R2_HOSPES);
    CREDO_CHORDA_AEQUALIS_LITERIS(visus.via, via);
    valor = _caput(visus, "Authorization", &numerus, p);
    CREDO_AEQUALIS_I32(numerus, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(valor, "Bearer " SIGNUM_FICTUM);
    valor = _caput(visus, "cf-r2-jurisdiction", &numerus, p);
    CREDO_AEQUALIS_I32(numerus, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(valor, iurisdictio);
    CREDO_VERUM(_signum_solum_in_capite(visus, p));
    si (corpus)
    {
        CREDO_CHORDA_AEQUALIS_LITERIS(visus.corpus, corpus);
        valor = _caput(visus, "Content-Type", &numerus, p);
        CREDO_AEQUALIS_I32(numerus, I);
        CREDO_CHORDA_AEQUALIS_LITERIS(valor, "application/json");
    }
    alioquin
    {
        CREDO_AEQUALIS_I32(visus.corpus.mensura, ZEPHYRUM);
    }
}

interior vacuum
_sectio_petitiones (
    CredoContextus* cx)
{
     Piscina* p            = cx->piscina;
      chorda  rationarium  = _l(RATIONARIUM_FICTUM, p);
      chorda  signum       = _l(SIGNUM_FICTUM, p);
    R2Situla  s;

    CREDO_GRADUS("situlam legere");
    s = _situla("arca-proba", "default", "enam", R2_SERA_DIES, I, p);
    _petitionem_probare(r2_petitio_situlam_legere(rationarium, &s,
        signum, p),
        HTTP_GET, VIA_SITULARUM "/arca-proba", "default", NIHIL, p);

    CREDO_GRADUS("situlam creare");
    _petitionem_probare(r2_petitio_situlam_creare(rationarium, &s,
        signum, p),
        HTTP_POST, VIA_SITULARUM, "default",
        "{\"name\":\"arca-proba\",\"locationHint\":\"enam\","
        "\"storageClass\":\"Standard\"}", p);

    CREDO_GRADUS("situlam creare sine loco, iurisdictio eu");
    s = _situla("domus-arca", "eu", NIHIL, R2_SERA_PERPETUA, ZEPHYRUM,
            p);
    _petitionem_probare(r2_petitio_situlam_creare(rationarium, &s,
        signum, p),
        HTTP_POST, VIA_SITULARUM, "eu",
        "{\"name\":\"domus-arca\",\"storageClass\":\"Standard\"}", p);

    CREDO_GRADUS("seram legere");
    _petitionem_probare(r2_petitio_seram_legere(rationarium, &s, signum,
        p),
        HTTP_GET, VIA_SITULARUM "/domus-arca/lock", "eu", NIHIL, p);

    CREDO_GRADUS("seram ponere: perpetua");
    _petitionem_probare(r2_petitio_seram_ponere(rationarium, &s, signum,
        p),
        HTTP_PUT, VIA_SITULARUM "/domus-arca/lock", "eu",
        "{\"rules\":[{\"id\":\"aerarium-sera\",\"enabled\":true,"
        "\"prefix\":\"\",\"condition\":{\"type\":\"Indefinite\"}}]}",
        p);

    CREDO_GRADUS("seram ponere: dies I");
    s = _situla("arca-proba", "default", "enam", R2_SERA_DIES, I, p);
    _petitionem_probare(r2_petitio_seram_ponere(rationarium, &s, signum,
        p),
        HTTP_PUT, VIA_SITULARUM "/arca-proba/lock", "default",
        "{\"rules\":[{\"id\":\"aerarium-sera\",\"enabled\":true,"
        "\"prefix\":\"\",\"condition\":{\"type\":\"Age\","
        "\"maxAgeSeconds\":86400}}]}", p);

    CREDO_GRADUS("seram ponere: dies maximi (numerus non involvitur)");
    s.sera.dies = R2_DIES_MAXIMI;
    _petitionem_probare(r2_petitio_seram_ponere(rationarium, &s, signum,
        p),
        HTTP_PUT, VIA_SITULARUM "/arca-proba/lock", "default",
        "{\"rules\":[{\"id\":\"aerarium-sera\",\"enabled\":true,"
        "\"prefix\":\"\",\"condition\":{\"type\":\"Age\","
        "\"maxAgeSeconds\":3153600000}}]}", p);
}

/* quattuor aedificatores omnes NIHIL reddunt */
interior vacuum
_omnes_recusant (
               chorda  rationarium,
    constans R2Situla* s,
               chorda  signum,
              Piscina* p)
{
    CREDO_VERUM(r2_petitio_situlam_legere(rationarium, s, signum, p)
        == NIHIL);
    CREDO_VERUM(r2_petitio_situlam_creare(rationarium, s, signum, p)
        == NIHIL);
    CREDO_VERUM(r2_petitio_seram_legere(rationarium, s, signum, p)
        == NIHIL);
    CREDO_VERUM(r2_petitio_seram_ponere(rationarium, s, signum, p)
        == NIHIL);
}

interior vacuum
_sectio_petitiones_recusatae (
    CredoContextus* cx)
{
      Piscina* p            = cx->piscina;
       chorda  rationarium  = _l(RATIONARIUM_FICTUM, p);
       chorda  signum       = _l(SIGNUM_FICTUM, p);
       chorda  longum;
     R2Situla  bona;
     R2Situla  s;
    character* octeti;

    bona = _situla("arca-proba", "default", "enam", R2_SERA_DIES, I, p);

    CREDO_GRADUS("signum malum: vacuum, linea nova, spatium, nimium");
    _omnes_recusant(rationarium, &bona, _l("", p), p);
    _omnes_recusant(rationarium, &bona, _l("signum\r\nX-Aliud: 1", p),
        p);
    _omnes_recusant(rationarium, &bona, _l("signum fictum", p), p);
    _omnes_recusant(rationarium, &bona, _l("signum\177", p), p);
    octeti = (character*)piscina_allocare(p, R2_SIGNUM_MAXIMUM + II);
    memset(octeti, 'a', R2_SIGNUM_MAXIMUM + I);
    octeti[R2_SIGNUM_MAXIMUM + I]  = '\0';
    longum                         = _l(octeti, p);
    _omnes_recusant(rationarium, &bona, longum, p);
    longum.mensura = R2_SIGNUM_MAXIMUM;
    CREDO_VERUM(r2_petitio_situlam_legere(rationarium, &bona, longum, p)
        != NIHIL);

    CREDO_GRADUS("rationarium malum");
    _omnes_recusant(_l("0123456789abcdef0123456789abcde", p), &bona,
        signum, p);
    _omnes_recusant(_l("0123456789ABCDEF0123456789abcdef", p), &bona,
        signum, p);
    _omnes_recusant(_l("0123456789abcdef/../456789abcdef", p), &bona,
        signum, p);

    CREDO_GRADUS("titulus, iurisdictio, locus mali");
    s = _situla("ab", "default", "enam", R2_SERA_DIES, I, p);
    _omnes_recusant(rationarium, &s, signum, p);
    s = _situla("arca/lock", "default", "enam", R2_SERA_DIES, I, p);
    _omnes_recusant(rationarium, &s, signum, p);
    s = _situla("arca-proba", "fedramp", "enam", R2_SERA_DIES, I, p);
    _omnes_recusant(rationarium, &s, signum, p);
    s = _situla("arca-proba", "default", "luna", R2_SERA_DIES, I, p);
    _omnes_recusant(rationarium, &s, signum, p);

    CREDO_GRADUS("seram ponere: nulla, alia, dies extra fines");
    s = _situla("arca-proba", "default", "enam", R2_SERA_NULLA, I, p);
    CREDO_VERUM(r2_petitio_seram_ponere(rationarium, &s, signum, p)
        == NIHIL);
    CREDO_VERUM(r2_petitio_seram_legere(rationarium, &s, signum, p)
        != NIHIL);
    s.sera.genus = R2_SERA_ALIA;
    CREDO_VERUM(r2_petitio_seram_ponere(rationarium, &s, signum, p)
        == NIHIL);
    s.sera.genus  = R2_SERA_DIES;
    s.sera.dies   = ZEPHYRUM;
    CREDO_VERUM(r2_petitio_seram_ponere(rationarium, &s, signum, p)
        == NIHIL);
    s.sera.dies = R2_DIES_MAXIMI + I;
    CREDO_VERUM(r2_petitio_seram_ponere(rationarium, &s, signum, p)
        == NIHIL);
}

interior vacuum
_sectio_tituli (
    CredoContextus* cx)
{
    Piscina* p = cx->piscina;

    CREDO_GRADUS("tituli sitularum");
    CREDO_VERUM(r2_titulus_validus(_l("abc", p)));
    CREDO_VERUM(r2_titulus_validus(_l("arca-proba-9", p)));
    CREDO_VERUM(r2_titulus_validus(_l(
        "a2345678901234567890123456789012345678901234567890"
        "1234567890123",
        p)));
    CREDO_FALSUM(r2_titulus_validus(_l(
        "a2345678901234567890123456789012345678901234567890"
        "12345678901234",
        p)));
    CREDO_FALSUM(r2_titulus_validus(_l("", p)));
    CREDO_FALSUM(r2_titulus_validus(_l("ab", p)));
    CREDO_FALSUM(r2_titulus_validus(_l("-abc", p)));
    CREDO_FALSUM(r2_titulus_validus(_l("abc-", p)));
    CREDO_FALSUM(r2_titulus_validus(_l("Abc", p)));
    CREDO_FALSUM(r2_titulus_validus(_l("a.c", p)));
    CREDO_FALSUM(r2_titulus_validus(_l("a_c", p)));
    CREDO_FALSUM(r2_titulus_validus(_l("a c", p)));

    CREDO_GRADUS("rationarium");
    CREDO_VERUM(r2_rationarium_validum(_l(RATIONARIUM_FICTUM, p)));
    CREDO_FALSUM(r2_rationarium_validum(_l("", p)));
    CREDO_FALSUM(r2_rationarium_validum(_l(RATIONARIUM_FICTUM "0", p)));
    CREDO_FALSUM(r2_rationarium_validum(_l(
        "0123456789abcdef0123456789abcdeg", p)));
}

#define DESCRIPTIO_BONA \
    "<r2 rationarium=\"" RATIONARIUM_FICTUM "\">\n" \
    "  <!-- situla probationis -->\n" \
    "  <situla titulus=\"arca-proba\" iurisdictio=\"default\"" \
    " locus=\"enam\">\n" \
    "    <sera dies=\"1\"/>\n" \
    "  </situla>\n" \
    "  <situla titulus=\"domus-arca\" iurisdictio=\"eu\">\n" \
    "    <sera perpetua=\"verum\"/>\n" \
    "  </situla>\n" \
    "</r2>\n"

interior vacuum
_sectio_descriptio (
    CredoContextus* cx)
{
         Piscina* p = cx->piscina;
    R2Descriptio  d;
          chorda  causa;
        R2Situla* s;

    CREDO_GRADUS("exemplum designi legitur");
    CREDO_NECESSE(r2_descriptionem_legere(_l(DESCRIPTIO_BONA, p), &d,
        &causa, p));
    CREDO_AEQUALIS_I32(causa.mensura, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(d.rationarium, RATIONARIUM_FICTUM);
    CREDO_NECESSE(d.situlae != NIHIL);
    CREDO_NECESSE(xar_numerus(d.situlae) == II);
    s = (R2Situla*)xar_obtinere(d.situlae, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(s->titulus, "arca-proba");
    CREDO_CHORDA_AEQUALIS_LITERIS(s->iurisdictio, "default");
    CREDO_CHORDA_AEQUALIS_LITERIS(s->locus, "enam");
    CREDO_AEQUALIS_I32((i32)s->sera.genus, (i32)R2_SERA_DIES);
    CREDO_AEQUALIS_I32(s->sera.dies, I);
    s = (R2Situla*)xar_obtinere(d.situlae, I);
    CREDO_CHORDA_AEQUALIS_LITERIS(s->titulus, "domus-arca");
    CREDO_CHORDA_AEQUALIS_LITERIS(s->iurisdictio, "eu");
    CREDO_AEQUALIS_I32(s->locus.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)s->sera.genus, (i32)R2_SERA_PERPETUA);

    CREDO_GRADUS("dies maximi");
    CREDO_VERUM(r2_descriptionem_legere(_l(
        "<r2 rationarium=\"" RATIONARIUM_FICTUM "\"><situla"
        " titulus=\"abc\" iurisdictio=\"us\" locus=\"oc\"><sera"
        " dies=\"36500\"/></situla></r2>", p), &d, &causa, p));
    s = (R2Situla*)xar_obtinere(d.situlae, ZEPHYRUM);
    CREDO_AEQUALIS_I32(s->sera.dies, R2_DIES_MAXIMI);
}

#define RAD   "<r2 rationarium=\"" RATIONARIUM_FICTUM "\">"
#define SIT   "<situla titulus=\"abc\" iurisdictio=\"default\">"
#define SER   "<sera dies=\"7\"/>"
#define FIN   "</situla></r2>"

nomen structura {
    constans character* stml;
    constans character* causa;   /* pars causae exspectata */
} DescriptioMala;

hic_manens constans DescriptioMala DESCRIPTIONES_MALAE[] = {
    { "", "non STML" },
    { "<r2 rationarium=\"x\"", "non STML" },
    { "<s3 rationarium=\"" RATIONARIUM_FICTUM "\">" SIT SER
      "</situla></s3>", "radix non 'r2'" },
    { "<r2>" SIT SER FIN, "rationarium" },
    { "<r2 rationarium=\"0123\">" SIT SER FIN, "rationarium" },
    { "<r2 rationarium=\"" RATIONARIUM_FICTUM "\" signum=\"s\">" SIT
      SER FIN, "attributum ignotum: signum" },
    { RAD "</r2>", "situla nulla" },
    { RAD "<vas titulus=\"abc\"/></r2>", "elementum ignotum: vas" },
    { RAD "textus" SIT SER FIN, "textus ignotus" },
    { RAD "<situla iurisdictio=\"default\">" SER FIN, "titulus" },
    { RAD "<situla titulus=\"ab\" iurisdictio=\"default\">" SER FIN,
      "titulus invalidus: ab" },
    { RAD "<situla titulus=\"Arca\" iurisdictio=\"default\">" SER FIN,
      "titulus invalidus: Arca" },
    { RAD SIT SER "</situla>" SIT SER FIN, "titulus iteratus: abc" },
    { RAD "<situla titulus=\"abc\">" SER FIN, "iurisdictio" },
    { RAD "<situla titulus=\"abc\" iurisdictio=\"fedramp\">" SER FIN,
      "iurisdictio ignota: fedramp" },
    { RAD "<situla titulus=\"abc\" iurisdictio=\"default\""
      " locus=\"luna\">" SER FIN, "locus ignotus: luna" },
    { RAD "<situla titulus=\"abc\" iurisdictio=\"default\""
      " classis=\"x\">" SER FIN, "attributum ignotum: classis" },
    { RAD "<situla titulus=\"abc\" titulus=\"abd\""
      " iurisdictio=\"default\">" SER FIN,
      "attributum iteratum: titulus" },
    { RAD SIT SER FIN "<r2 rationarium=\"" RATIONARIUM_FICTUM "\"/>",
      "radix non unica" },
    { RAD SIT FIN, "sera deest" },
    { RAD SIT SER SER FIN, "sera duplex" },
    { RAD SIT "<regula dies=\"7\"/>" FIN, "elementum ignotum: regula" },
    { RAD SIT "<sera/>" FIN, "sera: nec dies nec perpetua" },
    { RAD SIT "<sera dies=\"7\" perpetua=\"verum\"/>" FIN,
      "sera: et dies et perpetua" },
    { RAD SIT "<sera dies=\"0\"/>" FIN, "dies" },
    { RAD SIT "<sera dies=\"36501\"/>" FIN, "dies" },
    { RAD SIT "<sera dies=\"-1\"/>" FIN, "dies" },
    { RAD SIT "<sera dies=\"07\"/>" FIN, "dies" },
    { RAD SIT "<sera dies=\"7d\"/>" FIN, "dies" },
    { RAD SIT "<sera dies=\"99999999999\"/>" FIN, "dies" },
    { RAD SIT "<sera dies=\"4294967303\"/>" FIN, "dies" },
    { RAD SIT "<sera dies=\"1/\"/>" FIN, "dies" },
    { RAD SIT "<sera dies=\"\"/>" FIN, "dies" },
    { RAD SIT "<sera perpetua=\"falsum\"/>" FIN, "perpetua" },
    { RAD SIT "<sera perpetua/>" FIN, "perpetua" },
    { RAD SIT "<sera dies=\"7\" prefixum=\"a\"/>" FIN,
      "attributum ignotum: prefixum" },
    { RAD SIT "<sera dies=\"7\"><x/></sera>" FIN, "sera: liberi" },
    { NIHIL, NIHIL }
};

interior vacuum
_sectio_descriptio_recusata (
    CredoContextus* cx)
{
         Piscina* p = cx->piscina;
    R2Descriptio  d;
          chorda  causa;
             i32  k;

    per (k = ZEPHYRUM; DESCRIPTIONES_MALAE[k].stml; k++)
    {
        CREDO_GRADUS(DESCRIPTIONES_MALAE[k].causa);
        memset(&d, 0xFF, magnitudo(d));
        CREDO_FALSUM(r2_descriptionem_legere(_l(
            DESCRIPTIONES_MALAE[k].stml, p), &d, &causa, p));
        CREDO_CHORDA_INCIPIT(causa, _l("descriptio: ", p));
        CREDO_CHORDA_CONTINET(causa, _l(DESCRIPTIONES_MALAE[k].causa,
            p));
        CREDO_VERUM(d.situlae == NIHIL);
        CREDO_AEQUALIS_I32(d.rationarium.mensura, ZEPHYRUM);
    }
}

interior HttpResponsum
_responsum (
                   i32  status,
    constans character* corpus,
               Piscina* p)
{
    HttpResponsum r;

    memset(&r, ZEPHYRUM, magnitudo(r));
    r.status = status;
    r.corpus = _l(corpus, p);
    redde r;
}

#define SITULA_RESULTUS \
    "{\"name\":\"arca-proba\",\"creation_date\":" \
    "\"2026-12-09T10:00:00.000Z\",\"location\":\"enam\"," \
    "\"jurisdiction\":\"default\",\"storage_class\":\"Standard\"}"

#define REGULA_DIEI \
    "{\"id\":\"aerarium-sera\",\"enabled\":true,\"prefix\":\"\"," \
    "\"condition\":{\"type\":\"Age\",\"maxAgeSeconds\":86400}}"

#define REGULA_PERPETUA \
    "{\"id\":\"aerarium-sera\",\"enabled\":true,\"prefix\":\"\"," \
    "\"condition\":{\"type\":\"Indefinite\"}}"

interior vacuum
_sectio_responsa_bona (
    CredoContextus* cx)
{
           Piscina* p = cx->piscina;
     HttpResponsum  r;
    R2SitulaStatus  status;
            chorda  causa;
               Xar* regulae;
          R2Regula* regula;

    CREDO_GRADUS("situla adest");
    r = _responsum(200, INVOLUCRUM_ANTE SITULA_RESULTUS "}", p);
    CREDO_NECESSE(r2_responsum_situlae(&r, &status, &causa, p));
    CREDO_VERUM(status.adest);
    CREDO_CHORDA_AEQUALIS_LITERIS(status.titulus, "arca-proba");
    CREDO_CHORDA_AEQUALIS_LITERIS(status.locus, "enam");
    CREDO_CHORDA_AEQUALIS_LITERIS(status.iurisdictio, "default");
    CREDO_CHORDA_AEQUALIS_LITERIS(status.classis, "Standard");
    CREDO_AEQUALIS_I32(causa.mensura, ZEPHYRUM);

    CREDO_GRADUS("situla sine campis optionalibus");
    r = _responsum(200, INVOLUCRUM_ANTE "{\"name\":\"abc\"}}", p);
    CREDO_NECESSE(r2_responsum_situlae(&r, &status, &causa, p));
    CREDO_VERUM(status.adest);
    CREDO_AEQUALIS_I32(status.locus.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32(status.iurisdictio.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32(status.classis.mensura, ZEPHYRUM);

    CREDO_GRADUS("situla abest (404)");
    r = _responsum(404, "{\"success\":false,\"errors\":[{\"code\":"
            "10006,\"message\":\"The specified bucket does not"
            " exist.\"}],\"messages\":[],\"result\":null}", p);
    memset(&status, 0xFF, magnitudo(status));
    CREDO_NECESSE(r2_responsum_situlae(&r, &status, &causa, p));
    CREDO_FALSUM(status.adest);
    CREDO_AEQUALIS_I32(status.titulus.mensura, ZEPHYRUM);

    CREDO_GRADUS("index regularum vacuus");
    r        = _responsum(200, INVOLUCRUM_ANTE "{\"rules\":[]}}", p);
    regulae  = NIHIL;
    CREDO_NECESSE(r2_responsum_serae(&r, &regulae, &causa, p));
    CREDO_NECESSE(regulae != NIHIL);
    CREDO_AEQUALIS_I32((i32)xar_numerus(regulae), ZEPHYRUM);

    CREDO_GRADUS("result sine regulis");
    r        = _responsum(200, INVOLUCRUM_ANTE "{}}", p);
    regulae  = NIHIL;
    CREDO_NECESSE(r2_responsum_serae(&r, &regulae, &causa, p));
    CREDO_NECESSE(regulae != NIHIL);
    CREDO_AEQUALIS_I32((i32)xar_numerus(regulae), ZEPHYRUM);

    CREDO_GRADUS("regula Age");
    r = _responsum(200, INVOLUCRUM_ANTE "{\"rules\":[" REGULA_DIEI
            "]}}", p);
    CREDO_NECESSE(r2_responsum_serae(&r, &regulae, &causa, p));
    CREDO_NECESSE(xar_numerus(regulae) == I);
    regula = (R2Regula*)xar_obtinere(regulae, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(regula->identitas, "aerarium-sera");
    CREDO_AEQUALIS_I32(regula->prefixum.mensura, ZEPHYRUM);
    CREDO_VERUM(regula->activa);
    CREDO_AEQUALIS_I32((i32)regula->sera.genus, (i32)R2_SERA_DIES);
    CREDO_AEQUALIS_I32(regula->sera.dies, I);

    CREDO_GRADUS("regula Indefinite");
    r = _responsum(200, INVOLUCRUM_ANTE "{\"rules\":[" REGULA_PERPETUA
            "]}}", p);
    CREDO_NECESSE(r2_responsum_serae(&r, &regulae, &causa, p));
    CREDO_NECESSE(xar_numerus(regulae) == I);
    regula = (R2Regula*)xar_obtinere(regulae, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)regula->sera.genus, (i32)R2_SERA_PERPETUA);

    CREDO_GRADUS("regulae aliae: lectio non deficit");
    r = _responsum(200, INVOLUCRUM_ANTE "{\"rules\":["
            "{\"id\":\"a\",\"enabled\":false,\"prefix\":\"acta/\","
            "\"condition\":{\"type\":\"Age\",\"maxAgeSeconds\":"
            "3153600000}},"
            "{\"id\":\"b\",\"enabled\":true,"
            "\"condition\":{\"type\":\"Age\",\"maxAgeSeconds\":3600}},"
            "{\"id\":\"c\",\"enabled\":true,\"prefix\":\"\","
            "\"condition\":{\"type\":\"Date\",\"date\":"
            "\"2030-01-01T00:00:00Z\"}},"
            "{\"id\":\"d\",\"enabled\":true,\"prefix\":\"\","
            "\"condition\":{\"type\":\"Novum\"}},"
            "{\"id\":\"e\",\"enabled\":true,\"prefix\":\"\","
            "\"condition\":{\"type\":\"Age\",\"maxAgeSeconds\":"
            "3153686400}},"
            "{\"id\":\"f\",\"enabled\":true,\"prefix\":\"\","
            "\"condition\":{\"type\":\"Age\",\"maxAgeSeconds\":0}}"
            "]}}", p);
    CREDO_NECESSE(r2_responsum_serae(&r, &regulae, &causa, p));
    CREDO_NECESSE(xar_numerus(regulae) == VI);
    regula = (R2Regula*)xar_obtinere(regulae, ZEPHYRUM);
    CREDO_FALSUM(regula->activa);
    CREDO_CHORDA_AEQUALIS_LITERIS(regula->prefixum, "acta/");
    CREDO_AEQUALIS_I32((i32)regula->sera.genus, (i32)R2_SERA_DIES);
    CREDO_AEQUALIS_I32(regula->sera.dies, R2_DIES_MAXIMI);
    regula = (R2Regula*)xar_obtinere(regulae, I);
    CREDO_AEQUALIS_I32(regula->prefixum.mensura, ZEPHYRUM);
    CREDO_AEQUALIS_I32((i32)regula->sera.genus, (i32)R2_SERA_ALIA);
    regula = (R2Regula*)xar_obtinere(regulae, II);
    CREDO_AEQUALIS_I32((i32)regula->sera.genus, (i32)R2_SERA_ALIA);
    regula = (R2Regula*)xar_obtinere(regulae, III);
    CREDO_AEQUALIS_I32((i32)regula->sera.genus, (i32)R2_SERA_ALIA);
    regula = (R2Regula*)xar_obtinere(regulae, IV);
    CREDO_AEQUALIS_I32((i32)regula->sera.genus, (i32)R2_SERA_ALIA);
    regula = (R2Regula*)xar_obtinere(regulae, V);
    CREDO_AEQUALIS_I32((i32)regula->sera.genus, (i32)R2_SERA_ALIA);
}

nomen structura {
                   i32  status;
    constans character* corpus;
    constans character* causa;    /* pars causae exspectata */
    constans character* causa_altera;
} ResponsumMalum;

#define ERRORES_403 \
    "{\"success\":false,\"errors\":[{\"code\":10000,\"message\":" \
    "\"Authentication error\"}],\"messages\":[],\"result\":null}"

/* utrique lectori mala */
hic_manens constans ResponsumMalum RESPONSA_MALA[] = {
    { 403, ERRORES_403, "r2: status 403",
        "10000 Authentication error" },
    { 500, "<html><body>Internal error " SIGNUM_FICTUM
      "</body></html>", "r2: status 500", "non objectum JSON" },
    { 200, "{\"success\":false,\"errors\":[{\"code\":10001,"
      "\"message\":\"Nescio\"},{\"code\":10002,\"message\":"
      "\"Alterum\"}],\"messages\":[],\"result\":null}",
      "r2: status 200", "10001 Nescio; 10002 Alterum" },
    { 200, "{\"success\":true,\"errors\":[],\"messages\":[]}",
      "r2: status 200", "result deest" },
    { 200, "{\"success\":true,\"errors\":[],\"messages\":[],"
      "\"result\":null}", "r2: status 200", "result deest" },
    { 200, "{\"success\":true,\"errors\":[],\"messages\":[],"
      "\"result\":[1]}", "r2: status 200", "result deest" },
    { 200, "{\"errors\":[],\"messages\":[],\"result\":{\"name\":"
      "\"abc\",\"rules\":[]}}", "r2: status 200", "success deest" },
    { 200, "{\"success\":\"true\",\"result\":{\"name\":\"abc\","
      "\"rules\":[]}}", "r2: status 200", "success deest" },
    { 200, INVOLUCRUM_ANTE "{\"name\":\"abc\",\"rules\":[",
      "r2: status 200", "non objectum JSON" },
    { 200, "", "r2: status 200", "non objectum JSON" },
    { 200, "[1,2]", "r2: status 200", "non objectum JSON" },
    { 204, "", "r2: status 204", "non objectum JSON" },
    { 301, "", "r2: status 301", "non objectum JSON" },
    { 300, INVOLUCRUM_ANTE "{\"name\":\"abc\",\"rules\":[]}}",
      "r2: status 300", "r2: status 300" },
    { 199, INVOLUCRUM_ANTE "{\"name\":\"abc\",\"rules\":[]}}",
      "r2: status 199", "r2: status 199" },
    { 429, "{\"success\":false,\"errors\":[{\"code\":971,"
      "\"message\":\"Lente\\r\\nX: \\u0001\\u00e9 fac\"}]}",
      "r2: status 429", "971 Lente??X: ??? fac" },
    { 400, "{\"success\":false,\"errors\":[{\"message\":\"sine"
      " codice\"},{\"code\":\"x\"},7]}", "r2: status 400",
      "0 sine codice" },
    { 0, NIHIL, NIHIL, NIHIL }
};

/* lectori situlae solum mala */
hic_manens constans ResponsumMalum SITULAE_MALAE[] = {
    { 200, INVOLUCRUM_ANTE "{\"location\":\"enam\"}}", "r2: status 200",
      "name deest" },
    { 200, INVOLUCRUM_ANTE "{\"name\":7}}", "r2: status 200",
      "name deest" },
    { 200, INVOLUCRUM_ANTE "{\"name\":\"\"}}", "r2: status 200",
      "name deest" },
    { 200, INVOLUCRUM_ANTE "{\"name\":\"abc\",\"location\":7}}",
      "r2: status 200", "location non chorda" },
    { 200, INVOLUCRUM_ANTE "{\"name\":\"abc\",\"jurisdiction\":[]}}",
      "r2: status 200", "jurisdiction non chorda" },
    { 200, INVOLUCRUM_ANTE "{\"name\":\"abc\",\"storage_class\":"
      "true}}", "r2: status 200", "storage_class non chorda" },
    { 0, NIHIL, NIHIL, NIHIL }
};

#define REG_ANTE  INVOLUCRUM_ANTE "{\"rules\":"

/* lectori serae solum mala */
hic_manens constans ResponsumMalum SERAE_MALAE[] = {
    { 404, "{\"success\":false,\"errors\":[{\"code\":10006,"
      "\"message\":\"The specified bucket does not exist.\"}]}",
      "r2: status 404", "exist." },
    { 200, REG_ANTE "{}}}", "r2: status 200", "rules non tabulatum" },
    { 200, REG_ANTE "null}}", "r2: status 200", "rules non tabulatum" },
    { 200, REG_ANTE "[7]}}", "r2: status 200", "regula 0" },
    { 200, REG_ANTE "[" REGULA_DIEI ",{\"id\":\"b\",\"prefix\":\"\","
      "\"condition\":{\"type\":\"Indefinite\"}}]}}", "r2: status 200",
      "regula 1: enabled" },
    { 200, REG_ANTE "[{\"id\":\"b\",\"enabled\":1,\"prefix\":\"\","
      "\"condition\":{\"type\":\"Indefinite\"}}]}}", "r2: status 200",
      "regula 0: enabled" },
    { 200, REG_ANTE "[{\"id\":\"b\",\"enabled\":true,\"prefix\":7,"
      "\"condition\":{\"type\":\"Indefinite\"}}]}}", "r2: status 200",
      "regula 0: prefix" },
    { 200, REG_ANTE "[{\"id\":\"b\",\"enabled\":true,\"prefix\":\"\"}"
      "]}}", "r2: status 200", "regula 0: condition" },
    { 200, REG_ANTE "[{\"id\":\"b\",\"enabled\":true,\"prefix\":\"\","
      "\"condition\":\"Indefinite\"}]}}", "r2: status 200",
      "regula 0: condition" },
    { 200, REG_ANTE "[{\"id\":\"b\",\"enabled\":true,\"prefix\":\"\","
      "\"condition\":{}}]}}", "r2: status 200", "regula 0: type" },
    { 200, REG_ANTE "[{\"id\":\"b\",\"enabled\":true,\"prefix\":\"\","
      "\"condition\":{\"type\":\"Age\"}}]}}", "r2: status 200",
      "regula 0: maxAgeSeconds" },
    { 200, REG_ANTE "[{\"id\":\"b\",\"enabled\":true,\"prefix\":\"\","
      "\"condition\":{\"type\":\"Age\",\"maxAgeSeconds\":\"86400\"}}"
      "]}}", "r2: status 200", "regula 0: maxAgeSeconds" },
    { 200, REG_ANTE "[{\"id\":\"b\",\"enabled\":true,\"prefix\":\"\","
      "\"condition\":{\"type\":\"Age\",\"maxAgeSeconds\":-86400}}"
      "]}}", "r2: status 200", "regula 0: maxAgeSeconds" },
    { 0, NIHIL, NIHIL, NIHIL }
};

interior vacuum
_situlam_malam_probare (
    constans ResponsumMalum* malum,
                    Piscina* p)
{
     HttpResponsum r;
    R2SitulaStatus status;
            chorda causa;

    r = _responsum(malum->status, malum->corpus, p);
    memset(&status, 0xFF, magnitudo(status));
    CREDO_FALSUM(r2_responsum_situlae(&r, &status, &causa, p));
    CREDO_FALSUM(status.adest);
    CREDO_AEQUALIS_I32(status.titulus.mensura, ZEPHYRUM);
    CREDO_CHORDA_INCIPIT(causa, _l(malum->causa, p));
    CREDO_CHORDA_TERMINATUR(causa, _l(malum->causa_altera, p));
    CREDO_FALSUM(chorda_continet(causa, _l(SIGNUM_FICTUM, p)));
    CREDO_FALSUM(chorda_continet(causa, _l("<html", p)));
}

interior vacuum
_seram_malam_probare (
    constans ResponsumMalum* malum,
                    Piscina* p)
{
    HttpResponsum  r;
              Xar* regulae = (Xar*)&r;
           chorda  causa;

    r = _responsum(malum->status, malum->corpus, p);
    CREDO_FALSUM(r2_responsum_serae(&r, &regulae, &causa, p));
    CREDO_VERUM(regulae == NIHIL);
    CREDO_CHORDA_INCIPIT(causa, _l(malum->causa, p));
    CREDO_CHORDA_TERMINATUR(causa, _l(malum->causa_altera, p));
    CREDO_FALSUM(chorda_continet(causa, _l(SIGNUM_FICTUM, p)));
    CREDO_FALSUM(chorda_continet(causa, _l("<html", p)));
}

interior vacuum
_sectio_responsa_mala (
    CredoContextus* cx)
{
           Piscina* p = cx->piscina;
    R2SitulaStatus  status;
            chorda  causa;
               Xar* regulae;
     HttpResponsum  r;
         character* longum;
               i32  k;

    per (k = ZEPHYRUM; RESPONSA_MALA[k].causa; k++)
    {
        CREDO_GRADUS(RESPONSA_MALA[k].causa_altera);
        _situlam_malam_probare(&RESPONSA_MALA[k], p);
        _seram_malam_probare(&RESPONSA_MALA[k], p);
    }
    per (k = ZEPHYRUM; SITULAE_MALAE[k].causa; k++)
    {
        CREDO_GRADUS(SITULAE_MALAE[k].causa_altera);
        _situlam_malam_probare(&SITULAE_MALAE[k], p);
    }
    per (k = ZEPHYRUM; SERAE_MALAE[k].causa; k++)
    {
        CREDO_GRADUS(SERAE_MALAE[k].causa_altera);
        _seram_malam_probare(&SERAE_MALAE[k], p);
    }

    CREDO_GRADUS("responsum NIHIL");
    memset(&status, 0xFF, magnitudo(status));
    CREDO_FALSUM(r2_responsum_situlae(NIHIL, &status, &causa, p));
    CREDO_FALSUM(status.adest);
    CREDO_CHORDA_AEQUALIS_LITERIS(causa, "r2: responsum deest");
    regulae = (Xar*)&r;
    CREDO_FALSUM(r2_responsum_serae(NIHIL, &regulae, &causa, p));
    CREDO_VERUM(regulae == NIHIL);
    CREDO_CHORDA_AEQUALIS_LITERIS(causa, "r2: responsum deest");

    CREDO_GRADUS("nuntius longissimus et errores multi: causa finita");
    longum = (character*)piscina_allocare(p, 9000);
    memset(longum, ZEPHYRUM, 9000);
    strcpy(longum, "{\"success\":false,\"errors\":[");
    per (k = ZEPHYRUM; k < XX; k++)
    {
        strcat(longum, "{\"code\":1234,\"message\":\"");
        memset(longum + strlen(longum), 'z', CCC);
        strcat(longum, k + I < XX ? "\"}," : "\"}");
    }
    strcat(longum, "]}");
    r = _responsum(400, longum, p);
    CREDO_FALSUM(r2_responsum_situlae(&r, &status, &causa, p));
    CREDO_CHORDA_INCIPIT(causa, _l("r2: status 400: 1234 zzz", p));
    CREDO_MINOR_AUT_AEQUALIS_I32(causa.mensura, DC);
}

interior Xar*
_regulae (
    constans character* tabulatum,
               Piscina* p)
{
              Xar* regulae = NIHIL;
           chorda  causa;
    HttpResponsum  r;
        character* corpus;

    corpus = (character*)piscina_allocare(p, (i32)strlen(tabulatum)
                 + CXXVIII);
    strcpy(corpus, REG_ANTE);
    strcat(corpus, tabulatum);
    strcat(corpus, "}}");
    r = _responsum(200, corpus, p);
    si (!r2_responsum_serae(&r, &regulae, &causa, p))
    {
        redde NIHIL;
    }
    redde regulae;
}

#define REG(activa, prefixum, condicio) \
    "{\"id\":\"aerarium-sera\",\"enabled\":" activa ",\"prefix\":\"" \
    prefixum "\",\"condition\":" condicio "}"
#define AGE(n)  "{\"type\":\"Age\",\"maxAgeSeconds\":" n "}"
#define INDEFINITA    "{\"type\":\"Indefinite\"}"

interior vacuum
_sectio_congruentia (
    CredoContextus* cx)
{
    Piscina* p = cx->piscina;
     R2Sera  dies_septem;
     R2Sera  perpetua;
     R2Sera  nulla;
        Xar* regulae;

    dies_septem.genus  = R2_SERA_DIES;
    dies_septem.dies   = VII;
    perpetua.genus     = R2_SERA_PERPETUA;
    perpetua.dies      = ZEPHYRUM;
    nulla.genus        = R2_SERA_NULLA;
    nulla.dies         = ZEPHYRUM;

    CREDO_GRADUS("regula eadem");
    regulae = _regulae("[" REG("true", "", AGE("604800")) "]", p);
    CREDO_NECESSE(regulae != NIHIL);
    CREDO_VERUM(r2_sera_congruit(regulae, &dies_septem));
    CREDO_FALSUM(r2_sera_congruit(regulae, &perpetua));
    CREDO_FALSUM(r2_sera_congruit(regulae, &nulla));
    regulae = _regulae("[" REG("true", "", INDEFINITA) "]", p);
    CREDO_NECESSE(regulae != NIHIL);
    CREDO_VERUM(r2_sera_congruit(regulae, &perpetua));
    CREDO_FALSUM(r2_sera_congruit(regulae, &dies_septem));
    /* dies in perpetua neglegitur */
    perpetua.dies = VII;
    CREDO_VERUM(r2_sera_congruit(regulae, &perpetua));
    /* petita DIES cum diebus nullis regulae perpetuae non congruit */
    nulla.genus = R2_SERA_DIES;
    CREDO_FALSUM(r2_sera_congruit(regulae, &nulla));
    nulla.genus = R2_SERA_NULLA;

    CREDO_GRADUS("aetas alia: longior, brevior");
    regulae = _regulae("[" REG("true", "", AGE("691200")) "]", p);
    CREDO_FALSUM(r2_sera_congruit(regulae, &dies_septem));
    regulae = _regulae("[" REG("true", "", AGE("518400")) "]", p);
    CREDO_FALSUM(r2_sera_congruit(regulae, &dies_septem));

    CREDO_GRADUS("praefixum, inactiva");
    regulae = _regulae("[" REG("true", "acta/", AGE("604800")) "]", p);
    CREDO_FALSUM(r2_sera_congruit(regulae, &dies_septem));
    regulae = _regulae("[" REG("false", "", AGE("604800")) "]", p);
    CREDO_FALSUM(r2_sera_congruit(regulae, &dies_septem));
    regulae = _regulae("[" REG("false", "", INDEFINITA) "]", p);
    CREDO_FALSUM(r2_sera_congruit(regulae, &perpetua));

    CREDO_GRADUS("duae regulae, nulla, NIHIL");
    regulae = _regulae("[" REG("true", "", AGE("604800")) "," REG(
                  "true", "", AGE("604800")) "]", p);
    CREDO_NECESSE(regulae != NIHIL);
    CREDO_FALSUM(r2_sera_congruit(regulae, &dies_septem));
    regulae = _regulae("[]", p);
    CREDO_NECESSE(regulae != NIHIL);
    CREDO_FALSUM(r2_sera_congruit(regulae, &dies_septem));
    CREDO_FALSUM(r2_sera_congruit(regulae, &nulla));
    CREDO_FALSUM(r2_sera_congruit(NIHIL, &dies_septem));
    CREDO_FALSUM(r2_sera_congruit(regulae, NIHIL));

    CREDO_GRADUS("regula ALIA numquam congruit");
    regulae = _regulae("[" REG("true", "", AGE("3600")) "]", p);
    CREDO_NECESSE(regulae != NIHIL);
    dies_septem.genus  = R2_SERA_ALIA;
    dies_septem.dies   = ZEPHYRUM;
    CREDO_FALSUM(r2_sera_congruit(regulae, &dies_septem));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "petitiones", _sectio_petitiones, NIHIL, NIHIL, NIHIL, NIHIL },
    { "petitiones recusatae", _sectio_petitiones_recusatae, NIHIL,
      NIHIL, NIHIL, NIHIL },
    { "tituli", _sectio_tituli, NIHIL, NIHIL, NIHIL, NIHIL },
    { "descriptio", _sectio_descriptio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "descriptio recusata", _sectio_descriptio_recusata, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "responsa bona", _sectio_responsa_bona, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "responsa mala", _sectio_responsa_mala, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { "congruentia", _sectio_congruentia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("r2_gubernatio", SECTIONES);
}
