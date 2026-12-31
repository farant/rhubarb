/* artus.c - vide artus.h */

#include "artus.h"
#include "membrum_flexum.h"
#include <math.h>

#define GRADUS          (STEREOMETRIA_PI / 180.0f)
#define MINIMUM         0.00001f
#define FLEXIO_CERTA    0.05f    /* pars ossis: polus notus */
#define PLANTA_MAXIMA   35.0f    /* gradus: planta clivo cedit */
#define PES_STANS       0.02f    /* altitudinis: pes paene in solo */
#define CRUS_TENSUM     0.995f

interior StereometriaVector
_locus (
    constans StereometriaMatrix* m)
{
    redde stereometria_vector(m->e[XII], m->e[XIII], m->e[XIV]);
}

interior f32
_finire (
    f32 v,
    f32 minimum,
    f32 maximum)
{
    redde v < minimum ? minimum : v > maximum ? maximum : v;
}

/* rotatio brevissima directionis @a in @b, ad @limitem (radiani) */
interior StereometriaQuaternio
_arcus (
    StereometriaVector a,
    StereometriaVector b,
                   f32 limes)
{
    StereometriaVector axis     = stereometria_crux(a, b);
                   f32 sinus    = stereometria_longitudo(axis);
                   f32 cosinus  = stereometria_productum(a, b);
                   f32 angulus  = (f32)atan2((f64)sinus, (f64)cosinus);

    si (sinus < MINIMUM && cosinus < 0.0f)
    {
        /* oppositae: axis quivis perpendicularis */
        axis = stereometria_crux(a, fabs((f64)a.y) < 0.9
            ? stereometria_vector(0.0f, 1.0f, 0.0f)
            : stereometria_vector(1.0f, 0.0f, 0.0f));
    }
    redde stereometria_quaternio_ex_axe(axis, angulus > limes ? limes
        : angulus);
}

vacuum
artus_os_vertere (
         constans Sceletus* s,
        StereometriaMatrix* m,
                       i32  os,
     StereometriaQuaternio  q)
{
    StereometriaVector c = _locus(&m[s->nodi[os]]);

    sceletus_partem_movere(s->statua, m, s->nodi[os],
        stereometria_ex_trs(stereometria_subtrahere(c,
            stereometria_quaternio_vertere(q, c)), q,
            stereometria_vector(1.0f, 1.0f, 1.0f)));
}

/* os ab articulo suo ita vertit ut articulus @ad in @metam cadat */
interior vacuum
_dirigere (
        constans Sceletus* s,
       StereometriaMatrix* m,
                      i32  os,
                      i32  ad,
       StereometriaVector  meta)
{
    StereometriaVector c = _locus(&m[s->nodi[os]]);

    artus_os_vertere(s, m, os, _arcus(stereometria_subtrahere(
        _locus(&m[s->nodi[ad]]), c), stereometria_subtrahere(meta, c),
        STEREOMETRIA_PI));
}

interior StereometriaVector
_axis (
              constans Sceletus* s,
    constans StereometriaMatrix* m,
                            i32  os,
    constans StereometriaVector* axes)
{
    StereometriaVector v;
    v = stereometria_directionem_transformare(m[s->nodi[os]], axes[os]);
    redde stereometria_normalizare(v);
}

/* meta propius quam flexio maxima sinit foras ducitur */
interior StereometriaVector
_metam_finire (
    StereometriaVector radix,
    StereometriaVector meta,
                   f32 a,
                   f32 b,
                   f32 flexio)
{
    StereometriaVector via  = stereometria_subtrahere(meta, radix);
                   f32 d    = stereometria_longitudo(via);
                   f32 q = a * a + b * b + 2.0f * a * b
                       * (f32)cos((f64)(flexio * GRADUS));
                   f32 minima = q > 0.0f ? (f32)sqrt((f64)q) : 0.0f;

    si (d >= minima || d < MINIMUM)
    {
        redde meta;
    }
    redde stereometria_addere(radix, stereometria_scalare(via, minima
        / d));
}

/* radix, medium, finis: coxa genu talus aut umerus cubitus carpus.
 * @nullus: quo medium spectet si membrum nunc rectum est */
