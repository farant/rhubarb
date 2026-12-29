/* harena_descensus_pictura.c - vide harena_descensus_pictura.h */

#include "harena_descensus_pictura.h"
#include <math.h>
#include <string.h>

/* duo: ultra distantiam hanc oculus recedit */
#define RECESSUS_AB   7.0f
#define RECESSUS_PER  0.05f

b32
harena_descensus_picturam_creare (
    HarenaDescensusPictura* p,
                   Piscina* piscina,
             HarenaPictura* pictura,
             StatuaPictrix* pictrix,
        HarenaGigasPictura* gigantis)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->pictura      = pictura;
    p->pictrix      = pictrix;
    p->gigantis     = gigantis;
    p->hypogei      = harena_hypogeum_pictura_creare(piscina);
    p->mercium      = harena_merces_pictura_creare(piscina);
    p->iactuum      = harena_iactus_pictura_creare(piscina);
    p->elementorum  = harena_elementa_pictura_creare(piscina);
    p->saltus       = harena_saltus_pictura_creare(piscina);
    p->carrus       = harena_carrus_pictura_creare(piscina);
    redde pictura && gigantis && p->hypogei && p->mercium && p->saltus
        && p->carrus && p->iactuum && p->elementorum;
}

/* solum et, si adest, gigas eius */
interior vacuum
_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaDescensusPictura* p = (HarenaDescensusPictura*)datum;
   constans HarenaHypogeum* h = &p->descensus->hypogeum;

    harena_hypogeum_locare(p->hypogei, index, mundi);
    harena_merces_locare(p->mercium, &p->descensus->merces, h, index,
        mundi);
    harena_iactus_locare(p->iactuum, &p->descensus->iactus, index,
        mundi);
    harena_elementa_locare(p->elementorum, &p->descensus->elementa, h,
        p->descensus->iactus.agitur ? &p->descensus->iactus.missilia
            : NIHIL, p->pugna, index, mundi,
        harena_iactus_pars(&p->descensus->iactus, mundi));
    si (p->gigas_pingitur && harena_hypogeum_patet(h, h->solum.arena))
    {
        harena_gigas_locare(p->gigantis, index, mundi);
    }
}

b32
harena_descensus_picturam_locare (
      HarenaDescensusPictura* p,
    constans HarenaDescensus* d)
{
    p->descensus       = d;
    p->gigas_pingitur  = FALSUM;
    harena_gigas_picturam_dimittere(p->gigantis, p->pictura);
    si (d->in_carro)
    {
        harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
        si (!harena_carrus_picturam_incipere(p->carrus, p->pictrix,
            d->carrus))
        {
            redde FALSUM;
        }
        harena_picturam_locum_ponere(p->pictura, harena_carrus_locare,
            p->carrus);
        redde VERUM;
    }
    harena_carrus_picturam_dimittere(p->carrus, p->pictrix);
    si (d->in_saltu)
    {
        si (!harena_saltus_picturam_incipere(p->saltus, p->pictrix,
            d->saltus))
        {
            redde FALSUM;
        }
        harena_picturam_locum_ponere(p->pictura, harena_saltus_locare,
            p->saltus);
        redde VERUM;
    }
    harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
    harena_picturam_locum_ponere(p->pictura, _locare, p);
    harena_picturam_a_latere(p->pictura, NIHIL);
    harena_hypogeum_picturam_incipere(p->hypogei, &d->hypogeum);
    redde VERUM;
}

vacuum
harena_descensus_picturam_gradui (
    HarenaDescensusPictura* p,
            constans Pugna* pugna)
{
    p->pugna = pugna;
    si (p->descensus->in_saltu)
    {
        harena_saltus_picturam_gradui(p->saltus);
        redde;
    }
    si (p->descensus->in_carro)
    {
        harena_carrus_picturam_gradui(p->carrus);
        redde;
    }
    harena_hypogeum_picturam_gradui(p->hypogei,
        &p->descensus->hypogeum);
    harena_iactus_picturam_gradui(&p->descensus->iactus, p->pictura);
    harena_elementa_picturam_gradui(p->elementorum,
        &p->descensus->elementa, p->descensus->iactus.agitur
            ? &p->descensus->iactus.missilia : NIHIL, pugna,
        p->pictura);
}

vacuum
harena_descensus_gigantem_gradui (
    HarenaDescensusPictura* p,
            constans Pugna* pugna,
       constans GigasMores* mores,
      constans HarenaMores* visus)
{
    constans HarenaHypogeum* h = &p->descensus->hypogeum;

    si (   !h->gigas.adest || p->descensus->in_saltu
        || p->descensus->in_carro)
    {
        redde;
    }
    si (!p->gigas_pingitur)
    {
        harena_gigas_picturam_incipere(p->gigantis, p->pictura,
            &h->gigas, pugna);
        p->gigas_pingitur = VERUM;
    }
    harena_gigas_picturam_gradui(p->gigantis, p->pictura, &h->gigas,
        pugna, mores, visus);
    si (h->gigas.actus == GIGAS_DORMIT || h->gigas_victus)
    {
        /* dormientem aut mortuum oculus non sequitur */
        harena_picturae_focum_ponere(p->pictura, 0.0f, 0.0f, 0.0f);
    }
}

vacuum
harena_descensus_sonare (
    constans HarenaDescensus* d,
                 HarenaSonus* sonus)
{
    si (d->in_saltu)
    {
        redde;
    }
    si (d->in_carro)
    {
        si (d->merces.capti > ZEPHYRUM)
        {
            harena_sonum_rei(sonus, HARENA_SONUS_NUMMUS);
        }
        redde;
    }
    si (d->hypogeum.gigas.adest)
    {
        harena_sonum_gigantis(sonus, &d->hypogeum.gigas);
    }
    si (d->merces.capti > ZEPHYRUM)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_NUMMUS);
    }
    si (d->merces.emit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_EMPTIO);
    }
    si (d->merces.asseclae.sanati > ZEPHYRUM)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_SANAT);
    }
    si (d->merces.negat)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_NEGAT);
    }
    harena_iactus_sonare(&d->iactus, sonus);
    harena_elementa_sonare(&d->elementa, sonus);
}

vacuum
harena_descensus_oculus (
    HarenaDescensusPictura* p,
                       f32  pars)
{
    HarenaOculusLateralis oculus;

    si (p->descensus->in_saltu)
    {
        harena_saltus_oculus(p->saltus, pars, &oculus);
        harena_picturam_a_latere(p->pictura, &oculus);
    }
    si (p->descensus->in_carro)
    {
        harena_carrus_oculus(p->carrus, pars, &oculus);
        harena_picturam_a_latere(p->pictura, &oculus);
    }
}

vacuum
harena_recessum_curare (
               f32* recessus,
    constans Pugna* pugna)
{
    constans PugnaAthleta* a     = pugna->athletae;
                      f32  meta  = 0.0f;

    si (pugna->athletarum > I)
    {
        f32 x = a[I].x - a[ZEPHYRUM].x;
        f32 z = a[I].z - a[ZEPHYRUM].z;
        f32 d = (f32)sqrt((f64)(x * x + z * z));

        meta = d > RECESSUS_AB ? (d - RECESSUS_AB) * RECESSUS_PER
            : 0.0f;
    }
    *recessus += (meta - *recessus) * 0.08f;
}
