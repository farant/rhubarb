/* ambulator_tactus.c - vide ambulator_tactus.h */

#include "ambulator_tactus.h"
#include "filum.h"
#include "memoria_processus.h"
#include "tabula_pixelorum.h"
#include "telephoni_status.h"
#include <stdio.h>
#include <string.h>
#include <time.h>

#define VIRIDIS    RGBA(XLV, CX, LXX, CL)
#define RUBER      RGBA(CLXX, LX, L, CL)
#define FULVUS     RGBA(CLXV, CXV, XXX, CL)
#define CAERULUS   RGBA(XLV, LXXXV, CL, CL)
#define ATER       RGBA(XX, XXVI, XXXVIII, CXXXV)

/* bullae quas moderamen verum non habet: numquam ad ludum eunt */
#define BULLA_OCULI    (MODERAMEN_BULLAE_OMNES - I)
#define BULLA_TUBERIS  (MODERAMEN_BULLAE_OMNES - II)
#define BULLA_IACTUS   (MODERAMEN_BULLAE_OMNES - III)

#define MENSURAE_DIRECTORIUM  "build/ambulator"
#define QUADRUM_TARDUM        XXV
/* applicatio in tergo stetit: quadrum tardum non est */
#define MENSURAE_HIATUS       3000

/* BACULUS SOLUS CURRIT (bulla "Run" nulla): multum inclinatus currit,
 * paulum ambulat. Solvitur tardius quam incipit, ne in limine tremat */
#define CURSUS_INCIPIT  0.70f
#define CURSUS_DESINIT  0.55f

/* LOCI: pollex dexter; in summo quae raro tanguntur. Margo LX punctorum
 * incisurae telephoni vacat */
#define MAGNA   TACTILE_ANCORA_DEXTRA, -112.0f, -93.0f, 48.0f, 0.0f
#define IMA     TACTILE_ANCORA_DEXTRA, -226.0f, -66.0f, 36.0f, 0.0f
#define OCULI   TACTILE_ANCORA_DEXTRA, -160.0f, -250.0f, 52.0f, 0.0f
#define PROXIMA TACTILE_ANCORA_DEXTRA, -212.0f, -152.0f, 38.0f, 0.0f
#define IACTUS  TACTILE_ANCORA_DEXTRA, -268.0f, -238.0f, 33.0f, 0.0f
#define SUMMA(x, latus) \
    TACTILE_ANCORA_DEXTRA, (x), 37.0f, 16.0f, (latus)

#define OCULUS  { "Look\ndrag", BULLA_OCULI, VERUM, OCULI, ATER }
#define PICTURA { "Picture", BULLA_TUBERIS, FALSUM, \
    SUMMA(-92.0f, 33.0f), ATER }
#define CHARTAE { "Map", MODERAMEN_BULLA_SELECTIO, FALSUM, \
    SUMMA(-199.0f, 26.0f), ATER }
#define ROTAE   { "More", MODERAMEN_BULLA_CRUX_SINISTRA, FALSUM, \
    SUMMA(-299.0f, 26.0f), ATER }

/* in omnibus tabulis corporis index chartae idem est */
#define CHARTAE_INDEX     II
#define SALTUS_INDEX      IV
#define ASCENDENDI_INDEX  V
#define DESCENDENDI_INDEX V
#define EMENDI_INDEX      VII
#define LEGENDI_INDEX     VIII
#define ICTUS_INDEX       IX
#define IACTUS_INDEX      X
#define TELI_INDEX        XI

/* "Jump" et "Get on" eodem loco: semper altera latet. In tabula una
 * stant ne currens iuxta machinam cursum amittat */
hic_manens constans ModeramenTactileBulla PEDIBUS[] = {
    OCULUS, PICTURA, CHARTAE, ROTAE,
    { "Jump", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, VIRIDIS },
    { "Get on", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, FULVUS },
    { "Dash", MODERAMEN_BULLA_DEXTRA, FALSUM, IMA, CAERULUS },
    /* numquam duae: merx lapidi, lapis ictui praeit, ut in ludo */
    { "Buy", MODERAMEN_BULLA_SINISTRA, FALSUM, PROXIMA, FULVUS },
    { "Read", MODERAMEN_BULLA_SINISTRA, FALSUM, PROXIMA, FULVUS },
    { "Attack", MODERAMEN_BULLA_SINISTRA, FALSUM, PROXIMA, RUBER },
    { "Throw\ndrag aims", BULLA_IACTUS, VERUM, IACTUS, FULVUS },
    { "Weapon", MODERAMEN_BULLA_UMERUS_DEXTER, FALSUM,
      SUMMA(-406.0f, 33.0f), ATER }
};

