/* sonus_loci.c - sonus loci (vide include/sonus_loci.h et
 * lib/sonus_loci.worklog.md) */
#include "sonus_loci.h"
#include <math.h>

/* sine clivo: factor neglectus */
#define NULLUM  { 0.0f, 0.0f }

/* TABULA ORDINARIA. Fontes "ventus" et "rivus" sonitus generati domus
 * sunt (lib/sonitus.c); ceteri plagulas soni exspectant - vocans
 * stratum cuius fontem non habet praeterit.
 *
 * ordo factorum: ventus, silva, frondes, aqua, saxetum, pluvia.
 * Limen omissum (NULLUM) factorem neglegit; aves in pluvia tacent
 * (limen descendens { 0.35, 0 }) */
hic_manens constans SonusLociStratum STRATA[] = {
    /* ventus in aperto: cum silva cadit */
    { "ventus_apertus", "ventus", SONUS_LOCI_CONTINUUM, 0.55f,
        { 0.9f, 0.85f, 1.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { { -0.25f, 1.0f }, { 0.7f, 0.1f }, NULLUM, NULLUM, NULLUM },
        0.0f, 0.0f },
    /* ventus in arboribus: cum silva crescit */
    { "ventus_silvae", "ventus_silvae", SONUS_LOCI_CONTINUUM, 0.45f,
        { 1.0f, 1.0f, 1.0f, 0.8f }, 0.0f, 0.0f, 0.0f,
        { { -0.15f, 1.0f }, { 0.15f, 0.7f }, NULLUM, NULLUM, NULLUM },
        0.0f, 0.0f },
    /* aqua currens prope; hieme sub glacie lenior */
    { "rivus", "rivus", SONUS_LOCI_CONTINUUM, 0.5f,
        { 1.0f, 0.85f, 0.9f, 0.4f }, 0.0f, 0.0f, 0.0f,
        { NULLUM, NULLUM, NULLUM, { 0.0f, 1.0f }, NULLUM },
        0.0f, 0.0f },
    /* chorus avium matutinus */
    { "aves_mane", "aves_mane", SONUS_LOCI_CONTINUUM, 0.5f,
        { 1.0f, 0.8f, 0.3f, 0.0f }, 4.5f, 8.0f, 1.0f,
        { NULLUM, { 0.05f, 0.5f }, NULLUM, NULLUM, NULLUM,
            { 0.35f, 0.0f } },
        0.0f, 0.0f },
    /* grylli noctis aestivae, in aperto */
    { "grylli", "grylli", SONUS_LOCI_CONTINUUM, 0.4f,
        { 0.0f, 1.0f, 0.8f, 0.0f }, 20.0f, 4.5f, 1.0f,
        { NULLUM, { 0.9f, 0.3f }, NULLUM, NULLUM, NULLUM },
        0.0f, 0.0f },
    /* ranae noctis vernae, prope aquam */
    { "ranae", "ranae", SONUS_LOCI_CONTINUUM, 0.45f,
        { 1.0f, 0.4f, 0.0f, 0.0f }, 20.0f, 3.0f, 1.0f,
        { NULLUM, NULLUM, NULLUM, { 0.3f, 0.9f }, NULLUM },
        0.0f, 0.0f },
    /* avis singula per diem */
    { "avis", "avis", SONUS_LOCI_VOX, 0.5f,
        { 1.0f, 1.0f, 0.6f, 0.15f }, 6.0f, 19.0f, 1.0f,
        { NULLUM, { 0.1f, 0.5f }, NULLUM, NULLUM, NULLUM,
            { 0.35f, 0.0f } },
        6.0f, 20.0f },
    /* bubo noctis */
    { "bubo", "bubo", SONUS_LOCI_VOX, 0.45f,
        { 0.8f, 0.8f, 1.0f, 1.0f }, 21.0f, 4.0f, 1.0f,
        { NULLUM, { 0.2f, 0.6f }, NULLUM, NULLUM, NULLUM },
        25.0f, 70.0f },
    /* corvus, hieme maxime */
    { "corvus", "corvus", SONUS_LOCI_VOX, 0.45f,
        { 0.2f, 0.2f, 0.6f, 1.0f }, 7.0f, 17.0f, 1.0f,
        { NULLUM, NULLUM, NULLUM, NULLUM, NULLUM },
        20.0f, 60.0f },
    /* folia arborum latifoliarum in vento; hieme nulla */
    { "frondes", "frondes", SONUS_LOCI_CONTINUUM, 0.45f,
        { 0.6f, 1.0f, 0.5f, 0.0f }, 0.0f, 0.0f, 0.0f,
        { { -0.15f, 1.0f }, { 0.15f, 0.7f }, { 0.1f, 0.7f }, NULLUM,
            NULLUM },
        0.0f, 0.0f },
    /* folia cadentia autumno, sub arboribus latifoliis */
    { "folia_cadentia", "folia_cadentia", SONUS_LOCI_CONTINUUM, 0.35f,
        { 0.0f, 0.0f, 1.0f, 0.0f }, 0.0f, 0.0f, 0.0f,
        { NULLUM, { 0.15f, 0.6f }, { 0.1f, 0.7f }, NULLUM, NULLUM },
        0.0f, 0.0f },
    /* ventus in coniferis, hieme maxime; cum latifoliis cadit */
    { "ventus_coniferarum", "ventus_coniferarum",
        SONUS_LOCI_CONTINUUM, 0.5f,
        { 0.0f, 0.0f, 0.3f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { { -0.15f, 1.0f }, { 0.15f, 0.7f }, { 0.9f, 0.2f }, NULLUM,
            NULLUM },
        0.0f, 0.0f },
    /* folia arida vento acta autumno */
    { "folia_arida", "folia_arida", SONUS_LOCI_CONTINUUM, 0.35f,
        { 0.0f, 0.0f, 1.0f, 0.0f }, 0.0f, 0.0f, 0.0f,
        { { 0.2f, 1.0f }, { 0.15f, 0.6f }, { 0.1f, 0.7f }, NULLUM,
            NULLUM },
        0.0f, 0.0f },
    /* rami glacie tecti in vento hiemis */
    { "glacies_ramorum", "glacies_ramorum", SONUS_LOCI_CONTINUUM,
        0.25f,
        { 0.0f, 0.0f, 0.0f, 1.0f }, 0.0f, 0.0f, 0.0f,
        { { 0.2f, 1.0f }, { 0.15f, 0.6f }, { 0.1f, 0.7f }, NULLUM,
            NULLUM },
        0.0f, 0.0f },
    /* nox hiemalis: silentium fere, ubique */
    { "nox_hiemis", "nox_hiemis", SONUS_LOCI_CONTINUUM, 0.3f,
        { 0.0f, 0.0f, 0.0f, 1.0f }, 19.0f, 6.0f, 1.0f,
        { NULLUM, NULLUM, NULLUM, NULLUM, NULLUM },
        0.0f, 0.0f },
    /* grylli vesperi et noctis, aestate exeunte et autumno, ubique */
    { "grylli_vesperi", "grylli_vesperi", SONUS_LOCI_CONTINUUM, 0.3f,
        { 0.0f, 0.8f, 1.0f, 0.0f }, 18.0f, 2.0f, 1.5f,
        { NULLUM, NULLUM, NULLUM, NULLUM, NULLUM },
        0.0f, 0.0f },
    /* locustae noctis aestivae in silva latifolia */
    { "locustae", "locustae", SONUS_LOCI_CONTINUUM, 0.35f,
        { 0.0f, 1.0f, 0.0f, 0.0f }, 20.5f, 4.0f, 1.0f,
        { NULLUM, { 0.2f, 0.7f }, { 0.2f, 0.8f }, NULLUM, NULLUM },
        0.0f, 0.0f },
    /* turdus mane et vesperi (fons idem), vere et aestate, in silva */
    { "turdus_mane", "turdus", SONUS_LOCI_VOX, 0.5f,
        { 1.0f, 0.8f, 0.0f, 0.0f }, 4.5f, 8.5f, 0.5f,
        { NULLUM, { 0.2f, 0.6f }, NULLUM, NULLUM, NULLUM,
            { 0.35f, 0.0f } },
        8.0f, 25.0f },
    { "turdus_vesperi", "turdus", SONUS_LOCI_VOX, 0.5f,
        { 1.0f, 0.8f, 0.0f, 0.0f }, 18.0f, 21.0f, 0.5f,
        { NULLUM, { 0.2f, 0.6f }, NULLUM, NULLUM, NULLUM,
            { 0.35f, 0.0f } },
        8.0f, 25.0f },
    /* bubo magnus noctis autumni et hiemis, in coniferis, rarus */
    { "bubo_magnus", "bubo_magnus", SONUS_LOCI_VOX, 0.45f,
        { 0.0f, 0.0f, 0.7f, 1.0f }, 20.0f, 5.0f, 1.0f,
        { NULLUM, { 0.2f, 0.6f }, { 0.9f, 0.3f }, NULLUM, NULLUM },
        40.0f, 120.0f },
    /* pluvia lenis in foliis: cum vi pluviae crescit; hieme nulla
     * (nix) */
    { "pluvia", "pluvia", SONUS_LOCI_CONTINUUM, 0.55f,
        { 1.0f, 1.0f, 1.0f, 0.0f }, 0.0f, 0.0f, 0.0f,
        { NULLUM, NULLUM, NULLUM, NULLUM, NULLUM, { 0.03f, 0.5f } },
        0.0f, 0.0f },
    /* imber gravis: supra pluviam lenem, in imbre pleno */
    { "imber", "imber", SONUS_LOCI_CONTINUUM, 0.6f,
        { 1.0f, 1.0f, 1.0f, 0.0f }, 0.0f, 0.0f, 0.0f,
        { NULLUM, NULLUM, NULLUM, NULLUM, NULLUM, { 0.5f, 1.0f } },
        0.0f, 0.0f }
};

#define STRATORUM  ((i32)(magnitudo(STRATA) / magnitudo(STRATA[0])))

interior f32
_cogere (
    f32 v)
{
    si (!(v > 0.0f))
    {
        redde 0.0f;     /* etiam NaN */
    }
    redde v > 1.0f ? 1.0f : v;
}

/* 0 in a, 1 in b; a > b cadit; a == b: 1 (factor neglectus) */
interior f32
_clivus (
    f32 v,
    f32 a,
    f32 b)
{
    si (a == b)
    {
        redde 1.0f;
    }
    redde _cogere((v - a) / (b - a));
}

/* hora ad [0, 24) */
interior f32
_horam_reducere (
    f32 hora)
{
    f32 h;

    si (!(hora == hora) || hora > 1.0e6f || hora < -1.0e6f)
    {
        redde 0.0f;
    }
    h = (f32)fmod((f64)hora, 24.0);
    si (h < 0.0f)
    {
        h += 24.0f;
    }
    redde h >= 24.0f ? 0.0f : h;
}

/* horae ab a ad b in circulo diei, antrorsum: [0, 24) */
interior f32
_horae_inter (
    f32 a,
    f32 b)
{
    f32 d = b - a;

    redde d < 0.0f ? d + 24.0f : d;
}

/* pondus fenestrae horarum: 1 intra, per 'ora' extra evanescit */
interior f32
_fenestra (
    constans SonusLociStratum* st,
                          f32  hora)
{
    f32 latitudo;
    f32 intus;
    f32 ante;
    f32 post;
    f32 extra;

    si (st->hora_prima == st->hora_ultima)
    {
        redde 1.0f;
    }
    latitudo  = _horae_inter(st->hora_prima, st->hora_ultima);
    intus     = _horae_inter(st->hora_prima, hora);
    si (intus <= latitudo)
    {
        redde 1.0f;
    }
    ante   = _horae_inter(hora, st->hora_prima);
    post   = _horae_inter(st->hora_ultima, hora);
    extra  = ante < post ? ante : post;
    si (!(st->horae_ora > 0.0f))
    {
        redde 0.0f;
    }
    redde _cogere(1.0f - extra / st->horae_ora);
}

constans SonusLociStratum*
sonus_loci_strata_ordinaria (
    i32* numerus)
{
    si (numerus)
    {
        *numerus = STRATORUM;
    }
    redde STRATA;
}

f32
sonus_loci_meta (
    constans SonusLociStratum* stratum,
      constans SonusLociLocus* locus)
{
    f32 pondus;
    i32 k;

    si (!stratum || !locus)
    {
        redde 0.0f;
    }
    pondus = _cogere(stratum->tempora[locus->tempus_anni % IV])
        * _fenestra(stratum, _horam_reducere(locus->hora));
    per (k = ZEPHYRUM; k < SONUS_LOCI_FACTORES; k++)
    {
        pondus *= _clivus(_cogere(locus->factores[k]),
            stratum->limina[k][ZEPHYRUM], stratum->limina[k][I]);
    }
    redde stratum->lucrum > 0.0f ? stratum->lucrum * pondus : 0.0f;
}

SonusLociAula
sonus_loci_aula_loci (
    constans SonusLociLocus* locus)
{
    SonusLociAula a;
              f32 silva;
              f32 saxetum;

    a.aula       = 0.0f;
    a.mollities  = 0.0f;
    a.missio     = 0.0f;
    si (!locus)
    {
        redde a;
    }
    silva    = _cogere(locus->factores[SONUS_LOCI_SILVA]);
    saxetum  = _cogere(locus->factores[SONUS_LOCI_SAXETUM]);
    /* pratum fere siccum; silva brevis et mollis (folia acuta
     * absorbent); saxa longa et clara */
    a.aula       = _cogere(0.15f + 0.25f * silva + 0.55f * saxetum);
    a.mollities  = _cogere(0.35f + 0.45f * silva - 0.25f * saxetum);
    a.missio     = _cogere(0.05f + 0.20f * silva + 0.35f * saxetum);
    redde a;
}

/* moram novam strati VOX sortiri */
interior f32
_moram_sortiri (
                    SonusLoci* s,
    constans SonusLociStratum* st)
{
    f32 imum    = st->mora_minima > 0.1f ? st->mora_minima : 0.1f;
    f32 summum  = st->mora_maxima > imum ? st->mora_maxima : imum;

    redde imum + (summum - imum) * sors_f32(&s->sors);
}

b32
sonus_loci_parare (
                    SonusLoci* s,
    constans SonusLociStratum* strata,
                          i32  numerus,
                          i64  semen)
{
    i32 k;

    si (   !s || !strata || numerus == ZEPHYRUM
        || numerus > SONUS_LOCI_STRATA_MAXIMA)
    {
        redde FALSUM;
    }
    s->strata   = strata;
    s->numerus  = numerus;
    s->motum    = FALSUM;
    s->vocum    = ZEPHYRUM;
    sors_seminare(&s->sors, semen, ZEPHYRUM);
    per (k = ZEPHYRUM; k < SONUS_LOCI_STRATA_MAXIMA; k++)
    {
        s->lucra[k] = 0.0f;
        s->morae[k] = 0.0f;
    }
    /* vox prima cuiusque strati intra moram suam, non statim */
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        si (strata[k].genus == SONUS_LOCI_VOX)
        {
            s->morae[k] = _moram_sortiri(s, &strata[k])
                * sors_f32(&s->sors);
        }
    }
    s->aula.aula       = 0.0f;
    s->aula.mollities  = 0.0f;
    s->aula.missio     = 0.0f;
    redde VERUM;
}

vacuum
sonus_loci_statim (
                  SonusLoci* s,
    constans SonusLociLocus* locus)
{
    i32 k;

    si (!s || !locus || !s->strata)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        s->lucra[k] = sonus_loci_meta(&s->strata[k], locus);
    }
    s->aula   = sonus_loci_aula_loci(locus);
    s->vocum  = ZEPHYRUM;
    s->motum  = VERUM;
}

