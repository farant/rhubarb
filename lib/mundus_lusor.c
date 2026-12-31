/* mundus_lusor.c - vide mundus_lusor.h */

#include "mundus_lusor.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

MundusLusorMores
mundus_lusor_mores_ordinarii (
    vacuum)
{
    MundusLusorMores m;

    m.oculi_distantia                = MUNDUS_OCULI_DISTANTIA;
    m.oculi_campus                   = MUNDUS_OCULI_CAMPUS;
    m.oculi_celeritas                = 120.0f;
    m.oculi_celeritas_inclinationis  = 60.0f;
    m.oculi_inclinatio_minima        = -MUNDUS_OCULI_INCLINATIO_MAXIMA;
    m.oculi_inclinatio_maxima        = 60.0f;
    m.oculi_umerus                   = 0.0f;
    m.oculus_vicorum                 = FALSUM;
    redde m;
}

vacuum
mundus_lusor_initiare (
                  MundusLusor* l,
    constans MundusLusorMores* mores)
{
    si (!l)
    {
        redde;
    }
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->mores             = mores ? *mores
        : mundus_lusor_mores_ordinarii();
    l->mundus.corpora    = &l->corpus;
    l->oculi_gyrus       = MUNDUS_GYRUS;
    l->oculi_inclinatio  = MUNDUS_OCULI_INCLINATIO;
}

vacuum
mundus_lusor_solum_ponere (
             MundusLusor* l,
    constans MundusSolum* solum)
{
    si (!l)
    {
        redde;
    }
    memset(&l->corpus, ZEPHYRUM, magnitudo(l->corpus));
    l->corpus.radius    = MUNDUS_CORPORIS_RADIUS;
    l->mundus.solum     = solum;
    l->mundus.corpora   = &l->corpus;
    l->mundus.corporum  = ZEPHYRUM;
    l->positum          = FALSUM;
}

b32
mundus_lusor_ponere (
    MundusLusor* l,
            f32  x,
            f32  z)
{
    si (!l || !l->mundus.solum)
    {
        redde FALSUM;
    }
    si (   !mundus_corpus_ponere(&l->mundus, &l->corpus, x, z)
        && (   !mundus_solum_initium(l->mundus.solum,
                   l->corpus.radius, &x, &z)
            || !mundus_corpus_ponere(&l->mundus, &l->corpus, x, z)))
    {
        redde FALSUM;
    }
    l->mundus.corporum  = I;
    l->positum          = VERUM;
    redde VERUM;
}

/* situs post personam, gyro praesenti, ex moribus */
interior MundusOculiSitus
situm_ordinarium (
    constans MundusLusor* l)
{
    MundusOculiSitus situs = mundus_oculi_situs(l->oculi_gyrus);

    situs.distantia  = l->mores.oculi_distantia;
    situs.campus     = l->mores.oculi_campus;
    situs.umerus     = l->mores.oculi_umerus;
    redde situs;
}

b32
mundus_lusor_intentum (
    constans MundusLusor* l,
                     f32* x,
                     f32* z)
{
    f32 angulus  = (l->oculus_liber ? l->oculi_gyrus
        : MUNDUS_GYRUS) * STEREOMETRIA_PI / 180.0f;
    f32 cosinus  = (f32)cos((f64)angulus);
    f32 sinus    = (f32)sin((f64)angulus);
    f32 dextrorsum;
    f32 sursum;

    dextrorsum  = (l->tentae[MUNDUS_LUSOR_DEXTRUM] ? 1.0f : 0.0f)
        - (l->tentae[MUNDUS_LUSOR_SINISTRUM] ? 1.0f : 0.0f);
    sursum      = (l->tentae[MUNDUS_LUSOR_SURSUM] ? 1.0f : 0.0f)
        - (l->tentae[MUNDUS_LUSOR_DEORSUM] ? 1.0f : 0.0f);
    si (dextrorsum == 0.0f && sursum == 0.0f)
    {
        dextrorsum  = l->manus_dextrorsum;
        sursum      = l->manus_sursum;
    }
    *x = dextrorsum * cosinus + sursum * sinus;
    *z = dextrorsum * sinus - sursum * cosinus;
    redde dextrorsum != 0.0f || sursum != 0.0f;
}

