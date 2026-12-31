/* ambulator_officina.c - officina genitorum in ludo ambulatoris
 * Vide ambulator_officina.h. */

#include "ambulator_officina.h"
#include "chorda.h"
#include "filum.h"
#include "genitor_electum.h"
#include "iter_directoria.h"
#include "mundus_latus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* index projectorum omnes genitores et ordinem reditus capiat */
#if GENITOR_INDEX_ORDINES <= GENITORES_MAXIMI
#error "genitor_index: ordines pauciores quam genitores"
#endif

#define SCAENAE_PISCINA      (XLVIII * MXXIV * MXXIV)
/* tabella: margo; crux tenta post moram iterat (ms) */
#define TABELLAE_MARGO       VIII
#define TABELLAE_MORA        350
#define TABELLAE_ITERATIO    70
/* status tabellae: quaque mutatione scribitur (Claudius eum legit;
 * -resumere eum relegit) */
#define STATUS_DIRECTORIUM   "build/genitor"
#define STATUS_VIA           "build/genitor/status.txt"
#define STATUS_CAPACITAS     (XVI * MXXIV)
/* nota (servatum, recusatum) tot ms manet */
#define NOTAE_MORA           6000
#define PLAGULAE_PISCINA     (IV * MXXIV * MXXIV)
#define FORMAE_LUCI          GENITOR_SCAENA_FORMAE_MAXIMAE

vacuum
ambulator_officina_initiare (
                    AmbulatorOfficina* o,
                              Piscina* piscina,
                            Ambulator* ambulator,
     constans AmbulatorOfficinaHospes* hospes)
{
    memset(o, ZEPHYRUM, magnitudo(*o));
    o->piscina     = piscina;
    o->ambulator   = ambulator;
    o->hospes      = *hospes;
    o->status_via  = STATUS_VIA;
}

vacuum
ambulator_officina_terram_dare (
    AmbulatorOfficina* o,
                  f32  initium)
{
    o->terra_adest     = VERUM;
    o->terrae_initium  = initium;
}

/* pictor_superior lateris: tabella et index in angulo dextro superiore
 * picturae */
vacuum
ambulator_officina_pingere (
    vacuum* ctx,
    vacuum* mandata,
       s32  x,
       s32  y,
       s32  latitudo,
       s32  altitudo)
{
    AmbulatorOfficina* o     = (AmbulatorOfficina*)ctx;
                  s32  lata  = ZEPHYRUM;
                  s32  alta  = ZEPHYRUM;
                  i32  tabellae;
                  i32  scala;

    /* ante tabellam primam (genitor nullus) tabella genitoris primi
     * mensuram dat, ne index postea magnitudinem mutet */
    si (   o->tabella.genitor == NIHIL
        && genitores_numerus(o->hospes.genitores) > ZEPHYRUM)
    {
        GenitorTabella prima;

        genitor_tabella_initiare(&prima, genitores_obtinere(
            o->hospes.genitores, ZEPHYRUM), NIHIL);
        tabellae = genitor_tabella_scala(&prima, altitudo,
            TABELLAE_MARGO);
    }
    alioquin
    {
        tabellae = genitor_tabella_scala(&o->tabella, altitudo,
            TABELLAE_MARGO);
    }
    genitor_tabella_mensura(&o->tabella, tabellae, &lata, NIHIL);
    genitor_tabella_pingere(&o->tabella, (Mandata*)mandata,
        x + latitudo - lata - TABELLAE_MARGO, y + TABELLAE_MARGO,
        tabellae);
    /* index eadem scala ac tabella pingitur, nisi ipse non capitur;
     * longior quam pictura volvitur */
    scala = genitor_index_aptare(&o->index, altitudo,
        TABELLAE_MARGO, tabellae);
    genitor_index_mensura(&o->index, scala, &lata, NIHIL);
    genitor_index_pingere(&o->index, (Mandata*)mandata,
        x + latitudo - lata - TABELLAE_MARGO, y + TABELLAE_MARGO,
        scala);
    /* nota in angulo sinistro inferiore, eadem scala */
    scala = tabellae;
    genitor_index_mensura(&o->nota, scala, NIHIL, &alta);
    genitor_index_pingere(&o->nota, (Mandata*)mandata,
        x + TABELLAE_MARGO, y + altitudo - alta - TABELLAE_MARGO,
        scala);
}

/* notam brevem monstrare (NOTAE_MORA manet): titulus et lineae duae
 * fractae. @alter NIHIL licet */
