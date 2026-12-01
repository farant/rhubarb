/* communio_applicatio.c - latus applicationis communionis
 * (communio-applicatio-plan T1-T3; ex lib/pictor_communio.c extractum) */

#include "communio_applicatio.h"
#include "json.h"
#include "filum.h"
#include "pulsus_forma.h"

#include <stdio.h>
#include <string.h>

#define BASIS_MAXIMA        CCLVI
#define VIA_MAXIMA          CCCXX
#define TESSERA_MAXIMA      XLIV
#define TEMPUS_INDICIS      ((i32)XXX * (i32)M)
#define CLAVIS_APPARATUUM   "communio/apparatus"
#define INDEX_MORA_MS       ((i32)M)
#define INDEX_CONATUS       V
#define AMBITUS_MAXIMUS     XVI
/* tactus exspectat res nondum advectas */
#define TACTUS_MORA_MS      ((i32)XV * (i32)M)
/* fenestra excitationis (tergum C4, C5) */
#define EXCITATIO_TERMINUS_MS ((i32)XX * (i32)M)
#define EXCITATIO_MAXIMA      IV
#define EXCITATIO_INSPECTIO_MS C

structura CommunioApplicatio {
                   Piscina* piscina;
                   Piscina* scheda;     /* petitio indicis */
                   Reactor* reactor;
                Veredarius* veredarius;
                   Volumen* volumen;
                 character  via[VIA_MAXIMA];
                 character  basis[BASIS_MAXIMA];
                 character  tessera[TESSERA_MAXIMA];
    /* formae copiatae (C4) */
                 character thema[COMMUNIO_APPLICATIO_THEMA_MAXIMA + I];
                 character clavis[COMMUNIO_APPLICATIO_THEMA_MAXIMA
                     + I];
                 character unus[COMMUNIO_APPLICATIO_TEXTUS_MAXIMUS
                     + I];
                 character plures[COMMUNIO_APPLICATIO_TEXTUS_MAXIMUS
                     + I];
                       i32  mora_s;
  CommunioApplicatioMutata  mutata;
     CommunioApplicatioRes  res_actorum;
CommunioApplicatioReplicae  replicae;
  CommunioApplicatioTactus  tactus;
                    vacuum* ctx;
            CommunioCliens* cliens;
                       i32  mora;
                       b32  mora_posita;
                       b32  recusata;
                       b32  clausa;
    /* index apparatuum: petitio una simul */
                       b32 index_in_itinere;
                       b32 index_respondit;
                       b32 index_iterum;
                       i32 signum;
       VeredariusResponsum responsum;
            ReactorTimerId hora;
                       b32 hora_viva;
    /* index sine apparatu proprio (nondum ligatus): iterum post moram */
                       i32 index_conatus;
            ReactorTimerId hora_indicis;
                       b32 hora_indicis_viva;
    /* inscriptio */
        CommunioInscriptio* inscriptio;
                       i32  inscriptio_mora;
                       i32  inscriptio_vita;
    /* epistula inscriptionis currentis - IN MEMORIA SOLA; numquam in
     * volumine, vacua post resumptionem, abiectionem, inscriptionem,
     * clausuram */
                 character epistula_missa[CCLVI];
    /* pulsus: testa (pulsum_parare), tessera apparatus hex (in memoria
     * sola), petitio semel per exemplum */
         TestaPulsumPetere  pulsum_petere;
                    vacuum* pulsus_sui;
                 character  pulsus_ambitus[AMBITUS_MAXIMUS];
                 character  pulsus_tessera[PULSUS_TESSERA_MAXIMA + I];
                       b32  pulsus_armatus;
                       b32  pulsus_petitus;
    /* tactus exspectans (res nondum notae; tactus_res = exspectatio
     * viva) */
                   Piscina* tactus_scheda;
                       Xar* tactus_res;  /* de chorda, in tactus_scheda */
                       i32  tactus_mora;
            ReactorTimerId  hora_tactus;
                       b32  hora_tactus_viva;
    /* fenestra excitationis - finitiones pendentes, status notatus,
     * horae (inspectio, terminus) */
      TestaExcitatioFinire  excitatio_finire[EXCITATIO_MAXIMA];
                    vacuum* excitatio_sui[EXCITATIO_MAXIMA];
                       i32  excitationes;
                       i32  excitatio_vacuae;
                       i32  excitatio_recepta;
                       i32  excitatio_terminus;
            ReactorTimerId  hora_inspectionis;
                       b32  hora_inspectionis_viva;
            ReactorTimerId  hora_termini;
                       b32  hora_termini_viva;
    /* intra vocationem clientis (advenerunt, missa): uncus qui
     * excitare / incipere vocat clientem NON renovat - cliens cyclum
     * suum ipse continuat (recensio finalis I) */
                       i32 in_cliente;
};

/* uncus mutata (nihil post clausuram) */
interior vacuum
_nuntiare (
    CommunioApplicatio* ca)
{
    si (ca->clausa || !ca->mutata)
    {
        redde;
    }
    ca->mutata(ca->ctx);
}

interior vacuum
_tactum_finire (
    CommunioApplicatio* ca,
                   b32  nuntiare);

interior vacuum
_tactum_iterare (
    CommunioApplicatio* ca);

interior vacuum
_pulsus_tactus (
    vacuum* ctx,
    chorda  corpus_json);

interior vacuum
_excitationem_finire (
      CommunioApplicatio* ca,
    TestaExcitatioExitus  exitus);

interior vacuum
_excitatio (
                  vacuum* ctx,
                  chorda  corpus_json,
    TestaExcitatioFinire  finire,
                  vacuum* finire_sui);

