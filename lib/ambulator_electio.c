/* ambulator_electio.c - vide ambulator_electio.h */

#include "ambulator_electio.h"
#include "chorda.h"
#include "experientia.h"
#include "fasti.h"
#include "harena_fenestra.h"
#include "index_volvendus.h"
#include "personae_ludi.h"
#include <stdio.h>
#include <string.h>

#define PERSONA_VETUS     "mushroom"   /* quam ambulator sine electione
                                        * dat */
#define TITULUS_VETUS     "Adventurer"
#define BACULI_LIMEN      0.6f
#define REPETITIO_MORA    XX
#define REPETITIO_GRADUS  VI

#define LITTERA           6
#define PAGINA_X          202
#define PAGINA_LATITUDO   114
#define PAGINA_Y          4
#define PAGINA_ALTITUDO   172
#define ORDO_PRIMUS       19
#define NOMINIS_Y         116          /* figurae omnes supra */
#define ORDINIS_SPATIUM   19
#define ORDINIS_LITTERAE  17           /* quot in linea capiantur */
#define FIGURAE_SPATIUM   11
#define VIRGULAE_X        (PAGINA_X + PAGINA_LATITUDO - III)
#define VIRGULAE_LATITUDO II
#define SCAENAE_MEDIUM    100
#define NOMINIS_ALTITUDO  24           /* "Name" et nomen sub eo */

#define ALBUS       RGB(250, 250, 240)
#define CLARUS      RGB(200, 208, 212)
#define PALLIDUS    RGB(150, 160, 172)
#define AURUM       RGB(255, 210, 90)
#define RUBER       RGB(255, 130, 110)
#define UMBRA       RGB(20, 24, 32)
#define PAGINA      RGBA(12, 16, 24, 176)
#define ELECTA      RGBA(70, 84, 104, 230)
#define VIRGULA     RGB(150, 160, 172)


/* ==================================================
 * Status
 * ================================================== */

constans character*
ambulator_electio_titulus (
    constans AmbulatorServatum* s)
{
    redde s->visum.p.titulus[ZEPHYRUM] ? s->visum.p.titulus
        : TITULUS_VETUS;
}

interior constans AmbulatorServatum*
_servatum (
    constans AmbulatorElectio* e)
{
    redde e->electa < e->servata.numerus
        ? &e->servata.servata[e->electa] : NIHIL;
}

interior i32
_persona_possessionum (
    constans Possessiones* p)
{
    i32 k = personam_ludi_invenire(p->persona);

    redde k < PERSONAE_LUDI ? k : personam_ludi_invenire(PERSONA_VETUS);
}

interior i32
_persona_servati (
    constans AmbulatorServatum* s)
{
    redde _persona_possessionum(&s->visum.p);
}

/* lineae: servata, deinde una: "nova", aut plenum esse */
interior i32
_linearum (
    constans AmbulatorElectio* e)
{
    redde e->servata.numerus + I;
}

interior vacuum
_fenestras_sequi (
    AmbulatorElectio* e)
{
    e->ordo_primus   = index_volvendus_sequi(e->ordo_primus, e->electa,
        AMBULATOR_ELECTIONIS_ORDINES, _linearum(e));
    e->figura_prima  = index_volvendus_sequi(e->figura_prima,
        e->persona,
        AMBULATOR_ELECTIONIS_FIGURAE, PERSONAE_LUDI);
}

/* nomen primum quo nemo adhuc utitur */
interior i32
_titulus_liber (
    constans AmbulatorServata* s)
{
    i32 t;
    i32 k;

    per (t = ZEPHYRUM; t < PERSONARUM_NOMINA; t++)
    {
        per (k = ZEPHYRUM; k < s->numerus; k++)
        {
            si (strcmp(s->servata[k].visum.p.titulus, nomen_personae(t))
                == ZEPHYRUM)
            {
                frange;
            }
        }
        si (k == s->numerus)
        {
            redde t;
        }
    }
    redde ZEPHYRUM;
}

interior vacuum
_creationem_aperire (
    AmbulatorElectio* e,
                 b32  vetus)
{
    e->modus    = AMBULATOR_ELECTIO_CREATIO;
    e->vetus    = vetus;
    e->persona  = vetus ? _persona_servati(_servatum(e)) : ZEPHYRUM;
    e->titulus  = _titulus_liber(&e->servata);
    _fenestras_sequi(e);
}

/* nullum sanum: servatum primum quod legi non potest, ne homo sine causa
 * cognita de novo incipiat. Quae alius ludus tenet sana sunt: illis
 * "New character" eligitur, id est numerus */
interior i32
_illegibile_primum (
    constans AmbulatorServata* s)
{
    i32 k;

    per (k = ZEPHYRUM; k < s->numerus; k++)
    {
        si (s->servata[k].visum.status != LUDUS_SERVATUS_OCCUPATUS)
        {
            redde k;
        }
    }
    redde s->numerus;
}

