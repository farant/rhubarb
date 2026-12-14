/* probatio_r2_gubernatio.c - r2_gubernatio: petitiones et responsa
 * Cloudflare pro situlis et seris (aerarium-plan T6); cursus totus
 * et instrumentum contra mundum scriptum (T7).
 *
 * Nulla rete: petitiones per http_petitio_visus inspiciuntur, responsa
 * manu scripta sunt forma documentorum Cloudflare. Signum et
 * rationarium hic FICTA sunt, numquam vera. */
#include "postulata_posix.h"
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "chorda.h"
#include "chorda_aedificator.h"
#include "filum.h"
#include "json.h"
#include "moneta.h"
#include "xar.h"
#include "http.h"
#include "r2_gubernatio.h"
#include "r2_instrumentum.h"
#include <stdio.h>
#include <string.h>
#include <unistd.h>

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
    /* clavis rules ABSENS index vacuus NON est (recensio rami, I):
     * forma male intellecta ad positionem serae duceret */
    { 200, INVOLUCRUM_ANTE "{}}", "r2: status 200",
      "rules non tabulatum" },
    { 200, INVOLUCRUM_ANTE "{\"lockRules\":[" REGULA_PERPETUA "]}}",
      "r2: status 200", "rules non tabulatum" },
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


/* ==================================================
 * T7: cursus totus contra MUNDUM SCRIPTUM (vectura quae situlas et
 * seras in memoria tenet et omnem petitionem notat)
 * ================================================== */

#define MUNDI_SITULAE     IV
#define MUNDI_ACTA        LXIV
#define MUNDI_TEXTUS      DXII
#define LOCUS_ORDINARIUS  "weur"
#define SERA_VACUA        "{\"rules\":[]}"
#define SERA_DIERUM_VII \
    "{\"rules\":[" REG("true", "", AGE("604800")) "]}"
#define SERA_PERPETUA \
    "{\"rules\":[" REG("true", "", INDEFINITA) "]}"

nomen structura {
    character titulus[LXIV];
          b32 adest;
    character locus[XVI];
    character iurisdictio[XVI];
    character sera[MUNDI_TEXTUS];    /* objectum result serae */
} SitulaMundi;

nomen structura {
    HttpMethodus methodus;
       character via[CCLVI];
} ActumMundi;

nomen structura {
            SitulaMundi situlae[MUNDI_SITULAE];
                    i32 situlae_numerus;
             ActumMundi acta[MUNDI_ACTA];
                    i32 acta_numerus;
                    b32 signum_alienum;   /* petitio sine signo recto */
                    b32 vectura_fracta;
                    b32 sera_neglecta;    /* PUT 200, nihil servatur */
    /* defectus: petitio huius methodi cuius via hac cauda finitur
     * hoc responsum accipit */
     constans character* defectus_cauda;
           HttpMethodus  defectus_methodus;
                    i32  defectus_status;
     constans character* defectus_corpus;
    /* GET situlae nomen hoc mendax reddit */
    constans character* titulus_mendax;
    /* defectus primos tot congruentes praeterit */
                   i32 defectus_saltus;
    /* GET situlae classem hanc reddit (NIHIL: Standard) */
    constans character* classis_mendax;
} Mundus;

interior vacuum
_in_capsam (
    character* capsa,
          i32  capacitas,
       chorda  textus)
{
    i32 n = textus.mensura < capacitas - I ? textus.mensura
            : capacitas - I;

    memcpy(capsa, textus.datum, n);
    capsa[n] = '\0';
}

interior SitulaMundi*
_mundi_situla (
    Mundus* m,
    chorda  titulus)
{
    i32 k;

    per (k = ZEPHYRUM; k < m->situlae_numerus; k++)
    {
        si (chorda_aequalis_literis(titulus, m->situlae[k].titulus))
        {
            redde &m->situlae[k];
        }
    }
    redde NIHIL;
}

/* situlam exsistentem mundo addere */
interior vacuum
_mundo_addere (
                Mundus* m,
    constans character* titulus,
    constans character* locus,
    constans character* iurisdictio,
    constans character* sera)
{
    SitulaMundi* s = &m->situlae[m->situlae_numerus++];

    memset(s, ZEPHYRUM, magnitudo(*s));
    strcpy(s->titulus, titulus);
    strcpy(s->locus, locus);
    strcpy(s->iurisdictio, iurisdictio);
    strcpy(s->sera, sera);
    s->adest = VERUM;
}

interior HttpResultus
_mundus_respondere (
                   i32  status,
    constans character* corpus,
               Piscina* p)
{
     HttpResultus  res;
    HttpResponsum* r;

    memset(&res, ZEPHYRUM, magnitudo(res));
    r = (HttpResponsum*)piscina_allocare(p, magnitudo(*r));
    memset(r, ZEPHYRUM, magnitudo(*r));
    r->status      = status;
    r->corpus      = chorda_ex_literis(corpus, p);
    res.successus  = VERUM;
    res.responsum  = r;
    redde res;
}

