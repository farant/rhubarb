/* saltator_ludus.c - vide saltator_ludus.h */

#include "saltator_ludus.h"
#include <string.h>

/* pars itineris (0 .. 1 .. 0) gradu dato: polynomium, ne functio
 * bibliothecae in machinis diversis differat */
interior f32
_itineris_pars (
    constans SaltatorRes* res,
                     i32  gradus)
{
    i32 circulus = (i32)(res->periodus
        * (f32)SALTATOR_GRADUS_PER_SECUNDAM + 0.5f);
    f32 t;

    si (circulus == ZEPHYRUM)
    {
        redde 0.0f;
    }
    t = (f32)(gradus % circulus) / (f32)circulus + res->phasis;
    t = t >= 1.0f ? t - 1.0f : t;
    t = t < 0.5f ? t * 2.0f : 2.0f - t * 2.0f;
    redde t * t * (3.0f - 2.0f * t);
}

interior CollisioCapsa
_capsa_rei (
    constans SaltatorRes* res,
                     i32  index,
                     i32  gradus)
{
              f32 pars  = _itineris_pars(res, gradus);
    CollisioGenus genus = res->genus == SALTATOR_SOLIDUM
        ? COLLISIO_SOLIDA : res->genus == SALTATOR_PERVIUM
        ? COLLISIO_PERVIA : COLLISIO_TACTUS;

    redde collisio_capsa(index + I, genus, res->x + res->iter_x * pars,
        res->y + res->iter_y * pars + res->altitudo * 0.5f, 0.0f,
        res->latitudo, res->altitudo, res->profunditas);
}

/* e rebus solidis sursum. VERUM si motus est */
interior b32
_liberare (
    SaltatorLudus* ludus)
{
    SaltatorLusor* l         = &ludus->lusor;
              b32  sublatus  = FALSUM;
              i32  k;
              i32  n;

    per (n = ZEPHYRUM; n < ludus->campus->numerus; n++)
    {
        k = collisio_tactum_quaerere(&l->corpus, ludus->capsae,
            ludus->campus->numerus, COLLISIO_SOLIDA, ZEPHYRUM);
        si (k == COLLISIO_NULLA)
        {
            frange;
        }
        l->corpus.minimum[COLLISIO_Y] =
            ludus->capsae[k].maximum[COLLISIO_Y];
        l->vy     = 0.0f;
        sublatus  = VERUM;
    }
    redde sublatus;
}

interior vacuum
_resurgere (
    SaltatorLudus* ludus)
{
    constans SaltatorRes* res = &ludus->campus->res[ludus->statio];

    saltator_lusor_ponere(&ludus->lusor, res->x, res->y);
    (vacuum)_liberare(ludus);
    saltator_oculus_ponere(&ludus->oculus, &ludus->mores,
        &ludus->lusor);
}

vacuum
saltator_ludus_incipere (
              SaltatorLudus* ludus,
    constans SaltatorCampus* campus,
     constans SaltatorMores* mores)
{
    i32 k;

    memset(ludus, ZEPHYRUM, magnitudo(*ludus));
    ludus->campus  = campus;
    ludus->mores   = *mores;
    ludus->statio  = campus->initium;
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        ludus->capsae[k] = _capsa_rei(&campus->res[k], k, ZEPHYRUM);
        si (campus->res[k].genus == SALTATOR_NUMMUS)
        {
            ludus->nummorum++;
        }
    }
    _resurgere(ludus);
}

b32
saltator_ludus_campum_mutare (
              SaltatorLudus* ludus,
    constans SaltatorCampus* campus)
{
    constans SaltatorCampus* prior = ludus->campus;
              SaltatorMores  mores = ludus->mores;
                        b32  captae[SALTATOR_RES_MAXIMAE];
                        i32  statio = campus->initium;
                        i32  k;
                        i32  j;

    si (ludus->gradus == ZEPHYRUM)
    {
        saltator_ludus_incipere(ludus, campus, &mores);
        redde FALSUM;
    }
    memset(captae, ZEPHYRUM, magnitudo(captae));
    ludus->nummi     = ZEPHYRUM;
    ludus->nummorum  = ZEPHYRUM;
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        constans SaltatorRes* res = &campus->res[k];

        j                 = saltator_campus_quaerere(prior, res->id);
        ludus->capsae[k]  = _capsa_rei(res, k, ludus->gradus);
        si (res->genus == SALTATOR_NUMMUS)
        {
            captae[k] = j < prior->numerus && ludus->captae[j];
            ludus->nummorum++;
            ludus->nummi += captae[k] ? I : ZEPHYRUM;
        }
        si (j == ludus->statio && res->genus == SALTATOR_STATIO)
        {
            statio = k;
        }
    }
    memcpy(ludus->captae, captae, magnitudo(captae));
    ludus->campus                   = campus;
    ludus->statio                   = statio;
    ludus->lusor.corpus.compressum  = FALSUM;
    redde _liberare(ludus);
}