b32
ambulator_electio_aperire (
      AmbulatorElectio* e,
    constans character* prima,
    constans character* via)
{
    /* @prima et @via ipsius @e esse possunt: ante leguntur quam
     * quidquid purgatur */
    b32 bene = ambulator_servata_legere(&e->servata, prima);

    e->electa = via ? ambulator_servatum_invenire(&e->servata, via)
        : e->servata.numerus;
    e->modus          = AMBULATOR_ELECTIO_INDEX;
    e->persona        = ZEPHYRUM;
    e->titulus        = ZEPHYRUM;
    e->ordo_primus    = ZEPHYRUM;
    e->figura_prima   = ZEPHYRUM;
    e->trahitur       = FALSUM;
    e->vetus          = FALSUM;
    e->monitum        = NIHIL;
    e->via[ZEPHYRUM]  = '\0';
    e->tenta          = (i32)ELECTIO_ACTIONES;
    e->tenta_gradus   = ZEPHYRUM;
    si (!bene)
    {
        redde FALSUM;
    }
    si (e->electa >= e->servata.numerus)
    {
        e->electa = e->servata.novissimum;
    }
    si (e->electa >= e->servata.numerus)
    {
        e->electa = _illegibile_primum(&e->servata);
    }
    _fenestras_sequi(e);
    si (e->servata.numerus == ZEPHYRUM)
    {
        _creationem_aperire(e, FALSUM);
    }
    redde VERUM;
}

/* figura et nomen in plagulam; cetera eius manent */
interior b32
_creare (
    AmbulatorElectio* e,
                 s64  tempus)
{
      constans character* via = e->vetus ? _servatum(e)->via
          : e->servata.libera;
                 Piscina* scheda;
    PossessionesServatae* s;
     LudusServatusStatus  status;
            Possessiones  p;
                     b32  factum;

    scheda = piscina_generare_dynamicum("ambulator_electio", LXIV * M);
    si (!scheda)
    {
        redde FALSUM;
    }
    s       = possessiones_aperire(via, scheda, &p, &status);
    factum  = s != NIHIL;
    si (factum)
    {
        possessiones_nominare(&p, persona_ludi(e->persona)->titulus,
            nomen_personae(e->titulus));
        factum = possessiones_servare(s, &p, tempus);
        possessiones_claudere(s);
    }
    piscina_destruere(scheda);
    si (factum)
    {
        strcpy(e->via, via);
    }
    redde factum;
}

interior AmbulatorElectioExitus
_in_creatione (
    AmbulatorElectio* e,
        ElectioActio  actio,
                 s64  tempus)
{
    commutatio (actio)
    {
        /* figurae index verticalis sunt, nomen linea una */
        casus ELECTIO_ACTIO_SURSUM:
            e->persona = (e->persona + PERSONAE_LUDI - I)
                % PERSONAE_LUDI;
            frange;
        casus ELECTIO_ACTIO_DEORSUM:
            e->persona = (e->persona + I) % PERSONAE_LUDI;
            frange;
        casus ELECTIO_ACTIO_PRIOR:
            e->titulus = (e->titulus + PERSONARUM_NOMINA - I)
                % PERSONARUM_NOMINA;
            frange;
        casus ELECTIO_ACTIO_PROXIMA:
            e->titulus = (e->titulus + I) % PERSONARUM_NOMINA;
            frange;
        casus ELECTIO_ACTIO_ELIGERE:
            si (_creare(e, tempus))
            {
                redde AMBULATOR_ELECTIO_INTRAT;
            }
            e->monitum = "This character could not be saved";
            frange;
        casus ELECTIO_ACTIO_REDIRE:
        casus ELECTIO_ACTIO_EXIRE:
            e->modus = AMBULATOR_ELECTIO_INDEX;
            frange;
        casus ELECTIO_ACTIO_SEPONERE:
        casus ELECTIO_ACTIO_HORTUS:
        casus ELECTIO_ACTIO_MUNDUS:
        casus ELECTIO_ACTIO_MUNDUS_PRIOR:
        casus ELECTIO_ACTIONES:
        ordinarius:
            frange;
    }
    redde AMBULATOR_ELECTIO_MANET;
}

/* servatum laesum: quid offerri possit */
interior vacuum
_exemplar_offerre (
              AmbulatorElectio* e,
    constans AmbulatorServatum* s)
{
    possessiones_exemplar_quaerere(s->via, &e->exemplar);
    commutatio (e->exemplar.inventio)
    {
        casus LUDUS_EXEMPLAR_INVENTUM:
            e->modus = AMBULATOR_ELECTIO_REDDENDA;
            frange;
        casus LUDUS_EXEMPLAR_IMPEDITUM:
            e->monitum = "No backup check. Is the disk full?";
            frange;
        casus LUDUS_EXEMPLAR_NULLUM:
        ordinarius:
            e->monitum = "Damaged, and no good backup";
            frange;
    }
}