interior HttpResultus
_mundus_situlam_reddere (
    constans SitulaMundi* s,
      constans character* titulus,
      constans character* classis,
                 Piscina* p)
{
    character* corpus = (character*)piscina_allocare(p, MXXIV);

    sprintf(corpus,
        INVOLUCRUM_ANTE "{\"name\":\"%s\",\"creation_date\":"
        "\"2026-12-09T10:00:00.000Z\",\"location\":\"%s\","
        "\"jurisdiction\":\"%s\",\"storage_class\":\"%s\"}}",
        titulus, s->locus, s->iurisdictio, classis ? classis
        : "Standard");
    redde _mundus_respondere(200, corpus, p);
}

#define ABEST_404 \
    "{\"success\":false,\"errors\":[{\"code\":10006,\"message\":" \
    "\"The specified bucket does not exist.\"}],\"messages\":[]," \
    "\"result\":null}"

interior HttpResultus
_mundus_creare (
              Mundus* m,
    HttpPetitioVisus  visus,
             Piscina* p)
{
    JsonResultus  j = json_legere(visus.corpus, p);
          chorda  titulus;
          chorda  monitus;
          chorda  iurisdictio;
     SitulaMundi* s;
             i32  numerus;

    si (!j.successus)
    {
        redde _mundus_respondere(400, "{}", p);
    }
    titulus  = json_capere_chorda(j.radix, "name", _l("", p));
    monitus  = json_capere_chorda(j.radix, "locationHint", _l("", p));
    s        = _mundi_situla(m, titulus);
    si (s && s->adest)
    {
        redde _mundus_respondere(409, "{}", p);
    }
    si (!s)
    {
        s = &m->situlae[m->situlae_numerus++];
        memset(s, ZEPHYRUM, magnitudo(*s));
        _in_capsam(s->titulus, LXIV, titulus);
    }
    /* locus maiusculis redditur: comparatio casum neglegere debet */
    _in_capsam(s->locus, XVI, monitus.mensura ? chorda_maiuscula(
        monitus, p) : _l(LOCUS_ORDINARIUS, p));
    iurisdictio = _caput(visus, "cf-r2-jurisdiction", &numerus, p);
    _in_capsam(s->iurisdictio, XVI, iurisdictio);
    strcpy(s->sera, SERA_VACUA);
    s->adest = VERUM;
    redde _mundus_situlam_reddere(s, s->titulus, NIHIL, p);
}

interior HttpResultus
_mundus_exsequi (
    HttpPetitio* petitio,
        Piscina* p,
         vacuum* datum)
{
              Mundus* m      = (Mundus*)datum;
    HttpPetitioVisus  visus  = http_petitio_visus(petitio);
        HttpResultus  res;
              chorda  reliqua;
              chorda  titulus;
         SitulaMundi* s;
           character* corpus;
                 i32  numerus;
                 b32  ad_seram;

    si (m->acta_numerus < MUNDI_ACTA)
    {
        ActumMundi* a = &m->acta[m->acta_numerus++];

        a->methodus = visus.methodus;
        _in_capsam(a->via, CCLVI, visus.via);
    }
    si (m->vectura_fracta)
    {
        memset(&res, ZEPHYRUM, magnitudo(res));
        res.error             = HTTP_ERROR_CONNEXIO;
        res.error_descriptio  = _l("connexio fracta", p);
        redde res;
    }
    si (   !chorda_aequalis_literis(_caput(visus, "Authorization",
        &numerus, p), "Bearer " SIGNUM_FICTUM)
        || !chorda_aequalis_literis(visus.hospes, R2_HOSPES))
    {
        m->signum_alienum = VERUM;
        redde _mundus_respondere(403, ERRORES_403, p);
    }
    si (   m->defectus_cauda && visus.methodus == m->defectus_methodus
        && chorda_terminatur(visus.via, _l(m->defectus_cauda, p)))
    {
        si (m->defectus_saltus == ZEPHYRUM)
        {
            redde _mundus_respondere(m->defectus_status,
                m->defectus_corpus, p);
        }
        m->defectus_saltus--;
    }
    si (!chorda_incipit(visus.via, _l(VIA_SITULARUM, p)))
    {
        redde _mundus_respondere(404, "{}", p);
    }
    reliqua = chorda_sectio(visus.via, (i32)strlen(VIA_SITULARUM),
                  visus.via.mensura);
    si (reliqua.mensura == ZEPHYRUM)
    {
        si (visus.methodus == HTTP_POST)
        {
            redde _mundus_creare(m, visus, p);
        }
        redde _mundus_respondere(405, "{}", p);
    }
    ad_seram  = chorda_terminatur(reliqua, _l("/lock", p));
    titulus   = chorda_sectio(reliqua, I, ad_seram ? reliqua.mensura
                    - V : reliqua.mensura);
    s = _mundi_situla(m, titulus);
    si (!s || !s->adest)
    {
        redde _mundus_respondere(404, ABEST_404, p);
    }
    si (!ad_seram && visus.methodus == HTTP_GET)
    {
        redde _mundus_situlam_reddere(s, m->titulus_mendax
            ? m->titulus_mendax : s->titulus, m->classis_mendax, p);
    }
    si (ad_seram && visus.methodus == HTTP_GET)
    {
        corpus = (character*)piscina_allocare(p, MXXIV);
        sprintf(corpus, INVOLUCRUM_ANTE "%s}", s->sera);
        redde _mundus_respondere(200, corpus, p);
    }
    si (ad_seram && visus.methodus == HTTP_PUT)
    {
        si (!m->sera_neglecta)
        {
            _in_capsam(s->sera, MUNDI_TEXTUS, visus.corpus);
        }
        redde _mundus_respondere(200, INVOLUCRUM_ANTE "{}}", p);
    }
    redde _mundus_respondere(405, "{}", p);
}

