/* heros_vestiarium.c - vide heros_vestiarium.h */

#include "heros_vestiarium.h"
#include "heros.h"
#include <math.h>
#include <string.h>

#define IMA            0.2f
#define GRADUS         0.1f
#define PARTES_LATERIS VI       /* puncta in quoque latere trianguli */
#define COXAE_Y        1.60f    /* supra: vestis corpori adhaeret */
#define HUMERI_Y       2.30f    /* supra: corpus ad collum contrahitur */
#define SPATIUM        0.045f   /* inter cutem et pannum, minimum */
#define AMBITUS_MINIMUS  0.15f
#define RATIO_MINIMA   0.70f
#define RATIO_MAXIMA   1.80f
#define PILLEI_MAXIMUS 1.30f
#define FISSURA        0.40f    /* tangens: angustior fissura non est */
#define INTUS_Z        0.10f    /* axi cruris quam prope, ut braca sit */
#define MEDIA_Z        0.26f
#define CAMPANA        0.66f    /* dimidia latitudo */


/* ==================================================
 * Mensura
 * ================================================== */

interior f32
_fascia (
    f32 y)
{
    f32 t = (y - IMA) / GRADUS;

    redde t < 0.0f ? 0.0f : t > (f32)(HEROS_FASCIAE - I)
        ? (f32)(HEROS_FASCIAE - I) : t;
}

interior vacuum
_augere (
    f32* v,
    f32  x)
{
    si (x > *v)
    {
        *v = x;
    }
}

/* fasciae in quas nihil cecidit proximam sequuntur */
interior vacuum
_implere (
    f32* v)
{
    i32 k;

    per (k = I; k < HEROS_FASCIAE; k++)
    {
        si (v[k] <= 0.0f)
        {
            v[k] = v[k - I];
        }
    }
    per (k = HEROS_FASCIAE - I; k > ZEPHYRUM; k--)
    {
        si (v[k - I] <= 0.0f)
        {
            v[k - I] = v[k];
        }
    }
}

interior StereometriaVector
_sedes_nodi (
    constans Statua* statua,
                i32  nodus)
{
    StereometriaVector r = statua->nodi[nodus].translatio;
                   s32 p = statua->nodi[nodus].parens;

    dum (p >= ZEPHYRUM)
    {
        r = stereometria_addere(r, statua->nodi[p].translatio);
        p = statua->nodi[p].parens;
    }
    redde r;
}

interior StereometriaVector
_vertex (
      constans Statua* statua,
                  i32  index,
   StereometriaVector  sedes)
{
    constans f32* v = statua->positiones + (memoriae_index)III
        * statua->indices[index];

    redde stereometria_addere(stereometria_vector(v[ZEPHYRUM], v[I],
        v[II]), sedes);
}

/* corpus duobus cruribus quadratius est quam vestis rotunda: quanto
 * altior ellipsis esse debet ut punctum ad  intra sit */
interior f32
_ellipsis (
    f32 x,
    f32 latus)
{
    f32 t = x / (latus + SPATIUM);

    redde 1.0f / (f32)sqrt((f64)(1.0f - (t * t > 0.75f ? 0.75f
        : t * t)));
}