/* tessera recusata (cliens aut index 401): desinere, filum delere */
interior vacuum
_recusatam_tractare (
    CommunioApplicatio* ca)
{
    si (ca->recusata || ca->clausa)
    {
        redde;
    }
    ca->recusata = VERUM;
    si (ca->cliens)
    {
        communio_cliens_sistere(ca->cliens);
    }
    si (ca->index_in_itinere && !ca->index_respondit)
    {
        ca->veredarius->abrumpere(ca->veredarius->sui, ca->signum);
    }
    ca->index_in_itinere = FALSUM;
    (vacuum)filum_delere(ca->via);
    memset(ca->tessera, ZEPHYRUM, magnitudo(ca->tessera));
    /* Review Focus 1: fenestra aperta statim deficit; exspectatio
     * tactus finitur (uncus FINIS - qui claudere potest) */
    _excitationem_finire(ca, TESTA_EXCITATIO_DEFECTUS);
    _tactum_finire(ca, VERUM);
    _nuntiare(ca);
}

interior vacuum
_recusata (
    vacuum* ctx)
{
    _recusatam_tractare((CommunioApplicatio*)ctx);
}

interior vacuum
_index_progredi (
    vacuum* datum);

interior vacuum
_index_finis (
                          vacuum* ctx,
    constans VeredariusResponsum* r)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)ctx;

    ca->responsum        = *r;
    ca->index_respondit  = VERUM;
    ca->hora = reactor_timer_adicere(ca->reactor, I, FALSUM,
        _index_progredi, ca);
    ca->hora_viva = ca->hora != (ReactorTimerId)-I;
}

/* GET /communio/apparatus (si nulla in itinere; aliter iterum post) */
interior vacuum
_indicem_petere (
    CommunioApplicatio* ca)
{
    VeredariusPetitio p;
            character url[BASIS_MAXIMA + XXXII];
            character auctoritas[LXIV];

    si (ca->recusata || ca->clausa || ca->tessera[ZEPHYRUM] == '\0')
    {
        redde;
    }
    si (ca->index_in_itinere)
    {
        ca->index_iterum = VERUM;
        redde;
    }
    piscina_vacare(ca->scheda);
    sprintf(url, "%s/communio/apparatus", ca->basis);
    sprintf(auctoritas, "Bearer %.43s", ca->tessera);
    memset(&p, ZEPHYRUM, magnitudo(p));
    p.methodus           = VEREDARIUS_GET;
    p.url                = url;
    p.auctoritas         = auctoritas;
    p.tempus_ms          = TEMPUS_INDICIS;
    ca->index_respondit  = FALSUM;
    ca->index_iterum     = FALSUM;
    ca->index_in_itinere  = ca->veredarius->petere(ca->veredarius->sui,
        &p, ca->scheda, _index_finis, ca, &ca->signum);
    memset(auctoritas, ZEPHYRUM, magnitudo(auctoritas));
}

/* index servatus: obiectum apparatus replicae, aut NIHIL */
interior JsonValor*
_apparatus_invenire (
    constans CommunioApplicatio* ca,
                         chorda  replica,
                        Piscina* piscina)
{
          chorda  valor;
             b32  inventum;
    JsonResultus  r;
       JsonValor* l;
       JsonValor* x;
          chorda  vacua;
             i32  i;

    vacua.datum    = NIHIL;
    vacua.mensura  = ZEPHYRUM;
    valor = volumen_praesens_legere(ca->volumen, chorda_ex_literis(
        CLAVIS_APPARATUUM, piscina), piscina, &inventum);
    si (   !inventum || valor.mensura == ZEPHYRUM || replica.mensura
        == ZEPHYRUM)
    {
        redde NIHIL;
    }
    r = json_legere(valor, piscina);
    l = r.successus ? json_objectum_capere(r.radix,
        "apparatus") : NIHIL;
    per (i = ZEPHYRUM; l && i < json_tabulatum_numerus(l); i++)
    {
        x = json_tabulatum_obtinere(l, i);
        si (   x
            && chorda_aequalis(json_capere_chorda(x, "replica", vacua),
                replica))
        {
            redde x;
        }
    }
    redde NIHIL;
}

interior vacuum
_index_iterum (
    vacuum* datum)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)datum;

    ca->hora_indicis_viva = FALSUM;
    _indicem_petere(ca);
}

interior vacuum
_index_progredi (
    vacuum* datum)
{
    CommunioApplicatio* ca;
                   i32  status;

    ca             = (CommunioApplicatio*)datum;
    ca->hora_viva  = FALSUM;
    si (!ca->index_in_itinere || !ca->index_respondit || ca->clausa)
    {
        redde;
    }
    ca->index_in_itinere = FALSUM;
    status = ca->responsum.successus ? ca->responsum.status : ZEPHYRUM;
    si (status == CDI)
    {
        _recusatam_tractare(ca);
        redde;
    }
    si (status == CC && ca->responsum.corpus.mensura > ZEPHYRUM)
    {
        (vacuum)volumen_praesens_ponere(ca->volumen, chorda_ex_literis(
            CLAVIS_APPARATUUM, ca->scheda), ca->responsum.corpus);
        /* apparatus proprius nondum in indice (ligatio clientis post
         * petitionem) - iterum post moram, V ad summum, ut persona
         * propria nota fiat */
        si (   !_apparatus_invenire(ca, volumen_replica(ca->volumen),
                ca->scheda)
            && ca->index_conatus < INDEX_CONATUS
            && !ca->hora_indicis_viva)
        {
            ca->index_conatus++;
            ca->hora_indicis = reactor_timer_adicere(ca->reactor,
                INDEX_MORA_MS, FALSUM, _index_iterum, ca);
            ca->hora_indicis_viva = ca->hora_indicis
                != (ReactorTimerId)-I;
        }
        _nuntiare(ca);
        si (ca->clausa)
        {
            redde;
        }
    }
    si (ca->index_iterum)
    {
        _indicem_petere(ca);
    }
}


