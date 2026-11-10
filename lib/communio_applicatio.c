/* communio_applicatio.c - latus applicationis communionis
 * (communio-applicatio-plan T1; ex lib/pictor_communio.c extractum) */

#include "communio_applicatio.h"
#include "json.h"
#include "filum.h"

#include <stdio.h>
#include <string.h>

#define BASIS_MAXIMA        CCLVI
#define VIA_MAXIMA          CCCXX
#define TESSERA_MAXIMA      XLIV
#define TEMPUS_INDICIS      ((i32)XXX * (i32)M)
#define CLAVIS_APPARATUUM   "communio/apparatus"
#define INDEX_MORA_MS       ((i32)M)
#define INDEX_CONATUS       V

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
    communio_cliens_renovare(ca->cliens);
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
        redde communio_cliens_status(ca->cliens);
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
    ca->clausa = VERUM;
    memset(ca->epistula_missa, ZEPHYRUM, magnitudo(ca->epistula_missa));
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