hic_manens constans ModeramenTactileBulla UNDAE[] = {
    OCULUS, PICTURA, CHARTAE, ROTAE,
    { "Charge\nhold", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, VIRIDIS },
    { "Stop", MODERAMEN_BULLA_DEXTRA, FALSUM, IMA, RUBER }
};

/* pedes tenti manent cum machina surgit: eadem tabula in solo */
hic_manens constans ModeramenTactileBulla VOLATUS[] = {
    OCULUS, PICTURA, CHARTAE, ROTAE,
    { "Pedal\nhold", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, VIRIDIS },
    { "Get off", MODERAMEN_BULLA_DEXTRA, FALSUM, IMA, RUBER }
};

hic_manens constans ModeramenTactileBulla SCANSIONIS[] = {
    OCULUS, PICTURA, CHARTAE, ROTAE,
    { "Leap", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, VIRIDIS },
    { "Let go", MODERAMEN_BULLA_DEXTRA, FALSUM, IMA, RUBER }
};

hic_manens constans ModeramenTactileBulla ROTA_APERTA[] = {
    { "Close", MODERAMEN_BULLA_DEXTRA, FALSUM, SUMMA(-92.0f, 33.0f),
      ATER }
};

hic_manens constans ModeramenTactileBulla CHARTA_APERTA[] = {
    { "Close", MODERAMEN_BULLA_DEXTRA, FALSUM, SUMMA(-92.0f, 33.0f),
      ATER },
    { "Find me", MODERAMEN_BULLA_INFERA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -96.0f, -44.0f, 17.0f, 36.0f, VIRIDIS }
};

/* facies in medio stat: bullae in margine, procul a digito ducente */
hic_manens constans ModeramenTactileBulla LAPIDIS[] = {
    { "Back", MODERAMEN_BULLA_DEXTRA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -72.0f, -84.0f, 32.0f, 0.0f, CAERULUS },
    { "Again", MODERAMEN_BULLA_SUPERA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -72.0f, -166.0f, 28.0f, 0.0f, ATER }
};

/* quaestio "ita" proposita incipit et baculus tacet: INFERA ita est */
hic_manens constans ModeramenTactileBulla QUAESTIONIS[] = {
    { "Yes", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, VIRIDIS },
    { "No", MODERAMEN_BULLA_DEXTRA, FALSUM, IMA, RUBER }
};

hic_manens constans ModeramenTactileBulla CASTRORUM[] = {
    { "Skip", MODERAMEN_BULLA_INFERA, FALSUM, MAGNA, ATER }
};

/* digitus tabellam tegere non debet: parva, in marginibus */
#define ELIGE  { "Choose", MODERAMEN_BULLA_INFERA, FALSUM, \
    TACTILE_ANCORA_DEXTRA, -72.0f, -84.0f, 36.0f, 0.0f, VIRIDIS }
#define REDI   { "Back", MODERAMEN_BULLA_DEXTRA, FALSUM, \
    TACTILE_ANCORA_DEXTRA, -72.0f, -166.0f, 28.0f, 0.0f, CAERULUS }

hic_manens constans ModeramenTactileBulla ARTIUM[] = {
    ELIGE, REDI,
    { "Reset", MODERAMEN_BULLA_SUPERA, FALSUM, TACTILE_ANCORA_DEXTRA,
      -72.0f, -234.0f, 26.0f, 0.0f, ATER },
    { "Page >", MODERAMEN_BULLA_UMERUS_DEXTER, FALSUM,
      TACTILE_ANCORA_DEXTRA, -72.0f, 90.0f, 14.0f, 16.0f, ATER },
    { "< Page", MODERAMEN_BULLA_UMERUS_SINISTER, FALSUM,
      TACTILE_ANCORA_SINISTRA, 72.0f, 90.0f, 14.0f, 16.0f, ATER }
};