interior AmbulatorElectioExitus
_lineam_eligere (
    AmbulatorElectio* e)
{
    constans AmbulatorServatum* s = _servatum(e);

    si (!s)
    {
        si (e->servata.libera[ZEPHYRUM])
        {
            _creationem_aperire(e, FALSUM);
        }
        alioquin
        {
            e->monitum = "No room left. Remove one first";
        }
        redde AMBULATOR_ELECTIO_MANET;
    }
    si (s->visum.status == LUDUS_SERVATUS_OCCUPATUS)
    {
        e->monitum = "Another running game is using it";
        redde AMBULATOR_ELECTIO_MANET;
    }
    si (s->visum.status == LUDUS_SERVATUS_LAESUS)
    {
        _exemplar_offerre(e, s);
        redde AMBULATOR_ELECTIO_MANET;
    }
    si (s->visum.status != LUDUS_SERVATUS_BONUS)
    {
        e->monitum = s->visum.status == LUDUS_SERVATUS_NOVIOR
            ? "Saved by a newer version"
            : s->visum.status == LUDUS_SERVATUS_ALIENUS
            ? "This save is from another game"
            : s->visum.status == LUDUS_SERVATUS_INACCESSUS
            ? "Cannot open it. Is the disk full?"
            : "This save cannot be read";
        redde AMBULATOR_ELECTIO_MANET;
    }
    si (personam_ludi_invenire(s->visum.p.persona) == PERSONAE_LUDI)
    {
        _creationem_aperire(e, VERUM);
        redde AMBULATOR_ELECTIO_MANET;
    }
    strcpy(e->via, s->via);
    redde AMBULATOR_ELECTIO_INTRAT;
}

interior vacuum
_mundum_vertere (
    AmbulatorElectio* e,
                 i32  gradus)
{
    si (e->mundorum > ZEPHYRUM)
    {
        e->mundus = (e->mundus + gradus) % e->mundorum;
    }
}

interior AmbulatorElectioExitus
_in_indice (
    AmbulatorElectio* e,
        ElectioActio  actio)
{
    i32 n = _linearum(e);

    commutatio (actio)
    {
        casus ELECTIO_ACTIO_SURSUM:
            e->electa = (e->electa + n - I) % n;
            frange;
        casus ELECTIO_ACTIO_DEORSUM:
            e->electa = (e->electa + I) % n;
            frange;
        casus ELECTIO_ACTIO_ELIGERE:
            redde _lineam_eligere(e);
        casus ELECTIO_ACTIO_SEPONERE:
            si (_servatum(e))
            {
                e->modus = AMBULATOR_ELECTIO_SEPONENDA;
            }
            frange;
        casus ELECTIO_ACTIO_EXIRE:
            redde AMBULATOR_ELECTIO_EXIT;
        casus ELECTIO_ACTIO_HORTUS:
            /* servatum quod ludi non potest nec hortum aperit; vetus
             * figuram ante accipit */
            redde _servatum(e)
                && _lineam_eligere(e) == AMBULATOR_ELECTIO_INTRAT
                ? AMBULATOR_ELECTIO_HORTUM_INTRAT
                : AMBULATOR_ELECTIO_MANET;
        casus ELECTIO_ACTIO_PICTURA:
            redde e->pictura ? AMBULATOR_ELECTIO_PICTURAM_MUTAT
                : AMBULATOR_ELECTIO_MANET;
        casus ELECTIO_ACTIO_PROXIMA:
        casus ELECTIO_ACTIO_MUNDUS:
            _mundum_vertere(e, I);
            frange;
        casus ELECTIO_ACTIO_PRIOR:
        casus ELECTIO_ACTIO_MUNDUS_PRIOR:
            _mundum_vertere(e, e->mundorum - I);
            frange;
        casus ELECTIO_ACTIO_REDIRE:
        casus ELECTIO_ACTIONES:
        ordinarius:
            frange;
    }
    redde AMBULATOR_ELECTIO_MANET;
}

interior vacuum
_seponere (
    AmbulatorElectio* e)
{
    Piscina* scheda = piscina_generare_dynamicum("ambulator_electio",
        LXIV * M);

    e->modus = AMBULATOR_ELECTIO_INDEX;
    si (   !scheda || !ambulator_servatum_seponere(&e->servata,
               e->electa, scheda))
    {
        e->monitum = "It could not be put away";
    }
    si (scheda)
    {
        piscina_destruere(scheda);
    }
    si (e->electa > ZEPHYRUM && e->electa >= e->servata.numerus)
    {
        e->electa = e->servata.numerus ? e->servata.numerus - I
            : ZEPHYRUM;
    }
}

/* homo annuit: exemplar servatum fit, persona statim intrat */
interior AmbulatorElectioExitus
_reddere (
    AmbulatorElectio* e)
{
    LudusRestitutio exitus = possessiones_restituere(_servatum(e)->via,
        &e->exemplar);

    e->modus = AMBULATOR_ELECTIO_INDEX;
    (vacuum)ambulator_servata_legere(&e->servata, e->servata.prima);
    si (exitus == LUDUS_RESTITUTUS)
    {
        redde _lineam_eligere(e);
    }
    e->monitum = exitus == LUDUS_RESTITUTIO_VETITA
        ? "The save changed. Look again"
        : "Backup not opened. Is disk full?";
    redde AMBULATOR_ELECTIO_MANET;
}

