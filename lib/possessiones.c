/* possessiones.c - vide possessiones.h */

#include "possessiones.h"
#include "chorda.h"
#include "constitutio.h"
#include "filum.h"
#include <stdio.h>
#include <string.h>

#define POSSESSOR        "possessiones"
#define FORMAE_TITULUS   "possessiones.formae"
#define FORMAE_MENSURA   LXIV
#define ARTES_TITULUS    "possessiones.artes"
#define EXPERIENTIAE_TITULUS "possessiones.experientia"
#define PERSONAE_TITULUS "possessiones.persona"
#define NOMINIS_TITULUS  "possessiones.titulus"
#define LOCI_TITULUS     "possessiones.locus"
#define LOCI_INSULAE_TITULUS "possessiones.locus_insulae"
#define LOCI_MENSURA     XCVI
#define TEMPORIS_TITULUS "possessiones.tempus"
#define ARCUS_TITULUS    "possessiones.arcus"
#define ICTUS_TITULUS    "possessiones.ictus"
#define GRADUS_TITULUS   "possessiones.gradus"
#define SIGNA_IAPONICA   "possessiones.signa_iaponica"
#define SIGNA_LATINA     "possessiones.signa_latina"
#define SIGNA_HEBRAICA   "possessiones.signa_hebraica"
#define SIGNA_GRAECA     "possessiones.signa_graeca"
#define SIGNA_CAMBRICA   "possessiones.signa_cambrica"
#define VERBA_IAPONICA   "possessiones.verba_iaponica"
#define VERBA_LATINA     "possessiones.verba_latina"
#define VERBA_HEBRAICA   "possessiones.verba_hebraica"
#define VERBA_GRAECA     "possessiones.verba_graeca"
#define VERBA_CAMBRICA   "possessiones.verba_cambrica"
#define STELARUM_TITULUS "possessiones.stelae"
#define CHARTAE_TITULUS  "possessiones.charta"
#define CHARTAE_INSULAE_TITULUS "possessiones.charta_insulae"
#define CIRCULORUM_TITULUS "possessiones.circuli"
#define ORNATUS_TITULUS  "possessiones.ornatus"
#define EXEMPLARIA_MAXIMA  CXXVIII
#define SCHEDA           LXIV
#define VIA_MENSURA      (LUDUS_SERVATUS_VIA_MAXIMA + XXXII)

#define VALOR_NUMERUS(titulus, descriptio) \
    { titulus, CONSTITUTIO_NUMERUS, "0", "0", NIHIL, NIHIL, NIHIL, \
      descriptio, NIHIL, I, VERUM }
#define VALOR_TEXTUS(titulus, maximum, descriptio) \
    { titulus, CONSTITUTIO_TEXTUS, "", NIHIL, maximum, NIHIL, NIHIL, \
      descriptio, NIHIL, I, VERUM }

/* additur solum, nec quidquam renominatur: plagulae hominum sunt */
hic_manens constans ConstitutioDeclaratio VALORES[] = {
    VALOR_NUMERUS("possessiones.nummi", "Acorns in the purse"),
    VALOR_NUMERUS("possessiones.crystalli", "Dash crystals"),
    VALOR_NUMERUS("possessiones.caligae", "High jump boots"),
    VALOR_NUMERUS("possessiones.pinnae", "Feathers"),
    VALOR_NUMERUS("possessiones.calcei", "Pairs of swift shoes"),
    VALOR_NUMERUS("possessiones.asseclae", "Pets"),
    VALOR_NUMERUS("possessiones.fauces", "Hungry holes"),
    VALOR_TEXTUS(FORMAE_TITULUS, "63", "What each pet has grown into"),
    VALOR_TEXTUS(ARTES_TITULUS, "255", "The skill tree"),
    VALOR_TEXTUS(PERSONAE_TITULUS, "47", "Which figure the player is"),
    VALOR_TEXTUS(NOMINIS_TITULUS, "31", "The player's name"),
    VALOR_TEXTUS(LOCI_TITULUS, "95", "Where the player last stood"),
    VALOR_TEXTUS(LOCI_INSULAE_TITULUS, "95",
        "Where the player last stood on the new island"),
    VALOR_TEXTUS(TEMPORIS_TITULUS, "95",
        "The player's hour, season and day"),
    VALOR_TEXTUS(ARCUS_TITULUS, "255", "The bow's skill tree"),
    VALOR_TEXTUS(ICTUS_TITULUS, "255", "The melee skill tree"),
    VALOR_TEXTUS(SIGNA_IAPONICA, "2048", "Japanese letters learned"),
    VALOR_TEXTUS(SIGNA_LATINA, "2048", "Latin letters learned"),
    VALOR_TEXTUS(SIGNA_HEBRAICA, "2048", "Hebrew letters learned"),
    VALOR_TEXTUS(SIGNA_GRAECA, "2048", "Greek letters learned"),
    VALOR_TEXTUS(SIGNA_CAMBRICA, "2048", "Welsh letters learned"),
    VALOR_TEXTUS(VERBA_IAPONICA, "4095", "Japanese words found"),
    VALOR_TEXTUS(VERBA_LATINA, "4095", "Latin words found"),
    VALOR_TEXTUS(VERBA_HEBRAICA, "4095", "Hebrew words found"),
    VALOR_TEXTUS(VERBA_GRAECA, "4095", "Greek words found"),
    VALOR_TEXTUS(VERBA_CAMBRICA, "4095", "Welsh words found"),
    VALOR_TEXTUS(STELARUM_TITULUS, "32767",
        "Which letter each carved stone in the world holds"),
    VALOR_TEXTUS(CHARTAE_TITULUS, "32767",
        "What the player has seen of the island"),
    VALOR_TEXTUS(CHARTAE_INSULAE_TITULUS, "32767",
        "What the player has seen of the new island"),
    VALOR_TEXTUS(CIRCULORUM_TITULUS, "47",
        "Best score in the surfing rings"),
    VALOR_NUMERUS(EXPERIENTIAE_TITULUS,
        "Experience collected towards the next level"),
    VALOR_NUMERUS(ORNATUS_TITULUS,
        "Whether the character's costume is changed, such as the hood"),
    VALOR_NUMERUS(GRADUS_TITULUS, "Which additions this save has seen")
};

