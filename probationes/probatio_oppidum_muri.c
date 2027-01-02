/* probatio_oppidum_muri.c - domus e lapidibus veris: crusta ante
 * parietem planum stat, post tabulas fenestrarum, semper eadem */

#include "latina.h"
#include "credo.h"
#include "oppidum.h"
#include "oppidum_clivus.h"
#include "oppidum_statua.h"
#include "piscina.h"
#include "statua.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SEMINA    III
#define TABULAE   0.07f      /* ante parietem: fenestrae pictae */
#define TRIANGULA 9000u

nomen structura {
    s32 domus;
    s32 lapideae;
    s32 ultra;        /* vertices ante tabulas fenestrarum */
    s32 longe;        /* crustae quae alicui faciei non adhaerent */
    i32 maxima;       /* triangula */
    s32 hebetes;        /* materiae quas acies visus hebetaret aut quae
                         * personae non cederent */
} Summa;

interior Oppidum*
_oppidum (
    Piscina* p,
        i32  semen)
{
    OppidumPraecepta praecepta = oppidum_praecepta_ordinaria();
       OppidumClivus clivus;

    memset(&clivus, ZEPHYRUM, magnitudo(clivus));
    clivus.semen     = semen;
    praecepta.semen  = semen;
    redde oppidum_struere(p, &praecepta, oppidum_clivi_altitudo,
        &clivus);
}

/* quantum punctum ante faciem extimam stat (negativum: intus) */
interior f32
_ante (
    constans OppidumAedificium* a,
                           f32  x,
                           f32  z)
{
    f32 maxima  = -1000.0f;
    f32 m_x     = 0.0f;
    f32 m_z     = 0.0f;
    s32 i;

    per (i = ZEPHYRUM; i < IV; i++)
    {
        m_x += (f32)a->x[i] * 0.25f / (f32)OPPIDUM_UNITAS;
        m_z += (f32)a->z[i] * 0.25f / (f32)OPPIDUM_UNITAS;
    }
    per (i = ZEPHYRUM; i < IV; i++)
    {
        s32 j    = (i + I) & III;
        f32 p_x  = (f32)a->x[i] / (f32)OPPIDUM_UNITAS;
        f32 p_z  = (f32)a->z[i] / (f32)OPPIDUM_UNITAS;
        f32 d_x  = (f32)a->x[j] / (f32)OPPIDUM_UNITAS - p_x;
        f32 d_z  = (f32)a->z[j] / (f32)OPPIDUM_UNITAS - p_z;
        f32 l    = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
        f32 n_x  = d_z / l;
        f32 n_z  = -d_x / l;
        f32 v    = (x - p_x) * n_x + (z - p_z) * n_z;

        si ((p_x - m_x) * n_x + (p_z - m_z) * n_z < 0.0f)
        {
            v = -v;
        }
        maxima = v > maxima ? v : maxima;
    }
    redde maxima;
}

interior vacuum
_oppidum_metiri (
             Piscina* p,
    constans Oppidum* o,
               Summa* e)
{
    s32 k;

    per (k = ZEPHYRUM; k < o->aedificiorum; k++)
    {
        constans OppidumAedificium* a      = &o->aedificia[k];
                            Statua* s;
                               f32  summa  = -1000.0f;
                               i32  i;

        si (a->genus != OPPIDUM_DOMUS)
        {
            perge;
        }
        e->domus++;
        s = oppidum_lapides_struere(p, o, NIHIL, NIHIL, k);
        si (!s)
        {
            perge;
        }
        e->lapideae++;
        e->maxima = s->indicum / III > e->maxima ? s->indicum / III
            : e->maxima;
        per (i = ZEPHYRUM; i < s->verticum; i++)
        {
            f32 v = _ante(a, s->positiones[i * III], s->positiones[i
                * III + II]);

            summa     = v > summa ? v : summa;
            e->ultra  += v > TABULAE ? I : ZEPHYRUM;
        }
        per (i = ZEPHYRUM; i < s->materiarum; i++)
        {
            e->hebetes += s->materiae[i].ubique && s->materiae[i].cedens
                ? ZEPHYRUM : I;
        }
        e->longe += summa < 0.03f ? I : ZEPHYRUM;
    }
}

interior vacuum
_sectio_crusta (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("oppidum_muri",
        (memoriae_index)XVI * MXXIV * MXXIV);
      Summa e;
        i32 k;

    (vacuum)c;
    memset(&e, ZEPHYRUM, magnitudo(e));
    per (k = I; k <= SEMINA; k++)
    {
        PiscinaNotatio  ante  = piscina_notare(p);
               Oppidum* o     = _oppidum(p, k);

        CREDO_VERUM(o != NIHIL);
        si (o)
        {
            _oppidum_metiri(p, o, &e);
        }
        piscina_reficere(p, ante);
    }
    imprimere("domus %d, lapideae %d, ultra tabulas %d, longe %d, "
        "triangula ad summum %u\n", (integer)e.domus,
        (integer)e.lapideae, (integer)e.ultra, (integer)e.longe,
        (insignatus integer)e.maxima);
    /* tertia pars tectoria est, series extima in rupe stat */
    CREDO_VERUM(e.lapideae * III > e.domus);
    CREDO_VERUM(e.ultra == ZEPHYRUM);
    CREDO_VERUM(e.longe == ZEPHYRUM);
    CREDO_VERUM(e.hebetes == ZEPHYRUM);
    CREDO_VERUM(e.maxima > ZEPHYRUM && e.maxima < TRIANGULA);
    piscina_destruere(p);
}

interior vacuum
_sectio_eadem (
    CredoContextus* c)
{
    Piscina* p = piscina_generare_dynamicum("oppidum_muri",
        (memoriae_index)XVI * MXXIV * MXXIV);
    Oppidum* o = _oppidum(p, I);
        s32  n = ZEPHYRUM;
        i32  k;

    (vacuum)c;
        per (k = ZEPHYRUM; o && (s32)k < o->aedificiorum && n < VI; k++)
        {
            Statua* a = oppidum_lapides_struere(p, o, NIHIL, NIHIL,
                (s32)k);
            Statua* b = a ? oppidum_lapides_struere(p, o, NIHIL, NIHIL,
                (s32)k) : NIHIL;

            si (a)
            {
                i32 picta = ZEPHYRUM;
                i32 j;

                n++;
                per (j = ZEPHYRUM; j < a->partium; j++)
                {
                    picta += a->partes[j].indicum;
                }
                /* tabulae obscurae non pinguntur */
                CREDO_VERUM(picta > ZEPHYRUM && picta < a->indicum);
                CREDO_VERUM(b && a->verticum == b->verticum
                    && memcmp(a->positiones, b->positiones,
                           (memoriae_index)a->verticum * III
                               * magnitudo(f32)) == ZEPHYRUM);
            }
        }
        CREDO_VERUM(n == VI);
        CREDO_VERUM(!oppidum_lapides_struere(p, o, NIHIL, NIHIL, -I));
        CREDO_VERUM(!oppidum_lapides_struere(p, NIHIL, NIHIL, NIHIL,
            ZEPHYRUM));
        si (o)
        {
            CREDO_VERUM(!oppidum_lapides_struere(p, o, NIHIL, NIHIL,
                o->aedificiorum));
        }
    piscina_destruere(p);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "crusta", _sectio_crusta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "eadem", _sectio_eadem, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("oppidum_muri", SECTIONES);
}
