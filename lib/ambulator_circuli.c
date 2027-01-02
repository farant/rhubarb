/* ambulator_circuli.c - vide ambulator_circuli.h */

#include "ambulator_circuli.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

/* unda in terra ipsa stat; altior: tectum, murus, saxum magnum */
#define SUPER_TERRAM       3.2f
/* palus vadosa ambulatur, sed aqua videtur; pons supra eam licet */
#define SUPER_AQUAM        0.5f

/* tabula */
#define APPARENDI          4.0f      /* per secundam */
#define EVANESCENDI        2.0f
#define MANENDI            2.8f      /* secundae post seriem finitam */
#define METAE_ORTUS        1.4f
#define ICTUS_OCCASUS      4.0f
#define TRIUMPHI_TEMPUS    2.6f
#define SEMITONIUM         1.0594631f

hic_manens constans SonitusParametra VOX = { 1.0f,
        0.002f, 0.05f, 0.35f, 0.30f, 523.25f, 0.0f, 0.0f, 0.0f, 0.0f,
        1.0f, 0.0f, 0.5f, 0.0f, 5200.0f, 200.0f, 0.0f, 0.0f, 0.42f,
        0.0f };
hic_manens constans SonitusParametra AUREA = { 1.0f,
        0.002f, 0.10f, 0.35f, 0.55f, 783.99f, 0.0f, 0.0f, 0.2f, 6.0f,
        1.5f, 0.07f, 0.5f, 0.0f, 6500.0f, 250.0f, 0.0f, 0.0f, 0.50f,
        0.0f };
hic_manens constans SonitusParametra VICTORIA = { 1.0f,
        0.004f, 0.30f, 0.30f, 0.90f, 1046.5f, 0.0f, 0.0f, 0.25f, 6.0f,
        1.3348f, 0.14f, 0.5f, 0.0f, 6500.0f, 250.0f, 0.0f, 0.0f, 0.55f,
        0.0f };

/* scala quinque tonorum, semitonia */
hic_manens constans i32 SCALA[AMBULATOR_CIRCULORUM_VOCES] = {
    0u, 2u, 4u, 7u, 9u, 12u, 14u, 16u, 19u, 21u
};

interior b32
_licet (
    vacuum* ctx,
       f32  x,
       f32  y,
       f32  z,
       b32  in_aere)
{
    constans AmbulatorCirculi* a = (constans AmbulatorCirculi*)ctx;
                          f32  humus;
                          f32  libra;

    si (!a->regio || in_aere)
    {
        redde VERUM;
    }
    humus = terrenum_altitudo(a->regio, x, z);
    libra = terrenum_aqua_loci(a->regio, x, z);
    si (libra > humus && y < libra + SUPER_AQUAM)
    {
        redde FALSUM;
    }
    redde y - humus < SUPER_TERRAM;
}

b32
ambulator_circulos_initiare (
          AmbulatorCirculi* a,
                   Piscina* piscina,
    constans TerrenumRegio* regio)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->regio = regio;
    circuli_undae_initiare(&a->circuli, NIHIL, _licet, a);
    a->pictura = circuli_picturam_creare(piscina);
    redde a->pictura != NIHIL;
}

vacuum
ambulator_circulos_sonare (
    AmbulatorCirculi* a,
        SonusAmbiens* ambiens)
{
    character titulus[XXXII];
          i32 k;

    a->ambiens = ambiens;
    per (k = ZEPHYRUM; k < AMBULATOR_CIRCULORUM_VOCES; k++)
    {
        SonitusParametra p = VOX;

        p.frequentia *= (f32)pow((f64)SEMITONIUM, (f64)SCALA[k]);
        sprintf(titulus, "circulus_%d", (integer)k);
        (vacuum)sonus_brevis_parare(ambiens, titulus, &p,
            (i64)(k + CCCL), &a->voces[k]);
    }
    (vacuum)sonus_brevis_parare(ambiens, "circulus_aureus", &AUREA,
        (i64)CCCLXI, &a->aurea);
    (vacuum)sonus_brevis_parare(ambiens, "circuli_victoria", &VICTORIA,
        (i64)CCCLXII, &a->victoria);
}

b32
ambulator_circulos_machinae_ligare (
      AmbulatorCirculi* a,
               Piscina* piscina,
               Pictrix* pictrix,
    constans character* fons)
{
    a->quadri = piscina_generare_dynamicum("circulorum_tabula",
        LXIV * M * XVI);
    si (   !a->quadri
        || !tituli_schirmi_initiare(&a->tituli, piscina, a->quadri,
               fons))
    {
        si (a->quadri)
        {
            piscina_destruere(a->quadri);
            a->quadri = NIHIL;
        }
        redde FALSUM;
    }
    si (!imagines_schirmi_initiare(&a->imagines, pictrix))
    {
        tituli_schirmi_destruere(&a->tituli);
        piscina_destruere(a->quadri);
        a->quadri = NIHIL;
        redde FALSUM;
    }
    tituli_schirmi_ligare(&a->tituli, &a->imagines);
    a->pictrix = pictrix;
    redde VERUM;
}