nomen structura {
    constans character* titulus;
           PeculiumRes  res;
} ResServata;

/* cetera peculii statim consumuntur aut in formis sunt */
hic_manens constans ResServata RES[] = {
    { "possessiones.crystalli", PECULIUM_CRYSTALLUS },
    { "possessiones.caligae",   PECULIUM_CALIGAE },
    { "possessiones.pinnae",    PECULIUM_PINNA },
    { "possessiones.calcei",    PECULIUM_CALCEI },
    { "possessiones.asseclae",  PECULIUM_ASSECLA },
    { "possessiones.fauces",    PECULIUM_FAUCES }
};

/* ordine Lingua */
hic_manens constans character* constans SIGNA_TITULI[LINGUAE] = {
    SIGNA_IAPONICA, SIGNA_LATINA, SIGNA_HEBRAICA, SIGNA_GRAECA,
    SIGNA_CAMBRICA
};
hic_manens constans character* constans VERBA_TITULI[LINGUAE] = {
    VERBA_IAPONICA, VERBA_LATINA, VERBA_HEBRAICA, VERBA_GRAECA,
    VERBA_CAMBRICA
};

#define RERUM    ((i32)(magnitudo(RES) / magnitudo(RES[ZEPHYRUM])))

hic_manens constans LudusServatusForma FORMA = {
    POSSESSOR, I, NIHIL
};

structura PossessionesServatae {
    LudusServatus* s;
      Constitutio* tabula;
     Possessiones  ultimae;          /* ut in plagula sunt */
              s64  tempus;           /* scriptionis ultimae */
              b32  numquam_scripta;  /* creata, nihil commissum */
           chorda  artes_ignotae;    /* linea quae legi non potest,
                                      * verbatim; vacua: nulla */
           chorda arcus_ignotus;    /* item; etiam si artes ipsae
                                      * ignotae sunt */
                   chorda ictus_ignoti;     /* item, etiam si utraque */
                      s32 gradus;           /* plagulae */
    LudusExemplarConditio exemplar; /* ante aperturam */
};

vacuum
possessiones_incipere (
    Possessiones* p)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    peculium_incipere(&p->peculium, ZEPHYRUM);
    artes_incipere(&p->artes);
}

interior vacuum
_textum_ponere (
              character* meta,
                    i32  mensura,
     constans character* textus,
                    i32  longitudo)
{
    memset(meta, ZEPHYRUM, (size_t)mensura);
    memcpy(meta, textus, (size_t)(longitudo < mensura - I ? longitudo
        : mensura - I));
}

vacuum
possessiones_nominare (
           Possessiones* p,
     constans character* persona,
     constans character* titulus)
{
    si (persona)
    {
        _textum_ponere(p->persona, POSSESSIONES_PERSONA_MENSURA,
            persona, (i32)strlen(persona));
    }
    si (titulus)
    {
        _textum_ponere(p->titulus, POSSESSIONES_TITULUS_MENSURA,
            titulus, (i32)strlen(titulus));
    }
}


/* ==================================================
 * Formae bestiolarum: littera una cuique
 * ================================================== */

interior vacuum
_formas_scribere (
    constans Peculium* p,
            character  textus[FORMAE_MENSURA])
{
    i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        textus[k] = (character)('0' + (integer)p->formae[k]);
    }
    textus[ASSECLAE_MAXIMUS] = '\0';
}