interior vacuum
intentum_ponere (
    MundusLusor* l)
{
    f32 x = 0.0f;
    f32 z = 0.0f;

    l->corpus.intendit        = mundus_lusor_intentum(l, &x, &z);
    l->corpus.currere_vult    = l->cursus_manus || l->cursus_clavis;
    l->corpus.saltum_dimisit  = !l->saltus_manus && !l->saltus_clavis;
    /* sine cyclo pendendi persona muros non prehendit */
    l->corpus.scandere_potest = l->forma.statua != NIHIL
        && l->forma.cyclus_pendendi >= ZEPHYRUM;
    l->corpus.intentum_x = x;
    l->corpus.intentum_z = z;
    si (l->statur)
    {
        /* ludus intentum ipse consumit: persona stat */
        l->corpus.intendit      = FALSUM;
        l->corpus.currere_vult  = FALSUM;
        l->corpus.intentum_x    = 0.0f;
        l->corpus.intentum_z    = 0.0f;
    }
}

b32
mundus_lusor_oculum_ponere (
     constans MundusLusor* l,
             StatuaOculus* oculus)
{
    MundusOculiSitus situs = situm_ordinarium(l);

    situs.inclinatio  = l->oculi_inclinatio;
    si (l->oculi_locatus)
    {
        situs.lenitur = VERUM;
        si (!mundus_oculum_vici_ponere(&l->mundus, ZEPHYRUM,
            l->forma.altitudo, &situs, l->oculi_locus, oculus))
        {
            redde FALSUM;
        }
        oculus->gyrus       = l->oculi_visus_gyrus;
        oculus->inclinatio  = l->oculi_visus_inclinatio;
        redde VERUM;
    }
    situs.elatio   = l->oculi_elatio;
    situs.lenitur  = VERUM;
    /* distantia lenita; sub minima mundus_oculum_ponere ipse oculum
     * supra superficiem tollit, ergo non infra eam traditur */
    si (   l->oculi_distantia > 0.0f
        && l->oculi_distantia < situs.distantia)
    {
        situs.distantia = l->oculi_distantia
            > MUNDUS_OCULI_DISTANTIA_MINIMA ? l->oculi_distantia
            : MUNDUS_OCULI_DISTANTIA_MINIMA;
    }
    redde mundus_oculum_ponere(&l->mundus, ZEPHYRUM,
        l->forma.altitudo, &situs, oculus);
}

/* lusor ambulare iubet? (clavis tenta aut manus) */
b32
mundus_lusor_ambulat (
    constans MundusLusor* l)
{
    redde l->tentae[ZEPHYRUM] || l->tentae[I] || l->tentae[II]
        || l->tentae[III] || l->manus_dextrorsum != 0.0f
        || l->manus_sursum != 0.0f || l->cursus_manus;
}

/* persona in saltu est (aut eum petit): pulsus crebri */
b32
mundus_lusor_agit (
    constans MundusLusor* l)
{
    /* natans quoque: cyclus aquae etiam quiescentis currit */
    redde l->corpus.salire_vult || l->corpus.in_aere
        || l->corpus.descensus_restat > 0.0f
        || l->corpus.status >= MUNDUS_STATUS_NATAT
        /* ictus, et copia eius dum reficitur (signa crescunt) */
        || l->corpus.icere_vult || l->corpus.ictus_restat > 0.0f
        || l->corpus.ictus_copia
            < (f32)mundus_ictuum_summa(&l->corpus);
}

/* versio oculi iussa: sagittae tentae, aliter manus */
interior vacuum
versionem_legere (
    constans MundusLusor* l,
                     f32* dextrorsum,
                     f32* sursum)
{
    *dextrorsum = (l->versae[MUNDUS_LUSOR_DEXTRUM] ? 1.0f : 0.0f)
        - (l->versae[MUNDUS_LUSOR_SINISTRUM] ? 1.0f : 0.0f);
    *sursum     = (l->versae[MUNDUS_LUSOR_SURSUM] ? 1.0f : 0.0f)
        - (l->versae[MUNDUS_LUSOR_DEORSUM] ? 1.0f : 0.0f);
    si (*dextrorsum == 0.0f && *sursum == 0.0f)
    {
        *dextrorsum  = l->versio_dextrorsum;
        *sursum      = l->versio_sursum;
    }
}

b32
mundus_lusor_vertit (
    constans MundusLusor* l)
{
    f32 dextrorsum;
    f32 sursum;

    si (!l->oculus_liber)
    {
        redde FALSUM;
    }
    versionem_legere(l, &dextrorsum, &sursum);
    redde dextrorsum != 0.0f || sursum != 0.0f;
}

/* distantiam oculi per 'secundae' lenire: quantum linea plena libera
 * sit quaeritur; propius statim, longius leniter */