interior vacuum
_ambitum_percurrere (
       HerosAmbitus* a,
    constans Statua* statua,
                b32  vestis,
                b32  iterum)
{
    hic_manens constans i32 CORPORIS[VI] = {
        HEROIS_CORPUS, HEROIS_CRUS_SINISTRUM, HEROIS_CRUS_DEXTRUM,
            HEROIS_TIBIA_SINISTRA, HEROIS_TIBIA_DEXTRA, HEROIS_CORPUS
    };
    hic_manens constans i32 VESTIS[VI] = {
        HEROIS_CORPUS, HEROIS_LACINIA_SINISTRA, HEROIS_LACINIA_DEXTRA,
            HEROIS_STOLA_ANTERIOR, HEROIS_STOLA_POSTERIOR,
            HEROIS_CORPUS
    };
    constans i32* articuli = vestis ? VESTIS : CORPORIS;
             i32  n;
             i32  k;
             i32  j;
             i32  q;
             i32  t;

    si (!statua || statua->nodorum != (i32)HEROIS_ARTICULI)
    {
        redde;
    }
    per (n = ZEPHYRUM; n < V; n++)
    {
                       s32  rete   = statua->nodi[articuli[n]].rete;
        StereometriaVector  sedes  = _sedes_nodi(statua, articuli[n]);
       constans StatuaRete* r;

        si (rete < ZEPHYRUM)
        {
            perge;
        }
        r = &statua->retia[rete];
        per (k = r->pars_prima; k < r->pars_prima + r->partium; k++)
        {
            constans StatuaPars* p = &statua->partes[k];

            per (j = ZEPHYRUM; j < p->indicum; j++)
            {
                i32 alter = j % III == II ? j - II : j + I;
                StereometriaVector u = _vertex(statua, p->index_primus
                    + j, sedes);
                StereometriaVector v = _vertex(statua, p->index_primus
                    + alter, sedes);

                per (q = ZEPHYRUM; q < PARTES_LATERIS; q++)
                {
                    StereometriaVector w = stereometria_miscere(u, v,
                        (f32)q / (f32)PARTES_LATERIS);

                    t = (i32)(_fascia(w.y) + 0.5f);
                    si (!iterum)
                    {
                        _augere(&a->latus[t], w.x < 0.0f ? -w.x : w.x);
                        perge;
                    }
                    w.z *= _ellipsis(w.x, a->latus[t]);
                    _augere(&a->ante[t], w.z);
                    _augere(&a->retro[t], -w.z);
                }
            }
        }
    }
    si (!iterum)
    {
        _implere(a->latus);
        redde;
    }
    _implere(a->ante);
    _implere(a->retro);
}

vacuum
heros_ambitum_metiri (
       HerosAmbitus* a,
    constans Statua* statua,
                b32  vestis)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    _ambitum_percurrere(a, statua, vestis, FALSUM);
    _ambitum_percurrere(a, statua, vestis, VERUM);
}


/* ==================================================
 * Aptatio
 * ================================================== */

interior f32
_ratio (
    f32 y,
    f32 vestis,
    f32 scissa,
    f32 nova)
{
    f32 spatium  = vestis - scissa;
    f32 meta     = vestis;

    si (   vestis < AMBITUS_MINIMUS || scissa < AMBITUS_MINIMUS
        || nova < AMBITUS_MINIMUS)
    {
        redde 1.0f;
    }
    si (spatium < SPATIUM)
    {
        spatium = spatium < SPATIUM * 0.5f ? SPATIUM * 0.5f : spatium;
    }
    alioquin si (nova > scissa)
    {
        /* vestis iam laxa minus augetur */
        spatium = SPATIUM;
    }
    si (nova > scissa)
    {
        meta = nova + spatium > vestis ? nova + spatium : vestis;
    }
    alioquin si (y > COXAE_Y)
    {
        meta = nova + spatium < vestis ? nova + spatium : vestis;
    }
    meta /= vestis;
    redde meta < RATIO_MINIMA ? RATIO_MINIMA : meta > RATIO_MAXIMA
        ? RATIO_MAXIMA : meta;
}