interior AmbulatorElectioExitus
_in_reddenda (
    AmbulatorElectio* e,
        ElectioActio  actio)
{
    si (actio == ELECTIO_ACTIO_ELIGERE)
    {
        redde _reddere(e);
    }
    si (   actio == ELECTIO_ACTIO_REDIRE
        || actio == ELECTIO_ACTIO_EXIRE)
    {
        e->modus    = AMBULATOR_ELECTIO_INDEX;
        e->monitum  = "Not opened. Nothing was changed";
    }
    redde AMBULATOR_ELECTIO_MANET;
}

interior AmbulatorElectioExitus
_in_modo (
    AmbulatorElectio* e,
        ElectioActio  actio,
                 s64  tempus)
{
    commutatio (e->modus)
    {
        casus AMBULATOR_ELECTIO_CREATIO:
            redde _in_creatione(e, actio, tempus);
        casus AMBULATOR_ELECTIO_SEPONENDA:
            si (actio == ELECTIO_ACTIO_ELIGERE)
            {
                _seponere(e);
            }
            alioquin si (   actio == ELECTIO_ACTIO_REDIRE
                         || actio == ELECTIO_ACTIO_EXIRE)
            {
                e->modus = AMBULATOR_ELECTIO_INDEX;
            }
            redde AMBULATOR_ELECTIO_MANET;
        casus AMBULATOR_ELECTIO_REDDENDA:
            redde _in_reddenda(e, actio);
        casus AMBULATOR_ELECTIO_INDEX:
        ordinarius:
            redde _in_indice(e, actio);
    }
}

AmbulatorElectioExitus
ambulator_electio_agere (
    AmbulatorElectio* e,
        ElectioActio  actio,
                 s64  tempus)
{
    AmbulatorElectioExitus exitus;

    e->monitum  = NIHIL;
    exitus      = _in_modo(e, actio, tempus);
    _fenestras_sequi(e);
    redde exitus;
}

i32
ambulator_electio_persona (
    constans AmbulatorElectio* e)
{
    constans AmbulatorServatum* s = _servatum(e);

    si (e->modus == AMBULATOR_ELECTIO_CREATIO)
    {
        redde e->persona;
    }
    si (e->modus == AMBULATOR_ELECTIO_REDDENDA)
    {
        redde _persona_possessionum(&e->exemplar.visum.p);
    }
    redde s && s->visum.status == LUDUS_SERVATUS_BONUS
        ? _persona_servati(s) : PERSONAE_LUDI;
}

constans Peculium*
ambulator_electio_peculium (
    constans AmbulatorElectio* e)
{
    constans AmbulatorServatum* s = _servatum(e);

    si (e->modus == AMBULATOR_ELECTIO_REDDENDA)
    {
        redde &e->exemplar.visum.p.peculium;
    }
    redde (e->modus != AMBULATOR_ELECTIO_CREATIO || e->vetus) && s
        && s->visum.status == LUDUS_SERVATUS_BONUS
        ? &s->visum.p.peculium : NIHIL;
}


/* ==================================================
 * Claves
 * ================================================== */

/* directio nunc tenta; ELECTIO_ACTIONES: nulla */
interior ElectioActio
_directio (
    constans Ligamina* l)
{
    f32 dextrorsum  = ligamina_axis(l, HARENA_ACTIO_SINISTRORSUM,
        HARENA_ACTIO_DEXTRORSUM, ligamina_baculus(l).dextrorsum);
    f32 sursum      = ligamina_axis(l, HARENA_ACTIO_DEORSUM,
        HARENA_ACTIO_SURSUM, ligamina_baculus(l).sursum);
    f32 latum = dextrorsum < 0.0f ? -dextrorsum : dextrorsum;
    f32 altum = sursum < 0.0f ? -sursum : sursum;

    si (latum < BACULI_LIMEN && altum < BACULI_LIMEN)
    {
        redde ELECTIO_ACTIONES;
    }
    si (latum > altum)
    {
        redde dextrorsum > 0.0f ? ELECTIO_ACTIO_PROXIMA
            : ELECTIO_ACTIO_PRIOR;
    }
    redde sursum > 0.0f ? ELECTIO_ACTIO_SURSUM : ELECTIO_ACTIO_DEORSUM;
}