interior vacuum
_notam_monstrare (
                AmbulatorOfficina* o,
               constans character* titulus,
               constans character* textus,
               constans character* alter)
{
    genitor_index_vacare(&o->nota, titulus);
    (vacuum)genitor_index_textum_addere(&o->nota, textus);
    (vacuum)genitor_index_textum_addere(&o->nota, alter);
    o->nota.electus             = -I;
    o->nota.auxilium[ZEPHYRUM]  = '\0';
    o->nota.apertus             = VERUM;
    o->notae_ms                 = o->hospes.nunc(o->hospes.contextus);
    ambulator_pingendum_ponere(o->ambulator);
}

/* descriptio scaenae ex statu tabellae: res una exacta, lucus cum
 * dispersionibus et formis quam plurimis */
interior vacuum
_scaenam_describere (
                     AmbulatorOfficina* o,
               GenitorScaenaDescriptio* d)
{
    GenitorTabella* t = &o->tabella;

    genitor_scaena_plagula_fixa(o->plagula_valet ? &o->plagula : NIHIL,
        t->genitor, t->fixa);
    si (o->plagula_valet)
    {
        genitor_scaena_plagula_applicare(&o->plagula, t->genitor,
            &t->petitio, t->dispersiones, d);
        redde;
    }
    genitor_scaena_descriptio_ordinaria(t->genitor, &t->petitio, d);
    memcpy(d->regulae[I].dispersiones, t->dispersiones,
        magnitudo(t->dispersiones));
    d->regulae[I].formae = FORMAE_LUCI;
}

/* status tabellae et locus personae in plagulam */
interior vacuum
_statum_scribere (
    AmbulatorOfficina* o)
{
    character textus[STATUS_CAPACITAS];
          i32 n = genitor_tabella_scribere(&o->tabella, textus,
              STATUS_CAPACITAS - C);

    si (n == ZEPHYRUM)
    {
        redde;
    }
    sprintf(textus + n,
        "mundus %.200s\nlocus %.2f %.2f\nelectum %.47s\n",
        o->plagula_valet ? o->plagulae_via : "(ordinarius)",
        (duplex)o->ambulator->latus.lusor.corpus.x,
        (duplex)o->ambulator->latus.lusor.corpus.z,
        o->electum_recens[ZEPHYRUM] ? o->electum_recens
            : "(nullum)");
    (vacuum)filum_directorium_creare_si_necesse(STATUS_DIRECTORIUM);
    (vacuum)filum_scribere_literis(o->status_via, textus);
}

/* statuae scaenae ex machina solvere et scaenam delere */
interior vacuum
_scaenam_solvere (
    AmbulatorOfficina* o)
{
    constans Statua* statuae[GENITOR_SCAENA_REGULAE_MAXIMAE
        * GENITOR_SCAENA_FORMAE_MAXIMAE + I];
                i32 n;
                i32 k;

    si (!o->scaena)
    {
        redde;
    }
    n = genitor_scaena_statuas(o->scaena, statuae,
        GENITOR_SCAENA_REGULAE_MAXIMAE * GENITOR_SCAENA_FORMAE_MAXIMAE
            + I);
    per (k = ZEPHYRUM; k < n; k++)
    {
        o->hospes.dimittere(o->hospes.contextus, statuae[k]);
    }
    piscina_destruere(o->scaenae_piscina);
    o->scaenae_piscina  = NIHIL;
    o->scaena           = NIHIL;
}

/*
 * mundum probationis aperire: genitoris @g, ex plagula @via (NIHIL:
 * dispositio ordinaria). Persona in loco libero eius ponitur. Ex solo
 * generato veniens locum suum servat (_scaenam_relinquere eo redit).
 * FALSUM: nihil mutatum (causa notata)
 */
