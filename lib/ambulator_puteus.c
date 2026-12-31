/* ambulator_puteus.c - vide ambulator_puteus.h */

#include "ambulator_puteus.h"
#include <math.h>
#include <string.h>

#define PROPE_PUTEUM  3.0f     /* hauriens ab eo non longius stat */
#define REDITUS       1.4f     /* unitates in secunda, nullo trahente */

b32
ambulator_puteum_parare (
            AmbulatorPuteus* p,
                    Piscina* piscina,
      constans OppidumLocus* locus,
      constans OppidumMunia* munia,
    constans OppidumMateria* materia,
     constans TexturaGenita* rupes)
{
    s32 k;

    si (!p)
    {
        redde FALSUM;
    }
    memset(p, ZEPHYRUM, magnitudo(*p));
    si (!piscina || !locus || !munia)
    {
        redde FALSUM;
    }
    p->matrix = stereometria_identitas();
    per (k = ZEPHYRUM; k < munia->rerum && p->numerus < AMBULATOR_PUTEI;
         k++)
    {
        constans OppidumMuniaRes* r = &munia->res[k];
            AmbulatorPuteusSedes* s = &p->sedes[p->numerus];
                             f32  mundi[III];
                             s32  d_x;
                             s32  d_z;

        si (r->positura.genus != MUNIA_PARS_CAPUT_PUTEI)
        {
            perge;
        }
        oppidum_retis_locus(locus, r->x, r->y, r->z, mundi);
        d_x = r->d_x;
        d_z = r->d_z;
        oppidum_loci_directionem(locus, &d_x, &d_z);
        s->x        = mundi[ZEPHYRUM];
        s->y        = mundi[I];
        s->z        = mundi[II];
        s->angulus  = (f32)atan2((f64)d_x, (f64)d_z);
        p->numerus++;
    }
    si (   p->numerus > ZEPHYRUM
        && !oppidum_puteum_mobilem_struere(piscina, materia, rupes,
               &p->mobilis))
    {
        p->numerus = ZEPHYRUM;
    }
    redde p->numerus > ZEPHYRUM;
}

/* quis hunc puteum hauriat; NIHIL: nemo */
interior constans VitaIncola*
_hauriens (
              constans IncolaVita* vita,
    constans AmbulatorPuteusSedes* s)
{
    s32 k;

    per (k = ZEPHYRUM; vita && k < vita->incolarum; k++)
    {
        constans VitaIncola* a    = &vita->incolae[k];
                        f32  d_x  = a->x - s->x;
                        f32  d_z  = a->z - s->z;

        si (   a->status == VITA_OPERATUR && a->statio >= ZEPHYRUM
            && vita->rete.stationes[a->statio].opus == VITA_OPUS_HAURIT
            && d_x * d_x + d_z * d_z < PROPE_PUTEUM * PROPE_PUTEUM)
        {
            redde a;
        }
    }
    redde NIHIL;
}

vacuum
ambulator_puteum_gradui (
        AmbulatorPuteus* p,
    constans IncolaVita* vita,
                    f32  secundae)
{
    s32 k;

    per (k = ZEPHYRUM; p && k < p->numerus; k++)
    {
        AmbulatorPuteusSedes* s      = &p->sedes[k];
         constans VitaIncola* a      = _hauriens(vita, s);
                         f32  prior  = s->funis;

        s->trahitur = a != NIHIL;
        si (a)
        {
            s->funis = a->funis;
        }
        alioquin
        {
            s->funis -= REDITUS * secundae;
            s->funis = s->funis < 0.0f ? 0.0f : s->funis;
        }
        /* aqua in imo intrat, in summo effunditur */
        si (s->funis > prior || s->funis < 0.01f)
        {
            s->plena = FALSUM;
        }
        alioquin si (s->funis < prior)
        {
            s->plena = VERUM;
        }
    }
}

vacuum
ambulator_puteum_locare (
    constans AmbulatorPuteus* p,
          StereometriaVector  oculus,
               StatuaLocatae* index)
{
    s32 k;

    per (k = ZEPHYRUM; p && index && k < p->numerus; k++)
    {
        constans AmbulatorPuteusSedes* s    = &p->sedes[k];
                                  f32  d_x  = s->x - oculus.x;
                                  f32  d_z  = s->z - oculus.z;
                                  f32  y = OPPIDUM_PUTEI_SITULA
                                      - s->funis;
                   StereometriaMatrix pes;
                         StatuaLocata l;

        si (d_x * d_x + d_z * d_z > AMBULATOR_PUTEI_VISUS
            * AMBULATOR_PUTEI_VISUS)
        {
            perge;
        }
        pes = stereometria_multiplicare(stereometria_translatio(
            stereometria_vector(s->x, s->y, s->z)),
            stereometria_rotatio_y(s->angulus));
        memset(&l, ZEPHYRUM, magnitudo(l));
        l.matrices  = &p->matrix;
        l.statua    = s->plena ? p->mobilis.situla_plena
            : p->mobilis.situla;
        l.locatio   = stereometria_multiplicare(pes,
            stereometria_translatio(stereometria_vector(0.0f, y,
                OPPIDUM_PUTEI_SITULA_Z)));
        (vacuum)statua_locatae_addere(index, &l);
        l.statua   = p->mobilis.funis;
        l.locatio  = stereometria_multiplicare(pes,
            stereometria_ex_trs(stereometria_vector(0.0f,
                OPPIDUM_PUTEI_TROCHLEA, OPPIDUM_PUTEI_SITULA_Z),
                stereometria_quaternio_identitas(),
                stereometria_vector(1.0f, OPPIDUM_PUTEI_TROCHLEA
                    - OPPIDUM_PUTEI_ANSA - y, 1.0f)));
        (vacuum)statua_locatae_addere(index, &l);
        si (!s->trahitur)
        {
            /* trahens funem suum ipse affert */
            l.statua   = p->mobilis.retinaculum;
            l.locatio  = pes;
            (vacuum)statua_locatae_addere(index, &l);
        }
    }
}