AmbulatorElectioExitus
ambulator_electio_curare (
    AmbulatorElectio* e,
            Ligamina* l,
                 s64  tempus)
{
    hic_manens constans structura {
                 i32 clavis;
        ElectioActio actio;
    } CLAVES[] = {
        { HARENA_ACTIO_SURSUM, ELECTIO_ACTIO_SURSUM },
        { HARENA_ACTIO_DEORSUM, ELECTIO_ACTIO_DEORSUM },
        { HARENA_ACTIO_SINISTRORSUM, ELECTIO_ACTIO_PRIOR },
        { HARENA_ACTIO_DEXTRORSUM, ELECTIO_ACTIO_PROXIMA },
        { HARENA_ACTIO_PERSONA_PRIOR, ELECTIO_ACTIO_PRIOR },
        { HARENA_ACTIO_PERSONA, ELECTIO_ACTIO_PROXIMA },
        { HARENA_ACTIO_SALTUS, ELECTIO_ACTIO_ELIGERE },
        { HARENA_ACTIO_ITERUM, ELECTIO_ACTIO_ELIGERE },
        { HARENA_ACTIO_FUGA, ELECTIO_ACTIO_REDIRE },
        { HARENA_ACTIO_ICTUS, ELECTIO_ACTIO_SEPONERE },
        { HARENA_ACTIO_PAUSA, ELECTIO_ACTIO_EXIRE },
        { HARENA_ACTIO_TELUM, ELECTIO_ACTIO_MUNDUS },
        { HARENA_ACTIO_TELUM_PRIUS, ELECTIO_ACTIO_MUNDUS_PRIOR },
        { HARENA_ACTIO_TABELLA, ELECTIO_ACTIO_PICTURA }
    };
    AmbulatorElectioExitus exitus    = AMBULATOR_ELECTIO_MANET;
              ElectioActio directio  = _directio(l);
              ElectioActio prima     = ELECTIO_ACTIONES;
                       i32 k;

    /* ictus omnes leguntur, unus agitur: nullus in gradum proximum aut
     * in ludum manet */
    per (k = ZEPHYRUM; k < (i32)HARENA_ACTIONES; k++)
    {
        b32 ictus = ligamina_ictum(l, k);
        i32 j;

        per (j = ZEPHYRUM; ictus && prima == ELECTIO_ACTIONES
            && j < (i32)(magnitudo(CLAVES)
            / magnitudo(CLAVES[ZEPHYRUM])); j++)
        {
            si (CLAVES[j].clavis == k)
            {
                prima = CLAVES[j].actio;
            }
            /* Y, F, G: in creatione nomen, in indice hortus */
            si (   e->modus == AMBULATOR_ELECTIO_INDEX
                && (   k == (i32)HARENA_ACTIO_PERSONA
                    || k == (i32)HARENA_ACTIO_PERSONA_PRIOR))
            {
                prima = ELECTIO_ACTIO_HORTUS;
            }
        }
    }
    si ((i32)directio != e->tenta)
    {
        e->tenta         = (i32)directio;
        e->tenta_gradus  = ZEPHYRUM;
    }
    si (directio != ELECTIO_ACTIONES)
    {
        /* clavis directionis ictum quoque dedit: semel agitur */
        b32 agenda = e->tenta_gradus == ZEPHYRUM
            || (e->tenta_gradus > REPETITIO_MORA
            && e->tenta_gradus % REPETITIO_GRADUS == ZEPHYRUM);

        e->tenta_gradus++;
        si (prima == ELECTIO_ACTIONES && agenda)
        {
            prima = directio;
        }
    }
    si (prima != ELECTIO_ACTIONES)
    {
        exitus = ambulator_electio_agere(e, prima, tempus);
    }
    redde exitus;
}

/* quaestio patet: index interim quiescit */
interior b32
_rogat (
    constans AmbulatorElectio* e)
{
    redde e->modus == AMBULATOR_ELECTIO_SEPONENDA
        || e->modus == AMBULATOR_ELECTIO_REDDENDA;
}

vacuum
ambulator_electio_tangere (
    AmbulatorElectio* e,
                 s32  x,
                 s32  y)
{
    s32 linea;

    si (   x < PAGINA_X || x >= PAGINA_X + PAGINA_LATITUDO
        || y < ORDO_PRIMUS - II || y >= PAGINA_Y + PAGINA_ALTITUDO
        || _rogat(e))
    {
        redde;
    }
    e->monitum  = NIHIL;
    linea       = y - (ORDO_PRIMUS - II);
    si (e->modus == AMBULATOR_ELECTIO_INDEX)
    {
        linea = linea / ORDINIS_SPATIUM;
        si (   linea < (s32)AMBULATOR_ELECTIONIS_ORDINES
            && (i32)linea + e->ordo_primus < _linearum(e))
        {
            e->electa = (i32)linea + e->ordo_primus;
            si (!_servatum(e))
            {
                (vacuum)_lineam_eligere(e);
            }
        }
        redde;
    }
    linea /= FIGURAE_SPATIUM;
    si (   linea < (s32)AMBULATOR_ELECTIONIS_FIGURAE
        && (i32)linea + e->figura_prima < PERSONAE_LUDI)
    {
        e->persona = (i32)linea + e->figura_prima;
    }
    alioquin si (y >= NOMINIS_Y && y < NOMINIS_Y + NOMINIS_ALTITUDO)
    {
        e->titulus = (e->titulus + (x < PAGINA_X + PAGINA_LATITUDO / II
            ? PERSONARUM_NOMINA - I : I)) % PERSONARUM_NOMINA;
    }
}