/* forma ignota (plagula novior): simplex */
interior vacuum
_formas_legere (
    Peculium* p,
      chorda  textus)
{
    i32 k;

    per (k = ZEPHYRUM; k < ASSECLAE_MAXIMUS; k++)
    {
        i32 forma = k < textus.mensura && textus.datum[k] >= (i8)'0'
            ? (i32)textus.datum[k] - (i32)'0' : (i32)ASSECLA_SIMPLEX;

        p->formae[k] = forma < (i32)ASSECLAE_FORMAE
            ? (AsseclaForma)forma : ASSECLA_SIMPLEX;
    }
}

/* linea "I terrenum orbis x z gyrus [I]"; numerus ultimus
 * (oppidum) deesse potest, et aedificationes veteres eum neglegunt.
 * Vacua, laesa aut versionis
 * alterius: nullus, et lusor in loco initii incipit */
interior vacuum
_locum_legere (
    PossessionesLocus* locus,
               chorda  textus)
{
     character linea[LOCI_MENSURA];
       integer versio;
       integer n[V];
       integer oppidum = ZEPHYRUM;
       integer lecta;

    memset(locus, ZEPHYRUM, magnitudo(*locus));
    si (textus.mensura <= ZEPHYRUM || textus.mensura >= LOCI_MENSURA)
    {
        redde;
    }
    memcpy(linea, textus.datum, (size_t)textus.mensura);
    linea[textus.mensura] = '\0';
    lecta = sscanf(linea, "%d %d %d %d %d %d %d", &versio, &n[ZEPHYRUM],
        &n[I], &n[II], &n[III], &n[IV], &oppidum);
    si (lecta < VI || versio != I)
    {
        redde;
    }
    locus->notus     = I;
    locus->terrenum  = (s32)n[ZEPHYRUM];
    locus->orbis     = (s32)n[I];
    locus->x         = (s32)n[II];
    locus->z         = (s32)n[III];
    locus->gyrus     = (s32)n[IV];
    locus->oppidum   = lecta > VI && oppidum == I ? I : ZEPHYRUM;
}

interior vacuum
_locum_scribere (
    constans PossessionesLocus* locus,
                     character* linea)
{
    linea[ZEPHYRUM] = '\0';
    si (locus->notus)
    {
        sprintf(linea, "1 %d %d %d %d %d%s", (integer)locus->terrenum,
            (integer)locus->orbis, (integer)locus->x,
            (integer)locus->z, (integer)locus->gyrus,
            locus->oppidum ? " 1" : "");
    }
}

/* linea "I minuta anni dies"; vacua, laesa, extra fines aut versionis
 * alterius: nullum, et persona die initii incipit */
interior vacuum
_tempus_legere (
    PossessionesTempus* tempus,
                chorda  textus)
{
     character linea[LOCI_MENSURA];
       integer versio;
       integer n[III];

    memset(tempus, ZEPHYRUM, magnitudo(*tempus));
    si (textus.mensura <= ZEPHYRUM || textus.mensura >= LOCI_MENSURA)
    {
        redde;
    }
    memcpy(linea, textus.datum, (size_t)textus.mensura);
    linea[textus.mensura] = '\0';
    si (   sscanf(linea, "%d %d %d %d", &versio, &n[ZEPHYRUM], &n[I],
               &n[II]) != IV
        || versio      != I
        || n[ZEPHYRUM] < ZEPHYRUM
        || n[ZEPHYRUM] >= (integer)POSSESSIONES_DIEI_MINUTAE
        || n[I] < ZEPHYRUM || n[I] >= IV
        || n[II] < ZEPHYRUM
        || n[II] > (integer)POSSESSIONES_DIES_MAXIMI)
    {
        redde;
    }
    tempus->notus   = I;
    tempus->minuta  = (s32)n[ZEPHYRUM];
    tempus->anni    = (s32)n[I];
    tempus->dies    = (s32)n[II];
}

interior vacuum
_tempus_scribere (
    constans PossessionesTempus* tempus,
                      character* linea)
{
    linea[ZEPHYRUM] = '\0';
    si (tempus->notus)
    {
        sprintf(linea, "1 %d %d %d", (integer)tempus->minuta,
            (integer)tempus->anni, (integer)tempus->dies);
    }
}


/* ==================================================
 * Legere
 * ================================================== */

interior s32
_numerus (
    constans PossessionesServatae* s,
               constans character* titulus)
{
    redde (s32)constitutio_numerus(s->tabula, constitutio_ansa(
        s->tabula, titulus, CONSTITUTIO_NUMERUS, NIHIL));
}

interior chorda
_textus (
    constans PossessionesServatae* s,
               constans character* titulus)
{
    redde constitutio_textus(s->tabula, constitutio_ansa(s->tabula,
        titulus, CONSTITUTIO_TEXTUS, NIHIL));
}

/* textus vacuus: artes primae. FALSUM: textus est sed legi non
 * potest (laesus aut novior); artes primae manent */
nomen b32 (*LineaeLector)(
                 Artes* a,
    constans character* linea);

