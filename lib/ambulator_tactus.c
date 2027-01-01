/* ambulator_tactus.c - vide ambulator_tactus.h */

#include "ambulator_tactus.h"
#include "filum.h"
#include "memoria_processus.h"
#include "tabula_pixelorum.h"
#include "telephoni_status.h"
#include <stdio.h>
#include <string.h>

#define VIRIDIS    RGBA(XLV, CX, LXX, CL)
#define CAERULUS   RGBA(XLV, LXXXV, CL, CL)
#define ATER       RGBA(XX, XXVI, XXXVIII, CXXXV)

/* bullae quas moderamen verum non habet: numquam ad ludum eunt */
#define BULLA_OCULI    (MODERAMEN_BULLAE_OMNES - I)
#define BULLA_TUBERIS  (MODERAMEN_BULLAE_OMNES - II)

#define MENSURAE_DIRECTORIUM  "build/ambulator"
#define QUADRUM_TARDUM        XXV
/* applicatio in tergo stetit: quadrum tardum non est */
#define MENSURAE_HIATUS       3000

hic_manens constans ModeramenTactileBulla BULLAE[] = {
    { "Look\ndrag", BULLA_OCULI, VERUM,
      TACTILE_ANCORA_DEXTRA, -118.0f, -170.0f, 56.0f, 0.0f, ATER },
    { "Jump", MODERAMEN_BULLA_INFERA, FALSUM,
      TACTILE_ANCORA_DEXTRA, -98.0f, -62.0f, 38.0f, 0.0f, VIRIDIS },
    { "Run", MODERAMEN_BULLA_TRAHENS_DEXTER, FALSUM,
      TACTILE_ANCORA_DEXTRA, -196.0f, -62.0f, 33.0f, 0.0f, CAERULUS },
    { "Simple", BULLA_TUBERIS, FALSUM,
      TACTILE_ANCORA_DEXTRA, -66.0f, 36.0f, 15.0f, 20.0f, ATER }
};

#define BULLARUM  ((i32)(magnitudo(BULLAE) / magnitudo(BULLAE[ZEPHYRUM])))

vacuum
ambulator_tactum_initiare (
    AmbulatorTactus* t,
            Pictrix* pictrix)
{
    memset(t, ZEPHYRUM, magnitudo(*t));
    moderamen_tactile_initiare(&t->tactile);
    moderamen_tactile_bullas_ponere(&t->tactile, BULLAE, BULLARUM,
        ZEPHYRUM);
    (vacuum)moderamen_tactile_picturam_initiare(&t->pictura, pictrix);
}

vacuum
ambulator_tactum_solvere (
    AmbulatorTactus* t)
{
    moderamen_tactile_picturam_solvere(&t->pictura);
}

b32
ambulator_tactus_eventum (
     AmbulatorTactus* t,
    constans Eventus* e,
                 i32  latitudo,
                 i32  altitudo)
{
    si (e->genus == EVENTUS_DEFOCUS)
    {
        moderamen_tactile_liberare(&t->tactile);
    }
    si (!moderamen_tactile_eventum_accipere(&t->tactile, e, latitudo,
        altitudo))
    {
        redde FALSUM;
    }
    t->activus = VERUM;
    redde VERUM;
}

b32
ambulator_tactum_haurire (
      AmbulatorTactus* t,
                  s64  tempus,
    ModeramenNotitia*  notitia)
{
    i32 tuberis = (i32)I << BULLA_TUBERIS;
    i32 propriae = tuberis | ((i32)I << BULLA_OCULI);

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
    notitia->lectio.bullae &= ~propriae;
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
                 b32  tuber,
                 f32  x,
                 f32  z)
{
           character linea[CCLVI];
    MemoriaProcessus memoria;
     TelephoniStatus status;
                 s64 ms = m->ante ? nunc - m->ante : ZEPHYRUM;

    si (!m->activa)
    {
        redde;
    }
    m->ante = nunc;
    si (ms <= ZEPHYRUM || ms > MENSURAE_HIATUS)
    {
        redde;
    }
    m->spatium += ms;
    m->quadra++;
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
        " mem %d peak %d left %d MB heat %d at %.0f %.0f\n",
        (longus)((nunc - m->initium) / (s64)M),
        tuber ? "simple" : "full",
        (f64)m->quadra * 1000.0 / (f64)m->spatium,
        (longus)m->pessimum, (insignatus integer)m->tarda,
        m->machinae ? m->machinae_ms / (f64)m->machinae : 0.0,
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
}