/* ==================================================
 * tactus notificationis
 *
 * Modi unci (C6) pro locis pictoris: _gregem_temptare(res, omnes) =
 * PRIMUS / ITERUM; rete cum onerans = EXSPECTANS; hora = ULTIMUS;
 * onerans = FALSUM sine ULTIMO = FINIS. Post OMNEM vocationem unci
 * clausa inspicitur (uncus claudere potest).
 * ================================================== */

/* exspectatio finitur: hora, res; uncus FINIS si exspectatio viva erat
 * et 'nuntiare' */
interior vacuum
_tactum_finire (
    CommunioApplicatio* ca,
                   b32  nuntiare)
{
    b32 viva;

    si (ca->hora_tactus_viva)
    {
        (vacuum)reactor_timer_cancellare(ca->reactor, ca->hora_tactus);
        ca->hora_tactus_viva = FALSUM;
    }
    viva            = ca->tactus_res != NIHIL;
    ca->tactus_res  = NIHIL;
    si (ca->tactus_scheda)
    {
        piscina_vacare(ca->tactus_scheda);
    }
    si (viva && nuntiare && ca->tactus && !ca->clausa)
    {
        (vacuum)ca->tactus(ca->ctx, NIHIL, COMMUNIO_TACTUS_FINIS);
    }
}

/* post advenerunt: omnes nunc notae -> applicatio aperit */
interior vacuum
_tactum_iterare (
    CommunioApplicatio* ca)
{
    si (ca->clausa || !ca->tactus_res || !ca->tactus)
    {
        redde;
    }
    si (   ca->tactus(ca->ctx, ca->tactus_res, COMMUNIO_TACTUS_ITERUM)
        && !ca->clausa)
    {
        _tactum_finire(ca, VERUM);
        _nuntiare(ca);
    }
}

/* mora transacta: applicatio notas aperit, aliter summarium */
interior vacuum
_tactus_hora (
    vacuum* datum)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)datum;
                   Xar* res;

    ca->hora_tactus_viva = FALSUM;
    si (ca->clausa)
    {
        redde;
    }
    /* exspectatio HIC finitur, ante uncum: ULTIMUS verbum ultimum est -
     * clausura ex unco FINIS non addit */
    res             = ca->tactus_res;
    ca->tactus_res  = NIHIL;
    si (res && ca->tactus)
    {
        (vacuum)ca->tactus(ca->ctx, res, COMMUNIO_TACTUS_ULTIMUS);
        si (ca->clausa)
        {
            redde;
        }
    }
    _tactum_finire(ca, FALSUM);
    _nuntiare(ca);
}

/* testa: notificatio pressa (corpus totum ut JSON) */
interior vacuum
_pulsus_tactus (
    vacuum* ctx,
    chorda  corpus_json)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)ctx;
               Piscina* temporaria;
          PulsusTactus  tactus;
                   i32  i;

    si (ca->clausa || !ca->tactus)
    {
        redde;
    }
    temporaria =
        piscina_generare_dynamicum("communio_applicatio_tactus",
        (memoriae_index)XVI * (memoriae_index)M);
    si (!temporaria)
    {
        redde;
    }
    si (   !pulsus_tactum_legere(corpus_json, temporaria, &tactus)
        || !chorda_aequalis_literis(tactus.clavis, ca->clavis))
    {
        piscina_destruere(temporaria);
        redde;
    }
    _tactum_finire(ca, VERUM);
    si (ca->clausa)
    {
        piscina_destruere(temporaria);
        redde;
    }
    si (   tactus.plures || !tactus.res
        || xar_numerus(tactus.res) == ZEPHYRUM)
    {
        (vacuum)ca->tactus(ca->ctx, NIHIL, COMMUNIO_TACTUS_PRIMUS);
    }
    alioquin si (   !ca->tactus(ca->ctx, tactus.res,
                        COMMUNIO_TACTUS_PRIMUS)
                 && !ca->clausa)
    {
        /* nondum advectae: ids servantur, summarium cum linea
         * "onerans", communio statim trahit; iterum post advenerunt
         * aut moram */
        si (!ca->tactus_scheda)
        {
            ca->tactus_scheda = piscina_generare_dynamicum(
                "communio_applicatio_tactus_res", (memoriae_index)IV
                * (memoriae_index)M);
        }
        ca->tactus_res = ca->tactus_scheda ? xar_creare(
            ca->tactus_scheda, (i32)magnitudo(chorda)) : NIHIL;
        per (i = ZEPHYRUM; ca->tactus_res
            && i < xar_numerus(tactus.res);
             i++)
        {
            *(chorda*)xar_addere(ca->tactus_res) = chorda_ex_literis(
                chorda_ut_cstr(*(chorda*)xar_obtinere(tactus.res, i),
                ca->tactus_scheda), ca->tactus_scheda);
        }
        (vacuum)ca->tactus(ca->ctx, NIHIL, ca->tactus_res
            ? COMMUNIO_TACTUS_EXSPECTANS : COMMUNIO_TACTUS_PRIMUS);
        si (!ca->clausa && ca->tactus_res)
        {
            ca->hora_tactus = reactor_timer_adicere(ca->reactor,
                ca->tactus_mora > ZEPHYRUM ? ca->tactus_mora
                : TACTUS_MORA_MS, FALSUM, _tactus_hora, ca);
            ca->hora_tactus_viva = ca->hora_tactus
                != (ReactorTimerId)-I;
        }
        communio_applicatio_excitare(ca);
    }
    piscina_destruere(temporaria);
    _nuntiare(ca);
}

/* acta advecta: apparatus novus (replica quam applicatio monstrat,
 * indici ignota) -> index; deinde mutata */