b32
ambulator_circulos_restituere (
    AmbulatorCirculi* a)
{
    si (!a->pictrix)
    {
        redde VERUM;
    }
    titulum_schirmi_oblivisci(&a->puncta.titulus);
    titulum_schirmi_oblivisci(&a->vis.titulus);
    titulum_schirmi_oblivisci(&a->optima.titulus);
    titulum_schirmi_oblivisci(&a->clamor.titulus);
    si (!imagines_schirmi_restituere(&a->imagines))
    {
        ambulator_circulos_solvere(a);
        redde FALSUM;
    }
    redde VERUM;
}

vacuum
ambulator_circulos_solvere (
    AmbulatorCirculi* a)
{
    si (!a->pictrix)
    {
        redde;
    }
    titulum_schirmi_solvere(&a->tituli, &a->puncta.titulus);
    titulum_schirmi_solvere(&a->tituli, &a->vis.titulus);
    titulum_schirmi_solvere(&a->tituli, &a->optima.titulus);
    titulum_schirmi_solvere(&a->tituli, &a->clamor.titulus);
    imagines_schirmi_solvere(&a->imagines);
    tituli_schirmi_destruere(&a->tituli);
    piscina_destruere(a->quadri);
    a->quadri   = NIHIL;
    a->pictrix  = NIHIL;
}

vacuum
ambulator_circulos_purgare (
    AmbulatorCirculi* a)
{
    circuli_undae_purgare(&a->circuli);
    circuli_picturam_purgare(a->pictura);
    a->apparet    = 0.0f;
    a->metae_vis  = 0.0f;
    a->ictus      = 0.0f;
    a->triumphus  = 0.0f;
}

interior f32
_ad (
    f32 valor,
    f32 meta,
    f32 passus)
{
    si (valor < meta)
    {
        redde valor + passus > meta ? meta : valor + passus;
    }
    redde valor - passus < meta ? meta : valor - passus;
}

interior vacuum
_sonos_curare (
    AmbulatorCirculi* a)
{
    constans CirculiUndae* c = &a->circuli;

    si (!a->ambiens || c->captus < ZEPHYRUM)
    {
        redde;
    }
    si (c->superavit)
    {
        (vacuum)sonus_brevis_sonare(a->ambiens, &a->victoria, 0.6f,
            0.0f);
    }
    alioquin si (c->circuli[c->captus].genus == CIRCULUS_AUREUS)
    {
        (vacuum)sonus_brevis_sonare(a->ambiens, &a->aurea, 0.55f, 0.0f);
    }
    alioquin
    {
        i32 k = c->catena > ZEPHYRUM ? c->catena - I : ZEPHYRUM;

        /* in summo duae ultimae alternant */
        si (k >= AMBULATOR_CIRCULORUM_VOCES)
        {
            k = AMBULATOR_CIRCULORUM_VOCES - I - (k & I);
        }
        (vacuum)sonus_brevis_sonare(a->ambiens, &a->voces[k], 0.42f,
            0.0f);
    }
}

b32
ambulator_circulos_curare (
                         AmbulatorCirculi* a,
      constans AmbulatorCirculorumQuadrum* q)
{
    CirculiUndae* c = &a->circuli;
             b32  videtur;
             b32  currit;
             f32  dt = q->secundae;

    c->mores = *q->mores;
    c->mores.activi = c->mores.activi && !a->vetiti;
    videtur = circuli_undae_curare(c, q->nota, q->unda, q->lusor, dt);
    videtur = circuli_picturam_gradui(a->pictura, c, dt) || videtur;
    si (!(dt > 0.0f))
    {
        redde videtur;
    }
    _sonos_curare(a);
    currit = c->puncta > ZEPHYRUM;
    si (c->captus >= ZEPHYRUM)
    {
        a->ictus         = 1.0f;
        a->metae_puncta  = c->meta;
        si (c->catena == I)
        {
            /* laus seriei prioris novam non tegat */
            a->triumphus = 0.0f;
        }
    }
    si (c->superavit)
    {
        a->triumphus = TRIUMPHI_TEMPUS;
    }
    si (currit)
    {
        a->fuit_record = c->superata;
    }
    si (c->finita)
    {
        /* prima umquam series quoque optima est */
        a->fuit_record = c->nota_mutata
            && c->finita_puncta == q->nota->puncta;
        si (a->fuit_record && a->metae_puncta == ZEPHYRUM)
        {
            a->triumphus = TRIUMPHI_TEMPUS;
        }
    }
    a->apparet    = _ad(a->apparet, currit
        || c->finita_aetas < MANENDI ? 1.0f : 0.0f, dt * (currit
            ? APPARENDI : EVANESCENDI));
    a->metae_vis  = _ad(a->metae_vis, a->metae_puncta > ZEPHYRUM
        && a->apparet > 0.0f ? 1.0f : 0.0f, dt * METAE_ORTUS);
    a->ictus      = _ad(a->ictus, 0.0f, dt * ICTUS_OCCASUS);
    a->triumphus  = _ad(a->triumphus, 0.0f, dt);
    si (a->apparet <= 0.0f)
    {
        a->metae_vis = 0.0f;
    }
    redde videtur || a->apparet > 0.0f;
}