interior b32
_artes_legere (
           Artes* a,
          chorda  textus,
    LineaeLector  legere)
{
    character linea[ARTES_LINEA_MAXIMA];

    si (textus.mensura <= ZEPHYRUM)
    {
        redde VERUM;
    }
    si (textus.mensura >= (i32)ARTES_LINEA_MAXIMA)
    {
        redde FALSUM;
    }
    memcpy(linea, textus.datum, (size_t)textus.mensura);
    linea[textus.mensura] = '\0';
    redde legere(a, linea);
}

interior vacuum
_legere (
    PossessionesServatae* s,
            Possessiones* p,
                 Piscina* piscina)
{
    Peculium* c = &p->peculium;
      chorda  artes;
      chorda  t;
      chorda  arcus;
      chorda  ictus;
         i32  k;

    possessiones_incipere(p);
    peculium_nummos_addere(c, _numerus(s, "possessiones.nummi"));
    per (k = ZEPHYRUM; k < RERUM; k++)
    {
        c->res[RES[k].res] = _numerus(s, RES[k].titulus);
    }
    si (c->res[PECULIUM_ASSECLA] > (s32)ASSECLAE_MAXIMUS)
    {
        c->res[PECULIUM_ASSECLA] = (s32)ASSECLAE_MAXIMUS;
    }
    _formas_legere(c, _textus(s, FORMAE_TITULUS));
    t = _textus(s, PERSONAE_TITULUS);
    _textum_ponere(p->persona, POSSESSIONES_PERSONA_MENSURA,
        (constans character*)t.datum, t.mensura);
    t = _textus(s, NOMINIS_TITULUS);
    _textum_ponere(p->titulus, POSSESSIONES_TITULUS_MENSURA,
        (constans character*)t.datum, t.mensura);
    _locum_legere(&p->locus, _textus(s, LOCI_TITULUS));
    _locum_legere(&p->locus_insulae, _textus(s,
        LOCI_INSULAE_TITULUS));
    _tempus_legere(&p->tempus, _textus(s, TEMPORIS_TITULUS));
    per (k = ZEPHYRUM; k < (i32)LINGUAE; k++)
    {
        eruditio_signa_legere(&p->eruditio, (Lingua)k, _textus(s,
            SIGNA_TITULI[k]));
        eruditio_verba_legere(&p->eruditio, (Lingua)k, _textus(s,
            VERBA_TITULI[k]));
    }
    stelae_notas_legere(&p->stelae, _textus(s, STELARUM_TITULUS));
    (vacuum)charta_memoriam_legere(&p->charta, _textus(s,
        CHARTAE_TITULUS));
    (vacuum)charta_memoriam_legere(&p->charta_insulae, _textus(s,
        CHARTAE_INSULAE_TITULUS));
    (vacuum)circuli_notam_legere(&p->circuli, _textus(s,
        CIRCULORUM_TITULUS));
    p->ornatus = _numerus(s, ORNATUS_TITULUS) != ZEPHYRUM ? I
        : ZEPHYRUM;
    artes      = _textus(s, ARTES_TITULUS);
    arcus      = _textus(s, ARCUS_TITULUS);
    ictus      = _textus(s, ICTUS_TITULUS);
    s->gradus  = _numerus(s, GRADUS_TITULUS);
    si (!_artes_legere(&p->artes, artes, artes_legere))
    {
        s->artes_ignotae = chorda_transcribere(artes, piscina);
    }
    /* sine artibus puncta desunt: arbor arcus decideretur */
    si (   possessiones_artes_ignotae(s)
        || !_artes_legere(&p->artes, arcus, artes_arcum_legere))
    {
        s->arcus_ignotus = chorda_transcribere(arcus, piscina);
    }
    si (   possessiones_artes_ignotae(s)
        || !_artes_legere(&p->artes, ictus, artes_ictus_legere))
    {
        s->ictus_ignoti = chorda_transcribere(ictus, piscina);
    }
    /* post artes: linea earum omnia ab initio ponit */
    p->artes.experientia = _numerus(s, EXPERIENTIAE_TITULUS);
    si (p->artes.experientia < ZEPHYRUM)
    {
        p->artes.experientia = ZEPHYRUM;
    }
}

/* plagulam CLAUSAM transcribere et octetis conferre */
interior b32
_plagulam_copiare (
    constans character* fons,
    constans character* meta,
               Piscina* piscina)
{
    character comes[VIA_MENSURA];
       chorda a;
       chorda b;

    sprintf(comes, "%s-wal", fons);
    si (filum_existit(comes) || !filum_copiare(fons, meta))
    {
        redde FALSUM;
    }
    a = filum_legere_totum(fons, piscina);
    b = filum_legere_totum(meta, piscina);
    redde a.mensura > ZEPHYRUM && chorda_aequalis(a, b);
}

