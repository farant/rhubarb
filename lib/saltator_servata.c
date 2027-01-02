/* saltator_servata.c - vide saltator_servata.h */

#include "saltator_servata.h"
#include "sigillum.h"
#include "xar.h"
#include <stdio.h>
#include <string.h>

#define GENUS_ITINERIS  "saltator.iter"
#define GENUS_CAPTI     "saltator.captum"
#define ID_MENSURA      CXXVIII

hic_manens constans LudusServatusForma FORMA = { "saltator", I, NIHIL };

hic_manens constans ConstitutioDeclaratio CAMPI_ITINERIS[] = {
    { "statio", CONSTITUTIO_TEXTUS, "", NIHIL, "31", NIHIL, NIHIL,
      "Last checkpoint reached", NIHIL, I, VERUM },
    { "gradus", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL,
      "Steps played since the start of the level", NIHIL, I, VERUM },
    { "mortes", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL,
      "Falls", NIHIL, I, VERUM },
    { "perfectus", CONSTITUTIO_VERITAS, "falsum", NIHIL, NIHIL, NIHIL,
      NIHIL, "The goal was reached", NIHIL, I, VERUM },
    { "victoriae", CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL,
      "Times finished", NIHIL, I, VERUM },
    { "editus", CONSTITUTIO_VERITAS, "falsum", NIHIL, NIHIL, NIHIL,
      NIHIL, "The level was edited while playing", NIHIL, I, VERUM }
};

hic_manens constans ConstitutioDeclaratio CAMPI_CAPTI[] = {
    { "captum", CONSTITUTIO_VERITAS, "falsum", NIHIL, NIHIL, NIHIL,
      NIHIL, "Collected", NIHIL, I, VERUM }
};

b32
saltator_servata_declarare (
         Constitutio* tabula,
    ConstitutioCausa* causa)
{
    ConstitutioGenusRecordi g;

    memset(&g, ZEPHYRUM, magnitudo(g));
    g.titulus     = GENUS_ITINERIS;
    g.descriptio  = "Progress in one level";
    g.campi       = CAMPI_ITINERIS;
    g.camporum     = (i32)(magnitudo(CAMPI_ITINERIS)
        / magnitudo(CAMPI_ITINERIS[ZEPHYRUM]));
    g.progreditur  = VERUM;
    si (!constitutio_genus_declarare(tabula, "saltator", &g, causa))
    {
        redde FALSUM;
    }
    g.titulus     = GENUS_CAPTI;
    g.descriptio  = "One coin of one level";
    g.campi       = CAMPI_CAPTI;
    g.camporum    = I;
    redde constitutio_genus_declarare(tabula, "saltator", &g, causa);
}


/* ==================================================
 * Recorda
 * ================================================== */

interior chorda
_ch (
    constans character* literae)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)literae;
    c.mensura  = (i32)strlen(literae);
    redde c;
}

/* "campi/hortus_primus.stml" -> "hortus_primus" */
interior vacuum
_titulum_campi (
    constans character* via,
             character  titulus[SALTATOR_SERVATUM_TITULUS])
{
    constans character* p;
                   i32  n = ZEPHYRUM;

    per (p = via; *p; p++)
    {
        si (*p == '/' || *p == '\\')
        {
            via = p + I;
        }
    }
    per (; *via && *via != '.' && n + I < SALTATOR_SERVATUM_TITULUS;
        via++)
    {
        b32 licet = (*via >= 'a' && *via <= 'z')
            || (*via >= 'A' && *via <= 'Z')
            || (*via >= '0' && *via <= '9') || *via == '-';

        titulus[n++] = licet ? *via : '_';
    }
    titulus[n] = '\0';
    si (n == ZEPHYRUM)
    {
        strcpy(titulus, "campus");
    }
}

/* @res NIHIL: recordum campi ipsius */
interior chorda
_id (
    constans SaltatorServata* servata,
          constans character* res,
                   character  id[ID_MENSURA])
{
    sprintf(id, res ? "progressus:%s:%s" : "progressus:%s",
        servata->campus, res);
    redde _ch(id);
}