interior vacuum
oculi_distantiam_curare (
            MundusLusor* l,
                    f32  secundae)
{
    MundusOculiSitus situs = situm_ordinarium(l);
                 f32 libera;

    situs.inclinatio  = l->oculi_inclinatio;
    l->oculi_elatio   = mundus_oculi_elationem_lenire(l->oculi_elatio,
        mundus_oculi_elatio(&l->mundus, ZEPHYRUM, l->forma.altitudo,
        &situs), secundae);
    situs.elatio      = l->oculi_elatio;
    libera            = mundus_oculi_distantia_libera(&l->mundus,
        ZEPHYRUM, l->forma.altitudo, &situs);
    si (!(libera > 0.0f))
    {
        /* nihil liberum (aut mundus nondum paratus): linea plena;
         * mundus_oculum_ponere ipse providet */
        libera = situs.distantia;
    }
    si (!(l->oculi_distantia > 0.0f))
    {
        l->oculi_distantia = libera;
    }
    l->oculi_distantia = mundus_oculi_distantiam_lenire(
        l->oculi_distantia, libera, secundae);
}

/* persona ultra hoc uno gradu mota translata est, non ambulavit */
#define OCULI_TRANSLATIO  2.0f
#define OCULI_VELI_ORTUS  0.05f
#define OCULI_VELI_TEMPUS 0.15f
/* murus altus a tergo: post hanc moram oculus ipse ad viam vertitur */
#define OCULI_MORA        0.2f
/* locus adest, sed linea hac parte per domum currit: item, post moram
 * longiorem (aliter persona per foramen in tecto spectaretur) */
#define OCULI_PARS_CELATA 0.3f
#define OCULI_MORA_CELATI 0.5f
#define OCULI_VERSIO_LENTA 70.0f   /* a pariete */
#define OCULI_MORA_PARIETUM 0.8f
#define OCULI_PARS_PARIETUM 0.2f
#define OCULI_VERSIO      140.0f   /* gradus per s */
/* oculus qui tam diu ad petitum non accedit (inter turres haeret) eo
 * per sectionem transit */
#define OCULI_HAESITATIO  0.6f
/* via recta tam diu clausa: arcus circum personam; si nullus patet,
 * post HAESITATIONEM sectio sub caligine (bis OCULI_CALIGINIS s) */
#define OCULI_IMPEDITIO   0.10f
#define OCULI_VIA_MINIMA  0.6f
#define OCULI_CALIGINIS   0.075f
#define OCULI_VERSIO_SUMMA 200.0f  /* gradus per s: locus circum
                                    * personam */
#define OCULI_VISUS_SUMMUS 240.0f  /* gradus per s: visus ipse */
#define OCULI_REMOTUS      13.0f
#define OCULI_PROPIOR      3.2f    /* transiens a scopo distat */
#define OCULI_NIMIS_PROPE  2.6f    /* nec arcus patet: sectio */
/* desuper spectans (sinus LII graduum) haeret: post hoc sectio */
#define OCULI_ARCUUM_FINIS  2.0f     /* s: arcus frustra renascuntur */
#define OCULI_VICINUS       3.5f     /* unitates: visus fere idem */
#define OCULI_VICINI_MORA   3.0f
#define OCULI_PRAECEPS      0.79f
#define OCULI_PRAECEPS_MORA 1.2f
#define VESTIGII_GRADUS    0.7f
#define VESTIGII_PROXIMUM  2.5f    /* propius personam non itur */

/* persona stat, et paries iuxta oculum partem magnam picturae implet:
 * gyrus semel ad latus patens vertitur. Iterum post gressum tantum, ne
 * oculus inter duos parietes vagetur. Redde: VERUM si nunc vertendum */
interior b32
a_pariete_vertere (
                  MundusLusor* l,
    constans MundusOculiSitus* situs,
                          f32  secundae)
{
    StatuaOculus o;
             f32 delta;

    si (l->manus_dextrorsum != 0.0f || l->manus_sursum != 0.0f)
    {
        l->oculi_parietum = 0.0f;
        redde FALSUM;
    }
    si (l->oculi_parietum < 0.0f || !l->oculi_locatus)
    {
        redde FALSUM;
    }
    l->oculi_parietum += secundae;
    si (l->oculi_parietum < OCULI_MORA_PARIETUM)
    {
        redde FALSUM;
    }
    l->oculi_parietum   = -1.0f;
    l->oculi_prospicit  = FALSUM;
    {
        f32 x = l->corpus.x - l->prospectus_x;
        f32 z = l->corpus.z - l->prospectus_z;

        si (x * x + z * z < l->prospectus_radius * l->prospectus_radius)
        {
            l->oculi_versus     = l->prospectus_gyrus;
            l->oculi_prospicit  = VERUM;
            redde VERUM;
        }
    }
    si (   !mundus_oculum_vici_ponere(&l->mundus, ZEPHYRUM,
               l->forma.altitudo, situs, l->oculi_locus, &o)
        || mundus_oculi_vici_parietes(l->mundus.solum, &o)
            < OCULI_PARS_PARIETUM)
    {
        redde FALSUM;
    }
    l->oculi_versus = mundus_oculi_vici_gyrus_patens(&l->mundus,
        ZEPHYRUM, l->forma.altitudo, situs);
    delta = l->oculi_versus - l->oculi_gyrus;
    redde delta > 1.0f || delta < -1.0f;
}

