/* harena_electio.c - vide harena_electio.h */

#include "harena_electio.h"
#include "chorda.h"
#include "harena_fenestra.h"
#include "index_volvendus.h"
#include "peculium.h"
#include "personae_ludi.h"
#include <stdio.h>
#include <string.h>

#define BACULI_LIMEN      0.6f

#define LITTERA           6
#define PAGINA_X          202
#define PAGINA_LATITUDO   114
#define PAGINA_Y          4
#define PAGINA_ALTITUDO   172
#define ORDO_PRIMUS       19
#define ORDINIS_SPATIUM   17
#define VIRGULAE_X        (PAGINA_X + PAGINA_LATITUDO - III)
#define VIRGULAE_LATITUDO II
#define ORDINIS_LITTERAE  17
#define FIGURAE_SPATIUM   15
#define NOMINIS_Y         126          /* figurae omnes supra */
#define NOMINIS_ALTITUDO  26
#define SCAENAE_MEDIUM    100
#define TITULI_Y          128
#define SUBTITULI_Y       137
#define MONITI_Y          147
#define CLAVIUM_Y         167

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

/* loculus lineae @linea; HARENA_PERSONARUM_LOCULI: nullus */
interior i32
_loculus (
    constans HarenaPersonae* p,
                        i32  linea)
{
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_PERSONARUM_LOCULI; k++)
    {
        si (p->loculi[k].adest && linea-- == ZEPHYRUM)
        {
            redde k;
        }
    }
    redde HARENA_PERSONARUM_LOCULI;
}

interior constans HarenaPersonaServata*
_spectata (
    constans HarenaElectio* e)
{
    i32 k = _loculus(&e->servatae, e->linea);

    redde k < HARENA_PERSONARUM_LOCULI ? &e->servatae.loculi[k] : NIHIL;
}

/* servatae, deinde una: "nova", aut plenum esse */
interior i32
_linearum (
    constans HarenaElectio* e)
{
    redde e->servatae.numerus + I;
}

interior b32
_plenum (
    constans HarenaElectio* e)
{
    redde e->servatae.numerus >= HARENA_PERSONARUM_LOCULI;
}

interior vacuum
_fenestras_sequi (
    HarenaElectio* e)
{
    e->ordo_primus   = index_volvendus_sequi(e->ordo_primus, e->linea,
        HARENA_ELECTIONIS_ORDINES, _linearum(e));
    e->figura_prima  = index_volvendus_sequi(e->figura_prima, e->persona,
        HARENA_ELECTIONIS_FIGURAE, PERSONAE_LUDI);
}

/* nomen primum quo nemo adhuc utitur */
interior i32
_titulus_liber (
    constans HarenaPersonae* p)
{
    i32 t;
    i32 k;

    per (t = ZEPHYRUM; t < PERSONARUM_NOMINA; t++)
    {
        per (k = ZEPHYRUM; k < HARENA_PERSONARUM_LOCULI
            && (!p->loculi[k].adest || strcmp(p->loculi[k].titulus,
            nomen_personae(t)) != ZEPHYRUM); k++)
        {
        }
        si (k == HARENA_PERSONARUM_LOCULI)
        {
            redde t;
        }
    }
    redde ZEPHYRUM;
}

interior vacuum
_creationem_aperire (
    HarenaElectio* e,
              b32  vetus)
{
    e->modus    = HARENA_ELECTIO_CREATIO;
    e->vetus    = vetus;
    e->persona  = vetus ? _spectata(e)->persona : ZEPHYRUM;
    e->titulus  = _titulus_liber(&e->servatae);
    _fenestras_sequi(e);
}

interior vacuum
_novam_aperire (
    HarenaElectio* e)
{
    si (_plenum(e))
    {
        e->monitum = "No room left. Remove one first";
        redde;
    }
    _creationem_aperire(e, FALSUM);
}