interior b32
_scaenam_aperire (
                AmbulatorOfficina* o,
      constans Genitor* g,
    constans character* via)
{
    GenitorScaenaDescriptio  d;
                    Piscina* piscina;
              GenitorScaena* nova;
                MundusSolum  solum;
                        b32  ex_plagula = FALSUM;

    si (!g)
    {
        redde FALSUM;
    }
    si (via)
    {
        GenitorScaenaPlagula  lecta;
                     Piscina* lectionis = piscina_generare_dynamicum(
                         "ambulator_plagula",
                         (memoriae_index)PLAGULAE_PISCINA);
                         b32 bene = FALSUM;

        si (lectionis)
        {
            bene = genitor_scaena_plagula_legere(o->hospes.genitores,
                filum_legere_totum(
                via, lectionis), lectionis, genitor_electa_quaerere,
                NIHIL, &lecta);
            piscina_destruere(lectionis);
        }
        si (!bene)
        {
            character linea[CD];

            sprintf(linea, "plagula recusata: %.120s: %.200s", via,
                lectionis ? lecta.causa : "memoria");
            o->hospes.notare(o->hospes.contextus, linea);
            fprintf(stderr, "ambulator: %s\n", linea);
            _notam_monstrare(o, "recipe refused",
                strrchr(via, '/') ? strrchr(via, '/') + I : via,
                lectionis ? lecta.causa : "no memory");
            redde FALSUM;
        }
        o->plagula = lecta;
        ex_plagula = VERUM;
    }
    si (o->tabella.genitor != g)
    {
        genitor_tabella_initiare(&o->tabella, g, NIHIL);
    }
    o->plagula_valet = ex_plagula;
    sprintf(o->plagulae_via, "%.*s", AMBULATOR_OFFICINA_VIA - I,
        via ? via : "");
    si (ex_plagula)
    {
        /* tempus anni plagulae tabellam init; lusor inde mutat */
        o->tabella.petitio.tempus_anni
            = o->plagula.descriptio.tempus_anni;
    }
    o->tabella.versio++;
    _scaenam_describere(o, &d);
    piscina = piscina_generare_dynamicum("ambulator_scaena",
        (memoriae_index)SCAENAE_PISCINA);
    nova = piscina ? genitor_scaena_struere(&d, piscina) : NIHIL;
    memset(&solum, ZEPHYRUM, magnitudo(solum));
    si (   !nova
        || !genitor_scaena_solum_transcribere(nova, &solum,
            o->piscina))
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde FALSUM;
    }
    si (!o->scaena && o->terra_adest)
    {
        o->reditus_x      = o->ambulator->latus.lusor.corpus.x;
        o->reditus_z      = o->ambulator->latus.lusor.corpus.z;
        o->reditus_valet  = o->ambulator->latus.lusor.positum;
    }
    _scaenam_solvere(o);
    o->scaenae_piscina  = piscina;
    o->scaena           = nova;
    o->scaenarum++;
    o->scaenae_versio   = o->tabella.versio;
    /* latus tabulam gressus STABILEM et locum vacuum tenet: scaena
     * ipsa cum parametris mutatis denuo struitur */
    o->scaenae_solum    = solum;
    si (!o->locus_vacuus)
    {
        o->locus_vacuus = genitor_scaena_locus_vacuus(
            o->piscina);
    }
    mundus_latus_pictorem_superiorem_ponere(&o->ambulator->latus,
        ambulator_officina_pingere, o);
    mundus_latus_solum_procul_ponere(&o->ambulator->latus, NIHIL,
        NIHIL);
    si (!mundus_latus_locum_dare(&o->ambulator->latus,
        o->locus_vacuus, &o->scaenae_solum, d.vacuum_x,
        d.vacuum_z))
    {
        redde FALSUM;
    }
    _statum_scribere(o);
    redde VERUM;
}

/* ex mundo probationis in mundum redire: solum generatum (in loco
 * unde ventum est) aut locus voluminis */
interior vacuum
_scaenam_relinquere (
    AmbulatorOfficina* o)
{
    si (!o->scaena)
    {
        redde;
    }
    _scaenam_solvere(o);
    genitor_tabella_initiare(&o->tabella, NIHIL, NIHIL);
    o->plagula_valet = FALSUM;
    si (o->terra_adest)
    {
        f32 x = o->reditus_valet ? o->reditus_x
            : o->terrae_initium;
        f32 z = o->reditus_valet ? o->reditus_z
            : o->terrae_initium;

        o->hospes.redire(o->hospes.contextus, x, z);
        redde;
    }
    mundus_latus_locum_reddere(&o->ambulator->latus);
}

/* scaena probationis ab initio (-genitor): tabella ex optionibus (et
 * ex statu ultimo si -resumere), dispositio ordinaria */
b32
ambulator_officina_parare (
                      AmbulatorOfficina* o,
    constans AmbulatorOfficinaPraecepta* p)
{
    constans Genitor* g = genitores_invenire(
        o->hospes.genitores, p->genitor);
      GenitorPetitio petitio;

    si (!g)
    {
        fprintf(stderr, "ambulator: genitor ignotus: %s\n",
            p->genitor);
        redde FALSUM;
    }
    genitor_petitio_ordinaria(g, &petitio);
    petitio.semen        = (i32)p->semen;
    petitio.tempus_anni  = (f32)p->tempus;
    genitor_tabella_initiare(&o->tabella, g, &petitio);
    si (p->resumere)
    {
        chorda status = filum_legere_totum(o->status_via, o->piscina);

        si (status.mensura > ZEPHYRUM)
        {
            (vacuum)genitor_tabella_legere(&o->tabella,
                chorda_ut_cstr(status, o->piscina));
        }
    }
    si (p->mundus)
    {
        character via[AMBULATOR_OFFICINA_VIA];

        sprintf(via, "genitores/%.40s/mundi/%.60s.stml", g->titulus,
            p->mundus);
        redde _scaenam_aperire(o, g, via);
    }
    redde _scaenam_aperire(o, g, NIHIL);
}

