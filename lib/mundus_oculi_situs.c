/* mundus_oculi_situs.c - vide mundus_oculi_situs.h */

#include "mundus_oculi_situs.h"
#include "stereometria.h"
#include <math.h>
#include <string.h>

MundusOculiSitus
mundus_oculi_situs (
    f32 gyrus)
{
    MundusOculiSitus s;

    s.gyrus       = gyrus;
    s.inclinatio  = MUNDUS_OCULI_INCLINATIO;
    s.distantia   = MUNDUS_OCULI_DISTANTIA;
    s.campus      = MUNDUS_OCULI_CAMPUS;
    s.umerus      = 0.0f;
    s.elatio      = 0.0f;
    s.lenitur     = FALSUM;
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

    /* lamina (tectum super viam, subgrunda): neque in ea neque per eam */
    si (   mundus_solum_lamina(solum, p.x, p.z, &y)
        && p.y > y - MUNDUS_OCULI_SUB_LAMINA
        && p.y < y + MUNDUS_OCULI_SUPRA_SOLUM)
    {
        *superficies = y;
        redde VERUM;
    }
    si (!mundus_solum_summum(solum, p.x, p.z, &y))
    {
        redde FALSUM;
    }
    *superficies = y;
    redde p.y < y + MUNDUS_OCULI_SUPRA_SOLUM;
}

/* ut _impeditum, margine arto: loci arcus inter puncta probata */
#define MARGO_ARTUS  0.2f

interior b32
_arte_impeditum (
    constans MundusSolum* solum,
      StereometriaVector  p)
{
    f32 y = 0.0f;

    si (   mundus_solum_lamina(solum, p.x, p.z, &y)
        && p.y > y - MARGO_ARTUS && p.y < y + MARGO_ARTUS)
    {
        redde VERUM;
    }
    redde mundus_solum_summum(solum, p.x, p.z, &y) && p.y < y
        + MARGO_ARTUS;
}

/* visus sursum: @directa ad scopum, @petita infra IMAM. Quam partem
 * itineris ab IMA ad -MAXIMAM petita emensa est, eandem partem a
 * directa ad -MAXIMAM emetitur */