vacuum
ambulator_electio_trahere (
    AmbulatorElectio* e,
                 b32  tentus,
                 s32  x,
                 s32  y,
                 s32  deorsum)
{
    b32 creatio = e->modus == AMBULATOR_ELECTIO_CREATIO;
    s32 finis   = creatio ? ORDO_PRIMUS - I
        + AMBULATOR_ELECTIONIS_FIGURAE * FIGURAE_SPATIUM
        : PAGINA_Y + PAGINA_ALTITUDO;

    si (   !tentus || _rogat(e)
        || x < PAGINA_X || x >= PAGINA_X + PAGINA_LATITUDO
        || y < PAGINA_Y || y >= finis)
    {
        e->trahitur = FALSUM;
        redde;
    }
    si (!e->trahitur)
    {
        e->trahitur   = VERUM;
        e->tracta_ab  = creatio ? e->figura_prima : e->ordo_primus;
    }
    si (creatio)
    {
        e->figura_prima = index_volvendus_trahere(e->tracta_ab, deorsum,
            FIGURAE_SPATIUM, AMBULATOR_ELECTIONIS_FIGURAE,
            PERSONAE_LUDI);
        redde;
    }
    e->ordo_primus = index_volvendus_trahere(e->tracta_ab, deorsum,
        ORDINIS_SPATIUM, AMBULATOR_ELECTIONIS_ORDINES, _linearum(e));
}


/* ==================================================
 * Pictura
 * ================================================== */

nomen structura {
    TabulaPixelorum* tabula;
            Piscina* piscina;
} Penicillus;

interior vacuum
_textum (
              Penicillus* p,
                     i32  x,
                     i32  y,
                     i32  color,
     constans character* textus)
{
    chorda t = chorda_ex_literis(textus, p->piscina);

    tabula_pixelorum_pingere_chordam(p->tabula, x + I, y + I, t, UMBRA);
    tabula_pixelorum_pingere_chordam(p->tabula, x, y, t, color);
}

interior vacuum
_medium (
              Penicillus* p,
                     i32  x,
                     i32  y,
                     i32  color,
      constans character* textus)
{
    _textum(p, x - (i32)strlen(textus) * LITTERA / II, y, color,
        textus);
}

interior vacuum
_campum (
    Penicillus* p,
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
            tabula_pixelorum_ponere_pixelum(p->tabula, x + i, y + j,
                color);
        }
    }
}

interior constans character*
_status_titulus (
    constans AmbulatorServatum* s)
{
    si (s->visum.status == LUDUS_SERVATUS_OCCUPATUS)
    {
        redde "in another game";
    }
    si (s->visum.status == LUDUS_SERVATUS_LAESUS)
    {
        redde "damaged";
    }
    si (s->visum.status == LUDUS_SERVATUS_NOVIOR)
    {
        redde "newer version";
    }
    si (s->visum.status != LUDUS_SERVATUS_BONUS)
    {
        redde "cannot be read";
    }
    si (personam_ludi_invenire(s->visum.p.persona) == PERSONAE_LUDI)
    {
        redde "choose a figure";
    }
    redde persona_ludi(_persona_servati(s))->monstrandus;
}

/* ubi fenestra in indice sit; index qui totus videtur nullam habet */
interior vacuum
_virgulam_pingere (
    Penicillus* p,
           i32  y,
           i32  altitudo,
           i32  prima,
           i32  visae,
           i32  omnes)
{
    i32 virgulae_y;
    i32 alta;

    si (index_volvendus_virgula(prima, visae, omnes, altitudo,
        &virgulae_y, &alta))
    {
        _campum(p, VIRGULAE_X, y + virgulae_y, VIRGULAE_LATITUDO, alta,
            VIRGULA);
    }
}

interior vacuum
_indicem_pingere (
                    Penicillus* p,
    constans AmbulatorElectio* e)
{
    character linea[ORDINIS_LITTERAE + I];
          i32 n = _linearum(e);
          i32 k;

    _campum(p, PAGINA_X, PAGINA_Y, PAGINA_LATITUDO, PAGINA_ALTITUDO,
        PAGINA);
    _medium(p, PAGINA_X + PAGINA_LATITUDO / II, PAGINA_Y + IV, ALBUS,
        "Characters");
    per (k = e->ordo_primus; k < n
        && k < e->ordo_primus + AMBULATOR_ELECTIONIS_ORDINES; k++)
    {
        i32 y      = ORDO_PRIMUS + (k - e->ordo_primus)
            * ORDINIS_SPATIUM;
        i32 color  = k == e->electa ? AURUM : CLARUS;

        si (k == e->electa)
        {
            _campum(p, PAGINA_X + II, y - II, PAGINA_LATITUDO - IV,
                ORDINIS_SPATIUM, ELECTA);
        }
        si (k == e->servata.numerus && e->servata.libera[ZEPHYRUM])
        {
            _textum(p, PAGINA_X + VI, y + III, color,
                "+ New character");
            perge;
        }
        si (k == e->servata.numerus)
        {
            sprintf(linea, "List is full (%u)",
                (insignatus integer)AMBULATOR_SERVATA_MAXIMA);
            _textum(p, PAGINA_X + VI, y, color, linea);
            _textum(p, PAGINA_X + VI, y + VIII, PALLIDUS,
                "remove one first");
            perge;
        }
        sprintf(linea, "%.*s", (integer)ORDINIS_LITTERAE,
            ambulator_electio_titulus(&e->servata.servata[k]));
        _textum(p, PAGINA_X + VI, y, color, linea);
        sprintf(linea, "%.*s", (integer)ORDINIS_LITTERAE,
            _status_titulus(&e->servata.servata[k]));
        _textum(p, PAGINA_X + VI, y + VIII, PALLIDUS, linea);
    }
    _virgulam_pingere(p, ORDO_PRIMUS - II,
        AMBULATOR_ELECTIONIS_ORDINES * ORDINIS_SPATIUM, e->ordo_primus,
        AMBULATOR_ELECTIONIS_ORDINES, n);
}

