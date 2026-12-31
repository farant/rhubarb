/* conclave_lumen.c - vide conclave_lumen.h */

#include "conclave_lumen.h"
#include "focus_electio.h"
#include "lux_cellae.h"
#include "lux_memoria.h"
#include "lux_resultans.h"
#include <string.h>

#define UNITAS     ((f32)CONCLAVE_UNITAS)
#define CELLA      0.2f
#define SPATIUM    0.5f
/* loci memoriae pro focis alienis (fax lusoris) */
#define ALIENI     II
/* sol per angulum hunc (cosinus) motus: memoria renovatur */
#define SOL_IDEM   0.9994f

nomen structura {
    StatuaLocata locatae[CONCLAVE_LUMINIS_LOCATAE];
             i32 numerus;
         LuxArca arca;
    LuxReticulum reticulum;
      LuxPetitio petitio;
             b32 memoria;
} LumenIngressus;

nomen structura {
     LuxCellae* cellae;
    LuxMemoria* memoria;    /* NIHIL: via cascadarum */
           f32* numeri;
} LumenFructus;

structura ConclaveLumen {
           Pictrix* pictrix;
          Opifices* opifices;
           Piscina* propria;      /* machina et opifices nostri */
          Opifices* nostri;
      LuxResultans* machina;
    LumenIngressus  petita;
               s32  via_petita;
   OpificisTessera  opus;
    LumenIngressus  posita;       /* cuius lux nunc valet */
      LumenFructus  fructus;
           Piscina* piscina;      /* fructus */
               s32  via;
               i32  fixorum;      /* foci conclavis in memoria */
               f32  alieni[ALIENI][III];
};

/* luces conclavis quae flammae sunt, ordine suo; fenestrae absunt:
 * caelum per radios ipsum intrat */
interior s32
_lux_foci (
              constans Conclave* c,
    constans StatuaPictrixFocus* f)
{
    s32 j;

    per (j = ZEPHYRUM; j < c->lucum; j++)
    {
        constans ConclaveLux* q = &c->luces[j];

        si (   f->locus[ZEPHYRUM] == (f32)q->x / UNITAS
            && f->locus[I]        == (f32)q->y / UNITAS
            && f->locus[II]       == (f32)q->z / UNITAS)
        {
            redde j;
        }
    }
    redde -I;
}

/* index foci in memoria; -I: fenestra */
interior s32
_index_memoriae (
    constans Conclave* c,
                  s32  lux)
{
    s32 n = ZEPHYRUM;
    s32 j;

    per (j = ZEPHYRUM; j < lux; j++)
    {
        n += c->luces[j].genus != CONCLAVE_LUX_FENESTRAE ? I : ZEPHYRUM;
    }
    redde c->luces[lux].genus == CONCLAVE_LUX_FENESTRAE ? -I : n;
}

/* OPUS (opifices.h): functio pura ingressus sui; statuae leguntur solum
 */