/* methodi actorum ut litterae: G GET, P POST, U PUT, D DELETE */
interior chorda
_acta_methodi (
    constans Mundus* m,
            Piscina* p)
{
    character* textus = (character*)piscina_allocare(p, MUNDI_ACTA + I);
          i32  k;

    per (k = ZEPHYRUM; k < m->acta_numerus; k++)
    {
        HttpMethodus methodus = m->acta[k].methodus;

        textus[k] = methodus == HTTP_GET ? 'G' : methodus == HTTP_POST
                    ? 'P' : methodus == HTTP_PUT ? 'U' : methodus
                    == HTTP_DELETE ? 'D' : '?';
    }
    textus[m->acta_numerus] = '\0';
    redde chorda_ex_literis(textus, p);
}

#define DESCRIPTIO_CURSUS \
    "<r2 rationarium=\"" RATIONARIUM_FICTUM "\">" \
    "<situla titulus=\"arca-proba\" iurisdictio=\"default\"" \
    " locus=\"enam\"><sera dies=\"7\"/></situla>" \
    "<situla titulus=\"domus-arca\" iurisdictio=\"eu\">" \
    "<sera perpetua=\"verum\"/></situla></r2>"

#define LINEA_PROBAE(status, sera) \
    "r2 arca-proba: " status " locus enam iurisdictio default sera " \
    sera "\n"
#define LINEA_DOMUS(status, sera) \
    "r2 domus-arca: " status " locus weur iurisdictio eu sera " sera \
    "\n"

/* cursum unum currere: acta prius vacantur. Post cursum invarianta
 * omnis cursus probantur: nulla petitio DELETE, signum rectum in omni
 * petitione, signum in nullo exitu. */
interior i32
_currere (
    CredoContextus* cx,
            Mundus* m,
               b32  solum_inspicere,
            chorda* lineae,
            chorda* monita)
{
              Piscina* p = cx->piscina;
    ChordaAedificator* a = chorda_aedificator_creare(p, CCLVI);
    ChordaAedificator* b = chorda_aedificator_creare(p, CCLVI);
         R2Descriptio  d;
          HttpVectura  vectura;
               chorda  causa;
                  i32  exitus;

    CREDO_NECESSE(r2_descriptionem_legere(_l(DESCRIPTIO_CURSUS, p), &d,
        &causa, p));
    vectura.exsequi  = _mundus_exsequi;
    vectura.datum    = m;
    m->acta_numerus  = ZEPHYRUM;
    exitus           = r2_condere(&d, _l(SIGNUM_FICTUM, p), vectura,
                           solum_inspicere, a, b, p);
    *lineae = chorda_aedificator_finire(a);
    *monita = chorda_aedificator_finire(b);
    CREDO_FALSUM(chorda_continet(_acta_methodi(m, p), _l("D", p)));
    CREDO_FALSUM(chorda_continet(_acta_methodi(m, p), _l("?", p)));
    CREDO_FALSUM(m->signum_alienum);
    CREDO_FALSUM(chorda_continet(*lineae, _l(SIGNUM_FICTUM, p)));
    CREDO_FALSUM(chorda_continet(*monita, _l(SIGNUM_FICTUM, p)));
    si (solum_inspicere)
    {
        CREDO_FALSUM(chorda_continet(_acta_methodi(m, p), _l("P", p)));
        CREDO_FALSUM(chorda_continet(_acta_methodi(m, p), _l("U", p)));
    }
    redde exitus;
}

interior vacuum
_sectio_omnia_nova (
    CredoContextus* cx)
{
    Piscina* p = cx->piscina;
     Mundus  m;
     chorda  lineae;
     chorda  monita;

    memset(&m, ZEPHYRUM, magnitudo(m));

    CREDO_GRADUS("duae situlae absentes creantur, serae ponuntur");
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita),
        ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("creata",
        "dies 7") LINEA_DOMUS("creata", "perpetua"));
    CREDO_AEQUALIS_I32(monita.mensura, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GPGUGGGPGUGG");
    CREDO_LITERAE_AEQUALES(m.acta[ZEPHYRUM].via, VIA_SITULARUM
        "/arca-proba");
    CREDO_LITERAE_AEQUALES(m.acta[I].via, VIA_SITULARUM);
    CREDO_LITERAE_AEQUALES(m.acta[II].via, VIA_SITULARUM
        "/arca-proba/lock");
    CREDO_LITERAE_AEQUALES(m.acta[III].via, VIA_SITULARUM
        "/arca-proba/lock");
    CREDO_LITERAE_AEQUALES(m.acta[IV].via, VIA_SITULARUM "/arca-proba");
    CREDO_LITERAE_AEQUALES(m.acta[V].via, VIA_SITULARUM
        "/arca-proba/lock");
    CREDO_LITERAE_AEQUALES(m.acta[VI].via, VIA_SITULARUM "/domus-arca");

    CREDO_GRADUS("mundus seras descriptas tenet");
    CREDO_NECESSE(m.situlae_numerus == II);
    CREDO_VERUM(strstr(m.situlae[ZEPHYRUM].sera,
        "\"maxAgeSeconds\":604800") != NIHIL);
    CREDO_VERUM(strstr(m.situlae[I].sera, "\"Indefinite\"") != NIHIL);
    CREDO_LITERAE_AEQUALES(m.situlae[I].iurisdictio, "eu");
}