interior vacuum
_rationes (
              f32* exitus,
     constans f32* vestis,
     constans f32* scissa,
     constans f32* nova)
{
    f32 cruda[HEROS_FASCIAE];
    i32 summa = (i32)(_fascia(HUMERI_Y) + 0.5f);
    i32 k;

    per (k = ZEPHYRUM; k < HEROS_FASCIAE; k++)
    {
        i32 j = k > summa ? summa : k;

        cruda[k] = _ratio(IMA + GRADUS * (f32)j, vestis[j], scissa[j],
            nova[j]);
    }
    /* vicinae latiori cedunt, deinde leniuntur: nulla plica */
    per (k = ZEPHYRUM; k < HEROS_FASCIAE; k++)
    {
        exitus[k] = cruda[k];
        si (k && cruda[k - I] > exitus[k])
        {
            exitus[k] = cruda[k - I];
        }
        si (k + I < HEROS_FASCIAE && cruda[k + I] > exitus[k])
        {
            exitus[k] = cruda[k + I];
        }
    }
    memcpy(cruda, exitus, magnitudo(cruda));
    per (k = I; k + I < HEROS_FASCIAE; k++)
    {
        exitus[k] = (cruda[k - I] + cruda[k] * 2.0f + cruda[k + I])
            * 0.25f;
    }
}

vacuum
heros_vestem_aptare (
              HerosAptatio* a,
     constans HerosAmbitus* vestis,
     constans HerosAmbitus* scissa,
     constans HerosAmbitus* nova,
      constans HerosCorpus* corpus)
{
    a->vultus_y  = 0.0f;
    a->vultus_z  = 0.0f;
    a->capitis   = 1.0f;
    a->corpus    = corpus;
    _rationes(a->ratio.latus, vestis->latus, scissa->latus,
        nova->latus);
    _rationes(a->ratio.ante, vestis->ante, scissa->ante, nova->ante);
    _rationes(a->ratio.retro, vestis->retro, scissa->retro,
        nova->retro);
}

interior f32
_inter (
    constans f32* v,
             f32  y)
{
    f32 t = _fascia(y);
    i32 k = (i32)t;

    si (k + I >= HEROS_FASCIAE)
    {
        redde v[HEROS_FASCIAE - I];
    }
    redde v[k] + (v[k + I] - v[k]) * (t - (f32)k);
}


/* ==================================================
 * Caput
 * ================================================== */

vacuum
heros_vultum_metiri (
        HerosVultus* v,
    constans Statua* statua)
{
    f32 ima    = 1000.0f;
    f32 summa  = -1000.0f;
    i32 gradus;
    i32 n;

    memset(v, ZEPHYRUM, magnitudo(*v));
    si (   !statua || statua->nodorum != (i32)HEROIS_ARTICULI
        || !heros_nodus_pingitur(statua, (i32)HEROIS_OCULUS_SINISTER)
        || !heros_nodus_pingitur(statua, (i32)HEROIS_CAPUT))
    {
        redde;
    }
    v->adest = VERUM;
    per (n = ZEPHYRUM; n < II; n++)
    {
                       i32 nodus = n ? (i32)HEROIS_CAPUT
                           : (i32)HEROIS_OCULUS_SINISTER;
        StereometriaVector  sedes = _sedes_nodi(statua, nodus);
      constans StatuaRete* r = &statua->retia[statua->nodi[nodus].rete];
                       i32  k;
                       i32  j;
                       i32  q;

        per (k = r->pars_prima; k < r->pars_prima + r->partium; k++)
        {
            constans StatuaPars* p = &statua->partes[k];

            per (j = ZEPHYRUM; j < p->indicum; j++)
            {
                StereometriaVector a = _vertex(statua, p->index_primus
                    + j, sedes);
                StereometriaVector b = _vertex(statua, p->index_primus
                    + (j % III == II ? j - II : j + I), sedes);

                si (!n)
                {
                    ima    = a.y < ima ? a.y : ima;
                    summa  = a.y > summa ? a.y : summa;
                    _augere(&v->oculi_z, a.z);
                    perge;
                }
                per (q = ZEPHYRUM; q < PARTES_LATERIS; q++)
                {
                    StereometriaVector w = stereometria_miscere(a, b,
                        (f32)q / (f32)PARTES_LATERIS);
                    f32 t = (w.y - v->oculi_y - 0.10f) / GRADUS;

                    gradus = t < 0.0f ? HEROS_FRONTIS_GRADUS : (i32)t;
                    si (gradus < HEROS_FRONTIS_GRADUS)
                    {
                        _augere(&v->frons[gradus], w.x < 0.0f ? -w.x
                            : w.x);
                    }
                }
            }
        }
        v->oculi_y = n ? v->oculi_y : (ima + summa) * 0.5f;
    }
}