interior vacuum
_advenerunt (
    vacuum* ctx,
       i32  numerus)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)ctx;
               Piscina* temporaria;
                   Xar* l;
                   i32  i;

    (vacuum)numerus;
    si (ca->clausa)
    {
        redde;
    }
    ca->in_cliente++;
    temporaria = ca->replicae ? piscina_generare_dynamicum(
        "communio_applicatio_advenit", (memoriae_index)LXIV
        * (memoriae_index)M) : NIHIL;
    l = temporaria ? ca->replicae(ca->ctx, temporaria) : NIHIL;
    per (i = ZEPHYRUM; !ca->clausa && l && i < xar_numerus(l); i++)
    {
        si (!_apparatus_invenire(ca, *(chorda*)xar_obtinere(l, i),
                temporaria))
        {
            _indicem_petere(ca);
            frange;
        }
    }
    si (temporaria)
    {
        piscina_destruere(temporaria);
    }
    _nuntiare(ca);
    _tactum_iterare(ca);
    ca->in_cliente--;
}


/* ==================================================
 * pulsus: eventus, inscriptio
 * ================================================== */

/* eventus in caudam clientis; res = "<replica propria>:" + id (C ad
 * plurimum) */
interior b32
_eventum_nuntiare (
    CommunioApplicatio* ca,
          constans Xar* ids,
                   b32  statim,
               Piscina* piscina)
{
    PulsusEventus ev;
           chorda replica;
           chorda res;
              i32 i;

    replica = volumen_replica(ca->volumen);
    si (!ca->cliens || ca->recusata || replica.mensura == ZEPHYRUM)
    {
        redde FALSUM;
    }
    memset(&ev, ZEPHYRUM, magnitudo(ev));
    ev.clavis  = chorda_ex_literis(ca->clavis, piscina);
    ev.thema   = chorda_ex_literis(ca->thema, piscina);
    ev.unus    = chorda_ex_literis(ca->unus, piscina);
    ev.plures  = chorda_ex_literis(ca->plures, piscina);
    ev.mora_s  = ca->mora_s;
    ev.statim  = statim;
    ev.res     = xar_creare(piscina, (i32)magnitudo(chorda));
    si (!ev.res)
    {
        redde FALSUM;
    }
    per (i = ZEPHYRUM; ids && i < xar_numerus(ids)
         && i < PULSUS_RES_PER_PETITIONEM; i++)
    {
        res = chorda_concatenare(chorda_concatenare(replica,
            chorda_ex_literis(":", piscina), piscina),
            *(chorda*)xar_obtinere(ids, i), piscina);
        *(chorda*)xar_addere(ev.res) = res;
    }
    communio_cliens_pulsum_nuntiare(ca->cliens, &ev);
    redde VERUM;
}

/* acta propria accepta -> eventus de rebus tactis (si quae) */
interior vacuum
_missa (
                   vacuum* ctx,
    constans VolumenActum* acta,
                      i32  numerus)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)ctx;
               Piscina* temporaria;
                   Xar* ids;

    si (ca->clausa || !ca->res_actorum)
    {
        redde;
    }
    temporaria = piscina_generare_dynamicum("communio_applicatio_missa",
        (memoriae_index)LXIV * (memoriae_index)M);
    ca->in_cliente++;
    ids = temporaria ? ca->res_actorum(ca->ctx, acta, numerus,
        temporaria) : NIHIL;
    ca->in_cliente--;
    si (!ca->clausa && ids && xar_numerus(ids) > ZEPHYRUM)
    {
        (vacuum)_eventum_nuntiare(ca, ids, FALSUM, temporaria);
    }
    si (temporaria)
    {
        piscina_destruere(temporaria);
    }
}

/* tessera apparatus nota et cliens: inscribere (cliens copiat) */
interior vacuum
_pulsum_inscribere (
    CommunioApplicatio* ca)
{
    si (   !ca->cliens || ca->recusata || ca->pulsus_tessera[ZEPHYRUM]
        == '\0')
    {
        redde;
    }
    communio_cliens_pulsum_inscribere(ca->cliens, chorda_ex_literis(
        ca->pulsus_tessera, ca->scheda), chorda_ex_literis(
        ca->pulsus_ambitus, ca->scheda), chorda_ex_literis(ca->thema,
        ca->scheda));
}

/* testa: tessera (aut vacua + causa: negata, defectus). Tessera
 * numquam in nuntio. */
interior vacuum
_pulsus_signum (
    vacuum* ctx,
    chorda  tessera_hex,
    chorda  causa)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)ctx;

    si (ca->clausa)
    {
        redde;
    }
    si (   tessera_hex.mensura == ZEPHYRUM
        || tessera_hex.mensura > PULSUS_TESSERA_MAXIMA)
    {
        fprintf(stderr, "communio: pulsus non inscriptus - %.*s\n",
            (integer)(causa.mensura < CCLVI ? causa.mensura : CCLVI),
            causa.datum ? (constans character*)causa.datum : "");
        redde;
    }
    memcpy(ca->pulsus_tessera, tessera_hex.datum,
        (size_t)tessera_hex.mensura);
    ca->pulsus_tessera[tessera_hex.mensura] = '\0';
    _pulsum_inscribere(ca);
}

/* armatus, inscripta, nondum petitum: testam rogare */
interior vacuum
_pulsum_petere (
    CommunioApplicatio* ca)
{
    si (   !ca->pulsus_armatus || ca->pulsus_petitus
        || !ca->pulsum_petere
        || !communio_applicatio_inscripta(ca))
    {
        redde;
    }
    ca->pulsus_petitus = VERUM;
    (vacuum)ca->pulsum_petere(ca->pulsus_sui, _pulsus_signum,
        _pulsus_tactus, ca);
}