/* nullus locus intra fines a tergo: gyrus ipse, manu quiescente, ad
 * viam proximam vertitur */
interior vacuum
ad_viam_vertere (
                  MundusLusor* l,
    constans MundusOculiSitus* situs,
           StereometriaVector  petitus,
                          f32  secundae)
{
    f32 delta;
    f32 gradus = OCULI_VERSIO * secundae;
    b32 celatur;

    si (mundus_lusor_vertit(l))
    {
        l->oculi_vertitur   = FALSUM;
        l->oculi_angustiae  = 0.0f;
        /* manus lusoris vincit */
        l->oculi_parietum   = -1.0f;
        redde;
    }
    /* gressu incepto versio lenta desinit */
    si (   l->oculi_vertitur && l->oculi_lente
        && (l->manus_dextrorsum != 0.0f || l->manus_sursum != 0.0f))
    {
        l->oculi_vertitur = FALSUM;
    }
    si (!l->oculi_vertitur && a_pariete_vertere(l, situs, secundae))
    {
        l->oculi_vertitur  = VERUM;
        l->oculi_lente     = VERUM;
    }
    si (!l->oculi_vertitur)
    {
        l->oculi_lente = FALSUM;
        celatur = l->oculi_electio.valet && mundus_oculi_vici_tegitur(
            l->mundus.solum, petitus, &l->corpus, l->forma.altitudo)
            > OCULI_PARS_CELATA;
        l->oculi_angustiae = l->oculi_electio.valet && !celatur ? 0.0f
            : l->oculi_angustiae + secundae;
        si (l->oculi_angustiae < (celatur ? OCULI_MORA_CELATI
            : OCULI_MORA))
        {
            redde;
        }
        l->oculi_angustiae  = 0.0f;
        l->oculi_vertitur   = VERUM;
        l->oculi_versus     = mundus_oculi_vici_gyrus(&l->mundus,
            ZEPHYRUM, l->forma.altitudo, situs);
    }
    gradus  = l->oculi_lente ? OCULI_VERSIO_LENTA * secundae : gradus;
    delta   = l->oculi_versus - l->oculi_gyrus;
    delta   -= delta > 180.0f ? 360.0f : 0.0f;
    delta   += delta < -180.0f ? 360.0f : 0.0f;
    si (l->oculi_prospicit && l->oculi_lente)
    {
        f32 restat  = delta < 0.0f ? -delta : delta;
        f32 pars    = restat > gradus ? gradus / restat : 1.0f;

        l->oculi_inclinatio += (l->prospectus_inclinatio
            - l->oculi_inclinatio) * pars;
    }
    si (delta > gradus || delta < -gradus)
    {
        l->oculi_gyrus += delta > 0.0f ? gradus : -gradus;
    }
    alioquin
    {
        l->oculi_gyrus     = l->oculi_versus;
        l->oculi_vertitur  = FALSUM;
    }
    l->oculi_gyrus += l->oculi_gyrus < 0.0f ? 360.0f : 0.0f;
    l->oculi_gyrus -= l->oculi_gyrus >= 360.0f ? 360.0f : 0.0f;
}

/* via recta ad @meta nec muro nec PERSONA ipsa impeditur: oculus
 * circum eam it, numquam per caput eius. Iam propior: recedere licet */
interior b32
rectam_patere (
    constans MundusLusor* l,
      StereometriaVector  meta)
{
    StereometriaVector scopus = stereometria_vector(l->corpus.x,
        l->corpus.y + l->forma.altitudo * MUNDUS_OCULI_SCOPUS,
        l->corpus.z);
    StereometriaVector via = stereometria_subtrahere(meta,
        l->oculi_locus);
    StereometriaVector ad  = stereometria_subtrahere(scopus,
        l->oculi_locus);
                   f32 quadratum = via.x * via.x + via.y * via.y
                       + via.z * via.z;
                   f32 t = quadratum > 0.0001f ? (via.x * ad.x + via.y
                       * ad.y + via.z * ad.z) / quadratum : 0.0f;
                   f32 abest;

    t      = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    abest  = stereometria_longitudo(stereometria_subtrahere(ad,
        stereometria_scalare(via, t)));
    si (   abest < OCULI_PROPIOR
        && abest < stereometria_longitudo(ad) - 0.05f
        && abest < stereometria_longitudo(stereometria_subtrahere(
               scopus, meta)) - 0.05f)
    {
        redde FALSUM;
    }
    redde mundus_oculi_vici_patet(l->mundus.solum, l->oculi_locus,
        meta);
}

