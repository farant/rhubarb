/* harena_arbor.c - vide harena_arbor.h */

#include "harena_arbor.h"
#include "harena_fenestra.h"
#include <stdio.h>
#include <string.h>

#define BACULI_LIMEN      0.6f
#define REPETITIO_MORA    XX
#define REPETITIO_GRADUS  III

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
          ArtesPraemium* p,
                  Artes* artes,
    constans ArtesMores* mores,
           HarenaMerces* merces)
{
    b32 data = FALSUM;
    i32 k;

    per (k = ZEPHYRUM; k < (i32)ARTES_VICTI; k++)
    {
        per (; merces->victi[k] > ZEPHYRUM; merces->victi[k]--)
        {
            data = artes_praemium_dare(p, artes, mores, (ArtesVictus)k)
                || data;
        }
    }
    redde data;
}

vacuum
harena_arbor_praemium_nuntiare (
    constans ArtesPraemium* p,
        constans character* monitum,
           HarenaScriptura* s)
{
    character textus[ARTES_PRAEMII_TEXTUS];

    si (p->restat <= 0.0f || s->tacet)
    {
        redde;
    }
    artes_praemii_textus(p, textus);
    harena_scriptura_linea(s, XXII, VERUM, RGB(CCLV, CCXX, CXX),
        textus);
    harena_scriptura_linea(s, XXXIII, VERUM, RGB(CCL, CCL, CCXL),
        monitum);
}