interior vacuum
_sectio_iterum (
    CredoContextus* cx)
{
    Piscina* p = cx->piscina;
     Mundus  m;
     chorda  lineae;
     chorda  monita;

    memset(&m, ZEPHYRUM, magnitudo(m));
    CREDO_NECESSE(_currere(cx, &m, FALSUM, &lineae, &monita)
        == ZEPHYRUM);

    CREDO_GRADUS("cursus alter nihil mittit praeter lectiones");
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita),
        ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGG");
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("iam aderat",
        "dies 7") LINEA_DOMUS("iam aderat", "perpetua"));
    CREDO_AEQUALIS_I32(monita.mensura, ZEPHYRUM);

    CREDO_GRADUS("locus alius monetur, non differt");
    strcpy(m.situlae[ZEPHYRUM].locus, "APAC");
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita),
        ZEPHYRUM);
    CREDO_CHORDA_INCIPIT(lineae, _l(
        "r2 arca-proba: iam aderat locus apac iurisdictio", p));
    CREDO_CHORDA_CONTINET(monita, _l("r2 arca-proba: locus", p));

    CREDO_GRADUS("locus non redditus: linea '-' fert");
    strcpy(m.situlae[ZEPHYRUM].locus, "enam");
    m.situlae[I].locus[ZEPHYRUM] = '\0';
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita),
        ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("iam aderat",
        "dies 7")
        "r2 domus-arca: iam aderat locus - iurisdictio eu sera"
        " perpetua\n");
    CREDO_AEQUALIS_I32(monita.mensura, ZEPHYRUM);

    CREDO_GRADUS("iurisdictio alia et classis alia differunt");
    strcpy(m.situlae[I].locus, "weur");
    strcpy(m.situlae[I].iurisdictio, "us");
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2 domus-arca: iurisdictio alia: us\n");
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGG");
    strcpy(m.situlae[I].iurisdictio, "eu");
    m.classis_mendax = "InfrequentAccess";
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2 arca-proba: classis alia: InfrequentAccess\n"
        "r2 domus-arca: classis alia: InfrequentAccess\n");
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGG");
}

hic_manens constans character* SERAE_ALIAE[] = {
    "{\"rules\":[" REG("true", "", AGE("2592000")) "]}",
    "{\"rules\":[" REG("true", "", AGE("86400")) "]}",
    "{\"rules\":[" REG("true", "acta/", AGE("604800")) "]}",
    "{\"rules\":[" REG("false", "", AGE("604800")) "]}",
    "{\"rules\":[" REG("true", "", AGE("604800")) ","
    REG("true", "", AGE("604800")) "]}",
    "{\"rules\":[" REG("true", "", AGE("3600")) "]}",
    "{\"rules\":[" REG("true", "", "{\"type\":\"Date\",\"date\":"
        "\"2030-01-01T00:00:00Z\"}") "]}",
    SERA_PERPETUA,
    NIHIL
};

interior vacuum
_sectio_sera_numquam_laxatur (
    CredoContextus* cx)
{
    Piscina* p = cx->piscina;
     Mundus  m;
     chorda  lineae;
     chorda  monita;
        i32  k;

    per (k = ZEPHYRUM; SERAE_ALIAE[k]; k++)
    {
        CREDO_GRADUS(SERAE_ALIAE[k]);
        memset(&m, ZEPHYRUM, magnitudo(m));
        _mundo_addere(&m, "arca-proba", "enam", "default",
            SERAE_ALIAE[k]);
        _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_PERPETUA);
        CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita),
            I);
        CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGG");
        CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE(
            "iam aderat", "ALIA") LINEA_DOMUS("iam aderat",
            "perpetua"));
        CREDO_CHORDA_INCIPIT(monita, _l(
            "r2 arca-proba: sera ALIA: descripta dies 7; inventae: ",
            p));
        CREDO_LITERAE_AEQUALES(m.situlae[ZEPHYRUM].sera,
            SERAE_ALIAE[k]);
    }

    CREDO_GRADUS("descripta perpetua, inventa dierum");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", SERA_DIERUM_VII);
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_DIERUM_VII);
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGG");
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("iam aderat",
        "dies 7") LINEA_DOMUS("iam aderat", "ALIA"));
    CREDO_CHORDA_CONTINET(monita, _l(
        "r2 domus-arca: sera ALIA: descripta perpetua; inventae: dies"
        " 7",
        p));
}