/* sectio petita: caligo crescit, deinde locus mutatur, deinde
 * decrescit. Redde: VERUM eo quadro quo tota nigra est */
interior b32
caliginem_curare (
    MundusLusor* l,
            f32  secundae)
{
    si (!l->oculi_secandus)
    {
        l->oculi_caligo -= secundae / OCULI_CALIGINIS;
        l->oculi_caligo = l->oculi_caligo < 0.0f ? 0.0f
            : l->oculi_caligo;
        redde FALSUM;
    }
    l->oculi_caligo += secundae / OCULI_CALIGINIS;
    si (l->oculi_caligo < 1.0f)
    {
        redde FALSUM;
    }
    l->oculi_caligo    = 1.0f;
    l->oculi_secandus  = FALSUM;
    l->oculi_sectiones++;
    redde VERUM;
}

/* Arcum sequi aut, si via recta ad petitum diu clausa est, novum
 * quaerere. *secundae: quod gradui huius quadri restat. Redde: VERUM si
 * oculus per arcum motus est */
interior b32
arcum_curare (
           MundusLusor* l,
    StereometriaVector  petitus,
    StereometriaVector  passus,
                   f32* secundae)
{
     StereometriaVector ante = l->oculi_locus;
                    f32 distantia;
                    f32 usum;

    si (l->oculi_arcus.valet)
    {
        si (mundus_oculi_arcum_sequi(&l->mundus, ZEPHYRUM,
            l->forma.altitudo, *secundae, &l->oculi_arcus,
            &l->oculi_locus))
        {
            /* mora lente remittitur: arcus qui statim deficiunt et
             * renascuntur oculum haerentem non celant */
            l->oculi_impedita -= *secundae * 0.5f;
            l->oculi_impedita = l->oculi_impedita < 0.0f ? 0.0f
                : l->oculi_impedita;
            redde VERUM;
        }
        /* persona mota est, arcus murum tangit: statim alius */
        l->oculi_arcus.valet  = FALSUM;
        l->oculi_impedita     = l->oculi_impedita > OCULI_IMPEDITIO
            ? l->oculi_impedita : OCULI_IMPEDITIO;
        l->oculi_quaerendum   = 0.0f;
    }
    mundus_oculi_vici_movere(l->mundus.solum, &l->oculi_locus,
        stereometria_addere(l->oculi_locus, passus),
        stereometria_longitudo(passus));
    /* quod murus ipse iam movit: de gradu huius quadri deducitur */
    usum = stereometria_longitudo(stereometria_subtrahere(
        stereometria_subtrahere(l->oculi_locus, ante), passus))
        / MUNDUS_OCULI_VICI_CELERITAS;
    *secundae = usum < *secundae * 0.75f ? *secundae - usum
        : *secundae * 0.25f;
    si (   stereometria_longitudo(stereometria_subtrahere(petitus,
               l->oculi_locus)) < OCULI_VIA_MINIMA
        || rectam_patere(l, petitus))
    {
        l->oculi_impedita = 0.0f;
        redde FALSUM;
    }
    l->oculi_impedita    += *secundae;
    l->oculi_quaerendum  -= *secundae;
    si (   l->oculi_impedita < OCULI_IMPEDITIO
        || l->oculi_quaerendum > 0.0f)
    {
        redde FALSUM;
    }
    l->oculi_quaerendum = OCULI_IMPEDITIO;
    si (   l->oculi_impedita < OCULI_ARCUUM_FINIS
        && mundus_oculi_arcum_struere(&l->mundus, ZEPHYRUM,
               l->forma.altitudo, l->oculi_locus, petitus,
               &l->oculi_arcus))
    {
        l->oculi_arcuum++;
        redde mundus_oculi_arcum_sequi(&l->mundus, ZEPHYRUM,
            l->forma.altitudo, *secundae, &l->oculi_arcus,
            &l->oculi_locus);
    }
    /* nulla via. Dum persona inde bene videtur, oculus manet */
    distantia = stereometria_longitudo(stereometria_subtrahere(
        l->oculi_locus, stereometria_vector(l->corpus.x, l->corpus.y
        + l->forma.altitudo * MUNDUS_OCULI_SCOPUS, l->corpus.z)));
    /* locus novus prope vetus: sectio nihil prodesset, oculus manet */
    si (   stereometria_longitudo(stereometria_subtrahere(petitus,
               l->oculi_locus)) < OCULI_VICINUS
        && l->oculi_impedita < OCULI_VICINI_MORA)
    {
        redde FALSUM;
    }
    si (   distantia < OCULI_NIMIS_PROPE
        || (l->oculi_impedita > OCULI_HAESITATIO
            && (distantia > OCULI_REMOTUS
                || mundus_oculi_vici_tegitur(l->mundus.solum,
                       l->oculi_locus, &l->corpus, l->forma.altitudo)
                    > 0.0f))
        || (l->oculi_impedita > OCULI_PRAECEPS_MORA
            && l->oculi_locus.y - l->corpus.y > OCULI_PRAECEPS
                * distantia))
    {
        l->oculi_secandus = VERUM;
    }
    redde FALSUM;
}