interior b32
_membrum_ponere (
        constans Sceletus* s,
       StereometriaMatrix* m,
                      i32  a,
                      i32  b,
                      i32  c,
       StereometriaVector  nullus,
                      f32  flexio,
       StereometriaVector  meta,
                      f32  pondus)
{
    StereometriaVector radix = _locus(&m[s->nodi[a]]);
    StereometriaVector finis = _locus(&m[s->nodi[c]]);
    StereometriaVector medium;
    StereometriaVector polus;
    StereometriaVector prius;
    StereometriaVector novum;
         MembrumFlexum f;
                   f32 l;
                   f32 k;

    si (s->nodi[b] < ZEPHYRUM)
    {
        meta = stereometria_miscere(finis, meta, pondus);
        _dirigere(s, m, a, c, meta);
        redde stereometria_longitudo(stereometria_subtrahere(
            _locus(&m[s->nodi[c]]), meta)) < 0.01f * s->altitudo;
    }
    medium  = _locus(&m[s->nodi[b]]);
    l       = stereometria_longitudo(stereometria_subtrahere(medium,
        radix));
    k       = stereometria_longitudo(stereometria_subtrahere(finis,
        medium));
    prius   = stereometria_normalizare(stereometria_subtrahere(finis,
        radix));
    polus   = stereometria_subtrahere(medium, radix);
    polus   = stereometria_subtrahere(polus, stereometria_scalare(prius,
        stereometria_productum(polus, prius)));
    polus   = stereometria_longitudo(polus) > FLEXIO_CERTA * l ? polus
        : nullus;
    f.finis = _metam_finire(radix, meta, l, k, flexio);
    f.attingit = stereometria_longitudo(stereometria_subtrahere(f.finis,
        meta)) < MINIMUM;
    meta = stereometria_miscere(finis, f.finis, pondus);
    meta = _metam_finire(radix, meta, l, k, flexio);
    novum = stereometria_normalizare(stereometria_subtrahere(meta,
        radix));
    /* polus cum membro vertitur: genu ante manet quocumque pes it */
    polus = stereometria_quaternio_vertere(_arcus(prius, novum,
        STEREOMETRIA_PI), polus);
    {
        b32 satis = f.attingit;

        f           = membrum_flectere(radix, meta, l, k, polus);
        f.attingit  = f.attingit && satis;
    }
    _dirigere(s, m, a, b, f.medium);
    _dirigere(s, m, b, c, f.finis);
    redde f.attingit;
}

b32
artus_bracchium_tendere (
       constans Sceletus* s,
      StereometriaMatrix* matrices,
                     i32  latus,
      StereometriaVector  meta,
                     f32  pondus)
{
                   i32 a = (i32)SCELETUS_BRACCHIUM + latus;
    StereometriaVector retro;
    StereometriaVector foras;

    si (   latus >= SCELETUS_LATERA || pondus <= 0.0f
        || s->nodi[a] < ZEPHYRUM
        || s->nodi[SCELETUS_MANUS + latus] < ZEPHYRUM)
    {
        redde FALSUM;
    }
    retro = stereometria_scalare(_axis(s, matrices, SCELETUS_CORPUS,
        s->frontes), -1.0f);
    foras = stereometria_crux(retro, _axis(s, matrices, SCELETUS_CORPUS,
        s->sursa));
    /* cubitus bracchii recti: deorsum, retro, paulum foras */
    foras = stereometria_scalare(foras, latus ? -0.4f : 0.4f);
    retro = stereometria_addere(stereometria_addere(retro, foras),
        stereometria_scalare(_axis(s, matrices, SCELETUS_CORPUS,
            s->sursa), -1.0f));
    redde _membrum_ponere(s, matrices, a, (i32)SCELETUS_ANTEBRACCHIUM
        + latus, (i32)SCELETUS_MANUS + latus, retro, sceletus_fines(
            SCELETUS_CUBITUS_FLEXIO)->maximum, meta, pondus > 1.0f
                ? 1.0f : pondus);
}

/* os eodem gyro quo in @priore; cardo non movetur */
interior vacuum
_gyrum_reddere (
              constans Sceletus* s,
             StereometriaMatrix* m,
                            i32  os,
             StereometriaMatrix  prior)
{
       StereometriaVector t;
       StereometriaVector scala;
    StereometriaQuaternio a;
    StereometriaQuaternio b;

    stereometria_in_trs(prior, &t, &a, &scala);
    stereometria_in_trs(m[s->nodi[os]], &t, &b, &scala);
    artus_os_vertere(s, m, os, stereometria_quaternio_normalizare(
        stereometria_quaternio_multiplicare(a,
            stereometria_quaternio_coniugare(b))));
}

