/* schistus_petra.c - vide schistus_petra.h */
#include "schistus_petra.h"
#include "fixus.h"
#include "mathematica.h"

/* rivi iidem ac genitor_schistus.c: petra eadem ex semine eodem */
#define RIVUS_LOCI       431u
#define RIVUS_UNDAE      461u
#define RIVUS_LATERIS    463u
#define RIVUS_VESTIS     467u

/* cosinus: facies magis quam hoc ad normalem versa LAMINA est */
#define PLANUM_LAMINAE   0.72f

#define DUO_PI           6.283185307179586

/* loci fasciculorum semel computati */
nomen structura {
    s32 primus;
    s32 ultimus;
    f32 loci[SCHISTUS_PETRAE_FASCICULI + III];
} Fasciculi;

interior f32
_maior (
    f32 a,
    f32 b)
{
    redde a > b ? a : b;
}

/* punctum solidi ex coordinatis petrae */
interior StereometriaVector
_punctum (
    f32 d,
    f32 t,
    f32 n)
{
    redde stereometria_vector(t, n, d);
}

b32
schistus_petram_parare (
     constans f32* valores,
              i32  semen,
    SchistusPetra* petra)
{
    si (!petra || !schistus_campum_parare(valores, &petra->campus))
    {
        redde FALSUM;
    }
    petra->valores  = valores;
    petra->semen    = semen;
    petra->basis = (s32)(fixus_dispersio(semen, I, RIVUS_LOCI)
        & 1023u) - DXII;
    petra->locus_basis = schistus_fasciculi_locus(&petra->campus,
        petra->basis);
    petra->gradus  = 0.25f;
    petra->imum    = 0.0f;
    petra->longa   = 0.0f;
    petra->cardo   = 0.0f;
    redde VERUM;
}

f32
schistus_petrae_fortuna (
    constans SchistusPetra* petra,
                       s32  a,
                       s32  b,
                       i32  rivus)
{
    redde (f32)fixus_fortuitum((i32)a, (i32)b,
        fixus_dispersio(rivus, petra->semen, ZEPHYRUM))
        / (f32)FIXUS_UNUM;
}

f32
schistus_petrae_locus (
    constans SchistusPetra* petra,
                       s32  fasciculus)
{
    redde schistus_fasciculi_locus(&petra->campus,
        petra->basis + fasciculus) - petra->locus_basis;
}

/* normalis iuncturae: directio, paulum in lamina gyrata (numquam
 * recta: murus esse videretur, 10.1.5) */
StereometriaVector
schistus_petrae_iunctura (
    constans SchistusPetra* s,
                       s32  fasciculus,
                       s32  iunctura)
{
    f32 obliquum = (schistus_petrae_fortuna(s, fasciculus, iunctura,
        RIVUS_LATERIS
        + I) - 0.5f) * 0.5f;

    redde stereometria_normalizare(_punctum(1.0f, obliquum, 0.0f));
}

/* GRADUS V: undae lenes, et punctum solidi in mundum versum. Vertex
 * secundum normalem laminarum movetur, omnes fasciculi simul:
 * commissurae parallelae manent */
StereometriaVector
schistus_petrae_in_mundum (
      constans SchistusPetra* s,
          StereometriaVector  p)
{
    f32 alta = _maior(0.0f, s->valores[SCHISTUS_UNDA_ALTA])
        / (12.0f * SCHISTUS_PEDES_PER_UNITATEM);
    f64 longa = (f64)schistus_unitates(_maior(0.5f,
        s->valores[SCHISTUS_UNDA_LONGA]));
    f64 d = (f64)p.z;
    f64 t = (f64)p.x;
    f64 phasis = DUO_PI * (f64)schistus_petrae_fortuna(s, ZEPHYRUM,
        ZEPHYRUM,
        RIVUS_UNDAE);
    f64 altera = DUO_PI * (f64)schistus_petrae_fortuna(s, I, ZEPHYRUM,
        RIVUS_UNDAE);
    f64 unda;

    /* unda princeps secundum ascensum, altera longior secundum
     * directionem; summa in [-1, 1] */
    unda = 0.6 * mathematica_sinus(DUO_PI * t / longa + phasis
            + 0.8 * mathematica_sinus(DUO_PI * d / (longa * 2.3)))
        + 0.4 * mathematica_sinus(DUO_PI * d / (longa * 1.7)
            + altera);
    redde stereometria_addere(
        stereometria_scalare(s->campus.directio, p.z),
        stereometria_addere(
            stereometria_scalare(s->campus.ascensus, p.x),
            stereometria_scalare(s->campus.normalis, p.y + alta
                * (f32)unda)));
}

