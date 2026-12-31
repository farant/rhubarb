/* probatio_incola_vita.c - mores incolarum in vico ficto; vide
 * incola_vita.h */

#include "latina.h"
#include "credo.h"
#include "incola_motus.h"
#include "incola_vita.h"
#include "piscina.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define DT            (1.0f / 30.0f)
#define INCOLARUM     20
#define QUADRA        18000    /* minuta decem */

interior f32
_inter_duos (
    constans VitaIncola* a,
    constans VitaIncola* b)
{
    f32 d_x = a->x - b->x;
    f32 d_z = a->z - b->z;

    redde (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
}

/* semen idem, homines iidem et mores iidem */
interior vacuum
_sectio_semen (
    CredoContextus* c)
{
      VitaRete  rete;
    IncolaVita* a;
    IncolaVita* b;
    IncolaVita* d;
           b32  pares    = VERUM;
           i32  diversi  = ZEPHYRUM;
           i32  corvi    = ZEPHYRUM;
           s32  k;

    CREDO_NECESSE(incola_vitae_exemplar(c->piscina, &rete));
    a = incola_vitam_creare(c->piscina, &rete, V, INCOLARUM);
    b = incola_vitam_creare(c->piscina, &rete, V, INCOLARUM);
    d = incola_vitam_creare(c->piscina, &rete, VI, INCOLARUM);
    CREDO_NECESSE(a && b && d);
    per (k = 0; k < 3000; k++)
    {
        incola_vitam_agere(a, DT, NIHIL);
        incola_vitam_agere(b, DT, NIHIL);
    }
    per (k = 0; k < INCOLARUM; k++)
    {
        pares = pares && a->incolae[k].x == b->incolae[k].x
            && a->incolae[k].z == b->incolae[k].z
            && a->incolae[k].status == b->incolae[k].status
            && a->incolae[k].praescriptum.semen
            == b->incolae[k].praescriptum.semen;
        diversi += a->incolae[k].praescriptum.semen
            != d->incolae[k].praescriptum.semen ? (i32)I
            : (i32)ZEPHYRUM;
        corvi += a->incolae[k].praescriptum.genus
            == INCOLAE_GENUS_CORVUS ? (i32)I : (i32)ZEPHYRUM;
    }
    CREDO_GRADUS("semen idem: omnia eadem");
    CREDO_VERUM(pares);
    CREDO_GRADUS("semen aliud: homines alii");
    CREDO_VERUM(diversi > XII);
    CREDO_GRADUS("meles plures quam corvi");
    CREDO_VERUM(corvi >= III && corvi * II < (i32)INCOLARUM);
}

/* minuta decem: nemo salit, nemo in alio stat, omnes aliquid agunt */
interior vacuum
_sectio_mores (
    CredoContextus* c)
{
      VitaRete  rete;
    IncolaVita* v;
           f32  x[INCOLARUM];
           f32  z[INCOLARUM];
           f32  viae[INCOLARUM];
           f32  saltus      = 0.0f;
           f32  extra       = 0.0f;
           i32  tacti       = ZEPHYRUM;
           i32  paria       = ZEPHYRUM;
           i32  loquentes   = ZEPHYRUM;
           i32  ambulantes  = ZEPHYRUM;
           i32  bucinae     = ZEPHYRUM;
           i32  otiosi      = ZEPHYRUM;
           i32  aversi      = ZEPHYRUM;
           s32  q;
           s32  k;
           s32  j;

    CREDO_NECESSE(incola_vitae_exemplar(c->piscina, &rete));
    v = incola_vitam_creare(c->piscina, &rete, XI, INCOLARUM);
    CREDO_NECESSE(v != NIHIL);
    per (k = 0; k < INCOLARUM; k++)
    {
        viae[k] = 0.0f;
    }
    per (q = 0; q < QUADRA; q++)
    {
        per (k = 0; k < INCOLARUM; k++)
        {
            x[k] = v->incolae[k].x;
            z[k] = v->incolae[k].z;
        }
        incola_vitam_agere(v, DT, NIHIL);
        per (k = 0; k < INCOLARUM; k++)
        {
            constans VitaIncola* a = &v->incolae[k];
            f32 d_x = a->x - x[k];
            f32 d_z = a->z - z[k];
            f32 d = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));

            viae[k]  += d;
            saltus   = d / DT > saltus ? d / DT : saltus;
            extra       = fabs((f64)a->x) > (f64)extra
                ? (f32)fabs((f64)a->x) : extra;
            loquentes   += a->status == VITA_LOQUITUR ? (i32)I
                : (i32)ZEPHYRUM;
            ambulantes  += a->status == VITA_AMBULAT ? (i32)I
                : (i32)ZEPHYRUM;
            bucinae     += a->status == VITA_CANIT ? (i32)I
                : (i32)ZEPHYRUM;
            si (a->status == VITA_LOQUITUR && a->socius >= 0)
            {
                constans VitaIncola* b = &v->incolae[a->socius];

                aversi += b->socius != k || a->dicit == b->dicit
                    || _inter_duos(a, b) > 3.0f ? (i32)I
                    : (i32)ZEPHYRUM;
            }
            per (j = k + 1; j < INCOLARUM; j++)
            {
                paria++;
                /* post minutum primum: initium eos in punctis ponit */
                tacti += q > 1800 && _inter_duos(a, &v->incolae[j])
                    < 0.55f ? (i32)I : (i32)ZEPHYRUM;
            }
        }
    }
    per (k = 0; k < INCOLARUM; k++)
    {
        otiosi += viae[k] < 30.0f ? (i32)I : (i32)ZEPHYRUM;
    }
    imprimere("  velocitas %.2f, extra %.2f, tacti %.5f, loquentes "
        "%.2f, ambulantes %.2f\n",
        (duplex)saltus, (duplex)extra, (duplex)tacti / (duplex)paria,
        (duplex)loquentes / (duplex)(QUADRA * INCOLARUM),
        (duplex)ambulantes / (duplex)(QUADRA * INCOLARUM));
    CREDO_GRADUS("nemo salit");
    CREDO_VERUM(saltus < 3.0f);
    CREDO_GRADUS("in viis manent");
    CREDO_VERUM(extra < 17.5f);
    CREDO_GRADUS("raro se tangunt");
    CREDO_VERUM((f64)tacti < 0.001 * (f64)paria);
    CREDO_GRADUS("et ambulant et loquuntur");
    CREDO_VERUM(loquentes > (QUADRA * INCOLARUM) / XXX);
    CREDO_VERUM(ambulantes > (QUADRA * INCOLARUM) / IV);
    CREDO_GRADUS("loquentes alternant et prope stant");
    CREDO_AEQUALIS_I32(aversi, ZEPHYRUM);
    CREDO_GRADUS("raedarius canit et ad portam manet; ceteri eunt");
    CREDO_VERUM(bucinae > ZEPHYRUM);
    CREDO_AEQUALIS_I32(otiosi, I);
}