/* bullae in vitro sub textu locum petunt */
interior i32
_sub_figura (
    constans AmbulatorElectio* e)
{
    redde e->per_digitum ? 129 : 137;
}

/* sub figura: nomen, figura, quid habeat */
interior vacuum
_spectatam_pingere (
                    Penicillus* p,
    constans AmbulatorElectio* e)
{
     constans AmbulatorServatum* s = _servatum(e);
              constans Peculium* c = ambulator_electio_peculium(e);
                      character  textus[LXXX];
                            i32  k;

    si (!s)
    {
        redde;
    }
    si (!c)
    {
        _medium(p, SCAENAE_MEDIUM, _sub_figura(e), AURUM,
            ambulator_electio_titulus(s));
        redde;
    }
    sprintf(textus, "%.20s, level %d", ambulator_electio_titulus(s),
        experientia_gradus(&s->visum.p.artes));
    _medium(p, SCAENAE_MEDIUM, _sub_figura(e), AURUM, textus);
    k = (i32)sprintf(textus, "%ld %s", (longus)c->nummi,
        peculium_nummi_titulus(c->nummi));
    si (c->res[PECULIUM_ASSECLA] > ZEPHYRUM)
    {
        sprintf(textus + k, ", %ld %s",
            (longus)c->res[PECULIUM_ASSECLA],
            c->res[PECULIUM_ASSECLA] == I ? "seedling" : "seedlings");
    }
    _medium(p, SCAENAE_MEDIUM, _sub_figura(e) + IX, CLARUS, textus);
}

/* servatum laesum: cuius et quando scriptum sit quod offertur */
interior vacuum
_exemplar_pingere (
                    Penicillus* p,
    constans AmbulatorElectio* e)
{
    hic_manens constans character* constans MENSES[] = {
        "Jan", "Feb", "Mar", "Apr", "May", "Jun",
        "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"
    };
    constans Possessiones* o  = &e->exemplar.visum.p;
                 DiesHora  d  = fasti_ex_unix_localis(
                     e->exemplar.visum.tempus / 1000);
               character textus[LXXX];

    _medium(p, SCAENAE_MEDIUM, VIII, RUBER, "This save is damaged");
    _medium(p, SCAENAE_MEDIUM, XVIII, CLARUS, "A backup was found:");
    sprintf(textus, "%.14s, %.14s", o->titulus[ZEPHYRUM] ? o->titulus
        : TITULUS_VETUS, persona_ludi(_persona_possessionum(o))
            ->monstrandus);
    _medium(p, SCAENAE_MEDIUM, _sub_figura(e), AURUM, textus);
    sprintf(textus, "Saved %s %d, %d at %02d:%02d",
        MENSES[(d.dies.mensis + XI) % XII], (integer)d.dies.dies,
        (integer)d.dies.annus, (integer)d.hora.hora,
        (integer)d.hora.minutum);
    _medium(p, SCAENAE_MEDIUM, _sub_figura(e) + IX, CLARUS, textus);
}

/* sub qualitate picturae: mundus in quem persona ibit */
interior vacuum
_mundum_pingere (
                    Penicillus* p,
    constans AmbulatorElectio* e)
{
    character linea[LXXX];

    si (   e->mundorum <= I || e->per_digitum
        || e->modus    != AMBULATOR_ELECTIO_INDEX)
    {
        redde;
    }
    sprintf(linea, "World: < %.16s >", e->mundi[e->mundus]);
    _medium(p, SCAENAE_MEDIUM, VIII, CLARUS, linea);
}

/* sub mundo: qualitas picturae et bulla quae eam mutat */
interior vacuum
_qualitatem_pingere (
                    Penicillus* p,
    constans AmbulatorElectio* e)
{
    character linea[LXXX];

    si (   !e->pictura || e->per_digitum
        || e->modus != AMBULATOR_ELECTIO_INDEX)
    {
        redde;
    }
    sprintf(linea, "%s picture: %.24s", e->per_moderamen ? "View"
        : "Tab", e->pictura);
    _medium(p, SCAENAE_MEDIUM, XVIII, PALLIDUS, linea);
}