interior vacuum
_sectio_situla_sine_sera (
    CredoContextus* cx)
{
    Piscina* p = cx->piscina;
     Mundus  m;
     chorda  lineae;
     chorda  monita;

    CREDO_GRADUS("result sine clave rules: NIHIL ponitur");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default",
        "{\"lockRules\":[" REG("true", "", INDEFINITA) "]}");
    _mundo_addere(&m, "domus-arca", "weur", "eu", "{}");
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GG");
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2 arca-proba: r2: status 200: rules non tabulatum\n");
    CREDO_VERUM(strstr(m.situlae[ZEPHYRUM].sera, "lockRules")
        != NIHIL);
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", "{}");
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GG");
    CREDO_LITERAE_AEQUALES(m.situlae[ZEPHYRUM].sera, "{}");

    CREDO_GRADUS("index vacuus: sera ponitur");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", SERA_VACUA);
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_VACUA);
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita),
        ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGUGGGGUGG");
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("iam aderat",
        "dies 7") LINEA_DOMUS("iam aderat", "perpetua"));
    CREDO_AEQUALIS_I32(monita.mensura, ZEPHYRUM);
    CREDO_VERUM(strstr(m.situlae[ZEPHYRUM].sera,
        "\"maxAgeSeconds\":604800") != NIHIL);

    CREDO_GRADUS("sera posita sed non relecta: differt");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", SERA_VACUA);
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_PERPETUA);
    m.sera_neglecta = VERUM;
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGUGGGG");
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("iam aderat",
        "nulla") LINEA_DOMUS("iam aderat", "perpetua"));
    CREDO_CHORDA_CONTINET(monita, _l("r2 arca-proba: sera nulla", p));
}