/* ansa campi recordi vivi; ZEPHYRUM (valor neuter) si nullum */
interior i32
_ansa (
    constans SaltatorServata* servata,
          constans character* genus,
                      chorda  id,
          constans character* campus)
{
    i32 r = constitutio_recordum(servata->tabula, id);

    si (   r == ZEPHYRUM || !constitutio_recordum_vivit(servata->tabula,
        r))
    {
        redde ZEPHYRUM;
    }
    redde constitutio_campi_ansa(servata->tabula, r,
        constitutio_campus(servata->tabula, constitutio_genus(
            servata->tabula, genus, NIHIL), campus,
            CONSTITUTIO_NULLUM, NIHIL));
}

interior i32
_ansa_itineris (
    constans SaltatorServata* servata,
          constans character* campus)
{
    character id[ID_MENSURA];

    redde _ansa(servata, GENUS_ITINERIS, _id(servata, NIHIL, id),
        campus);
}

interior b32
_captum (
    constans SaltatorServata* servata,
          constans character* res)
{
    character id[ID_MENSURA];

    redde constitutio_veritas(servata->tabula, _ansa(servata,
        GENUS_CAPTI, _id(servata, res, id), "captum"));
}

interior chorda
_statio_servata (
    constans SaltatorServata* servata)
{
    redde constitutio_textus(servata->tabula, _ansa_itineris(servata,
        "statio"));
}

/* index stationis servatae in campo; campus->numerus si nulla */
interior i32
_stationem_quaerere (
    constans SaltatorServata* servata,
     constans SaltatorCampus* campus)
{
    character id[SALTATOR_ID_MAXIMUM];
       chorda statio = _statio_servata(servata);
          i32 k;

    si (   statio.mensura == ZEPHYRUM
        || statio.mensura >= SALTATOR_ID_MAXIMUM)
    {
        redde campus->numerus;
    }
    memcpy(id, statio.datum, statio.mensura);
    id[statio.mensura]  = '\0';
    k                   = saltator_campus_quaerere(campus, id);
    redde k < campus->numerus && campus->res[k].genus == SALTATOR_STATIO
        ? k : campus->numerus;
}

interior chorda
_sigillum_campi (
       chorda textus,
    character hex[SIGILLUM_HEX_MENSURA])
{
    Sigillum s = sigillum_computare(textus.datum,
        (memoriae_index)textus.mensura);

    sigillum_hex(&s, hex);
    redde _ch(hex);
}


/* ==================================================
 * Vita
 * ================================================== */

LudusServatusNotitia
saltator_servata_inspicere (
    constans character* via,
               Piscina* piscina)
{
    redde ludus_servatus_inspicere(via, &FORMA, piscina);
}

LudusExemplarConditio
saltator_servata_exemplar_condere (
    constans character* via)
{
    redde ludus_exemplar_condere(via, &FORMA);
}

LudusExemplarInventio
saltator_servata_exemplar_quaerere (
    constans character* via,
               Piscina* piscina,
         LudusExemplar* exemplar)
{
    redde ludus_exemplar_quaerere(via, &FORMA, piscina, exemplar);
}

LudusRestitutio
saltator_servata_restituere (
        constans character* via,
    constans LudusExemplar* exemplar,
                   Piscina* piscina,
                    chorda* laesa)
{
    redde ludus_exemplar_restituere(via, exemplar->via, &FORMA,
        piscina, laesa);
}

b32
saltator_servata_aperire (
          SaltatorServata* servata,
       constans character* via,
       constans character* via_campi,
              Constitutio* tabula,
                  Piscina* piscina,
     LudusServatusNotitia* notitia)
{
    memset(servata, ZEPHYRUM, magnitudo(*servata));
    servata->tabula = tabula;
    _titulum_campi(via_campi, servata->campus);
    servata->s = ludus_servatus_aperire(via, &FORMA, tabula, piscina,
        notitia);
    redde servata->s != NIHIL;
}

vacuum
saltator_servata_claudere (
    SaltatorServata* servata)
{
    ludus_servatus_claudere(servata->s);
    servata->s = NIHIL;
}


/* ==================================================
 * Legere
 * ================================================== */