interior vacuum
_creationem_pingere (
                    Penicillus* p,
    constans AmbulatorElectio* e)
{
          i32 medium = PAGINA_X + PAGINA_LATITUDO / II;
    character textus[LXXX];
          i32 k;

    _campum(p, PAGINA_X, PAGINA_Y, PAGINA_LATITUDO, PAGINA_ALTITUDO,
        PAGINA);
    _medium(p, medium, PAGINA_Y + IV, ALBUS, e->vetus
        ? "Who is this?" : "New character");
    per (k = e->figura_prima; k < PERSONAE_LUDI
        && k < e->figura_prima + AMBULATOR_ELECTIONIS_FIGURAE; k++)
    {
        i32 y = ORDO_PRIMUS + (k - e->figura_prima) * FIGURAE_SPATIUM;

        si (k == e->persona)
        {
            _campum(p, PAGINA_X + II, y - I, PAGINA_LATITUDO - IV,
                FIGURAE_SPATIUM, ELECTA);
        }
        _textum(p, PAGINA_X + VI, y, k == e->persona ? AURUM : CLARUS,
            persona_ludi(k)->monstrandus);
    }
    _virgulam_pingere(p, ORDO_PRIMUS - I, AMBULATOR_ELECTIONIS_FIGURAE
        * FIGURAE_SPATIUM, e->figura_prima,
        AMBULATOR_ELECTIONIS_FIGURAE,
        PERSONAE_LUDI);
    _medium(p, medium, NOMINIS_Y, PALLIDUS, "Name");
    sprintf(textus, "< %s >", nomen_personae(e->titulus));
    _medium(p, medium, 128, AURUM, textus);
    si (e->vetus)
    {
        _medium(p, medium, 148, PALLIDUS, "Acorns, seedlings");
        _medium(p, medium, 157, PALLIDUS, "and skills stay");
    }
    _medium(p, SCAENAE_MEDIUM, _sub_figura(e), AURUM,
        nomen_personae(e->titulus));
    _medium(p, SCAENAE_MEDIUM, _sub_figura(e) + IX, CLARUS,
        persona_ludi(e->persona)->monstrandus);
}

interior vacuum
_monita_pingere (
                    Penicillus* p,
    constans AmbulatorElectio* e)
{
    b32 b = e->per_moderamen;

    si (e->per_digitum)
    {
        si (_rogat(e) || e->monitum)
        {
            _medium(p, SCAENAE_MEDIUM, 147, RUBER, e->monitum
                ? e->monitum : e->modus == AMBULATOR_ELECTIO_REDDENDA
                ? "Open this backup?" : "Remove from this list?");
        }
        redde;
    }
    si (e->modus == AMBULATOR_ELECTIO_CREATIO)
    {
        _medium(p, SCAENAE_MEDIUM, 157, CLARUS,
            "Up/down figure, left/right name");
        _medium(p, SCAENAE_MEDIUM, 167, CLARUS, b ? "A start   B back"
            : "Enter start   Esc back");
        redde;
    }
    si (e->modus == AMBULATOR_ELECTIO_SEPONENDA)
    {
        _medium(p, SCAENAE_MEDIUM, 157, RUBER,
            "Remove from this list?");
        _medium(p, SCAENAE_MEDIUM, 167, CLARUS, b
            ? "A yes, keep the file   B no"
            : "Enter yes, keep file   Esc no");
        redde;
    }
    si (e->modus == AMBULATOR_ELECTIO_REDDENDA)
    {
        _medium(p, SCAENAE_MEDIUM, 157, AURUM, "Open this backup?");
        _medium(p, SCAENAE_MEDIUM, 167, CLARUS, b ? "A yes   B no"
            : "Enter yes   Esc no");
        redde;
    }
    si (e->monitum)
    {
        _medium(p, SCAENAE_MEDIUM, 157, RUBER, e->monitum);
    }
    alioquin si (ambulator_electio_peculium(e))
    {
        character linea[LXXX];
              i32 n = eruditio_signa_numerare(
                  &_servatum(e)->visum.p.eruditio, LINGUA_IAPONICA);

        si (n > ZEPHYRUM)
        {
            sprintf(linea, "%s stone garden: %u found", b ? "Y" : "G",
                (insignatus integer)n);
        }
        alioquin
        {
            sprintf(linea, "%s stone garden", b ? "Y" : "G");
        }
        _medium(p, SCAENAE_MEDIUM, 157, CLARUS, linea);
    }
    _medium(p, SCAENAE_MEDIUM, 167, CLARUS,
        !_servatum(e) && !e->servata.libera[ZEPHYRUM]
        ? (b ? "Menu quit" : "Esc quit") : !_servatum(e)
        ? (b ? "A create   Menu quit" : "Enter create   Esc quit")
        : b ? "A play   X remove   Menu quit"
        : "Enter play  X remove  Esc quit");
}

vacuum
ambulator_electio_pingere (
    constans AmbulatorElectio* e,
              TabulaPixelorum* tabula,
                      Piscina* piscina)
{
    Penicillus p;

    p.tabula   = tabula;
    p.piscina  = piscina;
    si (e->modus == AMBULATOR_ELECTIO_CREATIO)
    {
        _creationem_pingere(&p, e);
    }
    alioquin
    {
        _indicem_pingere(&p, e);
        si (e->modus == AMBULATOR_ELECTIO_REDDENDA)
        {
            _exemplar_pingere(&p, e);
        }
        alioquin
        {
            _spectatam_pingere(&p, e);
        }
        _qualitatem_pingere(&p, e);
        _mundum_pingere(&p, e);
    }
    _monita_pingere(&p, e);
}