/* plagulae projecti (genitores/TITULUS/mundi, .stml) ordine tituli
 * fili; titulus cuiusque ex plagula ipsa */
interior vacuum
_mundos_legere (
             AmbulatorOfficina* o,
    constans Genitor* g)
{
                 Piscina* piscina = piscina_generare_dynamicum(
                     "ambulator_mundi",
                     (memoriae_index)PLAGULAE_PISCINA);
     DirectoriumIterator* iter;
    DirectoriumIntroitus* introitus;
               character  directorium[AMBULATOR_OFFICINA_VIA];
                     i32  k;
                     i32  j;

    o->mundorum = ZEPHYRUM;
    si (!piscina)
    {
        redde;
    }
    sprintf(directorium, "genitores/%.40s/mundi", g->titulus);
    iter = directorium_iterator_aperire(directorium, piscina);
    dum (   iter && (introitus = directorium_iterator_proximum(iter))
        != NIHIL)
    {
        chorda t = introitus->titulus;

        si (   o->mundorum >= AMBULATOR_OFFICINA_MUNDI
            || introitus->genus != INTROITUS_FILUM
            || t.mensura < VI || t.mensura > LX
            || memcmp(t.datum + t.mensura - V, ".stml", V) != ZEPHYRUM)
        {
            perge;
        }
        sprintf(o->mundi_viae[o->mundorum++], "%s/%.*s",
            directorium, (integer)t.mensura,
            (constans character*)t.datum);
    }
    si (iter)
    {
        directorium_iterator_claudere(iter);
    }
    /* ordo stabilis (iterator ordinem non promittit) */
    per (k = I; k < o->mundorum; k++)
    {
        per (j = k; j > ZEPHYRUM && strcmp(o->mundi_viae[j - I],
            o->mundi_viae[j]) > ZEPHYRUM; j--)
        {
            character via[AMBULATOR_OFFICINA_VIA];

            strcpy(via, o->mundi_viae[j]);
            strcpy(o->mundi_viae[j], o->mundi_viae[j - I]);
            strcpy(o->mundi_viae[j - I], via);
        }
    }
    per (k = ZEPHYRUM; k < o->mundorum; k++)
    {
        GenitorScaenaPlagula p;

        si (genitor_scaena_plagula_legere(o->hospes.genitores,
            filum_legere_totum(
            o->mundi_viae[k], piscina), piscina,
            genitor_electa_quaerere, NIHIL, &p))
        {
            sprintf(o->mundi_tituli[k], "%.36s", p.titulus);
        }
        alioquin
        {
            sprintf(o->mundi_tituli[k], "(unreadable) %.22s",
                strrchr(o->mundi_viae[k], '/') + I);
        }
    }
    piscina_destruere(piscina);
}

/* indicem gradus dati implere: 0 projecta, I projectum electum */
interior vacuum
_indicem_implere (
    AmbulatorOfficina* o,
                  i32  gradus)
{
    character linea[LXXX];
          i32 k;

    o->indicis_gradus = gradus;
    si (gradus == ZEPHYRUM)
    {
        genitor_index_vacare(&o->index, "projects");
        per (k = ZEPHYRUM; k < genitores_numerus(o->hospes.genitores);
            k++)
        {
            (vacuum)genitor_index_addere(&o->index,
                genitores_obtinere(o->hospes.genitores, k)->descriptio);
        }
        si (o->scaena)
        {
            (vacuum)genitor_index_addere(&o->index,
                "back to the world");
            o->index.fixi++;
        }
        redde;
    }
    {
        constans Genitor* g =
            genitores_obtinere(o->hospes.genitores,
                o->indicis_projectum);

        genitor_index_vacare(&o->index, g->descriptio);
        (vacuum)genitor_index_addere(&o->index, "parameters");
        _mundos_legere(o, g);
        per (k = ZEPHYRUM; k < o->mundorum; k++)
        {
            sprintf(linea, "world: %.36s", o->mundi_tituli[k]);
            (vacuum)genitor_index_addere(&o->index, linea);
        }
        o->electorum = genitor_electa_enumerare(o->hospes.genitores,
            NIHIL, g,
            o->electa, AMBULATOR_OFFICINA_ELECTA);
        si (o->electorum > GENITOR_INDEX_ORDINES - III
            - o->mundorum)
        {
            o->electorum = GENITOR_INDEX_ORDINES - III
                - o->mundorum;
        }
        per (k = ZEPHYRUM; k < o->electorum; k++)
        {
            sprintf(linea, o->electa[k].valet
                ? "favourite: %.28s" : "(unreadable) %.26s",
                o->electa[k].valet ? o->electa[k].titulus
                    : o->electa[k].clavis);
            (vacuum)genitor_index_addere(&o->index, linea);
        }
        (vacuum)genitor_index_addere(&o->index, "back");
        o->index.fixi++;
        si (o->scaena)
        {
            (vacuum)genitor_index_addere(&o->index,
                "back to the world");
            o->index.fixi++;
        }
    }
}