interior vacuum
_sectio_inspicere (
    CredoContextus* cx)
{
    Piscina* p = cx->piscina;
     Mundus  m;
     chorda  lineae;
     chorda  monita;

    CREDO_GRADUS("situla absens et sera alia: nihil mutatur");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_DIERUM_VII);
    CREDO_AEQUALIS_I32(_currere(cx, &m, VERUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGG");
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae,
        "r2 arca-proba: abest locus - iurisdictio - sera nulla\n"
        LINEA_DOMUS("iam aderat", "ALIA"));
    CREDO_CHORDA_CONTINET(monita, _l("r2 arca-proba: abest", p));
    CREDO_CHORDA_CONTINET(monita, _l("r2 domus-arca: sera ALIA", p));
    CREDO_AEQUALIS_I32(m.situlae_numerus, I);

    CREDO_GRADUS("situla sine sera: nulla, nihil ponitur");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", SERA_VACUA);
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_PERPETUA);
    CREDO_AEQUALIS_I32(_currere(cx, &m, VERUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGG");
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("iam aderat",
        "nulla") LINEA_DOMUS("iam aderat", "perpetua"));
    CREDO_CHORDA_CONTINET(monita, _l(
        "r2 arca-proba: sera nulla: descripta dies 7", p));
    CREDO_LITERAE_AEQUALES(m.situlae[ZEPHYRUM].sera, SERA_VACUA);

    CREDO_GRADUS("situla absens sola differentia");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_PERPETUA);
    CREDO_AEQUALIS_I32(_currere(cx, &m, VERUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGG");
    CREDO_CHORDA_AEQUALIS_LITERIS(monita, "r2 arca-proba: abest\n");

    CREDO_GRADUS("omnia congruunt");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", SERA_VACUA);
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_PERPETUA);
    strcpy(m.situlae[ZEPHYRUM].sera, SERA_DIERUM_VII);
    CREDO_AEQUALIS_I32(_currere(cx, &m, VERUM, &lineae, &monita),
        ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGG");
    CREDO_AEQUALIS_I32(monita.mensura, ZEPHYRUM);
}

#define ERRORES_CUM_SIGNO \
    "{\"success\":false,\"errors\":[{\"code\":10000,\"message\":" \
    "\"Authentication error for Bearer " SIGNUM_FICTUM "\"}]," \
    "\"messages\":[],\"result\":null}"

/* nuntius CXXX characterum, deinde signum: sectio nuntii (CL) signum
 * mediat (recensio rami, II) */
#define ERRORES_CUM_SIGNO_SECTO \
    "{\"success\":false,\"errors\":[{\"code\":10000,\"message\":\"" \
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx" \
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxxx" \
    "xxxxxxxxxxxxxxxxxxxxxxxxxxxxxx" \
    SIGNUM_FICTUM "\"}],\"messages\":[],\"result\":null}"

interior vacuum
_sectio_defectus_in_medio (
    CredoContextus* cx)
{
              Piscina* p = cx->piscina;
               Mundus  m;
               chorda  lineae;
               chorda  monita;
         R2Descriptio  d;
          HttpVectura  vectura;
    ChordaAedificator* a;
    ChordaAedificator* b;

    CREDO_GRADUS("creatio situlae alterius 403: prima manet scripta");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", SERA_DIERUM_VII);
    m.defectus_cauda     = "/r2/buckets";
    m.defectus_methodus  = HTTP_POST;
    m.defectus_status    = 403;
    m.defectus_corpus    = ERRORES_CUM_SIGNO;
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGP");
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("iam aderat",
        "dies 7"));
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2 domus-arca: r2: status 403: 10000 Authentication error for"
        " Bearer [signum]\n");

    CREDO_GRADUS("signum in nuntio longo: nulla pars eius effluit");
    memset(&m, ZEPHYRUM, magnitudo(m));
    m.defectus_cauda     = "/arca-proba";
    m.defectus_methodus  = HTTP_GET;
    m.defectus_status    = 403;
    m.defectus_corpus    = ERRORES_CUM_SIGNO_SECTO;
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_CONTINET(monita, _l("r2: status 403: 10000 ", p));
    CREDO_FALSUM(chorda_continet(monita, _l("signum-f", p)));

    CREDO_GRADUS("signum in praefixo regulae: nulla pars eius effluit");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default",
        "{\"rules\":[" REG("true", "aaaaaaaaaaaaaaaaaaaa" SIGNUM_FICTUM,
        AGE("604800")) "]}");
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_PERPETUA);
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_CONTINET(monita, _l("sera ALIA", p));
    CREDO_FALSUM(chorda_continet(monita, _l("signum-f", p)));

    CREDO_GRADUS("lectio serae 500: cursus sistit, nihil ponitur");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", SERA_VACUA);
    _mundo_addere(&m, "domus-arca", "weur", "eu", SERA_VACUA);
    m.defectus_cauda     = "/arca-proba/lock";
    m.defectus_methodus  = HTTP_GET;
    m.defectus_status    = 500;
    m.defectus_corpus    = "<html>" SIGNUM_FICTUM "</html>";
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GG");
    CREDO_AEQUALIS_I32(lineae.mensura, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(monita, "r2 arca-proba: r2: status"
        " 500: responsum non objectum JSON\n");

    CREDO_GRADUS("positio serae 400");
    m.defectus_methodus  = HTTP_PUT;
    m.defectus_status    = 400;
    m.defectus_corpus    = "{\"success\":false,\"errors\":[{\"code\":"
                           "10040,\"message\":\"Regula mala\"}]}";
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGU");
    CREDO_AEQUALIS_I32(lineae.mensura, ZEPHYRUM);
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2 arca-proba: r2: status 400: 10040 Regula mala\n");
    CREDO_LITERAE_AEQUALES(m.situlae[I].sera, SERA_VACUA);

    CREDO_GRADUS("positio serae 200 cum success falso");
    m.defectus_status = 200;
    m.defectus_corpus = "{\"success\":false,\"errors\":[]}";
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGU");
    CREDO_CHORDA_CONTINET(monita, _l("success falsum", p));

    CREDO_GRADUS("creatio 404: situla non reddita");
    memset(&m, ZEPHYRUM, magnitudo(m));
    m.defectus_cauda     = "/r2/buckets";
    m.defectus_methodus  = HTTP_POST;
    m.defectus_status    = 404;
    m.defectus_corpus    = ABEST_404;
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GP");
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2 arca-proba: creatio: situla non reddita\n");

    CREDO_GRADUS("post creationem situla abest");
    memset(&m, ZEPHYRUM, magnitudo(m));
    m.defectus_cauda     = "/arca-proba";
    m.defectus_methodus  = HTTP_GET;
    m.defectus_status    = 404;
    m.defectus_corpus    = ABEST_404;
    m.defectus_saltus    = I;
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GPGUG");
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2 arca-proba: post creationem abest\n");
    CREDO_AEQUALIS_I32(lineae.mensura, ZEPHYRUM);

    CREDO_GRADUS("vectura fracta");
    memset(&m, ZEPHYRUM, magnitudo(m));
    m.vectura_fracta = VERUM;
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "G");
    CREDO_AEQUALIS_I32(lineae.mensura, ZEPHYRUM);
    CREDO_CHORDA_INCIPIT(monita, _l("r2 arca-proba: vectura: ", p));

    CREDO_GRADUS("responsum situlam aliam nominat");
    memset(&m, ZEPHYRUM, magnitudo(m));
    _mundo_addere(&m, "arca-proba", "enam", "default", SERA_VACUA);
    m.titulus_mendax = "alia-situla";
    CREDO_AEQUALIS_I32(_currere(cx, &m, FALSUM, &lineae, &monita), I);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "G");
    CREDO_CHORDA_CONTINET(monita, _l("situlam aliam nominat", p));

    CREDO_GRADUS("signum invalidum aut argumenta nulla: nil mittitur");
    memset(&m, ZEPHYRUM, magnitudo(m));
    CREDO_NECESSE(r2_descriptionem_legere(_l(DESCRIPTIO_CURSUS, p), &d,
        &lineae, p));
    vectura.exsequi  = _mundus_exsequi;
    vectura.datum    = &m;
    a                = chorda_aedificator_creare(p, CCLVI);
    b                = chorda_aedificator_creare(p, CCLVI);
    CREDO_AEQUALIS_I32(r2_condere(&d, _l("signum malum", p), vectura,
        FALSUM, a, b, p), I);
    CREDO_AEQUALIS_I32(r2_condere(NIHIL, _l(SIGNUM_FICTUM, p), vectura,
        FALSUM, a, b, p), I);
    CREDO_AEQUALIS_I32(m.acta_numerus, ZEPHYRUM);
    monita = chorda_aedificator_finire(b);
    CREDO_FALSUM(chorda_continet(monita, _l("signum malum", p)));
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2: descriptio aut signum invalidum\n"
        "r2: descriptio aut signum invalidum\n");
    CREDO_AEQUALIS_I32(chorda_aedificator_finire(a).mensura, ZEPHYRUM);
}