LudusServatusCampus
saltator_servata_legere (
    SaltatorServata* servata,
      SaltatorLudus* ludus,
             chorda  textus_campi)
{
    constans SaltatorCampus* campus = ludus->campus;
        LudusServatusCampus  exitus;
                  character  hex[SIGILLUM_HEX_MENSURA];
                        b32  captae[SALTATOR_RES_MAXIMAE];
                        i32  k;

    exitus = ludus_servatus_campum_conferre(servata->s,
        _ch(servata->campus), _sigillum_campi(textus_campi, hex));
    si (constitutio_veritas(servata->tabula, _ansa_itineris(servata,
        "perfectus")))
    {
        servata->iterum = VERUM;
        redde exitus;
    }
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        captae[k] = campus->res[k].genus == SALTATOR_NUMMUS
            && _captum(servata, campus->res[k].id);
    }
    saltator_ludus_restituere(ludus, captae, _stationem_quaerere(
        servata, campus), (i32)constitutio_numerus(servata->tabula,
        _ansa_itineris(servata, "gradus")),
        (i32)constitutio_numerus(servata->tabula, _ansa_itineris(
        servata, "mortes")));
    redde exitus;
}

vacuum
saltator_servata_recolere (
    SaltatorServata* servata,
      SaltatorLudus* ludus)
{
    constans SaltatorCampus* campus = ludus->campus;
                        i32  statio = _stationem_quaerere(servata,
                            campus);
                        i32 k;

    si (servata->iterum)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        si (   campus->res[k].genus == SALTATOR_NUMMUS
            && !ludus->captae[k] && _captum(servata, campus->res[k].id))
        {
            ludus->captae[k] = VERUM;
            ludus->nummi++;
        }
    }
    si (   statio < campus->numerus
        && ludus->statio == campus->initium)
    {
        ludus->statio = statio;
    }
}

vacuum
saltator_servata_iterare (
    SaltatorServata* servata)
{
    servata->iterum = VERUM;
}


/* ==================================================
 * Scribere
 * ================================================== */

interior vacuum
_recordum_certum (
             ConstitutioGrex* grex,
    constans SaltatorServata* servata,
          constans character* genus,
                      chorda  id)
{
    i32 r = constitutio_recordum(servata->tabula, id);

    si (   r == ZEPHYRUM || !constitutio_recordum_vivit(servata->tabula,
        r))
    {
        constitutio_grex_recordum_addere(grex, genus, id);
    }
}

interior vacuum
_captum_ponere (
             ConstitutioGrex* grex,
    constans SaltatorServata* servata,
                      chorda  id,
                         b32  captum)
{
    si (constitutio_veritas(servata->tabula, _ansa(servata, GENUS_CAPTI,
        id, "captum")) == captum)
    {
        redde;
    }
    _recordum_certum(grex, servata, GENUS_CAPTI, id);
    constitutio_grex_campum_ponere(grex, id, "captum",
        constitutio_valor_veritas(captum));
}

/* nummi servati campi huius, etiam qui in campo iam non sunt: solum
 * quos ludus iterum coeptus iam cepit capti manent */
interior vacuum
_captos_vacare (
             ConstitutioGrex* grex,
    constans SaltatorServata* servata,
      constans SaltatorLudus* ludus,
                     Piscina* piscina)
{
    character  praefixum[ID_MENSURA];
          Xar* recorda = constitutio_recorda(servata->tabula,
              constitutio_genus(servata->tabula, GENUS_CAPTI, NIHIL),
              piscina);
          i32 n;
          i32 k;

    n = (i32)sprintf(praefixum, "progressus:%s:", servata->campus);
    per (k = ZEPHYRUM; recorda && k < xar_numerus(recorda); k++)
    {
        chorda id = constitutio_recordi_id(servata->tabula,
            *(i32*)xar_obtinere(recorda, k));

        si (   id.mensura > n
            && memcmp(id.datum, praefixum, n) == ZEPHYRUM)
        {
            character res[ID_MENSURA];
                  i32 j;

            memcpy(res, id.datum + n, id.mensura - n);
            res[id.mensura - n] = '\0';
            j = saltator_campus_quaerere(ludus->campus, res);
            _captum_ponere(grex, servata, id,
                j < ludus->campus->numerus && ludus->captae[j]);
        }
    }
}

/* campum itineris ponere si aliter est */
interior vacuum
_numerum_ponere (
             ConstitutioGrex* grex,
    constans SaltatorServata* servata,
                      chorda  id,
          constans character* campus,
                         i32  valor)
{
    si (constitutio_numerus(servata->tabula, _ansa_itineris(servata,
        campus)) != (s32)valor)
    {
        constitutio_grex_campum_ponere(grex, id, campus,
            constitutio_valor_numerus((s32)valor));
    }
}