interior vacuum*
_opus (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans LumenIngressus* q = (constans LumenIngressus*)ingressus;
               LumenFructus* f = (LumenFructus*)
                   piscina_allocare_ordinatum(piscina, magnitudo(*f),
                       VIII);

    si (!f)
    {
        redde NIHIL;
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
    f->cellae = lux_cellas_struere(piscina, q->locatae, q->numerus,
        &q->arca);
    si (!f->cellae || opificis_abruptum(contextus))
    {
        redde NIHIL;
    }
    si (q->memoria)
    {
        f->memoria = lux_memoriam_creare(piscina, f->cellae,
            &q->reticulum, &q->petitio);
        f->numeri = f->memoria ? (f32*)piscina_allocare_ordinatum(
            piscina, lux_memoriae_explorantes(f->memoria)
                * LUX_MEMORIAE_NUMERI * magnitudo(f32), VIII) : NIHIL;
        si (!f->numeri)
        {
            redde NIHIL;
        }
    }
    redde f;
}

ConclaveLumen*
conclave_lumen_creare (
    Piscina* piscina,
    Pictrix* pictrix,
   Opifices* opifices)
{
    ConclaveLumen* l;

    si (!piscina || !pictrix)
    {
        redde NIHIL;
    }
    l = (ConclaveLumen*)piscina_allocare_ordinatum(piscina,
        magnitudo(*l), VIII);
    si (!l)
    {
        redde NIHIL;
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->pictrix  = pictrix;
    l->propria  = piscina_generare_dynamicum("conclave lumen",
        LXIV * M);
    si (!l->propria)
    {
        redde NIHIL;
    }
    l->nostri    = opifices ? NIHIL : opifices_creare(ZEPHYRUM,
        l->propria);
    l->opifices  = opifices ? opifices : l->nostri;
    l->machina   = lux_resultantem_creare(l->propria, pictrix);
    si (!l->opifices || !l->machina)
    {
        conclave_lumen_destruere(l);
        redde NIHIL;
    }
    redde l;
}

interior vacuum
_fructum_deponere (
    ConclaveLumen* l)
{
    si (l->piscina)
    {
        piscina_destruere(l->piscina);
    }
    l->piscina  = NIHIL;
    l->via      = CONCLAVE_LUMEN_NULLUM;
    memset(&l->fructus, ZEPHYRUM, magnitudo(l->fructus));
}

vacuum
conclave_lumen_destruere (
    ConclaveLumen* l)
{
    si (!l || !l->propria)
    {
        redde;
    }
    si (l->opus)
    {
        (vacuum)opifices_exspectare(l->opifices, l->opus, ZEPHYRUM);
        opifices_abicere(l->opifices, l->opus);
        l->opus = ZEPHYRUM;
    }
    _fructum_deponere(l);
    lux_resultantem_destruere(l->machina);
    opifices_destruere(l->nostri);
    piscina_destruere(l->propria);
    l->propria = NIHIL;
}

b32
conclave_lumen_solvere (
    ConclaveLumen* l)
{
    si (!l)
    {
        redde VERUM;
    }
    si (l->opus)
    {
        si (   opifices_status(l->opifices, l->opus) == OPIFICIS_LABORAT
            || opifices_status(l->opifices, l->opus)
                == OPIFICIS_EXSPECTAT)
        {
            redde FALSUM;
        }
        opifices_abicere(l->opifices, l->opus);
        l->opus = ZEPHYRUM;
    }
    _fructum_deponere(l);
    redde VERUM;
}

/* arca, reticulum et foci ex consilio */
interior vacuum
_ingressum_implere (
     constans Conclave* c,
    StereometriaVector  ad_lucem,
        LumenIngressus* q)
{
    StereometriaVector sol = stereometria_normalizare(ad_lucem);
                   f32 minimum[III];
                   f32 maximum[III];
                   s32 k;

    minimum[ZEPHYRUM]  = 0.0f;
    minimum[I]         = 0.0f;
    minimum[II]        = -(f32)c->petitio.profunditas / UNITAS;
    maximum[ZEPHYRUM]  = (f32)c->petitio.latitudo / UNITAS;
    maximum[I]         = (f32)c->petitio.altitudo / UNITAS;
    maximum[II]        = 0.0f;
    per (k = ZEPHYRUM; k < III; k++)
    {
        q->arca.minimum[k] = minimum[k] - 2.0f * CELLA;
        q->arca.maximum[k] = maximum[k] + 2.0f * CELLA;
    }
    q->arca.latus = CELLA;
    /* tectorium et trabes: quod sectum est lucem tamen reddit */
    q->arca.cortex[ZEPHYRUM]   = 0.42f;
    q->arca.cortex[I]          = 0.33f;
    q->arca.cortex[II]         = 0.22f;
    q->arca.intimum[ZEPHYRUM]  = (f32)c->introitus_x / UNITAS;
    q->arca.intimum[I]         = 1.5f;
    q->arca.intimum[II]        = (f32)c->introitus_z / UNITAS;
    lux_reticulum_ponere(minimum, maximum, SPATIUM, &q->reticulum);
    per (k = ZEPHYRUM; k < c->lucum; k++)
    {
        constans ConclaveLux* v = &c->luces[k];
                    LuxFocus* f = &q->petitio.foci[q->petitio.focorum];

        si (   v->genus           == CONCLAVE_LUX_FENESTRAE
            || q->petitio.focorum >= LUX_MEMORIAE_FOCI - ALIENI)
        {
            perge;
        }
        f->locus[ZEPHYRUM]  = (f32)v->x / UNITAS;
        f->locus[I]         = (f32)v->y / UNITAS;
        f->locus[II]        = (f32)v->z / UNITAS;
        f->radius           = (f32)v->radius / UNITAS;
        q->petitio.focorum++;
    }
    /* loci alienorum: computantur cum primum lucent */
    per (k = ZEPHYRUM; k < ALIENI; k++)
    {
        LuxFocus* f = &q->petitio.foci[q->petitio.focorum++];

        memcpy(f->locus, q->arca.intimum, magnitudo(f->locus));
        f->radius = 1.0f;
    }
    q->petitio.ad_solem[ZEPHYRUM]  = sol.x;
    q->petitio.ad_solem[I]         = sol.y;
    q->petitio.ad_solem[II]        = sol.z;
}

b32
conclave_lumen_petere (
             ConclaveLumen* l,
         constans Conclave* c,
     constans StatuaLocata* locatae,
                       i32  numerus,
        StereometriaVector  ad_lucem,
                       s32  via)
{
    si (   !l || !c || !locatae || numerus == ZEPHYRUM || l->opus
        || numerus > CONCLAVE_LUMINIS_LOCATAE
        || (via != CONCLAVE_LUMEN_CASCADAE
               && via != CONCLAVE_LUMEN_MEMORIA))
    {
        redde FALSUM;
    }
    memset(&l->petita, ZEPHYRUM, magnitudo(l->petita));
    memcpy(l->petita.locatae, locatae, numerus * magnitudo(*locatae));
    l->petita.numerus  = numerus;
    l->petita.memoria  = via == CONCLAVE_LUMEN_MEMORIA;
    l->via_petita      = via;
    _ingressum_implere(c, ad_lucem, &l->petita);
    l->opus = opifices_mittere(l->opifices, _opus, &l->petita,
        magnitudo(l->petita), M * M);
    redde l->opus != ZEPHYRUM;
}

b32
conclave_lumen_curare (
    ConclaveLumen* l)
{
     vacuum* exitus   = NIHIL;
    Piscina* piscina  = NIHIL;
        b32  bene;

    si (!l || !l->opus)
    {
        redde VERUM;
    }
    si (!opifices_metere(l->opifices, l->opus, &exitus, &piscina))
    {
        redde FALSUM;
    }
    l->opus  = ZEPHYRUM;
    bene     = exitus != NIHIL;
    si (bene)
    {
        LumenFructus* f = (LumenFructus*)exitus;

        /* locus idem: lux prior manet et in novam transit */
        bene = (l->via != CONCLAVE_LUMEN_NULLUM
                && lux_resultantis_cellas_mutare(l->machina, f->cellae,
                       &l->petita.reticulum))
            || lux_resultantis_locum_ponere(l->machina, f->cellae,
                   &l->petita.reticulum);
        _fructum_deponere(l);
        si (bene)
        {
            l->fructus  = *f;
            l->piscina  = piscina;
            l->posita   = l->petita;
            l->via      = l->via_petita;
            l->fixorum  = l->petita.petitio.focorum - ALIENI;
            memset(l->alieni, ZEPHYRUM, magnitudo(l->alieni));
            redde VERUM;
        }
    }
    si (piscina)
    {
        piscina_destruere(piscina);
    }
    redde VERUM;
}

s32
conclave_lumen_via (
    constans ConclaveLumen* l)
{
    redde l ? l->via : CONCLAVE_LUMEN_NULLUM;
}

/* flamma LOCO STAT: umbrae rerum fixarum semel pictae manent
 * (statua_pictrix), sola vis micat */
interior vacuum
_flammas_animare (
          constans Conclave* c,
    constans ConclaveStatus* status,
           StatuaPictrixLux* lux)
{
    hic_manens constans s32 GENERA[IV] = { FOCUS_IGNIS, FOCUS_CANDELA,
        FOCUS_CANDELA, FOCUS_QUIETUS };
    hic_manens constans f32 FLAMMAE[IV] = { 0.2f, 0.05f, 0.04f, 0.0f };
                        i32 k;

    per (k = ZEPHYRUM; k < lux->foci_numerus; k++)
    {
        StatuaPictrixFocus* f = &lux->foci[k];
                       s32  j = _lux_foci(c, f);
                       f32  locus[III];
                       i32  i;

        si (j < ZEPHYRUM)
        {
            perge;
        }
        memcpy(locus, f->locus, magnitudo(locus));
        f->semidiametrum = FLAMMAE[c->luces[j].genus];
        si (c->luces[j].genus != CONCLAVE_LUX_FENESTRAE)
        {
            /* sine undatione conclave_lux: flamma una sola micat */
            per (i = ZEPHYRUM; i < III; i++)
            {
                f->lux[i] = (f32)c->luces[j].color[i] / 1000.0f;
            }
        }
        focus_micare(f, GENERA[c->luces[j].genus], (i32)j,
            (f64)status->tempus);
        memcpy(f->locus, locus, magnitudo(locus));
    }
}

interior vacuum
_fenestras_omittere (
    constans Conclave* c,
     StatuaPictrixLux* lux)
{
    i32 n = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < lux->foci_numerus; k++)
    {
        s32 j = _lux_foci(c, &lux->foci[k]);

        si (j < ZEPHYRUM || c->luces[j].genus != CONCLAVE_LUX_FENESTRAE)
        {
            lux->foci[n++] = lux->foci[k];
        }
    }
    lux->foci_numerus = n;
}

interior b32
_per_cascadas (
              ConclaveLumen* l,
    constans ConclaveStatus* status,
         StereometriaVector  sol,
  constans StatuaPictrixLux* lux)
{
    LuxPetitio petitio;
    LuxColores colores;
           i32 k;

    memset(&petitio, ZEPHYRUM, magnitudo(petitio));
    memset(&colores, ZEPHYRUM, magnitudo(colores));
    per (k = ZEPHYRUM; k < lux->foci_numerus && k < LUX_MEMORIAE_FOCI;
         k++)
    {
        memcpy(petitio.foci[k].locus, lux->foci[k].locus,
            magnitudo(petitio.foci[k].locus));
        petitio.foci[k].radius = lux->foci[k].radius;
        memcpy(colores.foci[k], lux->foci[k].lux,
            magnitudo(colores.foci[k]));
    }
    petitio.focorum             = k;
    petitio.ad_solem[ZEPHYRUM]  = sol.x;
    petitio.ad_solem[I]         = sol.y;
    petitio.ad_solem[II]        = sol.z;
    memcpy(colores.sol, lux->sol, magnitudo(colores.sol));
    memcpy(colores.caelum, status->foris.caelum,
        magnitudo(colores.caelum));
    redde lux_resultantem_currere(l->machina, &petitio, &colores);
}

interior b32
_per_memoriam (
              ConclaveLumen* l,
          constans Conclave* c,
    constans ConclaveStatus* status,
         StereometriaVector  sol,
  constans StatuaPictrixLux* lux)
{
    LuxColores  colores;
           f32* ad      = l->posita.petitio.ad_solem;
           i32  aliena  = ZEPHYRUM;
           i32  k;

    memset(&colores, ZEPHYRUM, magnitudo(colores));
    si (ad[ZEPHYRUM] * sol.x + ad[I] * sol.y + ad[II] * sol.z
        < SOL_IDEM)
    {
        ad[ZEPHYRUM]  = sol.x;
        ad[I]         = sol.y;
        ad[II]        = sol.z;
        (vacuum)lux_memoriam_solem_renovare(l->fructus.memoria, ad, II);
    }
    per (k = ZEPHYRUM; k < lux->foci_numerus; k++)
    {
        constans StatuaPictrixFocus* f = &lux->foci[k];
                                s32  j = _lux_foci(c, f);
                                i32  index;

        si (j >= ZEPHYRUM)
        {
            index = (i32)_index_memoriae(c, j);
            si (index >= l->fixorum)
            {
                perge;
            }
        }
        alioquin
        {
            si (aliena >= ALIENI)
            {
                perge;
            }
            index = l->fixorum + aliena;
            si (memcmp(l->alieni[aliena], f->locus,
                magnitudo(f->locus)) != ZEPHYRUM)
            {
                LuxFocus q;

                memcpy(q.locus, f->locus, magnitudo(q.locus));
                memcpy(l->alieni[aliena], f->locus, magnitudo(q.locus));
                q.radius = f->radius;
                (vacuum)lux_memoriam_focum_renovare(l->fructus.memoria,
                    index, &q, I);
            }
            aliena++;
        }
        memcpy(colores.foci[index], f->lux,
            magnitudo(colores.foci[index]));
    }
    memcpy(colores.sol, lux->sol, magnitudo(colores.sol));
    memcpy(colores.caelum, status->foris.caelum,
        magnitudo(colores.caelum));
    lux_memoriam_summare(l->fructus.memoria, &colores,
        l->fructus.numeri);
    redde lux_resultantem_mittere(l->machina, l->fructus.numeri);
}

b32
conclave_lumen_accendere (
            ConclaveLumen* l,
        constans Conclave* c,
  constans ConclaveStatus* status,
       StereometriaVector  ad_lucem,
                      f32  claritas,
         StatuaPictrixLux* lux)
{
    StereometriaVector sol = stereometria_normalizare(ad_lucem);
                   f32 pars;
                   i32 k;

    si (!l || !c || !status || !lux)
    {
        redde FALSUM;
    }
    _flammas_animare(c, status, lux);
    si (l->via == CONCLAVE_LUMEN_NULLUM)
    {
        redde FALSUM;
    }
    _fenestras_omittere(c, lux);
    si (!(l->via == CONCLAVE_LUMEN_MEMORIA
        ? _per_memoriam(l, c, status, sol, lux)
        : _per_cascadas(l, status, sol, lux)))
    {
        redde FALSUM;
    }
    claritas  = claritas < 0.0f ? 0.0f : claritas > 1.0f ? 1.0f
        : claritas;
    pars      = 0.2f + 0.8f * claritas;
    lux_resultantem_tradere(l->machina, 1.5f + 2.0f * claritas, lux);
    per (k = ZEPHYRUM; k < III; k++)
    {
        /* minuitur, non deletur: ut via semper legatur */
        lux->caelum[k]  *= pars;
        lux->humus[k]   *= pars;
    }
    redde VERUM;
}

vacuum
conclave_lumen_oblivisci (
    ConclaveLumen* l)
{
    si (!l)
    {
        redde;
    }
    _fructum_deponere(l);
    lux_resultantem_oblivisci(l->machina);
    l->machina = lux_resultantem_creare(l->propria, l->pictrix);
}