/* INDEX PERSONARUM: digitus lineas ipsas tangit, bullae sub figura
 * stant ut in hypogeis (harena_tactus.c). "Keep" ibi stat ubi
 * "Remove": ictus geminus nihil tollit */
#define PRIMARIA   TACTILE_ANCORA_MEDIA, -105.0f, -38.0f, 22.0f, 40.0f
#define ALTERA     TACTILE_ANCORA_MEDIA, -232.0f, -38.0f, 18.0f, 28.0f

hic_manens constans ModeramenTactileBulla PERSONARUM[] = {
    { "Play", MODERAMEN_BULLA_INFERA, FALSUM, PRIMARIA, VIRIDIS },
    { "Remove", MODERAMEN_BULLA_SINISTRA, FALSUM, ALTERA, ATER }
};

hic_manens constans ModeramenTactileBulla CREATIONIS[] = {
    { "Start", MODERAMEN_BULLA_INFERA, FALSUM, PRIMARIA, VIRIDIS },
    { "Back", MODERAMEN_BULLA_DEXTRA, FALSUM, ALTERA, CAERULUS }
};

hic_manens constans ModeramenTactileBulla CREATIONIS_PRIMAE[] = {
    { "Start", MODERAMEN_BULLA_INFERA, FALSUM, PRIMARIA, VIRIDIS }
};

hic_manens constans ModeramenTactileBulla SEPONENDAE[] = {
    { "Remove", MODERAMEN_BULLA_INFERA, FALSUM, PRIMARIA, RUBER },
    { "Keep", MODERAMEN_BULLA_DEXTRA, FALSUM, ALTERA, VIRIDIS }
};

hic_manens constans ModeramenTactileBulla TABELLAE[] = {
    ELIGE, REDI
};

#define NUMERUS(t) ((i32)(magnitudo(t) / magnitudo(t[ZEPHYRUM])))

nomen structura {
    constans ModeramenTactileBulla* bullae;
                               i32  numerus;
} TactusTabula;

/* ordine AmbulatorTactusModus */
hic_manens constans TactusTabula TABULAE[AMBULATOR_TACTUS_MODI] = {
    { PEDIBUS, NUMERUS(PEDIBUS) },
    { UNDAE, NUMERUS(UNDAE) },
    { VOLATUS, NUMERUS(VOLATUS) },
    { SCANSIONIS, NUMERUS(SCANSIONIS) },
    { ROTA_APERTA, NUMERUS(ROTA_APERTA) },
    { CHARTA_APERTA, NUMERUS(CHARTA_APERTA) },
    { LAPIDIS, NUMERUS(LAPIDIS) },
    { QUAESTIONIS, NUMERUS(QUAESTIONIS) },
    { CASTRORUM, NUMERUS(CASTRORUM) },
    { ARTIUM, NUMERUS(ARTIUM) },
    { PERSONARUM, NUMERUS(PERSONARUM) },
    { CREATIONIS, NUMERUS(CREATIONIS) },
    { CREATIONIS_PRIMAE, NUMERUS(CREATIONIS_PRIMAE) },
    { SEPONENDAE, NUMERUS(SEPONENDAE) },
    { TABELLAE, NUMERUS(TABELLAE) }
};

AmbulatorTactusModus
ambulator_tactus_modus (
    constans AmbulatorTactusStatus* status)
{
    si (status->personae)
    {
        redde status->seponenda ? AMBULATOR_TACTUS_SEPONENDA
            : !status->creatio ? AMBULATOR_TACTUS_PERSONAE
            : status->prima ? AMBULATOR_TACTUS_CREATIO_PRIMA
            : AMBULATOR_TACTUS_CREATIO;
    }
    redde status->rota ? AMBULATOR_TACTUS_ROTA
        : status->quaestio ? AMBULATOR_TACTUS_QUAESTIO
        : status->castra ? AMBULATOR_TACTUS_CASTRA
        : status->charta ? AMBULATOR_TACTUS_CHARTA
        : status->lapis ? AMBULATOR_TACTUS_LAPIS
        : status->artes ? AMBULATOR_TACTUS_ARTES
        : status->tabella ? AMBULATOR_TACTUS_TABELLA
        : status->in_unda ? AMBULATOR_TACTUS_UNDA
        : status->volat ? AMBULATOR_TACTUS_VOLAT
        : status->scandit ? AMBULATOR_TACTUS_SCANDIT
        : AMBULATOR_TACTUS_PEDIBUS;
}