b32
harena_electio_aperire (
         HarenaElectio* e,
    constans character* radix,
               Piscina* piscina)
{
    b32 tactus = e->tactus;
    b32 bene;
    i32 k;

    memset(e, ZEPHYRUM, magnitudo(*e));
    e->tactus  = tactus;
    e->locus   = HARENA_PERSONARUM_LOCULI;
    e->tenta   = (i32)HARENA_ELECTIONIS_ACTIONES;
    bene       = harena_personas_legere(&e->servatae, radix, piscina);
    per (k = ZEPHYRUM; k < e->servatae.numerus; k++)
    {
        si (_loculus(&e->servatae, k) == e->servatae.ultima)
        {
            e->linea = k;
        }
    }
    _fenestras_sequi(e);
    si (e->servatae.numerus == ZEPHYRUM)
    {
        _creationem_aperire(e, FALSUM);
    }
    redde bene;
}

interior HarenaElectioExitus
_intrare (
    HarenaElectio* e,
              i32  locus,
          Piscina* piscina)
{
    e->locus = locus;
    harena_personam_ultimam_ponere(&e->servatae, locus, piscina);
    redde HARENA_ELECTIO_INTRAT;
}

interior HarenaElectioExitus
_in_creatione (
         HarenaElectio* e,
    HarenaElectioActio  actio,
               Piscina* piscina)
{
    i32 locus = _loculus(&e->servatae, e->linea);

    commutatio (actio)
    {
        casus HARENA_ELECTIO_SURSUM:
            e->persona = (e->persona + PERSONAE_LUDI - I)
                % PERSONAE_LUDI;
            frange;
        casus HARENA_ELECTIO_DEORSUM:
            e->persona = (e->persona + I) % PERSONAE_LUDI;
            frange;
        casus HARENA_ELECTIO_PRIOR:
            e->titulus = (e->titulus + PERSONARUM_NOMINA - I)
                % PERSONARUM_NOMINA;
            frange;
        casus HARENA_ELECTIO_PROXIMA:
            e->titulus = (e->titulus + I) % PERSONARUM_NOMINA;
            frange;
        casus HARENA_ELECTIO_ELIGERE:
            si (e->vetus ? harena_personam_nominare(&e->servatae, locus,
                e->persona, nomen_personae(e->titulus), piscina)
                : harena_personam_creare(&e->servatae, e->persona,
                nomen_personae(e->titulus), &locus, piscina))
            {
                redde _intrare(e, locus, piscina);
            }
            e->monitum = "This character could not be saved";
            frange;
        casus HARENA_ELECTIO_REDIRE:
        casus HARENA_ELECTIO_EXIRE:
            e->modus = HARENA_ELECTIO_INDEX;
            frange;
        casus HARENA_ELECTIO_SEPONERE:
        casus HARENA_ELECTIONIS_ACTIONES:
        ordinarius:
            frange;
    }
    redde HARENA_ELECTIO_MANET;
}

interior HarenaElectioExitus
_in_indice (
         HarenaElectio* e,
    HarenaElectioActio  actio,
               Piscina* piscina)
{
    constans HarenaPersonaServata* s = _spectata(e);
                              i32  n = _linearum(e);

    commutatio (actio)
    {
        casus HARENA_ELECTIO_SURSUM:
            e->linea = (e->linea + n - I) % n;
            frange;
        casus HARENA_ELECTIO_DEORSUM:
            e->linea = (e->linea + I) % n;
            frange;
        casus HARENA_ELECTIO_ELIGERE:
            si (!s)
            {
                _novam_aperire(e);
                frange;
            }
            si (s->vetus)
            {
                _creationem_aperire(e, VERUM);
                frange;
            }
            redde _intrare(e, _loculus(&e->servatae, e->linea),
                piscina);
        casus HARENA_ELECTIO_SEPONERE:
            e->modus = s ? HARENA_ELECTIO_SEPONENDA
                : HARENA_ELECTIO_INDEX;
            frange;
        casus HARENA_ELECTIO_EXIRE:
            redde HARENA_ELECTIO_EXIT;
        casus HARENA_ELECTIO_PRIOR:
        casus HARENA_ELECTIO_PROXIMA:
        casus HARENA_ELECTIO_REDIRE:
        casus HARENA_ELECTIONIS_ACTIONES:
        ordinarius:
            frange;
    }
    redde HARENA_ELECTIO_MANET;
}