interior vacuum
_veritatem_ponere (
             ConstitutioGrex* grex,
    constans SaltatorServata* servata,
                      chorda  id,
          constans character* campus,
                         b32  valor)
{
    si (constitutio_veritas(servata->tabula, _ansa_itineris(servata,
        campus)) != valor)
    {
        constitutio_grex_campum_ponere(grex, id, campus,
            constitutio_valor_veritas(valor));
    }
}

/* statio remota in servato manet dum lusor aliam non tangit */
interior vacuum
_stationem_ponere (
             ConstitutioGrex* grex,
    constans SaltatorServata* servata,
      constans SaltatorLudus* ludus,
                      chorda  id)
{
     constans SaltatorCampus* campus  = ludus->campus;
        constans SaltatorRes* res     = &campus->res[ludus->statio];
                      chorda  prior   = _statio_servata(servata);
                         b32  posita  = res->genus == SALTATOR_STATIO;
                      chorda  nova    = _ch(posita ? res->id : "");

    si (   chorda_aequalis(prior, nova)
        || (!posita && !servata->iterum))
    {
        redde;
    }
    constitutio_grex_campum_ponere(grex, id, "statio",
        constitutio_valor_crudus(nova));
}

b32
saltator_servata_scribere (
             SaltatorServata* servata,
      constans SaltatorLudus* ludus,
                      chorda  textus_campi,
                         b32  editus,
                         s64  tempus,
            ConstitutioCausa* causa)
{
    constans SaltatorCampus* campus = ludus->campus;
         LudusServatusIndex  index;
                    Piscina* piscina;
            ConstitutioGrex* grex;
                  character  hex[SIGILLUM_HEX_MENSURA];
                  character  id_itineris[ID_MENSURA];
                  character  id_nummi[ID_MENSURA];
                  character  summa[CC];
                     chorda  id;
                        i32  victoriae;
                        i32  k;
                        b32  factum;

    piscina = piscina_generare_dynamicum("saltator_servata",
        LXIV * M);
    id = _id(servata, NIHIL, id_itineris);
    grex = ludus_servatus_gregem_incipere(servata->s, "", tempus,
        piscina);
    _recordum_certum(grex, servata, GENUS_ITINERIS, id);
    si (servata->iterum)
    {
        _captos_vacare(grex, servata, ludus, piscina);
    }
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        si (   campus->res[k].genus == SALTATOR_NUMMUS
            && (ludus->captae[k] || !servata->iterum))
        {
            _captum_ponere(grex, servata, _id(servata,
                campus->res[k].id, id_nummi), ludus->captae[k]);
        }
    }
    _stationem_ponere(grex, servata, ludus, id);
    _numerum_ponere(grex, servata, id, "gradus", ludus->gradus);
    _numerum_ponere(grex, servata, id, "mortes", ludus->mortes);
    victoriae = (i32)constitutio_numerus(servata->tabula,
        _ansa_itineris(servata, "victoriae"));
    si (   ludus->vicit && (servata->iterum || !constitutio_veritas(
           servata->tabula, _ansa_itineris(servata, "perfectus"))))
    {
        victoriae++;
    }
    _numerum_ponere(grex, servata, id, "victoriae", victoriae);
    _veritatem_ponere(grex, servata, id, "perfectus", ludus->vicit);
    editus = editus || constitutio_veritas(servata->tabula,
        _ansa_itineris(servata, "editus"));
    _veritatem_ponere(grex, servata, id, "editus", editus);
    k = (i32)sprintf(summa, "%.40s   coins %u/%u   falls %u",
        campus->titulus, ludus->nummi, ludus->nummorum, ludus->mortes);
    si (victoriae > ZEPHYRUM)
    {
        k += (i32)sprintf(summa + k, "   won %ux", victoriae);
    }
    si (editus)
    {
        (vacuum)sprintf(summa + k, "   edited");
    }
    index.campus = _ch(servata->campus);
    index.sigillum = _sigillum_campi(textus_campi, hex);
    index.summa = _ch(summa);
    index.tempus = tempus;
    factum = ludus_servatus_committere(servata->s, grex, &index, causa);
    si (factum)
    {
        servata->iterum = FALSUM;
    }
    piscina_destruere(piscina);
    redde factum;
}
