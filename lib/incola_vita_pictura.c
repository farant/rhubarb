/* incola_vita_pictura.c - vide incola_vita_pictura.h */

#include "incola_vita_pictura.h"
#include "incola_motus.h"
#include <math.h>
#include <string.h>

IncolaVitaPictura*
incola_vitae_picturam_creare (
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
        piscina, (memoriae_index)vita->incolarum * INCOLAE_ARTICULI
            * magnitudo(StereometriaMatrix), XVI);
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
    per (k = 0; k < vita->incolarum; k++)
    {
        constans IncolaePraescriptum* q
            = &vita->incolae[k].praescriptum;

        p->paratae[k] = FALSUM;
        p->statuae[k] = incola_struere(q, piscina);
        si (   !p->statuae[k]
            || !incola_motus_addere(p->statuae[k], q, piscina))
        {
            redde NIHIL;
        }
        /* soli laborantes opera sciunt: ceteris memoria parcitur */
        si (   (vita->incolae[k].operarius || vita->incolae[k].munus
            == VITA_MUNUS_PISTOR)
            && !incola_opera_addere(p->statuae[k], q, piscina))
        {
            redde NIHIL;
        }
    }
    redde p;
}

vacuum
incola_vitam_locare (
    IncolaVitaPictura* p,
        StatuaLocatae* index,
                  f32  oculi_x,
                  f32  oculi_z)
{
    s32 k;

    si (!p || !index)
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
            si (a->mixtio < 1.0f)
            {
                statua_positura_mixta(p->statuae[k], a->cyclus_prior,
                    a->tempus_prior, a->cyclus, a->tempus, a->mixtio,
                    m);
            }
            alioquin
            {
                statua_positura(p->statuae[k], a->cyclus, a->tempus, m);
            }
            incola_caput_vertere(m, a->caput);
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
        p->locatae += incola_instrumenta_locare(p->instrumenta, index,
            m,
            &l.locatio, a->cyclus - (s32)INCOLAE_CYCLUS_OPUS_PRIMUM,
            a->res, a->tempus);
    }
}