interior vacuum
_in_seponenda (
         HarenaElectio* e,
    HarenaElectioActio  actio,
               Piscina* piscina)
{
    si (actio == HARENA_ELECTIO_ELIGERE)
    {
        e->modus = HARENA_ELECTIO_INDEX;
        si (!harena_personam_seponere(&e->servatae,
            _loculus(&e->servatae, e->linea), piscina))
        {
            e->monitum = "It could not be put away";
        }
        si (e->linea > ZEPHYRUM && e->linea >= e->servatae.numerus)
        {
            e->linea = e->servatae.numerus ? e->servatae.numerus - I
                : ZEPHYRUM;
        }
    }
    alioquin si (   actio == HARENA_ELECTIO_REDIRE
                 || actio == HARENA_ELECTIO_EXIRE)
    {
        e->modus = HARENA_ELECTIO_INDEX;
    }
}

interior HarenaElectioExitus
_in_modo (
         HarenaElectio* e,
    HarenaElectioActio  actio,
               Piscina* piscina)
{
    si (e->modus == HARENA_ELECTIO_CREATIO)
    {
        redde _in_creatione(e, actio, piscina);
    }
    si (e->modus == HARENA_ELECTIO_SEPONENDA)
    {
        _in_seponenda(e, actio, piscina);
        redde HARENA_ELECTIO_MANET;
    }
    redde _in_indice(e, actio, piscina);
}

HarenaElectioExitus
harena_electio_agere (
         HarenaElectio* e,
    HarenaElectioActio  actio,
               Piscina* piscina)
{
    HarenaElectioExitus exitus;

    e->monitum  = NIHIL;
    exitus      = _in_modo(e, actio, piscina);
    _fenestras_sequi(e);
    redde exitus;
}

i32
harena_electio_persona (
    constans HarenaElectio* e)
{
    constans HarenaPersonaServata* s = _spectata(e);

    si (e->modus == HARENA_ELECTIO_CREATIO)
    {
        redde e->persona;
    }
    redde s ? s->persona : PERSONAE_LUDI;
}

HarenaTactusModus
harena_electio_tactus (
    constans HarenaElectio* e)
{
    si (e->modus == HARENA_ELECTIO_CREATIO)
    {
        /* sine servatis index vacuus est: quo redeat non habet */
        redde e->servatae.numerus ? HARENA_TACTUS_CREATIO
            : HARENA_TACTUS_CREATIO_PRIMA;
    }
    si (e->modus == HARENA_ELECTIO_SEPONENDA)
    {
        redde HARENA_TACTUS_SEPONENDA;
    }
    redde _spectata(e) ? HARENA_TACTUS_PERSONAE
        : HARENA_TACTUS_PERSONA_NOVA;
}


/* ==================================================
 * Claves et digitus
 * ================================================== */

interior HarenaElectioActio
_baculus (
    constans Ligamina* l)
{
    f32 dextrorsum  = ligamina_baculus(l).dextrorsum;
    f32 sursum      = ligamina_baculus(l).sursum;
    f32 latum       = dextrorsum < 0.0f ? -dextrorsum : dextrorsum;
    f32 altum       = sursum < 0.0f ? -sursum : sursum;

    si (latum < BACULI_LIMEN && altum < BACULI_LIMEN)
    {
        redde HARENA_ELECTIONIS_ACTIONES;
    }
    si (latum > altum)
    {
        redde dextrorsum > 0.0f ? HARENA_ELECTIO_PROXIMA
            : HARENA_ELECTIO_PRIOR;
    }
    redde sursum > 0.0f ? HARENA_ELECTIO_SURSUM
        : HARENA_ELECTIO_DEORSUM;
}

