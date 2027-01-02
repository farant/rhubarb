/* harena_arbor.c - vide harena_arbor.h */

#include "harena_arbor.h"
#include "harena_fenestra.h"
#include <stdio.h>
#include <string.h>

#define BACULI_LIMEN      0.6f
#define REPETITIO_MORA    XX
#define REPETITIO_GRADUS  III
#define LINEA_LATITUDO    C          /* experientiae pixela */
#define LINEA_ALTITUDO    III
#define CANDET            0.8f       /* secundae post gradum novum */

vacuum
harena_arborem_aperire (
    HarenaArbor* a,
       Ligamina* l,
            i32  lusor)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)HARENA_ACTIONES; k++)
    {
        (vacuum)ligamina_ictum(l, k);
    }
    memset(a, ZEPHYRUM, magnitudo(*a));
    artes_tabella_aperire(&a->tabella, lusor);
    a->patet = VERUM;
}

vacuum
harena_arborem_teli_aperire (
       HarenaArbor* a,
          Ligamina* l,
    constans Artes* artes,
               i32  lusor)
{
    harena_arborem_aperire(a, l, lusor);
    si (artes->tela[a->tabella.lusor] == (i32)TELUM_ARCUS)
    {
        a->tabella.pagina = ARTES_PAGINA_ARCUS;
    }
}

b32
harena_arbor_telum_curare (
    Ligamina* l,
       Artes* artes,
         i32  lusor)
{
    b32 proximum  = ligamina_ictum(l, HARENA_ACTIO_TELUM);
    b32 prius     = ligamina_ictum(l, HARENA_ACTIO_TELUM_PRIUS);

    si (proximum == prius)
    {
        redde FALSUM;
    }
    artes_telum_mutare(artes, lusor, prius);
    redde VERUM;
}

/* directio clavibus aut baculo sinistro nunc tenta */
interior b32
_directionem_legere (
      Ligamina* l,
    ArtesActio* actio)
{
    f32 dextrorsum  = ligamina_axis(l, HARENA_ACTIO_SINISTRORSUM,
        HARENA_ACTIO_DEXTRORSUM, ligamina_baculus(l).dextrorsum);
    f32 sursum      = ligamina_axis(l, HARENA_ACTIO_DEORSUM,
        HARENA_ACTIO_SURSUM, ligamina_baculus(l).sursum);
    f32 latum = dextrorsum < 0.0f ? -dextrorsum : dextrorsum;
    f32 altum = sursum < 0.0f ? -sursum : sursum;

    si (latum < BACULI_LIMEN && altum < BACULI_LIMEN)
    {
        redde FALSUM;
    }
    *actio = latum > altum
        ? (dextrorsum > 0.0f ? ARTES_ACTIO_DEXTRORSUM
        : ARTES_ACTIO_SINISTRORSUM)
        : (sursum > 0.0f ? ARTES_ACTIO_SURSUM : ARTES_ACTIO_DEORSUM);
    redde VERUM;
}

/* semel statim, deinde post moram repetit */
interior b32
_directionem_repetere (
    HarenaArbor* a,
       Ligamina* l,
     ArtesActio* actio)
{
    hic_manens constans i32 CLAVES[] = {
        HARENA_ACTIO_SURSUM, HARENA_ACTIO_DEORSUM,
        HARENA_ACTIO_SINISTRORSUM, HARENA_ACTIO_DEXTRORSUM
    };
    hic_manens constans ArtesActio ACTUS[] = {
        ARTES_ACTIO_SURSUM, ARTES_ACTIO_DEORSUM,
        ARTES_ACTIO_SINISTRORSUM, ARTES_ACTIO_DEXTRORSUM
    };
    b32 pressa = FALSUM;
    i32 k;

    /* clavis inter duos gradus pressa et soluta quoque valet */
    per (k = ZEPHYRUM; k < IV; k++)
    {
        si (ligamina_ictum(l, CLAVES[k]))
        {
            pressa = VERUM;
            *actio = ACTUS[k];
        }
    }
    si (pressa)
    {
        a->tenta_actio   = *actio;
        a->tenta_gradus  = I;
        redde VERUM;
    }
    si (!_directionem_legere(l, actio))
    {
        a->tenta_gradus = ZEPHYRUM;
        redde FALSUM;
    }
    si (*actio != a->tenta_actio)
    {
        a->tenta_gradus = ZEPHYRUM;
    }
    a->tenta_actio = *actio;
    a->tenta_gradus++;
    redde a->tenta_gradus == I || (a->tenta_gradus > REPETITIO_MORA
        && a->tenta_gradus % REPETITIO_GRADUS == ZEPHYRUM);
}

