/* vorago_fenestra.c - vide vorago_fenestra.h */

#include "vorago_fenestra.h"
#include "eventus.h"
#include "fenestra.h"
#include "moderamen.h"
#include <string.h>

#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    (VORAGO_RES_MAXIMAE + VIII)

hic_manens constans Ligamen LIGAMINA[] = {
    { VORAGO_ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { VORAGO_ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { VORAGO_ACTIO_DEXTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEXTRA },
    { VORAGO_ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { VORAGO_ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { VORAGO_ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SINISTRA },
    { VORAGO_ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { VORAGO_ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { VORAGO_ACTIO_SURSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SURSUM },
    { VORAGO_ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { VORAGO_ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { VORAGO_ACTIO_DEORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEORSUM },
    { VORAGO_ACTIO_PAUSA, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { VORAGO_ACTIO_PAUSA, LIGAMEN_RUNA, 'p' },
    { VORAGO_ACTIO_PAUSA, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { VORAGO_ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { VORAGO_ACTIO_ITERUM, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { VORAGO_ACTIO_UMBRA, LIGAMEN_RUNA, 'g' },
    { VORAGO_ACTIO_UMBRA, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { VORAGO_ACTIO_SONUS, LIGAMEN_RUNA, 'm' },
    { VORAGO_ACTIO_ELIGE, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { VORAGO_ACTIO_ELIGE, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { VORAGO_ACTIO_ELIGE, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { VORAGO_ACTIO_BACULUS_DEXTRORSUM, LIGAMEN_BACULUS_DEXTRORSUM, LX },
    { VORAGO_ACTIO_BACULUS_SINISTRORSUM, LIGAMEN_BACULUS_SINISTRORSUM,
      LX },
    { VORAGO_ACTIO_BACULUS_SURSUM, LIGAMEN_BACULUS_SURSUM, LX },
    { VORAGO_ACTIO_BACULUS_DEORSUM, LIGAMEN_BACULUS_DEORSUM, LX },
    { VORAGO_ACTIO_EXI, LIGAMEN_RUNA, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

b32
vorago_fenestra_aperire (
        VoragoFenestra* f,
               Piscina* piscina,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   b32  occulta,
                   b32  initus)
{
    FenestraConfiguratio configuratio;
     ProscaeniumOptiones optiones;

    memset(f, ZEPHYRUM, magnitudo(*f));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = titulus;
    configuratio.latitudo  = latitudo;
    configuratio.altitudo  = altitudo;
    configuratio.vexilla   = occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    optiones.pictrix.umbratorum_sedes  = PROSCAENII_UMBRATORES;
    optiones.pictiones                 = PICTIONES_MAXIMAE;
    optiones.locatae                   = LOCATAE_MAXIMAE;
    si (occulta)
    {
        optiones.pictrix.latitudo = latitudo;
        optiones.pictrix.altitudo = altitudo;
    }
    si (   !ligamina_initiare(&f->ligamina, LIGAMINA, LIGAMINUM,
            VORAGO_ACTIONES)
        || !proscaenium_fenestram_aperire(&f->pro, piscina,
            &configuratio)
        || !proscaenium_pictricem_aperire(&f->pro, piscina, &optiones))
    {
        (vacuum)proscaenium_claudere(&f->pro);
        redde FALSUM;
    }
    f->initus = initus;
    si (initus)
    {
        (vacuum)proscaenium_moderamen_aperire(&f->pro, piscina);
    }
    si (!occulta)
    {
        fenestra_monstrare(f->pro.fenestra);
        fenestra_focus(f->pro.fenestra);
    }
    redde VERUM;
}

interior vacuum
_tactum_accipere (
      VoragoFenestra* f,
    constans Eventus* e)
{
    i32 latitudo;
    i32 altitudo;
    f32 x;
    f32 y;

    si (   e->datum.mus.botton != MUS_SINISTER
        || (e->genus != EVENTUS_MUS_DEPRESSUS
            && e->genus != EVENTUS_MUS_LIBERATUS))
    {
        redde;
    }
    fenestra_obtinere_magnitudinem(f->pro.fenestra, &latitudo,
        &altitudo);
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde;
    }
    x = (f32)e->datum.mus.x / (f32)latitudo;
    y = (f32)e->datum.mus.y / (f32)altitudo;
    si (e->genus == EVENTUS_MUS_DEPRESSUS)
    {
        f->pressum    = VERUM;
        f->pressum_x  = x;
        f->pressum_y  = y;
        redde;
    }
    f->solutum    = VERUM;
    f->solutum_x  = x;
    f->solutum_y  = y;
}

/* digitus ubique in fenestra: tractus foramen ducit. Alter digitus
 * simul pulsare potest. */
interior vacuum
_digitum_accipere (
      VoragoFenestra* f,
    constans Eventus* e)
{
    f32 x          = (f32)e->datum.mus.x;
    f32 y          = (f32)e->datum.mus.y;
    s32 indicator  = e->datum.mus.indicator;
    i32 k;

    si (   e->datum.mus.indicator_genus != EVENTUS_INDICATOR_TACTUS
        || (e->genus != EVENTUS_MUS_DEPRESSUS
            && e->genus != EVENTUS_MUS_MOTUS
            && e->genus != EVENTUS_MUS_LIBERATUS))
    {
        redde;
    }
    f->digito_regitur = VERUM;
    per (k = ZEPHYRUM; k < II; k++)
    {
        BaculusDigiti* b = &f->digiti[k];

        si (e->genus == EVENTUS_MUS_DEPRESSUS)
        {
            si (baculus_digiti_deprimere(b, indicator, x, y, e->tempus))
            {
                redde;
            }
        }
        alioquin si (e->genus == EVENTUS_MUS_MOTUS)
        {
            baculus_digiti_movere(b, indicator, x, y);
        }
        alioquin si (baculus_digiti_solvere(b, indicator, x, y,
            e->tempus))
        {
            f->pulsus = VERUM;
        }
    }
}

b32
vorago_fenestra_curare (
    VoragoFenestra* f)
{
             Eventus e;
    ModeramenNotitia notitia;
                 b32 manet = VERUM;

    f->pressum = FALSUM;
    f->solutum = FALSUM;
    f->pulsus  = FALSUM;
    fenestra_perscrutari_eventus(f->pro.fenestra);
    dum (fenestra_obtinere_eventus(f->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            manet = FALSUM;
        }
        si (e.genus == EVENTUS_DEFOCUS)
        {
            f->focus_amissus = VERUM;
            baculus_digiti_initiare(&f->digiti[ZEPHYRUM]);
            baculus_digiti_initiare(&f->digiti[I]);
        }
        si (f->initus)
        {
            si (ligamina_eventum_accipere(&f->ligamina, &e))
            {
                f->digito_regitur = FALSUM;
            }
            _tactum_accipere(f, &e);
            _digitum_accipere(f, &e);
        }
    }
    proscaenium_moderamen_colligere(&f->pro);
    dum (proscaenium_notitiam_haurire(&f->pro, &notitia))
    {
        ligamina_notitiam_accipere(&f->ligamina, &notitia);
        f->digito_regitur = FALSUM;
    }
    redde manet && !fenestra_debet_claudere(f->pro.fenestra);
}

interior s32
_ictus (
    VoragoFenestra* f,
       VoragoActio  prima,
       VoragoActio  altera)
{
    b32 a = ligamina_ictum(&f->ligamina, prima);
    b32 b = ligamina_ictum(&f->ligamina, altera);

    redde a || b ? 1 : 0;
}

vacuum
vorago_fenestra_passus (
    VoragoFenestra* f,
               s32* dextrorsum,
               s32* deorsum)
{
    *dextrorsum = _ictus(f, VORAGO_ACTIO_DEXTRORSUM,
        VORAGO_ACTIO_BACULUS_DEXTRORSUM);
    *dextrorsum -= _ictus(f, VORAGO_ACTIO_SINISTRORSUM,
        VORAGO_ACTIO_BACULUS_SINISTRORSUM);
    *deorsum = _ictus(f, VORAGO_ACTIO_DEORSUM,
        VORAGO_ACTIO_BACULUS_DEORSUM);
    *deorsum -= _ictus(f, VORAGO_ACTIO_SURSUM,
        VORAGO_ACTIO_BACULUS_SURSUM);
}

VoragoVoluntas
vorago_fenestra_voluntas (
    constans VoragoFenestra* f)
{
    ModeramenIntentum baculus = ligamina_baculus(&f->ligamina);
       VoragoVoluntas v;
                  f32 x;
                  f32 z;

    v.x = ligamina_axis(&f->ligamina, VORAGO_ACTIO_SINISTRORSUM,
        VORAGO_ACTIO_DEXTRORSUM, baculus.dextrorsum);
    v.z = ligamina_axis(&f->ligamina, VORAGO_ACTIO_SURSUM,
        VORAGO_ACTIO_DEORSUM, -baculus.sursum);
    baculus_digiti_legere(&f->digiti[ZEPHYRUM], &x, &z);
    si (x != 0.0f || z != 0.0f)
    {
        v.x = x;
        v.z = z;
    }
    v.iacit = FALSUM;
    redde v;
}