interior vacuum
vestigium_ponere (
           MundusLusor* l,
    StereometriaVector  corpus)
{
    StereometriaVector p = stereometria_vector(corpus.x, corpus.y
        + l->forma.altitudo * MUNDUS_OCULI_SCOPUS, corpus.z);

    si (   l->oculi_vestigiorum == ZEPHYRUM
        || stereometria_longitudo(stereometria_subtrahere(p,
               l->oculi_vestigia[(l->oculi_vestigiorum - I)
               % MUNDUS_LUSOR_VESTIGIA])) > VESTIGII_GRADUS)
    {
        l->oculi_vestigia[l->oculi_vestigiorum
            % MUNDUS_LUSOR_VESTIGIA] = p;
        l->oculi_vestigiorum++;
    }
}

/* via recta clausa: vestigium novissimum ad quod recta patet.
 * @petitus mutatur. Redde: FALSUM si nullum */
interior b32
vestigium_petere (
    constans MundusLusor* l,
      StereometriaVector* petitus)
{
    StereometriaVector corpus = stereometria_vector(l->corpus.x,
        l->corpus.y + l->forma.altitudo * MUNDUS_OCULI_SCOPUS,
        l->corpus.z);
    i32 numerus = l->oculi_vestigiorum < MUNDUS_LUSOR_VESTIGIA
        ? l->oculi_vestigiorum : MUNDUS_LUSOR_VESTIGIA;
    i32 k;

    per (k = I; k <= numerus; k++)
    {
        StereometriaVector p = l->oculi_vestigia[
            (l->oculi_vestigiorum - k) % MUNDUS_LUSOR_VESTIGIA];

        si (stereometria_longitudo(stereometria_subtrahere(p,
                corpus)) < VESTIGII_PROXIMUM)
        {
            perge;
        }
        si (rectam_patere(l, p))
        {
            /* vestigium quod iam tenet: proximum nondum patet */
            si (stereometria_longitudo(stereometria_subtrahere(p,
                l->oculi_locus)) < 0.2f)
            {
                redde FALSUM;
            }
            *petitus = p;
            redde VERUM;
        }
    }
    redde FALSUM;
}

/* gradus oculi minuitur ne visus nimis celeriter vertatur */
interior f32
gradum_versionis (
    constans MundusLusor* l,
                     f32  gradus,
                     f32  secundae)
{
    f32 x       = l->oculi_locus.x - l->corpus.x;
    f32 z       = l->oculi_locus.z - l->corpus.z;
    f32 planum  = (f32)sqrt((f64)(x * x + z * z));
    f32 summus  = (planum > 1.0f ? planum : 1.0f) * OCULI_VERSIO_SUMMA
        * STEREOMETRIA_PI / 180.0f * secundae;

    redde gradus > summus ? summus : gradus;
}