vacuum
harena_arbor_ictus_delere (
    Ligamina* l)
{
    i32 k;

    per (k = ZEPHYRUM; k < (i32)HARENA_ACTIONES; k++)
    {
        si (   k != HARENA_ACTIO_PAUSA && k != HARENA_ACTIO_ARBOR
            && k != HARENA_ACTIO_EXI)
        {
            (vacuum)ligamina_ictum(l, k);
        }
    }
}

/* F, R aut Y: in arbore omnia reddit, sed solum si pressa HIC et diu
 * tenta est; in ceteris paginis statim agit */
interior b32
_alteram_curare (
    HarenaArbor* a,
       Ligamina* l,
          Artes* artes)
{
    ArtesTabella* t      = &a->tabella;
             i32  arbor  = artes_tabella_arbor(t);
             b32  ictus  = ligamina_ictum(l, HARENA_ACTIO_ALTERA);

    ictus = ligamina_ictum(l, HARENA_ACTIO_ORDINARIUS) || ictus;
    si (arbor >= ARTES_ARBORES)
    {
        t->reddenda = ZEPHYRUM;
        redde ictus && artes_tabella_agere(t, artes,
            ARTES_ACTIO_ALTERA);
    }
    si (   artes->nodi[arbor] == ZEPHYRUM
        || (!ictus && t->reddenda == ZEPHYRUM)
        || (!ligamina_tenta(l, HARENA_ACTIO_ALTERA)
        && !ligamina_tenta(l, HARENA_ACTIO_ORDINARIUS)))
    {
        t->reddenda = ZEPHYRUM;
        redde FALSUM;
    }
    t->reddenda++;
    si (t->reddenda <= ARTES_REDDENDI_MORA)
    {
        redde FALSUM;
    }
    t->reddenda = ZEPHYRUM;
    redde artes_tabella_agere(t, artes, ARTES_ACTIO_ALTERA);
}

b32
harena_arborem_curare (
    HarenaArbor* a,
       Ligamina* l,
          Artes* artes)
{
    hic_manens constans structura {
               i32 clavis;
        ArtesActio actio;
    } CLAVES[] = {
        { HARENA_ACTIO_SALTUS, ARTES_ACTIO_ELIGERE },
        { HARENA_ACTIO_ICTUS, ARTES_ACTIO_ELIGERE },
        { HARENA_ACTIO_PAGINA, ARTES_ACTIO_PAGINA },
        { HARENA_ACTIO_PAGINA_PRIOR, ARTES_ACTIO_PAGINA_PRIOR }
    };
    ArtesActio actio;
           b32 mutatae = FALSUM;
           i32 k;

    si (_directionem_repetere(a, l, &actio))
    {
        mutatae = artes_tabella_agere(&a->tabella, artes, actio);
    }
    per (k = ZEPHYRUM; k < (i32)(magnitudo(CLAVES)
        / magnitudo(CLAVES[ZEPHYRUM])); k++)
    {
        si (ligamina_ictum(l, CLAVES[k].clavis))
        {
            mutatae = artes_tabella_agere(&a->tabella, artes,
                CLAVES[k].actio) || mutatae;
        }
    }
    per (k = ZEPHYRUM; k < (i32)ARTES_PAGINAE; k++)
    {
        si (ligamina_ictum(l, (i32)HARENA_ACTIO_PERSONA_I + k))
        {
            (vacuum)artes_tabella_agere(&a->tabella, artes,
                (ArtesActio)((i32)ARTES_ACTIO_PAGINA_I + k));
        }
    }
    mutatae = _alteram_curare(a, l, artes) || mutatae;
    si (ligamina_ictum(l, HARENA_ACTIO_FUGA))
    {
        a->claudit = VERUM;
    }
    si (a->claudit && !ligamina_tenta(l, HARENA_ACTIO_FUGA))
    {
        a->patet = FALSUM;
    }
    /* singulae leguntur: ictus nullus restare debet */
    si (ligamina_ictum(l, HARENA_ACTIO_PAUSA))
    {
        a->patet = FALSUM;
    }
    si (ligamina_ictum(l, HARENA_ACTIO_TABELLA))
    {
        a->patet = FALSUM;
    }
    si (ligamina_ictum(l, HARENA_ACTIO_ARBOR))
    {
        a->patet = FALSUM;
    }
    harena_arbor_ictus_delere(l);
    redde mutatae;
}

