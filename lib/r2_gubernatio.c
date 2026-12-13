/* r2_gubernatio.c - vide r2_gubernatio.h */
#include "r2_gubernatio.h"
#include "chorda_aedificator.h"
#include "internamentum.h"
#include "json.h"
#include "stml.h"

#include <string.h>

#define R2_BASIS         "https://" R2_HOSPES "/client/v4/accounts/"
#define ERRORES_MAXIMI   III
#define NUNTIUS_MAXIMUS  CL
#define DIES_CIFRAE      V

hic_manens constans character* IURISDICTIONES[] = {
    "default", "eu", "us", NIHIL
};

hic_manens constans character* LOCI[] = {
    "apac", "eeur", "enam", "weur", "wnam", "oc", NIHIL
};

hic_manens constans character* ATTRIBUTA_RADICIS[] = {
    "rationarium", NIHIL
};

hic_manens constans character* ATTRIBUTA_SITULAE[] = {
    "titulus", "iurisdictio", "locus", NIHIL
};

hic_manens constans character* ATTRIBUTA_SERAE[] = {
    "dies", "perpetua", NIHIL
};

interior chorda
_vacua (vacuum)
{
    chorda c;

    c.datum    = NIHIL;
    c.mensura  = ZEPHYRUM;
    redde c;
}