/* visus ad personam it, numquam celerius fine dato */
interior vacuum
visum_curare (
    MundusLusor* l,
            f32  secundae,
            b32  statim)
{
    MundusOculiSitus situs = situm_ordinarium(l);
        StatuaOculus o;
                 f32 gyri;
                 f32 anguli;
                 f32 longa;
                 f32 pars;

    situs.inclinatio  = l->oculi_inclinatio;
    situs.lenitur     = VERUM;
    si (!mundus_oculum_vici_ponere(&l->mundus, ZEPHYRUM,
        l->forma.altitudo, &situs, l->oculi_locus, &o))
    {
        redde;
    }
    gyri = o.gyrus - l->oculi_visus_gyrus;
    gyri -= gyri > 180.0f ? 360.0f : 0.0f;
    gyri += gyri < -180.0f ? 360.0f : 0.0f;
    anguli = o.inclinatio - l->oculi_visus_inclinatio;
    longa = (f32)sqrt((f64)(gyri * gyri + anguli * anguli));
    pars = OCULI_VISUS_SUMMUS * secundae;
    pars = statim || longa <= pars ? 1.0f : pars / longa;
    l->oculi_visus_gyrus += gyri * pars;
    l->oculi_visus_gyrus       += l->oculi_visus_gyrus < 0.0f ? 360.0f
        : 0.0f;
    l->oculi_visus_gyrus       -= l->oculi_visus_gyrus >= 360.0f
        ? 360.0f : 0.0f;
    l->oculi_visus_inclinatio  += anguli * pars;
}

/* oculus vicorum: locus in mundo ad petitum lenitur */
interior vacuum
oculum_vicorum_curare (
    MundusLusor* l,
            f32  secundae)
{
        MundusOculiSitus situs  = situm_ordinarium(l);
      StereometriaVector corpus = stereometria_vector(l->corpus.x,
          l->corpus.y, l->corpus.z);
      StereometriaVector passus;
      StereometriaVector petitus;
      StereometriaVector delta;
                     f32 longa;
                     f32 gradus;
                     b32 tegitur;
                     b32 secandum;
                     b32 statim;
                     f32 restat = secundae;

    situs.inclinatio = l->oculi_inclinatio;
    si (!l->mores.oculus_vicorum && !l->oculi_locatus)
    {
        redde;
    }
    passus = stereometria_subtrahere(corpus, l->oculi_corpus);
    si (stereometria_longitudo(passus) > OCULI_TRANSLATIO)
    {
        /* persona translata: oculus de novo locatur */
        l->oculi_locatus      = FALSUM;
        l->oculi_vestigiorum  = ZEPHYRUM;
        l->oculi_vertitur     = FALSUM;
        l->oculi_angustiae    = 0.0f;
        si (!l->mores.oculus_vicorum)
        {
            redde;
        }
    }
    si (l->mores.oculus_vicorum)
    {
        vestigium_ponere(l, corpus);
        si (!mundus_oculi_vici_petere(&l->mundus, ZEPHYRUM,
            l->forma.altitudo, &situs, &l->oculi_electio, &petitus))
        {
            redde;
        }
        si (!l->oculi_locatus && !l->oculi_electio.valet)
        {
            /* initio nihil lenitur: statim ad viam */
            situs.gyrus     = mundus_oculi_vici_gyrus(&l->mundus,
                ZEPHYRUM, l->forma.altitudo, &situs);
            l->oculi_gyrus  = situs.gyrus;
            (vacuum)mundus_oculi_vici_petere(&l->mundus, ZEPHYRUM,
                l->forma.altitudo, &situs, &l->oculi_electio, &petitus);
        }
        ad_viam_vertere(l, &situs, petitus, secundae);
        si (   l->oculi_locatus && !l->oculi_electio.valet
            && !mundus_lusor_vertit(l))
        {
            /* dum vertitur: ubi est manet, nec propius it */
            petitus = stereometria_addere(l->oculi_locus,
                stereometria_subtrahere(corpus, l->oculi_corpus));
        }
    }
    alioquin
    {
        /* extra vicum: ad oculum ordinarium redit, deinde solvitur */
        StatuaOculus o;

        l->oculi_locatus = FALSUM;
        si (!mundus_lusor_oculum_ponere(l, &o))
        {
            redde;
        }
        l->oculi_locatus  = VERUM;
        petitus           = o.locus;
    }
    statim    = !l->oculi_locatus;
    secandum  = caliginem_curare(l, secundae);
    si (!l->oculi_locatus || secandum)
    {
        l->oculi_impedita     = 0.0f;
        l->oculi_arcus.valet  = FALSUM;
        l->oculi_locus        = petitus;
        l->oculi_locatus      = VERUM;
        l->oculi_velum        = mundus_oculi_vici_tegitur(
            l->mundus.solum, petitus, &l->corpus, l->forma.altitudo)
            > 0.0f ? 1.0f : 0.0f;
    }
    alioquin si (!arcum_curare(l, petitus, passus, &restat))
    {
        si (   l->oculi_impedita > 0.0f && l->mores.oculus_vicorum
            && vestigium_petere(l, &petitus))
        {
            /* dum vestigia procedunt, arcus non quaeritur */
            l->oculi_impedita = l->oculi_impedita > OCULI_IMPEDITIO
                * 0.5f ? OCULI_IMPEDITIO * 0.5f : l->oculi_impedita;
        }
        /* cum persona motus est; deinde lenite ad petitum */
        delta = stereometria_subtrahere(petitus, l->oculi_locus);
        longa = stereometria_longitudo(delta);
        gradus  = longa * (1.0f - (f32)exp(-(f64)restat
            / (f64)MUNDUS_OCULI_VICI_SEQUELA));
        gradus  = gradus > MUNDUS_OCULI_VICI_CELERITAS * restat
            ? MUNDUS_OCULI_VICI_CELERITAS * restat : gradus;
        gradus  = gradum_versionis(l, gradus, restat);
        si (longa < 0.01f)
        {
            gradus = longa;
        }
        mundus_oculi_vici_movere(l->mundus.solum, &l->oculi_locus,
            petitus, gradus);
        si (!l->mores.oculus_vicorum && longa < 0.05f)
        {
            l->oculi_locatus = FALSUM;
        }
    }
    si (l->oculi_locatus)
    {
        visum_curare(l, secundae, statim || secandum);
    }
    l->oculi_corpus = corpus;
    tegitur         = l->oculi_locatus && mundus_oculi_vici_tegitur(
        l->mundus.solum, l->oculi_locus, &l->corpus, l->forma.altitudo)
        > 0.0f;
    l->oculi_velum += tegitur ? secundae / OCULI_VELI_ORTUS
        : -secundae / OCULI_VELI_TEMPUS;
    l->oculi_velum  = l->oculi_velum < 0.0f ? 0.0f
        : l->oculi_velum > 1.0f ? 1.0f : l->oculi_velum;
}

