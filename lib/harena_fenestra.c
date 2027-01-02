/* harena_fenestra.c - vide harena_fenestra.h */

#include "harena_fenestra.h"
#include "eventus.h"
#include "fenestra.h"
#include "fenestra_tempus.h"
#include "harena_tactus.h"
#include "moderamen.h"
#include <string.h>

hic_manens constans Ligamen LIGAMINA[] = {
    { HARENA_ACTIO_DEXTRORSUM, LIGAMEN_CLAVIS, CLAVIS_DEXTER },
    { HARENA_ACTIO_DEXTRORSUM, LIGAMEN_RUNA, 'd' },
    { HARENA_ACTIO_DEXTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEXTRA },
    { HARENA_ACTIO_SINISTRORSUM, LIGAMEN_CLAVIS, CLAVIS_SINISTER },
    { HARENA_ACTIO_SINISTRORSUM, LIGAMEN_RUNA, 'a' },
    { HARENA_ACTIO_SINISTRORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_SINISTRA },
    { HARENA_ACTIO_SURSUM, LIGAMEN_CLAVIS, CLAVIS_SURSUM },
    { HARENA_ACTIO_SURSUM, LIGAMEN_RUNA, 'w' },
    { HARENA_ACTIO_SURSUM, LIGAMEN_BULLA, MODERAMEN_BULLA_CRUX_SURSUM },
    { HARENA_ACTIO_DEORSUM, LIGAMEN_CLAVIS, CLAVIS_DEORSUM },
    { HARENA_ACTIO_DEORSUM, LIGAMEN_RUNA, 's' },
    { HARENA_ACTIO_DEORSUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_CRUX_DEORSUM },
    { HARENA_ACTIO_ICTUS, LIGAMEN_RUNA, 'j' },
    { HARENA_ACTIO_ICTUS, LIGAMEN_RUNA, 'x' },
    { HARENA_ACTIO_ICTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_SINISTRA },
    { HARENA_ACTIO_SALTUS, LIGAMEN_CLAVIS, CLAVIS_SPATIUM },
    { HARENA_ACTIO_SALTUS, LIGAMEN_BULLA, MODERAMEN_BULLA_INFERA },
    { HARENA_ACTIO_FUGA, LIGAMEN_RUNA, 'k' },
    { HARENA_ACTIO_FUGA, LIGAMEN_RUNA, 'c' },
    { HARENA_ACTIO_FUGA, LIGAMEN_BULLA, MODERAMEN_BULLA_DEXTRA },
    { HARENA_ACTIO_IACTUS, LIGAMEN_RUNA, 'l' },
    { HARENA_ACTIO_IACTUS, LIGAMEN_RUNA, 'v' },
    { HARENA_ACTIO_IACTUS, LIGAMEN_BULLA,
      MODERAMEN_BULLA_TRAHENS_DEXTER },
    { HARENA_ACTIO_IACTUS, LIGAMEN_BULLA,
      MODERAMEN_BULLA_TRAHENS_SINISTER },
    { HARENA_ACTIO_PAUSA, LIGAMEN_CLAVIS, CLAVIS_EFFUGIUM },
    { HARENA_ACTIO_PAUSA, LIGAMEN_RUNA, 'p' },
    { HARENA_ACTIO_PAUSA, LIGAMEN_BULLA, MODERAMEN_BULLA_INITIUM },
    { HARENA_ACTIO_ITERUM, LIGAMEN_RUNA, 'r' },
    { HARENA_ACTIO_ITERUM, LIGAMEN_CLAVIS, CLAVIS_REDITUS },
    { HARENA_ACTIO_ITERUM, LIGAMEN_BULLA, HARENA_TACTUS_ITERUM },
    { HARENA_ACTIO_PERSONA, LIGAMEN_RUNA, 'f' },
    { HARENA_ACTIO_PERSONA, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { HARENA_ACTIO_PERSONA_PRIOR, LIGAMEN_RUNA, 'g' },
    { HARENA_ACTIO_TELUM, LIGAMEN_RUNA, '.' },
    { HARENA_ACTIO_TELUM, LIGAMEN_RUNA, 'e' },
    { HARENA_ACTIO_TELUM, LIGAMEN_BULLA,
      MODERAMEN_BULLA_UMERUS_DEXTER },
    { HARENA_ACTIO_TELUM_PRIUS, LIGAMEN_RUNA, ',' },
    { HARENA_ACTIO_TELUM_PRIUS, LIGAMEN_BULLA,
      MODERAMEN_BULLA_UMERUS_SINISTER },
    { HARENA_ACTIO_PAGINA, LIGAMEN_BULLA,
      MODERAMEN_BULLA_UMERUS_DEXTER },
    { HARENA_ACTIO_PAGINA_PRIOR, LIGAMEN_BULLA,
      MODERAMEN_BULLA_UMERUS_SINISTER },
    { HARENA_ACTIO_ALTERA, LIGAMEN_RUNA, 'f' },
    { HARENA_ACTIO_ALTERA, LIGAMEN_BULLA, MODERAMEN_BULLA_SUPERA },
    { HARENA_ACTIO_PERSONA_I, LIGAMEN_RUNA, '1' },
    { HARENA_ACTIO_PERSONA_I + I, LIGAMEN_RUNA, '2' },
    { HARENA_ACTIO_PERSONA_I + II, LIGAMEN_RUNA, '3' },
    { HARENA_ACTIO_PERSONA_I + III, LIGAMEN_RUNA, '4' },
    { HARENA_ACTIO_PERSONA_I + IV, LIGAMEN_RUNA, '5' },
    { HARENA_ACTIO_PERSONA_I + V, LIGAMEN_RUNA, '6' },
    { HARENA_ACTIO_PERSONA_I + VI, LIGAMEN_RUNA, '7' },
    { HARENA_ACTIO_TABELLA, LIGAMEN_CLAVIS, CLAVIS_TABULA },
    { HARENA_ACTIO_LUMEN, LIGAMEN_CLAVIS, CLAVIS_F7 },
    { HARENA_ACTIO_CLARITAS, LIGAMEN_CLAVIS, CLAVIS_F8 },
    { HARENA_ACTIO_ACUMEN, LIGAMEN_CLAVIS, CLAVIS_F9 },
    { HARENA_ACTIO_TABELLA, LIGAMEN_BULLA, MODERAMEN_BULLA_SELECTIO },
    { HARENA_ACTIO_ORDINARIUS, LIGAMEN_RUNA, 'o' },
    { HARENA_ACTIO_ARBOR, LIGAMEN_RUNA, 't' },
    { HARENA_ACTIO_ARBOR, LIGAMEN_RUNA, 'u' },
    { HARENA_ACTIO_ARBOR, LIGAMEN_BULLA,
      MODERAMEN_BULLA_BACULUS_DEXTER },
    { HARENA_ACTIO_FAUCES, LIGAMEN_RUNA, 'h' },
    { HARENA_ACTIO_FAUCES, LIGAMEN_BULLA,
      MODERAMEN_BULLA_BACULUS_SINISTER },
    { HARENA_ACTIO_EXI, LIGAMEN_RUNA, 'q' },
    { HARENA_ACTIO_ABITUS, LIGAMEN_RUNA, 'm' },
    { HARENA_ACTIO_ABITUS, LIGAMEN_BULLA, HARENA_TACTUS_ABITUS }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

b32
harena_ligamina_initiare (
    Ligamina* l)
{
    redde ligamina_initiare(l, LIGAMINA, LIGAMINUM, HARENA_ACTIONES);
}

b32
harena_fenestra_aperire (
        HarenaFenestra* f,
               Piscina* piscina,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   b32  occulta,
                   b32  initus,
                   i32  charta)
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
    optiones.pictrix.charta            = charta;
    optiones.pictiones                 = HARENA_FENESTRA_PICTIONES;
    optiones.locatae                   = HARENA_FENESTRA_LOCATAE;
    si (occulta)
    {
        optiones.pictrix.latitudo = latitudo;
        optiones.pictrix.altitudo = altitudo;
    }
    harena_sedes_initiare(&f->sedes);
    moderamen_tactile_initiare(&f->tactile);
    si (   !harena_ligamina_initiare(&f->ligamina)
        || !harena_ligamina_initiare(&f->secunda)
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
_seiungere (
     Ligamina* l,
          i32  sedes)
{
    ModeramenNotitia n;

    memset(&n, ZEPHYRUM, magnitudo(n));
    n.sedes = sedes;
    n.genus = MODERAMEN_NOTITIA_SEIUNCTA;
    ligamina_notitiam_accipere(l, &n);
}

/* notitiam lusori suo dare */
interior vacuum
_notitiam_accipere (
               HarenaFenestra* f,
    constans ModeramenNotitia* notitia)
{
    commutatio (harena_sedes_accipere(&f->sedes, notitia,
        f->socius_licet))
    {
        casus HARENA_NOTITIA_SECUNDI:
            ligamina_notitiam_accipere(&f->secunda, notitia);
            frange;
        casus HARENA_NOTITIA_ACCEDIT:
            _seiungere(&f->ligamina, notitia->sedes);
            ligamina_notitiam_accipere(&f->secunda, notitia);
            /* bulla qua accessit ludum non sistit */
            (vacuum)ligamina_ictum(&f->secunda, HARENA_ACTIO_PAUSA);
            f->accessit  = VERUM;
            f->abest     = FALSUM;
            frange;
        casus HARENA_NOTITIA_ABEST:
            ligamina_notitiam_accipere(&f->secunda, notitia);
            f->abest = VERUM;
            frange;
        casus HARENA_NOTITIA_PRIMI:
        ordinarius:
            ligamina_notitiam_accipere(&f->ligamina, notitia);
            frange;
    }
}

vacuum
harena_fenestra_socium_dimittere (
    HarenaFenestra* f)
{
    si (f->sedes.secunda != HARENA_SEDES_NULLA)
    {
        _seiungere(&f->secunda, (i32)f->sedes.secunda);
    }
    harena_sedes_dimittere(&f->sedes);
    ligamina_liberare(&f->secunda);
    f->accessit  = FALSUM;
    f->abest     = FALSUM;
}

/* digiti notitias lusori primo directe dant: sedem nemo eligit */
interior vacuum
_tactum_haurire (
    HarenaFenestra* f,
               s64  tempus)
{
    ModeramenNotitia notitia;

    si (!f->tactus)
    {
        redde;
    }
    dum (moderamen_tactile_haurire(&f->tactile, tempus, &notitia))
    {
        ligamina_notitiam_accipere(&f->ligamina, &notitia);
    }
}

/* VERUM si digitus fuit */
interior b32
_tactum_accipere (
      HarenaFenestra* f,
    constans Eventus* e)
{
    i32 latitudo = ZEPHYRUM;
    i32 altitudo = ZEPHYRUM;

    fenestra_obtinere_magnitudinem(f->pro.fenestra, &latitudo,
        &altitudo);
    si (!moderamen_tactile_eventum_accipere(&f->tactile, e, latitudo,
        altitudo))
    {
        redde FALSUM;
    }
    f->tactus = VERUM;
    _tactum_haurire(f, e->tempus);
    redde VERUM;
}

/* clavis aut moderamen verum: bullae abeunt donec digitus tangat */
interior vacuum
_tactum_deponere (
    HarenaFenestra* f)
{
    si (f->tactus)
    {
        moderamen_tactile_liberare(&f->tactile);
        _tactum_haurire(f, (s64)fenestra_tempus_ms());
        f->tactus = FALSUM;
    }
}

interior vacuum
_murem_accipere (
      HarenaFenestra* f,
    constans Eventus* e)
{
    i32 latitudo = ZEPHYRUM;
    i32 altitudo = ZEPHYRUM;

    si (   e->genus != EVENTUS_MUS_MOTUS
        && e->genus != EVENTUS_MUS_DEPRESSUS
        && e->genus != EVENTUS_MUS_LIBERATUS)
    {
        redde;
    }
    fenestra_obtinere_magnitudinem(f->pro.fenestra, &latitudo,
        &altitudo);
    si (latitudo == ZEPHYRUM || altitudo == ZEPHYRUM)
    {
        redde;
    }
    f->mus_dextrorsum = 2.0f * (f32)e->datum.mus.x / (f32)latitudo
        - 1.0f;
    f->mus_sursum = 1.0f - 2.0f * (f32)e->datum.mus.y / (f32)altitudo;
    si (e->genus == EVENTUS_MUS_MOTUS)
    {
        f->mus_motus = VERUM;
        redde;
    }
    si (e->datum.mus.botton != MUS_SINISTER)
    {
        redde;
    }
    f->mus_tentus = e->genus == EVENTUS_MUS_DEPRESSUS;
    si (f->mus_tentus)
    {
        f->mus_ictus = VERUM;
        f->mus_motus = VERUM;
    }
}

b32
harena_fenestra_curare (
    HarenaFenestra* f)
{
             Eventus e;
    ModeramenNotitia notitia;
                 b32 manet = VERUM;

    fenestra_perscrutari_eventus(f->pro.fenestra);
    dum (fenestra_obtinere_eventus(f->pro.fenestra, &e))
    {
        si (e.genus == EVENTUS_CLAUDERE)
        {
            manet = FALSUM;
        }
        si (e.genus == EVENTUS_DEFOCUS)
        {
            f->focus_amissus  = VERUM;
            f->mus_tentus     = FALSUM;
            ligamina_liberare(&f->secunda);
            moderamen_tactile_liberare(&f->tactile);
        }
        si (f->initus && e.genus == EVENTUS_CLAVIS_DEPRESSUS)
        {
            _tactum_deponere(f);
        }
        si (f->initus && !_tactum_accipere(f, &e))
        {
            (vacuum)ligamina_eventum_accipere(&f->ligamina, &e);
            _murem_accipere(f, &e);
            f->sedes.claviatura = f->sedes.claviatura
                || e.genus == EVENTUS_CLAVIS_DEPRESSUS;
        }
    }
    proscaenium_moderamen_colligere(&f->pro);
    _tactum_haurire(f, (s64)fenestra_tempus_ms());
    dum (proscaenium_notitiam_haurire(&f->pro, &notitia))
    {
        moderamen_tactile_cedere(&f->tactile);
        si (   notitia.genus == MODERAMEN_NOTITIA_MUTATA
            && notitia.lectio.bullae != ZEPHYRUM)
        {
            _tactum_deponere(f);
        }
        _notitiam_accipere(f, &notitia);
    }
    redde manet && !fenestra_debet_claudere(f->pro.fenestra);
}

vacuum
harena_fenestra_intentum (
    constans HarenaFenestra* f,
                        i32  lusor,
                        f32* dextrorsum,
                        f32* sursum)
{
    ModeramenIntentum i = moderamen_lusor_intentum_dexter(lusor
        ? &f->secunda.lusor : &f->ligamina.lusor);

    *dextrorsum  = i.dextrorsum;
    *sursum      = i.sursum;
}

vacuum
harena_fenestra_directio (
    constans HarenaFenestra* f,
                        i32  lusor,
                        f32* dextrorsum,
                        f32* sursum)
{
    constans Ligamina* l = lusor ? &f->secunda : &f->ligamina;

    *dextrorsum = ligamina_axis(l,
        HARENA_ACTIO_SINISTRORSUM, HARENA_ACTIO_DEXTRORSUM,
        ligamina_baculus(l).dextrorsum);
    *sursum = ligamina_axis(l, HARENA_ACTIO_DEORSUM,
        HARENA_ACTIO_SURSUM, ligamina_baculus(l).sursum);
}