/* instrumentum currere cum signo per fossam dato */
interior integer
_instrumentum (
     CredoContextus*  cx,
             Mundus*  m,
            integer   argc,
          character** argv,
    constans character* signum,
             chorda*  lineae,
             chorda*  monita)
{
              Piscina* p = cx->piscina;
    ChordaAedificator* a = chorda_aedificator_creare(p, CCLVI);
    ChordaAedificator* b = chorda_aedificator_creare(p, CCLVI);
          HttpVectura  vectura;
              integer  fossae[II];
              integer  exitus;

    vectura.exsequi  = _mundus_exsequi;
    vectura.datum    = m;
    m->acta_numerus  = ZEPHYRUM;
    CREDO_NECESSE(pipe(fossae) == ZEPHYRUM);
    CREDO_NECESSE(write(fossae[I], signum, strlen(signum))
        == (ssize_t)strlen(signum));
    close(fossae[I]);
    exitus = r2_instrumentum_currere(argc, argv, fossae[ZEPHYRUM],
                 vectura, a, b, p);
    close(fossae[ZEPHYRUM]);
    *lineae = chorda_aedificator_finire(a);
    *monita = chorda_aedificator_finire(b);
    CREDO_FALSUM(m->signum_alienum);
    CREDO_FALSUM(chorda_continet(_acta_methodi(m, p), _l("D", p)));
    redde exitus;
}