/* exemplar plagulae CLAUSAE, semel per lineam ignotam quamque */
interior b32
_exemplar_condere (
    constans character* via,
                chorda  linea,
               Piscina* piscina)
{
    character exemplar[VIA_MENSURA];
    character meta[VIA_MENSURA];
          i32 signum = 5381u;
          i32 k;

    per (k = ZEPHYRUM; k < linea.mensura; k++)
    {
        signum = (signum * 33u) ^ (i32)(insignatus character)
            linea.datum[k];
    }
    sprintf(exemplar, "%s.artes-%08x", via, (insignatus integer)signum);
    si (filum_existit(exemplar))
    {
        redde VERUM;
    }
    sprintf(meta, "%s.artes-fit", via);
    redde _plagulam_copiare(via, meta, piscina)
        && filum_movere(meta, exemplar);
}

/* exemplar plagulae CLAUSAE antequam aedificatio nova quicquam in ea
 * scribit: "VIA.ante-N". Idem exemplar bis non fit */
interior b32
_exemplar_ante_condere (
    constans character* via,
               Piscina* piscina)
{
    character exemplar[VIA_MENSURA];
    character meta[VIA_MENSURA];
       chorda nunc = filum_legere_totum(via, piscina);
          i32 k;

    per (k = I; k <= EXEMPLARIA_MAXIMA; k++)
    {
        sprintf(exemplar, "%s.ante-%u", via, (insignatus integer)k);
        si (!filum_existit(exemplar))
        {
            sprintf(meta, "%s.ante-fit", via);
            redde _plagulam_copiare(via, meta, piscina)
                && filum_movere(meta, exemplar);
        }
        si (   nunc.mensura > ZEPHYRUM
            && chorda_aequalis(nunc, filum_legere_totum(exemplar,
                piscina)))
        {
            redde VERUM;
        }
    }
    redde FALSUM;
}