b32
artus_crus_ponere (
       constans Sceletus* s,
      StereometriaMatrix* matrices,
                     i32  latus,
      StereometriaVector  meta,
                     f32  pondus)
{
                   i32 a = (i32)SCELETUS_CRUS + latus;
                   i32 c = (i32)SCELETUS_PES + latus;
    StereometriaMatrix prior;
    StereometriaVector ante;
                   b32 attingit;

    si (   latus >= SCELETUS_LATERA || pondus <= 0.0f
        || s->nodi[a] < ZEPHYRUM || s->nodi[c] < ZEPHYRUM)
    {
        redde FALSUM;
    }
    prior  = matrices[s->nodi[c]];
    ante   = _axis(s, matrices, s->nodi[SCELETUS_PELVIS] >= ZEPHYRUM
        ? (i32)SCELETUS_PELVIS : (i32)SCELETUS_CORPUS, s->frontes);
    ante   =
        s->formae & SCELETUS_GENU_RETRO ? stereometria_scalare(ante,
        -1.0f) : ante;
    attingit = _membrum_ponere(s, matrices, a, (i32)SCELETUS_TIBIA
        + latus, c, ante, sceletus_fines(SCELETUS_GENU_FLEXIO)->maximum,
        meta, pondus > 1.0f ? 1.0f : pondus);
    _gyrum_reddere(s, matrices, c, prior);
    redde attingit;
}

/* gradus altus: talus ultra finem flecteretur, itaque calx tollitur et
 * digiti in solo manent */
interior vacuum
_calcem_tollere (
    constans Sceletus* s,
   StereometriaMatrix* matrices,
                  i32  latus)
{
    constans SceletusFines* f = sceletus_fines(SCELETUS_PES_INCLINATIO);
                       i32  os = (i32)SCELETUS_PES + latus;
                       i32  ambitus;

    per (ambitus = ZEPHYRUM; ambitus < III; ambitus++)
    {
          SceletusHabitus h;
       StereometriaVector post;
       StereometriaVector talus;
       StereometriaVector lateralis;
                      f32 excessus;
                      f32 imum;
                      i32 k;

        sceletus_habitum_metiri(s, matrices, &h);
        excessus = f->minimum
            - h.mensurae[latus][SCELETUS_PES_INCLINATIO];
        si (   !h.valet[latus][SCELETUS_PES_INCLINATIO]
            || excessus <= 0.0f)
        {
            redde;
        }
        lateralis = stereometria_normalizare(stereometria_crux(_axis(s,
            matrices, os, s->sursa), _axis(s, matrices, os,
                s->frontes)));
        imum   = 0.0f;
        talus  = _locus(&matrices[s->nodi[os]]);
        artus_os_vertere(s, matrices, os, stereometria_quaternio_ex_axe(
            lateralis, (excessus + 1.0f)
                * GRADUS));
        per (k = ZEPHYRUM; k < s->solearum[latus]; k++)
        {
            post = sceletus_soleam_locare(s, matrices, latus, k);
            imum = k == ZEPHYRUM || post.y < imum ? post.y : imum;
        }
        talus.y += h.imum[latus] - imum;
        (vacuum)artus_crus_ponere(s, matrices, latus, talus, 1.0f);
    }
}

vacuum
artus_pedes_ponere (
               constans Sceletus* s,
              StereometriaMatrix* matrices,
                    constans f32* altitudines,
                             f32  descensus,
     constans StereometriaVector* normales,
                             f32  pondus)
{
    StereometriaVector metae[SCELETUS_LATERA];
                   i32 k;

    pondus = _finire(pondus, 0.0f, 1.0f);
    per (k = ZEPHYRUM; k < SCELETUS_LATERA; k++)
    {
        si (s->nodi[SCELETUS_PES + k] >= ZEPHYRUM)
        {
            metae[k]    = _locus(&matrices[s->nodi[SCELETUS_PES + k]]);
            metae[k].y  += altitudines[k] * pondus;
        }
    }
    per (k = ZEPHYRUM; k < s->statua->nodorum; k++)
    {
        matrices[k].e[XIII] += descensus * pondus;
    }
    per (k = ZEPHYRUM; k < SCELETUS_LATERA; k++)
    {
        i32 os = (i32)SCELETUS_PES + k;

        si (s->nodi[os] < ZEPHYRUM || pondus <= 0.0f)
        {
            perge;
        }
        (vacuum)artus_crus_ponere(s, matrices, k, metae[k], 1.0f);
        si (normales)
        {
            artus_os_vertere(s, matrices, os,
                stereometria_quaternio_slerp(
                stereometria_quaternio_identitas(), _arcus(
                    stereometria_vector(0.0f, 1.0f, 0.0f),
                    stereometria_normalizare(normales[k]), PLANTA_MAXIMA
                        * GRADUS), pondus));
        }
        _calcem_tollere(s, matrices, k);
    }
}

