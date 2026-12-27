/* pulvis_mundus.c - vide pulvis_mundus.h */

#include "pulvis_mundus.h"

vacuum
pulvis_corpus_mundi (
    constans MundusCorpus* q,
             PulvisCorpus* corpus)
{
    corpus->x            = q->x;
    corpus->y            = q->y;
    corpus->z            = q->z;
    corpus->celeritas_y  = q->celeritas_y;
    corpus->in_aere      = q->in_aere;
    corpus->in_solo      = !q->in_aere && !q->fertur
        && (   q->status == MUNDUS_STATUS_QUIES
            || q->status == MUNDUS_STATUS_AMBULAT
            || q->status == MUNDUS_STATUS_CURRIT
            || q->status == MUNDUS_STATUS_DESCENDIT
            || q->status == MUNDUS_STATUS_ICIT);
    commutatio (q->status)
    {
        casus MUNDUS_STATUS_AMBULAT:
            corpus->motus = PULVIS_MOTUS_AMBULAT;
            frange;
        casus MUNDUS_STATUS_CURRIT:
            corpus->motus = PULVIS_MOTUS_CURRIT;
            frange;
        casus MUNDUS_STATUS_ICIT:
            corpus->motus = PULVIS_MOTUS_ICIT;
            frange;
        casus MUNDUS_STATUS_NATAT:
        casus MUNDUS_STATUS_CADIT:
            corpus->motus = PULVIS_MOTUS_NATAT;
            frange;
        ordinarius:
            corpus->motus = PULVIS_MOTUS_ALIUS;
            frange;
    }
}