b32
schistus_vestem_parare (
    constans SchistusPetra* petra,
                       b32  plana,
            StatuaStructor* structor,
                   Piscina* labor,
            SchistusVestis* vestis)
{
    hic_manens constans f32 GRADUS_TONI[SCHISTUS_PETRAE_TONI] = {
        255.0f, 238.0f, 220.0f };
    SchistusSuperficiesPetitio petitio;
                           f32 color[III];
                           i32 facies;
                           s32 k;

    vestis->plana = plana;
    si (plana)
    {
        s32 materia;

        schistus_color(petra->valores, color);
        materia = statua_structor_materia(structor, color[ZEPHYRUM],
            color[I], color[II], FALSUM);
        per (facies = ZEPHYRUM; facies < SCHISTUS_FACIERUM; facies++)
        {
            per (k = ZEPHYRUM; k < SCHISTUS_PETRAE_TONI; k++)
            {
                vestis->indices[facies][k] = materia;
            }
        }
        redde materia >= ZEPHYRUM;
    }
    petitio.valores  = petra->valores;
    petitio.semen    = petra->semen;
    petitio.latus    = SCHISTUS_SUPERFICIES_LATUS;
    per (facies = ZEPHYRUM; facies < SCHISTUS_FACIERUM; facies++)
    {
        TexturaGenita tabulae;
                  s32 materia;

        petitio.facies = facies;
        si (!schistus_superficies_generare(&petitio, labor, &tabulae))
        {
            redde FALSUM;
        }
        materia = statua_structor_materia_texturae(structor,
            &tabulae.color);
        si (   materia < ZEPHYRUM
            || !statua_structor_tabulam_normalium(structor, materia,
                &tabulae.normales, 1.0f)
            || !statua_structor_tabulam_physicam(structor, materia,
                &tabulae.physica, 1.0f))
        {
            redde FALSUM;
        }
        vestis->indices[facies][ZEPHYRUM] = materia;
        per (k = I; k < SCHISTUS_PETRAE_TONI; k++)
        {
            vestis->indices[facies][k]
                = statua_structor_materia_similis(structor, materia,
                    GRADUS_TONI[k], GRADUS_TONI[k], GRADUS_TONI[k]);
            si (vestis->indices[facies][k] < ZEPHYRUM)
            {
                redde FALSUM;
            }
        }
    }
    redde VERUM;
}

/*
 * triangulum (in axibus petrae: x ascensus, y normalis, z directio)
 * materiam et coordinatas accipit; redde materiam.
 *
 * Planum laminae: s directio, t ascensus. Margo fractus: s secundum
 * faciem, t NORMALIS: striae ergo laminas sequuntur, quaecumque
 * inclinatio est, et cum unda flectuntur. Quaeque tabula t suum movet:
 * striae in iuncturis franguntur (10.2.4).
 */