interior PossessionesServatae*
_aperire (
    constans character* via,
               Piscina* piscina,
          Possessiones* p,
   LudusServatusStatus* status)
{
    PossessionesServatae* s;
    LudusServatusNotitia  notitia;

    possessiones_incipere(p);
    *status  = LUDUS_SERVATUS_INACCESSUS;
    s        = (PossessionesServatae*)piscina_allocare_ordinatum(
        piscina, magnitudo(*s), VIII);
    si (!s)
    {
        redde NIHIL;
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->tabula = constitutio_creare(piscina);
    si (   !s->tabula
        || !constitutio_modulum_instituere(s->tabula, POSSESSOR, I,
               NIHIL)
        || !constitutio_valores_declarare(s->tabula, POSSESSOR, VALORES,
               (i32)(magnitudo(VALORES) / magnitudo(VALORES[ZEPHYRUM])),
               NIHIL))
    {
        redde NIHIL;
    }
    memset(&notitia, ZEPHYRUM, magnitudo(notitia));
    s->s = ludus_servatus_aperire(via, &FORMA, s->tabula, piscina,
        &notitia);
    *status = notitia.status;
    si (!s->s)
    {
        constitutio_destruere(s->tabula);
        redde NIHIL;
    }
    s->tempus          = notitia.index.tempus;
    s->numquam_scripta = notitia.status == LUDUS_SERVATUS_VACUUS
        || (   notitia.index.tempus == ZEPHYRUM
            && notitia.index.summa.mensura == ZEPHYRUM);
    _legere(s, p, piscina);
    /* post 'ultimae': puncta reddita scribenda sunt */
    s->ultimae = *p;
    (vacuum)artes_conciliare(&p->artes);
    redde s;
}

LudusExemplarConditio
possessiones_exemplar_conditio (
    constans PossessionesServatae* s)
{
    redde s ? s->exemplar : LUDUS_EXEMPLAR_SUPERVACUUM;
}

PossessionesServatae*
possessiones_aperire (
    constans character* via,
               Piscina* piscina,
          Possessiones* p,
   LudusServatusStatus* status)
{
    /* antequam quicquam in plagulam scribi potest */
    LudusExemplarConditio exemplar = ludus_exemplar_condere(via,
        &FORMA);
    PossessionesServatae* s = _aperire(via, piscina, p, status);
                     b32  ignotae;
                     b32  vetus;

    si (!s)
    {
        redde NIHIL;
    }
    s->exemplar  = exemplar;
    ignotae      = possessiones_artes_ignotae(s);
    vetus        = !s->numquam_scripta
        && s->gradus < (s32)POSSESSIONES_GRADUS;
    si (!ignotae && !vetus)
    {
        redde s;
    }
    /* clauditur ut exemplar integrum sit, deinde iterum aperitur */
    possessiones_claudere(s);
    si (   (ignotae && !_exemplar_condere(via,
            s->artes_ignotae.mensura > ZEPHYRUM ? s->artes_ignotae
            : (s->arcus_ignotus.mensura > ZEPHYRUM ? s->arcus_ignotus
            : s->ictus_ignoti), piscina))
        || (vetus && !_exemplar_ante_condere(via, piscina)))
    {
        possessiones_incipere(p);
        *status = LUDUS_SERVATUS_INACCESSUS;
        redde NIHIL;
    }
    s = _aperire(via, piscina, p, status);
    si (s)
    {
        s->exemplar = exemplar;
    }
    redde s;
}

vacuum
possessiones_inspicere (
        constans character* via,
    PossessionesConspectus* conspectus)
{
                 Piscina* scheda;
    PossessionesServatae* s;

    memset(conspectus, ZEPHYRUM, magnitudo(*conspectus));
    possessiones_incipere(&conspectus->p);
    conspectus->status = LUDUS_SERVATUS_VACUUS;
    si (!filum_existit(via))
    {
        redde;
    }
    conspectus->status = LUDUS_SERVATUS_INACCESSUS;
    scheda = piscina_generare_dynamicum("possessiones_inspicere",
        SCHEDA * M);
    si (!scheda)
    {
        redde;
    }
    s = _aperire(via, scheda, &conspectus->p, &conspectus->status);
    si (s)
    {
        conspectus->status = s->numquam_scripta ? LUDUS_SERVATUS_VACUUS
            : LUDUS_SERVATUS_BONUS;
        conspectus->tempus = s->tempus;
        possessiones_claudere(s);
    }
    piscina_destruere(scheda);
}

vacuum
possessiones_exemplar_quaerere (
      constans character* via,
    PossessionesExemplar* exemplar)
{
    Piscina* scheda = piscina_generare_dynamicum(
        "possessiones_exemplar", SCHEDA * M);
    LudusExemplar e;

    memset(exemplar, ZEPHYRUM, magnitudo(*exemplar));
    exemplar->inventio = LUDUS_EXEMPLAR_IMPEDITUM;
    si (!scheda)
    {
        redde;
    }
    exemplar->inventio = ludus_exemplar_quaerere(via, &FORMA, scheda,
        &e);
    si (exemplar->inventio == LUDUS_EXEMPLAR_INVENTUM)
    {
        /* in copia legitur: iuxta exemplar ipsum nihil creatur */
        constans character* copia = ludus_exemplar_probandum_facere(
            via, e.via, scheda);

        exemplar->inventio = LUDUS_EXEMPLAR_IMPEDITUM;
        si (copia && strlen(e.via) < magnitudo(exemplar->via))
        {
            strcpy(exemplar->via, e.via);
            possessiones_inspicere(copia, &exemplar->visum);
            exemplar->inventio = exemplar->visum.status
                == LUDUS_SERVATUS_BONUS ? LUDUS_EXEMPLAR_INVENTUM
                : LUDUS_EXEMPLAR_NULLUM;
        }
        ludus_exemplar_probandum_delere(via, scheda);
    }
    piscina_destruere(scheda);
}

LudusRestitutio
possessiones_restituere (
               constans character* via,
    constans PossessionesExemplar* exemplar)
{
            Piscina* scheda = piscina_generare_dynamicum(
                "possessiones_restituere", SCHEDA * M);
    LudusRestitutio exitus = LUDUS_RESTITUTIO_FRACTA;

    si (scheda && exemplar->inventio == LUDUS_EXEMPLAR_INVENTUM)
    {
        exitus = ludus_exemplar_restituere(via, exemplar->via, &FORMA,
            scheda, NIHIL);
    }
    si (scheda)
    {
        piscina_destruere(scheda);
    }
    redde exitus;
}

b32
possessiones_artes_ignotae (
    constans PossessionesServatae* s)
{
    redde s && (s->artes_ignotae.mensura > ZEPHYRUM
        || s->arcus_ignotus.mensura > ZEPHYRUM
        || s->ictus_ignoti.mensura > ZEPHYRUM);
}

vacuum
possessiones_claudere (
    PossessionesServatae* s)
{
    si (!s)
    {
        redde;
    }
    ludus_servatus_claudere(s->s);
    constitutio_destruere(s->tabula);
}


/* ==================================================
 * Scribere
 * ================================================== */

interior chorda
_ch (
    constans character* literae)
{
    chorda c;

    c.datum    = (i8*)(memoriae_index)literae;
    c.mensura  = (i32)strlen(literae);
    redde c;
}

b32
possessiones_servare (
     PossessionesServatae* s,
    constans Possessiones* p,
                      s64  tempus)
{
      constans Peculium* c = &p->peculium;
     LudusServatusIndex  index;
                Piscina* scheda;
        ConstitutioGrex* grex;
              character  formae[FORMAE_MENSURA];
              character  artes[ARTES_LINEA_MAXIMA];
              character  arcus[ARTES_LINEA_MAXIMA];
              character  ictus[ARTES_LINEA_MAXIMA];
              character  locus[LOCI_MENSURA];
              character  locus_insulae[LOCI_MENSURA];
              character  signa[LINGUAE][ERUDITIO_LITTERAE];
              character* stelae;
              character* chartae[II];
              character  hora[LOCI_MENSURA];
              character  circuli[CIRCULI_NOTAE_LITTERAE];
              character  summa[CXXVIII];
                    b32  factum;
                    i32  k;

    si (!s || memcmp(p, &s->ultimae, magnitudo(*p)) == ZEPHYRUM)
    {
        redde VERUM;
    }
    scheda = piscina_generare_dynamicum("possessiones", SCHEDA * M);
    si (!scheda)
    {
        redde FALSUM;
    }
    stelae = (character*)piscina_allocare(scheda,
        STELAE_NOTAE_LITTERAE);
    per (k = ZEPHYRUM; k < II; k++)
    {
        chartae[k] = (character*)piscina_allocare(scheda,
            CHARTA_MEMORIAE_LITTERAE);
    }
    si (!stelae || !chartae[ZEPHYRUM] || !chartae[I])
    {
        piscina_destruere(scheda);
        redde FALSUM;
    }
    grex = ludus_servatus_gregem_incipere(s->s, "", tempus, scheda);
    constitutio_grex_ponere(grex, "possessiones.nummi",
        constitutio_valor_numerus(c->nummi));
    per (k = ZEPHYRUM; k < RERUM; k++)
    {
        constitutio_grex_ponere(grex, RES[k].titulus,
            constitutio_valor_numerus(c->res[RES[k].res]));
    }
    _formas_scribere(c, formae);
    constitutio_grex_ponere(grex, FORMAE_TITULUS,
        constitutio_valor_crudus(_ch(formae)));
    artes_scribere(&p->artes, artes);
    constitutio_grex_ponere(grex, ARTES_TITULUS,
        constitutio_valor_crudus(s->artes_ignotae.mensura > ZEPHYRUM
            ? s->artes_ignotae : _ch(artes)));
    constitutio_grex_ponere(grex, PERSONAE_TITULUS,
        constitutio_valor_crudus(_ch(p->persona)));
    constitutio_grex_ponere(grex, NOMINIS_TITULUS,
        constitutio_valor_crudus(_ch(p->titulus)));
    _locum_scribere(&p->locus, locus);
    constitutio_grex_ponere(grex, LOCI_TITULUS,
        constitutio_valor_crudus(_ch(locus)));
    _locum_scribere(&p->locus_insulae, locus_insulae);
    constitutio_grex_ponere(grex, LOCI_INSULAE_TITULUS,
        constitutio_valor_crudus(_ch(locus_insulae)));
    _tempus_scribere(&p->tempus, hora);
    constitutio_grex_ponere(grex, TEMPORIS_TITULUS,
        constitutio_valor_crudus(_ch(hora)));
    /* grex textus tenet donec committitur: linguae cuique suus */
    per (k = ZEPHYRUM; k < (i32)LINGUAE; k++)
    {
        eruditio_signa_scribere(&p->eruditio, (Lingua)k, signa[k]);
        constitutio_grex_ponere(grex, SIGNA_TITULI[k],
            constitutio_valor_crudus(_ch(signa[k])));
        constitutio_grex_ponere(grex, VERBA_TITULI[k],
            constitutio_valor_crudus(_ch(p->eruditio.linguae[k]
                .verba)));
    }
    stelae_notas_scribere(&p->stelae, stelae);
    constitutio_grex_ponere(grex, STELARUM_TITULUS,
        constitutio_valor_crudus(_ch(stelae)));
    charta_memoriam_scribere(&p->charta, chartae[ZEPHYRUM]);
    constitutio_grex_ponere(grex, CHARTAE_TITULUS,
        constitutio_valor_crudus(_ch(chartae[ZEPHYRUM])));
    charta_memoriam_scribere(&p->charta_insulae, chartae[I]);
    constitutio_grex_ponere(grex, CHARTAE_INSULAE_TITULUS,
        constitutio_valor_crudus(_ch(chartae[I])));
    circuli_notam_scribere(&p->circuli, circuli);
    constitutio_grex_ponere(grex, CIRCULORUM_TITULUS,
        constitutio_valor_crudus(_ch(circuli)));
    constitutio_grex_ponere(grex, ORNATUS_TITULUS,
        constitutio_valor_numerus(p->ornatus));
    si (!possessiones_artes_ignotae(s))
    {
        artes_arcum_scribere(&p->artes, arcus);
        constitutio_grex_ponere(grex, ARCUS_TITULUS,
            constitutio_valor_crudus(_ch(arcus)));
        artes_ictus_scribere(&p->artes, ictus);
        constitutio_grex_ponere(grex, ICTUS_TITULUS,
            constitutio_valor_crudus(_ch(ictus)));
        constitutio_grex_ponere(grex, EXPERIENTIAE_TITULUS,
            constitutio_valor_numerus(p->artes.experientia));
    }
    constitutio_grex_ponere(grex, GRADUS_TITULUS,
        constitutio_valor_numerus(s->gradus > (s32)POSSESSIONES_GRADUS
            ? s->gradus : (s32)POSSESSIONES_GRADUS));
    sprintf(summa, "%d %s, %d pets", (integer)c->nummi,
        peculium_nummi_titulus(c->nummi),
        (integer)c->res[PECULIUM_ASSECLA]);
    memset(&index, ZEPHYRUM, magnitudo(index));
    index.summa = _ch(summa);
    index.tempus = tempus;
    factum = ludus_servatus_committere(s->s, grex, &index, NIHIL);
    si (factum)
    {
        s->ultimae = *p;
    }
    piscina_destruere(scheda);
    redde factum;
}


/* ==================================================
 * Transferre
 * ================================================== */

/* data in viam transitus scribere et relegere: VERUM solum si plagula
 * clausa eadem reddit. Reliquiae laesae cursus prioris seponuntur */
interior b32
_transitum_facere (
        constans character* via,
     constans Possessiones* data,
                   Piscina* piscina,
                       s64  tempus,
       LudusServatusStatus* status)
{
    PossessionesServatae* s;
            Possessiones  lecta;
                     b32  factum;

    s = _aperire(via, piscina, &lecta, status);
    si (!s && *status != LUDUS_SERVATUS_OCCUPATUS)
    {
        si (!ludus_servatus_seponere(via, piscina, NIHIL))
        {
            redde FALSUM;
        }
        s = _aperire(via, piscina, &lecta, status);
    }
    si (!s)
    {
        redde FALSUM;
    }
    *status  = LUDUS_SERVATUS_INACCESSUS;
    factum   = possessiones_servare(s, data, tempus);
    possessiones_claudere(s);
    si (!factum)
    {
        redde FALSUM;
    }
    s = _aperire(via, piscina, &lecta, status);
    si (!s)
    {
        redde FALSUM;
    }
    possessiones_claudere(s);
    *status = LUDUS_SERVATUS_INACCESSUS;
    redde memcmp(data, &lecta, magnitudo(*data)) == ZEPHYRUM;
}

/* plagula quae est, sed in qua nihil umquam commissum est. Laesa aut
 * tenta: FALSUM, manet ut est */
interior b32
_numquam_scripta (
    constans character* via,
               Piscina* piscina)
{
    PossessionesServatae* s;
            Possessiones  p;
     LudusServatusStatus  status;

    s = _aperire(via, piscina, &p, &status);
    si (!s)
    {
        redde FALSUM;
    }
    possessiones_claudere(s);
    redde s->numquam_scripta;
}

PossessionesTranslatio
possessiones_transferre (
    constans character* vetus,
    constans character* nova,
               Piscina* piscina,
                   s64  tempus,
   LudusServatusStatus* status)
{
    PossessionesServatae* s;
            Possessiones  data;
     LudusServatusStatus  causa;
               character  transitus[VIA_MENSURA];
               character  comes[VIA_MENSURA];
                     b32  nova_est;

    si (!status)
    {
        status = &causa;
    }
    *status   = LUDUS_SERVATUS_VACUUS;
    nova_est  = filum_existit(nova);
    si (   !filum_existit(vetus)
        || (nova_est && !_numquam_scripta(nova, piscina)))
    {
        redde POSSESSIONES_NIHIL_TRANSFERENDUM;
    }
    *status = LUDUS_SERVATUS_INACCESSUS;
    si (strlen(nova) > LUDUS_SERVATUS_VIA_MAXIMA - XXXII)
    {
        redde POSSESSIONES_TRANSLATIO_FRACTA;
    }
    s = _aperire(vetus, piscina, &data, status);
    si (!s)
    {
        redde POSSESSIONES_TRANSLATIO_FRACTA;
    }
    possessiones_claudere(s);
    si (s->numquam_scripta)
    {
        *status = LUDUS_SERVATUS_VACUUS;
        redde POSSESSIONES_NIHIL_TRANSFERENDUM;
    }
    /* linea artium ignota: plagula tota ut est transcribitur */
    sprintf(transitus, "%s.transitus", nova);
    sprintf(comes, "%s-wal", transitus);
    si (possessiones_artes_ignotae(s))
    {
        si (   !ludus_servatus_seponere(transitus, piscina, NIHIL)
            || !_plagulam_copiare(vetus, transitus, piscina))
        {
            redde POSSESSIONES_TRANSLATIO_FRACTA;
        }
    }
    alioquin si (!_transitum_facere(transitus, &data, piscina, tempus,
                 status))
    {
        redde POSSESSIONES_TRANSLATIO_FRACTA;
    }
    *status = LUDUS_SERVATUS_INACCESSUS;
    si (   filum_existit(comes)
        || (nova_est && !ludus_servatus_seponere(nova, piscina, NIHIL))
        || filum_existit(nova)
        || !filum_movere(transitus, nova))
    {
        redde POSSESSIONES_TRANSLATIO_FRACTA;
    }
    *status = LUDUS_SERVATUS_BONUS;
    redde POSSESSIONES_TRANSLATAE;
}
