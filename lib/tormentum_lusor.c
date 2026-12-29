/* tormentum_lusor.c - vide tormentum_lusor.h */

#include "tormentum_lusor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

TormentumLusorMores
tormentum_lusor_mores_ordinarii (
    vacuum)
{
    TormentumLusorMores m;

    m.celeritas           = 40.0f;
    m.inclinatio          = 52.0f;
    m.distantia           = 30.0f;
    m.distantia_per_iter  = 0.9f;
    m.altitudinis_pars    = 1.5f;
    m.scopi_pars          = 0.35f;
    redde m;
}

vacuum
tormentum_lusor_initiare (
                  TormentumLusor* i,
    constans TormentumLusorMores* mores)
{
    si (!i)
    {
        redde;
    }
    memset(i, ZEPHYRUM, magnitudo(*i));
    i->mores = mores ? *mores : tormentum_lusor_mores_ordinarii();
    tormentum_initiare(&i->tormentum);
}

/* solum sub meta: a vocante, aliter ex tabula gressus loci */
interior b32
solum_procul (
    constans TormentumLusor* i,
       constans MundusLusor* l,
                        f32  x,
                        f32  z,
                        f32* y)
{
    f32 superficies = 0.0f;

    si (i->solum_procul)
    {
        redde i->solum_procul(i->solum_procul_ctx, x, z, y);
    }
    si (mundus_solum_altitudo(l->mundus.solum, x, z, y))
    {
        redde VERUM;
    }
    si (mundus_solum_aqua(l->mundus.solum, x, z, &superficies, NIHIL))
    {
        *y = superficies;
        redde VERUM;
    }
    *y = l->corpus.y;
    redde FALSUM;
}

/* tormentum per 'secundae' promovere: metam movere, solum rogare */
vacuum
tormentum_lusor_curare (
    TormentumLusor* i,
       MundusLusor* l,
               f32  secundae)
{
    Tormentum* t = &i->tormentum;
          f32  x = 0.0f;
          f32  z = 0.0f;
          f32  y = 0.0f;
          f32  facies;
          b32  licet;
          s32  eventus;

    si (secundae > MUNDUS_LUSOR_GRADUS_OCULI)
    {
        secundae = MUNDUS_LUSOR_GRADUS_OCULI;
    }
    eventus = tormentum_gradi(t, secundae);
    si (   t->status == TORMENTUM_VOLAT
        || eventus   == TORMENTUM_EVENTUS_ADVENIT)
    {
        /* volatus: persona per arcum fertur, facie secundum iter;
         * emissa: oculus post eam; in meta dimittitur et more solito
         * descendit aut natat */
        facies = (f32)(atan2((f64)t->iactus.directio_x,
            (f64)t->iactus.directio_z) * 180.0
            / (f64)STEREOMETRIA_PI);
        si (eventus == TORMENTUM_EVENTUS_EMISSUM)
        {
            l->oculi_gyrus = mundus_oculi_gyrus_post(facies < 0.0f
                ? facies + 360.0f : facies);
        }
        tormentum_iactus_locus(&t->iactus, t->tempus_volatus, &x, &y,
            &z);
        /* ascendens: cyclus ictus, qui in fine suo manet; descendens:
         * cyclus cadendi */
        mundus_corpus_ferre(&l->corpus, x, y, z, facies,
            tormentum_descendit(t) || eventus
                    == TORMENTUM_EVENTUS_ADVENIT
                ? MUNDUS_STATUS_CADIT : MUNDUS_STATUS_ICIT, secundae);
        si (eventus == TORMENTUM_EVENTUS_ADVENIT)
        {
            mundus_corpus_dimittere(&l->corpus);
        }
        redde;
    }
    si (t->status != TORMENTUM_DIRIGIT)
    {
        redde;
    }
    si (mundus_lusor_intentum(l, &x, &z))
    {
        tormentum_metam_movere(&i->tormentum,
            x * i->mores.celeritas * secundae,
            z * i->mores.celeritas * secundae);
    }
    /* quoque pulsu: solum procul interim strui potest */
    licet = solum_procul(i, l, i->tormentum.meta_x, i->tormentum.meta_z,
        &y);
    tormentum_solum_dare(&i->tormentum, y, licet);
}