vacuum
sonus_loci_promovere (
                  SonusLoci* s,
    constans SonusLociLocus* locus,
                        f32  secundae)
{
    SonusLociAula meta_aulae;
              f32 pars;
              i32 k;

    si (!s || !locus || !s->strata || !(secundae > 0.0f))
    {
        redde;
    }
    si (!s->motum)
    {
        sonus_loci_statim(s, locus);
    }
    pars = 1.0f - (f32)exp(-(f64)secundae / (f64)SONUS_LOCI_LENITAS);
    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        constans SonusLociStratum* st    = &s->strata[k];
                              f32  meta  = sonus_loci_meta(st, locus);

        s->lucra[k] += (meta - s->lucra[k]) * pars;
        si (st->genus != SONUS_LOCI_VOX)
        {
            perge;
        }
        /* stratum tacens moram non consumit: vox prima post reditum
         * non statim */
        si (meta < SONUS_LOCI_LIMEN_VOCIS * st->lucrum)
        {
            perge;
        }
        s->morae[k] -= secundae;
        si (s->morae[k] > 0.0f)
        {
            perge;
        }
        s->morae[k] = _moram_sortiri(s, st);
        si (s->vocum < SONUS_LOCI_VOCES_MAXIMAE)
        {
            SonusLociVox* v = &s->voces[s->vocum++];

            v->stratum  = k;
            v->lucrum   = meta * (0.6f + 0.4f * sors_f32(&s->sors));
            v->positio  = -0.8f + 1.6f * sors_f32(&s->sors);
        }
    }
    meta_aulae    = sonus_loci_aula_loci(locus);
    s->aula.aula  += (meta_aulae.aula - s->aula.aula) * pars;
    s->aula.mollities += (meta_aulae.mollities - s->aula.mollities)
        * pars;
    s->aula.missio    += (meta_aulae.missio - s->aula.missio) * pars;
}