/* chorda formae in alveum (NIHIL = ""); FALSUM si limes excessus */
interior b32
_formam_copiare (
             character* alveus,
                   i32  maxima,
    constans character* fons)
{
    alveus[ZEPHYRUM] = '\0';
    si (!fons)
    {
        redde VERUM;
    }
    si (strlen(fons) > (size_t)maxima)
    {
        redde FALSUM;
    }
    strcpy(alveus, fons);
    redde VERUM;
}

CommunioApplicatio*
communio_applicationem_aperire (
                              Piscina* piscina,
                              Reactor* reactor,
                           Veredarius* veredarius,
                              Volumen* volumen,
                   constans character* via_tesserae,
                   constans character* basis,
    constans CommunioApplicatioFormae* formae)
{
    CommunioApplicatio* ca;

    si (   !piscina || !reactor || !veredarius || !volumen
        || !via_tesserae || !basis || !formae
        || strlen(via_tesserae) >= VIA_MAXIMA
        || strlen(basis)        >= BASIS_MAXIMA
        || formae->mora_s > COMMUNIO_APPLICATIO_MORA_MAXIMA)
    {
        redde NIHIL;
    }
    ca = (CommunioApplicatio*)piscina_allocare(piscina,
        magnitudo(CommunioApplicatio));
    si (!ca)
    {
        redde NIHIL;
    }
    memset(ca, ZEPHYRUM, magnitudo(CommunioApplicatio));
    si (   !_formam_copiare(ca->thema,
               COMMUNIO_APPLICATIO_THEMA_MAXIMA, formae->thema)
        || !_formam_copiare(ca->clavis,
               COMMUNIO_APPLICATIO_THEMA_MAXIMA, formae->clavis)
        || !_formam_copiare(ca->unus,
               COMMUNIO_APPLICATIO_TEXTUS_MAXIMUS, formae->unus)
        || !_formam_copiare(ca->plures,
               COMMUNIO_APPLICATIO_TEXTUS_MAXIMUS, formae->plures))
    {
        redde NIHIL;
    }
    ca->scheda = piscina_generare_dynamicum("communio_applicatio",
        (memoriae_index)CXXVIII * (memoriae_index)M);
    si (!ca->scheda)
    {
        redde NIHIL;
    }
    ca->piscina      = piscina;
    ca->reactor      = reactor;
    ca->veredarius   = veredarius;
    ca->volumen      = volumen;
    ca->mora_s       = formae->mora_s;
    ca->mutata       = formae->mutata;
    ca->res_actorum  = formae->res_actorum;
    ca->replicae     = formae->replicae;
    ca->tactus       = formae->tactus;
    ca->ctx          = formae->ctx;
    strcpy(ca->via, via_tesserae);
    strcpy(ca->basis, basis);
    redde ca;
}

b32
communio_applicatio_inscripta (
    constans CommunioApplicatio* ca)
{
    character t[TESSERA_MAXIMA];
          b32 valet;

    si (!ca || ca->recusata || ca->clausa)
    {
        redde FALSUM;
    }
    /* inscriptio pendens - filum tesserae exstat sed nondum
     * inscriptum */
    si (   ca->inscriptio
        && communio_inscriptionis_gradus(ca->inscriptio)
           != INSCRIPTIO_INSCRIPTA)
    {
        redde FALSUM;
    }
    si (ca->tessera[ZEPHYRUM] != '\0')
    {
        redde VERUM;
    }
    valet = filum_existit(ca->via)
        && communio_tesseram_legere(ca->via, t);
    memset(t, ZEPHYRUM, magnitudo(t));
    redde valet;
}

vacuum
communio_applicatio_incipere (
    CommunioApplicatio* ca)
{
    si (!ca || ca->clausa)
    {
        redde;
    }
    /* inscriptio pendens - tessera nondum valet (cliens eam recusatam
     * videret et deleret) */
    si (   ca->inscriptio
        && communio_inscriptionis_gradus(ca->inscriptio)
           != INSCRIPTIO_INSCRIPTA)
    {
        redde;
    }
    /* post recusationem cliens vetus desiit - novus */
    si (ca->cliens && ca->recusata)
    {
        communio_clientem_destruere(ca->cliens);
        ca->cliens = NIHIL;
    }
    si (ca->cliens)
    {
        communio_applicatio_excitare(ca);
        redde;
    }
    /* post recusationem inscriptio nova tesseram novam scripsit */
    si (   !filum_existit(ca->via) || !communio_tesseram_legere(ca->via,
            ca->tessera))
    {
        memset(ca->tessera, ZEPHYRUM, magnitudo(ca->tessera));
        redde;
    }
    ca->recusata  = FALSUM;
    ca->cliens    = communio_clientem_creare(ca->piscina, ca->reactor,
        ca->veredarius, ca->volumen, ca->basis, chorda_ex_literis(
        ca->tessera, ca->scheda), _advenerunt, ca);
    si (!ca->cliens)
    {
        redde;
    }
    communio_cliens_recusationem_ponere(ca->cliens, _recusata, ca);
    communio_cliens_missa_ponere(ca->cliens, _missa, ca);
    _pulsum_inscribere(ca);
    si (ca->mora_posita)
    {
        communio_cliens_moram_ponere(ca->cliens, ca->mora);
    }
    communio_cliens_incipere(ca->cliens);
    _indicem_petere(ca);
}

vacuum
communio_applicatio_excitare (
    CommunioApplicatio* ca)
{
    si (!ca || ca->clausa)
    {
        redde;
    }
    si (ca->inscriptio)
    {
        communio_inscriptionem_excitare(ca->inscriptio);
    }
    si (ca->recusata || !ca->cliens)
    {
        redde;
    }
    /* intra adventum aut missa cliens vivit et cyclum ipse continuat:
     * renovare ibi semitam sub pedibus eius iterum inciperet (tractio
     * bis, tractio vacua ficta) */
    si (ca->in_cliente == ZEPHYRUM)
    {
        communio_cliens_renovare(ca->cliens);
    }
    _indicem_petere(ca);
}