interior f32
_visum_attollere (
    f32 directa,
    f32 petita)
{
    f32 pars = (MUNDUS_OCULI_INCLINATIO_INFIMA - petita)
        / (MUNDUS_OCULI_INCLINATIO_INFIMA
            + MUNDUS_OCULI_INCLINATIO_MAXIMA);

    si (!(pars > 0.0f))
    {
        redde directa;
    }
    si (pars >= 1.0f)
    {
        redde -MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    redde directa - (directa + MUNDUS_OCULI_INCLINATIO_MAXIMA) * pars;
}

/* @scopus dextrorsum per situs->umerum, aut quantum liberum est: pars
 * per bisectiones quaeritur, ne oculus ad murum saliat */
interior StereometriaVector
_ad_umerum (
         constans MundusSolum* solum,
           StereometriaVector  scopus,
    constans MundusOculiSitus* situs)
{
                   f64 angulus = (f64)(situs->gyrus * STEREOMETRIA_PI
                       / 180.0f);
    StereometriaVector dextra;
                   f32 superficies  = 0.0f;
                   f32 libera       = 0.0f;
                   f32 impedita     = 1.0f;
                   i32 k;

    si (situs->umerus == 0.0f)
    {
        redde scopus;
    }
    dextra = stereometria_vector((f32)cos(angulus) * situs->umerus,
        0.0f, (f32)sin(angulus) * situs->umerus);
    si (!_impeditum(solum, stereometria_addere(scopus, dextra),
            &superficies))
    {
        redde stereometria_addere(scopus, dextra);
    }
    per (k = ZEPHYRUM; k < MUNDUS_OCULI_BISECTIONES; k++)
    {
        f32 media = (libera + impedita) * 0.5f;

        si (_impeditum(solum, stereometria_addere(scopus,
                stereometria_scalare(dextra, media)), &superficies))
        {
            impedita = media;
        }
        alioquin
        {
            libera = media;
        }
    }
    redde stereometria_addere(scopus, stereometria_scalare(dextra,
        libera));
}

/* y scopi: pars altitudinis supra pedes; natantis supra aquam, pro
 * parte qua pedes infra vadum demersi sunt */
interior f32
_libra_scopi (
     constans MundusSolum* solum,
    constans MundusCorpus* c,
                      f32  altitudo)
{
    f32 y            = c->y + altitudo * MUNDUS_OCULI_SCOPUS;
    f32 superficies  = 0.0f;
    f32 deest;
    f32 pars;

    si (   !solum
        || !mundus_solum_aqua(solum, c->x, c->z, &superficies, NIHIL))
    {
        redde y;
    }
    deest  = superficies + MUNDUS_OCULI_SUPRA_AQUAM - y;
    pars   = (superficies - c->y - MUNDUS_VADUM)
        / (MUNDUS_NATANDI_PROFUNDUM - MUNDUS_VADUM);
    si (!(deest > 0.0f) || !(pars > 0.0f))
    {
        redde y;
    }
    redde y + deest * (pars < 1.0f ? pars : 1.0f);
}

/* scopus et axis lineae oculi; inclinatio LINEAE (inter IMAM et
 * MAXIMAM) redditur */
interior f32
_lineam_parare (
         constans MundusSolum* solum,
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
    si (inclinatio < MUNDUS_OCULI_INCLINATIO_INFIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_INFIMA;
    }
    inclinatio += situs->elatio;
    si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    *scopus  = _ad_umerum(solum, stereometria_vector(c->x,
        _libra_scopi(solum, c, altitudo), c->z), situs);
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
                   b32 scandit;
                   i32 k;

    si (   !mundus || !mundus->corpora || !situs
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde 0.0f;
    }
    _lineam_parare(mundus->solum, &mundus->corpora[sequens], altitudo,
        situs, &scopus, &axis);
    scandit = mundus->corpora[sequens].scandit;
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
            /* scandens muro haeret: scopus ipse sub eo quod prominet
             * esse potest; linea ab aere proximo incipit */
            si (   scandit && !finis && !(libera > 0.0f)
                && d < MUNDUS_OCULI_SCANDENTIS)
            {
                perge;
            }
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

/* oculus ad distantiam minimam SUPRA superficiem sublatus: p; corpus
 * inde videtur? (domus aut rupes alta interposita: FALSUM) */
interior b32
_supra_videt (
         constans MundusSolum* solum,
           StereometriaVector  scopus,
           StereometriaVector  axis,
    constans MundusOculiSitus* situs,
           StereometriaVector* p)
{
    StereometriaVector q;
                   f32 d = situs->distantia
                       < MUNDUS_OCULI_DISTANTIA_MINIMA ? situs->distantia
                       : MUNDUS_OCULI_DISTANTIA_MINIMA;
                   f32 y        = 0.0f;
                   f32 prior_y  = scopus.y;
                   i32 k;

    *p = stereometria_subtrahere(scopus, stereometria_scalare(axis,
        d));
    /* supra laminam moles altior esse potest: iterum */
    per (k = ZEPHYRUM; k < III && _impeditum(solum, *p, &y); k++)
    {
        p->y = y + MUNDUS_OCULI_SUPRA_SOLUM;
    }
    per (k = I; k < LXIV; k++)
    {
        q = stereometria_addere(scopus, stereometria_scalare(
            stereometria_subtrahere(*p, scopus), (f32)k / 64.0f));
        si (mundus_solum_summum(solum, q.x, q.z, &y) && q.y < y)
        {
            redde FALSUM;
        }
        si (   mundus_solum_lamina(solum, q.x, q.z, &y)
            && (prior_y < y) != (q.y < y))
        {
            redde FALSUM;
        }
        prior_y = q.y;
    }
    redde VERUM;
}

f32
mundus_oculi_elatio (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs)
{
      MundusOculiSitus q;
    StereometriaVector scopus;
    StereometriaVector axis;
    StereometriaVector p;
                   f32 necesse;
                   f32 ima;
                   f32 e;
                   f32 d;
                   f32 maxima = 0.0f;
                   f32 optima = 0.0f;

    si (   !mundus || !mundus->corpora || !situs
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde 0.0f;
    }
    q         = *situs;
    q.elatio  = 0.0f;
    necesse   = q.distantia < MUNDUS_OCULI_DISTANTIA_MINIMA
        ? q.distantia : MUNDUS_OCULI_DISTANTIA_MINIMA;
    maxima    = mundus_oculi_distantia_libera(mundus, sequens, altitudo,
        &q);
    si (maxima >= necesse)
    {
        redde 0.0f;
    }
    ima = _lineam_parare(mundus->solum, &mundus->corpora[sequens],
        altitudo, &q, &scopus, &axis);
    si (_supra_videt(mundus->solum, scopus, axis, &q, &p))
    {
        redde 0.0f;
    }
    per (e = MUNDUS_OCULI_ELATIONIS_GRADUS; ima + e
        <= MUNDUS_OCULI_INCLINATIO_MAXIMA; e
        += MUNDUS_OCULI_ELATIONIS_GRADUS)
    {
        q.elatio  = e;
        d         = mundus_oculi_distantia_libera(mundus, sequens,
            altitudo, &q);
        si (d >= necesse)
        {
            redde e;
        }
        si (d > maxima)
        {
            maxima = d;
            optima = e;
        }
    }
    redde optima;
}

f32
mundus_oculi_elationem_lenire (
    f32 praesens,
    f32 petita,
    f32 secundae)
{
    si (!(secundae > 0.0f))
    {
        redde praesens;
    }
    redde praesens + (petita - praesens) * (1.0f
        - (f32)exp(-(f64)secundae / (petita > praesens
            ? (f64)MUNDUS_OCULI_ELATIONIS_ASCENSUS
            : (f64)MUNDUS_OCULI_REDITUS)));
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

/* MURI IUXTA OCULUM: planum propinquum latius est quam punctum. Murus
 * humilis (lorica scalarum) iuxta oculum et paulo altior eo in visum
 * secaret; oculus tantum tollitur ut super eum spectet. Distantia ad
 * cellam ipsam (non ad puncta) mensuratur, ut sine saltu crescat; muri
 * multo altiores neglegi necesse est */
#define MURI_PROPE        0.3f   /* hic tota elatio */
#define MURI_LONGE        0.7f   /* hic nulla */
#define MURI_SUPRA        0.15f
#define MURI_ALTITUDO     1.0f   /* usque huc tollitur */
#define MURI_FINIS        1.5f   /* hinc non iam */
#define MURI_CELLA        (1.0f / (f32)MUNDUS_CELLAE_PER_UNITATEM)

interior f32
_ultra_cellam (
    f32 ima,
    f32 p)
{
    redde p < ima ? ima - p : p > ima + MURI_CELLA ? p - ima
        - MURI_CELLA : 0.0f;
}

interior f32
_super_muros (
    constans MundusSolum* solum,
      StereometriaVector  p)
{
    f32 elatio  = 0.0f;
    f32 y       = 0.0f;
    s32 imus_x;
    s32 imus_z;
    s32 i;
    s32 j;

    si (!solum)
    {
        redde 0.0f;
    }
    imus_x = (s32)floor((f64)((p.x - solum->origo_x) / MURI_CELLA));
    imus_z = (s32)floor((f64)((p.z - solum->origo_z) / MURI_CELLA));
    per (i = imus_x - III; i <= imus_x + III; i++)
    {
        per (j = imus_z - III; j <= imus_z + III; j++)
        {
            f32 x   = solum->origo_x + (f32)i * MURI_CELLA;
            f32 z   = solum->origo_z + (f32)j * MURI_CELLA;
            f32 dx  = _ultra_cellam(x, p.x);
            f32 dz  = _ultra_cellam(z, p.z);
            f32 d   = (f32)sqrt((f64)(dx * dx + dz * dz));
            f32 necesse;

            si (   d >= MURI_LONGE
                || !mundus_solum_summum(solum, x + MURI_CELLA * 0.5f,
                       z + MURI_CELLA * 0.5f, &y))
            {
                perge;
            }
            necesse = y + MURI_SUPRA - p.y;
            si (necesse >= MURI_FINIS)
            {
                perge;
            }
            si (necesse > MURI_ALTITUDO)
            {
                necesse = MURI_ALTITUDO * (MURI_FINIS - necesse)
                    / (MURI_FINIS - MURI_ALTITUDO);
            }
            si (d > MURI_PROPE)
            {
                necesse *= (MURI_LONGE - d) / (MURI_LONGE
                    - MURI_PROPE);
            }
            elatio = necesse > elatio ? necesse : elatio;
        }
    }
    si (!(elatio > 0.0f))
    {
        redde 0.0f;
    }
    /* sub tecto eo usque tantum quo libere spectat */
    si (   mundus_solum_lamina(solum, p.x, p.z, &y) && p.y < y
        && p.y + elatio > y - MUNDUS_OCULI_SUB_LAMINA)
    {
        elatio  = y - MUNDUS_OCULI_SUB_LAMINA - p.y;
        elatio  = elatio > 0.0f ? elatio : 0.0f;
    }
    redde elatio;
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
         MundusOculiSitus  elatus;
       StereometriaVector  scopus;
       StereometriaVector  axis;
       StereometriaVector  p;
                      f32  inclinatio;
                      f32  libera;
                      f32  planum;
                      f32  super;

    si (   !mundus || !mundus->corpora || !situs || !oculus
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde FALSUM;
    }
    c           = &mundus->corpora[sequens];
    inclinatio  = _lineam_parare(mundus->solum, c, altitudo, situs,
        &scopus, &axis);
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
         * denuo ad scopum directus; sed si domus interposita corpus
         * celaret, oculus super corpus scandit */
        si (_supra_videt(mundus->solum, scopus, axis, situs, &p))
        {
            planum = (f32)sqrt((f64)((p.x - scopus.x) * (p.x
                - scopus.x) + (p.z - scopus.z) * (p.z - scopus.z)));
            inclinatio = (f32)(atan2((f64)(p.y - scopus.y),
                (f64)planum) * 180.0 / (f64)STEREOMETRIA_PI);
            si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
            {
                inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
            }
        }
        alioquin
        {
            si (!situs->lenitur)
            {
                elatus         = *situs;
                elatus.elatio  = mundus_oculi_elatio(mundus, sequens,
                    altitudo, situs);
                inclinatio     = _lineam_parare(mundus->solum, c,
                    altitudo, &elatus, &scopus, &axis);
                libera         = mundus_oculi_distantia_libera(mundus,
                    sequens, altitudo, &elatus);
            }
            p = stereometria_subtrahere(scopus,
                stereometria_scalare(axis, libera));
        }
    }
    super = _super_muros(mundus->solum, p);
    si (super > 0.0f)
    {
        f64 longe = sqrt((f64)((p.x - scopus.x) * (p.x - scopus.x)
            + (p.z - scopus.z) * (p.z - scopus.z)));
        f64 prius = atan2((f64)(p.y - scopus.y), longe);

        /* corpus eodem loco imaginis manet */
        p.y        += super;
        inclinatio += (f32)((atan2((f64)(p.y - scopus.y), longe)
            - prius) * 180.0 / (f64)STEREOMETRIA_PI);
        si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
        {
            inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
        }
    }
    oculus->locus = p;
    oculus->gyrus = situs->gyrus;
    oculus->inclinatio   = _visum_attollere(inclinatio,
        situs->inclinatio);
    oculus->campus       = situs->campus;
    oculus->prope        = MUNDUS_OCULI_PROPE;
    oculus->illuminatum  = VERUM;
    oculus->lux          = statua_lux_mundi(MUNDUS_GYRUS,
        MUNDUS_INCLINATIO);
    redde VERUM;
}


/* ==================================================
 * Oculus vicorum
 * ================================================== */

#define VICI_ELATIONIS_GRADUS 4.0f
#define VICI_DISTANTIAE_GRADUS 0.5f
#define PRETIUM_GRADUS        0.03f
#define PRETIUM_DISTANTIAE    0.25f
#define PRETIUM_TEGMINIS      1.1f
#define PRETIUM_CONSTANTIAE   0.25f

interior f32
_pretium_loci (
    f32 elatio,
    f32 distantia,
    f32 plena,
    b32 tectus)
{
    redde elatio * PRETIUM_GRADUS + (distantia < plena ? plena
        - distantia : distantia - plena) * PRETIUM_DISTANTIAE
        + (tectus ? PRETIUM_TEGMINIS : 0.0f);
}

/* optima distantia ad elationem q->elatio: linea libera, aut punctum
 * liberum ultra impedimentum. Redde: pretium; negativum si nihil */
interior f32
_locum_aestimare (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* q,
                          f32* distantia)
{
    StereometriaVector scopus;
    StereometriaVector axis;
                   f32 libera = mundus_oculi_distantia_libera(mundus,
                       sequens, altitudo, q);
                   f32 minima = q->distantia < MUNDUS_OCULI_VICI_MINIMA
                       ? q->distantia : MUNDUS_OCULI_VICI_MINIMA;
                   f32 optimum  = -1.0f;
                   f32 y        = 0.0f;
                   f32 d;

    si (libera >= minima)
    {
        *distantia  = libera;
        optimum     = _pretium_loci(q->elatio, libera, q->distantia,
            FALSUM);
    }
    _lineam_parare(mundus->solum, &mundus->corpora[sequens], altitudo,
        q,
        &scopus, &axis);
    per (d = minima; d <= MUNDUS_OCULI_VICI_MAXIMA; d
        += VICI_DISTANTIAE_GRADUS)
    {
        f32 pretium = _pretium_loci(q->elatio, d, q->distantia, VERUM);

        si (   (optimum < 0.0f || pretium < optimum)
            && !_impeditum(mundus->solum, stereometria_subtrahere(
                   scopus, stereometria_scalare(axis, d)), &y))
        {
            optimum     = pretium;
            *distantia  = d;
        }
    }
    redde optimum;
}

b32
mundus_oculi_vici_petere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
           MundusOculiElectio* electio,
           StereometriaVector* petitus)
{
      MundusOculiSitus q;
    MundusOculiElectio optima;
    StereometriaVector scopus;
    StereometriaVector axis;
                   f32 optimum  = -1.0f;
                   f32 finis    = MUNDUS_OCULI_VICI_INCLINATIO;
                   f32 ima;
                   f32 e;

    si (   !mundus || !mundus->corpora || !situs || !electio || !petitus
        || sequens >= mundus->corporum || !(situs->distantia > 0.0f))
    {
        redde FALSUM;
    }
    memset(&optima, ZEPHYRUM, magnitudo(optima));
    q         = *situs;
    q.elatio  = 0.0f;
    ima       = _lineam_parare(mundus->solum, &mundus->corpora[sequens],
        altitudo, &q, &scopus, &axis);
    /* manus lusoris praeruptius petere potest */
    finis     = ima > finis ? ima : finis;
    per (e = 0.0f; ima + e <= finis; e += VICI_ELATIONIS_GRADUS)
    {
        f32 d = 0.0f;
        f32 pretium;

        q.elatio  = e;
        pretium   = _locum_aestimare(mundus, sequens, altitudo, &q, &d);
        si (pretium < 0.0f)
        {
            perge;
        }
        si (electio->valet && electio->elatio == e)
        {
            pretium = pretium > PRETIUM_CONSTANTIAE ? pretium
                - PRETIUM_CONSTANTIAE : 0.0f;
        }
        si (!optima.valet || pretium < optimum)
        {
            optimum           = pretium;
            optima.valet      = VERUM;
            optima.elatio     = e;
            optima.distantia  = d;
        }
    }
    si (!optima.valet)
    {
        StatuaOculus o;

        electio->valet  = FALSUM;
        q               = *situs;
        q.lenitur       = FALSUM;
        si (!mundus_oculum_ponere(mundus, sequens, altitudo, &q, &o))
        {
            redde FALSUM;
        }
        *petitus = o.locus;
        redde VERUM;
    }
    *electio = optima;
    q.elatio = optima.elatio;
    _lineam_parare(mundus->solum, &mundus->corpora[sequens], altitudo,
        &q, &scopus, &axis);
    *petitus  = stereometria_subtrahere(scopus,
        stereometria_scalare(axis, optima.distantia));
    redde VERUM;
}

vacuum
mundus_oculi_vici_movere (
    constans MundusSolum* solum,
      StereometriaVector* oculus,
      StereometriaVector  petitus,
                     f32  via)
{
    StereometriaVector delta = stereometria_subtrahere(petitus,
        *oculus);
    StereometriaVector p;
                   f32 longa  = stereometria_longitudo(delta);
                   f32 y      = 0.0f;
                   i32 k;

    si (!(longa > 0.0f) || !(via > 0.0f))
    {
        redde;
    }
    si (longa > via)
    {
        delta = stereometria_scalare(delta, via / longa);
    }
    /* recta; deinde secundum murum (x sola, z sola) */
    per (k = ZEPHYRUM; k < III; k++)
    {
        p = stereometria_vector(oculus->x + (k == II ? 0.0f : delta.x),
            oculus->y + delta.y, oculus->z + (k == I ? 0.0f : delta.z));
        si (!_impeditum(solum, p, &y))
        {
            *oculus = p;
            redde;
        }
        /* tectum paulo altius: supra id */
        y += MUNDUS_OCULI_SUPRA_SOLUM + 0.01f;
        si (y > p.y && y - oculus->y <= via)
        {
            p.y = y;
            si (!_impeditum(solum, p, &y))
            {
                *oculus = p;
                redde;
            }
        }
    }
    /* murus: sursum */
    p    = *oculus;
    p.y  += via;
    si (!_impeditum(solum, p, &y))
    {
        *oculus = p;
        redde;
    }
    /* oculus ipse iam impeditus: exeat; aliter in aere libero maneat */
    si (_impeditum(solum, *oculus, &y))
    {
        per (k = ZEPHYRUM; k < III && _impeditum(solum, p, &y); k++)
        {
            p.y = y + MUNDUS_OCULI_SUPRA_SOLUM + 0.01f;
        }
        *oculus = p;
    }
}

#define PATENTIS_GRADUS      0.35f

b32
mundus_oculi_vici_patet (
    constans MundusSolum* solum,
      StereometriaVector  a,
      StereometriaVector  b)
{
    StereometriaVector delta  = stereometria_subtrahere(b, a);
                   f32 y      = 0.0f;
                   s32 n = (s32)(stereometria_longitudo(delta)
                       / PATENTIS_GRADUS) + I;
                   s32 k;

    per (k = ZEPHYRUM; k <= n; k++)
    {
        si (_impeditum(solum, stereometria_addere(a,
            stereometria_scalare(delta, (f32)k / (f32)n)), &y))
        {
            redde FALSUM;
        }
    }
    redde VERUM;
}

/* centrum arcuum: scopus sine umero */
interior StereometriaVector
_arcus_centrum (
    constans Mundus* mundus,
                i32  sequens,
                f32  altitudo)
{
    constans MundusCorpus* c = &mundus->corpora[sequens];

    redde stereometria_vector(c->x, _libra_scopi(mundus->solum, c,
        altitudo), c->z);
}

/* oculus gyri g spectat (sin g, -cos g): ipse ex adverso stat */
interior StereometriaVector
_arcus_punctum (
    StereometriaVector centrum,
                   f32 gyrus,
                   f32 angulus,
                   f32 distantia)
{
    f64 g       = (f64)gyrus * (f64)STEREOMETRIA_PI / 180.0;
    f64 a       = (f64)angulus * (f64)STEREOMETRIA_PI / 180.0;
    f32 planum  = distantia * (f32)cos(a);

    redde stereometria_vector(centrum.x - planum * (f32)sin(g),
        centrum.y + distantia * (f32)sin(a), centrum.z + planum
            * (f32)cos(g));
}

interior vacuum
_arcus_legere (
    StereometriaVector  centrum,
    StereometriaVector  locus,
                   f32* gyrus,
                   f32* angulus,
                   f32* distantia)
{
    f32 x       = locus.x - centrum.x;
    f32 y       = locus.y - centrum.y;
    f32 z       = locus.z - centrum.z;
    f64 planum  = sqrt((f64)(x * x + z * z));

    *gyrus      = (f32)(atan2(-(f64)x, (f64)z) * 180.0
        / (f64)STEREOMETRIA_PI);
    *angulus    = (f32)(atan2((f64)y, planum) * 180.0
        / (f64)STEREOMETRIA_PI);
    *distantia  = (f32)sqrt((f64)(x * x + y * y + z * z));
}

interior f32
_absolutum (
    f32 valor)
{
    redde valor < 0.0f ? -valor : valor;
}

/* secundae quas segmentum postulat: nec locus nec visus nimis celer */
interior f32
_arcus_mora (
    constans MundusOculiArcus* a,
                          s32  k)
{
    f32 g = _absolutum(a->gyri[k + I] - a->gyri[k]);
    f32 e = _absolutum(a->anguli[k + I] - a->anguli[k]);
    f32 d = _absolutum(a->distantiae[k + I] - a->distantiae[k]);
    f32 maxima    = a->distantiae[k] > a->distantiae[k + I]
        ? a->distantiae[k] : a->distantiae[k + I];
    f32 versio    = (f32)sqrt((f64)(g * g + e * e))
        / MUNDUS_OCULI_ARCUS_VERSIO;
    f32 minimus   = a->anguli[k] < a->anguli[k + I] ? a->anguli[k]
        : a->anguli[k + I];
    f32 planum    = maxima * (f32)cos((f64)(minimus
        * STEREOMETRIA_PI / 180.0f));
    f32 circuli      = planum * g * STEREOMETRIA_PI / 180.0f;
    f32 altitudinis  = maxima * e * STEREOMETRIA_PI / 180.0f;
    f32 via       = (f32)sqrt((f64)(circuli * circuli + altitudinis
        * altitudinis + d * d)) / MUNDUS_OCULI_VICI_CELERITAS;

    redde (versio > via ? versio : via) + 0.0001f;
}

interior StereometriaVector
_arcus_locus (
               StereometriaVector  centrum,
        constans MundusOculiArcus* a,
                              s32  k,
                              f32  u)
{
    redde _arcus_punctum(centrum, a->gyri[k] + (a->gyri[k + I]
        - a->gyri[k]) * u, a->anguli[k] + (a->anguli[k + I]
        - a->anguli[k]) * u, a->distantiae[k] + (a->distantiae[k + I]
        - a->distantiae[k]) * u);
}

#define ARCUS_GRADUS_SECUNDAE  0.018f   /* fere 0.35 unitatis */
#define PRETIUM_ARCUS_CELATI   1.5f

/* secundae totae; negativa si alicubi impeditur. Initium ipsum non
 * iudicatur: ibi oculus iam est */
interior f32
_arcum_aestimare (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
           StereometriaVector  centrum,
    constans MundusOculiArcus* a,
                          f32  optimum)
{
    f32 summa  = 0.0f;
    f32 y      = 0.0f;
    s32 k;
    s32 i;

    per (k = ZEPHYRUM; k + I < MUNDUS_OCULI_ARCUS_PUNCTA; k++)
    {
        f32 mora  = _arcus_mora(a, k);
        s32 n     = (s32)(mora / ARCUS_GRADUS_SECUNDAE) + I;

        summa += mora;
        si (optimum >= 0.0f && summa >= optimum)
        {
            redde -1.0f;
        }
        per (i = I; i <= n; i++)
        {
            StereometriaVector p = _arcus_locus(centrum, a, k, (f32)i
                / (f32)n);

            si (_impeditum(mundus->solum, p, &y))
            {
                redde -1.0f;
            }
            /* quisque sextus: persona videtur? */
            si (   i % VI == ZEPHYRUM
                && mundus_oculi_vici_tegitur(mundus->solum, p,
                       &mundus->corpora[sequens], altitudo) > 0.0f)
            {
                summa += (PRETIUM_ARCUS_CELATI - 1.0f)
                    * ARCUS_GRADUS_SECUNDAE * 6.0f;
            }
        }
    }
    redde summa;
}

b32
mundus_oculi_arcum_struere (
        constans Mundus* mundus,
                    i32  sequens,
                    f32  altitudo,
     StereometriaVector  locus,
     StereometriaVector  petitus,
       MundusOculiArcus* arcus)
{
    hic_manens constans f32 ANGULI[] = { 0.0f, 32.0f, 46.0f, 58.0f,
        68.0f };
    hic_manens constans f32 DISTANTIAE[] = { 0.0f, 4.0f, 7.0f, 11.0f,
        16.0f };
      MundusOculiArcus a;
    StereometriaVector centrum;
                   f32 optimum = -1.0f;
                   f32 g0;
                   f32 g1;
                   f32 e0;
                   f32 e1;
                   f32 d0;
                   f32 d1;
                   f32 delta;
                   i32 i;
                   i32 j;
                   i32 k;

    si (!arcus)
    {
        redde FALSUM;
    }
    memset(arcus, ZEPHYRUM, magnitudo(*arcus));
    si (   !mundus || !mundus->corpora || sequens >= mundus->corporum)
    {
        redde FALSUM;
    }
    memset(&a, ZEPHYRUM, magnitudo(a));
    centrum = _arcus_centrum(mundus, sequens, altitudo);
    _arcus_legere(centrum, locus, &g0, &e0, &d0);
    _arcus_legere(centrum, petitus, &g1, &e1, &d1);
    delta = g1 - g0;
    delta -= delta > 180.0f ? 360.0f : 0.0f;
    delta += delta < -180.0f ? 360.0f : 0.0f;
    per (k = ZEPHYRUM; k < II; k++)
    {
        /* brevior circuitus, deinde longior */
        f32 versus = k == ZEPHYRUM ? delta : delta > 0.0f ? delta
            - 360.0f : delta + 360.0f;

        per (i = ZEPHYRUM; i < magnitudo(ANGULI) / magnitudo(ANGULI[0]);
            i++)
        {
            per (j = ZEPHYRUM; j < magnitudo(DISTANTIAE)
                / magnitudo(DISTANTIAE[0]); j++)
            {
                f32 medius     = i ? ANGULI[i] : e0 > e1 ? e0 : e1;
                f32 distantia  = j ? DISTANTIAE[j] : d0 > d1 ? d0 : d1;
                f32 pretium;

                medius = medius > 68.0f ? 68.0f : medius;
                a.gyri[ZEPHYRUM] = g0;
                a.gyri[I] = g0;
                a.gyri[II] = g0 + versus;
                a.gyri[III] = g0 + versus;
                a.anguli[ZEPHYRUM] = e0;
                a.anguli[I] = medius;
                a.anguli[II] = medius;
                a.anguli[III] = e1;
                a.distantiae[ZEPHYRUM] = d0;
                a.distantiae[I] = distantia;
                a.distantiae[II] = distantia;
                a.distantiae[III] = d1;
                pretium = _arcum_aestimare(mundus, sequens, altitudo,
                    centrum, &a, optimum);
                si (   pretium >= 0.0f && (optimum < 0.0f
                    || pretium < optimum))
                {
                    optimum       = pretium;
                    *arcus        = a;
                    arcus->valet  = VERUM;
                }
            }
        }
    }
    redde arcus->valet;
}

b32
mundus_oculi_arcum_sequi (
        constans Mundus* mundus,
                    i32  sequens,
                    f32  altitudo,
                    f32  secundae,
       MundusOculiArcus* arcus,
     StereometriaVector* locus)
{
    StereometriaVector centrum;
    StereometriaVector p;

    si (!mundus || !arcus || !locus || !arcus->valet)
    {
        redde FALSUM;
    }
    centrum = _arcus_centrum(mundus, sequens, altitudo);
    dum (secundae > 0.0f)
    {
        f32 mora    = _arcus_mora(arcus, arcus->segmentum);
        f32 restat  = (1.0f - arcus->pars) * mora;

        si (secundae < restat)
        {
            arcus->pars += secundae / mora;
            frange;
        }
        secundae -= restat;
        si (arcus->segmentum + II >= MUNDUS_OCULI_ARCUS_PUNCTA)
        {
            arcus->pars   = 1.0f;
            arcus->valet  = FALSUM;
            frange;
        }
        arcus->segmentum++;
        arcus->pars = 0.0f;
    }
    p = _arcus_locus(centrum, arcus, arcus->segmentum, arcus->pars);
    si (_arte_impeditum(mundus->solum, p))
    {
        arcus->valet = FALSUM;
        redde FALSUM;
    }
    *locus = p;
    redde VERUM;
}

#define GYRI_VICI            XLVIII
#define PRETIUM_DECLINATIONIS 0.02f
#define PRETIUM_CELATIONIS    3.0f
#define PRETIUM_PARIETUM      3.0f
#define PARIETUM_COLUMNAE     VIII
#define PARIETUM_LINEAE       V
#define PARIETUM_GRADUS       0.35f
#define PARIETUM_FINIS        2.6f

f32
mundus_oculi_vici_parietes (
     constans MundusSolum* solum,
    constans StatuaOculus* oculus)
{
    f32 g;
    f32 i;
    f32 semi;
    s32 tecta = ZEPHYRUM;
    s32 a;
    s32 b;

    si (!solum || !oculus)
    {
        redde 0.0f;
    }
    g     = oculus->gyrus * STEREOMETRIA_PI / 180.0f;
    i     = oculus->inclinatio * STEREOMETRIA_PI / 180.0f;
    semi  = (f32)tan((f64)(oculus->campus * STEREOMETRIA_PI / 360.0f));
    per (a = ZEPHYRUM; a < PARIETUM_COLUMNAE; a++)
    {
        per (b = ZEPHYRUM; b < PARIETUM_LINEAE; b++)
        {
            f32 u = (((f32)a + 0.5f) / (f32)PARIETUM_COLUMNAE * 2.0f
                - 1.0f) * semi * 16.0f / 9.0f;
            f32 v = (((f32)b + 0.5f) / (f32)PARIETUM_LINEAE * 2.0f
                - 1.0f) * semi;
            f32 ante  = (f32)cos((f64)i) + v * (f32)sin((f64)i);
            f32 r_x   = (f32)sin((f64)g) * ante + (f32)cos((f64)g) * u;
            f32 r_y   = v * (f32)cos((f64)i) - (f32)sin((f64)i);
            f32 r_z   = -(f32)cos((f64)g) * ante + (f32)sin((f64)g) * u;
            f32 t;

            per (t = PARIETUM_GRADUS; t < PARIETUM_FINIS; t
                += PARIETUM_GRADUS)
            {
                f32 y = 0.0f;

                si (   mundus_solum_summum(solum, oculus->locus.x + r_x
                        * t, oculus->locus.z + r_z * t, &y)
                    && oculus->locus.y + r_y * t < y)
                {
                    tecta++;
                    frange;
                }
            }
        }
    }
    redde (f32)tecta / (f32)(PARIETUM_COLUMNAE * PARIETUM_LINEAE);
}

interior f32
_gyrum_quaerere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
                          b32  patens)
{

      MundusOculiSitus q;
    MundusOculiElectio electio;
    StereometriaVector petitus;
          StatuaOculus oculus;
                   f32 optimus;
                   f32 minimum = 1000.0f;
                   s32 k;

    si (!mundus || !situs)
    {
        redde 0.0f;
    }
    q        = *situs;
    optimus  = situs->gyrus;
    per (k = ZEPHYRUM; k < GYRI_VICI; k++)
    {
        f32 versus = 360.0f / (f32)GYRI_VICI * (f32)k;
        f32 pretium;

        memset(&electio, ZEPHYRUM, magnitudo(electio));
        q.gyrus = situs->gyrus + versus;
        q.gyrus = q.gyrus >= 360.0f ? q.gyrus - 360.0f : q.gyrus;
        si (   !mundus_oculi_vici_petere(mundus, sequens, altitudo, &q,
                   &electio, &petitus)
            || !electio.valet)
        {
            perge;
        }
        pretium = PRETIUM_DECLINATIONIS * (versus > 180.0f ? 360.0f
            - versus : versus) + electio.elatio * PRETIUM_GRADUS
            + (q.distantia > electio.distantia ? q.distantia
                - electio.distantia : 0.0f) * PRETIUM_DISTANTIAE
            + mundus_oculi_vici_tegitur(mundus->solum, petitus,
                &mundus->corpora[sequens], altitudo)
                * PRETIUM_CELATIONIS;
        si (   patens && pretium < minimum
            && mundus_oculum_vici_ponere(mundus, sequens, altitudo, &q,
                   petitus, &oculus))
        {
            pretium += PRETIUM_PARIETUM * mundus_oculi_vici_parietes(
                mundus->solum, &oculus);
        }
        si (pretium < minimum)
        {
            minimum = pretium;
            optimus = q.gyrus;
        }
    }
    redde optimus;
}