/* index genitoris in registro, aut 0 */
interior i32
_projectum_genitoris (
    constans AmbulatorOfficina* o,
              constans Genitor* g)
{
    i32 k;

    per (k = ZEPHYRUM; k < genitores_numerus(o->hospes.genitores); k++)
    {
        si (genitores_obtinere(o->hospes.genitores, k) == g)
        {
            redde k;
        }
    }
    redde ZEPHYRUM;
}

/* statum tabellae ut electum novum servare, et notam monstrare */
interior vacuum
_electum_servare (
    AmbulatorOfficina* o)
{
    constans GenitorTabella* t = &o->tabella;
             GenitorElectum  e;
                  character  clavis[GENITOR_ELECTA_CLAVIS];
                  character  linea[CLX];

    si (   !genitor_electum_componere(&e, "", t->genitor, &t->petitio,
            t->dispersiones)
        || !genitor_electa_servare(NIHIL, &e, clavis))
    {
        _notam_monstrare(o, "not saved",
            "could not write the favourite file", NIHIL);
        redde;
    }
    strcpy(o->electum_recens, clavis);
    sprintf(linea, "genitores/%.40s/electa/%.47s.stml",
        t->genitor->titulus, clavis);
    _notam_monstrare(o, "saved", e.titulus, linea);
    _statum_scribere(o);
}

/* electum in tabellam sumere; mundus projecti aperitur si nondum
 * apertus (mundus apertus eiusdem genitoris manet) */
interior vacuum
_electum_aperire (
                AmbulatorOfficina* o,
                 constans Genitor* g,
               constans character* clavis)
{
    GenitorElectum e;
         character causa[GENITOR_LECTIO_CAUSA];

    si (!genitor_electa_legere(o->hospes.genitores,
        NIHIL, g, clavis, &e, causa))
    {
        _notam_monstrare(o, "favourite refused", clavis, causa);
        redde;
    }
    si (   !(o->scaena && o->tabella.genitor == g)
        && !_scaenam_aperire(o, g, NIHIL))
    {
        redde;
    }
    (vacuum)genitor_tabella_statum_ponere(&o->tabella, &e.petitio,
        e.dispersiones);
    strcpy(o->electum_recens, clavis);
    o->index.apertus   = FALSUM;
    o->tabella.aperta  = VERUM;
}

/* ordo indicis electus actus */
interior vacuum
_indicem_agere (
    AmbulatorOfficina* o)
{
    s32 ordo = o->index.electus;

    si (o->indicis_gradus == ZEPHYRUM)
    {
        si (ordo < (s32)genitores_numerus(o->hospes.genitores))
        {
            o->indicis_projectum = (i32)ordo;
            _indicem_implere(o, I);
            redde;
        }
        _scaenam_relinquere(o);
        o->index.apertus = FALSUM;
        redde;
    }
    {
        constans Genitor* g =
            genitores_obtinere(o->hospes.genitores,
                o->indicis_projectum);

        si (ordo == ZEPHYRUM)
        {
            /* parametra: mundus projecti, si nondum apertus */
            si (   (o->scaena && o->tabella.genitor == g)
                || _scaenam_aperire(o, g, NIHIL))
            {
                o->index.apertus   = FALSUM;
                o->tabella.aperta  = VERUM;
            }
            redde;
        }
        si (ordo <= (s32)o->mundorum)
        {
            si (_scaenam_aperire(o, g,
                o->mundi_viae[ordo - I]))
            {
                o->index.apertus = FALSUM;
            }
            redde;
        }
        si (ordo <= (s32)(o->mundorum + o->electorum))
        {
            _electum_aperire(o, g,
                o->electa[ordo - I
                    - (s32)o->mundorum].clavis);
            redde;
        }
        si (ordo == (s32)(o->mundorum + o->electorum) + I)
        {
            _indicem_implere(o, ZEPHYRUM);
            redde;
        }
        /* ultimus: ex mundo probationis in mundum redit */
        _scaenam_relinquere(o);
        o->index.apertus = FALSUM;
    }
}