vacuum
heros_pilleum_aptare (
             HerosAptatio* a,
     constans HerosVultus* scissus,
     constans HerosVultus* novus,
     constans HerosCorpus* corpus)
{
    i32 k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->corpus   = corpus;
    a->capitis  = 1.0f;
    si (!scissus->adest || !novus->adest)
    {
        redde;
    }
    a->vultus_y = novus->oculi_y - scissus->oculi_y;
    a->vultus_z = novus->oculi_z - scissus->oculi_z;
    per (k = ZEPHYRUM; k < HEROS_FRONTIS_GRADUS; k++)
    {
        si (scissus->frons[k] > AMBITUS_MINIMUS)
        {
            _augere(&a->capitis, novus->frons[k] / scissus->frons[k]);
        }
    }
    si (a->capitis > PILLEI_MAXIMUS)
    {
        a->capitis = PILLEI_MAXIMUS;
    }
}

interior StereometriaVector
_trahere (
    constans HerosAmbitus* r,
       StereometriaVector  p)
{
    StereometriaVector q = p;

    q.x = p.x * _inter(r->latus, p.y);
    q.z = p.z * _inter(p.z < 0.0f ? r->retro : r->ante, p.y);
    redde q;
}

StereometriaVector
heros_aptatio_deformator (
        constans vacuum* ctx,
                    s32  articulus,
     StereometriaVector  punctum)
{
    constans HerosAptatio* a = (constans HerosAptatio*)ctx;
       StereometriaVector  p = punctum;

    commutatio (articulus)
    {
        casus HEROIS_CORPUS:
        casus HEROIS_LACINIA_SINISTRA:
        casus HEROIS_LACINIA_DEXTRA:
        casus HEROIS_STOLA_ANTERIOR:
        casus HEROIS_STOLA_POSTERIOR:
            p = _trahere(&a->ratio, punctum);
            frange;
        casus HEROIS_SARCINA:
        casus HEROIS_SACCUS:
        casus HEROIS_PATINA:
        casus HEROIS_BACULUM_SARCINAE:
        casus HEROIS_FOCALE:
        casus HEROIS_PERA:
        {
            /* totum cum sarcina: ne partes inter se discedant */
            StereometriaVector l = heros_articuli_locus(
                articulus == (s32)HEROIS_FOCALE
                    || articulus == (s32)HEROIS_PERA ? (i32)articulus
                    : (i32)HEROIS_SARCINA);

            p = stereometria_addere(p, stereometria_subtrahere(
                _trahere(&a->ratio, l), l));
            frange;
        }
        casus HEROIS_PERSPICILLA:
            p.y  += a->vultus_y;
            p.z  += a->vultus_z;
            frange;
        casus HEROIS_PILLEUS:
        casus HEROIS_PETASI_APEX:
            p.x  *= a->capitis;
            p.y  += a->vultus_y;
            p.z  *= a->capitis;
            frange;
        ordinarius:
            frange;
    }
    redde a->corpus && !a->corpus->commune
        ? heros_corpus_punctum(a->corpus, articulus, p) : p;
}

f32
heros_aptatio_coxarum (
    constans HerosAptatio* a)
{
    redde _inter(a->ratio.latus, COXAE_Y);
}

