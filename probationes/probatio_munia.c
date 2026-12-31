/* probatio_munia.c - munia locorum: sedes, partes, copiae, mandata, et
 * quid fiat cum locus exstinguitur aut res foris non venit */
#include "latina.h"
#include "piscina.h"
#include "credo.h"
#include "munia.h"
#include <string.h>

#define U          MUNIA_UNITAS
#define SEDES      V
#define DOMUS      XII

interior vacuum
_formas_implere (
    MuniaForma* formae)
{
    s32 k;

    per (k = ZEPHYRUM; k < MUNIA_PARTIUM; k++)
    {
        formae[k].semi         = XXXII;
        formae[k].profunditas  = XL;
        formae[k].altitudo     = U;
    }
}

/* sedes 0: area; I prope aream sed angusta; II prope; III procul; IV
 * prope sed sine profunditate */
interior vacuum
_vicum_implere (
    MuniaSedes* s)
{
    s32 k;

    memset(s, ZEPHYRUM, SEDES * magnitudo(*s));
    per (k = ZEPHYRUM; k < SEDES; k++)
    {
        s[k].genus               = k == ZEPHYRUM ? MUNIA_SEDES_LIBERA
            : MUNIA_SEDES_PARIES;
        s[k].x = k * X * U;
        s[k].d_z = MUNIA_DIRECTIO;
        s[k].longitudo = k == I ? II * U : VIII * U;
        s[k].profunditas = k == IV ? XVI : U;
        s[k].altitudo = VI * U;
        s[k].ianua[ZEPHYRUM] = k == ZEPHYRUM || k == I ? 0 : 200;
        s[k].ianua[I] = k == ZEPHYRUM || k == I ? 0 : 296;
        s[k].distantiae[MUNIA_AB_AREA] = (k == III ? 50 : k) * U;
        s[k].distantiae[MUNIA_AB_AQUA] = (k == III ? 50 : k) * U;
    }
}

interior Munia*
_munia (
       Piscina* piscina,
    MuniaSedes* sedes,
    MuniaForma* formae,
           s32  putei,
           s32  fabri,
           s32  cauponae)
{
    MuniaPetitio p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    _vicum_implere(sedes);
    _formas_implere(formae);
    p.semen                   = VII;
    p.sedium                  = SEDES;
    p.sedes                   = sedes;
    p.formae                  = formae;
    p.copia[MUNIA_PUTEUS]     = putei;
    p.copia[MUNIA_PISTRINUM]  = I;
    p.copia[MUNIA_FERRARIA]   = fabri;
    p.copia[MUNIA_TABERNA]    = cauponae;
    p.domuum                  = DOMUS;
    redde munia_struere(piscina, &p);
}

interior vacuum
_sectio_argumenta (
    CredoContextus* c)
{
       Piscina* piscina = piscina_generare_dynamicum("munia", I << XVI);
    MuniaPetitio p;

    (vacuum)c;
    memset(&p, ZEPHYRUM, magnitudo(p));
    CREDO_NIHIL(munia_struere(NIHIL, &p));
    CREDO_NIHIL(munia_struere(piscina, NIHIL));
    CREDO_NIHIL(munia_struere(piscina, &p));
    CREDO_NIHIL(munia_descriptio(-I));
    CREDO_NIHIL(munia_descriptio(MUNIA_GENERUM));
    CREDO_AEQUALIS_S32(munia_accendere(NIHIL, ZEPHYRUM, VERUM),
        ZEPHYRUM);
    CREDO_AEQUALIS_S32(munia_aliunde(NIHIL, ZEPHYRUM, VERUM), ZEPHYRUM);
    CREDO_FALSUM(munia_pars_apparet(NIHIL, NIHIL));
    CREDO_FALSUM(munia_mandatum_instat(NIHIL, NIHIL, ZEPHYRUM, I));
    piscina_destruere(piscina);
}