b32
tormentum_lusor_oculum_ponere (
    constans TormentumLusor* i,
       constans MundusLusor* l,
               StatuaOculus* oculus)
{
    MundusOculiSitus situs = mundus_oculi_situs(l->oculi_gyrus);

    si (   i->tormentum.status == TORMENTUM_DIRIGIT
        || i->tormentum.status == TORMENTUM_NUMERAT)
    {
        constans Tormentum* t    = &i->tormentum;
                       f32  dx   = t->meta_x - t->origo_x;
                       f32  d_z  = t->meta_z - t->origo_z;

        /* arcus totus capiatur: mensura visus est iter aut altitudo
         * arcus, utra maior (meta propinqua arcum altum habet) */
        TormentumIactus arcus;
                    f32 mensura  = (f32)sqrt((f64)(dx * dx
                        + d_z * d_z));
                    f32 altum    = 0.0f;

        situs         = mundus_oculi_situs(l->oculi_gyrus);
        situs.campus  = l->mores.oculi_campus;
        si (tormentum_iactum_computare(t->origo_x, t->origo_y,
                t->origo_z, t->meta_x, t->meta_y, t->meta_z,
                TORMENTUM_CELERITAS, TORMENTUM_GRAVITAS, &arcus))
        {
            altum = arcus.summum - t->origo_y;
        }
        si (altum * i->mores.altitudinis_pars > mensura)
        {
            mensura = altum * i->mores.altitudinis_pars;
        }
        situs.inclinatio  = i->mores.inclinatio;
        situs.distantia   = i->mores.distantia
            + i->mores.distantia_per_iter * mensura;
        redde mundus_oculum_in_punctum(stereometria_vector(
            t->origo_x + dx * 0.5f,
            t->origo_y + altum * i->mores.scopi_pars,
            t->origo_z + d_z * 0.5f), &situs, oculus);
    }
    redde mundus_lusor_oculum_ponere(l, oculus);
}

vacuum
tormentum_lusor_salire (
    TormentumLusor* i,
       MundusLusor* l)
{
    si (i->tormentum.status != TORMENTUM_QUIES)
    {
        /* persona non salit; dum dirigit eadem bulla metam confirmat
         * (numeratio incipit si iactus valet) */
        (vacuum)tormentum_confirmare(&i->tormentum);
        redde;
    }
    l->corpus.salire_vult = VERUM;
}

vacuum
tormentum_lusor_icere (
    TormentumLusor* i,
       MundusLusor* l)
{
    si (i->tormentum.status != TORMENTUM_QUIES)
    {
        /* eadem bulla desinit. Volans DESCENDENS ictu aeris exit (si
         * ictus paratus est): dimittitur et icit */
        si (   l->corpus.ictus_copia >= 1.0f
            && tormentum_abrumpere(&i->tormentum))
        {
            mundus_corpus_dimittere(&l->corpus);
            l->corpus.icere_vult = VERUM;
            redde;
        }
        (vacuum)tormentum_desinere(&i->tormentum);
        redde;
    }
    l->corpus.icere_vult = VERUM;
}

b32
tormentum_lusor_incipere (
    TormentumLusor* i,
       MundusLusor* l)
{
    si (   !l->oculus_liber
        || l->corpus.status > MUNDUS_STATUS_CURRIT
        || !tormentum_incipere(&i->tormentum, l->corpus.x,
               l->corpus.y, l->corpus.z, l->corpus.facies))
    {
        redde FALSUM;
    }
    tormentum_lusor_curare(i, l, 0.0f);
    redde VERUM;
}

vacuum
tormentum_lusor_focus (
    constans TormentumLusor* i,
       constans MundusLusor* l,
                        f32* x,
                        f32* z)
{
    *x = l->corpus.x;
    *z = l->corpus.z;
    si (i->tormentum.status != TORMENTUM_QUIES)
    {
        *x = (i->tormentum.origo_x + i->tormentum.meta_x) * 0.5f;
        *z = (i->tormentum.origo_z + i->tormentum.meta_z) * 0.5f;
    }
}

b32
tormentum_lusor_agit (
    constans TormentumLusor* i)
{
    redde i->tormentum.status != TORMENTUM_QUIES
        || i->tormentum.refectio_restat > 0.0f;
}