constans ModeramenTactileBulla*
ambulator_tactus_bullae (
    AmbulatorTactusModus modus,
                     i32* numerus)
{
    *numerus = TABULAE[modus].numerus;
    redde TABULAE[modus].bullae;
}

/* modi in quibus baculus nihil ducit */
interior b32
_sine_baculo (
    AmbulatorTactusModus modus)
{
    redde modus == AMBULATOR_TACTUS_ROTA
        || modus == AMBULATOR_TACTUS_CHARTA
        || modus == AMBULATOR_TACTUS_LAPIS
        || modus == AMBULATOR_TACTUS_QUAESTIO
        || modus == AMBULATOR_TACTUS_CASTRA
        || (modus >= AMBULATOR_TACTUS_PERSONAE
            && modus <= AMBULATOR_TACTUS_SEPONENDA);
}

i32
ambulator_tactus_latentes (
    constans AmbulatorTactusStatus* status)
{
    AmbulatorTactusModus modus    = ambulator_tactus_modus(status);
                     i32 latentes = ZEPHYRUM;

    si (_sine_baculo(modus))
    {
        redde MODERAMEN_TACTILE_BACULUS_LATET;
    }
    si (modus <= AMBULATOR_TACTUS_SCANDIT && status->sine_charta)
    {
        latentes |= (i32)I << CHARTAE_INDEX;
    }
    si (modus == AMBULATOR_TACTUS_PEDIBUS)
    {
        latentes |= (i32)I << (status->iuxta_aligerum ? SALTUS_INDEX
            : ASCENDENDI_INDEX);
        latentes |= status->ad_mercem ? ZEPHYRUM
            : (i32)I << EMENDI_INDEX;
        latentes |= status->ad_lapidem && !status->ad_mercem
            ? ZEPHYRUM : (i32)I << LEGENDI_INDEX;
        latentes |= status->pugna && !status->ad_mercem
            && !status->ad_lapidem ? ZEPHYRUM : (i32)I << ICTUS_INDEX;
        latentes |= status->pugna ? ZEPHYRUM
            : ((i32)I << IACTUS_INDEX) | ((i32)I << TELI_INDEX);
    }
    si (modus == AMBULATOR_TACTUS_VOLAT && !status->in_solo)
    {
        latentes |= (i32)I << DESCENDENDI_INDEX;
    }
    redde latentes;
}

vacuum
ambulator_tactum_modum_ponere (
                    AmbulatorTactus* t,
    constans AmbulatorTactusStatus* status)
{
    t->modus    = ambulator_tactus_modus(status);
    t->ducitur  = t->ducitur && t->modus == AMBULATOR_TACTUS_LAPIS;
    si (t->promptum != status->promptum)
    {
        /* baculus tentus denuo legitur: trahens dexter aliud fit */
        t->promptum      = status->promptum;
        t->tactile.nova  = VERUM;
    }
    moderamen_tactile_bullas_ponere(&t->tactile,
        TABULAE[t->modus].bullae, TABULAE[t->modus].numerus,
        ambulator_tactus_latentes(status));
}

vacuum
ambulator_tactum_initiare (
    AmbulatorTactus* t,
            Pictrix* pictrix)
{
    AmbulatorTactusStatus status;

    memset(&status, ZEPHYRUM, magnitudo(status));
    memset(t, ZEPHYRUM, magnitudo(*t));
    moderamen_tactile_initiare(&t->tactile);
    ambulator_tactum_modum_ponere(t, &status);
    (vacuum)moderamen_tactile_picturam_initiare(&t->pictura, pictrix);
}

vacuum
ambulator_tactum_alienum_ponere (
    AmbulatorTactus* t)
{
    t->modus    = AMBULATOR_TACTUS_ALIENUS;
    t->ducitur  = FALSUM;
}