HarenaElectioExitus
harena_electio_curare (
    HarenaElectio* e,
         Ligamina* l,
          Piscina* piscina)
{
    hic_manens constans structura {
                       i32 clavis;
        HarenaElectioActio actio;
    } CLAVES[] = {
        { HARENA_ACTIO_SURSUM, HARENA_ELECTIO_SURSUM },
        { HARENA_ACTIO_DEORSUM, HARENA_ELECTIO_DEORSUM },
        { HARENA_ACTIO_SINISTRORSUM, HARENA_ELECTIO_PRIOR },
        { HARENA_ACTIO_DEXTRORSUM, HARENA_ELECTIO_PROXIMA },
        { HARENA_ACTIO_SALTUS, HARENA_ELECTIO_ELIGERE },
        { HARENA_ACTIO_ITERUM, HARENA_ELECTIO_ELIGERE },
        { HARENA_ACTIO_FUGA, HARENA_ELECTIO_REDIRE },
        { HARENA_ACTIO_ICTUS, HARENA_ELECTIO_SEPONERE },
        { HARENA_ACTIO_PAUSA, HARENA_ELECTIO_EXIRE }
    };
    HarenaElectioActio prima    = HARENA_ELECTIONIS_ACTIONES;
    HarenaElectioActio baculus  = _baculus(l);
                   i32 k;
                   i32 j;

    per (k = ZEPHYRUM; k < (i32)HARENA_ACTIONES; k++)
    {
        b32 ictus = ligamina_ictum(l, k);

        per (j = ZEPHYRUM; ictus && prima == HARENA_ELECTIONIS_ACTIONES
            && j < (i32)(magnitudo(CLAVES)
            / magnitudo(CLAVES[ZEPHYRUM])); j++)
        {
            si (CLAVES[j].clavis == k)
            {
                prima = CLAVES[j].actio;
            }
        }
    }
    si (   (i32)baculus != e->tenta
        && prima == HARENA_ELECTIONIS_ACTIONES)
    {
        prima = baculus;
    }
    e->tenta = (i32)baculus;
    redde prima == HARENA_ELECTIONIS_ACTIONES ? HARENA_ELECTIO_MANET
        : harena_electio_agere(e, prima, piscina);
}

vacuum
harena_electio_tangere (
    HarenaElectio* e,
              s32  x,
              s32  y)
{
    s32 linea;

    si (   x < PAGINA_X || x >= PAGINA_X + PAGINA_LATITUDO
        || y < ORDO_PRIMUS - II || y >= PAGINA_Y + PAGINA_ALTITUDO
        || e->modus == HARENA_ELECTIO_SEPONENDA)
    {
        redde;
    }
    e->monitum  = NIHIL;
    y          -= ORDO_PRIMUS - II;
    si (e->modus == HARENA_ELECTIO_INDEX)
    {
        linea = y / ORDINIS_SPATIUM;
        si (linea < (s32)HARENA_ELECTIONIS_ORDINES
            && (i32)linea + e->ordo_primus < _linearum(e))
        {
            e->linea = (i32)linea + e->ordo_primus;
            si (e->linea == e->servatae.numerus)
            {
                _novam_aperire(e);
            }
        }
        redde;
    }
    linea = y / FIGURAE_SPATIUM;
    si (linea < (s32)HARENA_ELECTIONIS_FIGURAE)
    {
        si ((i32)linea + e->figura_prima < PERSONAE_LUDI)
        {
            e->persona = (i32)linea + e->figura_prima;
        }
        redde;
    }
    y += ORDO_PRIMUS - II;
    si (y >= NOMINIS_Y && y < NOMINIS_Y + NOMINIS_ALTITUDO)
    {
        e->titulus = (e->titulus + (x < PAGINA_X + PAGINA_LATITUDO / II
            ? PERSONARUM_NOMINA - I : I)) % PERSONARUM_NOMINA;
    }
}

vacuum
harena_electio_trahere (
    HarenaElectio* e,
              b32  tentus,
              s32  x,
              s32  y,
              s32  deorsum)
{
    b32 creatio = e->modus == HARENA_ELECTIO_CREATIO;
    s32 finis   = creatio ? NOMINIS_Y : PAGINA_Y + PAGINA_ALTITUDO;

    si (   !tentus || e->modus == HARENA_ELECTIO_SEPONENDA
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
            FIGURAE_SPATIUM, HARENA_ELECTIONIS_FIGURAE, PERSONAE_LUDI);
        redde;
    }
    e->ordo_primus = index_volvendus_trahere(e->tracta_ab, deorsum,
        ORDINIS_SPATIUM, HARENA_ELECTIONIS_ORDINES, _linearum(e));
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