/* persona in media via stat: circumeunt et aspiciunt */
interior vacuum
_sectio_persona (
    CredoContextus* c)
{
         VitaRete  rete;
    VitaSpectator  persona;
       IncolaVita* v;
              f32  proxima    = 1.0e9f;
              f32  maximum    = 0.0f;
              i32  transitus  = ZEPHYRUM;
              i32  intra      = ZEPHYRUM;
              s32  q;
              s32  k;

    CREDO_NECESSE(incola_vitae_exemplar(c->piscina, &rete));
    v = incola_vitam_creare(c->piscina, &rete, III, INCOLARUM);
    CREDO_NECESSE(v != NIHIL);
    memset(&persona, ZEPHYRUM, magnitudo(persona));
    per (q = 0; q < QUADRA; q++)
    {
        /* minuto primo in areae angulo nemini obstat */
        persona.adest = q > 900;
        incola_vitam_agere(v, DT, &persona);
        per (k = 0; q > 1800 && k < INCOLARUM; k++)
        {
            constans VitaIncola* a = &v->incolae[k];
            f32 d = (f32)sqrt((f64)(a->x * a->x + a->z * a->z));

            proxima    = d < proxima ? d : proxima;
            transitus  += d < 1.6f ? (i32)I : (i32)ZEPHYRUM;
            /* ante eam consistere licet: in ludo ipsa cedit
             * (ambulator_vicanis_cedere) */
            intra      += d < 0.5f ? (i32)I : (i32)ZEPHYRUM;
            maximum = d < 4.0f && (f32)fabs((f64)a->caput) > maximum
                ? (f32)fabs((f64)a->caput) : maximum;
        }
    }
    imprimere("  proxima %.2f, prope %u, intra %u, caput %.2f\n",
        (duplex)proxima, (insignatus integer)transitus,
        (insignatus integer)intra, (duplex)maximum);
    CREDO_GRADUS("prope transeunt, personam non calcant");
    CREDO_VERUM(transitus > ZEPHYRUM);
    CREDO_VERUM(intra * C < transitus);
    CREDO_GRADUS("caput ad eam vertunt, non ultra modum");
    CREDO_VERUM(maximum > 0.7f && maximum < 1.05f);
}