chorda
communio_applicatio_auctor (
    constans CommunioApplicatio* ca,
                         chorda  replica,
                        Piscina* p)
{
    JsonValor* x;
       chorda  vacua;
       chorda  persona;
       chorda  titulus;

    vacua  = chorda_ex_literis("", p);
    x      = ca ? _apparatus_invenire(ca, replica, p) : NIHIL;
    si (!x)
    {
        redde vacua;
    }
    persona = json_capere_chorda(x, "persona", vacua);
    titulus = json_capere_chorda(x, "titulus", vacua);
    si (persona.mensura == ZEPHYRUM)
    {
        redde titulus;
    }
    si (titulus.mensura == ZEPHYRUM)
    {
        redde persona;
    }
    redde chorda_concatenare(chorda_concatenare(persona,
        chorda_ex_literis(" \xC2\xB7 ", p), p), titulus, p);
}

chorda
communio_applicatio_persona (
    constans CommunioApplicatio* ca,
                        Piscina* p)
{
    JsonValor* x;
       chorda  vacua;

    vacua = chorda_ex_literis("", p);
    x = ca ? _apparatus_invenire(ca, volumen_replica(ca->volumen), p)
        : NIHIL;
    redde x ? json_capere_chorda(x, "persona", vacua) : vacua;
}

vacuum
communio_applicatio_moram_ponere (
    CommunioApplicatio* ca,
                   i32  secundae)
{
    si (!ca)
    {
        redde;
    }
    ca->mora         = secundae;
    ca->mora_posita  = VERUM;
    si (ca->cliens)
    {
        communio_cliens_moram_ponere(ca->cliens, secundae);
    }
}

CommunioStatus
communio_applicatio_status (
    constans CommunioApplicatio* ca)
{
    CommunioStatus s;

    si (ca && ca->cliens)
    {
        s = communio_cliens_status(ca->cliens);
        /* 401 ab indice: cliens sistitur sed ipse recusatam nescit */
        si (ca->recusata)
        {
            s.recusata = VERUM;
        }
        redde s;
    }
    memset(&s, ZEPHYRUM, magnitudo(s));
    redde s;
}

vacuum
communio_applicationem_claudere (
    CommunioApplicatio* ca)
{
    si (!ca || ca->clausa)
    {
        redde;
    }
    /* exspectatio tactus finitur (uncus FINIS - qui ipse claudere
     * potest) */
    _tactum_finire(ca, VERUM);
    si (ca->clausa)
    {
        redde;
    }
    ca->clausa = VERUM;
    /* fenestra aperta: defectus, horae cancellatae */
    _excitationem_finire(ca, TESTA_EXCITATIO_DEFECTUS);
    si (ca->tactus_scheda)
    {
        piscina_destruere(ca->tactus_scheda);
        ca->tactus_scheda = NIHIL;
    }
    memset(ca->epistula_missa, ZEPHYRUM, magnitudo(ca->epistula_missa));
    memset(ca->pulsus_tessera, ZEPHYRUM, magnitudo(ca->pulsus_tessera));
    si (ca->hora_indicis_viva)
    {
        (vacuum)reactor_timer_cancellare(ca->reactor, ca->hora_indicis);
        ca->hora_indicis_viva = FALSUM;
    }
    si (ca->hora_viva)
    {
        (vacuum)reactor_timer_cancellare(ca->reactor, ca->hora);
        ca->hora_viva = FALSUM;
    }
    si (ca->index_in_itinere && !ca->index_respondit)
    {
        ca->veredarius->abrumpere(ca->veredarius->sui, ca->signum);
    }
    ca->index_in_itinere = FALSUM;
    si (ca->cliens)
    {
        communio_clientem_destruere(ca->cliens);
        ca->cliens = NIHIL;
    }
    si (ca->inscriptio)
    {
        communio_inscriptionem_relinquere(ca->inscriptio);
        ca->inscriptio = NIHIL;
    }
    memset(ca->tessera, ZEPHYRUM, magnitudo(ca->tessera));
    piscina_destruere(ca->scheda);
    ca->scheda = NIHIL;
}


/* ==================================================
 * inscriptio
 * ================================================== */

interior vacuum
_inscriptio_mutata (
              vacuum* ctx,
    InscriptioGradus  gradus)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)ctx;

    /* recusata manet: incipere clientem a 401 sistitum agnoscit et
     * novum creat */
    si (gradus == INSCRIPTIO_INSCRIPTA)
    {
        memset(ca->epistula_missa, ZEPHYRUM,
            magnitudo(ca->epistula_missa));
        communio_applicatio_incipere(ca);
        /* statim post inscriptionem */
        _pulsum_petere(ca);
    }
    _nuntiare(ca);
}

interior vacuum
_inscriptionem_temperare (
    CommunioApplicatio* ca)
{
    si (ca->inscriptio && ca->inscriptio_mora > ZEPHYRUM)
    {
        communio_inscriptionis_moram_ponere(ca->inscriptio,
            ca->inscriptio_mora);
    }
    si (ca->inscriptio && ca->inscriptio_vita > ZEPHYRUM)
    {
        communio_inscriptionis_vitam_ponere(ca->inscriptio,
            ca->inscriptio_vita);
    }
}