interior vacuum
_sectio_instrumentum (
    CredoContextus* cx)
{
      Piscina* p = cx->piscina;
       Mundus  m;
       chorda  lineae;
       chorda  monita;
    character  identitas[MONETA_NANOID_PLAGULAE_MENSURA];
    character  via[CXXVIII];
    character  via_mala[CXXVIII];
    character  nomen_instrumenti[]  = "r2_situla";
    character  verbum_condere[]     = "condere";
    character  verbum_inspicere[]   = "inspicere";
    character  verbum_delere[]      = "delere";
    character* argumenta[V];
    character* longum;

    (vacuum)moneta_nanoid_plagulae(identitas);
    sprintf(via, "/tmp/r2_instrumentum_%s.stml", identitas);
    sprintf(via_mala, "/tmp/r2_instrumentum_%s_mala.stml", identitas);
    CREDO_NECESSE(filum_scribere_literis(via, DESCRIPTIO_CURSUS));
    CREDO_NECESSE(filum_scribere_literis(via_mala, "<r2/>"));
    memset(&m, ZEPHYRUM, magnitudo(m));
    argumenta[ZEPHYRUM]  = nomen_instrumenti;
    argumenta[I]         = verbum_condere;
    argumenta[II]        = via;
    argumenta[III]       = via;
    argumenta[IV]        = NIHIL;

    CREDO_GRADUS("usus malus: exitus II, nihil mittitur");
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, I, argumenta,
        SIGNUM_FICTUM, &lineae, &monita), R2_EXITUS_USUS);
    CREDO_CHORDA_CONTINET(monita, _l("usus: r2_situla", p));
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, II, argumenta,
        SIGNUM_FICTUM, &lineae, &monita), R2_EXITUS_USUS);
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, IV, argumenta,
        SIGNUM_FICTUM, &lineae, &monita), R2_EXITUS_USUS);
    argumenta[I] = verbum_delere;
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        SIGNUM_FICTUM, &lineae, &monita), R2_EXITUS_USUS);
    CREDO_CHORDA_CONTINET(monita, _l("usus: r2_situla", p));
    CREDO_AEQUALIS_I32(m.acta_numerus, ZEPHYRUM);

    CREDO_GRADUS("signum malum: exitus II, nihil mittitur");
    argumenta[I] = verbum_condere;
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta, "",
        &lineae, &monita), R2_EXITUS_USUS);
    CREDO_CHORDA_CONTINET(monita, _l("signum", p));
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2_situla: signum vacuum (ex introitu ordinario legitur)\n");
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        " \n\t\r\n",
        &lineae, &monita), R2_EXITUS_USUS);
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        "signum malum\n", &lineae, &monita), R2_EXITUS_USUS);
    CREDO_FALSUM(chorda_continet(monita, _l("signum malum", p)));
    CREDO_CHORDA_AEQUALIS_LITERIS(monita, "r2_situla: signum 12"
        " octetorum characterem illicitum habet in loco 7 (spatium)\n");
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        "\033[200~abc\033[201~\n", &lineae, &monita), R2_EXITUS_USUS);
    CREDO_CHORDA_AEQUALIS_LITERIS(monita, "r2_situla: signum 15"
        " octetorum characterem illicitum habet in loco 1 (ESC: signa"
        " conglutinationis terminalis?)\n");
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta, "ab\tc",
        &lineae, &monita), R2_EXITUS_USUS);
    CREDO_CHORDA_CONTINET(monita, _l("in loco 3 (tabula)", p));
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta, "ab\001c",
        &lineae, &monita), R2_EXITUS_USUS);
    CREDO_CHORDA_CONTINET(monita, _l("in loco 3 (character regens)",
        p));
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        "ab\303\251c", &lineae, &monita), R2_EXITUS_USUS);
    CREDO_CHORDA_CONTINET(monita, _l("in loco 3 (octetus extra ASCII)",
        p));
    longum = (character*)piscina_allocare(p, R2_SIGNUM_MAXIMUM + III);
    memset(longum, 'a', R2_SIGNUM_MAXIMUM + I);
    longum[R2_SIGNUM_MAXIMUM + I]   = '\n';
    longum[R2_SIGNUM_MAXIMUM + II]  = '\0';
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta, longum,
        &lineae, &monita), R2_EXITUS_USUS);
    CREDO_CHORDA_AEQUALIS_LITERIS(monita,
        "r2_situla: signum nimium (supra 4096 octetos)\n");
    CREDO_AEQUALIS_I32(m.acta_numerus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(lineae.mensura, ZEPHYRUM);

    CREDO_GRADUS("descriptio absens aut mala: exitus I, nil mittitur");
    argumenta[II] = via_mala;
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        SIGNUM_FICTUM, &lineae, &monita), R2_EXITUS_DIFFERT);
    CREDO_CHORDA_CONTINET(monita, _l("descriptio: ", p));
    CREDO_NECESSE(filum_delere(via_mala));
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        SIGNUM_FICTUM, &lineae, &monita), R2_EXITUS_DIFFERT);
    CREDO_CHORDA_CONTINET(monita, _l("descriptio legi nequit", p));
    CREDO_AEQUALIS_I32(m.acta_numerus, ZEPHYRUM);

    CREDO_GRADUS("inspicere in mundo vacuo nihil creat");
    argumenta[I]   = verbum_inspicere;
    argumenta[II]  = via;
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        SIGNUM_FICTUM, &lineae, &monita), R2_EXITUS_DIFFERT);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GG");
    CREDO_AEQUALIS_I32(m.situlae_numerus, ZEPHYRUM);
    argumenta[I] = verbum_condere;

    CREDO_GRADUS("condere: signum spatio circumdatum purgatur");
    argumenta[II] = via;
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        "  " SIGNUM_FICTUM "\r\n", &lineae, &monita), R2_EXITUS_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("creata",
        "dies 7") LINEA_DOMUS("creata", "perpetua"));
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GPGUGGGPGUGG");

    CREDO_GRADUS("signum longitudinis maximae accipitur");
    longum[R2_SIGNUM_MAXIMUM]      = '\n';
    longum[R2_SIGNUM_MAXIMUM + I]  = '\0';
    m.signum_alienum               = FALSUM;
    {
        ChordaAedificator* a = chorda_aedificator_creare(p, CCLVI);
        ChordaAedificator* b = chorda_aedificator_creare(p, CCLVI);
              HttpVectura  vectura;
                  integer  fossae[II];

        vectura.exsequi  = _mundus_exsequi;
        vectura.datum    = &m;
        m.acta_numerus   = ZEPHYRUM;
        CREDO_NECESSE(pipe(fossae) == ZEPHYRUM);
        CREDO_NECESSE(write(fossae[I], longum, strlen(longum))
            == (ssize_t)strlen(longum));
        close(fossae[I]);
        /* signum alienum mundo: 403, sed petitio MISSA est */
        CREDO_AEQUALIS_S32(r2_instrumentum_currere(III, argumenta,
            fossae[ZEPHYRUM], vectura, a, b, p), R2_EXITUS_DIFFERT);
        close(fossae[ZEPHYRUM]);
        CREDO_AEQUALIS_I32(m.acta_numerus, I);
        CREDO_VERUM(m.signum_alienum);
        m.signum_alienum = FALSUM;
    }

    CREDO_GRADUS("inspicere: lectiones solae");
    argumenta[I] = verbum_inspicere;
    CREDO_AEQUALIS_S32(_instrumentum(cx, &m, III, argumenta,
        SIGNUM_FICTUM, &lineae, &monita), R2_EXITUS_BENE);
    CREDO_CHORDA_AEQUALIS_LITERIS(_acta_methodi(&m, p), "GGGG");
    CREDO_CHORDA_AEQUALIS_LITERIS(lineae, LINEA_PROBAE("iam aderat",
        "dies 7") LINEA_DOMUS("iam aderat", "perpetua"));
    CREDO_NECESSE(filum_delere(via));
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
    { "omnia nova", _sectio_omnia_nova, NIHIL, NIHIL, NIHIL, NIHIL },
    { "iterum", _sectio_iterum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sera numquam laxatur", _sectio_sera_numquam_laxatur, NIHIL,
      NIHIL, NIHIL, NIHIL },
    { "situla sine sera", _sectio_situla_sine_sera, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "inspicere", _sectio_inspicere, NIHIL, NIHIL, NIHIL, NIHIL },
    { "defectus in medio", _sectio_defectus_in_medio, NIHIL, NIHIL,
      NIHIL, NIHIL },
    { "instrumentum", _sectio_instrumentum, NIHIL, NIHIL, NIHIL,
      NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("r2_gubernatio", SECTIONES);
}