f32
mundus_oculi_vici_gyrus (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs)
{
    redde _gyrum_quaerere(mundus, sequens, altitudo, situs, FALSUM);
}

f32
mundus_oculi_vici_gyrus_patens (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs)
{
    redde _gyrum_quaerere(mundus, sequens, altitudo, situs, VERUM);
}

#define GYRI_PETITI     XXXII
#define PRETIUM_VERSUS  0.008f

f32
mundus_oculi_gyrus_liber (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs)
{
    MundusOculiSitus q;
                 f32 optimus  = 0.0f;
                 f32 summa    = -1000.0f;
                 s32 k;

    si (!mundus || !situs)
    {
        redde 0.0f;
    }
    q         = *situs;
    q.elatio  = 0.0f;
    optimus   = situs->gyrus;
    per (k = ZEPHYRUM; k < GYRI_PETITI; k++)
    {
        f32 versus = 360.0f / (f32)GYRI_PETITI * (f32)k;
        f32 bonum;

        q.gyrus = situs->gyrus + versus;
        q.gyrus = q.gyrus >= 360.0f ? q.gyrus - 360.0f : q.gyrus;
        bonum    = mundus_oculi_distantia_libera(mundus, sequens,
            altitudo, &q) - PRETIUM_VERSUS * (versus > 180.0f ? 360.0f
            - versus : versus);
        si (bonum > summa)
        {
            summa    = bonum;
            optimus  = q.gyrus;
        }
    }
    redde optimus;
}