b32
communio_applicatio_inscriptionem_incipere (
     CommunioApplicatio* ca,
                 chorda  epistula,
     constans character* titulus)
{
    si (   !ca || ca->clausa || !titulus
        || communio_applicatio_inscripta(ca))
    {
        redde FALSUM;
    }
    si (ca->inscriptio)
    {
        communio_inscriptionem_abicere(ca->inscriptio);
        ca->inscriptio = NIHIL;
    }
    memset(ca->epistula_missa, ZEPHYRUM, magnitudo(ca->epistula_missa));
    si (epistula.mensura < magnitudo(ca->epistula_missa))
    {
        memcpy(ca->epistula_missa, epistula.datum,
            (size_t)epistula.mensura);
    }
    ca->inscriptio = communio_inscriptionem_incipere(ca->piscina,
        ca->reactor, ca->veredarius, ca->volumen, ca->basis, epistula,
        ca->via, chorda_ex_literis(titulus, ca->piscina),
        _inscriptio_mutata, ca);
    _inscriptionem_temperare(ca);
    _nuntiare(ca);
    redde !ca->clausa && ca->inscriptio != NIHIL;
}

b32
communio_applicatio_codicem_dare (
    CommunioApplicatio* ca,
                chorda  codex)
{
    redde ca && ca->inscriptio
        && communio_inscriptioni_codicem_dare(ca->inscriptio, codex);
}

s32
communio_applicatio_inscriptionis_gradus (
    constans CommunioApplicatio* ca)
{
    redde (ca && ca->inscriptio)
        ? (s32)communio_inscriptionis_gradus(ca->inscriptio) : -I;
}

chorda
communio_applicatio_epistula_missa (
    constans CommunioApplicatio* ca,
                        Piscina* p)
{
    s32 g;

    g = communio_applicatio_inscriptionis_gradus(ca);
    si (   !ca || ca->epistula_missa[ZEPHYRUM] == '\0'
        || (   g != (s32)INSCRIPTIO_PETIT
            && g != (s32)INSCRIPTIO_EXSPECTAT
            && g != (s32)INSCRIPTIO_CODEX_FALSUS
            && g != (s32)INSCRIPTIO_CONFIRMAT))
    {
        redde chorda_ex_literis("", p);
    }
    redde chorda_ex_literis(ca->epistula_missa, p);
}

vacuum
communio_applicatio_inscriptionem_abicere (
    CommunioApplicatio* ca)
{
    si (!ca || !ca->inscriptio)
    {
        redde;
    }
    communio_inscriptionem_abicere(ca->inscriptio);
    ca->inscriptio = NIHIL;
    memset(ca->epistula_missa, ZEPHYRUM, magnitudo(ca->epistula_missa));
    _nuntiare(ca);
}

b32
communio_applicatio_inscriptionem_resumere (
    CommunioApplicatio* ca)
{
    si (!ca || ca->clausa || ca->inscriptio)
    {
        redde FALSUM;
    }
    ca->inscriptio = communio_inscriptionem_resumere(ca->piscina,
        ca->reactor, ca->veredarius, ca->volumen, ca->basis, ca->via,
        _inscriptio_mutata, ca);
    _inscriptionem_temperare(ca);
    redde ca->inscriptio != NIHIL;
}

vacuum
communio_applicatio_inscriptionis_ponere (
    CommunioApplicatio* ca,
                   i32  mora_ms,
                   i32  vita_ms)
{
    si (!ca)
    {
        redde;
    }
    ca->inscriptio_mora = mora_ms;
    ca->inscriptio_vita = vita_ms;
    _inscriptionem_temperare(ca);
}


/* ==================================================
 * pulsus: interfacies
 * ================================================== */

vacuum
communio_applicatio_pulsum_parare (
       CommunioApplicatio* ca,
    constans TestaAmbitus* a)
{
    si (!ca || ca->clausa || !a || !a->pulsum_petere)
    {
        redde;
    }
    ca->pulsum_petere  = a->pulsum_petere;
    ca->pulsus_sui     = a->pulsus_ctx;
    strcpy(ca->pulsus_ambitus, "productio");
    si (   a->pulsus_ambitus
        && strlen(a->pulsus_ambitus) < magnitudo(ca->pulsus_ambitus))
    {
        strcpy(ca->pulsus_ambitus, a->pulsus_ambitus);
    }
    ca->pulsus_armatus = VERUM;
    /* excitatio in tergo (iOS) */
    si (a->excitationem_ponere)
    {
        a->excitationem_ponere(a->pulsus_ctx, _excitatio, ca);
    }
    _pulsum_petere(ca);
}

b32
communio_applicatio_pulsum_statim (
     CommunioApplicatio* ca,
     constans character* id)
{
    Piscina* temporaria;
        Xar* l;
        b32  factum;

    si (   !ca || ca->clausa || !ca->cliens
        || !communio_applicatio_inscripta(ca))
    {
        redde FALSUM;
    }
    temporaria =
        piscina_generare_dynamicum("communio_applicatio_statim",
        (memoriae_index)IV * (memoriae_index)M);
    si (!temporaria)
    {
        redde FALSUM;
    }
    l = xar_creare(temporaria, (i32)magnitudo(chorda));
    si (l && id)
    {
        *(chorda*)xar_addere(l) = chorda_ex_literis(id, temporaria);
    }
    factum = l && _eventum_nuntiare(ca, l, VERUM, temporaria);
    piscina_destruere(temporaria);
    redde factum;
}

vacuum
communio_applicatio_tactus_moram_ponere (
    CommunioApplicatio* ca,
                   i32  ms)
{
    si (ca)
    {
        ca->tactus_mora = ms;
    }
}


/* ==================================================
 * excitatio in tergo
 * ================================================== */

/* fenestra clauditur: horae cancellantur, mora restituitur (posita aut
 * ordinaria - numquam 0 nisi posita), omnes finitiones pendentes
 * eodem exitu (copia prius: finire fortasse rursus intrat) */
