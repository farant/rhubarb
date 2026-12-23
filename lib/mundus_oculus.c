/* mundus_oculus.c - mundus ex oculo libero (vide mundus_oculus.h) */

#include "mundus_oculus.h"
#include "dithering.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

structura MundusOculiLocus {
       constans Statua* statua;
    StereometriaMatrix* matrices;   /* quies */
         StatuaSphaera* sphaerae;
};

MundusOculiSitus
mundus_oculi_situs (
    f32 gyrus)
{
    MundusOculiSitus s;

    s.gyrus       = gyrus;
    s.inclinatio  = MUNDUS_OCULI_INCLINATIO;
    s.distantia   = MUNDUS_OCULI_DISTANTIA;
    s.campus      = MUNDUS_OCULI_CAMPUS;
    redde s;
}

f32
mundus_oculi_gyrus_post (
    f32 facies)
{
    /* facies f spectat (sin f, 0, cos f); oculus gyri g spectat
     * (sin g, 0, -cos g) */
    redde 180.0f - facies;
}

/* VERUM si punctum minus quam SUPRA_SOLUM supra superficiem cellae
 * suae iacet; *superficies scribitur */
interior b32
_impeditum (
    constans MundusSolum* solum,
      StereometriaVector  p,
                     f32* superficies)
{
    f32 y = 0.0f;

    si (!mundus_solum_summum(solum, p.x, p.z, &y))
    {
        redde FALSUM;
    }
    *superficies = y;
    redde p.y < y + MUNDUS_OCULI_SUPRA_SOLUM;
}

/* scopus et axis lineae oculi; inclinatio coacta redditur */
interior f32
_lineam_parare (
        constans MundusCorpus* c,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
           StereometriaVector* scopus,
           StereometriaVector* axis)
{
    f32 inclinatio = situs->inclinatio;

    si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    si (inclinatio < -MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = -MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    *scopus  = stereometria_vector(c->x,
        c->y + altitudo * MUNDUS_OCULI_SCOPUS, c->z);
    *axis    = statua_oculi_axis(situs->gyrus, inclinatio);
    redde inclinatio;
}

f32
mundus_oculi_distantia_libera (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs)
{
    StereometriaVector scopus;
    StereometriaVector axis;
                   f32 libera    = 0.0f;
                   f32 impedita  = 0.0f;
                   f32 media;
                   f32 d;
                   f32 superficies  = 0.0f;
                   b32 finis        = FALSUM;
                   b32 obstat       = FALSUM;
                   i32 k;

    si (   !mundus || !mundus->corpora || !situs
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde 0.0f;
    }
    _lineam_parare(&mundus->corpora[sequens], altitudo, situs, &scopus,
        &axis);
    /* linea a scopo retro: punctum liberum ultimum ante impedimentum
     * primum */
    per (d = MUNDUS_OCULI_GRADUS; !finis; d += MUNDUS_OCULI_GRADUS)
    {
        si (d >= situs->distantia)
        {
            d      = situs->distantia;
            finis  = VERUM;
        }
        si (_impeditum(mundus->solum, stereometria_subtrahere(scopus,
                stereometria_scalare(axis, d)), &superficies))
        {
            impedita  = d;
            obstat    = VERUM;
            frange;
        }
        libera = d;
    }
    si (!obstat)
    {
        redde libera;
    }
    /* locus impedimenti inter liberum et impeditum */
    per (k = ZEPHYRUM; k < MUNDUS_OCULI_BISECTIONES; k++)
    {
        media = (libera + impedita) * 0.5f;
        si (_impeditum(mundus->solum, stereometria_subtrahere(scopus,
                stereometria_scalare(axis, media)), &superficies))
        {
            impedita = media;
        }
        alioquin
        {
            libera = media;
        }
    }
    redde libera;
}

f32
mundus_oculi_distantiam_lenire (
    f32 praesens,
    f32 libera,
    f32 secundae)
{
    si (!(libera > praesens))
    {
        redde libera;
    }
    si (!(secundae > 0.0f))
    {
        redde praesens;
    }
    redde praesens + (libera - praesens)
        * (1.0f - (f32)exp(-(f64)secundae
            / (f64)MUNDUS_OCULI_REDITUS));
}

b32
mundus_oculum_ponere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
                 StatuaOculus* oculus)
{
    constans MundusCorpus* c;
       StereometriaVector  scopus;
       StereometriaVector  axis;
       StereometriaVector  p;
                      f32  inclinatio;
                      f32  libera;
                      f32  d;
                      f32  superficies = 0.0f;
                      f32  planum;

    si (   !mundus || !mundus->corpora || !situs || !oculus
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde FALSUM;
    }
    c           = &mundus->corpora[sequens];
    inclinatio  = _lineam_parare(c, altitudo, situs, &scopus, &axis);
    libera      = mundus_oculi_distantia_libera(mundus, sequens,
        altitudo, situs);
    memset(oculus, ZEPHYRUM, magnitudo(StatuaOculus));
    si (   libera >= MUNDUS_OCULI_DISTANTIA_MINIMA
        || libera >= situs->distantia)
    {
        p = stereometria_subtrahere(scopus, stereometria_scalare(axis,
            libera));
    }
    alioquin
    {
        /* nimis prope: ad distantiam minimam, supra superficiem,
         * denuo ad scopum directus */
        d = situs->distantia < MUNDUS_OCULI_DISTANTIA_MINIMA
            ? situs->distantia : MUNDUS_OCULI_DISTANTIA_MINIMA;
        p = stereometria_subtrahere(scopus, stereometria_scalare(axis,
            d));
        si (_impeditum(mundus->solum, p, &superficies))
        {
            p.y = superficies + MUNDUS_OCULI_SUPRA_SOLUM;
        }
        planum = (f32)sqrt((f64)((p.x - scopus.x) * (p.x - scopus.x)
            + (p.z - scopus.z) * (p.z - scopus.z)));
        inclinatio = (f32)(atan2((f64)(p.y - scopus.y), (f64)planum)
            * 180.0 / (f64)STEREOMETRIA_PI);
        si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
        {
            inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
        }
    }
    oculus->locus        = p;
    oculus->gyrus        = situs->gyrus;
    oculus->inclinatio   = inclinatio;
    oculus->campus       = situs->campus;
    oculus->prope        = MUNDUS_OCULI_PROPE;
    oculus->illuminatum  = VERUM;
    oculus->lux          = statua_lux_mundi(MUNDUS_GYRUS,
        MUNDUS_INCLINATIO);
    redde VERUM;
}