vacuum
ambulator_circulos_ducere (
      AmbulatorCirculi* a,
    constans UndaLusor* unda,
           MundusLusor* lusor)
{
    constans CirculiUndae* c = &a->circuli;

    si (!a->ducit)
    {
        redde;
    }
    circuli_dux_agere(&a->dux, c, unda, lusor);
    si (c->captus >= ZEPHYRUM)
    {
        imprimere("ambulator: circulus %s captus, puncta %d, catena %d"
            ", tempus %.1f\n",
            c->circuli[c->captus].genus == CIRCULUS_AUREUS ? "aureus"
                : "caeruleus", (integer)c->puncta, (integer)c->catena,
            (f64)c->tempus);
    }
    si (c->finita)
    {
        imprimere("ambulator: series finita, puncta %d\n",
            (integer)c->finita_puncta);
    }
}

i32
ambulator_circulos_locare (
    constans AmbulatorCirculi* a,
                StatuaLocatae* index)
{
    redde circuli_picturam_locare(a->pictura, &a->circuli, index);
}


/* ==================================================
 * Tabula
 * ================================================== */

/* 1234567 -> "1,234,567" */
interior vacuum
_numerum_scribere (
    character* exitus,
          s32  valor)
{
    character crudus[XVI];
          i32 l;
          i32 k;

    sprintf(crudus, "%d", (integer)valor);
    l = (i32)strlen(crudus);
    per (k = ZEPHYRUM; k < l; k++)
    {
        si (k > ZEPHYRUM && (l - k) % III == ZEPHYRUM)
        {
            *exitus++ = ',';
        }
        *exitus++ = crudus[k];
    }
    *exitus = '\0';
}

/* titulus medius in (x, y); textura solum cum textus mutatur nova.
 * Redde: latitudo picta */
interior f32
_lineam_pingere (
            AmbulatorCirculi* a,
    AmbulatorCirculorumLinea* l,
          constans character* textus,
                         f32  x,
                         f32  y,
                         i32  pixela,
                         f32  scala,
                constans f32* tinctura,
                         f32  vis)
{
    f32 c[IV];

    si (vis <= 0.01f || !*textus)
    {
        redde 0.0f;
    }
    si (strcmp(l->textus, textus) != ZEPHYRUM)
    {
        titulum_schirmi_solvere(&a->tituli, &l->titulus);
        strncpy(l->textus, textus,
            (size_t)(AMBULATOR_CIRCULORUM_LITTERAE - I));
        l->textus[AMBULATOR_CIRCULORUM_LITTERAE - I] = '\0';
    }
    si (!titulum_schirmi_parare(&a->tituli, &l->titulus, l->textus,
        pixela))
    {
        redde 0.0f;
    }
    c[ZEPHYRUM]  = tinctura[ZEPHYRUM];
    c[I]         = tinctura[I];
    c[II]        = tinctura[II];
    c[III]       = vis;
    titulum_schirmi_taenia(&a->tituli, &l->titulus, x, y, scala,
        0.42f * vis);
    titulum_schirmi_pingere(&a->tituli, &l->titulus, x, y, scala, c);
    redde (f32)l->titulus.latitudo * scala;
}

interior vacuum
_tempus_pingere (
    AmbulatorCirculi* a,
                 f32  medium,
                 f32  y,
                 f32  latitudo,
                 f32  altitudo,
                 f32  vis)
{
    constans CirculiUndae* c = &a->circuli;
           PictrixTextura  nulla;
                      f32  fundus[IV];
                      f32  color[IV];
                      f32  pars;

    si (!c->mores.catenae || c->tempus_summum <= 0.0f)
    {
        redde;
    }
    pars              = c->tempus / c->tempus_summum;
    pars              = pars < 0.0f ? 0.0f : pars > 1.0f ? 1.0f : pars;
    nulla.ansa        = ZEPHYRUM;
    fundus[ZEPHYRUM]  = 0.05f;
    fundus[I]         = 0.05f;
    fundus[II]        = 0.06f;
    fundus[III]       = 0.55f * vis;
    /* paene exactum: rubet */
    color[ZEPHYRUM]  = pars < 0.35f ? 1.0f : 0.35f;
    color[I]         = pars < 0.35f ? 0.36f : 0.80f;
    color[II]        = pars < 0.35f ? 0.22f : 1.0f;
    color[III]       = vis;
    imagines_schirmi_rectangulum(&a->imagines, nulla,
        medium - 0.5f * latitudo - 2.0f, y - 2.0f, latitudo + 4.0f,
        altitudo + 4.0f, fundus, FALSUM);
    imagines_schirmi_rectangulum(&a->imagines, nulla,
        medium - 0.5f * latitudo * pars, y, latitudo * pars, altitudo,
        color, FALSUM);
}