vacuum
artus_solo_aptare (
               constans Sceletus* s,
              StereometriaMatrix* matrices,
                    constans f32* altitudines,
     constans StereometriaVector* normales,
                             f32  pondus)
{
    artus_pedes_ponere(s, matrices, altitudines, altitudines[ZEPHYRUM]
        < altitudines[I] ? altitudines[ZEPHYRUM] : altitudines[I],
        normales, pondus);
}

b32
artus_spectare (
       constans Sceletus* s,
      StereometriaMatrix* matrices,
      StereometriaVector  meta,
                     f32  pondus)
{
    constans SceletusFines* fg = sceletus_fines(SCELETUS_CAPUT_GYRUS);
    constans SceletusFines* fn = sceletus_fines(SCELETUS_CAPUT_NUTUS);
        StereometriaVector  x;
        StereometriaVector  y;
        StereometriaVector  z;
        StereometriaVector  d;
                       f32  gyrus;
                       f32  nutus;
                       f32  g;
                       f32  n;

    si (   s->nodi[SCELETUS_CAPUT] < ZEPHYRUM
        || s->nodi[SCELETUS_CORPUS] < ZEPHYRUM || pondus <= 0.0f)
    {
        redde FALSUM;
    }
    z = _axis(s, matrices, SCELETUS_CORPUS, s->frontes);
    y = _axis(s, matrices, SCELETUS_CORPUS, s->sursa);
    x = stereometria_crux(y, z);
    d = stereometria_normalizare(stereometria_subtrahere(meta, _locus(
        &matrices[s->nodi[SCELETUS_CAPUT]])));
    gyrus = (f32)atan2((f64)stereometria_productum(d, x),
        (f64)stereometria_productum(d, z)) / GRADUS;
    nutus = -(f32)asin((f64)_finire(stereometria_productum(d, y), -1.0f,
        1.0f)) / GRADUS;
    /* margo: finis ipse iudici excessus videri potest */
    g = _finire(gyrus, fg->minimum * 0.8f, fg->maximum * 0.8f) * GRADUS;
    n = _finire(nutus, fn->minimum * 0.8f, fn->maximum * 0.8f) * GRADUS;
    d = stereometria_addere(stereometria_scalare(y, -(f32)sin((f64)n)),
        stereometria_scalare(stereometria_addere(stereometria_scalare(x,
            (f32)sin((f64)g)), stereometria_scalare(z, (f32)cos(
                (f64)g))), (f32)cos((f64)n)));
    artus_os_vertere(s, matrices, SCELETUS_CAPUT,
        stereometria_quaternio_slerp(
        stereometria_quaternio_identitas(), _arcus(_axis(s, matrices,
            SCELETUS_CAPUT, s->frontes), d, STEREOMETRIA_PI), _finire(
                pondus, 0.0f, 1.0f)));
    redde pondus >= 1.0f && fabs((f64)(gyrus * GRADUS - g)) < 0.001
        && fabs((f64)(nutus * GRADUS - n)) < 0.001;
}

/* punctum areae plantarum stantium proximum @p; y neglegitur. Area est
 * tegumen convexum punctorum: ad punctum extremum quoque gradu itur
 * (Frank et Wolfe) */
interior StereometriaVector
_in_plantis (
    constans StereometriaVector* puncta,
                            i32  numerus,
             StereometriaVector  p)
{
    StereometriaVector q = puncta[ZEPHYRUM];
                   i32 ambitus;
                   i32 k;

    per (ambitus = ZEPHYRUM; ambitus < LXIV; ambitus++)
    {
        StereometriaVector d = stereometria_subtrahere(p, q);
        StereometriaVector v;
                       i32 optimus  = ZEPHYRUM;
                       f32 summa    = -1.0e9f;
                       f32 longum;
                       f32 u;

        per (k = ZEPHYRUM; k < numerus; k++)
        {
            f32 x = d.x * puncta[k].x + d.z * puncta[k].z;

            si (x > summa)
            {
                summa    = x;
                optimus  = k;
            }
        }
        v       = stereometria_subtrahere(puncta[optimus], q);
        longum  = v.x * v.x + v.z * v.z;
        u       = longum > 0.0f ? (d.x * v.x + d.z * v.z) / longum
            : 0.0f;
        si (u <= 0.0001f)
        {
            frange;
        }
        q = stereometria_addere(q, stereometria_scalare(v, u > 1.0f
            ? 1.0f : u));
    }
    redde q;
}