f32
mundus_oculi_vici_tegitur (
     constans MundusSolum* solum,
       StereometriaVector  oculus,
    constans MundusCorpus* corpus,
                      f32  altitudo)
{
    f32 d_x     = corpus->x - oculus.x;
    f32 d_z     = corpus->z - oculus.z;
    f32 longa   = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    f32 maxima  = 0.0f;
    s32 linea;
    i32 k;

    si (longa < 0.001f)
    {
        longa = 0.001f;
    }
    per (linea = -I; linea <= I; linea++)
    {
        f32 meta_x  = corpus->x - d_z / longa * 0.3f * (f32)linea;
        f32 meta_z  = corpus->z + d_x / longa * 0.3f * (f32)linea;
        f32 meta_y  = corpus->y + altitudo * MUNDUS_OCULI_SCOPUS;
        f32 prior   = oculus.y;
        f32 pars    = 0.0f;

        per (k = I; k < LXIV; k++)
        {
            f32 u    = (f32)k / 64.0f;
            f32 x    = oculus.x + (meta_x - oculus.x) * u;
            f32 z    = oculus.z + (meta_z - oculus.z) * u;
            f32 alt  = oculus.y + (meta_y - oculus.y) * u;
            f32 y    = 0.0f;

            si (   (mundus_solum_summum(solum, x, z, &y) && alt < y)
                || (mundus_solum_lamina(solum, x, z, &y)
                    && (prior < y) != (alt < y)))
            {
                pars += 1.0f / 63.0f;
            }
            prior = alt;
        }
        maxima = pars > maxima ? pars : maxima;
    }
    redde maxima;
}