interior vacuum
_excitationem_finire (
      CommunioApplicatio* ca,
    TestaExcitatioExitus  exitus)
{
    TestaExcitatioFinire  finire[EXCITATIO_MAXIMA];
                  vacuum* sui[EXCITATIO_MAXIMA];
                     i32  n;
                     i32  i;

    si (ca->hora_inspectionis_viva)
    {
        (vacuum)reactor_timer_cancellare(ca->reactor,
            ca->hora_inspectionis);
        ca->hora_inspectionis_viva = FALSUM;
    }
    si (ca->hora_termini_viva)
    {
        (vacuum)reactor_timer_cancellare(ca->reactor, ca->hora_termini);
        ca->hora_termini_viva = FALSUM;
    }
    n = ca->excitationes;
    si (n > ZEPHYRUM && ca->cliens)
    {
        communio_cliens_moram_ponere(ca->cliens, ca->mora_posita
            ? ca->mora : COMMUNIO_MORA_ORDINARIA);
    }
    per (i = ZEPHYRUM; i < n; i++)
    {
        finire[i]  = ca->excitatio_finire[i];
        sui[i]     = ca->excitatio_sui[i];
    }
    ca->excitationes = ZEPHYRUM;
    per (i = ZEPHYRUM; i < n; i++)
    {
        finire[i](sui[i], exitus);
    }
}

interior vacuum
_excitationem_inspicere (
    vacuum* datum);

interior vacuum
_inspectionem_armare (
    CommunioApplicatio* ca)
{
    ca->hora_inspectionis = reactor_timer_adicere(ca->reactor,
        EXCITATIO_INSPECTIO_MS, FALSUM, _excitationem_inspicere, ca);
    ca->hora_inspectionis_viva = ca->hora_inspectionis
        != (ReactorTimerId)-I;
}

/* omni C ms: recusata -> defectus; tractio vacua post notam ->
 * assecuta */
interior vacuum
_excitationem_inspicere (
    vacuum* datum)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)datum;
        CommunioStatus  s;

    ca->hora_inspectionis_viva = FALSUM;
    si (ca->excitationes == ZEPHYRUM)
    {
        redde;
    }
    si (ca->recusata || !ca->cliens)
    {
        _excitationem_finire(ca, TESTA_EXCITATIO_DEFECTUS);
        redde;
    }
    s = communio_cliens_status(ca->cliens);
    si (s.recusata)
    {
        _excitationem_finire(ca, TESTA_EXCITATIO_DEFECTUS);
        redde;
    }
    si (s.tractiones_vacuae > ca->excitatio_vacuae)
    {
        _excitationem_finire(ca, s.recepta > ca->excitatio_recepta
            ? TESTA_EXCITATIO_NOVA : TESTA_EXCITATIO_NIHIL);
        redde;
    }
    _inspectionem_armare(ca);
}

interior vacuum
_excitationis_terminus (
    vacuum* datum)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)datum;

    ca->hora_termini_viva = FALSUM;
    _excitationem_finire(ca, TESTA_EXCITATIO_DEFECTUS);
}

/* testa: pulsus advenit (in tergo aut in fronte) */
interior vacuum
_excitatio (
                  vacuum* ctx,
                  chorda  corpus_json,
    TestaExcitatioFinire  finire,
                  vacuum* finire_sui)
{
    CommunioApplicatio* ca = (CommunioApplicatio*)ctx;
               Piscina* temporaria;
          PulsusTactus  tactus;
                   b32  valet;
        CommunioStatus  s;

    si (!finire)
    {
        redde;
    }
    si (ca->clausa)
    {
        finire(finire_sui, TESTA_EXCITATIO_DEFECTUS);
        redde;
    }
    temporaria = piscina_generare_dynamicum(
        "communio_applicatio_excitatio", (memoriae_index)XVI
        * (memoriae_index)M);
    valet = temporaria && pulsus_tactum_legere(corpus_json, temporaria,
        &tactus) && chorda_aequalis_literis(tactus.clavis, ca->clavis);
    si (temporaria)
    {
        piscina_destruere(temporaria);
    }
    si (!valet)
    {
        finire(finire_sui, TESTA_EXCITATIO_NIHIL);
        redde;
    }
    si (   !ca->cliens || ca->recusata
        || communio_cliens_status(ca->cliens).recusata)
    {
        finire(finire_sui, TESTA_EXCITATIO_DEFECTUS);
        redde;
    }
    s = communio_cliens_status(ca->cliens);
    si (ca->excitationes == ZEPHYRUM)
    {
        ca->excitatio_recepta = s.recepta;
        ca->hora_termini = reactor_timer_adicere(ca->reactor,
            ca->excitatio_terminus > ZEPHYRUM ? ca->excitatio_terminus
            : EXCITATIO_TERMINUS_MS, FALSUM, _excitationis_terminus,
            ca);
        ca->hora_termini_viva = ca->hora_termini != (ReactorTimerId)-I;
    }
    /* C5: posterior iterum notat - acta eius ante pulsum in servo, ergo
     * tractio post eum incepta ea videt */
    ca->excitatio_vacuae = s.tractiones_vacuae;
    si (ca->excitationes < EXCITATIO_MAXIMA)
    {
        ca->excitatio_finire[ca->excitationes]  = finire;
        ca->excitatio_sui[ca->excitationes]     = finire_sui;
        ca->excitationes++;
    }
    alioquin
    {
        finire(finire_sui, TESTA_EXCITATIO_NIHIL);
    }
    communio_cliens_moram_ponere(ca->cliens, ZEPHYRUM);
    communio_cliens_renovare(ca->cliens);
    si (!ca->hora_inspectionis_viva)
    {
        _inspectionem_armare(ca);
    }
}

vacuum
communio_applicatio_excitationis_terminum_ponere (
    CommunioApplicatio* ca,
                   i32  ms)
{
    si (ca)
    {
        ca->excitatio_terminus = ms;
    }
}