interior vacuum
_paginam (
             Penicillus* p,
    constans character* caput)
{
    _campum(p, PAGINA_X, PAGINA_Y, PAGINA_LATITUDO, PAGINA_ALTITUDO,
        PAGINA);
    _medium(p, PAGINA_X + PAGINA_LATITUDO / II, PAGINA_Y + IV, ALBUS,
        caput);
}

/* nondum nominata figura sua vocatur */
interior constans character*
_titulus (
    constans HarenaPersonaServata* s)
{
    redde s->vetus ? persona_ludi(s->persona)->monstrandus : s->titulus;
}

interior vacuum
_quid_habeat (
    constans HarenaPersonaServata* s,
                        character* textus)
{
    si (s->solum > ZEPHYRUM)
    {
        sprintf(textus, "Level %d, floor %d", s->gradus, s->solum);
        redde;
    }
    sprintf(textus, "Level %d", s->gradus);
}

/* ubi fenestra in indice sit; index qui totus videtur nullam habet */
interior vacuum
_virgulam_pingere (
    Penicillus* p,
           i32  altitudo,
           i32  prima,
           i32  visae,
           i32  omnes)
{
    i32 y;
    i32 alta;

    si (index_volvendus_virgula(prima, visae, omnes, altitudo, &y,
        &alta))
    {
        _campum(p, VIRGULAE_X, ORDO_PRIMUS - II + y, VIRGULAE_LATITUDO,
            alta, VIRGULA);
    }
}

interior vacuum
_indicem_pingere (
                 Penicillus* p,
    constans HarenaElectio* e)
{
    character linea[LXIV];
          i32 n = _linearum(e);
          i32 k;

    _paginam(p, "Characters");
    per (k = e->ordo_primus; k < n
        && k < e->ordo_primus + HARENA_ELECTIONIS_ORDINES; k++)
    {
        i32 y      = ORDO_PRIMUS + (k - e->ordo_primus)
            * ORDINIS_SPATIUM;
        i32 color  = k == e->linea ? AURUM : CLARUS;
        constans HarenaPersonaServata* s;

        si (k == e->linea)
        {
            _campum(p, PAGINA_X + II, y - II, PAGINA_LATITUDO - IV,
                ORDINIS_SPATIUM, ELECTA);
        }
        si (k == e->servatae.numerus && _plenum(e))
        {
            sprintf(linea, "List is full (%u)",
                (insignatus integer)HARENA_PERSONARUM_LOCULI);
            _textum(p, PAGINA_X + VI, y - II, color, linea);
            _textum(p, PAGINA_X + VI, y + VI, PALLIDUS,
                "remove one first");
            perge;
        }
        si (k == e->servatae.numerus)
        {
            _textum(p, PAGINA_X + VI, y + III, color,
                "+ New character");
            perge;
        }
        s = &e->servatae.loculi[_loculus(&e->servatae, k)];
        sprintf(linea, "%.*s", (integer)ORDINIS_LITTERAE, _titulus(s));
        _textum(p, PAGINA_X + VI, y - II, color, linea);
        _quid_habeat(s, linea);
        _textum(p, PAGINA_X + VI, y + VI, PALLIDUS, linea);
    }
    _virgulam_pingere(p, HARENA_ELECTIONIS_ORDINES * ORDINIS_SPATIUM,
        e->ordo_primus, HARENA_ELECTIONIS_ORDINES, n);
}

interior vacuum
_spectatam_pingere (
                 Penicillus* p,
    constans HarenaElectio* e)
{
    constans HarenaPersonaServata* s = _spectata(e);
                        character  textus[LXXX];

    si (!s)
    {
        redde;
    }
    _medium(p, SCAENAE_MEDIUM, TITULI_Y, AURUM, _titulus(s));
    si (s->solum > ZEPHYRUM)
    {
        sprintf(textus, "%d %s, back to floor %d", s->nummi,
            peculium_nummi_titulus(s->nummi), s->solum);
        _medium(p, SCAENAE_MEDIUM, SUBTITULI_Y, CLARUS, textus);
        redde;
    }
    _medium(p, SCAENAE_MEDIUM, SUBTITULI_Y, CLARUS,
        persona_ludi(s->persona)->monstrandus);
}