vacuum
ambulator_tactum_solvere (
    AmbulatorTactus* t)
{
    moderamen_tactile_picturam_solvere(&t->pictura);
}

/* digitus unus lapidem ducit ab ictu ad solutionem. VERUM: eventus
 * eius est */
interior b32
_ducit (
     AmbulatorTactus* t,
    constans Eventus* e,
                 i32  latitudo,
                 i32  altitudo)
{
    si (   t->modus != AMBULATOR_TACTUS_LAPIS
        || (e->genus != EVENTUS_MUS_DEPRESSUS
            && e->genus != EVENTUS_MUS_MOTUS
            && e->genus != EVENTUS_MUS_LIBERATUS)
        || e->datum.mus.indicator_genus != EVENTUS_INDICATOR_TACTUS)
    {
        redde FALSUM;
    }
    si (t->ducitur)
    {
        si (e->datum.mus.indicator != t->ducens)
        {
            redde FALSUM;
        }
        t->ducitur = e->genus != EVENTUS_MUS_LIBERATUS;
        redde VERUM;
    }
    si (   e->genus != EVENTUS_MUS_DEPRESSUS
        || moderamen_tactile_tangit(&t->tactile, e, latitudo, altitudo))
    {
        redde FALSUM;
    }
    t->ducitur  = VERUM;
    t->ducens   = e->datum.mus.indicator;
    redde VERUM;
}

b32
ambulator_tactus_eventum (
     AmbulatorTactus* t,
    constans Eventus* e,
                 i32  latitudo,
                 i32  altitudo)
{
    b32 chartae;

    si (e->genus == EVENTUS_DEFOCUS)
    {
        moderamen_tactile_liberare(&t->tactile);
        t->ducitur = FALSUM;
    }
    si (_ducit(t, e, latitudo, altitudo))
    {
        t->activus = VERUM;
        redde FALSUM;
    }
    /* digitus chartae moderamini non traditur: baculus nasceretur */
    chartae = t->modus == AMBULATOR_TACTUS_CHARTA
        && !moderamen_tactile_tangit(&t->tactile, e, latitudo, altitudo);
    si (chartae && e->genus == EVENTUS_MUS_DEPRESSUS)
    {
        redde FALSUM;
    }
    si (!moderamen_tactile_eventum_accipere(&t->tactile, e, latitudo,
        altitudo))
    {
        redde FALSUM;
    }
    t->activus = VERUM;
    redde !chartae;
}

interior vacuum
_cursum_ponere (
    AmbulatorTactus* t,
    ModeramenLectio* lectio)
{
    f32 x      = (f32)lectio->sinister_x / (f32)MODERAMEN_AXIS_MAXIMUS;
    f32 y      = (f32)lectio->sinister_y / (f32)MODERAMEN_AXIS_MAXIMUS;
    f32 limen  = t->currit ? CURSUS_DESINIT : CURSUS_INCIPIT;

    t->currit = t->modus == AMBULATOR_TACTUS_PEDIBUS
        && x * x + y * y > limen * limen;
    si (t->currit && !t->promptum)
    {
        lectio->bullae          |= (i32)I
            << MODERAMEN_BULLA_TRAHENS_DEXTER;
        lectio->trahens_dexter  = (i8)MODERAMEN_TRAHENS_MAXIMUS;
    }
}

b32
ambulator_tactum_haurire (
      AmbulatorTactus* t,
                  s64  tempus,
    ModeramenNotitia*  notitia)
{
    i32 tuberis = (i32)I << BULLA_TUBERIS;
    i32 iactus   = (i32)I << BULLA_IACTUS;
    i32 propriae = tuberis | iactus | ((i32)I << BULLA_OCULI);

    si (!moderamen_tactile_haurire(&t->tactile, tempus, notitia))
    {
        redde FALSUM;
    }
    si (notitia->lectio.bullae & tuberis)
    {
        si (!t->tuber_tentum)
        {
            t->tuber_petitum = VERUM;
        }
        t->tuber_tentum = VERUM;
    }
    alioquin
    {
        t->tuber_tentum = FALSUM;
    }
    t->iacit = (notitia->lectio.bullae & iactus) != ZEPHYRUM;
    t->mutat = t->modus == AMBULATOR_TACTUS_PEDIBUS
        && (notitia->lectio.bullae & ((i32)I
            << MODERAMEN_BULLA_UMERUS_DEXTER)) != ZEPHYRUM;
    notitia->lectio.bullae &= ~propriae;
    si (_sine_baculo(t->modus))
    {
        notitia->lectio.sinister_x  = ZEPHYRUM;
        notitia->lectio.sinister_y  = ZEPHYRUM;
    }
    _cursum_ponere(t, &notitia->lectio);
    redde VERUM;
}