b32
mundus_oculum_in_punctum (
           StereometriaVector  scopus,
    constans MundusOculiSitus* situs,
                 StatuaOculus* oculus)
{
    f32 inclinatio;

    si (!situs || !oculus || !(situs->distantia > 0.0f))
    {
        redde FALSUM;
    }
    inclinatio = situs->inclinatio;
    si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    si (inclinatio < -MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = -MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    memset(oculus, ZEPHYRUM, magnitudo(StatuaOculus));
    oculus->locus        = stereometria_subtrahere(scopus,
        stereometria_scalare(statua_oculi_axis(situs->gyrus,
            inclinatio), situs->distantia));
    oculus->gyrus        = situs->gyrus;
    oculus->inclinatio   = inclinatio;
    oculus->campus       = situs->campus;
    oculus->prope        = MUNDUS_OCULI_PROPE;
    oculus->illuminatum  = VERUM;
    oculus->lux          = statua_lux_mundi(MUNDUS_GYRUS,
        MUNDUS_INCLINATIO);
    redde VERUM;
}

MundusOculiLocus*
mundus_oculi_locus_creare (
    constans Statua* locus,
            Piscina* piscina)
{
    MundusOculiLocus* l;

    si (!locus || !piscina)
    {
        redde NIHIL;
    }
    l = (MundusOculiLocus*)piscina_allocare(piscina,
        magnitudo(MundusOculiLocus));
    si (!l)
    {
        redde NIHIL;
    }
    l->statua    = locus;
    l->matrices  = (StereometriaMatrix*)piscina_allocare(piscina,
        ((memoriae_index)locus->nodorum + I)
            * magnitudo(StereometriaMatrix));
    l->sphaerae  = statua_sphaerae_partium(locus, piscina);
    si (!l->matrices || !l->sphaerae)
    {
        redde NIHIL;
    }
    statua_positura(locus, -I, 0.0f, l->matrices);
    redde l;
}

i32
mundus_oculi_locatas_parare (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
                 StatuaLocata* locatae,
                          i32  capacitas,
                          s32* corpora,
                      Piscina* piscina)
{
    constans MundusCorpus* c;
                      i32  numerus = I;
                      i32  k;

    si (   !locus || !mundus || !locatae || !piscina
        || capacitas == ZEPHYRUM
        || (mundus->corporum && !mundus->corpora)
        || (formarum && !formae))
    {
        redde ZEPHYRUM;
    }
    locatae[ZEPHYRUM].statua    = locus->statua;
    locatae[ZEPHYRUM].matrices  = locus->matrices;
    locatae[ZEPHYRUM].sphaerae  = locus->sphaerae;
    locatae[ZEPHYRUM].locatio   = stereometria_identitas();
    si (corpora)
    {
        corpora[ZEPHYRUM] = -I;
    }
    per (k = ZEPHYRUM; k < mundus->corporum
        && k < MUNDUS_OCULI_CORPORA_MAXIMA && numerus < capacitas; k++)
    {
        c = &mundus->corpora[k];
        si (   c->forma < ZEPHYRUM || (i32)c->forma >= formarum
            || !formae[c->forma].statua)
        {
            perge;
        }
        si (!mundus_corpus_locare(c, &formae[c->forma],
                &locatae[numerus], piscina))
        {
            redde ZEPHYRUM;
        }
        si (corpora)
        {
            corpora[numerus] = (s32)k;
        }
        numerus++;
    }
    redde numerus;
}

b32
mundus_oculi_scaenam_pingere (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
        constans StatuaOculus* oculus,
                          i32  latitudo,
                          i32  altitudo,
          StatuaScaenaPictura* exitus,
                      Piscina* piscina)
{
    StatuaLocata* locatae;
             s32* corpora;
              i8* dominus;
  memoriae_index  pixela;
  memoriae_index  p;
             i32  numerus;
             i32  k;

    si (!locus || !mundus || !oculus || !exitus || !piscina)
    {
        redde FALSUM;
    }
    locatae = (StatuaLocata*)piscina_allocare(piscina,
        ((memoriae_index)mundus->corporum + I)
            * magnitudo(StatuaLocata));
    corpora = (s32*)piscina_allocare(piscina,
        ((memoriae_index)mundus->corporum + I) * magnitudo(s32));
    /* dominus[n]: quid locata n in tectum scribat */
    dominus = (i8*)piscina_allocare(piscina,
        (memoriae_index)mundus->corporum + II);
    si (!locatae || !corpora || !dominus)
    {
        redde FALSUM;
    }
    numerus = mundus_oculi_locatas_parare(locus, mundus, formae,
        formarum, locatae, mundus->corporum + I, corpora, piscina);
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    dominus[ZEPHYRUM]  = ZEPHYRUM;
    dominus[I]         = (i8)MUNDUS_OCULI_TECTUM_LOCI;
    per (k = I; k < numerus; k++)
    {
        dominus[k + I] = (i8)(MUNDUS_OCULI_TECTUM_CORPORIS
            + corpora[k]);
    }
    si (!statua_scaenam_pingere_oculo(locatae, numerus, oculus,
            latitudo, altitudo, exitus, piscina))
    {
        redde FALSUM;
    }
    pixela = (memoriae_index)latitudo * altitudo;
    per (p = ZEPHYRUM; p < pixela; p++)
    {
        exitus->tectum[p] = dominus[exitus->tectum[p]];
    }
    redde VERUM;
}

b32
mundus_oculi_picturam_redigere (
    constans StatuaScaenaPictura* pictura,
                    constans b32* activi,
                              i8  fundus,
                              i8* indices,
                         Piscina* piscina)
{
    DitheringFructus fructus;
      memoriae_index pixela;
      memoriae_index p;

    si (!pictura || !activi || !indices || !piscina)
    {
        redde FALSUM;
    }
    si (pictura->latitudo == ZEPHYRUM || pictura->altitudo == ZEPHYRUM)
    {
        redde VERUM;
    }
    si (!pictura->rgba || !pictura->tectum)
    {
        redde FALSUM;
    }
    fructus = dithering_atkinson_colorum(pictura->rgba,
        pictura->latitudo, pictura->altitudo, activi, piscina);
    si (!fructus.successus || !fructus.indices)
    {
        redde FALSUM;
    }
    pixela = (memoriae_index)pictura->latitudo * pictura->altitudo;
    per (p = ZEPHYRUM; p < pixela; p++)
    {
        indices[p] = pictura->tectum[p] ? fructus.indices[p] : fundus;
    }
    redde VERUM;
}

b32
mundus_oculi_quadrum_pingere (
    constans MundusOculiLocus* locus,
              constans Mundus* mundus,
         constans MundusForma* formae,
                          i32  formarum,
        constans StatuaOculus* oculus,
                 constans b32* activi,
                           i8  fundus,
                          i32  latitudo,
                          i32  altitudo,
                           i8* indices,
                      Piscina* piscina)
{
    StatuaScaenaPictura pictura;

    si (!activi || !indices)
    {
        redde FALSUM;
    }
    redde mundus_oculi_scaenam_pingere(locus, mundus, formae, formarum,
            oculus, latitudo, altitudo, &pictura, piscina)
        && mundus_oculi_picturam_redigere(&pictura, activi, fundus,
               indices, piscina);
}