vacuum
harena_arborem_pingere (
    constans HarenaArbor* a,
          constans Artes* artes,
         HarenaScriptura* s)
{
    tabula_pixelorum_vacare(s->tabula, RGBA(XII, XVI, XXIV, CCXXX));
    artes_tabella_pingere(&a->tabella, artes, s->tabula, s->piscina);
}

vacuum
harena_arbor_nuntiare (
    constans HarenaArtes* liber,
         HarenaScriptura* s)
{
    character textus[LXXX];

    si (!liber->novus_restat || s->tacet)
    {
        redde;
    }
    sprintf(textus, "New in your notebook: %s!",
        artes_concursus_titulus(liber->novus));
    harena_scriptura_linea(s, LII, VERUM, RGB(CCLV, CCXX, CXX), textus);
    harena_scriptura_linea(s, LXIII, VERUM, RGB(CCL, CCL, CCXL),
        artes_concursus_descriptio(liber->novus));
}

b32
harena_arbor_victos_curare (
             ExperientiaVisus* visus,
                        Artes* artes,
    constans ExperientiaMores* mores,
                 HarenaMerces* merces,
                          f32  dt)
{
    s32 prior       = experientia_gradus(artes);
    b32 servandae   = experientia_curare(visus, artes, mores,
        merces->victi, dt);

    /* gradus novus auditur, ut res empta */
    merces->emit = merces->emit || experientia_gradus(artes) > prior;
    redde servandae;
}

interior vacuum
_campum (
    HarenaScriptura* s,
                i32  x,
                i32  y,
                i32  latitudo,
                i32  altitudo,
                i32  color)
{
    i32 i;
    i32 j;

    per (j = ZEPHYRUM; j < altitudo; j++)
    {
        per (i = ZEPHYRUM; i < latitudo; i++)
        {
            tabula_pixelorum_ponere_pixelum(s->tabula, x + i, y + j,
                color);
        }
    }
}

/* gradus novus: linea primum candet, deinde aurea fit */
interior i32
_lineae_color (
    constans ExperientiaVisus* visus)
{
    f32 nova = (visus->nuntius - (EXPERIENTIAE_NUNTIUS - CANDET))
        / CANDET;
    i32 lux = nova > 0.0f ? (i32)(nova * 175.0f) : ZEPHYRUM;

    redde RGB(CCLV, CCX + lux * XLV / 175u, LXXX + lux);
}

vacuum
harena_arbor_experientiam_pingere (
    constans ExperientiaVisus* visus,
               constans Artes* artes,
           constans character* monitum,
                          i32  y,
              HarenaScriptura* s)
{
    character textus[EXPERIENTIAE_TEXTUS];
          i32 supra  = y == HARENA_EXPERIENTIA_SUMMA ? XXVI
              : y == HARENA_EXPERIENTIA_BELLI ? LXIV
              : CXXXIX;                         /* nuntius */
          i32 x      = (HARENA_SCRIPTURAE_LATITUDO - LINEA_LATITUDO)
              / II;
          i32 aurum  = RGB(CCLV, CCXX, CXX);
          s32 gradus;
          f32 pars;
          i32 longitudo;

    si (visus->restat <= 0.0f || s->tacet)
    {
        redde;
    }
    y = harena_scriptura_summum(s, y);
    /* linea tarda: gradum monstrat quem ipsa iam attigit */
    gradus  = (s32)(visus->plenitudo + 0.004f);
    pars    = visus->plenitudo - (f32)gradus;
    pars    = pars < 0.0f ? 0.0f : pars;
    sprintf(textus, "Level %d", gradus);
    harena_scriptura_textum(s, x, y - X, aurum, textus);
    sprintf(textus, "+%d XP", visus->additum);
    longitudo = (i32)strlen(textus) * VI;
    harena_scriptura_textum(s, x + LINEA_LATITUDO - longitudo, y
        - X, RGB(CCL, CCL, CCXL), textus);
    _campum(s, x - I, y - I, LINEA_LATITUDO + II, LINEA_ALTITUDO
        + II, RGB(X, XIV, XX));
    _campum(s, x, y, LINEA_LATITUDO, LINEA_ALTITUDO, RGB(LX,
        LXXII, LXXXVI));
    _campum(s, x, y, (i32)(pars * (f32)LINEA_LATITUDO + 0.5f),
        LINEA_ALTITUDO, _lineae_color(visus));
    si (visus->nuntius <= 0.0f)
    {
        redde;
    }
    experientia_textus(visus, artes, textus);
    harena_scriptura_linea(s, supra, VERUM, aurum, textus);
    harena_scriptura_linea(s, supra + XI, VERUM, RGB(CCL, CCL, CCXL),
        monitum);
}