vacuum
ambulator_circulos_pingere (
    AmbulatorCirculi* a,
                 i32  x,
                 i32  y,
                 i32  latitudo,
                 i32  altitudo)
{
    hic_manens constans f32  ALBUS[III]      = { 1.0f, 0.97f, 0.88f };
    hic_manens constans f32  AUREUS[III]     = { 1.0f, 0.80f, 0.26f };
    hic_manens constans f32  CAERULEUS[III]  = { 0.55f, 0.86f, 1.0f };
      constans CirculiUndae* c               = &a->circuli;
               constans f32* color;
                  character  numerus[XXXII];
                  character  linea[AMBULATOR_CIRCULORUM_LITTERAE];
                        i32  pixela;
                        f32  medium;
                        f32  summa_y;
                        f32  vis = a->apparet;
                        s32  puncta;
                        f32  pulsus;
                        f32  dimidium;
                        f32  l;

    si (!a->pictrix || vis <= 0.01f || altitudo < LXIV)
    {
        redde;
    }
    piscina_vacare(a->quadri);
    si (!imagines_schirmi_incipere(&a->imagines, latitudo, altitudo))
    {
        redde;
    }
    pictrix_visum_ponere(a->pictrix, x, y, latitudo, altitudo);
    medium   = (f32)latitudo * 0.5f;
    summa_y  = (f32)altitudo * 0.075f;
    pixela   = altitudo / XVI;
    pixela   = pixela < XII ? XII : pixela;
    puncta   = c->puncta > ZEPHYRUM ? c->puncta : c->finita_puncta;
    color    = a->fuit_record ? AUREUS : ALBUS;
    pulsus   = 1.0f + 0.22f * a->ictus * a->ictus;
    _numerum_scribere(numerus, puncta);
    l         = _lineam_pingere(a, &a->puncta, numerus, medium,
        summa_y, pixela, pulsus, color, vis);
    dimidium  = 0.5f * l / pulsus + (f32)pixela;
    si (c->puncta > ZEPHYRUM)
    {
        si (circuli_undae_multiplicator(c) > I)
        {
            sprintf(linea, "x%d",
                (integer)circuli_undae_multiplicator(c));
            (vacuum)_lineam_pingere(a, &a->vis, linea,
                medium - dimidium - 0.9f * (f32)pixela, summa_y,
                pixela * III / IV, 1.0f, CAERULEUS, vis);
        }
        _tempus_pingere(a, medium, summa_y + 0.95f * (f32)pixela,
            (f32)latitudo * 0.14f, (f32)pixela * 0.14f + 1.0f, vis);
    }
    si (a->metae_puncta > ZEPHYRUM)
    {
        f32 v = vis * a->metae_vis;

        /* victa pallescit: iam nihil vincendum */
        strcpy(linea, a->fuit_record ? "Old best  " : "Best  ");
        _numerum_scribere(linea + strlen(linea), a->metae_puncta);
        si (titulum_schirmi_parare(&a->tituli, &a->optima.titulus,
            a->optima.textus, pixela * V / VIII))
        {
            l = (f32)a->optima.titulus.latitudo;
        }
        alioquin
        {
            l = 0.5f * (f32)pixela * (f32)strlen(linea) * 0.6f;
        }
        (vacuum)_lineam_pingere(a, &a->optima, linea, medium + dimidium
            + 0.5f * l + 0.4f * (f32)pixela + (1.0f - a->metae_vis)
            * (f32)pixela, summa_y, pixela * V / VIII, 1.0f,
            a->fuit_record ? ALBUS : AUREUS,
            a->fuit_record ? 0.6f * v : v);
    }
    si (a->triumphus > 0.0f)
    {
        f32 t = TRIUMPHI_TEMPUS - a->triumphus;
        f32 s = t < 0.25f ? 1.5f - 2.0f * t : 1.0f;
        f32 v  = a->triumphus < 0.5f ? a->triumphus * 2.0f : t < 0.15f
            ? t / 0.15f : 1.0f;

        (vacuum)_lineam_pingere(a, &a->clamor, "New high score!",
            medium, (f32)altitudo * 0.225f, pixela * V / IV, s, AUREUS,
            v * vis);
    }
}
