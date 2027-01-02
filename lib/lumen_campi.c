/* lumen_campi.c - vide lumen_campi.h */

#include "lumen_campi.h"
#include "commentarius.h"
#include "focus_electio.h"
#include "lux_cellae.h"
#include "lux_memoria.h"
#include "lux_resultans.h"
#include <math.h>
#include <string.h>

/* ARCA: XL x XX x XL unitates; cellae LXXX x XL x LXXX (256000, sub
 * LUX_CELLARUM_MAXIMUM). Gressus multiplum spatii explorantium est */
#define CELLA          0.5f
#define LUCERNAE_CAVEA 0.18f     /* cavea lucernae intra hoc stat,
                                  * paries extra (0.2) */
#define SPATIUM        1.0f
#define GRESSUS        4.0f
#define DIMIDIUM       20.0f
#define INFRA          8.0f
#define SUPRA          12.0f
/* persona a medio arcae: ultra hoc arca nova petitur. Maius dimidio
 * gressus, ne in limine ultro citroque migret */
#define TOLERANTIA     3.0f
#define LOCATAE        2048u
#define SPHAERA_MINIMA 0.3f      /* res minores cellam non implent */

/* lucerna procul: hinc evanescit, illinc nulla est */
#define CONSPECTUS     90.0f
#define EVANESCIT      0.72f     /* pars conspectus */
/* crepusculum: quanto post primam ultima incipiat */
#define MORA_CREPUSCULI 0.8f
/* quantum per arcam reddat, secundum distantiam a persona */
#define REDDIT_TOTA    9.0f
#define REDDIT_NULLA   17.0f

/* arca nova: quot quadra calescat antequam videatur */
#define CALESCENTIA    VI
#define VIS_RESULTANTIS 1.0f

/* sinus altitudinis solis inter quos lucernae accenduntur */
#define SOL_ACCENDIT   0.16f
#define SOL_PLENA      (-0.04f)

nomen structura {
    constans StatuaLocata* locatae;
                      i32  numerus;
                  LuxArca  arca;
             LuxReticulum  reticulum;
                      f32  summum[III];   /* semen alterum: sub caelo */
} CampiIngressus;

nomen structura {
     LuxCellae* cellae;
    LuxParatum* paratum;
} CampiFructus;

structura LumenCampi {
                 Piscina* piscina;
                 Pictrix* pictrix;
                Opifices* opifices;
                     i32  gradus;
               LumenFons  fontes[LUMEN_CAMPI_FONTES];
                     i32  fontium;
                     f32  vires[LUMEN_CAMPI_FONTES];
            LuxResultans* machinae[II];
                     i32  praesens;         /* machina quae pingitur */
                     b32  parata;           /* praesens valet */
                     i32  calescit;         /* quadra quae alteri
                                             * restant */
                     f32  medium[II][III];  /* cuiusque arcae */
         OpificisTessera  opus;
          CampiIngressus  ingressus;
            StatuaLocata* locatae;          /* operis currentis */
                     f32  petitum[III];     /* medium arcae petitae */
                     b32  petita;           /* petitum valet */
                     b32  mutatum;          /* aliquid quod stat venit aut
                                             * abiit */
                     i32 sigillum;         /* locatarum arcae petitae */
        LumenCampiNumeri numeri;
};


/* ==================================================
 * Creatio
 * ================================================== */

