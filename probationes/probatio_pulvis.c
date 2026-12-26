/* probatio_pulvis.c - pulvis sub pedibus: gressus, descensus, ictus,
 * natatio; persona absens; pulvis nullus */

#include "latina.h"
#include "credo.h"
#include "pulvis.h"
#include <string.h>

/* corpus ambulans per @vias ut in quoque quadro 0.2 unitates eat;
 * redde particulas vivas statim post quadrum ultimum */
interior vacuum
_ambulare (
          Pulvis* p,
    MundusCorpus* q,
             s32  genus,
             i32  quadra)
{
    i32 k;

    per (k = ZEPHYRUM; k < quadra; k++)
    {
        q->x += 0.2f;
        (vacuum)pulvis_curare(p, q, genus, 5.0f, 0.0f, XVI);
    }
}

interior vacuum
_corpus_parare (
    MundusCorpus* q)
{
    memset(q, ZEPHYRUM, magnitudo(*q));
    q->y       = 2.0f;
    q->status  = MUNDUS_STATUS_AMBULAT;
}

interior vacuum
_sectio_gressus (
    CredoContextus* c)
{
           Pulvis p;
     MundusCorpus q;
    ParticulaVisa visa;
              i32 ambulans;

    _corpus_parare(&q);
    CREDO_VERUM (pulvis_initiare(&p, c->piscina));

    CREDO_GRADUS("quadrum primum locum notat, nihil emittit");
    CREDO_FALSUM (pulvis_curare(&p, &q, PULVIS_TERRA, 5.0f, 0.0f, XVI));
    CREDO_VERUM (p.valet);

    CREDO_GRADUS("una unitas ambulata: gressus unus, particulae duae");
    _ambulare(&p, &q, PULVIS_TERRA, V);
    ambulans = particulae_numerus(p.particulae);
    CREDO_AEQUALIS_I32 (ambulans, II);
    CREDO_VERUM (particulae_legere(p.particulae, ZEPHYRUM, &visa));
    CREDO_AEQUALIS_S32 (visa.genus, PULVIS_TERRA);

    CREDO_GRADUS("currens plures emittit");
    CREDO_VERUM (pulvis_initiare(&p, c->piscina));
    q.status = MUNDUS_STATUS_CURRIT;
    (vacuum)pulvis_curare(&p, &q, PULVIS_NIX, 5.0f, 0.0f, XVI);
    _ambulare(&p, &q, PULVIS_NIX, VII);
    CREDO_AEQUALIS_I32 (particulae_numerus(p.particulae), IV);

    CREDO_GRADUS("saltus loci (quattuor unitates) nihil emittit");
    CREDO_VERUM (pulvis_initiare(&p, c->piscina));
    (vacuum)pulvis_curare(&p, &q, PULVIS_NIX, 5.0f, 0.0f, XVI);
    q.x += 40.0f;
    CREDO_FALSUM (pulvis_curare(&p, &q, PULVIS_NIX, 5.0f, 0.0f, XVI));

    CREDO_GRADUS("sub tecto status obliviscitur");
    (vacuum)pulvis_curare(&p, NIHIL, PULVIS_NIX, 5.0f, 0.0f, XVI);
    CREDO_FALSUM (p.valet);
}