/* bulla selectionis aut Tab: quod apertum est claudit; aliter
 * tabellam (in mundo probationis) aut indicem projectorum aperit */
interior vacuum
_tabulas_commutare (
    AmbulatorOfficina* o)
{
    o->tabellae_gradus = ZEPHYRUM;
    si (o->tabella.aperta || o->index.apertus)
    {
        o->tabella.aperta  = FALSUM;
        o->index.apertus   = FALSUM;
        redde;
    }
    si (o->scaena)
    {
        o->tabella.aperta = VERUM;
        redde;
    }
    o->index.apertus = VERUM;
    _indicem_implere(o, ZEPHYRUM);
}

/* B aut Backspace in indice: gradus prior, aut clausura */
interior vacuum
_indicem_redire (
    AmbulatorOfficina* o)
{
    si (o->indicis_gradus > ZEPHYRUM)
    {
        _indicem_implere(o, ZEPHYRUM);
        redde;
    }
    o->index.apertus = FALSUM;
}

/* B in tabella: ad indicem projecti eius */
interior vacuum
_tabellam_relinquere (
    AmbulatorOfficina* o)
{
    o->tabella.aperta   = FALSUM;
    o->tabellae_gradus  = ZEPHYRUM;
    o->indicis_projectum  = _projectum_genitoris(o,
        o->tabella.genitor);
    o->index.apertus      = VERUM;
    _indicem_implere(o, I);
}

/* scaena restructa rem sub persona ponere potest: persona tunc in
 * locum proximum ubi stare licet movetur */
interior vacuum
_personam_liberare (
    AmbulatorOfficina* o)
{
    MundusLatusMontatio* m       = &o->ambulator->latus;
                    f32  x       = m->lusor.corpus.x;
                    f32  z       = m->lusor.corpus.z;
                    f32  radius  = m->lusor.corpus.radius;
                    i32  anulus;
                    i32  k;

    si (   !m->lusor.positum
        || mundus_solum_stare(&o->scaenae_solum, x, z, radius))
    {
        redde;
    }
    per (anulus = I; anulus <= XVI; anulus++)
    {
        per (k = ZEPHYRUM; k < XVI; k++)
        {
            f32 angulus = (f32)k * (6.2831853f / 16.0f);
            f32 novus_x = x
                + (f32)cos((duplex)angulus) * (f32)anulus * 0.75f;
            f32 novus_z = z
                + (f32)sin((duplex)angulus) * (f32)anulus * 0.75f;

            si (mundus_solum_stare(&o->scaenae_solum, novus_x,
                novus_z, radius))
            {
                (vacuum)mundus_latus_locum_dare(m, o->locus_vacuus,
                    &o->scaenae_solum, novus_x, novus_z);
                redde;
            }
        }
    }
}

/* petitio tabellae mutata: scaena nova in piscina nova; vetus ex
 * machina solvitur et perit. VERUM si restructa */
interior b32
_scaenam_denuo_struere (
    AmbulatorOfficina* o)
{
    GenitorScaenaDescriptio  d;
            constans Statua* statuae[GENITOR_SCAENA_REGULAE_MAXIMAE
                * GENITOR_SCAENA_FORMAE_MAXIMAE + I];
                    Piscina* piscina;
              GenitorScaena* nova;
                        i32  n;
                        i32  k;

    si (   !o->scaena
        || o->tabella.versio == o->scaenae_versio)
    {
        redde FALSUM;
    }
    o->scaenae_versio = o->tabella.versio;
    _scaenam_describere(o, &d);
    piscina = piscina_generare_dynamicum("ambulator_scaena",
        (memoriae_index)SCAENAE_PISCINA);
    nova = piscina ? genitor_scaena_struere(&d, piscina) : NIHIL;
    si (   !nova
        || !genitor_scaena_solum_transcribere(nova,
            &o->scaenae_solum, NIHIL))
    {
        si (piscina)
        {
            piscina_destruere(piscina);
        }
        redde FALSUM;
    }
    n = genitor_scaena_statuas(o->scaena, statuae,
        GENITOR_SCAENA_REGULAE_MAXIMAE * GENITOR_SCAENA_FORMAE_MAXIMAE
            + I);
    per (k = ZEPHYRUM; k < n; k++)
    {
        o->hospes.dimittere(o->hospes.contextus, statuae[k]);
    }
    piscina_destruere(o->scaenae_piscina);
    o->scaenae_piscina  = piscina;
    o->scaena           = nova;
    o->scaenarum++;
    _personam_liberare(o);
    _statum_scribere(o);
    redde VERUM;
}

