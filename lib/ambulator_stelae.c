/* ambulator_stelae.c - vide ambulator_stelae.h */

#include "ambulator_stelae.h"
#include "chorda.h"
#include "constitutio_mores.h"
#include "ductus.h"
#include "lapis_facies.h"
#include "lapis_statua.h"
#include "statua_structor.h"
#include "stereometria.h"
#include <math.h>
#include <stddef.h>
#include <stdio.h>
#include <string.h>

#define PI                3.14159265f
#define VIDENTUR          170.0f     /* saxum inter opera */
#define FACIES_LONGE      75.0f
#define FACIES_ANTE       110.0f     /* tum paratur */
#define SIGNUM_LUCET_AB   6.0f       /* propius sulci ipsi sufficiunt */
#define SIGNI_LIMEN       58u        /* tractus fere duplo latiores */
#define SIGNI_ANTE        0.02f      /* a facie */
#define VOX_LONGE         9.0f
#define TANGITUR          3.0f       /* a medio saxi */
#define A_TERGO           (-0.5f)    /* z: post faciem non tangitur */
#define PARVAE_LATUS      256u
#define TEGULAE_PER_QUADRUM  VIII
#define SEMEN_FACIEI      XI
#define OCULI_CAMPUS      40.0f
#define PARS_FACIEI       0.80f
#define PERSONA_IUXTA     1.52f      /* a medio lapidis */
#define PERSONA_EXTRA     0.95f      /* a margine imaginis */
#define ACCESSUS          0.45f      /* hic tractus evolant */
#define LUDITUR_AB        0.80f      /* prope: manus valet */
#define MUNDUS_REDIT      0.30f
#define FINIS_MORA        5.0f       /* deinde sponte recedit */
#define FINIS_PRIMUS      1.2f       /* citius bulla non finit */
#define PASSUS_MAXIMUS    0.1f
#define AUTOMATI_MORA     1.5f

nomen enumeratio {
    ACTIO_AGE = ZEPHYRUM,
    ACTIO_ITERUM,
    ACTIO_REDI,
    ACTIO_SURSUM,
    ACTIO_DEORSUM,
    ACTIO_SINISTRORSUM,
    ACTIO_DEXTRORSUM,
    ACTIONES
} Actio;