/* data ipsa sana: indices intra fines, pars prior ante posteriorem */
interior vacuum
_sectio_descriptiones (
    CredoContextus* c)
{
    s32 mala = ZEPHYRUM;
    s32 g;
    s32 k;

    (vacuum)c;
    per (g = ZEPHYRUM; g < MUNIA_GENERUM; g++)
    {
        constans MuniaDescriptio* e = munia_descriptio(g);

        per (k = ZEPHYRUM; k < e->partium; k++)
        {
            constans MuniaPars* p = &e->partes[k];

            mala += p->genus < ZEPHYRUM || p->genus >= MUNIA_PARTIUM;
            mala += p->ad >= e->partium || p->ad == k;
            mala += p->locatio == MUNIA_LOCATIO_PARIES && p->ad >= k;
            mala += p->locatio == MUNIA_LOCATIO_HAERET && p->ad
                < ZEPHYRUM;
        }
        per (k = ZEPHYRUM; k < e->operum; k++)
        {
            mala += e->opera[k].pars < ZEPHYRUM || e->opera[k].pars
                >= e->partium;
        }
        per (k = ZEPHYRUM; k < e->legum; k++)
        {
            mala += e->leges[k].finis <= ZEPHYRUM;
        }
        CREDO_VERUM(e->dantur > ZEPHYRUM);
    }
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
}