/* mandata: vacuus it, plenus redit, ad ianuam deponit; in statione
 * operis unus */
interior vacuum
_sectio_opera (
    CredoContextus* c)
{
      VitaRete  rete;
    IncolaVita* v;
           s32  prior[INCOLARUM];
           i32  aquae    = ZEPHYRUM;
           i32  panes    = ZEPHYRUM;
           i32  positae  = ZEPHYRUM;
           i32  cocta    = ZEPHYRUM;
           i32  vendita  = ZEPHYRUM;
           i32  mala     = ZEPHYRUM;
           s32  q;
           s32  k;

    CREDO_NECESSE(incola_vitae_exemplar(c->piscina, &rete));
    v = incola_vitam_creare(c->piscina, &rete, III, (s32)INCOLARUM);
    CREDO_NECESSE(v != NIHIL);
    memset(prior, ZEPHYRUM, magnitudo(prior));
    per (q = 0; q < 36000; q++)
    {
        incola_vitam_agere(v, 1.0f / 30.0f, NIHIL);
        per (k = 0; k < v->incolarum; k++)
        {
            constans VitaIncola* a = &v->incolae[k];
                            s32  opus = a->statio >= 0
                                ? rete.stationes[a->statio].opus : 0;

            aquae    += prior[k] == (s32)INCOLAE_INSTRUMENTUM_SITULA
                && a->res == (s32)INCOLAE_INSTRUMENTUM_SITULA_PLENA;
            panes    += prior[k] == (s32)INCOLAE_INSTRUMENTUM_CORBIS
                && a->res == (s32)INCOLAE_INSTRUMENTUM_CORBIS_PLENA;
            positae  += prior[k] && !a->res;
            /* deponitur solum plena */
            mala     += prior[k] && !a->res && prior[k]
                != (s32)INCOLAE_INSTRUMENTUM_SITULA_PLENA && prior[k]
                != (s32)INCOLAE_INSTRUMENTUM_CORBIS_PLENA;
            si (a->status == VITA_OPERATUR)
            {
                constans VitaStatio* s    = &rete.stationes[a->statio];
                                f32  d_x  = a->x - s->x;
                                f32  d_z  = a->z - s->z;

                mala += !opus || v->occupatae[a->statio] != k
                    || d_x * d_x + d_z * d_z > 0.01f;
                cocta    += opus == VITA_OPUS_COQUIT;
                vendita  += opus == VITA_OPUS_VENDIT;
            }
            prior[k] = a->res;
        }
    }
    imprimere("aquae %u, panes %u, positae %u, cocta %u, vendita %u\n",
        (insignatus integer)aquae, (insignatus integer)panes,
        (insignatus integer)positae, (insignatus integer)cocta,
        (insignatus integer)vendita);
    CREDO_GRADUS("viginti minutis et aqua et panis domum veniunt");
    CREDO_VERUM(aquae >= V && panes >= V);
    CREDO_VERUM(positae + X >= aquae + panes);
    CREDO_GRADUS("pistor et coquit et vendit");
    CREDO_VERUM(cocta > M && vendita > M);
    CREDO_GRADUS("ordo servatur");
    CREDO_AEQUALIS_I32(mala, ZEPHYRUM);
}

interior vacuum
_sectio_vitia (
    CredoContextus* c)
{
    VitaRete rete;

    CREDO_NECESSE(incola_vitae_exemplar(c->piscina, &rete));
    CREDO_GRADUS("argumenta vana");
    CREDO_VERUM(!incola_vitam_creare(NIHIL, &rete, I, V));
    CREDO_VERUM(!incola_vitam_creare(c->piscina, NIHIL, I, V));
    CREDO_VERUM(!incola_vitam_creare(c->piscina, &rete, I, 0));
    CREDO_GRADUS("rete fractum recusatur");
    rete.itinera[3].b = 999;
    CREDO_VERUM(!incola_vitam_creare(c->piscina, &rete, I, V));
    rete.itinera[3].b          = 1;
    rete.stationes[2].punctum  = -4;
    CREDO_VERUM(!incola_vitam_creare(c->piscina, &rete, I, V));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "semen", _sectio_semen, NIHIL, NIHIL, NIHIL, NIHIL },
    { "mores", _sectio_mores, NIHIL, NIHIL, NIHIL, NIHIL },
    { "persona", _sectio_persona, NIHIL, NIHIL, NIHIL, NIHIL },
    { "opera", _sectio_opera, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vitia", _sectio_vitia, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("incola_vita", SECTIONES);
}