interior vacuum
_creationem_pingere (
                 Penicillus* p,
    constans HarenaElectio* e)
{
          i32 medium = PAGINA_X + PAGINA_LATITUDO / II;
    character textus[LXXX];
          i32 k;

    _paginam(p, e->vetus ? "Who is this?" : "New character");
    per (k = e->figura_prima; k < PERSONAE_LUDI
        && k < e->figura_prima + HARENA_ELECTIONIS_FIGURAE; k++)
    {
        i32 y = ORDO_PRIMUS + (k - e->figura_prima) * FIGURAE_SPATIUM;

        si (k == e->persona)
        {
            _campum(p, PAGINA_X + II, y - II, PAGINA_LATITUDO - IV,
                FIGURAE_SPATIUM, ELECTA);
        }
        _textum(p, PAGINA_X + VI, y + II, k == e->persona ? AURUM
            : CLARUS, persona_ludi(k)->monstrandus);
    }
    _virgulam_pingere(p, HARENA_ELECTIONIS_FIGURAE * FIGURAE_SPATIUM,
        e->figura_prima, HARENA_ELECTIONIS_FIGURAE, PERSONAE_LUDI);
    _medium(p, medium, NOMINIS_Y, PALLIDUS, "Name");
    _campum(p, PAGINA_X + II, NOMINIS_Y + IX, PAGINA_LATITUDO - IV,
        XVI, ELECTA);
    sprintf(textus, "%.23s", nomen_personae(e->titulus));
    _medium(p, medium, NOMINIS_Y + XIII, AURUM, textus);
    _textum(p, PAGINA_X + VI, NOMINIS_Y + XIII, ALBUS, "<");
    _textum(p, PAGINA_X + PAGINA_LATITUDO - XII, NOMINIS_Y + XIII,
        ALBUS, ">");
    si (e->vetus)
    {
        _medium(p, medium, 156, PALLIDUS, "Your run and");
        _medium(p, medium, 165, PALLIDUS, "skills stay");
    }
    _medium(p, SCAENAE_MEDIUM, TITULI_Y, AURUM,
        nomen_personae(e->titulus));
    _medium(p, SCAENAE_MEDIUM, SUBTITULI_Y, CLARUS,
        persona_ludi(e->persona)->monstrandus);
}

interior constans character*
_claves (
    constans HarenaElectio* e)
{
    commutatio (e->modus)
    {
        casus HARENA_ELECTIO_CREATIO:
            redde "Enter start   K back";
        casus HARENA_ELECTIO_SEPONENDA:
            redde "Enter yes   K no";
        casus HARENA_ELECTIO_INDEX:
        ordinarius:
            redde _spectata(e) ? "Enter play   J remove   Esc quit"
                : _plenum(e) ? "Esc quit"
                : "Enter create   Esc quit";
    }
}

vacuum
harena_electio_pingere (
    constans HarenaElectio* e,
           TabulaPixelorum* tabula,
                   Piscina* piscina)
{
    Penicillus p;

    p.tabula   = tabula;
    p.piscina  = piscina;
    si (e->modus == HARENA_ELECTIO_CREATIO)
    {
        _creationem_pingere(&p, e);
    }
    alioquin
    {
        _indicem_pingere(&p, e);
        _spectatam_pingere(&p, e);
    }
    si (e->modus == HARENA_ELECTIO_SEPONENDA)
    {
        _medium(&p, SCAENAE_MEDIUM, MONITI_Y, RUBER,
            "Remove from this list?");
    }
    alioquin si (e->monitum)
    {
        _medium(&p, SCAENAE_MEDIUM, MONITI_Y, RUBER, e->monitum);
    }
    si (!e->tactus)
    {
        _medium(&p, SCAENAE_MEDIUM, CLAVIUM_Y, CLARUS, _claves(e));
    }
}