interior vacuum
_sectio_eventa (
    CredoContextus* c)
{
           Pulvis p;
     MundusCorpus q;
    ParticulaVisa visa;

    CREDO_GRADUS("descensus: anulus, eo maior quo altior casus");
    _corpus_parare(&q);
    CREDO_VERUM (pulvis_initiare(&p, c->piscina));
    q.status       = MUNDUS_STATUS_CADIT;
    q.in_aere      = VERUM;
    q.celeritas_y  = -5.0f;
    (vacuum)pulvis_curare(&p, &q, PULVIS_SAXUM, 5.0f, 0.0f, XVI);
    q.status   = MUNDUS_STATUS_DESCENDIT;
    q.in_aere  = FALSUM;
    (vacuum)pulvis_curare(&p, &q, PULVIS_SAXUM, 5.0f, 0.0f, XVI);
    CREDO_AEQUALIS_I32 (particulae_numerus(p.particulae), XIV);

    CREDO_GRADUS("ictus: decem, semel");
    _corpus_parare(&q);
    CREDO_VERUM (pulvis_initiare(&p, c->piscina));
    (vacuum)pulvis_curare(&p, &q, PULVIS_TERRA, 5.0f, 0.0f, XVI);
    q.status = MUNDUS_STATUS_ICIT;
    (vacuum)pulvis_curare(&p, &q, PULVIS_TERRA, 5.0f, 0.0f, XVI);
    (vacuum)pulvis_curare(&p, &q, PULVIS_TERRA, 5.0f, 0.0f, XVI);
    CREDO_AEQUALIS_I32 (particulae_numerus(p.particulae), X);

    CREDO_GRADUS("natans guttas in superficie emittit, in terra nihil");
    _corpus_parare(&q);
    CREDO_VERUM (pulvis_initiare(&p, c->piscina));
    q.status = MUNDUS_STATUS_NATAT;
    (vacuum)pulvis_curare(&p, &q, PULVIS_AQUA, 5.0f, 0.0f, XVI);
    _ambulare(&p, &q, PULVIS_TERRA, IX);
    CREDO_AEQUALIS_I32 (particulae_numerus(p.particulae), ZEPHYRUM);
    _ambulare(&p, &q, PULVIS_AQUA, IX);
    CREDO_AEQUALIS_I32 (particulae_numerus(p.particulae), II);
    CREDO_VERUM (particulae_legere(p.particulae, ZEPHYRUM, &visa));
    CREDO_AEQUALIS_S32 (visa.genus, PULVIS_AQUA);
    CREDO_VERUM (visa.y > 4.9f);
}

interior vacuum
_sectio_genus (
    CredoContextus* c)
{
    f32 terra[III];
    f32 harena[III];
    f32 saxum[III];

    (vacuum)c;
    terra[ZEPHYRUM]   = 150.0f;
    terra[I]          = 120.0f;
    terra[II]         = 80.0f;
    harena[ZEPHYRUM]  = 230.0f;
    harena[I]         = 215.0f;
    harena[II]        = 170.0f;
    saxum[ZEPHYRUM]   = 185.0f;
    saxum[I]          = 188.0f;
    saxum[II]         = 190.0f;
    CREDO_AEQUALIS_S32 (pulvis_genus_proximum(terra), PULVIS_TERRA);
    CREDO_AEQUALIS_S32 (pulvis_genus_proximum(harena), PULVIS_HARENA);
    CREDO_AEQUALIS_S32 (pulvis_genus_proximum(saxum), PULVIS_SAXUM);
}

interior vacuum
_sectio_locare (
    CredoContextus* c)
{
          Pulvis p;
    MundusCorpus q;
    StatuaLocata locatae[VIII];

    CREDO_GRADUS("structura vacua: nihil fit, nihil pingitur");
    memset(&p, ZEPHYRUM, magnitudo(p));
    _corpus_parare(&q);
    CREDO_FALSUM (pulvis_curare(&p, &q, PULVIS_TERRA, 5.0f, 0.0f, XVI));
    CREDO_AEQUALIS_I32 (pulvis_locare(&p, locatae, VIII), ZEPHYRUM);
    CREDO_FALSUM (pulvis_initiare(&p, NIHIL));
    CREDO_VERUM (p.particulae == NIHIL);

    CREDO_GRADUS("vivae locantur, capacitas tenetur, summa notatur");
    CREDO_VERUM (pulvis_initiare(&p, c->piscina));
    (vacuum)pulvis_curare(&p, &q, PULVIS_HARENA, 5.0f, 0.0f, XVI);
    _ambulare(&p, &q, PULVIS_HARENA, XV);
    CREDO_AEQUALIS_I32 (pulvis_locare(&p, locatae, VIII), VI);
    CREDO_VERUM (locatae[ZEPHYRUM].statua == p.statuae[PULVIS_HARENA]);
    CREDO_VERUM (locatae[ZEPHYRUM].matrices
        == p.matrices[PULVIS_HARENA]);
    CREDO_AEQUALIS_I32 (pulvis_locare(&p, locatae, II), II);
    CREDO_AEQUALIS_I32 (p.picta, II);
    CREDO_AEQUALIS_I32 (p.maxima, VI);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "gressus", _sectio_gressus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "eventa", _sectio_eventa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "genus", _sectio_genus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "locare", _sectio_locare, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("pulvis", SECTIONES);
}