/* oculum liberum per 'secundae' vertere */
interior vacuum
oculum_vertere (
            MundusLusor* l,
                    f32  secundae)
{
    f32 dextrorsum;
    f32 sursum;

    si (!l->oculus_liber)
    {
        redde;
    }
    versionem_legere(l, &dextrorsum, &sursum);
    l->oculi_gyrus += dextrorsum * l->mores.oculi_celeritas
        * secundae;
    dum (l->oculi_gyrus >= 360.0f)
    {
        l->oculi_gyrus -= 360.0f;
    }
    dum (l->oculi_gyrus < 0.0f)
    {
        l->oculi_gyrus += 360.0f;
    }
    l->oculi_inclinatio -= sursum
        * l->mores.oculi_celeritas_inclinationis * secundae;
    si (l->oculi_inclinatio > l->mores.oculi_inclinatio_maxima)
    {
        l->oculi_inclinatio = l->mores.oculi_inclinatio_maxima;
    }
    si (l->oculi_inclinatio < l->mores.oculi_inclinatio_minima)
    {
        l->oculi_inclinatio = l->mores.oculi_inclinatio_minima;
    }
}

/* claves tentae purgantur, persona quiescit */
vacuum
mundus_lusor_quiescere (
    MundusLusor* l)
{
    memset(l->tentae, ZEPHYRUM, magnitudo(l->tentae));
    memset(l->versae, ZEPHYRUM, magnitudo(l->versae));
    l->manus_dextrorsum     = 0.0f;
    l->manus_sursum         = 0.0f;
    l->versio_dextrorsum    = 0.0f;
    l->versio_sursum        = 0.0f;
    l->cursus_manus         = FALSUM;
    l->cursus_clavis        = FALSUM;
    l->saltus_manus         = FALSUM;
    l->saltus_clavis        = FALSUM;
    l->corpus.intendit      = FALSUM;
    l->corpus.currere_vult  = FALSUM;
}

vacuum
mundus_lusor_oculum_curare (
    MundusLusor* l,
            f32  secundae)
{
    si (!l || !(secundae > 0.0f))
    {
        redde;
    }
    si (secundae > MUNDUS_LUSOR_GRADUS_OCULI)
    {
        secundae = MUNDUS_LUSOR_GRADUS_OCULI;
    }
    oculum_vertere(l, secundae);
    oculi_distantiam_curare(l, secundae);
    oculum_vicorum_curare(l, secundae);
}

vacuum
mundus_lusor_gradi (
    MundusLusor* l,
            f32  secundae)
{
    si (!l)
    {
        redde;
    }
    intentum_ponere(l);
    si (secundae > 0.0f)
    {
        mundus_gradi(&l->mundus, secundae > MUNDUS_LUSOR_GRADUS_MUNDI
            ? MUNDUS_LUSOR_GRADUS_MUNDI : secundae);
    }
}
