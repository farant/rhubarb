/* ambulator_vallis.c - vide ambulator_vallis.h */
#include "ambulator_vallis.h"
#include "genitor.h"
#include "genitor_circus_graniti.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "opifices.h"
#include "statua.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

#define PISCINA_FORMAE  ((memoriae_index)VIII * MXXIV * MXXIV)
#define SPIRITUS_MS     XVI
#define MERSA           0.5f    /* pes paulum sub humum */

nomen structura {
    constans Genitor* genitor;
      GenitorPetitio  petitio;
} Forma;

/* genitores piscinam datam solam scribunt */
interior vacuum*
_formam_gignere (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    constans Forma* f = (constans Forma*)ingressus;

    (vacuum)contextus;
    redde genitor_gignere(f->genitor, &f->petitio, piscina);
}

interior b32
_formam_petere (
             constans Genitores* index,
    constans TerrenumGranitiForma* f,
                           Forma* exitus)
{
    i32 i;

    exitus->genitor = genitores_invenire(index, f->genitor);
    si (!exitus->genitor)
    {
        redde FALSUM;
    }
    genitor_petitio_ordinaria(exitus->genitor, &exitus->petitio);
    exitus->petitio.semen = f->semen;
    per (i = ZEPHYRUM; i < TERRENUM_GRANITI_PARAMETRA
        && f->valores[i].titulus; i++)
    {
        (vacuum)genitor_valorem_ponere(exitus->genitor,
            &exitus->petitio, genitor_parametrum_invenire(
                exitus->genitor, f->valores[i].titulus),
            f->valores[i].valor);
    }
    redde VERUM;
}

/* statua eadem sine parte ultima (lacus circi): gressus per aquam in
 * fundum it. Tabulae communes manent */
interior constans Statua*
_sine_lacu (
    constans Statua* s,
            Piscina* piscina)
{
        Statua* exitus = (Statua*)piscina_allocare(piscina,
            magnitudo(Statua));
    StatuaRete* rete   = (StatuaRete*)piscina_allocare(piscina,
        magnitudo(StatuaRete));

    si (!exitus || !rete || s->retium != I
        || s->retia[ZEPHYRUM].partium < II)
    {
        redde s;
    }
    *exitus        = *s;
    *rete          = s->retia[ZEPHYRUM];
    rete->partium--;
    exitus->retia  = rete;
    redde exitus;
}

interior vacuum
_ponere (
          AmbulatorVallis* vallis,
     TerrenumGranitiLocus* locus,
           constans Forma* petitae,
    constans Statua* constans* formae)
{
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_GRANITI_MOLES; k++)
    {
        constans TerrenumGranitiMoles* m = terrenum_graniti_moles(k);
                      constans Statua* s = formae[m->forma];
                 TerrenumTesseraeOpus* o = &vallis->opera[
                     vallis->posita];
                StereometriaQuaternio  rotatio;

        si (!s)
        {
            perge;
        }
        o->pictura  = s;
        o->gressus  = s;
        si (petitae[m->forma].genitor == genitor_circus_graniti())
        {
            f32 libra   = 0.0f;
            f32 radius  = 0.0f;

            genitor_circus_graniti_lacum(&petitae[m->forma].petitio,
                &libra, &radius);
            locus->lacus_x       = m->x;
            locus->lacus_z       = m->z;
            locus->lacus_radius  = radius;
            locus->lacus_libra   = libra - MERSA + locus->humus;
            o->gressus = _sine_lacu(s, vallis->piscinae[m->forma]);
        }
        rotatio.x   = 0.0f;
        rotatio.y   = (f32)sin((f64)(m->gyrus * 0.5f));
        rotatio.z   = 0.0f;
        rotatio.w   = (f32)cos((f64)(m->gyrus * 0.5f));
        o->locatio  = stereometria_ex_trs(stereometria_vector(m->x,
            locus->humus - MERSA, m->z), rotatio,
            stereometria_vector(1.0f, 1.0f, 1.0f));
        vallis->posita++;
    }
}

AmbulatorVallis*
ambulator_vallem_gignere (
       TerrenumGranitiLocus* locus,
                        s32  operarii,
                    Piscina* piscina,
    AmbulatorVallisSpiritus  spiritus,
                     vacuum* datum)
{
    constans Statua* formae[TERRENUM_GRANITI_FORMAE];
    OpificisTessera  tesserae[TERRENUM_GRANITI_FORMAE];
    AmbulatorVallis* vallis;
          Genitores* index;
              Forma* petitae;
           Opifices* opifices;
                i32  k;
                i32  i;

    si (!locus || !piscina)
    {
        redde NIHIL;
    }
    vallis   = (AmbulatorVallis*)piscina_allocare(piscina,
        magnitudo(AmbulatorVallis));
    index    = (Genitores*)piscina_allocare(piscina,
        magnitudo(Genitores));
    petitae  = (Forma*)piscina_allocare(piscina,
        TERRENUM_GRANITI_FORMAE * magnitudo(Forma));
    opifices = opifices_creare(operarii, piscina);
    si (!vallis || !index || !petitae || !opifices)
    {
        opifices_destruere(opifices);
        redde NIHIL;
    }
    memset(vallis, ZEPHYRUM, magnitudo(*vallis));
    memset(petitae, ZEPHYRUM, TERRENUM_GRANITI_FORMAE
        * magnitudo(Forma));
    genitores_initiare(index);
    (vacuum)genitores_ordinarios_addere(index);
    per (k = ZEPHYRUM; k < TERRENUM_GRANITI_FORMAE; k++)
    {
        tesserae[k] = _formam_petere(index, terrenum_graniti_forma(k),
            &petitae[k]) ? opifices_mittere(opifices, _formam_gignere,
                &petitae[k], magnitudo(Forma), PISCINA_FORMAE) : 0u;
    }
    per (k = ZEPHYRUM; k < TERRENUM_GRANITI_FORMAE; k++)
    {
        vacuum* exitus = NIHIL;
        Statua* s;

        formae[k] = NIHIL;
        si (!tesserae[k])
        {
            perge;
        }
        dum (!opifices_exspectare(opifices, tesserae[k], SPIRITUS_MS))
        {
            si (spiritus)
            {
                spiritus(datum);
            }
        }
        si (!opifices_metere(opifices, tesserae[k], &exitus,
            &vallis->piscinae[k]))
        {
            perge;
        }
        s = (Statua*)exitus;
        formae[k] = s;
        /* montes ultra terram propinquam quoque videntur */
        per (i = ZEPHYRUM; s && i < s->materiarum; i++)
        {
            s->materiae[i].ubique = VERUM;
        }
    }
    opifices_destruere(opifices);
    _ponere(vallis, locus, petitae, formae);
    redde vallis;
}

vacuum
ambulator_vallem_destruere (
    AmbulatorVallis* vallis)
{
    i32 k;

    per (k = ZEPHYRUM; vallis && k < TERRENUM_GRANITI_FORMAE; k++)
    {
        si (vallis->piscinae[k])
        {
            piscina_destruere(vallis->piscinae[k]);
            vallis->piscinae[k] = NIHIL;
        }
    }
    si (vallis)
    {
        vallis->posita = ZEPHYRUM;
    }
}