b32
artus_libram_tenere (
     constans Sceletus* s,
    StereometriaMatrix* matrices,
                   f32  pondus)
{
       SceletusHabitus h;
    StereometriaVector puncta[SCELETUS_LATERA * SCELETUS_SOLEAE];
    StereometriaVector tali[SCELETUS_LATERA];
    StereometriaVector medium   = stereometria_vector(0.0f, 0.0f, 0.0f);
                   i32 numerus  = ZEPHYRUM;
                   i32 ambitus;
                   i32 l;
                   i32 k;
                   f32 imum;
                   f32 distantia = 0.0f;

    pondus = _finire(pondus, 0.0f, 1.0f);
    sceletus_habitum_metiri(s, matrices, &h);
    imum = h.imum[ZEPHYRUM] < h.imum[I] ? h.imum[ZEPHYRUM] : h.imum[I];
    per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
    {
        si (s->nodi[SCELETUS_PES + l] < ZEPHYRUM)
        {
            redde FALSUM;
        }
        tali[l] = _locus(&matrices[s->nodi[SCELETUS_PES + l]]);
        si (h.imum[l] > imum + PES_STANS * s->altitudo)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < s->solearum[l]; k++)
        {
            puncta[numerus]  = sceletus_soleam_locare(s, matrices, l,
                k);
            medium           = stereometria_addere(medium,
                puncta[numerus]);
            numerus++;
        }
    }
    si (numerus == ZEPHYRUM)
    {
        redde FALSUM;
    }
    /* margo relinquitur: in ipso digito nemo quiete stat */
    medium = stereometria_scalare(medium, 1.0f / (f32)numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        puncta[k] = stereometria_miscere(medium, puncta[k], 0.8f);
    }
    per (ambitus = ZEPHYRUM; ambitus < VI; ambitus++)
    {
        StereometriaVector d = stereometria_subtrahere(_in_plantis(
            puncta, numerus, h.gravitas), h.gravitas);
                       f32 descensus = 0.0f;

        d.y        = 0.0f;
        distantia  = stereometria_longitudo(d);
        si (distantia < 0.002f * s->altitudo || pondus <= 0.0f)
        {
            frange;
        }
        d = stereometria_scalare(d, pondus);
        /* quantum coxae descendere debeant ut crura talos attingant */
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            StereometriaVector coxa;
            StereometriaVector genu;
            StereometriaVector v;
                           f32 longum;
                           f32 y;

            si (   s->nodi[SCELETUS_TIBIA + l] < ZEPHYRUM
                || s->nodi[SCELETUS_CRUS + l] < ZEPHYRUM)
            {
                perge;
            }
            coxa = _locus(&matrices[s->nodi[SCELETUS_CRUS + l]]);
            genu = _locus(&matrices[s->nodi[SCELETUS_TIBIA + l]]);
            longum  = CRUS_TENSUM * (stereometria_longitudo(
                stereometria_subtrahere(genu, coxa))
                    + stereometria_longitudo(stereometria_subtrahere(
                        _locus(&matrices[s->nodi[SCELETUS_PES + l]]),
                            genu)));
            v       = stereometria_subtrahere(stereometria_addere(coxa,
                d), tali[l]);
            y          = longum * longum - v.x * v.x - v.z * v.z;
            y          = v.y - (y > 0.0f ? (f32)sqrt((f64)y) : 0.0f);
            descensus  = y > descensus ? y : descensus;
        }
        d.y = -descensus;
        per (k = ZEPHYRUM; k < s->statua->nodorum; k++)
        {
            matrices[k].e[XII]   += d.x;
            matrices[k].e[XIII]  += d.y;
            matrices[k].e[XIV]   += d.z;
        }
        per (l = ZEPHYRUM; l < SCELETUS_LATERA; l++)
        {
            (vacuum)artus_crus_ponere(s, matrices, l, tali[l], 1.0f);
        }
        sceletus_habitum_metiri(s, matrices, &h);
        si (pondus < 1.0f)
        {
            frange;
        }
    }
    redde distantia < 0.01f * s->altitudo;
}