/* quoque quadro: crux tenta valorem iterat; petitio mutata scaenam
 * restruit. VERUM si quid pingendum */
b32
ambulator_officina_curare (
    AmbulatorOfficina* o)
{
    s64 nunc    = o->hospes.nunc(o->hospes.contextus);
    b32 mutata  = FALSUM;

    si (   o->nota.apertus
        && nunc - o->notae_ms >= (s64)NOTAE_MORA)
    {
        o->nota.apertus = FALSUM;
        ambulator_pingendum_ponere(o->ambulator);
        mutata = VERUM;
    }
    si (!o->scaena)
    {
        redde mutata;
    }
    si (   o->tabella.aperta && o->tabellae_gradus != ZEPHYRUM
        && nunc - o->tabellae_ms
            >= (o->tabellae_iterat ? (s64)TABELLAE_ITERATIO
                : (s64)TABELLAE_MORA))
    {
        o->tabellae_iterat  = VERUM;
        o->tabellae_ms      = nunc;
        si (o->tabellae_dispersio
            ? genitor_tabella_dispersionem_mutare(&o->tabella,
                o->tabellae_gradus)
            : genitor_tabella_mutare(&o->tabella,
                o->tabellae_gradus))
        {
            ambulator_pingendum_ponere(o->ambulator);
        }
    }
    redde _scaenam_denuo_struere(o) || mutata;
}

/* bullae modo pressae dum tabella aperta est; aut bulla selectionis
 * quae eam aperit et claudit. VERUM: notitia consumpta (ambulator
 * eam vacuam accipit: persona stat) */
b32
ambulator_officina_moderari (
                       AmbulatorOfficina* o,
               constans ModeramenNotitia* notitia)
{
    GenitorTabella* t = &o->tabella;
               i32  bullae;
               i32  pressae;

    si (notitia->genus != MODERAMEN_NOTITIA_MUTATA)
    {
        redde FALSUM;
    }
    bullae             = notitia->lectio.bullae;
    pressae            = bullae & ~o->bullae_priores;
    o->bullae_priores  = bullae;
    si (pressae & ((i32)I << MODERAMEN_BULLA_SELECTIO))
    {
        _tabulas_commutare(o);
        ambulator_pingendum_ponere(o->ambulator);
        redde VERUM;
    }
    si (o->index.apertus)
    {
        si (pressae & ((i32)I << MODERAMEN_BULLA_CRUX_SURSUM))
        {
            genitor_index_movere(&o->index, -I);
        }
        si (pressae & ((i32)I << MODERAMEN_BULLA_CRUX_DEORSUM))
        {
            genitor_index_movere(&o->index, I);
        }
        si (pressae & ((i32)I << MODERAMEN_BULLA_INFERA))
        {
            _indicem_agere(o);
        }
        alioquin si (pressae & ((i32)I << MODERAMEN_BULLA_DEXTRA))
        {
            _indicem_redire(o);
        }
        ambulator_pingendum_ponere(o->ambulator);
        redde VERUM;
    }
    si (!t->aperta)
    {
        redde FALSUM;
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_DEXTRA))
    {
        _tabellam_relinquere(o);
        ambulator_pingendum_ponere(o->ambulator);
        redde VERUM;
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_CRUX_SURSUM))
    {
        genitor_tabella_movere(t, -I);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_CRUX_DEORSUM))
    {
        genitor_tabella_movere(t, I);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_INFERA))
    {
        _electum_servare(o);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_SINISTRA))
    {
        (vacuum)genitor_tabella_semen_novare(t);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_SUPERA))
    {
        (vacuum)genitor_tabella_restituere(t);
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_UMERUS_SINISTER))
    {
        si (!genitor_tabella_coetum_movere(t, -I))
        {
            (vacuum)genitor_tabella_tempus_movere(t, -I);
        }
    }
    si (pressae & ((i32)I << MODERAMEN_BULLA_UMERUS_DEXTER))
    {
        si (!genitor_tabella_coetum_movere(t, I))
        {
            (vacuum)genitor_tabella_tempus_movere(t, I);
        }
    }
    /* crux sinistra et dextra: semel statim, deinde tenta iterat */
    {
        s32 gradus = (bullae & ((i32)I << MODERAMEN_BULLA_CRUX_DEXTRA))
            ? I
            : (bullae & ((i32)I << MODERAMEN_BULLA_CRUX_SINISTRA))
                ? -I : ZEPHYRUM;

        si (gradus != o->tabellae_gradus)
        {
            o->tabellae_gradus  = gradus;
            o->tabellae_iterat  = FALSUM;
            o->tabellae_ms      = o->hospes.nunc(o->hospes.contextus);
            o->tabellae_dispersio
                = notitia->lectio.trahens_sinister
                    > AMBULATOR_OFFICINA_TRAHENS;
            si (o->tabellae_dispersio)
            {
                (vacuum)genitor_tabella_dispersionem_mutare(t, gradus);
            }
            alioquin
            {
                (vacuum)genitor_tabella_mutare(t, gradus);
            }
        }
    }
    ambulator_pingendum_ponere(o->ambulator);
    redde VERUM;
}