b32
mundus_oculum_vici_ponere (
              constans Mundus* mundus,
                          i32  sequens,
                          f32  altitudo,
    constans MundusOculiSitus* situs,
           StereometriaVector  locus,
                 StatuaOculus* oculus)
{
    StereometriaVector scopus;
    StereometriaVector axis;
                   f32 d_x;
                   f32 d_z;
                   f32 planum;
                   f32 inclinatio;

    si (!mundus_oculum_ponere(mundus, sequens, altitudo, situs, oculus))
    {
        redde FALSUM;
    }
    _lineam_parare(mundus->solum, &mundus->corpora[sequens], altitudo,
        situs, &scopus, &axis);
    d_x     = scopus.x - locus.x;
    d_z     = scopus.z - locus.z;
    planum  = (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
    inclinatio  = (f32)(atan2((f64)(locus.y - scopus.y), (f64)planum)
        * 180.0 / (f64)STEREOMETRIA_PI);
    si (inclinatio > MUNDUS_OCULI_INCLINATIO_MAXIMA)
    {
        inclinatio = MUNDUS_OCULI_INCLINATIO_MAXIMA;
    }
    oculus->locus       = locus;
    oculus->inclinatio  = _visum_attollere(inclinatio,
        situs->inclinatio);
    /* oculus gyri g spectat (sin g, 0, -cos g) */
    si (planum > 0.3f)
    {
        oculus->gyrus = (f32)(atan2((f64)d_x, -(f64)d_z) * 180.0
            / (f64)STEREOMETRIA_PI);
        si (oculus->gyrus < 0.0f)
        {
            oculus->gyrus += 360.0f;
        }
    }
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