interior s32
_triangulum_vestire (
                 constans SchistusPetra* s,
                constans SchistusVestis* vestis,
                     constans Fasciculi* fines,
            constans StereometriaVector* p,
                                    f32  coordinatae[VI])
{
    f32 tegula  = SCHISTUS_SUPERFICIES_TEGULA
        / (12.0f * SCHISTUS_PEDES_PER_UNITATEM);
    StereometriaVector n = stereometria_normalizare(
        stereometria_crux(stereometria_subtrahere(p[I], p[ZEPHYRUM]),
            stereometria_subtrahere(p[II], p[ZEPHYRUM])));
    /* medium, paulum in petram motum: tabula CUIUS facies est */
    StereometriaVector m = stereometria_subtrahere(
        stereometria_scalare(stereometria_addere(p[ZEPHYRUM],
            stereometria_addere(p[I], p[II])), 1.0f / 3.0f),
        stereometria_scalare(n, s->gradus * 0.6f));
    s32 fasciculus  = fines->primus;
    s32 iunctura;
    s32 clavis;
    s32 tonus;
    i32 facies = n.y > PLANUM_LAMINAE || n.y < -PLANUM_LAMINAE
        ? SCHISTUS_FACIES_LAMINA : SCHISTUS_FACIES_FRACTURA;
    b32 lateralis = n.x * n.x < n.z * n.z;
    f32 motus_s;
    f32 motus_t;
    i32 k;

    dum (   fasciculus < fines->ultimus && fines->loci[fasciculus + I
        - fines->primus] <= m.y)
    {
        fasciculus++;
    }
    iunctura = -(s32)(s->longa / s->campus.spatium) - III;
    per (k = ZEPHYRUM; k < SCHISTUS_PETRAE_TABULAE; k++)
    {
        StereometriaVector normalis = schistus_petrae_iunctura(s,
            fasciculus, iunctura + I);
        f32 d = schistus_iuncturae_locus(&s->campus,
            s->basis + fasciculus, iunctura + I);

        si (normalis.z * (m.z - d) + normalis.x * (m.x - s->cardo)
            < 0.0f)
        {
            frange;
        }
        iunctura++;
    }
    clavis = fasciculus * LXIV + iunctura;
    motus_s = schistus_petrae_fortuna(s, clavis, ZEPHYRUM,
        RIVUS_VESTIS);
    motus_t = schistus_petrae_fortuna(s, clavis, I, RIVUS_VESTIS);
    tonus = fixus_coge((s32)(schistus_petrae_fortuna(s, clavis, II,
        RIVUS_VESTIS)
        * (f32)SCHISTUS_PETRAE_TONI), ZEPHYRUM, SCHISTUS_PETRAE_TONI
            - I);
    per (k = ZEPHYRUM; k < III; k++)
    {
        si (facies == SCHISTUS_FACIES_LAMINA)
        {
            coordinatae[k * II]      = p[k].z / tegula + motus_s;
            coordinatae[k * II + I]  = p[k].x / tegula + motus_t;
        }
        alioquin
        {
            coordinatae[k * II] = (lateralis ? p[k].x : p[k].z)
                / tegula + motus_s;
            coordinatae[k * II + I] = p[k].y / tegula + motus_t;
        }
    }
    redde vestis->indices[facies][tonus];
}

vacuum
schistus_petram_pingere (
         constans SchistusPetra* petra,
        constans SchistusVestis* vestis,
                 StatuaStructor* structor,
    constans StereometriaVector* anguli,
                            i32  triangula,
                            s32  primus,
                            s32  ultimus)
{
    Fasciculi fines;
          f32 coordinatae[VI];
          s32 k;
          i32 i;

    fines.primus   = primus;
    fines.ultimus  = ultimus - primus > SCHISTUS_PETRAE_FASCICULI
        ? primus + SCHISTUS_PETRAE_FASCICULI : ultimus;
    per (k = primus; k <= fines.ultimus + I; k++)
    {
        fines.loci[k - primus] = schistus_petrae_locus(petra, k);
    }
    per (i = ZEPHYRUM; i < triangula; i++)
    {
        StereometriaVector a = schistus_petrae_in_mundum(petra,
            anguli[i * III]);
        StereometriaVector b = schistus_petrae_in_mundum(petra,
            anguli[i * III + I]);
        StereometriaVector c = schistus_petrae_in_mundum(petra,
            anguli[i * III + II]);
        StereometriaVector n;
                       s32 materia;

        /* alte sub humo nihil videtur */
        si (   a.y < petra->imum && b.y < petra->imum
            && c.y < petra->imum)
        {
            perge;
        }
        materia = _triangulum_vestire(petra, vestis, &fines,
            &anguli[i * III], coordinatae);
        n = stereometria_normalizare(stereometria_crux(
            stereometria_subtrahere(b, a), stereometria_subtrahere(c,
            a)));
        statua_structor_triangulum(structor, materia, a, b, c,
            stereometria_subtrahere(a, n), vestis->plana ? NIHIL
                : coordinatae);
    }
}