/* eaedem ac in horto */
hic_manens constans Ligamen LIGAMINA[] = {
    { ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { ACTIO_AGE, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { ACTIO_AGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { ACTIO_ITERUM, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { ACTIO_REDI, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { ACTIO_REDI, LIGAMEN_RUNA, 'b' },
    { ACTIO_REDI, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { ACTIO_SURSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_SURSUM },
    { ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { ACTIO_DEORSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEORSUM },
    { ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
        MODERAMEN_BULLA_CRUX_SINISTRA },
    { ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { ACTIO_DEXTRORSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_DEXTRA }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

hic_manens constans ConstitutioMos MORES[] = {
    { "stelae.pars", CONSTITUTIO_FRACTUS,
      offsetof(StelaeMores, pars),
      "0", "1", "0.05",
      "How many squares of 256 m hold a carved stone" },
    { "stelae.castra", CONSTITUTIO_FRACTUS,
      offsetof(StelaeMores, castra),
      "0", "1", "0.05",
      "How many merchant camps have a carved stone beside them" },
    { "stelae.pampini", CONSTITUTIO_FRACTUS,
      offsetof(StelaeMores, pampini),
      "0", "1", "0.05",
      "How many characters have vines carved around them (stones "
      "already seen keep their look)" }
};

b32
ambulator_stelae_constitutio_instituere (
         Constitutio* tabula,
         StelaeMores* mores,
    ConstitutioCausa* causa)
{
    redde constitutio_mores_instituere(tabula, "stelae", I, MORES,
        (i32)(magnitudo(MORES) / magnitudo(MORES[ZEPHYRUM])), mores,
        causa);
}

interior StereometriaVector
_v (
    f32 x,
    f32 y,
    f32 z)
{
    redde stereometria_vector(x, y, z);
}

interior f32
_lenis (
    f32 t)
{
    t = t < 0.0f ? 0.0f : t > 1.0f ? 1.0f : t;
    redde t * t * (3.0f - 2.0f * t);
}

interior vacuum
_colorem (
    f32* c,
    f32  r,
    f32  g,
    f32  b,
    f32  a)
{
    c[ZEPHYRUM]  = r;
    c[I]         = g;
    c[II]        = b;
    c[III]       = a;
}


/* ==================================================
 * Vita
 * ================================================== */

b32
ambulator_stelas_incipere (
    AmbulatorStelae* a,
            Piscina* piscina,
                s32  terrenum,
                s32  orbis)
{
    StatuaStructor* s;
               s32  m;
               i32  k;

    memset(a, ZEPHYRUM, magnitudo(*a));
    a->piscina       = piscina;
    a->terrenum      = terrenum;
    a->orbis         = orbis;
    a->ad_lapidem    = AMBULATOR_STELAE_MAXIMAE;
    a->fabricanda    = KANA_SIGNA;
    a->signum_vocis  = KANA_SIGNA;
    stelarum_indicem_incipere(&a->index, (i64)terrenum);
    per (k = ZEPHYRUM; k < AMBULATOR_STELAE_SAXA; k++)
    {
        si (!lapis_saxum_struere(piscina, k * V + III, &a->saxa[k]))
        {
            redde FALSUM;
        }
        a->sphaerae[k] = statua_sphaerae_partium(a->saxa[k].statua,
            piscina);
    }
    s = statua_structor_creare(piscina);
    si (!s)
    {
        redde FALSUM;
    }
    m = statua_structor_materia(s, 128.0f, 128.0f, 128.0f, FALSUM);
    statua_structor_capsa(s, m, _v(0.0f, -0.6f, 0.0f), _v(1.7f, 2.6f,
        0.8f));
    a->solidum  = statua_structor_finire(s);
    a->valet    = a->solidum != NIHIL;
    redde a->valet;
}

/* facies lapidis currentis in imaginem parvam */
interior vacuum
_parvam_struere (
          AmbulatorStelae* a,
    AmbulatorStelaeFacies* f)
{
    i32 mutatae[II];

    si (f->parata)
    {
        redde;
    }
    f->parata          = VERUM;
    f->imago.latitudo  = PARVAE_LATUS;
    f->imago.altitudo  = PARVAE_LATUS;
    f->imago.pixela    = (i8*)piscina_allocare_ordinatum(a->piscina,
        PARVAE_LATUS * PARVAE_LATUS * IV, VIII);
    si (!f->imago.pixela)
    {
        redde;
    }
    (vacuum)lapis_faciem_renovare(a->lapis.facies, LAPIS_TEGULARUM,
        mutatae);
    lapis_faciem_minuere(a->lapis.facies, PARVAE_LATUS,
        f->imago.pixela);
    (vacuum)lapis_faciem_parvam_struere(a->piscina, &f->imago,
        &f->forma);
    si (f == &a->muscus)
    {
        redde;
    }
    f->signum.latitudo = LAPIS_LUCIS_LATUS;
    f->signum.altitudo = LAPIS_LUCIS_LATUS;
    f->signum.pixela    = (i8*)piscina_allocare_ordinatum(a->piscina,
        LAPIS_LUCIS_LATUS * LAPIS_LUCIS_LATUS * IV, VIII);
    si (!f->signum.pixela)
    {
        redde;
    }
    lapis_faciei_signum_lucens(a->lapis.facies, SIGNI_LIMEN,
        f->signum.pixela);
    (vacuum)lapis_signum_lucens_struere(a->piscina, &f->signum,
        &f->lucens);
}

b32
ambulator_stelas_machinae_ligare (
        AmbulatorStelae* a,
                Pictrix* pictrix,
          StatuaPictrix* sp,
     constans character* fons,
           SonusAmbiens* sonus)
{
    b32 bona;

    si (!a->valet || (pictrix && !sp))
    {
        redde FALSUM;
    }
    a->sp       = sp;
    a->pictrix  = pictrix;
    a->quadri   = piscina_generare_dynamicum("stelae.quadri", CCLVI
        * M);
    bona = a->quadri != NIHIL
        && ligamina_initiare(&a->ligamina, LIGAMINA, LIGAMINUM,
            ACTIONES)
        && tituli_schirmi_initiare(&a->tituli, a->piscina, a->quadri,
            fons)
        && lapis_scaenam_creare(&a->lapis, a->piscina, a->quadri,
            SEMEN_FACIEI);
    si (bona && pictrix)
    {
        bona = imagines_schirmi_initiare(&a->imagines, pictrix);
        tituli_schirmi_ligare(&a->tituli, &a->imagines);
        bona = bona && lapis_scaenam_ligare(&a->lapis, &a->imagines,
            &a->tituli);
    }
    bona = bona && lapis_ludum_incipere(&a->lapis.ludus,
        a->lapis.facies, 0x3059);
    /* vites deficere licet: lapides sine eis stant */
    si (bona)
    {
        (vacuum)lapis_pampinum_ligare(&a->pampinus, a->lapis.facies);
    }
    a->pingitur = bona;
    si (!bona)
    {
        ambulator_stelas_solvere(a);
        redde FALSUM;
    }
    _parvam_struere(a, &a->muscus);
    lapis_scaenae_sonos_parare(&a->lapis, sonus);
    redde VERUM;
}

vacuum
ambulator_stelas_solvere (
    AmbulatorStelae* a)
{
    si (!a->quadri)
    {
        redde;
    }
    lapis_pampinum_solvere(&a->pampinus);
    lapis_scaenam_solvere(&a->lapis);
    si (a->imagines.pictrix)
    {
        titulum_schirmi_solvere(&a->tituli, &a->vox);
        titulum_schirmi_solvere(&a->tituli, &a->verbum);
        titulum_schirmi_solvere(&a->tituli, &a->anglice);
        titulum_schirmi_solvere(&a->tituli, &a->monitum);
        titulum_schirmi_solvere(&a->tituli, &a->claves);
        imagines_schirmi_solvere(&a->imagines);
    }
    tituli_schirmi_destruere(&a->tituli);
    piscina_destruere(a->quadri);
    a->quadri    = NIHIL;
    a->pingitur  = FALSUM;
}

b32
ambulator_stelas_restituere (
    AmbulatorStelae* a)
{
    si (!a->pingitur || !a->imagines.pictrix)
    {
        redde VERUM;
    }
    titulum_schirmi_oblivisci(&a->vox);
    titulum_schirmi_oblivisci(&a->verbum);
    titulum_schirmi_oblivisci(&a->anglice);
    titulum_schirmi_oblivisci(&a->monitum);
    titulum_schirmi_oblivisci(&a->claves);
    a->pingitur = imagines_schirmi_restituere(&a->imagines)
        && lapis_scaenam_restituere(&a->lapis);
    redde a->pingitur;
}


/* ==================================================
 * Loca
 * ================================================== */

interior StelaeId
_id (
    constans AmbulatorStelae* a,
              constans Stela* s)
{
    StelaeId id;

    id.terrenum   = a->terrenum;
    id.orbis      = a->orbis;
    id.cella_x    = s->cella_x;
    id.cella_z    = s->cella_z;
    id.castrorum  = s->castrorum ? I : ZEPHYRUM;
    redde id;
}

/* lapides in conspectu; VERUM si copia alia est */
interior b32
_colligere (
    AmbulatorStelae* a,
                f32  x,
                f32  z)
{
    i32 prior   = a->numerus;
    b32 mutata  = FALSUM;
    i32 k;
    i32 j;

    a->numerus = ZEPHYRUM;
    per (k = ZEPHYRUM; k < STELARUM_VICINA; k++)
    {
        per (j = ZEPHYRUM; j < a->index.cellae[k].numerus; j++)
        {
              constans Stela* s = &a->index.cellae[k].stelae[j];
                StatuaLocata* l = &a->picturae[a->numerus];
              AmbulatorStela* p = &a->prope_stantes[a->numerus];
                         i32  n = (i32)((s->semen >> VII)
                             % AMBULATOR_STELAE_SAXA);
          StereometriaMatrix locatio;

            si ((s->x - x) * (s->x - x) + (s->z - z) * (s->z - z)
                > VIDENTUR * VIDENTUR)
            {
                perge;
            }
            locatio = forma_locanda_locatio(&a->saxa[n], s->x, s->y,
                s->z, 0.0f);
            si (   a->numerus >= prior
                || l->statua  != a->saxa[n].statua
                || memcmp(&l->locatio, &locatio, magnitudo(locatio))
                    != ZEPHYRUM)
            {
                mutata     = VERUM;
                p->notata  = FALSUM;
            }
            p->stela                = *s;
            l->statua               = a->saxa[n].statua;
            l->matrices             = a->saxa[n].matrices;
            l->sphaerae             = a->sphaerae[n];
            l->locatio              = locatio;
            a->gressus[a->numerus]  = a->solidum;
            a->numerus++;
        }
    }
    si (mutata || a->numerus != prior)
    {
        a->ad_lapidem = AMBULATOR_STELAE_MAXIMAE;
        redde VERUM;
    }
    redde FALSUM;
}

vacuum
ambulator_stelae_omnes (
           AmbulatorStelae* a,
    constans TerrenumRegio* regio,
      constans CastraIndex* castra,
                       f32  x,
                       f32  z)
{
    si (!a->valet)
    {
        redde;
    }
    a->regio = regio;
    dum (!stelarum_index_quietus(&a->index))
    {
        (vacuum)stelarum_indicem_curare(&a->index, regio, castra, x, z);
    }
    (vacuum)_colligere(a, x, z);
}

b32
ambulator_stelae_curare (
           AmbulatorStelae* a,
    constans TerrenumRegio* regio,
      constans CastraIndex* castra,
                       f32  x,
                       f32  z)
{
    si (!a->valet || a->modus != AMBULATOR_STELAE_QUIES)
    {
        redde FALSUM;
    }
    a->regio = regio;
    si (   a->index.quaeritur
        && (a->opifices || quaestio_operis_currit(&a->opus)))
    {
        StelaeResponsum r;

        stelae_responsum_incipere(&r, &a->index);
        si (quaestio_operis_gradui(&a->opus, a->opifices, NIHIL,
            stelae_responsum_quaerere, &r, magnitudo(r), regio))
        {
            (vacuum)stelae_responsum_ponere(&a->index, &r);
        }
    }
    alioquin
    {
        (vacuum)stelarum_indicem_curare(&a->index, regio, castra, x,
            z);
    }
    redde _colligere(a, x, z);
}

b32
ambulator_stelae_quaerit (
    constans AmbulatorStelae* a)
{
    redde quaestio_operis_currit(&a->opus);
}


/* ==================================================
 * Facies parvae
 * ================================================== */

interior f32
_distantia (
    constans AmbulatorStelae* a,
              constans Stela* s)
{
    f32 d_x = s->x - a->persona_x;
    f32 d_z = s->z - a->persona_z;

    redde (f32)sqrt((f64)(d_x * d_x + d_z * d_z));
}

/* per partes, facie lapidis ludendi interim usa: ludus novus eam
 * renovat */
interior vacuum
_facies_fabricare (
    AmbulatorStelae* a)
{
    i32 mutatae[II];
    i32 k;

    si (!a->pingitur || a->modus != AMBULATOR_STELAE_QUIES)
    {
        redde;
    }
    si (a->fabricanda < KANA_SIGNA)
    {
        si (!lapis_pampinum_curare(&a->pampinus))
        {
            redde;
        }
        si (lapis_faciem_renovare(a->lapis.facies, TEGULAE_PER_QUADRUM,
            mutatae) < TEGULAE_PER_QUADRUM)
        {
            _parvam_struere(a, &a->facies[a->fabricanda]);
            a->fabricanda = KANA_SIGNA;
        }
        redde;
    }
    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
        constans AmbulatorStela* p = &a->prope_stantes[k];

        si (   p->notata && p->nota.perfecta
            && !a->facies[p->nota.signum].parata
            && _distantia(a, &p->stela) < FACIES_ANTE)
        {
            lapis_faciei_perficere(a->lapis.facies, ductus_invenire(
                stelae_runa_signi(p->nota.signum)));
            a->fabricanda = p->nota.signum;
            redde;
        }
    }
}

interior vacuum
_notas_renovare (
         AmbulatorStelae* a,
    constans StelaeNotae* notae)
{
    i32 k;

    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
               AmbulatorStela* p   = &a->prope_stantes[k];
                     StelaeId  id  = _id(a, &p->stela);
          constans StelaeNota* n   = stelae_nota(notae, &id);

        p->notata = n != NIHIL;
        si (n)
        {
            p->nota = *n;
        }
    }
}


/* ==================================================
 * Ludus
 * ================================================== */

b32
ambulator_stelae_tenet (
    constans AmbulatorStelae* a)
{
    redde a->modus == AMBULATOR_STELAE_LUDITUR
        || (a->modus == AMBULATOR_STELAE_RECEDIT
            && a->prope > MUNDUS_REDIT);
}

b32
ambulator_stelae_ad_lapidem (
    constans AmbulatorStelae* a)
{
    redde a->valet && a->pingitur && a->modus == AMBULATOR_STELAE_QUIES
        && a->ad_lapidem < a->numerus;
}

interior StereometriaVector
_origo (
    constans AmbulatorStelae* a)
{
    redde _v(a->ludenda.stela.x, a->ludenda.stela.y,
        a->ludenda.stela.z);
}

interior vacuum
_ducere (
    AmbulatorStelae* a,
                b32  cum_scintillis)
{
    si (cum_scintillis)
    {
        lapis_scaenam_celebrare(&a->lapis, XVI);
    }
    (vacuum)lapis_ludum_exercere(&a->lapis.ludus, a->lapis.facies,
        stelae_runa_signi(a->ludenda.nota.signum));
    memset(&a->manus, ZEPHYRUM, magnitudo(a->manus));
    a->ducit     = VERUM;
    a->perfecta  = FALSUM;
}

interior vacuum
_recedere (
    AmbulatorStelae* a)
{
    si (a->modus != AMBULATOR_STELAE_LUDITUR)
    {
        redde;
    }
    a->modus = AMBULATOR_STELAE_RECEDIT;
    si (a->perfecta)
    {
        /* facies ut nunc est, notis inclusis, longinqua fit */
        _parvam_struere(a, &a->facies[a->ludenda.nota.signum]);
    }
}

b32
ambulator_stelam_aperire (
      AmbulatorStelae* a,
          StelaeNotae* notae,
    constans Eruditio* eruditio)
{
    AmbulatorStela* p;
          StelaeId  id;
               i32  runa;
               b32  bene;

    si (!ambulator_stelae_ad_lapidem(a))
    {
        redde FALSUM;
    }
    p = &a->prope_stantes[a->ad_lapidem];
    id = _id(a, &p->stela);
    p->nota = *stelam_aperire(notae, eruditio, &id, p->stela.locus);
    p->notata = VERUM;
    runa = stelae_runa_signi(p->nota.signum);
    a->ludenda = *p;
    a->exercet = p->nota.perfecta != ZEPHYRUM;
    a->fabricanda = KANA_SIGNA;
    bene = a->exercet
        ? lapis_scaenam_ostendere(&a->lapis, runa, _origo(a))
        : lapis_scaenam_incipere(&a->lapis, runa, FALSUM, _origo(a));
    si (!bene)
    {
        redde FALSUM;
    }
    a->modus            = AMBULATOR_STELAE_LUDITUR;
    a->ducit            = !a->exercet;
    a->perfecta         = FALSUM;
    a->fructus          = STELAE_EXERCITA;
    a->summa[ZEPHYRUM]  = '\0';
    a->prope_celeritas  = 0.0f;
    a->retro            = 0.0f;
    a->retro_celeritas  = 0.0f;
    memset(&a->manus, ZEPHYRUM, magnitudo(a->manus));
    ligamina_liberare(&a->ligamina);
    /* bulla qua aperuit fortasse adhuc tenetur */
    ligamina_bullam_tacere(&a->ligamina, ACTIO_AGE);
    ligamina_bullam_tacere(&a->ligamina, ACTIO_REDI);
    si (a->exercet)
    {
        a->lapis.fulgor = 0.8f;
    }
    lapis_scaenae_notam_morari(&a->lapis, ZEPHYRUM, 0.3f, 0.0f);
    redde VERUM;
}

vacuum
ambulator_stelas_dimittere (
    AmbulatorStelae* a)
{
    a->modus       = AMBULATOR_STELAE_QUIES;
    a->prope       = 0.0f;
    a->retro       = 0.0f;
    a->ad_lapidem  = AMBULATOR_STELAE_MAXIMAE;
    a->fabricanda  = KANA_SIGNA;
}

vacuum
ambulator_stelae_automaton_ponere (
    AmbulatorStelae* a,
                b32  automaton)
{
    a->automaton = automaton;
}

vacuum
ambulator_stelae_eventum (
     AmbulatorStelae* a,
    constans Eventus* e)
{
    b32 pressus;
    b32 solutus;

    (vacuum)ligamina_eventum_accipere(&a->ligamina, e);
    si (e->genus == EVENTUS_CLAVIS_DEPRESSUS)
    {
        a->baculo = FALSUM;
    }
    si (   a->automaton || (e->genus != EVENTUS_MUS_MOTUS
        && e->genus != EVENTUS_MUS_DEPRESSUS
        && e->genus != EVENTUS_MUS_LIBERATUS))
    {
        redde;
    }
    a->baculo  = FALSUM;
    pressus    = e->genus == EVENTUS_MUS_DEPRESSUS
        && e->datum.mus.botton == MUS_SINISTER;
    solutus    = e->genus == EVENTUS_MUS_LIBERATUS
        && e->datum.mus.botton == MUS_SINISTER;
    si (a->modus != AMBULATOR_STELAE_LUDITUR)
    {
        redde;
    }
    si (a->perfecta)
    {
        si (pressus && a->lapis.ludus.tempus > FINIS_PRIMUS)
        {
            _recedere(a);
        }
        redde;
    }
    si (a->ducit && a->oculus_notus && a->prope > LUDITUR_AB)
    {
        lapis_scaenae_indicator(&a->lapis, &a->oculus, a->latitudo,
            a->altitudo, (f32)(e->datum.mus.x - (s32)a->x),
            (f32)(e->datum.mus.y - (s32)a->y), pressus, solutus);
    }
}

vacuum
ambulator_stelae_notitia (
              AmbulatorStelae* a,
    constans ModeramenNotitia* notitia)
{
    ligamina_notitiam_accipere(&a->ligamina, notitia);
    a->baculo = a->baculo || notitia->lectio.bullae != ZEPHYRUM;
}

interior vacuum
_iussa_curare (
    AmbulatorStelae* a,
                f32  secundae)
{
             Ligamina* l = &a->ligamina;
    ModeramenIntentum  b = ligamina_baculus(l);
                  f32  x = ligamina_axis(l, ACTIO_SINISTRORSUM,
                      ACTIO_DEXTRORSUM, b.dextrorsum);
                  f32 y = ligamina_axis(l, ACTIO_SURSUM, ACTIO_DEORSUM,
                      -b.sursum);
                  b32 age     = ligamina_ictum(l, ACTIO_AGE);
                  b32 iterum  = ligamina_ictum(l, ACTIO_ITERUM);
                  b32 redi    = ligamina_ictum(l, ACTIO_REDI);

    si (b.dextrorsum * b.dextrorsum + b.sursum * b.sursum > 0.0625f)
    {
        a->baculo = VERUM;
    }
    si (redi)
    {
        _recedere(a);
        redde;
    }
    si (a->perfecta)
    {
        si (iterum)
        {
            _ducere(a, VERUM);
        }
        alioquin si (age && a->lapis.ludus.tempus > FINIS_PRIMUS)
        {
            _recedere(a);
        }
        redde;
    }
    si (iterum && a->ducit && a->lapis.ludus.gradus == LAPIS_DUCITUR)
    {
        _ducere(a, FALSUM);
        redde;
    }
    si (a->ducit && !a->automaton && a->prope > LUDITUR_AB)
    {
        lapis_ludi_baculus(&a->lapis.ludus, x, y, ligamina_tenta(l,
            ACTIO_AGE), secundae);
    }
}

/* littera tota ducta: notae, eruditio, nuntius */
interior AmbulatorStelaeExitus
_perficere (
    AmbulatorStelae* a,
        StelaeNotae* notae,
           Eruditio* eruditio)
{
    StelaeId id = _id(a, &a->ludenda.stela);

    a->perfecta               = VERUM;
    a->fructus                = stelam_perficere(notae, eruditio, &id);
    a->ludenda.nota.perfecta  = I;
    _notas_renovare(a, notae);
    commutatio (a->fructus)
    {
        casus STELAE_LITTERA_NOVA:
            sprintf(a->summa, "New character: %u of %u",
                (insignatus integer)eruditio_signa_numerare(eruditio,
                    LINGUA_IAPONICA), (insignatus integer)
                    ductus_litterarum);
            redde AMBULATOR_STELAE_SERVANDA;
        casus STELAE_GLANS:
            strcpy(a->summa, "You know them all. Have an acorn");
            redde AMBULATOR_STELAE_GLANS;
        casus STELAE_EXERCITA:
        ordinarius:
            strcpy(a->summa, "Traced again");
            redde AMBULATOR_STELAE_SERVANDA;
    }
}

/* elastrum sine oscillatione */
interior vacuum
_ad_metam (
    f32* valor,
    f32* celeritas,
    f32  meta,
    f32  vis,
    f32  secundae)
{
    f32 v = (meta - *valor) * vis * vis - *celeritas * 2.0f * vis;

    *celeritas  += v * secundae;
    *valor      += *celeritas * secundae;
}

interior vacuum
_oculum_movere (
    AmbulatorStelae* a,
                f32  secundae)
{
    b32 luditur  = a->modus == AMBULATOR_STELAE_LUDITUR;
    i32 gradus   = (i32)(secundae / 0.02f) + I;
    f32 t        = secundae / (f32)gradus;
    i32 k;

    per (k = ZEPHYRUM; k < gradus; k++)
    {
        _ad_metam(&a->prope, &a->prope_celeritas, luditur ? 1.0f : 0.0f,
            3.4f, t);
        _ad_metam(&a->retro, &a->retro_celeritas, luditur && a->perfecta
            && a->lapis.ludus.tempus > 0.35f ? 1.0f : 0.0f, 2.6f, t);
    }
    a->prope = a->prope < 0.0f ? 0.0f : a->prope;
    a->retro = a->retro < 0.0f ? 0.0f : a->retro;
    si (a->modus == AMBULATOR_STELAE_RECEDIT && a->prope < 0.004f)
    {
        a->modus = AMBULATOR_STELAE_QUIES;
        a->prope = 0.0f;
        a->retro = 0.0f;
    }
}

interior vacuum
_proximum_quaerere (
    AmbulatorStelae* a)
{
    f32 minima  = TANGITUR;
    i32 prior   = a->ad_lapidem;
    i32 k;

    a->ad_lapidem = AMBULATOR_STELAE_MAXIMAE;
    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
        constans Stela* s = &a->prope_stantes[k].stela;
                   f32  d = _distantia(a, s);

        si (d < minima && a->persona_z - s->z > A_TERGO)
        {
            minima         = d;
            a->ad_lapidem  = k;
        }
    }
    si (a->ad_lapidem != prior)
    {
        a->automati_mora = 0.0f;
    }
}

AmbulatorStelaeExitus
ambulator_stelae_agere (
    AmbulatorStelae* a,
        StelaeNotae* notae,
           Eruditio* eruditio,
                f32  x,
                f32  z,
                s64  ms)
{
    AmbulatorStelaeExitus exitus    = AMBULATOR_STELAE_NIHIL;
                      f32 secundae  = (f32)ms / 1000.0f;

    si (!a->valet)
    {
        redde exitus;
    }
    secundae      = secundae > PASSUS_MAXIMUS ? PASSUS_MAXIMUS
        : secundae;
    a->mundi          += secundae;
    a->persona_x      = x;
    a->persona_z      = z;
    a->pampinus.pars  = a->index.mores.pampini;
    si (a->modus == AMBULATOR_STELAE_QUIES)
    {
        _notas_renovare(a, notae);
        _proximum_quaerere(a);
        _facies_fabricare(a);
        si (a->automaton && ambulator_stelae_ad_lapidem(a))
        {
            f32 ante = a->automati_mora;

            a->automati_mora += secundae;
            si (   ante < AUTOMATI_MORA
                && a->automati_mora >= AUTOMATI_MORA
                && ambulator_stelam_aperire(a, notae, eruditio))
            {
                redde AMBULATOR_STELAE_SERVANDA;
            }
        }
        redde exitus;
    }
    /* sub musco: antequam manus quidquam detegit */
    (vacuum)lapis_pampinum_curare(&a->pampinus);
    si (a->modus == AMBULATOR_STELAE_LUDITUR)
    {
        LapisLudus* l = &a->lapis.ludus;

        _iussa_curare(a, secundae);
        si (   a->automaton && a->ducit && !a->perfecta
            && a->prope > LUDITUR_AB)
        {
            lapis_manum_gradi(&a->manus, l, secundae);
        }
        si (!a->ducit && a->prope > ACCESSUS)
        {
            _ducere(a, VERUM);
        }
        si (   a->modus == AMBULATOR_STELAE_LUDITUR && a->ducit
            && !a->perfecta && l->gradus == LAPIS_DISCITUR)
        {
            exitus = _perficere(a, notae, eruditio);
        }
        si (a->perfecta && l->tempus > FINIS_MORA)
        {
            _recedere(a);
        }
    }
    lapis_scaenam_gradi(&a->lapis, secundae);
    _oculum_movere(a, secundae);
    redde exitus;
}


/* ==================================================
 * Locare
 * ================================================== */

interior b32
_eadem (
    constans Stela* a,
    constans Stela* b)
{
    redde a->cella_x == b->cella_x && a->cella_z == b->cella_z
        && a->castrorum == b->castrorum;
}

vacuum
ambulator_stelas_locare (
    AmbulatorStelae* a,
      StatuaLocatae* index)
{
    i32 k;

    si (!a->valet || !a->pingitur)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
           constans AmbulatorStela* p = &a->prope_stantes[k];
                    constans Stela* s = &p->stela;
    constans AmbulatorStelaeFacies* f = &a->muscus;

        si (   (a->modus != AMBULATOR_STELAE_QUIES
                && _eadem(s, &a->ludenda.stela))
            || _distantia(a, s) > FACIES_LONGE)
        {
            perge;
        }
        si (   p->notata && p->nota.perfecta
            && a->facies[p->nota.signum].forma.statua)
        {
            f = &a->facies[p->nota.signum];
        }
        si (f->forma.statua)
        {
            forma_locanda_addere(index, &f->forma, s->x, s->y, s->z,
                0.0f);
        }
        si (f->lucens.statua && _distantia(a, s) > SIGNUM_LUCET_AB)
        {
            forma_locanda_addere(index, &f->lucens, s->x, s->y, s->z
                + SIGNI_ANTE, 0.0f);
        }
    }
    si (a->modus != AMBULATOR_STELAE_QUIES)
    {
        si (a->sp)
        {
            (vacuum)lapis_scaenam_ferre(&a->lapis, a->sp,
                a->lapis.ludus.tempus < 0.1f ? LAPIS_TEGULARUM : XII);
        }
        lapis_statuae_tegulas_locare(&a->lapis.lapis, index,
            a->ludenda.stela.x, a->ludenda.stela.y, a->ludenda.stela.z,
            0.0f);
        lapis_scaenae_particulas_locare(&a->lapis, index);
    }
}

vacuum
ambulator_stelae_seponere (
    constans AmbulatorStelae* a,
                StatuaLocata* locatae,
                         i32  numerus)
{
    constans Stela* s = &a->ludenda.stela;
               f32  t = _lenis(a->prope * 1.6f);
               f32  ratio = a->altitudo > ZEPHYRUM ? (f32)a->latitudo
                   / (f32)a->altitudo : 1.6f;
               f32 foris;
               f32 x;
               f32 z;
               f32 d_x;
               f32 d_y;
               f32 d_z;
               i32 k;

    si (a->modus == AMBULATOR_STELAE_QUIES || a->prope <= 0.0f)
    {
        redde;
    }
    foris  = PERSONA_EXTRA + ratio
        * (f32)tan((f64)(OCULI_CAMPUS * 0.5f * PI / 180.0f))
        * (lapis_scaenae_distantia(OCULI_CAMPUS, ratio, PARS_FACIEI)
            + 0.05f);
    x    = s->x - foris - (PERSONA_IUXTA - foris) * a->retro;
    z    = s->z - 0.05f;
    d_x  = (x - a->persona_x) * t;
    d_z  = (z - a->persona_z) * t;
    d_y    = a->regio ? (terrenum_altitudo(a->regio, x, z)
        - terrenum_altitudo(a->regio, a->persona_x, a->persona_z)) * t
        : 0.0f;
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32* e = locatae[k].locatio.e;

        e[XII]   += d_x;
        e[XIII]  += d_y;
        e[XIV]   += d_z;
    }
}


/* ==================================================
 * Oculus et lux
 * ================================================== */

vacuum
ambulator_stelae_oculum_ponere (
    constans AmbulatorStelae* a,
                StatuaOculus* o,
                         i32  latitudo,
                         i32  altitudo)
{
    constans Stela* s     = &a->ludenda.stela;
               f32  ratio = altitudo > ZEPHYRUM ? (f32)latitudo
                   / (f32)altitudo : 1.6f;
                   f32 r = ratio < 1.0f ? ratio : 1.0f;
                   f32 t = _lenis(a->prope);
                   f32 longe;
                   f32 g;
                   f32 i;
    StereometriaVector locus;
    StereometriaVector meta;
    StereometriaVector petita;
    StereometriaVector d;

    si (a->modus == AMBULATOR_STELAE_QUIES || a->prope <= 0.0f)
    {
        redde;
    }
    /* quo oculus mundi spectet: punctum tam longe quam persona */
    g = o->gyrus * PI / 180.0f;
    i = o->inclinatio * PI / 180.0f;
    d      = stereometria_subtrahere(_v(a->persona_x, s->y + 1.0f,
        a->persona_z), o->locus);
    longe  = (f32)sqrt((f64)(d.x * d.x + d.y * d.y + d.z * d.z));
    meta   = _v(o->locus.x + longe * (f32)(sin((f64)g) * cos((f64)i)),
        o->locus.y - longe * (f32)sin((f64)i),
        o->locus.z - longe * (f32)(cos((f64)g) * cos((f64)i)));

    longe  = lapis_scaenae_distantia(OCULI_CAMPUS, ratio, PARS_FACIEI);
    locus  = stereometria_miscere(_v(s->x, s->y + LAPIS_FACIEI_Y, s->z
        + longe), _v(s->x - 0.55f, s->y + 1.55f, s->z + 4.55f / r),
        a->retro);
    petita = stereometria_miscere(_v(s->x, s->y + LAPIS_FACIEI_Y,
        s->z), _v(s->x, s->y + 1.42f, s->z), a->retro);

    o->locus  = stereometria_miscere(o->locus, locus, t);
    meta      = stereometria_miscere(meta, petita, t);
    d         = stereometria_subtrahere(meta, o->locus);
    o->gyrus  = (f32)atan2((f64)d.x, (f64)-d.z) * 180.0f / PI;
    o->inclinatio  = (f32)atan2((f64)-d.y, sqrt((f64)(d.x * d.x
        + d.z * d.z))) * 180.0f / PI;
    o->campus     += (OCULI_CAMPUS - o->campus) * t;
    o->prope       = o->prope > 0.05f ? o->prope + (0.05f - o->prope)
        * t : o->prope;
}

vacuum
ambulator_stelae_lucem_ponere (
    constans AmbulatorStelae* a,
            StatuaPictrixLux* lux)
{
    f32 t = _lenis(a->prope);
    f32 claritas;
    f32 deest;
    i32 k;

    si (a->modus == AMBULATOR_STELAE_QUIES || a->prope <= 0.0f)
    {
        redde;
    }
    lux->acies_radius *= 1.0f - t;
    /* nocte et sub nubibus facies tamen legenda est: lumen tepidum ab
     * oculo, tantum quantum deest */
    claritas = 0.0f;
    per (k = ZEPHYRUM; k < III; k++)
    {
        claritas += (lux->caelum[k] + 0.35f * lux->sol[k])
            * lux->expositio / 3.0f;
    }
    deest = 0.62f - claritas;
    si (deest > 0.0f && lux->expositio > 0.0f)
    {
        deest                  *= t / lux->expositio;
        lux->caelum[ZEPHYRUM]  += deest * 1.06f;
        lux->caelum[I]         += deest;
        lux->caelum[II]        += deest * 0.86f;
        lux->humus[ZEPHYRUM]   += deest * 0.5f;
        lux->humus[I]          += deest * 0.46f;
        lux->humus[II]         += deest * 0.38f;
    }
}


/* ==================================================
 * Pingere
 * ================================================== */

/* textus mutabilis: titulus denuo pingitur cum mutatur */
interior vacuum
_textum_ponere (
     AmbulatorStelae* a,
      TitulusSchirmi* t,
           character* meta,
                 i32  mensura,
  constans character* textus)
{
    si (strcmp(meta, textus) == ZEPHYRUM)
    {
        redde;
    }
    titulum_schirmi_solvere(&a->tituli, t);
    strncpy(meta, textus, (size_t)(mensura - I));
    meta[mensura - I] = '\0';
}

interior vacuum
_taeniam_pingere (
    AmbulatorStelae* a,
     TitulusSchirmi* t,
 constans character* textus,
                f32  x,
                f32  y,
                i32  pixela,
                f32  vis)
{
    f32 c[IV];
    f32 scala;

    si (   vis <= 0.01f || !*textus
        || !titulum_schirmi_parare(&a->tituli, t, textus, pixela))
    {
        redde;
    }
    scala = (f32)t->latitudo > 0.94f * (f32)a->latitudo ? 0.94f
        * (f32)a->latitudo / (f32)t->latitudo : 1.0f;
    titulum_schirmi_taenia(&a->tituli, t, x, y, scala, 0.46f * vis);
    _colorem(c, 1.0f, 0.95f, 0.82f, vis);
    titulum_schirmi_pingere(&a->tituli, t, x, y, scala, c);
}

/* sonus super lapidem perfectum quem lusor praeterit */
interior vacuum
_vocem_pingere (
          AmbulatorStelae* a,
    constans StatuaOculus* oculus)
{
    f32 minima  = VOX_LONGE;
    i32 k;
    i32 proximus = a->numerus;
    f32 x;
    f32 y;
    f32 longe;

    per (k = ZEPHYRUM; k < a->numerus; k++)
    {
        constans AmbulatorStela* p = &a->prope_stantes[k];
                            f32  d = _distantia(a, &p->stela);

        si (p->notata && p->nota.perfecta && d < minima)
        {
            minima    = d;
            proximus  = k;
        }
    }
    si (proximus == a->numerus)
    {
        redde;
    }
    {
        constans AmbulatorStela* p = &a->prope_stantes[proximus];

        si (a->signum_vocis != p->nota.signum)
        {
            character littera[IV];
            character sonus[KANA_SONUS_MAXIMUS];

            si (!lapis_runam_scribere(stelae_runa_signi(
                p->nota.signum), littera, sonus))
            {
                redde;
            }
            _textum_ponere(a, &a->vox, a->textus_vocis,
                KANA_SONUS_MAXIMUS, sonus);
            a->signum_vocis = p->nota.signum;
        }
        si (statua_oculus_proicere(oculus, a->latitudo, a->altitudo,
            _v(p->stela.x, p->stela.y + 2.55f + 0.03f
            * (f32)sin((f64)(a->mundi * 2.0f)), p->stela.z), &x, &y,
            &longe))
        {
            _taeniam_pingere(a, &a->vox, a->textus_vocis, x, y,
                a->altitudo / XXII, _lenis((VOX_LONGE - minima)
                / 1.5f));
        }
    }
}

/* verbum quod a littera incipit, sub ea; Anglice solum si inventum */
interior vacuum
_verbum_pingere (
      AmbulatorStelae* a,
    constans Eruditio* eruditio)
{
    constans StelaeVerbum* v = stelae_verbum(stelae_runa_signi(
        a->ludenda.nota.signum));
                      f32 vis = _lenis((a->lapis.ludus.tempus - 1.0f)
                          / 0.8f);
                      f32 y   = (f32)a->altitudo * 0.80f;

    si (!v || !a->perfecta)
    {
        redde;
    }
    _textum_ponere(a, &a->verbum, a->textus_verbi, XXXII, v->verbum);
    _taeniam_pingere(a, &a->verbum, a->textus_verbi, (f32)a->latitudo
        * 0.5f, y, a->altitudo / XVIII, vis);
    si (eruditio_verbum_notum(eruditio, LINGUA_IAPONICA,
        chorda_ex_literis(v->id, a->quadri)))
    {
        _textum_ponere(a, &a->anglice, a->textus_anglice, XXXII,
            v->anglice);
        _taeniam_pingere(a, &a->anglice, a->textus_anglice,
            (f32)a->latitudo * 0.5f, y + (f32)a->altitudo * 0.062f,
            a->altitudo / XXX, vis);
    }
}

interior constans character*
_monitum_ludi (
    constans AmbulatorStelae* a)
{
    si (a->perfecta)
    {
        redde a->summa;
    }
    si (a->lapis.ludus.gradus == LAPIS_DUCITUR && a->per_digitum)
    {
        redde "Trace with a finger from the glowing dot";
    }
    commutatio (a->lapis.ludus.gradus)
    {
        casus LAPIS_MUSCUS:
            redde a->baculo && !a->per_digitum ? "Brush the moss off with the left stick"
                : "Brush the moss off";
        casus LAPIS_MONSTRATUR:
            redde "Watch the spark";
        casus LAPIS_DUCITUR:
            redde a->baculo
                ? "Hold A and follow the stroke with the left stick"
                : "Draw from the glowing dot";
        casus LAPIS_DISCITUR:
        ordinarius:
            redde "";
    }
}

vacuum
ambulator_stelas_pingere (
          AmbulatorStelae* a,
    constans StatuaOculus* oculus,
        constans Eruditio* eruditio,
                      i32  x,
                      i32  y,
                      i32  latitudo,
                      i32  altitudo,
       constans character* bulla)
{
    character linea[LXXX];
          b32 ad_lapidem = ambulator_stelae_ad_lapidem(a);

    a->oculus        = *oculus;
    a->oculus_notus  = VERUM;
    a->x             = x;
    a->y             = y;
    a->latitudo      = latitudo;
    a->altitudo      = altitudo;
    si (!a->pingitur || !a->pictrix || altitudo < LXIV)
    {
        redde;
    }
    piscina_vacare(a->quadri);
    si (!imagines_schirmi_incipere(&a->imagines, latitudo, altitudo))
    {
        redde;
    }
    pictrix_visum_ponere(a->pictrix, x, y, latitudo, altitudo);
    si (a->modus != AMBULATOR_STELAE_QUIES)
    {
        lapis_scaenam_illustrare(&a->lapis, oculus);
    }
    si (a->modus == AMBULATOR_STELAE_LUDITUR)
    {
        f32 vis = _lenis((a->prope - 0.6f) / 0.3f);

        si (a->perfecta)
        {
            lapis_scaenae_vocem_pingere(&a->lapis, oculus, latitudo,
                altitudo);
            _verbum_pingere(a, eruditio);
        }
        _textum_ponere(a, &a->monitum, a->textus_moniti, LXXX,
            _monitum_ludi(a));
        _taeniam_pingere(a, &a->monitum, a->textus_moniti,
            (f32)latitudo * 0.5f, (f32)altitudo * 0.045f, altitudo
            / XXVI, vis);
        si (!a->per_digitum)
        {
            _taeniam_pingere(a, &a->claves, a->baculo
                ? "Y  again      B  step back"
                : "R  again      Esc  step back", (f32)latitudo * 0.5f,
                (f32)altitudo * 0.965f, altitudo / XXXVI, vis);
        }
        redde;
    }
    si (a->modus == AMBULATOR_STELAE_RECEDIT)
    {
        redde;
    }
    _vocem_pingere(a, oculus);
    si (ad_lapidem)
    {
        constans AmbulatorStela* p = &a->prope_stantes[a->ad_lapidem];

        sprintf(linea, "%.8s%s%s", a->per_digitum ? "" : bulla,
            a->per_digitum ? "" : "  ", p->notata
            && p->nota.perfecta ? "Trace this stone again"
            : "Brush the moss off this stone");
        _textum_ponere(a, &a->monitum, a->textus_moniti, LXXX, linea);
        _taeniam_pingere(a, &a->monitum, a->textus_moniti,
            (f32)latitudo * 0.5f, (f32)altitudo * 0.80f, altitudo
            / XXX, 1.0f);
    }
}