f32
sonus_loci_lucrum (
    constans SonusLoci* s,
                   i32  index)
{
    si (!s || !s->strata || index >= s->numerus)
    {
        redde 0.0f;
    }
    redde s->lucra[index];
}

b32
sonus_loci_vocem_haurire (
       SonusLoci* s,
    SonusLociVox* vox)
{
    i32 k;

    si (!s || !vox || s->vocum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *vox = s->voces[ZEPHYRUM];
    s->vocum--;
    per (k = ZEPHYRUM; k < s->vocum; k++)
    {
        s->voces[k] = s->voces[k + I];
    }
    redde VERUM;
}


/* ==================================================
 * VOCES EX PLAGULA SECARE
 * ================================================== */

/* vis (radix mediae quadratorum) fenestrae k */
interior f32
_fenestrae_vis (
    constans f32* exempla,
             i32  k,
             i32  fenestra)
{
    f64 summa = 0.0;
    i32 j;

    per (j = ZEPHYRUM; j < fenestra; j++)
    {
        f64 v = (f64)exempla[k * fenestra + j];

        summa += v * v;
    }
    redde (f32)sqrt(summa / (f64)fenestra);
}

i32
sonus_loci_voces_secare (
          constans f32* exempla,
                   i32  quadra,
                   i32  frequentia,
    SonusLociSegmentum* segmenta,
                   i32  maxima)
{
    f64 summa      = 0.0;
    f64 quietarum  = 0.0;
    f32 media;
    f32 limen;
    i32 fenestra;
    i32 fenestrae;
    i32 hiatus;
    i32 minima;
    i32 margo;
    i32 quietae  = ZEPHYRUM;
    i32 scripta  = ZEPHYRUM;
    i32 prima    = ZEPHYRUM;
    i32 ultima   = ZEPHYRUM;
    b32 intra    = FALSUM;
    i32 k;

    si (   !exempla || !segmenta || maxima == ZEPHYRUM
        || frequentia < X)
    {
        redde ZEPHYRUM;
    }
    fenestra   = frequentia / X;
    fenestrae  = quadra / fenestra;
    si (fenestrae < II)
    {
        redde ZEPHYRUM;
    }
    hiatus  = (i32)(SONUS_LOCI_SECTIO_HIATUS * 10.0f);
    minima  = (i32)(SONUS_LOCI_SECTIO_MINIMA * 10.0f);
    margo   = (i32)(SONUS_LOCI_SECTIO_MARGO * 10.0f);
    per (k = ZEPHYRUM; k < fenestrae; k++)
    {
        summa += (f64)_fenestrae_vis(exempla, k, fenestra);
    }
    media = (f32)(summa / (f64)fenestrae);
    per (k = ZEPHYRUM; k < fenestrae; k++)
    {
        f32 vis = _fenestrae_vis(exempla, k, fenestra);

        si (vis <= media)
        {
            quietarum += (f64)vis;
            quietae++;
        }
    }
    si (quietae == ZEPHYRUM)
    {
        redde ZEPHYRUM;
    }
    limen = (f32)(quietarum / (f64)quietae) * SONUS_LOCI_SECTIO_LIMEN;
    /* fenestra una ultra finem (tacens) segmentum ultimum claudit */
    per (k = ZEPHYRUM; k <= fenestrae + hiatus && scripta < maxima;
        k++)
    {
        b32 sonat = k < fenestrae
            && _fenestrae_vis(exempla, k, fenestra) > limen;

        si (sonat)
        {
            si (!intra)
            {
                intra = VERUM;
                prima = k;
            }
            ultima = k;
        }
        alioquin si (intra && k - ultima >= hiatus)
        {
            intra = FALSUM;
            si (ultima - prima + I >= minima)
            {
                i32 a = prima > margo ? prima - margo : ZEPHYRUM;
                i32 b = ultima + I + margo;

                si (b > fenestrae)
                {
                    b = fenestrae;
                }
                segmenta[scripta].initium    = a * fenestra;
                segmenta[scripta].longitudo  = (b - a) * fenestra;
                scripta++;
            }
        }
    }
    redde scripta;
}

f32
sonus_loci_vis (
    constans f32* exempla,
             i32  quadra,
             i32  frequentia)
{
    f64 alta    = 0.0;
    f64 prior   = 0.0;
    f64 fascia  = 0.0;
    f64 summa   = 0.0;
    f64 a;
    f64 b;
    i32 k;

    si (!exempla || quadra == ZEPHYRUM || frequentia == ZEPHYRUM)
    {
        redde 0.0f;
    }
    a  = exp(-6.283185307179586 * (f64)SONUS_LOCI_VIS_GRAVIS
        / (f64)frequentia);
    b  = 1.0 - exp(-6.283185307179586 * (f64)SONUS_LOCI_VIS_ACUTA
        / (f64)frequentia);
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        f64 x = (f64)exempla[k];

        alta    = a * (alta + x - prior);
        prior   = x;
        fascia  += b * (alta - fascia);
        summa   += fascia * fascia;
    }
    redde (f32)sqrt(summa / (f64)quadra);
}