interior b32
_inter (
                chorda   valor,
    constans character** noti)
{
    i32 k;

    per (k = ZEPHYRUM; noti[k]; k++)
    {
        si (chorda_aequalis_literis(valor, noti[k]))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * VALIDATIO
 * ================================================== */

b32
r2_rationarium_validum (
    chorda rationarium)
{
    i32 k;

    si (rationarium.mensura != R2_RATIONARIUM_MENSURA)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < rationarium.mensura; k++)
    {
        character s = (character)rationarium.datum[k];

        si (!((s >= '0' && s <= '9') || (s >= 'a' && s <= 'f')))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
r2_titulus_validus (
    chorda titulus)
{
    i32 k;

    si (   titulus.mensura < R2_TITULUS_MINIMUS
        || titulus.mensura > R2_TITULUS_MAXIMUS)
    {
        redde FALSUM;
    }
    si (   titulus.datum[ZEPHYRUM]            == '-'
        || titulus.datum[titulus.mensura - I] == '-')
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < titulus.mensura; k++)
    {
        character s = (character)titulus.datum[k];

        si (!((s >= 'a' && s <= 'z') || (s >= '0' && s <= '9')
            || s == '-'))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

b32
r2_signum_validum (
    chorda signum)
{
    i32 k;

    si (signum.mensura < I || signum.mensura > R2_SIGNUM_MAXIMUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < signum.mensura; k++)
    {
        si (signum.datum[k] < 0x21 || signum.datum[k] > 0x7E)
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior b32
_dies_validi (
    i32 dies)
{
    redde dies >= I && dies <= R2_DIES_MAXIMI;
}


/* ==================================================
 * DESCRIPTIO
 * ================================================== */

/* causa "descriptio: <quid>[: <nominatum>]"; descriptio nulla fit;
 * semper FALSUM */
interior b32
_descriptionem_recusare (
          R2Descriptio* descriptio,
                chorda* causa,
               Piscina* p,
    constans character* quid,
                chorda  nominatum)
{
    ChordaAedificator* a = chorda_aedificator_creare(p, CXXVIII);

    chorda_aedificator_appendere_literis(a, "descriptio: ");
    chorda_aedificator_appendere_literis(a, quid);
    si (nominatum.mensura > ZEPHYRUM)
    {
        chorda_aedificator_appendere_literis(a, ": ");
        chorda_aedificator_appendere_chorda(a, nominatum);
    }
    *causa = chorda_aedificator_finire(a);
    memset(descriptio, ZEPHYRUM, magnitudo(*descriptio));
    redde FALSUM;
}

/* omne attributum nodi notum et semel datum esse debet; aliter quid
 * = sententia, nominatum = titulus attributi */
interior b32
_attributa_nota (
      constans StmlNodus*  nodus,
      constans character** noti,
      constans character** quid,
                  chorda*  nominatum)
{
    i32 k;
    i32 j;
    i32 n = nodus->attributa ? xar_numerus(nodus->attributa) : ZEPHYRUM;

    per (k = ZEPHYRUM; k < n; k++)
    {
        StmlAttributum* a = (StmlAttributum*)xar_obtinere(
                                nodus->attributa, k);

        si (!a->titulus || !_inter(*a->titulus, noti))
        {
            *quid       = "attributum ignotum";
            *nominatum  = a->titulus ? *a->titulus : _vacua();
            redde FALSUM;
        }
        per (j = ZEPHYRUM; j < k; j++)
        {
            StmlAttributum* prior = (StmlAttributum*)xar_obtinere(
                                        nodus->attributa, j);

            si (chorda_aequalis(*prior->titulus, *a->titulus))
            {
                *quid       = "attributum iteratum";
                *nominatum  = *a->titulus;
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/* valor attributi; vacua si abest */
interior chorda
_attributum (
    constans StmlNodus* nodus,
    constans character* titulus)
{
    chorda* valor = stml_attributum_capere(nodus, titulus);

    redde valor ? *valor : _vacua();
}

interior b32
_titulus_nodi_est (
    constans StmlNodus* nodus,
    constans character* titulus)
{
    redde nodus->titulus && chorda_aequalis_literis(*nodus->titulus,
        titulus);
}

/* liber qui nec elementum est: commentum et spatium album licent */
interior b32
_liber_neglegendus (
    constans StmlNodus* liber)
{
    i32 k;

    si (liber->genus == STML_NODUS_COMMENTUM)
    {
        redde VERUM;
    }
    si (liber->genus != STML_NODUS_TEXTUS || !liber->valor)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < liber->valor->mensura; k++)
    {
        i8 s = liber->valor->datum[k];

        si (s != ' ' && s != '\t' && s != '\n' && s != '\r')
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

interior i32
_liberi_numerus (
    constans StmlNodus* nodus)
{
    redde nodus->liberi ? xar_numerus(nodus->liberi) : ZEPHYRUM;
}

interior StmlNodus*
_liber (
    constans StmlNodus* nodus,
                   i32  k)
{
    redde *(StmlNodus**)xar_obtinere(nodus->liberi, k);
}

/* "1".."36500" sine signo, sine zephyro ducente */
interior b32
_dies_legere (
    chorda  valor,
       i32* dies)
{
    i32 k;
    i32 n = ZEPHYRUM;

    si (   valor.mensura < I || valor.mensura > DIES_CIFRAE
        || valor.datum[ZEPHYRUM] == '0')
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < valor.mensura; k++)
    {
        si (valor.datum[k] < '0' || valor.datum[k] > '9')
        {
            redde FALSUM;
        }
        n = n * X + (i32)(valor.datum[k] - '0');
    }
    si (!_dies_validi(n))
    {
        redde FALSUM;
    }
    *dies = n;
    redde VERUM;
}

/* elementum sera legere; quid/nominatum in recusatione */
interior b32
_seram_legere (
      constans StmlNodus*  nodus,
                  R2Sera*  sera,
      constans character** quid,
                  chorda*  nominatum)
{
    chorda dies;
    chorda perpetua;
       b32 habet_dies;
       b32 habet_perpetuam;

    *nominatum = _vacua();
    si (!_attributa_nota(nodus, ATTRIBUTA_SERAE, quid, nominatum))
    {
        redde FALSUM;
    }
    si (_liberi_numerus(nodus) > ZEPHYRUM)
    {
        *quid = "sera: liberi non accipiuntur";
        redde FALSUM;
    }
    habet_dies       = stml_attributum_habet(nodus, "dies");
    habet_perpetuam  = stml_attributum_habet(nodus, "perpetua");
    dies             = _attributum(nodus, "dies");
    perpetua         = _attributum(nodus, "perpetua");
    si (habet_dies && habet_perpetuam)
    {
        *quid = "sera: et dies et perpetua";
        redde FALSUM;
    }
    si (!habet_dies && !habet_perpetuam)
    {
        *quid = "sera: nec dies nec perpetua";
        redde FALSUM;
    }
    si (habet_perpetuam)
    {
        si (!chorda_aequalis_literis(perpetua, "verum"))
        {
            *quid       = "sera: perpetua nisi 'verum' non accipitur";
            *nominatum  = perpetua;
            redde FALSUM;
        }
        sera->genus  = R2_SERA_PERPETUA;
        sera->dies   = ZEPHYRUM;
        redde VERUM;
    }
    si (!_dies_legere(dies, &sera->dies))
    {
        *quid       = "sera: dies 1..36500 esse debent";
        *nominatum  = dies;
        redde FALSUM;
    }
    sera->genus = R2_SERA_DIES;
    redde VERUM;
}

/* elementum situla legere; quid/nominatum in recusatione */
interior b32
_situlam_legere (
      constans StmlNodus*  nodus,
                R2Situla*  situla,
      constans character** quid,
                  chorda*  nominatum,
                 Piscina*  p)
{
    b32 sera_lecta = FALSUM;
    i32 k;
    i32 n;

    memset(situla, ZEPHYRUM, magnitudo(*situla));
    *nominatum = _vacua();
    si (!_attributa_nota(nodus, ATTRIBUTA_SITULAE, quid, nominatum))
    {
        redde FALSUM;
    }
    situla->titulus      = _attributum(nodus, "titulus");
    situla->iurisdictio  = _attributum(nodus, "iurisdictio");
    situla->locus        = _attributum(nodus, "locus");
    si (situla->titulus.mensura == ZEPHYRUM)
    {
        *quid       = "attributum deest";
        *nominatum  = chorda_ex_literis("titulus", p);
        redde FALSUM;
    }
    si (!r2_titulus_validus(situla->titulus))
    {
        *quid       = "titulus invalidus";
        *nominatum  = situla->titulus;
        redde FALSUM;
    }
    si (situla->iurisdictio.mensura == ZEPHYRUM)
    {
        *quid       = "attributum deest";
        *nominatum  = chorda_ex_literis("iurisdictio", p);
        redde FALSUM;
    }
    si (!_inter(situla->iurisdictio, IURISDICTIONES))
    {
        *quid       = "iurisdictio ignota";
        *nominatum  = situla->iurisdictio;
        redde FALSUM;
    }
    si (   stml_attributum_habet(nodus, "locus")
        && !_inter(situla->locus, LOCI))
    {
        *quid       = "locus ignotus";
        *nominatum  = situla->locus;
        redde FALSUM;
    }

    n = _liberi_numerus(nodus);
    per (k = ZEPHYRUM; k < n; k++)
    {
        StmlNodus* liber = _liber(nodus, k);

        si (liber->genus != STML_NODUS_ELEMENTUM)
        {
            si (_liber_neglegendus(liber))
            {
                perge;
            }
            *quid = "textus ignotus";
            redde FALSUM;
        }
        si (!_titulus_nodi_est(liber, "sera"))
        {
            *quid       = "elementum ignotum";
            *nominatum  = liber->titulus ? *liber->titulus : _vacua();
            redde FALSUM;
        }
        si (sera_lecta)
        {
            *quid       = "sera duplex";
            *nominatum  = situla->titulus;
            redde FALSUM;
        }
        si (!_seram_legere(liber, &situla->sera, quid, nominatum))
        {
            redde FALSUM;
        }
        sera_lecta = VERUM;
    }
    si (!sera_lecta)
    {
        *quid       = "sera deest";
        *nominatum  = situla->titulus;
        redde FALSUM;
    }
    redde VERUM;
}

b32
r2_descriptionem_legere (
          chorda  stml,
    R2Descriptio* descriptio,
          chorda* causa,
         Piscina* p)
{
           StmlResultus  r;
              StmlNodus* radix;
                    Xar* situlae;
     constans character* quid       = "";
                 chorda  nominatum  = _vacua();
                    i32  k;
                    i32  j;
                    i32  n;
                    i32  elementa   = ZEPHYRUM;

    *causa = _vacua();
    si (stml.mensura == ZEPHYRUM)
    {
        redde _descriptionem_recusare(descriptio, causa, p, "non STML",
            _vacua());
    }
    r = stml_legere(stml, p, internamentum_creare(p));
    si (!r.successus || !r.radix || !r.elementum_radix)
    {
        redde _descriptionem_recusare(descriptio, causa, p, "non STML",
            _vacua());
    }
    radix = r.elementum_radix;
    si (!_titulus_nodi_est(radix, "r2"))
    {
        redde _descriptionem_recusare(descriptio, causa, p,
            "radix non 'r2'", _vacua());
    }
    n = _liberi_numerus(r.radix);
    per (k = ZEPHYRUM; k < n; k++)
    {
        StmlNodus* liber = _liber(r.radix, k);

        si (liber->genus == STML_NODUS_ELEMENTUM)
        {
            elementa++;
        }
        alioquin si (!_liber_neglegendus(liber))
        {
            redde _descriptionem_recusare(descriptio, causa, p,
                "textus ignotus", _vacua());
        }
    }
    si (elementa != I)
    {
        redde _descriptionem_recusare(descriptio, causa, p,
            "radix non unica", _vacua());
    }
    si (!_attributa_nota(radix, ATTRIBUTA_RADICIS, &quid, &nominatum))
    {
        redde _descriptionem_recusare(descriptio, causa, p, quid,
            nominatum);
    }
    si (!stml_attributum_habet(radix, "rationarium"))
    {
        redde _descriptionem_recusare(descriptio, causa, p,
            "attributum deest", chorda_ex_literis("rationarium", p));
    }
    si (!r2_rationarium_validum(_attributum(radix, "rationarium")))
    {
        redde _descriptionem_recusare(descriptio, causa, p,
            "rationarium invalidum (XXXII ex 0-9 a-f)", _vacua());
    }

    situlae  = xar_creare(p, magnitudo(R2Situla));
    n        = _liberi_numerus(radix);
    per (k = ZEPHYRUM; k < n; k++)
    {
        StmlNodus* liber = _liber(radix, k);
         R2Situla  situla;
         R2Situla* locus;

        si (liber->genus != STML_NODUS_ELEMENTUM)
        {
            si (_liber_neglegendus(liber))
            {
                perge;
            }
            redde _descriptionem_recusare(descriptio, causa, p,
                "textus ignotus", _vacua());
        }
        si (!_titulus_nodi_est(liber, "situla"))
        {
            redde _descriptionem_recusare(descriptio, causa, p,
                "elementum ignotum", liber->titulus ? *liber->titulus
                : _vacua());
        }
        si (!_situlam_legere(liber, &situla, &quid, &nominatum, p))
        {
            redde _descriptionem_recusare(descriptio, causa, p, quid,
                nominatum);
        }
        per (j = ZEPHYRUM; j < xar_numerus(situlae); j++)
        {
            R2Situla* prior = (R2Situla*)xar_obtinere(situlae, j);

            si (chorda_aequalis(prior->titulus, situla.titulus))
            {
                redde _descriptionem_recusare(descriptio, causa, p,
                    "titulus iteratus", situla.titulus);
            }
        }
        locus = (R2Situla*)xar_addere(situlae);
        si (!locus)
        {
            redde _descriptionem_recusare(descriptio, causa, p,
                "memoria deest", _vacua());
        }
        *locus = situla;
    }
    si (xar_numerus(situlae) == ZEPHYRUM)
    {
        redde _descriptionem_recusare(descriptio, causa, p,
            "situla nulla", _vacua());
    }
    descriptio->rationarium  = _attributum(radix, "rationarium");
    descriptio->situlae      = situlae;
    redde VERUM;
}


/* ==================================================
 * PETITIONES
 * ================================================== */

/* petitio cum capitibus; via = basis + rationarium + "/r2/buckets"
 * [+ "/" + titulus] [+ cauda]. NIHIL si quid invalidum. */
interior HttpPetitio*
_petitio (
          HttpMethodus  methodus,
                chorda  rationarium,
     constans R2Situla* situla,
                chorda  signum,
                   b32  cum_titulo,
    constans character* cauda,
               Piscina* p)
{
    ChordaAedificator* a;
          HttpPetitio* petitio;

    si (   !situla || !p || !r2_rationarium_validum(rationarium)
        || !r2_titulus_validus(situla->titulus)
        || !r2_signum_validum(signum))
    {
        redde NIHIL;
    }
    si (   !_inter(situla->iurisdictio, IURISDICTIONES)
        || (   situla->locus.mensura > ZEPHYRUM
            && !_inter(situla->locus, LOCI)))
    {
        redde NIHIL;
    }
    a = chorda_aedificator_creare(p, CCLVI);
    chorda_aedificator_appendere_literis(a, R2_BASIS);
    chorda_aedificator_appendere_chorda(a, rationarium);
    chorda_aedificator_appendere_literis(a, "/r2/buckets");
    si (cum_titulo)
    {
        chorda_aedificator_appendere_character(a, '/');
        chorda_aedificator_appendere_chorda(a, situla->titulus);
    }
    si (cauda)
    {
        chorda_aedificator_appendere_literis(a, cauda);
    }
    petitio = http_petitio_creare(p, methodus, chorda_ut_cstr(
                  chorda_aedificator_finire(a), p));
    si (!petitio)
    {
        redde NIHIL;
    }
    a = chorda_aedificator_creare(p, signum.mensura + XVI);
    chorda_aedificator_appendere_literis(a, "Bearer ");
    chorda_aedificator_appendere_chorda(a, signum);
    http_petitio_caput_addere(petitio, "Authorization", chorda_ut_cstr(
        chorda_aedificator_finire(a), p));
    http_petitio_caput_addere(petitio, "cf-r2-jurisdiction",
        chorda_ut_cstr(situla->iurisdictio, p));
    redde petitio;
}

interior vacuum
_corpus_ponere (
    HttpPetitio* petitio,
      JsonValor* corpus,
        Piscina* p)
{
    http_petitio_caput_addere(petitio, "Content-Type",
        "application/json");
    http_petitio_corpus_ponere_chorda(petitio, json_scribere(corpus,
        p));
}

HttpPetitio*
r2_petitio_situlam_legere (
               chorda  rationarium,
    constans R2Situla* situla,
               chorda  signum,
              Piscina* p)
{
    redde _petitio(HTTP_GET, rationarium, situla, signum, VERUM, NIHIL,
        p);
}

HttpPetitio*
r2_petitio_situlam_creare (
               chorda  rationarium,
    constans R2Situla* situla,
               chorda  signum,
              Piscina* p)
{
    HttpPetitio* petitio = _petitio(HTTP_POST, rationarium, situla,
                               signum, FALSUM, NIHIL, p);
      JsonValor* corpus;

    si (!petitio)
    {
        redde NIHIL;
    }
    corpus = json_objectum_creare(p);
    json_objectum_ponere(corpus, "name", json_chorda_creare(p,
        situla->titulus));
    si (situla->locus.mensura > ZEPHYRUM)
    {
        json_objectum_ponere(corpus, "locationHint",
            json_chorda_creare(p, situla->locus));
    }
    json_objectum_ponere(corpus, "storageClass",
        json_chorda_creare_literis(p, "Standard"));
    _corpus_ponere(petitio, corpus, p);
    redde petitio;
}

HttpPetitio*
r2_petitio_seram_legere (
               chorda  rationarium,
    constans R2Situla* situla,
               chorda  signum,
              Piscina* p)
{
    redde _petitio(HTTP_GET, rationarium, situla, signum, VERUM,
        "/lock", p);
}

HttpPetitio*
r2_petitio_seram_ponere (
               chorda  rationarium,
    constans R2Situla* situla,
               chorda  signum,
              Piscina* p)
{
    HttpPetitio* petitio;
      JsonValor* corpus;
      JsonValor* regulae;
      JsonValor* regula;
      JsonValor* condicio;

    si (!situla)
    {
        redde NIHIL;
    }
    si (   situla->sera.genus != R2_SERA_PERPETUA
        && !(   situla->sera.genus == R2_SERA_DIES
             && _dies_validi(situla->sera.dies)))
    {
        redde NIHIL;
    }
    petitio = _petitio(HTTP_PUT, rationarium, situla, signum, VERUM,
                  "/lock", p);
    si (!petitio)
    {
        redde NIHIL;
    }
    condicio = json_objectum_creare(p);
    si (situla->sera.genus == R2_SERA_PERPETUA)
    {
        json_objectum_ponere(condicio, "type",
            json_chorda_creare_literis(p, "Indefinite"));
    }
    alioquin
    {
        json_objectum_ponere(condicio, "type",
            json_chorda_creare_literis(p, "Age"));
        json_objectum_ponere(condicio, "maxAgeSeconds",
            json_integer_creare(p, (s64)situla->sera.dies
            * (s64)R2_SECUNDAE_DIEI));
    }
    regula = json_objectum_creare(p);
    json_objectum_ponere(regula, "id", json_chorda_creare_literis(p,
        R2_SERA_IDENTITAS));
    json_objectum_ponere(regula, "enabled", json_boolean_creare(p,
        VERUM));
    json_objectum_ponere(regula, "prefix", json_chorda_creare_literis(p,
        ""));
    json_objectum_ponere(regula, "condition", condicio);
    regulae = json_tabulatum_creare(p);
    json_tabulatum_addere(regulae, regula);
    corpus = json_objectum_creare(p);
    json_objectum_ponere(corpus, "rules", regulae);
    _corpus_ponere(petitio, corpus, p);
    redde petitio;
}


/* ==================================================
 * RESPONSA
 * ================================================== */

interior ChordaAedificator*
_causam_incipere (
        i32  status,
    Piscina* p)
{
    ChordaAedificator* a = chorda_aedificator_creare(p, CCLVI);

    chorda_aedificator_appendere_literis(a, "r2: status ");
    chorda_aedificator_appendere_i32(a, status);
    redde a;
}

/* causa "r2: status N: <quid>"; semper FALSUM */
interior b32
_recusare (
                chorda* causa,
               Piscina* p,
                   i32  status,
    constans character* quid)
{
    ChordaAedificator* a = _causam_incipere(status, p);

    chorda_aedificator_appendere_literis(a, ": ");
    chorda_aedificator_appendere_literis(a, quid);
    *causa = chorda_aedificator_finire(a);
    redde FALSUM;
}

/* causa "r2: status N: regula K: <quid>"; semper FALSUM */
interior b32
_regulam_recusare (
                chorda* causa,
               Piscina* p,
                   i32  status,
                   i32  index,
    constans character* quid)
{
    ChordaAedificator* a = _causam_incipere(status, p);

    chorda_aedificator_appendere_literis(a, ": regula ");
    chorda_aedificator_appendere_i32(a, index);
    si (quid)
    {
        chorda_aedificator_appendere_literis(a, ": ");
        chorda_aedificator_appendere_literis(a, quid);
    }
    *causa = chorda_aedificator_finire(a);
    redde FALSUM;
}

/* textus alienus in exitum: characteres ASCII impressibiles soli
 * (ceteri '?'), ad summum 'maximum' octeti */
interior vacuum
_tutum_appendere (
    ChordaAedificator* a,
               chorda  textus,
                  i32  maximum)
{
    i32 k;
    i32 n = textus.mensura > maximum ? maximum : textus.mensura;

    per (k = ZEPHYRUM; k < n; k++)
    {
        i8 s = textus.datum[k];

        chorda_aedificator_appendere_character(a,
            (s >= 0x20 && s <= 0x7E) ? (character)s : '?');
    }
}

/* errores involucri in causam: "<codex> <nuntius>; ...", ad summum
 * ERRORES_MAXIMI. Reddit quot appensi sint. */
interior i32
_errores_appendere (
    ChordaAedificator* a,
            JsonValor* radix,
              Piscina* p)
{
    JsonValor* errores  = json_objectum_capere(radix, "errors");
          i32  n        = json_tabulatum_numerus(errores);
          i32  appensi  = ZEPHYRUM;
          i32  k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        JsonValor* error    = json_tabulatum_obtinere(errores, k);
        JsonValor* nuntius  = json_objectum_capere(error, "message");
        JsonValor* codex    = json_objectum_capere(error, "code");

        si (!json_est_chorda(nuntius))
        {
            perge;
        }
        si (appensi == ERRORES_MAXIMI)
        {
            chorda_aedificator_appendere_literis(a, "; ...");
            frange;
        }
        chorda_aedificator_appendere_literis(a, appensi ? "; " : ": ");
        chorda_aedificator_appendere_chorda(a, chorda_ex_s64(
            json_est_integer(codex) ? json_ad_integer(codex) : 0, p));
        chorda_aedificator_appendere_character(a, ' ');
        _tutum_appendere(a, json_ad_chorda(nuntius), NUNTIUS_MAXIMUS);
        appensi++;
    }
    redde appensi;
}

/* involucrum legere: VERUM solum si status 2xx, success verum et
 * result objectum (in *result). result NIHIL datum: non inspicitur. */
interior b32
_involucrum (
    constans HttpResponsum*  responsum,
                 JsonValor** result,
                    chorda*  causa,
                   Piscina*  p)
{
    ChordaAedificator* a;
         JsonResultus  j;
            JsonValor* successus;
                  i32  status = responsum->status;
                  b32  objectum;

    si (result)
    {
        *result = NIHIL;
    }
    memset(&j, ZEPHYRUM, magnitudo(j));
    si (responsum->corpus.mensura > ZEPHYRUM)
    {
        j = json_legere(responsum->corpus, p);
    }
    objectum = j.successus && json_est_objectum(j.radix);
    si (status < 200 || status > 299)
    {
        a = _causam_incipere(status, p);
        si (!objectum)
        {
            chorda_aedificator_appendere_literis(a,
                ": responsum non objectum JSON");
        }
        alioquin
        {
            (vacuum)_errores_appendere(a, j.radix, p);
        }
        *causa = chorda_aedificator_finire(a);
        redde FALSUM;
    }
    si (!objectum)
    {
        redde _recusare(causa, p, status,
            "responsum non objectum JSON");
    }
    successus = json_objectum_capere(j.radix, "success");
    si (!json_est_boolean(successus))
    {
        redde _recusare(causa, p, status, "success deest");
    }
    si (!json_ad_boolean(successus))
    {
        a = _causam_incipere(status, p);
        si (_errores_appendere(a, j.radix, p) == ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(a,
                ": success falsum");
        }
        *causa = chorda_aedificator_finire(a);
        redde FALSUM;
    }
    si (!result)
    {
        redde VERUM;
    }
    *result = json_objectum_capere(j.radix, "result");
    si (!json_est_objectum(*result))
    {
        *result = NIHIL;
        redde _recusare(causa, p, status, "result deest");
    }
    redde VERUM;
}

/* campus chordae optionalis: abest -> vacua; genus alienum -> FALSUM */
interior b32
_campus_optionalis (
             JsonValor* objectum,
    constans character* clavis,
                chorda* valor)
{
    JsonValor* campus = json_objectum_capere(objectum, clavis);

    *valor = _vacua();
    si (!campus)
    {
        redde VERUM;
    }
    si (!json_est_chorda(campus))
    {
        redde FALSUM;
    }
    *valor = json_ad_chorda(campus);
    redde VERUM;
}

b32
r2_responsum_situlae (
    constans HttpResponsum* responsum,
            R2SitulaStatus* status,
                    chorda* causa,
                   Piscina* p)
{
    R2SitulaStatus  lectus;
         JsonValor* result;
         JsonValor* titulus;

    memset(status, ZEPHYRUM, magnitudo(*status));
    memset(&lectus, ZEPHYRUM, magnitudo(lectus));
    *causa = _vacua();
    si (!responsum)
    {
        *causa = chorda_ex_literis("r2: responsum deest", p);
        redde FALSUM;
    }
    si (responsum->status == 404)
    {
        redde VERUM;
    }
    si (!_involucrum(responsum, &result, causa, p))
    {
        redde FALSUM;
    }
    titulus = json_objectum_capere(result, "name");
    si (   !json_est_chorda(titulus)
        || json_ad_chorda(titulus).mensura == ZEPHYRUM)
    {
        redde _recusare(causa, p, responsum->status, "name deest");
    }
    lectus.adest    = VERUM;
    lectus.titulus  = json_ad_chorda(titulus);
    si (!_campus_optionalis(result, "location", &lectus.locus))
    {
        redde _recusare(causa, p, responsum->status,
            "location non chorda");
    }
    si (!_campus_optionalis(result, "jurisdiction",
        &lectus.iurisdictio))
    {
        redde _recusare(causa, p, responsum->status,
            "jurisdiction non chorda");
    }
    si (!_campus_optionalis(result, "storage_class", &lectus.classis))
    {
        redde _recusare(causa, p, responsum->status,
            "storage_class non chorda");
    }
    *status = lectus;
    redde VERUM;
}

b32
r2_responsum_successus (
    constans HttpResponsum* responsum,
                    chorda* causa,
                   Piscina* p)
{
    *causa = _vacua();
    si (!responsum)
    {
        *causa = chorda_ex_literis("r2: responsum deest", p);
        redde FALSUM;
    }
    redde _involucrum(responsum, NIHIL, causa, p);
}

/* condicio regulae in seram: FALSUM (quid nominatum) si forma mala */
interior b32
_condicionem_legere (
              JsonValor*  condicio,
                 R2Sera*  sera,
     constans character** quid)
{
    JsonValor* genus;
    JsonValor* aetas;
          s64  secundae;

    sera->genus  = R2_SERA_ALIA;
    sera->dies   = ZEPHYRUM;
    si (!json_est_objectum(condicio))
    {
        *quid = "condition";
        redde FALSUM;
    }
    genus = json_objectum_capere(condicio, "type");
    si (!json_est_chorda(genus))
    {
        *quid = "type";
        redde FALSUM;
    }
    si (chorda_aequalis_literis(json_ad_chorda(genus), "Indefinite"))
    {
        sera->genus = R2_SERA_PERPETUA;
        redde VERUM;
    }
    si (!chorda_aequalis_literis(json_ad_chorda(genus), "Age"))
    {
        redde VERUM;
    }
    aetas = json_objectum_capere(condicio, "maxAgeSeconds");
    si (!json_est_integer(aetas) || json_ad_integer(aetas) < 0)
    {
        *quid = "maxAgeSeconds";
        redde FALSUM;
    }
    secundae = json_ad_integer(aetas);
    si (   secundae > 0 && secundae % (s64)R2_SECUNDAE_DIEI == 0
        && secundae / (s64)R2_SECUNDAE_DIEI <= (s64)R2_DIES_MAXIMI)
    {
        sera->genus  = R2_SERA_DIES;
        sera->dies   = (i32)(secundae / (s64)R2_SECUNDAE_DIEI);
    }
    redde VERUM;
}

b32
r2_responsum_serae (
    constans HttpResponsum*  responsum,
                       Xar** regulae,
                    chorda*  causa,
                   Piscina*  p)
{
              JsonValor* result;
              JsonValor* tabulatum;
                    Xar* lectae;
     constans character* quid = NIHIL;
                    i32  status;
                    i32  k;
                    i32  n;

    *regulae  = NIHIL;
    *causa    = _vacua();
    si (!responsum)
    {
        *causa = chorda_ex_literis("r2: responsum deest", p);
        redde FALSUM;
    }
    status = responsum->status;
    si (!_involucrum(responsum, &result, causa, p))
    {
        redde FALSUM;
    }
    lectae = xar_creare(p, magnitudo(R2Regula));
    /* clavis rules ABSENS index vacuus NON est: forma male intellecta
     * (regulae sub alia clave) ad positionem serae duceret, quae
     * indicem totum substituit. Vacuus est solum "rules":[]. */
    tabulatum = json_objectum_capere(result, "rules");
    si (!json_est_tabulatum(tabulatum))
    {
        redde _recusare(causa, p, status, "rules non tabulatum");
    }
    n = json_tabulatum_numerus(tabulatum);
    per (k = ZEPHYRUM; k < n; k++)
    {
        JsonValor* regula = json_tabulatum_obtinere(tabulatum, k);
        JsonValor* activa;
         R2Regula  lecta;
         R2Regula* locus;

        memset(&lecta, ZEPHYRUM, magnitudo(lecta));
        si (!json_est_objectum(regula))
        {
            redde _regulam_recusare(causa, p, status, k, NIHIL);
        }
        activa = json_objectum_capere(regula, "enabled");
        si (!json_est_boolean(activa))
        {
            redde _regulam_recusare(causa, p, status, k, "enabled");
        }
        lecta.activa = json_ad_boolean(activa);
        si (!_campus_optionalis(regula, "prefix", &lecta.prefixum))
        {
            redde _regulam_recusare(causa, p, status, k, "prefix");
        }
        (vacuum)_campus_optionalis(regula, "id", &lecta.identitas);
        si (!_condicionem_legere(json_objectum_capere(regula,
            "condition"), &lecta.sera, &quid))
        {
            redde _regulam_recusare(causa, p, status, k, quid);
        }
        locus = (R2Regula*)xar_addere(lectae);
        si (!locus)
        {
            redde _recusare(causa, p, status, "memoria deest");
        }
        *locus = lecta;
    }
    *regulae = lectae;
    redde VERUM;
}

b32
r2_sera_congruit (
       constans Xar* regulae,
    constans R2Sera* petita)
{
    constans R2Regula* regula;

    si (!regulae || !petita || xar_numerus(regulae) != I)
    {
        redde FALSUM;
    }
    regula = (constans R2Regula*)xar_obtinere(regulae, ZEPHYRUM);
    si (!regula->activa || regula->prefixum.mensura != ZEPHYRUM)
    {
        redde FALSUM;
    }
    si (petita->genus == R2_SERA_PERPETUA)
    {
        redde regula->sera.genus == R2_SERA_PERPETUA;
    }
    si (petita->genus == R2_SERA_DIES)
    {
        redde regula->sera.genus == R2_SERA_DIES
            && regula->sera.dies == petita->dies;
    }
    redde FALSUM;
}


/* ==================================================
 * CURSUS TOTUS (T7)
 * ================================================== */

#define LINEA_MAXIMA   DCCC
#define LOCUS_MAXIMUS  XXXII
#define REGULAE_MONITAE V

nomen structura {
               chorda  rationarium;
               chorda  signum;
          HttpVectura  vectura;
    ChordaAedificator* lineae;
    ChordaAedificator* monita;
              Piscina* p;
} Cursus;

/* textum in exitum scribere: signum ubicumque stat "[signum]" fit,
 * characteres extra ASCII impressibile '?', linea LINEA_MAXIMA secta */
interior vacuum
_emittere (
               Cursus* c,
    ChordaAedificator* exitus,
               chorda  textus)
{
    chorda purgatus = chorda_substituere(textus, c->signum,
                          chorda_ex_literis("[signum]", c->p), c->p);

    _tutum_appendere(exitus, purgatus, LINEA_MAXIMA);
    chorda_aedificator_appendere_character(exitus, '\n');
}

/* monitum "r2 <titulus>: <quid>[<nominatum>]" */
interior vacuum
_monere (
                Cursus* c,
                chorda  titulus,
    constans character* quid,
                chorda  nominatum)
{
    ChordaAedificator* a = chorda_aedificator_creare(c->p, CCLVI);

    chorda_aedificator_appendere_literis(a, "r2 ");
    chorda_aedificator_appendere_chorda(a, titulus);
    chorda_aedificator_appendere_literis(a, ": ");
    chorda_aedificator_appendere_literis(a, quid);
    chorda_aedificator_appendere_chorda(a, nominatum);
    _emittere(c, c->monita, chorda_aedificator_finire(a));
}

/* "dies N" / "perpetua" / "nulla" / "ALIA" */
interior vacuum
_seram_describere (
    ChordaAedificator* a,
               R2Sera  sera)
{
    si (sera.genus == R2_SERA_DIES)
    {
        chorda_aedificator_appendere_literis(a, "dies ");
        chorda_aedificator_appendere_i32(a, sera.dies);
    }
    alioquin si (sera.genus == R2_SERA_PERPETUA)
    {
        chorda_aedificator_appendere_literis(a, "perpetua");
    }
    alioquin si (sera.genus == R2_SERA_NULLA)
    {
        chorda_aedificator_appendere_literis(a, "nulla");
    }
    alioquin
    {
        chorda_aedificator_appendere_literis(a, "ALIA");
    }
}

/* petitionem mittere; FALSUM (monitum scriptum) si aedificari aut
 * vehi non potuit */
interior b32
_mittere (
               Cursus*  c,
               chorda   titulus,
          HttpPetitio*  petitio,
        HttpResponsum** responsum)
{
    HttpResultus res;

    *responsum = NIHIL;
    si (!petitio)
    {
        _monere(c, titulus, "petitio aedificari non potuit", _vacua());
        redde FALSUM;
    }
    res = http_vectura_exsequi(c->vectura, petitio, c->p);
    si (!res.successus || !res.responsum)
    {
        _monere(c, titulus, "vectura: ", res.error_descriptio.mensura
            ? res.error_descriptio : chorda_ex_literis(
            http_error_descriptio(res.error), c->p));
        redde FALSUM;
    }
    /* signum ex corpore responsi ANTE omnem lectionem tollitur:
     * lectores nuntios secant et litteras minuunt, et pars signi
     * secti purgationem exitus effugeret */
    res.responsum->corpus = chorda_substituere(res.responsum->corpus,
                                c->signum, chorda_ex_literis("[signum]",
                                c->p), c->p);
    *responsum = res.responsum;
    redde VERUM;
}

/* situlam legere; FALSUM = defectus (monitum scriptum) */
interior b32
_situlam_inspicere (
               Cursus* c,
    constans R2Situla* situla,
       R2SitulaStatus* status)
{
    HttpResponsum* responsum;
           chorda  causa;

    si (!_mittere(c, situla->titulus, r2_petitio_situlam_legere(
        c->rationarium, situla, c->signum, c->p), &responsum))
    {
        redde FALSUM;
    }
    si (!r2_responsum_situlae(responsum, status, &causa, c->p))
    {
        _monere(c, situla->titulus, "", causa);
        redde FALSUM;
    }
    si (   status->adest
        && !chorda_aequalis(status->titulus, situla->titulus))
    {
        _monere(c, situla->titulus, "responsum situlam aliam nominat",
            _vacua());
        redde FALSUM;
    }
    redde VERUM;
}

/* seram legere; FALSUM = defectus (monitum scriptum) */
interior b32
_seram_inspicere (
               Cursus*  c,
    constans R2Situla*  situla,
                  Xar** regulae)
{
    HttpResponsum* responsum;
           chorda  causa;

    si (!_mittere(c, situla->titulus, r2_petitio_seram_legere(
        c->rationarium, situla, c->signum, c->p), &responsum))
    {
        redde FALSUM;
    }
    si (!r2_responsum_serae(responsum, regulae, &causa, c->p))
    {
        _monere(c, situla->titulus, "", causa);
        redde FALSUM;
    }
    redde VERUM;
}

/* monitum "sera ALIA: descripta <d>; inventae: <r>, <r>..." */
interior vacuum
_seram_aliam_monere (
               Cursus* c,
    constans R2Situla* situla,
         constans Xar* regulae)
{
    ChordaAedificator* a = chorda_aedificator_creare(c->p, CCLVI);
                  i32  n = xar_numerus(regulae);
                  i32  k;

    chorda_aedificator_appendere_literis(a, "sera ALIA: descripta ");
    _seram_describere(a, situla->sera);
    chorda_aedificator_appendere_literis(a, "; inventae: ");
    per (k = ZEPHYRUM; k < n && k < REGULAE_MONITAE; k++)
    {
        constans R2Regula* regula = (constans R2Regula*)xar_obtinere(
                                        regulae, k);

        si (k > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(a, ", ");
        }
        _seram_describere(a, regula->sera);
        si (regula->prefixum.mensura > ZEPHYRUM)
        {
            chorda_aedificator_appendere_literis(a, " praefixo '");
            _tutum_appendere(a, regula->prefixum, LOCUS_MAXIMUS);
            chorda_aedificator_appendere_character(a, '\'');
        }
        si (!regula->activa)
        {
            chorda_aedificator_appendere_literis(a, " inactiva");
        }
    }
    si (n > REGULAE_MONITAE)
    {
        chorda_aedificator_appendere_literis(a, ", ...");
    }
    _monere(c, situla->titulus, "", chorda_aedificator_finire(a));
}

/* campus lineae: valor tutus minusculis, aut "-" si vacuus */
interior vacuum
_campum_appendere (
               Cursus* c,
    ChordaAedificator* a,
               chorda  valor)
{
    si (valor.mensura == ZEPHYRUM)
    {
        chorda_aedificator_appendere_character(a, '-');
        redde;
    }
    _tutum_appendere(a, chorda_minuscula(valor, c->p), LOCUS_MAXIMUS);
}

/* situlam unam curare. FALSUM = defectus (cursus sistit); *differt
 * VERUM si status descriptioni non congruit. */
interior b32
_situlam_curare (
               Cursus* c,
    constans R2Situla* situla,
                  b32  solum_inspicere,
                  b32* differt)
{
     ChordaAedificator* a;
        R2SitulaStatus  status;
         HttpResponsum* responsum;
                   Xar* regulae;
                chorda  causa;
                R2Sera  inventa;
    constans character* verbum = "iam aderat";
                   b32  mutata = FALSUM;

    si (!_situlam_inspicere(c, situla, &status))
    {
        redde FALSUM;
    }
    si (!status.adest && solum_inspicere)
    {
        a = chorda_aedificator_creare(c->p, CXXVIII);
        chorda_aedificator_appendere_literis(a, "r2 ");
        chorda_aedificator_appendere_chorda(a, situla->titulus);
        chorda_aedificator_appendere_literis(a,
            ": abest locus - iurisdictio - sera nulla");
        _emittere(c, c->lineae, chorda_aedificator_finire(a));
        _monere(c, situla->titulus, "abest", _vacua());
        *differt = VERUM;
        redde VERUM;
    }
    si (!status.adest)
    {
        si (!_mittere(c, situla->titulus, r2_petitio_situlam_creare(
            c->rationarium, situla, c->signum, c->p), &responsum))
        {
            redde FALSUM;
        }
        si (!r2_responsum_situlae(responsum, &status, &causa, c->p))
        {
            _monere(c, situla->titulus, "", causa);
            redde FALSUM;
        }
        si (!status.adest)
        {
            _monere(c, situla->titulus, "creatio: situla non reddita",
                _vacua());
            redde FALSUM;
        }
        verbum = "creata";
    }
    si (!_seram_inspicere(c, situla, &regulae))
    {
        redde FALSUM;
    }
    /* SERA NUMQUAM LAXATUR: PUT indicem totum substituit, ergo solum
     * cum index lectus VACUUS est mittitur */
    si (xar_numerus(regulae) == ZEPHYRUM && !solum_inspicere)
    {
        si (!_mittere(c, situla->titulus, r2_petitio_seram_ponere(
            c->rationarium, situla, c->signum, c->p), &responsum))
        {
            redde FALSUM;
        }
        si (!r2_responsum_successus(responsum, &causa, c->p))
        {
            _monere(c, situla->titulus, "", causa);
            redde FALSUM;
        }
        mutata = VERUM;
    }
    si (mutata)
    {
        si (!_situlam_inspicere(c, situla, &status))
        {
            redde FALSUM;
        }
        si (!status.adest)
        {
            _monere(c, situla->titulus, "post creationem abest",
                _vacua());
            redde FALSUM;
        }
        si (!_seram_inspicere(c, situla, &regulae))
        {
            redde FALSUM;
        }
    }

    inventa.genus  = R2_SERA_ALIA;
    inventa.dies   = ZEPHYRUM;
    si (xar_numerus(regulae) == ZEPHYRUM)
    {
        inventa.genus  = R2_SERA_NULLA;
        a              = chorda_aedificator_creare(c->p, LXIV);
        chorda_aedificator_appendere_literis(a,
            "sera nulla: descripta ");
        _seram_describere(a, situla->sera);
        _monere(c, situla->titulus, "", chorda_aedificator_finire(a));
        *differt = VERUM;
    }
    alioquin si (r2_sera_congruit(regulae, &situla->sera))
    {
        inventa = situla->sera;
    }
    alioquin
    {
        _seram_aliam_monere(c, situla, regulae);
        *differt = VERUM;
    }
    si (   situla->locus.mensura > ZEPHYRUM
        && status.locus.mensura > ZEPHYRUM
        && !chorda_aequalis_case_insensitivus(status.locus,
        situla->locus))
    {
        _monere(c, situla->titulus,
            "locus alius ac monitus (non differt): ", chorda_minuscula(
            status.locus, c->p));
    }
    si (   status.iurisdictio.mensura > ZEPHYRUM
        && !chorda_aequalis(status.iurisdictio, situla->iurisdictio))
    {
        _monere(c, situla->titulus, "iurisdictio alia: ",
            status.iurisdictio);
        *differt = VERUM;
    }
    si (   status.classis.mensura > ZEPHYRUM
        && !chorda_aequalis_literis(status.classis, "Standard"))
    {
        _monere(c, situla->titulus, "classis alia: ", status.classis);
        *differt = VERUM;
    }

    a = chorda_aedificator_creare(c->p, CXXVIII);
    chorda_aedificator_appendere_literis(a, "r2 ");
    chorda_aedificator_appendere_chorda(a, situla->titulus);
    chorda_aedificator_appendere_literis(a, ": ");
    chorda_aedificator_appendere_literis(a, verbum);
    chorda_aedificator_appendere_literis(a, " locus ");
    _campum_appendere(c, a, status.locus);
    chorda_aedificator_appendere_literis(a, " iurisdictio ");
    _campum_appendere(c, a, status.iurisdictio);
    chorda_aedificator_appendere_literis(a, " sera ");
    _seram_describere(a, inventa);
    _emittere(c, c->lineae, chorda_aedificator_finire(a));
    redde VERUM;
}

i32
r2_condere (
    constans R2Descriptio* descriptio,
                   chorda  signum,
              HttpVectura  vectura,
                      b32  solum_inspicere,
        ChordaAedificator* lineae,
        ChordaAedificator* monita,
                  Piscina* p)
{
    Cursus c;
       b32 differt = FALSUM;
       i32 k;
       i32 n;

    si (!lineae || !monita || !p)
    {
        redde I;
    }
    si (   !descriptio || !descriptio->situlae || !r2_signum_validum(
        signum))
    {
        chorda_aedificator_appendere_literis(monita,
            "r2: descriptio aut signum invalidum\n");
        redde I;
    }
    c.rationarium  = descriptio->rationarium;
    c.signum       = signum;
    c.vectura      = vectura;
    c.lineae       = lineae;
    c.monita       = monita;
    c.p            = p;
    n              = xar_numerus(descriptio->situlae);
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans R2Situla* situla = (constans R2Situla*)xar_obtinere(
                                        descriptio->situlae, k);

        si (!_situlam_curare(&c, situla, solum_inspicere, &differt))
        {
            redde I;
        }
    }
    redde differt ? I : ZEPHYRUM;
}