interior vacuum
_sectio_sedes (
    CredoContextus* c)
{
       Piscina* piscina = piscina_generare_dynamicum("munia", I << XVI);
    MuniaSedes  sedes[SEDES];
    MuniaForma  formae[MUNIA_PARTIUM];
         Munia* m = _munia(piscina, sedes, formae, I, ZEPHYRUM,
             ZEPHYRUM);
    constans MuniaLocus* l;
                    s32  mala = ZEPHYRUM;
                    s32  k;
                    s32  i;

    (vacuum)c;
    CREDO_NON_NIHIL(m);
    CREDO_AEQUALIS_S32(m->locorum, II);
    CREDO_AEQUALIS_S32(m->loci[ZEPHYRUM].genus, MUNIA_PUTEUS);
    CREDO_AEQUALIS_S32(m->loci[ZEPHYRUM].sedes, ZEPHYRUM);
    l = &m->loci[I];
    /* angusta et sine profunditate recusantur, longinqua cedit */
    CREDO_AEQUALIS_S32(l->sedes, II);
    CREDO_AEQUALIS_S32(l->partium, IX);
    CREDO_AEQUALIS_S32(l->stationum, III);
    /* quae ad parietem stant nec se nec ianuam tangunt */
    per (k = ZEPHYRUM; k < l->partium; k++)
    {
        constans MuniaPositura* p = &l->partes[k];

        si (   munia_descriptio(l->genus)->partes[p->index].locatio
            != MUNIA_LOCATIO_PARIES)
        {
            perge;
        }
        mala += p->t - p->semi < ZEPHYRUM || p->t + p->semi
            > sedes[II].longitudo;
        mala += p->t + p->semi > sedes[II].ianua[ZEPHYRUM] && p->t
            - p->semi < sedes[II].ianua[I];
        per (i = ZEPHYRUM; i < k; i++)
        {
            s32 d = p->t - l->partes[i].t;

            mala += munia_descriptio(l->genus)->partes[
                l->partes[i].index].locatio == MUNIA_LOCATIO_PARIES
                && (d < ZEPHYRUM ? -d : d) < p->semi
                    + l->partes[i].semi;
        }
        CREDO_VERUM(p->vis > ZEPHYRUM && p->vis <= MUNIA_VIS);
    }
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
    /* qui coquit parietem spectat, qui vendit viam */
    CREDO_AEQUALIS_S32(l->stationes[ZEPHYRUM].d_z, -MUNIA_DIRECTIO);
    CREDO_AEQUALIS_S32(l->stationes[I].d_z, MUNIA_DIRECTIO);
    CREDO_VERUM(l->stationes[ZEPHYRUM].z > ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_copiae (
    CredoContextus* c)
{
       Piscina* piscina = piscina_generare_dynamicum("munia", I << XVI);
    MuniaSedes  sedes[SEDES];
    MuniaForma  formae[MUNIA_PARTIUM];
    /* puteus non petitur: pistrinum eum poscit */
         Munia* m = _munia(piscina, sedes, formae, ZEPHYRUM, ZEPHYRUM,
             ZEPHYRUM);
           s32 k;

    (vacuum)c;
    CREDO_AEQUALIS_S32(m->locorum, II);
    CREDO_AEQUALIS_S32(m->loci[I].genus, MUNIA_PUTEUS);
    CREDO_VERUM(m->loci[I].additus);
    CREDO_FALSUM(m->loci[ZEPHYRUM].additus);
    CREDO_VERUM(m->loci[ZEPHYRUM].viget);
    CREDO_VERUM(m->loci[I].viget);
    /* farina et ligna foris veniunt, aqua a puteo */
    CREDO_VERUM(m->aliunde[MUNIA_RES_FARINA]);
    CREDO_VERUM(m->aliunde[MUNIA_RES_LIGNA]);
    CREDO_FALSUM(m->aliunde[MUNIA_RES_AQUA]);
    CREDO_AEQUALIS_S32(m->nexuum, VIII);
    per (k = ZEPHYRUM; k < m->nexuum; k++)
    {
        CREDO_VERUM(m->nexus[k].fluit);
        si (m->nexus[k].res == MUNIA_RES_AQUA)
        {
            CREDO_AEQUALIS_S32(m->nexus[k].a, I);
        }
    }
    piscina_destruere(piscina);
}

interior vacuum
_sectio_exstinctio (
    CredoContextus* c)
{
       Piscina* piscina = piscina_generare_dynamicum("munia", I << XVI);
    MuniaSedes  sedes[SEDES];
    MuniaForma  formae[MUNIA_PARTIUM];
         Munia* m = _munia(piscina, sedes, formae, I,
             ZEPHYRUM, ZEPHYRUM);
    constans MuniaLocus* l      = &m->loci[I];
                    s32  panes  = -I;
                    s32  k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < l->partium; k++)
    {
        si (l->partes[k].genus == MUNIA_PARS_PANES)
        {
            panes = k;
        }
    }
    CREDO_VERUM(panes >= ZEPHYRUM);
    CREDO_VERUM(munia_pars_apparet(l, &l->partes[panes]));
    /* mola quieta: nullus panis; puteus manet */
    CREDO_AEQUALIS_S32(munia_aliunde(m, MUNIA_RES_FARINA, FALSUM), I);
    CREDO_FALSUM(l->viget);
    CREDO_VERUM(l->accensus);
    CREDO_VERUM(m->loci[ZEPHYRUM].viget);
    CREDO_FALSUM(munia_pars_apparet(l, &l->partes[panes]));
    CREDO_VERUM(munia_pars_apparet(l, &l->partes[ZEPHYRUM]));
    per (k = ZEPHYRUM; k < m->mandatorum; k++)
    {
        si (   m->mandata[k].res == MUNIA_RES_PANIS
            || m->mandata[k].res == MUNIA_RES_FARINA)
        {
            CREDO_FALSUM(munia_mandatum_instat(m, &m->mandata[k],
                ZEPHYRUM, 1440));
        }
    }
    CREDO_AEQUALIS_S32(munia_aliunde(m, MUNIA_RES_FARINA, VERUM), I);
    CREDO_VERUM(l->viget);
    /* puteus clausus pistrinum quoque claudit */
    CREDO_AEQUALIS_S32(munia_accendere(m, ZEPHYRUM, FALSUM), II);
    CREDO_FALSUM(l->viget);
    CREDO_AEQUALIS_S32(munia_accendere(m, ZEPHYRUM, VERUM), II);
    CREDO_VERUM(l->viget);
    CREDO_AEQUALIS_S32(munia_accendere(m, ZEPHYRUM, VERUM), ZEPHYRUM);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_mandata (
    CredoContextus* c)
{
       Piscina* piscina = piscina_generare_dynamicum("munia", I << XVI);
    MuniaSedes  sedes[SEDES];
    MuniaForma  formae[MUNIA_PARTIUM];
         Munia* m      = _munia(piscina, sedes, formae, I, ZEPHYRUM,
             ZEPHYRUM);
           s32 aquae  = ZEPHYRUM;
           s32 panes  = ZEPHYRUM;
           s32 mala   = ZEPHYRUM;
           s32 k;

    (vacuum)c;
    per (k = ZEPHYRUM; k < m->mandatorum; k++)
    {
        constans MuniaMandatum* e = &m->mandata[k];

        aquae  += e->domus >= ZEPHYRUM && e->res == MUNIA_RES_AQUA;
        panes  += e->domus >= ZEPHYRUM && e->res == MUNIA_RES_PANIS;
        mala   += e->a >= m->locorum || e->ad >= m->locorum;
        mala   += (e->a >= ZEPHYRUM) != (e->a_statio >= ZEPHYRUM);
        mala   += e->a_statio >= ZEPHYRUM && e->a_statio
            >= m->loci[e->a].stationum;
        mala   += e->domus >= DOMUS || e->hora < ZEPHYRUM || e->hora
            >= 1440;
        mala += !munia_mandatum_instat(m, e, ZEPHYRUM, 1440);
        mala += !munia_mandatum_instat(m, e, e->hora, e->hora + I);
    }
    CREDO_AEQUALIS_S32(aquae, DOMUS);
    CREDO_AEQUALIS_S32(panes, DOMUS);
    CREDO_AEQUALIS_S32(m->mandatorum, II * DOMUS + III);
    CREDO_AEQUALIS_S32(mala, ZEPHYRUM);
    piscina_destruere(piscina);
}

/* faber a foro procul; ferrum si deest, ipse solus quiescit */
interior vacuum
_sectio_ferraria (
    CredoContextus* c)
{
       Piscina* piscina = piscina_generare_dynamicum("munia", I << XVI);
    MuniaSedes  sedes[SEDES];
    MuniaForma  formae[MUNIA_PARTIUM];
         Munia* m         = _munia(piscina, sedes, formae, I, I,
             ZEPHYRUM);
           s32 petentes  = ZEPHYRUM;
           s32 k;

    (vacuum)c;
    CREDO_AEQUALIS_S32(m->locorum, III);
    CREDO_AEQUALIS_S32(m->loci[II].genus, MUNIA_FERRARIA);
    CREDO_AEQUALIS_S32(m->loci[II].sedes, III);
    CREDO_VERUM(m->loci[II].viget);
    CREDO_VERUM(m->aliunde[MUNIA_RES_FERRUM]);
    CREDO_FALSUM(m->aliunde[MUNIA_RES_FERRAMENTA]);
    per (k = ZEPHYRUM; k < m->mandatorum; k++)
    {
        petentes += m->mandata[k].res == MUNIA_RES_FERRAMENTA;
    }
    /* quinta quaeque domus cotidie */
    CREDO_AEQUALIS_S32(petentes, (DOMUS + IV) / V);
    CREDO_AEQUALIS_S32(munia_aliunde(m, MUNIA_RES_FERRUM, FALSUM), I);
    CREDO_FALSUM(m->loci[II].viget);
    CREDO_VERUM(m->loci[I].viget);
    CREDO_AEQUALIS_S32(munia_aliunde(m, MUNIA_RES_FERRUM, VERUM), I);
    CREDO_VERUM(m->loci[II].viget);
    piscina_destruere(piscina);
}

/* sedentes alter alterum trans mensulam spectant; panis pistrini ad
 * tabernam it, et sine pane taberna quiescit */
interior vacuum
_sectio_taberna (
    CredoContextus* c)
{
       Piscina* piscina = piscina_generare_dynamicum("munia", I << XVI);
    MuniaSedes  sedes[SEDES];
    MuniaForma  formae[MUNIA_PARTIUM];
         Munia* m = _munia(piscina, sedes, formae, I, ZEPHYRUM, I);
    constans MuniaLocus* l = &m->loci[II];
                    s32  a = -I;
                    s32  b = -I;
                    s32  k;

    (vacuum)c;
    CREDO_AEQUALIS_S32(m->locorum, III);
    CREDO_AEQUALIS_S32(l->genus, MUNIA_TABERNA);
    CREDO_VERUM(l->viget);
    per (k = ZEPHYRUM; k < l->stationum; k++)
    {
        si (l->stationes[k].actio == MUNIA_ACTIO_SEDET)
        {
            b = a < ZEPHYRUM || b >= ZEPHYRUM ? b : k;
            a = a < ZEPHYRUM ? k : a;
        }
    }
    CREDO_VERUM(a >= ZEPHYRUM && b >= ZEPHYRUM);
    si (a >= ZEPHYRUM && b >= ZEPHYRUM)
    {
        constans MuniaStatio* p = &l->stationes[a];
        constans MuniaStatio* q = &l->stationes[b];

        CREDO_VERUM(p->d_x * (q->x - p->x) + p->d_z * (q->z - p->z)
            > ZEPHYRUM);
        CREDO_VERUM(q->d_x * (p->x - q->x) + q->d_z * (p->z - q->z)
            > ZEPHYRUM);
    }
    per (k = ZEPHYRUM; k < m->mandatorum; k++)
    {
        si (m->mandata[k].res == MUNIA_RES_CENA)
        {
            CREDO_AEQUALIS_S32(m->mandata[k].a, II);
            CREDO_AEQUALIS_S32(l->stationes[m->mandata[k].a_statio]
                .actio, MUNIA_ACTIO_SEDET);
        }
    }
    CREDO_VERUM(munia_accendere(m, I, FALSUM) > ZEPHYRUM);
    CREDO_FALSUM(l->viget);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_idem_semen (
    CredoContextus* c)
{
       Piscina* piscina = piscina_generare_dynamicum("munia", I << XVI);
    MuniaSedes  sedes[SEDES];
    MuniaForma  formae[MUNIA_PARTIUM];
         Munia* a = _munia(piscina, sedes, formae, I, ZEPHYRUM,
             ZEPHYRUM);
         Munia* b = _munia(piscina, sedes, formae, I, ZEPHYRUM,
             ZEPHYRUM);

    (vacuum)c;
    CREDO_AEQUALIS_S32(a->locorum, b->locorum);
    CREDO_VERUM(memcmp(a->loci, b->loci, (memoriae_index)a->locorum
        * magnitudo(MuniaLocus)) == ZEPHYRUM);
    CREDO_AEQUALIS_S32(a->mandatorum, b->mandatorum);
    CREDO_VERUM(memcmp(a->mandata, b->mandata, (memoriae_index)
        a->mandatorum * magnitudo(MuniaMandatum)) == ZEPHYRUM);
    piscina_destruere(piscina);
}

/* horae: quis quando ardeat */
interior vacuum
_sectio_horae (
    CredoContextus* c)
{
    MuniaLocus l;
           s32 mane    = ZEPHYRUM;
           s32 vesper  = ZEPHYRUM;
           s32 nox     = ZEPHYRUM;
           s32 saltus  = ZEPHYRUM;
           i32 k;
           s32 h;

    (vacuum)c;
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.viget = VERUM;
    l.genus = MUNIA_PISTRINUM;
    CREDO_AEQUALIS_S32 (munia_ignis(&l, 5 * 60), MUNIA_VIS);
    CREDO_AEQUALIS_S32 (munia_ignis(&l, 15 * 60), ZEPHYRUM);
    CREDO_AEQUALIS_S32 (munia_ignis(&l, 29 * 60), MUNIA_VIS);
    l.viget = FALSUM;
    CREDO_AEQUALIS_S32 (munia_ignis(&l, 5 * 60), ZEPHYRUM);
    l.viget = VERUM;
    l.genus = MUNIA_FERRARIA;
    CREDO_AEQUALIS_S32 (munia_ignis(&l, 10 * 60), MUNIA_VIS);
    CREDO_AEQUALIS_S32 (munia_ignis(&l, 21 * 60), ZEPHYRUM);
    CREDO_VERUM (munia_laborat(MUNIA_FERRARIA, 10 * 60));
    CREDO_FALSUM (munia_laborat(MUNIA_FERRARIA, 13 * 60));
    l.genus = MUNIA_PUTEUS;
    CREDO_AEQUALIS_S32 (munia_ignis(&l, 10 * 60), ZEPHYRUM);
    CREDO_FALSUM (munia_ignem_habet(MUNIA_CHORS));
    CREDO_FALSUM (munia_ignem_habet(MUNIA_GENERUM));
    CREDO_FALSUM (munia_laborat(-I, ZEPHYRUM));
    per (k = ZEPHYRUM; k < C; k++)
    {
        s32 prior = munia_focus(k, -I);

        mane    += munia_focus(k, 9 * 60) > ZEPHYRUM;
        vesper  += munia_focus(k, 19 * 60) > ZEPHYRUM;
        nox     += munia_focus(k, 2 * 60) > ZEPHYRUM;
        per (h = ZEPHYRUM; h < 1440; h++)
        {
            s32 vis = munia_focus(k, h);

            saltus += vis < ZEPHYRUM || vis > MUNIA_VIS
                || vis - prior > 60 || prior - vis > 60;
            prior = vis;
        }
    }
    CREDO_AEQUALIS_S32 (mane, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (nox, ZEPHYRUM);
    CREDO_AEQUALIS_S32 (vesper, C);
    /* numquam subito */
    CREDO_AEQUALIS_S32 (saltus, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "horae", _sectio_horae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "argumenta", _sectio_argumenta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "descriptiones", _sectio_descriptiones, NIHIL, NIHIL, NIHIL,
        NIHIL },
    { "sedes", _sectio_sedes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "copiae", _sectio_copiae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "exstinctio", _sectio_exstinctio, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mandata", _sectio_mandata, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ferraria", _sectio_ferraria, NIHIL, NIHIL, NIHIL, NIHIL },
    { "taberna", _sectio_taberna, NIHIL, NIHIL, NIHIL, NIHIL },
    { "idem_semen", _sectio_idem_semen, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("munia", SECTIONES);
}