b32
heros_vestis_est (
    constans character* titulus)
{
    hic_manens constans character* constans TITULI[] = {
        "vestis", "tunica", "collare", "sibilus", "funes", "focale",
            "sarcina", "pera", "instrumenta"
    };
    i32 k;

    per (k = ZEPHYRUM; k < (i32)(magnitudo(TITULI)
        / magnitudo(TITULI[ZEPHYRUM])); k++)
    {
        si (strcmp(titulus, TITULI[k]) == ZEPHYRUM)
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

b32
heros_capitis_est (
    constans character* titulus)
{
    redde strcmp(titulus, "pilleus") == ZEPHYRUM
        || strcmp(titulus, "perspicilla") == ZEPHYRUM;
}


/* ==================================================
 * Agnitio
 * ================================================== */

vacuum
heros_vestem_agnoscere (
        HerosVestisForma* v,
         constans Statua* statua,
    constans HerosCorpus* corpus)
{
    f32 ima  = 1000.0f;
    f32 lata[II];
    b32 intus  = FALSUM;
    b32 ante   = FALSUM;
    i32 n;
    i32 k;
    i32 j;

    memset(v, ZEPHYRUM, magnitudo(*v));
    lata[ZEPHYRUM] = lata[I] = 0.0f;
    si (statua->nodorum != (i32)HEROIS_ARTICULI)
    {
        redde;
    }
    v->stola = heros_nodus_pingitur(statua,
        (i32)HEROIS_STOLA_ANTERIOR);
    per (n = ZEPHYRUM; n < II; n++)
    {
                       i32  nodus = (i32)HEROIS_LACINIA_SINISTRA + n;
        StereometriaVector  sedes = corpus->loci[nodus];
       constans StatuaRete* r;

        si (!heros_nodus_pingitur(statua, nodus))
        {
            perge;
        }
        v->adest  = VERUM;
        r         = &statua->retia[statua->nodi[nodus].rete];
        per (k = r->pars_prima; k < r->pars_prima + r->partium; k++)
        {
            constans StatuaPars* p = &statua->partes[k];

            per (j = ZEPHYRUM; j < p->indicum; j++)
            {
                constans f32* q = statua->positiones
                    + (memoriae_index)III
                        * statua->indices[p->index_primus + j];
                f32 x = q[ZEPHYRUM] / corpus->scala + sedes.x;
                f32 y = q[I] / corpus->scala + sedes.y;
                f32 z = q[II] / corpus->scala + sedes.z;

                ima = y < ima ? y : ima;
                /* lacinia latus corporis tegit, braca et interius crus */
                si (   y < corpus->coxa_y && z < INTUS_Z && z > -INTUS_Z
                    && (n ? -x : x) < corpus->loci[
                        HEROIS_CRUS_SINISTRUM].x * 0.5f)
                {
                    intus = VERUM;
                }
                /* ante et post corpus medium: vestis, non crus */
                si (   y < corpus->coxa_y && (n ? -x : x) < 0.03f
                    && (z > MEDIA_Z || z < -MEDIA_Z))
                {
                    ante = VERUM;
                }
                si (z > 0.0f && x < z * FISSURA && x > -z * FISSURA)
                {
                    v->clausa = VERUM;
                }
                si (y > corpus->coxa_y + 0.35f)
                {
                    _augere(&lata[n], x < 0.0f ? -x : x);
                }
            }
        }
    }
    si (   intus && !ante && !v->stola
        && ima < corpus->talus_y + (corpus->coxa_y
        - corpus->talus_y) * 0.45f)
    {
        memset(v, ZEPHYRUM, magnitudo(*v));
        v->bracae = VERUM;
        redde;
    }
    /* pera ab uno latere pendens non numeratur */
    v->latitudo = lata[ZEPHYRUM] < lata[I] ? lata[ZEPHYRUM] : lata[I];
    v->longa   = v->adest && ima < corpus->talus_y
        + (corpus->coxa_y - corpus->talus_y) * 0.45f;
    /* vestis tam lata ut campana pendet: tota simul movetur */
    v->clausa  = v->clausa || v->stola || v->latitudo > CAMPANA;
}