vacuum
ambulator_tactum_pingere (
    AmbulatorTactus* t,
                i32  latitudo,
                i32  altitudo,
            Piscina* officina)
{
    si (t->activus)
    {
        moderamen_tactile_picturam_pingere(&t->pictura, &t->tactile,
            latitudo, altitudo, officina);
    }
}

vacuum
ambulator_mensuram_initiare (
    AmbulatorMensura* m,
                 s64  initium,
                 s64  nunc)
{
    character linea[CXXVIII];

    memset(m, ZEPHYRUM, magnitudo(*m));
    m->initium  = nunc;
    m->activa   = filum_directorium_creare_cum_parentibus(
        MENSURAE_DIRECTORIUM);
    sprintf(linea, "start: loaded in %ld ms\n",
        (longus)(nunc - initium));
    m->activa = m->activa
        && filum_appendere_literis(AMBULATOR_MENSURAE_VIA, linea);
}

interior integer
_mebi (
    i64 octeti)
{
    redde (integer)(octeti / (i64)(MXXIV * MXXIV));
}

vacuum
ambulator_mensuram_addere (
    AmbulatorMensura* m,
                 s64  nunc,
                 f64  machinae_ms,
  constans character* pictura,
                 f32  x,
                 f32  z)
{
           character linea[CCLVI];
    MemoriaProcessus memoria;
     TelephoniStatus status;
                 s64 ms = m->ante ? nunc - m->ante : ZEPHYRUM;
                 f64 processor = (f64)clock() * 1000.0
                     / (f64)CLOCKS_PER_SEC;
                 f64 labor;

    si (!m->activa)
    {
        redde;
    }
    m->ante            = nunc;
    labor              = processor - m->processor_ante;
    m->processor_ante  = processor;
    si (ms <= ZEPHYRUM || ms > MENSURAE_HIATUS)
    {
        redde;
    }
    m->spatium += ms;
    m->quadra++;
    m->processoris_ms += labor;
    m->tarda    += ms > QUADRUM_TARDUM ? I : ZEPHYRUM;
    m->pessimum  = ms > m->pessimum ? ms : m->pessimum;
    si (machinae_ms > 0.0)
    {
        m->machinae_ms += machinae_ms;
        m->machinae++;
    }
    si (m->spatium < AMBULATOR_MENSURAE_SPATIUM)
    {
        redde;
    }
    (vacuum)memoria_processus_legere(ZEPHYRUM, &memoria);
    (vacuum)telephoni_statum_legere(&status);
    sprintf(linea, "%4ld s %s fps %.1f worst %ld ms slow %u gpu %.2f ms"
        " cpu %.2f ms mem %d peak %d left %d MB heat %d at %.0f %.0f\n",
        (longus)((nunc - m->initium) / (s64)M),
        pictura,
        (f64)m->quadra * 1000.0 / (f64)m->spatium,
        (longus)m->pessimum, (insignatus integer)m->tarda,
        m->machinae ? m->machinae_ms / (f64)m->machinae : 0.0,
        m->processoris_ms / (f64)m->quadra,
        _mebi(memoria.vestigium), _mebi(memoria.vestigium_apex),
        _mebi(status.reliqua), (integer)status.calor,
        (duplex)x, (duplex)z);
    (vacuum)filum_appendere_literis(AMBULATOR_MENSURAE_VIA, linea);
    m->spatium      = ZEPHYRUM;
    m->pessimum     = ZEPHYRUM;
    m->quadra       = ZEPHYRUM;
    m->tarda        = ZEPHYRUM;
    m->machinae_ms  = 0.0;
    m->machinae     = ZEPHYRUM;
    m->processoris_ms = 0.0;
}