LumenCampi*
lumen_campi_creare (
     Piscina* piscina,
     Pictrix* pictrix,
    Opifices* opifices)
{
    LumenCampi* l;

    si (!piscina || !pictrix || !opifices)
    {
        redde NIHIL;
    }
    l = (LumenCampi*)piscina_allocare_ordinatum(piscina,
        magnitudo(*l), VIII);
    si (!l)
    {
        redde NIHIL;
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->piscina   = piscina;
    l->pictrix   = pictrix;
    l->opifices  = opifices;
    l->locatae  = (StatuaLocata*)piscina_allocare_ordinatum(piscina,
        LOCATAE * magnitudo(StatuaLocata), VIII);
    l->machinae[ZEPHYRUM]  = lux_resultantem_creare(piscina, pictrix);
    l->machinae[I]         = lux_resultantem_creare(piscina, pictrix);
    si (!l->locatae || !l->machinae[ZEPHYRUM] || !l->machinae[I])
    {
        lumen_campi_destruere(l);
        redde NIHIL;
    }
    redde l;
}

vacuum
lumen_campi_restituere (
    LumenCampi* l)
{
    si (!l || !l->pictrix)
    {
        redde;
    }
    (vacuum)lux_resultantem_restituere(l->machinae[ZEPHYRUM]);
    (vacuum)lux_resultantem_restituere(l->machinae[I]);
    l->parata    = FALSUM;
    l->calescit  = ZEPHYRUM;
    l->petita    = FALSUM;    /* opus currens tamen metitur */
}

vacuum
lumen_campi_destruere (
    LumenCampi* l)
{
    si (!l || !l->pictrix)
    {
        redde;
    }
    si (l->opus)
    {
        (vacuum)opifices_exspectare(l->opifices, l->opus, ZEPHYRUM);
        opifices_abicere(l->opifices, l->opus);
        l->opus = ZEPHYRUM;
    }
    lux_resultantem_destruere(l->machinae[ZEPHYRUM]);
    lux_resultantem_destruere(l->machinae[I]);
    l->pictrix = NIHIL;
}

i32
lumen_campi_fontes_ponere (
             LumenCampi* l,
     constans LumenFons* fontes,
                    i32  numerus)
{
    i32 k;

    si (!l || (numerus > ZEPHYRUM && !fontes))
    {
        redde ZEPHYRUM;
    }
    l->fontium = numerus < LUMEN_CAMPI_FONTES ? numerus
        : LUMEN_CAMPI_FONTES;
    memcpy(l->fontes, fontes, l->fontium * magnitudo(*fontes));
    per (k = ZEPHYRUM; k < l->fontium; k++)
    {
        l->vires[k] = 1.0f;
    }
    redde l->fontium;
}

vacuum
lumen_campi_vim_ponere (
    LumenCampi* l,
           i32  fons,
           f32  vis)
{
    si (l && fons < l->fontium)
    {
        l->vires[fons] = vis;
    }
}

vacuum
lumen_campi_gradum_ponere (
    LumenCampi* l,
           i32  gradus)
{
    si (l)
    {
        l->gradus = gradus;
    }
}

vacuum
lumen_campi_mutatum (
    LumenCampi* l)
{
    si (l)
    {
        l->mutatum = VERUM;
    }
}

constans LumenCampiNumeri*
lumen_campi_numeri (
    constans LumenCampi* l)
{
    redde &l->numeri;
}

/* I ubi x <= a, ZEPHYRUM ubi x >= b, inter ea leniter */
interior f32
_cadere (
    f32 x,
    f32 a,
    f32 b)
{
    f32 t = (b - x) / (b - a);

    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

f32
lumen_campi_nox (
    f32 elevatio)
{
    redde _cadere(elevatio, SOL_PLENA, SOL_ACCENDIT);
}

f32
lumen_campi_fontis_nox (
    f32 nox,
    f32 mora)
{
    f32 t = nox * (1.0f + MORA_CREPUSCULI) - mora * MORA_CREPUSCULI;

    redde t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
}


/* ==================================================
 * Arca
 * ================================================== */

/* OPUS (opifices.h) */
interior vacuum*
_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans CampiIngressus* q = (constans CampiIngressus*)ingressus;
                    LuxArca  arca = q->arca;
                  LuxCellae* c;
               CampiFructus* f;

    c = lux_cellas_struere(piscina, q->locatae, q->numerus, &arca);
    si (!c && !opificis_abruptum(contextus))
    {
        /* caput in cella plena (vicus artus): de caelo intratur */
        memcpy(arca.intimum, q->summum, magnitudo(arca.intimum));
        c = lux_cellas_struere(piscina, q->locatae, q->numerus, &arca);
    }
    f = c ? (CampiFructus*)piscina_allocare_ordinatum(piscina,
        magnitudo(*f), VIII) : NIHIL;
    si (!f)
    {
        redde NIHIL;
    }
    f->cellae   = c;
    f->paratum  = lux_paratum_facere(piscina, c, &q->reticulum);
    redde f;
}

/* sphaera aliqua locatae arcam attingit? Sine sphaeris: VERUM */
interior b32
_in_arca (
    constans StatuaLocata* q,
         constans LuxArca* arca)
{
    constans Statua* s = q->statua;
                i32  nodus;
                i32  k;
                i32  j;

    si (!s || !q->sphaerae || !q->matrices)
    {
        redde s != NIHIL;
    }
    per (nodus = ZEPHYRUM; nodus < s->nodorum; nodus++)
    {
        constans StatuaRete* rete;
         StereometriaMatrix  m;
                        f32  scala;

        si (s->nodi[nodus].rete < ZEPHYRUM)
        {
            perge;
        }
        rete   = &s->retia[s->nodi[nodus].rete];
        m      = stereometria_multiplicare(q->locatio,
            q->matrices[nodus]);
        scala  = statua_amplificatio(m);
        per (k = ZEPHYRUM; k < rete->partium; k++)
        {
            constans StatuaSphaera* sph = &q->sphaerae[rete->pars_prima
                + k];
            StereometriaVector c = stereometria_punctum_transformare(m,
                stereometria_vector(sph->x, sph->y, sph->z), NIHIL);
            f32 radius = sph->radius * scala;
            f32 p[III];

            si (radius < SPHAERA_MINIMA)
            {
                perge;
            }
            p[ZEPHYRUM]  = c.x;
            p[I]         = c.y;
            p[II]        = c.z;
            per (j = ZEPHYRUM; j < III
                && p[j] + radius > arca->minimum[j]
                && p[j] - radius < arca->maximum[j]; j++)
            {
            }
            si (j == III)
            {
                redde VERUM;
            }
        }
    }
    redde FALSUM;
}

interior vacuum
_arcam_ponere (
         LuxArca* arca,
    constans f32* locus,
    constans f32* medium)
{
    i32 j;

    memset(arca, ZEPHYRUM, magnitudo(*arca));
    per (j = ZEPHYRUM; j < III; j++)
    {
        arca->minimum[j]  = medium[j] - (j == I ? INFRA : DIMIDIUM);
        arca->maximum[j]  = medium[j] + (j == I ? SUPRA : DIMIDIUM);
        arca->intimum[j]  = locus[j];
        arca->cortex[j]   = 0.1f;
    }
    arca->latus = CELLA;
}

interior i32
_sigillare (
                i32  sigillum,
    constans vacuum* datum,
     memoriae_index  mensura)
{
       constans i8* p = (constans i8*)datum;
    memoriae_index  k;

    per (k = ZEPHYRUM; k < mensura; k++)
    {
        sigillum = (sigillum ^ (i32)p[k]) * 16777619u;
    }
    redde sigillum;
}

/* quae arcam attingunt in l->locatae. Redde: sigillum eorum. Dum opus
 * currit non vocetur: illud easdem legit */
interior i32
_colligere (
              LumenCampi* l,
    constans LumenSeries* series,
                     i32  serierum,
        constans LuxArca* arca)
{
    i32 sigillum = 2166136261u;
    i32 k;
    i32 j;

    l->numeri.locatae = ZEPHYRUM;
    per (k = ZEPHYRUM; k < serierum; k++)
    {
        per (j = ZEPHYRUM; j < series[k].numerus; j++)
        {
            constans StatuaLocata* q = &series[k].locatae[j];

            si (!_in_arca(q, arca))
            {
                perge;
            }
            si (l->numeri.locatae >= LOCATAE)
            {
                l->numeri.omissae++;
                perge;
            }
            l->locatae[l->numeri.locatae++] = *q;
            sigillum = _sigillare(sigillum, &q->statua,
                magnitudo(q->statua));
            sigillum = _sigillare(sigillum, &q->locatio,
                magnitudo(q->locatio));
        }
    }
    redde sigillum;
}

interior vacuum
_petere (
              LumenCampi* l,
    constans LumenSeries* series,
                     i32  serierum,
            constans f32* locus,
            constans f32* medium)
{
    LuxArca arca;
        i32 sigillum;
        i32 j;

    _arcam_ponere(&arca, locus, medium);
    sigillum    = _colligere(l, series, serierum, &arca);
    l->mutatum  = FALSUM;
    si (   l->petita && l->sigillum == sigillum
        && memcmp(l->petitum, medium, magnitudo(l->petitum))
            == ZEPHYRUM)
    {
        redde;                /* quod mutatum est alibi stat */
    }
    memset(&l->ingressus, ZEPHYRUM, magnitudo(l->ingressus));
    l->ingressus.arca = arca;
    lux_reticulum_ponere(arca.minimum, arca.maximum, SPATIUM,
        &l->ingressus.reticulum);
    per (j = ZEPHYRUM; j < III; j++)
    {
        l->ingressus.summum[j] = medium[j];
    }
    l->ingressus.summum[I]  = arca.maximum[I] - CELLA * 0.5f;
    l->ingressus.locatae    = l->locatae;
    l->ingressus.numerus    = l->numeri.locatae;
    memcpy(l->petitum, medium, magnitudo(l->petitum));
    l->sigillum  = sigillum;
    l->petita    = VERUM;
    l->opus      = opifices_mittere(l->opifices, _opus, &l->ingressus,
        magnitudo(l->ingressus), M * M);
}

/* cellae paratae in machinam alteram eunt */
interior vacuum
_metere (
    LumenCampi* l)
{
          vacuum* exitus   = NIHIL;
         Piscina* piscina  = NIHIL;
             i32  altera   = l->praesens ^ I;

    si (   !l->opus
        || !opifices_metere(l->opifices, l->opus, &exitus, &piscina))
    {
        redde;
    }
    l->opus = ZEPHYRUM;
    l->numeri.structurae++;
    si (exitus)
    {
        constans CampiFructus* f = (constans CampiFructus*)exitus;

        l->numeri.plenarum = f->cellae->plenarum;
        si (lux_resultantis_paratum_ponere(l->machinae[altera],
            f->cellae, &l->ingressus.reticulum, f->paratum))
        {
            memcpy(l->medium[altera], l->petitum,
                magnitudo(l->petitum));
            l->calescit = CALESCENTIA;
        }
    }
    si (l->calescit == ZEPHYRUM)
    {
        l->numeri.deficientes++;
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
}

/* medium arcae, gressibus integris, personae proximum */
interior vacuum
_medium (
    constans f32* locus,
             f32* medium)
{
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        medium[j] = GRESSUS * (f32)floor((f64)(locus[j] / GRESSUS)
            + 0.5);
    }
}

interior b32
_longe (
    constans f32* locus,
    constans f32* medium)
{
    i32 j;

    per (j = ZEPHYRUM; j < III; j++)
    {
        si ((f32)fabs((f64)(locus[j] - medium[j])) > TOLERANTIA)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior vacuum
_arcam_curare (
              LumenCampi* l,
    constans LumenSeries* series,
                     i32  serierum,
            constans f32* locus)
{
    CommentariiLinea* notae = pictrix_commentarii_linea(l->pictrix);
                 f32  medium[III];

    commentarius_incipere(notae, "lumen campi: cellas ponere");
    _metere(l);
    commentarius_finire(notae);
    /* arca altera struitur aut calescit: exspecta */
    si (l->opus || l->calescit > ZEPHYRUM)
    {
        redde;
    }
    si (l->petita && !_longe(locus, l->petitum))
    {
        si (!l->mutatum)
        {
            redde;
        }
        memcpy(medium, l->petitum, magnitudo(medium));
    }
    alioquin
    {
        _medium(locus, medium);
    }
    commentarius_incipere(notae, "lumen campi: arcam petere");
    _petere(l, series, serierum, locus, medium);
    commentarius_finire(notae);
}


/* ==================================================
 * Quadrum
 * ================================================== */

interior f32
_via (
    constans f32* a,
    constans f32* b)
{
    f32 x = a[ZEPHYRUM] - b[ZEPHYRUM];
    f32 y = a[I] - b[I];
    f32 z = a[II] - b[II];

    redde (f32)sqrt((f64)(x * x + y * y + z * z));
}

/* CONSPECTUS: ubi primus qui iam non capitur stat, aut ante. Cum
 * distantiis leniter mutatur; ergo quisque iam nullus est cum
 * excluditur. Fontes qui non ardent quoque numerantur, ne accensio
 * unius ceteros moveat */
interior f32
_conspectus (
    constans f32* viae,
             i32  numerus)
{
    f32 proximae[STATUA_PICTRIX_FOCI_MAXIMI + I];
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 j;

        si (   viae[k] >= CONSPECTUS || (n > STATUA_PICTRIX_FOCI_MAXIMI
            && viae[k] >= proximae[STATUA_PICTRIX_FOCI_MAXIMI]))
        {
            perge;
        }
        j  = n > STATUA_PICTRIX_FOCI_MAXIMI ? STATUA_PICTRIX_FOCI_MAXIMI
            : n++;
        per (; j > ZEPHYRUM && proximae[j - I] > viae[k]; j--)
        {
            proximae[j] = proximae[j - I];
        }
        proximae[j] = viae[k];
    }
    redde n > STATUA_PICTRIX_FOCI_MAXIMI
        ? proximae[STATUA_PICTRIX_FOCI_MAXIMI] : CONSPECTUS;
}

/* fontes in focos, ordine fixo. @viae: distantia cuiusque a persona */
interior i32
_accendere (
      constans LumenCampi* l,
             constans f32* locus,
                      f32  nox,
                      f64  tempus,
       StatuaPictrixFocus* foci,
                      f32* viae)
{
    f32 omnes[LUMEN_CAMPI_FONTES];
    f32 conspectus;
    i32 n = ZEPHYRUM;
    i32 k;
    i32 j;

    per (k = ZEPHYRUM; k < l->fontium; k++)
    {
        omnes[k] = _via(l->fontes[k].locus, locus);
    }
    conspectus = _conspectus(omnes, l->fontium);

    per (k = ZEPHYRUM; k < l->fontium; k++)
    {
        constans LumenFons* q    = &l->fontes[k];
                       f32  via  = omnes[k];
                       f32  vis = l->vires[k]
                           * lumen_campi_fontis_nox(nox, q->mora)
                           * _cadere(via, conspectus * EVANESCIT,
                               conspectus);
        StatuaPictrixFocus* f   = &foci[n];

        si (!(vis > 0.0f) || n >= STATUA_PICTRIX_FOCI_MAXIMI)
        {
            perge;
        }
        memset(f, ZEPHYRUM, magnitudo(*f));
        per (j = ZEPHYRUM; j < III; j++)
        {
            f->locus[j]  = q->locus[j];
            f->lux[j]    = q->lux[j] * vis;
        }
        f->radius         = q->radius;
        f->semidiametrum  = q->semidiametrum;
        focus_micare(f, q->genus, k * 97u + 11u, tempus);
        si (!q->mobilis)
        {
            memcpy(f->locus, q->locus, magnitudo(f->locus));
        }
        viae[n] = via;
        n++;
    }
    redde n;
}

interior vacuum
_reddere (
           LumenCampi* l,
         constans f32* viae,
     StatuaPictrixLux* lux)
{
    LuxPetitio petitio;
    LuxColores colores;
           i32 altera  = l->praesens ^ I;
           i32 n       = ZEPHYRUM;
           i32 k;
           i32 j;

    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(&colores, ZEPHYRUM, magnitudo(colores));
    per (k = ZEPHYRUM; k < lux->foci_numerus; k++)
    {
        f32 vis = _cadere(viae[k], REDDIT_TOTA, REDDIT_NULLA);

        si (!(vis > 0.0f))
        {
            perge;
        }
        memcpy(petitio.foci[n].locus, lux->foci[k].locus,
            magnitudo(petitio.foci[n].locus));
        petitio.foci[n].radius = lux->foci[k].radius;
        per (j = ZEPHYRUM; j < III; j++)
        {
            colores.foci[n][j] = lux->foci[k].lux[j] * vis;
        }
        n++;
    }
    petitio.focorum      = n;
    petitio.ad_solem[I]  = 1.0f;    /* sol et caelum nulla: ea scaena
                                     * ipsa iam habet */
    si (l->calescit > ZEPHYRUM)
    {
        si (!lux_resultantem_currere(l->machinae[altera], &petitio,
            &colores))
        {
            l->calescit = ZEPHYRUM;
        }
        alioquin si (--l->calescit == ZEPHYRUM)
        {
            l->praesens  = altera;
            l->parata    = VERUM;
            /* haec iam hoc quadro cucurrit */
            lux_resultantem_tradere(l->machinae[l->praesens],
                VIS_RESULTANTIS, lux);
            redde;
        }
    }
    /* nulla lucerna prope: nihil redditur, nihil solvitur */
    si (l->parata && n > ZEPHYRUM)
    {
        l->parata = lux_resultantem_currere(l->machinae[l->praesens],
            &petitio, &colores);
        si (l->parata)
        {
            lux_resultantem_tradere(l->machinae[l->praesens],
                VIS_RESULTANTIS, lux);
        }
    }
}

b32
lumen_campi_accendere (
              LumenCampi* l,
    constans LumenSeries* series,
                     i32  serierum,
            constans f32* locus,
                     f32  nox,
                     f64  tempus,
        StatuaPictrixLux* lux)
{
    f32 viae[STATUA_PICTRIX_FOCI_MAXIMI];
    b32 prope = FALSUM;
    i32 k;

    si (   !l || !l->pictrix || !locus || !lux
        || l->gradus == LUMEN_CAMPI_NULLUM)
    {
        redde FALSUM;
    }
    lux->foci_numerus = nox > 0.0f ? _accendere(l, locus, nox, tempus,
        lux->foci, viae) : ZEPHYRUM;
    l->numeri.foci = lux->foci_numerus;
    si (lux->foci_numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    lux->foci_densi = VERUM;
    lux->foci_prope = LUCERNAE_CAVEA;
    si (l->gradus < LUMEN_CAMPI_RESULTANS)
    {
        redde VERUM;
    }
    /* arca ante paratur quam lucerna prima aliquid in ea reddat */
    per (k = ZEPHYRUM; k < lux->foci_numerus; k++)
    {
        prope = prope || viae[k] < REDDIT_NULLA + DIMIDIUM;
    }
    si (prope && (series || serierum == ZEPHYRUM))
    {
        _arcam_curare(l, series, serierum, locus);
        _reddere(l, viae, lux);
    }
    redde VERUM;
}

vacuum
lumen_campi_statuam_dimittere (
         LumenCampi* l,
    constans Statua* statua)
{
    i32 k;

    si (!l || !l->opus)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < l->ingressus.numerus; k++)
    {
        si (l->locatae[k].statua == statua)
        {
            (vacuum)opifices_exspectare(l->opifices, l->opus, ZEPHYRUM);
            redde;
        }
    }
}

vacuum
lumen_campi_exspectare (
    LumenCampi* l)
{
    si (l && l->opus)
    {
        (vacuum)opifices_exspectare(l->opifices, l->opus, ZEPHYRUM);
    }
}