interior vacuum
_vectores_movere (
    SaltatorLudus* ludus)
{
    constans SaltatorCampus* campus = ludus->campus;
              SaltatorLusor* lusor  = &ludus->lusor;
                        i32  solum  = COLLISIO_NULLA;
                        i32  k;

    /* motus soli manet dum MORA MARGINIS currit */
    si (lusor->in_solo)
    {
        solum = collisio_solum(&lusor->corpus, ludus->capsae,
            campus->numerus);
        lusor->vectoris_vx = 0.0f;
        lusor->vectoris_vy = 0.0f;
    }
    alioquin si (lusor->margo <= 0.0f)
    {
        lusor->vectoris_vx = 0.0f;
        lusor->vectoris_vy = 0.0f;
    }
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        CollisioCapsa nova;
                  f32 motus[COLLISIO_AXES];

        si (campus->res[k].periodus <= 0.0f)
        {
            perge;
        }
        nova = _capsa_rei(&campus->res[k], k, ludus->gradus);
        motus[COLLISIO_X] = nova.minimum[COLLISIO_X]
            - ludus->capsae[k].minimum[COLLISIO_X];
        motus[COLLISIO_Y] = nova.minimum[COLLISIO_Y]
            - ludus->capsae[k].minimum[COLLISIO_Y];
        motus[COLLISIO_Z] = 0.0f;
        si (k == solum)
        {
            lusor->vectoris_vx = motus[COLLISIO_X] / SALTATOR_DT;
            lusor->vectoris_vy = motus[COLLISIO_Y] / SALTATOR_DT;
        }
        (vacuum)collisio_capsam_movere(ludus->capsae, campus->numerus,
            k, motus, &ludus->lusor.corpus, I);
        ludus->capsae[k] = nova;
    }
}

/* periculum angustius est quam videtur, numquam minus dimidio */
interior b32
_periculum_tangit (
    constans SaltatorLudus* ludus,
                       i32  index)
{
    CollisioCapsa capsa = ludus->capsae[index];
              f32 l     = (capsa.maximum[COLLISIO_X]
                  - capsa.minimum[COLLISIO_X]) * 0.25f;
              f32 h = (capsa.maximum[COLLISIO_Y]
                  - capsa.minimum[COLLISIO_Y]) * 0.5f;

    l  = l < ludus->mores.venia_periculi ? l
        : ludus->mores.venia_periculi;
    h  = h < ludus->mores.venia_periculi ? h
        : ludus->mores.venia_periculi;
    capsa.minimum[COLLISIO_X]  += l;
    capsa.maximum[COLLISIO_X]  -= l;
    capsa.maximum[COLLISIO_Y]  -= h;
    redde collisio_intersecat(&ludus->lusor.corpus, &capsa);
}

interior i32
_tactus_iudicare (
    SaltatorLudus* ludus)
{
    constans SaltatorCampus* campus   = ludus->campus;
             CollisioCorpus  latum    = ludus->lusor.corpus;
                        f32  venia    = ludus->mores.venia_nummi;
                        i32  vexilla  = ZEPHYRUM;
                        i32  k        = ZEPHYRUM;

    latum.minimum[COLLISIO_X]  -= venia;
    latum.minimum[COLLISIO_Y]  -= venia;
    latum.mensura[COLLISIO_X]  += venia * 2.0f;
    latum.mensura[COLLISIO_Y]  += venia * 2.0f;
    dum ((k = collisio_tactum_quaerere(&latum, ludus->capsae,
        campus->numerus, COLLISIO_TACTUS, k)) != COLLISIO_NULLA)
    {
        SaltatorGenus genus = campus->res[k].genus;

        si (   genus != SALTATOR_NUMMUS
            && !collisio_intersecat(&ludus->lusor.corpus,
                &ludus->capsae[k]))
        {
            k++;
            perge;
        }
        si (genus == SALTATOR_NUMMUS && !ludus->captae[k])
        {
            ludus->captae[k] = VERUM;
            ludus->nummi++;
            vexilla |= SALTATOR_CEPIT;
        }
        si (genus == SALTATOR_STATIO && ludus->statio != k)
        {
            ludus->statio  = k;
            vexilla        |= SALTATOR_STETIT;
        }
        si (   genus == SALTATOR_PERICULUM
            && _periculum_tangit(ludus, k))
        {
            vexilla |= SALTATOR_MORTUUS;
        }
        si (genus == SALTATOR_META)
        {
            vexilla |= SALTATOR_VICIT;
        }
        k++;
    }
    redde vexilla;
}