f32
sonus_loci_aequare (
    f32* exempla,
    i32  quadra,
    i32  frequentia,
    f32  meta)
{
    f64 summa    = 0.0;
    f32 apex     = 0.0f;
    f32 spatium  = SONUS_LOCI_AEQUARE_APEX - SONUS_LOCI_AEQUARE_MOLLE;
    f32 vis;
    f32 plana;
    f32 factor;
    i32 k;

    vis = sonus_loci_vis(exempla, quadra, frequentia);
    si (!(meta > 0.0f) || !(vis > 0.0000001f))
    {
        redde 0.0f;
    }
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        f32 x = exempla[k] < 0.0f ? -exempla[k] : exempla[k];

        summa += (f64)x * (f64)x;
        si (x > apex)
        {
            apex = x;
        }
    }
    plana   = (f32)sqrt(summa / (f64)quadra);
    factor  = meta / vis;
    si (factor > SONUS_LOCI_AEQUARE_LUCRUM)
    {
        factor = SONUS_LOCI_AEQUARE_LUCRUM;
    }
    si (factor * plana > SONUS_LOCI_AEQUARE_VIS)
    {
        factor = SONUS_LOCI_AEQUARE_VIS / plana;
    }
    si (factor * apex
        > SONUS_LOCI_AEQUARE_SUPRA * SONUS_LOCI_AEQUARE_APEX)
    {
        factor = SONUS_LOCI_AEQUARE_SUPRA * SONUS_LOCI_AEQUARE_APEX
            / apex;
    }
    per (k = ZEPHYRUM; k < quadra; k++)
    {
        f32 y = exempla[k] * factor;
        f32 x = y < 0.0f ? -y : y;

        si (x > SONUS_LOCI_AEQUARE_MOLLE)
        {
            x = SONUS_LOCI_AEQUARE_MOLLE + spatium * (f32)tanh(
                (f64)((x - SONUS_LOCI_AEQUARE_MOLLE) / spatium));
            y = y < 0.0f ? -x : x;
        }
        exempla[k] = y;
    }
    redde factor;
}

vacuum
sonus_loci_fontem_locare (
    f32  dx,
    f32  d_z,
    f32  ante_x,
    f32  ante_z,
    f32  prope,
    f32  procul,
    f32* lucrum,
    f32* positio)
{
    f32 distantia  = (f32)sqrt((f64)(dx * dx + d_z * d_z));
    f32 ante       = (f32)sqrt((f64)(ante_x * ante_x
        + ante_z * ante_z));
    f32 vis    = 0.0f;
    f32 latus  = 0.0f;

    si (prope > 0.0f && procul > prope)
    {
        si (distantia <= prope)
        {
            vis = 1.0f;
        }
        alioquin si (distantia < procul)
        {
            f32 ora = (procul - distantia) / (0.25f * procul);

            vis = prope / distantia * (ora < 1.0f ? ora : 1.0f);
        }
        si (ante > 0.000001f && distantia > 0.000001f)
        {
            latus = (d_z * ante_x - dx * ante_z) / (distantia * ante)
                * SONUS_LOCI_FONTIS_LATITUDO;
            si (distantia < prope)
            {
                latus *= distantia / prope;
            }
        }
    }
    si (lucrum)
    {
        *lucrum = vis;
    }
    si (positio)
    {
        *positio = latus;
    }
}
