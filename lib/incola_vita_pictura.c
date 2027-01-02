/* incola_vita_pictura.c - vide incola_vita_pictura.h */

#include "incola_vita_pictura.h"
#include "incola_motus.h"
#include <math.h>
#include <string.h>

IncolaVitaPictura*
incola_vitae_picturam_differre (
                Piscina* piscina,
    constans IncolaVita* vita)
{
    IncolaVitaPictura* p;
                  s32  k;

    si (!piscina || !vita)
    {
        redde NIHIL;
    }
    p = (IncolaVitaPictura*)piscina_allocare_ordinatum(piscina,
        magnitudo(IncolaVitaPictura), VIII);
    si (!p)
    {
        redde NIHIL;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->vita      = vita;
    p->matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)(vita->incolarum * INCOLAE_ARTICULI
            + HEROIS_ARTICULI) * magnitudo(StereometriaMatrix), XVI);
    p->paratae   = (b32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)vita->incolarum * magnitudo(b32), IV);
    si (!p->matrices || !p->paratae)
    {
        redde NIHIL;
    }
    p->instrumenta = incola_instrumenta_creare(piscina);
    si (!p->instrumenta)
    {
        redde NIHIL;
    }
    p->figurae = (IncolaVitaeFigura*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)vita->incolarum
            * magnitudo(IncolaVitaeFigura), VIII);
    si (!p->figurae)
    {
        redde NIHIL;
    }
    per (k = 0; k < vita->incolarum; k++)
    {
        constans VitaIncola* a = &vita->incolae[k];

        p->paratae[k]               = FALSUM;
        p->figurae[k].praescriptum  = a->praescriptum;
        /* soli laborantes opera sciunt: ceteris memoria parcitur */
        p->figurae[k].opera         = a->operarius || a->munus
            == VITA_MUNUS_PISTOR;
        p->figurae[k].faber         = a->munus == VITA_MUNUS_FABER;
    }
    redde p;
}

Statua**
incola_vitae_statuas_struere (
    constans IncolaVitaPictura* p,
                       Piscina* piscina)
{
     Statua** s;
        s32   k;

    si (!p || !piscina)
    {
        redde NIHIL;
    }
    s = (Statua**)piscina_conari_allocare_ordinatum(piscina,
        (memoriae_index)INCOLA_VITA_MAXIMI * magnitudo(Statua*), VIII);
    per (k = 0; s && k < p->vita->incolarum; k++)
    {
        constans IncolaePraescriptum* q = &p->figurae[k].praescriptum;

        si (p->figurae[k].faber)
        {
            s[k] = incola_fabrum_struere(piscina);
            si (!s[k])
            {
                redde NIHIL;
            }
            perge;
        }
        s[k] = incola_struere(q, piscina);
        si (   !s[k] || !incola_motus_addere(s[k], q, piscina)
            || (p->figurae[k].opera
                && !incola_opera_addere(s[k], q, piscina)))
        {
            redde NIHIL;
        }
    }
    redde s;
}

vacuum
incola_vitae_statuas_dare (
    IncolaVitaPictura*  p,
               Statua** statuae)
{
    s32 k;

    si (p && statuae)
    {
        per (k = 0; k < p->vita->incolarum; k++)
        {
            p->statuae[k] = statuae[k];
            si (p->figurae[k].faber)
            {
                incola_fabrum_parare(&p->faber, statuae[k]);
            }
        }
        p->structae = VERUM;
    }
}

IncolaVitaPictura*
incola_vitae_picturam_creare (
                Piscina* piscina,
    constans IncolaVita* vita)
{
    IncolaVitaPictura* p = incola_vitae_picturam_differre(piscina,
        vita);

    incola_vitae_statuas_dare(p, incola_vitae_statuas_struere(p,
        piscina));
    redde p && p->structae ? p : NIHIL;
}

vacuum
incola_vitam_locare (
    IncolaVitaPictura* p,
        StatuaLocatae* index,
                  f32  oculi_x,
                  f32  oculi_z)
{
    s32 k;

    si (!p || !index || !p->structae)
    {
        redde;
    }
    p->quadrum++;
    p->locatae = ZEPHYRUM;
    per (k = 0; k < p->vita->incolarum; k++)
    {
        constans VitaIncola* a = &p->vita->incolae[k];
         StereometriaMatrix* m = p->matrices
             + k * (s32)INCOLAE_ARTICULI;
               StatuaLocata l;
                        f32 d_x = a->x - oculi_x;
                        f32 d_z = a->z - oculi_z;
                        f32 d = (f32)sqrt((f64)(d_x * d_x
                            + d_z * d_z));

        si (d > INCOLA_VITAE_VISUS || d < INCOLA_VITAE_AD_OCULUM)
        {
            perge;
        }
        si (   d < INCOLA_VITAE_PROPE || !p->paratae[k]
            || (p->quadrum + (i32)k) % IV == ZEPHYRUM)
        {
            si (p->figurae[k].faber)
            {
                incola_fabrum_ponere(&p->faber, a, m);
            }
            alioquin si (a->mixtio < 1.0f)
            {
                statua_positura_mixta(p->statuae[k], a->cyclus_prior,
                    a->tempus_prior, a->cyclus, a->tempus, a->mixtio,
                    m);
            }
            alioquin
            {
                statua_positura(p->statuae[k], a->cyclus, a->tempus, m);
            }
            si (!p->figurae[k].faber)
            {
                incola_caput_vertere(m, a->caput);
            }
            p->paratae[k] = VERUM;
        }
        memset(&l, ZEPHYRUM, magnitudo(l));
        l.statua    = p->statuae[k];
        l.matrices  = m;
        l.locatio   = stereometria_multiplicare(stereometria_translatio(
            stereometria_vector(a->x, a->y, a->z)),
            stereometria_rotatio_y(a->angulus));
        (vacuum)statua_locatae_addere(index, &l);
        p->locatae++;
        si (p->figurae[k].faber)
        {
            perge;      /* instrumenta sua in manibus habet */
        }
        p->locatae += incola_instrumenta_locare(p->instrumenta, index,
            m,
            &l.locatio, a->cyclus - (s32)INCOLAE_CYCLUS_OPUS_PRIMUM,
            a->res, a->tempus);
    }
}