i32
saltator_ludus_gradi (
                SaltatorLudus* ludus,
    constans SaltatorVoluntas* voluntas,
                          f32  dimidium)
{
    constans SaltatorCampus* campus = ludus->campus;
             CollisioCorpus* corpus = &ludus->lusor.corpus;
           SaltatorVoluntas  quies;
                        i32  vexilla = ZEPHYRUM;

    memset(&quies, ZEPHYRUM, magnitudo(quies));
    ludus->gradus++;
    _vectores_movere(ludus);
    si (saltator_lusor_gradi(&ludus->lusor, &ludus->mores,
        ludus->vicit ? &quies : voluntas, ludus->capsae,
        campus->numerus, SALTATOR_DT))
    {
        vexilla |= SALTATOR_SALUIT;
    }
    /* fines campi parietes sunt */
    si (corpus->minimum[COLLISIO_X] < campus->sinister)
    {
        corpus->minimum[COLLISIO_X] = campus->sinister;
    }
    si (corpus->minimum[COLLISIO_X] > campus->dexter
        - SALTATOR_LUSORIS_LATITUDO)
    {
        corpus->minimum[COLLISIO_X] = campus->dexter
            - SALTATOR_LUSORIS_LATITUDO;
    }
    vexilla |= _tactus_iudicare(ludus);
    si (   corpus->compressum
        || corpus->minimum[COLLISIO_Y] < campus->imum)
    {
        vexilla |= SALTATOR_MORTUUS;
    }
    si (ludus->vicit)
    {
        vexilla &= ~(i32)(SALTATOR_MORTUUS | SALTATOR_VICIT);
    }
    si (vexilla & SALTATOR_VICIT)
    {
        ludus->vicit  = VERUM;
        vexilla       &= ~(i32)SALTATOR_MORTUUS;
    }
    si (vexilla & SALTATOR_MORTUUS)
    {
        ludus->mortes++;
        _resurgere(ludus);
    }
    saltator_oculus_gradi(&ludus->oculus, &ludus->mores, &ludus->lusor,
        campus->sinister, campus->dexter, dimidium, SALTATOR_DT);
    redde vexilla;
}

vacuum
saltator_ludus_gradum_ponere (
    SaltatorLudus* ludus,
              i32  gradus)
{
    i32 k;

    ludus->gradus = gradus;
    per (k = ZEPHYRUM; k < ludus->campus->numerus; k++)
    {
        si (ludus->campus->res[k].periodus > 0.0f)
        {
            ludus->capsae[k] = _capsa_rei(&ludus->campus->res[k], k,
                gradus);
        }
    }
}

vacuum
saltator_ludus_restituere (
    SaltatorLudus* ludus,
     constans b32* captae,
              i32  statio,
              i32  gradus,
              i32  mortes)
{
    constans SaltatorCampus* campus = ludus->campus;
                        i32  k;

    ludus->nummi = ZEPHYRUM;
    per (k = ZEPHYRUM; k < campus->numerus; k++)
    {
        ludus->captae[k] = captae[k]
            && campus->res[k].genus == SALTATOR_NUMMUS;
        ludus->nummi += ludus->captae[k] ? I : ZEPHYRUM;
    }
    ludus->statio = statio < campus->numerus ? statio
        : campus->initium;
    ludus->mortes = mortes;
    saltator_ludus_gradum_ponere(ludus, gradus);
    _resurgere(ludus);
}

vacuum
saltator_ludus_rei_locus (
    constans SaltatorLudus* ludus,
                       i32  index,
                       f32* x,
                       f32* pes)
{
    constans CollisioCapsa* capsa = &ludus->capsae[index];

    *x    = (capsa->minimum[COLLISIO_X] + capsa->maximum[COLLISIO_X])
        * 0.5f;
    *pes  = capsa->minimum[COLLISIO_Y];
}

interior i32
_miscere (
                i32  sigillum,
    constans vacuum* datum,
     memoriae_index  mensura)
{
    constans insignatus character* o =
        (constans insignatus character*)datum;
                   memoriae_index k;

    per (k = ZEPHYRUM; k < mensura; k++)
    {
        sigillum = (sigillum ^ o[k]) * 16777619u;
    }
    redde sigillum;
}

i32
saltator_ludus_sigillum (
    constans SaltatorLudus* ludus)
{
    /* structurae omnes ex f32 et i32 solis sunt: sine lacunis */
    i32 s = 2166136261u;
    i32 n = ludus->campus->numerus;

    s = _miscere(s, &ludus->lusor, magnitudo(ludus->lusor));
    s = _miscere(s, &ludus->oculus, magnitudo(ludus->oculus));
    s = _miscere(s, ludus->capsae, n * magnitudo(CollisioCapsa));
    s = _miscere(s, ludus->captae, n * magnitudo(b32));
    s = _miscere(s, &ludus->gradus, magnitudo(i32));
    s = _miscere(s, &ludus->statio, magnitudo(i32));
    s = _miscere(s, &ludus->mortes, magnitudo(i32));
    redde _miscere(s, &ludus->vicit, magnitudo(b32));
}