/* claves tabellae: Tab aperit et claudit; aperta sagittas, r,
 * Backspace, virgulam et punctum capit. VERUM si consumpta */
b32
ambulator_officina_clavis (
              AmbulatorOfficina* o,
               constans Eventus* e)
{
    GenitorTabella* t      = &o->tabella;
               s32  codex  = (s32)e->datum.clavis.codex;

    si (e->genus != EVENTUS_CLAVIS_DEPRESSUS)
    {
        redde FALSUM;
    }
    si (codex == EVENTUS_CODEX_TABULA)
    {
        _tabulas_commutare(o);
    }
    alioquin si (o->index.apertus)
    {
        si (codex == EVENTUS_CODEX_SAGITTA_SURSUM)
        {
            genitor_index_movere(&o->index, -I);
        }
        alioquin si (codex == EVENTUS_CODEX_SAGITTA_DEORSUM)
        {
            genitor_index_movere(&o->index, I);
        }
        alioquin si (codex == EVENTUS_CODEX_REDITUS)
        {
            _indicem_agere(o);
        }
        alioquin si (codex == EVENTUS_CODEX_RETRORSUM)
        {
            _indicem_redire(o);
        }
        alioquin si (codex == EVENTUS_CODEX_EFFUGIUM)
        {
            o->index.apertus = FALSUM;
        }
        /* index apertus claves omnes capit (persona stat) */
    }
    alioquin si (!t->aperta)
    {
        redde FALSUM;
    }
    alioquin si (codex == EVENTUS_CODEX_SAGITTA_SURSUM)
    {
        genitor_tabella_movere(t, -I);
    }
    alioquin si (codex == EVENTUS_CODEX_SAGITTA_DEORSUM)
    {
        genitor_tabella_movere(t, I);
    }
    alioquin si (codex == EVENTUS_CODEX_SAGITTA_SINISTRA)
    {
        (vacuum)genitor_tabella_mutare(t, -I);
    }
    alioquin si (codex == EVENTUS_CODEX_SAGITTA_DEXTRA)
    {
        (vacuum)genitor_tabella_mutare(t, I);
    }
    alioquin si (codex == EVENTUS_CODEX_UNCUS_SINISTER)
    {
        (vacuum)genitor_tabella_dispersionem_mutare(t, -I);
    }
    alioquin si (codex == EVENTUS_CODEX_UNCUS_DEXTER)
    {
        (vacuum)genitor_tabella_dispersionem_mutare(t, I);
    }
    alioquin si (codex == EVENTUS_CODEX_REDITUS)
    {
        _electum_servare(o);
    }
    alioquin si (codex == EVENTUS_CODEX_RETRORSUM)
    {
        (vacuum)genitor_tabella_restituere(t);
    }
    alioquin si (codex == EVENTUS_CODEX_EFFUGIUM)
    {
        _tabellam_relinquere(o);
    }
    alioquin si (codex == EVENTUS_CODEX_VIRGULA)
    {
        si (!genitor_tabella_coetum_movere(t, -I))
        {
            (vacuum)genitor_tabella_tempus_movere(t, -I);
        }
    }
    alioquin si (codex == EVENTUS_CODEX_PUNCTUM)
    {
        si (!genitor_tabella_coetum_movere(t, I))
        {
            (vacuum)genitor_tabella_tempus_movere(t, I);
        }
    }
    alioquin si (codex == EVENTUS_CODEX_LITTERAE + XVII)
    {
        /* r: semen novum */
        (vacuum)genitor_tabella_semen_novare(t);
    }
    alioquin
    {
        redde FALSUM;
    }
    ambulator_pingendum_ponere(o->ambulator);
    redde VERUM;
}

vacuum
ambulator_officina_claudere (
    AmbulatorOfficina* o)
{
    si (o->scaenae_piscina)
    {
        piscina_destruere(o->scaenae_piscina);
        o->scaenae_piscina  = NIHIL;
        o->scaena           = NIHIL;
    }
}
