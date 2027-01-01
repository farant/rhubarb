/* ambulator_viatores_sermones.c - vide ambulator_viatores_sermones.h */
#include "ambulator_viatores_sermones.h"

/* ordo VIATORIS_* */
hic_manens constans character* constans ARTES[VIATORIS_ACTIONES] = {
    "viator-it",
    "viator-it-ad",
    "viator-it-ab",
    "viator-nocte",
    "viator-moratur",
    "viator-intus",
    "viator-quiescit-area",
    "viator-quiescit-taberna",
    "viator-quiescit-puteus"
};

constans character*
ambulator_viatoris_ars (
    s32 actio)
{
    redde actio >= ZEPHYRUM && actio < (s32)VIATORIS_ACTIONES
        ? ARTES[actio] : "viator";
}

vacuum
ambulator_viatores_sermoni_dare (
             AmbulatorViatores* v,
             AmbulatorSermones* sermones,
                           b32  audiuntur)
{
    SermoHospes hospites[SERMO_HOSPITES_MAXIMI];
            s32 n;
            s32 k;

    per (k = ZEPHYRUM; v && k < (s32)VIATORES_MAXIMI && !audiuntur; k++)
    {
        v->visus[k].loquitur = FALSUM;
    }
    si (!sermones || !sermones->valet)
    {
        redde;
    }
    n = v && v->viatores && audiuntur ? v->viatores->viatorum
        : ZEPHYRUM;
    n = n > (s32)SERMO_HOSPITES_MAXIMI ? (s32)SERMO_HOSPITES_MAXIMI : n;
    per (k = ZEPHYRUM; k < n; k++)
    {
                  AmbulatorViatorVisus* q = &v->visus[k];
            constans AmbulatorViatoris* f = &v->formae[q->forma];

        hospites[k].adest   = q->videtur;
        hospites[k].lingua  = f->corvus ? LINGUA_LATINA
            : LINGUA_IAPONICA;
        hospites[k].ars    = ambulator_viatoris_ars(q->actio);
        hospites[k].x      = q->x;
        hospites[k].y      = q->y;
        hospites[k].z      = q->z;
        hospites[k].scala  = f->scala;
        /* consistit dum linea eius patet */
        q->loquitur = q->videtur && (sermo_vicani_textus(
            &sermones->sermo, (s32)sermones->numerus + k)[ZEPHYRUM]
            != '\0' || sermo_vicani_exspectat(&sermones->sermo,
            (s32)sermones->numerus + k));
    }
    ambulator_sermones_hospites_dare(sermones, hospites, (i32)n);
}
