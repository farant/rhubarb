/* saltator_fenestra.c - vide saltator_fenestra.h */

#include "saltator_fenestra.h"
#include "eventus.h"
#include "moderamen.h"
#include <string.h>

#define PICTIONES_MAXIMAE  4096u
#define LOCATAE_MAXIMAE    1024u

nomen structura {
    SaltatorActio actio;
              b32 bulla;       /* VERUM: codex ModeramenBulla */
              i32 codex;       /* aliter clavis aut runa */
} Ligamen;

hic_manens constans Ligamen LIGAMINA[] = {
    { SALTATOR_ACTIO_DEXTRORSUM, FALSUM, CLAVIS_DEXTER },
    { SALTATOR_ACTIO_DEXTRORSUM, FALSUM, 'd' },
    { SALTATOR_ACTIO_DEXTRORSUM, VERUM, MODERAMEN_BULLA_CRUX_DEXTRA },
    { SALTATOR_ACTIO_SINISTRORSUM, FALSUM, CLAVIS_SINISTER },
    { SALTATOR_ACTIO_SINISTRORSUM, FALSUM, 'a' },
    { SALTATOR_ACTIO_SINISTRORSUM, VERUM,
      MODERAMEN_BULLA_CRUX_SINISTRA },
    { SALTATOR_ACTIO_DEORSUM, FALSUM, CLAVIS_DEORSUM },
    { SALTATOR_ACTIO_DEORSUM, FALSUM, 's' },
    { SALTATOR_ACTIO_DEORSUM, VERUM, MODERAMEN_BULLA_CRUX_DEORSUM },
    { SALTATOR_ACTIO_SALTUS, FALSUM, CLAVIS_SPATIUM },
    { SALTATOR_ACTIO_SALTUS, FALSUM, CLAVIS_SURSUM },
    { SALTATOR_ACTIO_SALTUS, FALSUM, 'w' },
    { SALTATOR_ACTIO_SALTUS, VERUM, MODERAMEN_BULLA_INFERA },
    { SALTATOR_ACTIO_PAUSA, FALSUM, CLAVIS_EFFUGIUM },
    { SALTATOR_ACTIO_PAUSA, FALSUM, 'p' },
    { SALTATOR_ACTIO_PAUSA, VERUM, MODERAMEN_BULLA_INITIUM },
    { SALTATOR_ACTIO_ITERUM, FALSUM, 'r' },
    { SALTATOR_ACTIO_ITERUM, VERUM, MODERAMEN_BULLA_SELECTIO },
    { SALTATOR_ACTIO_EXI, FALSUM, 'q' }
};

#define LIGAMINUM \
    ((i32)(magnitudo(LIGAMINA) / magnitudo(LIGAMINA[ZEPHYRUM])))

interior vacuum
_omnia_liberare (
    SaltatorFenestra* f)
{
    memset(f->tentae, ZEPHYRUM, magnitudo(f->tentae));
    memset(f->ictus, ZEPHYRUM, magnitudo(f->ictus));
}

interior vacuum
_tenere (
    SaltatorFenestra* f,
                 i32  ligamen,
                 b32  tenta)
{
    si (tenta && !f->tentae[ligamen])
    {
        f->ictus[LIGAMINA[ligamen].actio] = VERUM;
    }
    f->tentae[ligamen] = tenta;
}

interior vacuum
_clavem_accipere (
    SaltatorFenestra* f,
    constans Eventus* e)
{
    i32 clavis  = (i32)e->datum.clavis.clavis;
    i32 runa    = (i32)e->datum.clavis.runa;
    i32 k;

    per (k = ZEPHYRUM; k < LIGAMINUM; k++)
    {
        si (   !LIGAMINA[k].bulla && (LIGAMINA[k].codex == clavis
            || LIGAMINA[k].codex == runa))
        {
            _tenere(f, k, e->genus == EVENTUS_CLAVIS_DEPRESSUS);
        }
    }
}

interior vacuum
_moderamen_curare (
    SaltatorFenestra* f)
{
    ModeramenNotitia notitia;
                 i32 k;

    si (!f->fons)
    {
        redde;
    }
    moderamen_fons_colligere(f->fons);
    dum (moderamen_anulus_haurire(&f->moderamen.anulus, &notitia))
    {
        (vacuum)moderamen_lusor_accipere(&f->lusor, &notitia);
        si (!f->initus || !f->in_fronte)
        {
            perge;
        }
        per (k = ZEPHYRUM; k < LIGAMINUM; k++)
        {
            si (LIGAMINA[k].bulla)
            {
                _tenere(f, k, moderamen_lusor_tenet(&f->lusor,
                    LIGAMINA[k].codex));
            }
        }
    }
}

b32
saltator_fenestra_aperire (
      SaltatorFenestra* f,
               Piscina* piscina,
    constans character* titulus,
                   i32  latitudo,
                   i32  altitudo,
                   b32  occulta,
                   b32  initus)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones optiones;

    memset(f, ZEPHYRUM, magnitudo(*f));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = titulus;
    configuratio.latitudo  = latitudo;
    configuratio.altitudo  = altitudo;
    configuratio.vexilla   = occulta ? FENESTRA_OCCULTA
        : (FENESTRA_ORDINARIA | FENESTRA_CENTRATA);
    si (occulta)
    {
        optiones.latitudo = latitudo;
        optiones.altitudo = altitudo;
    }
    f->fenestra = fenestra_creare(piscina, &configuratio);
    si (!f->fenestra)
    {
        redde FALSUM;
    }
    f->pictrix = pictrix_creare(piscina, f->fenestra, &optiones);
    si (f->pictrix)
    {
        f->sp = statua_pictrix_creare(piscina, f->pictrix,
            PICTIONES_MAXIMAE);
        f->index = statua_locatae_creare(piscina, LOCATAE_MAXIMAE);
    }
    si (!f->sp || !f->index)
    {
        saltator_fenestra_claudere(f);
        redde FALSUM;
    }
    f->initus = initus;
    moderamen_initiare(&f->moderamen);
    si (initus)
    {
        f->fons = moderamen_fons_aperire(&f->moderamen, piscina,
            FALSUM);
    }
    si (!occulta)
    {
        fenestra_monstrare(f->fenestra);
        fenestra_focus(f->fenestra);
    }
    redde VERUM;
}

vacuum
saltator_fenestra_claudere (
    SaltatorFenestra* f)
{
    si (f->fons)
    {
        moderamen_fons_claudere(f->fons);
    }
    si (f->sp)
    {
        statua_pictrix_destruere(f->sp);
    }
    si (f->pictrix)
    {
        (vacuum)pictrix_destruere(f->pictrix);
    }
    si (f->fenestra)
    {
        fenestra_destruere(f->fenestra);
    }
    memset(f, ZEPHYRUM, magnitudo(*f));
}

b32
saltator_fenestra_curare (
    SaltatorFenestra* f)
{
    Eventus e;
        b32 manet = VERUM;

    fenestra_perscrutari_eventus(f->fenestra);
    dum (fenestra_obtinere_eventus(f->fenestra, &e))
    {
        commutatio (e.genus)
        {
            casus EVENTUS_CLAUDERE:
                manet = FALSUM;
                frange;
            casus EVENTUS_DEFOCUS:
                _omnia_liberare(f);
                f->focus_amissus  = VERUM;
                f->in_fronte      = FALSUM;
                frange;
            casus EVENTUS_FOCUS:
                f->in_fronte = VERUM;
                frange;
            casus EVENTUS_CLAVIS_DEPRESSUS:
            casus EVENTUS_CLAVIS_LIBERATUS:
                si (f->initus)
                {
                    _clavem_accipere(f, &e);
                }
                frange;
            ordinarius:
                frange;
        }
    }
    _moderamen_curare(f);
    redde manet && !fenestra_debet_claudere(f->fenestra);
}

interior ModeramenIntentum
_baculus (
    constans SaltatorFenestra* f)
{
    ModeramenIntentum nullum;

    si (f->initus && f->in_fronte)
    {
        redde moderamen_lusor_intentum(&f->lusor);
    }
    memset(&nullum, ZEPHYRUM, magnitudo(nullum));
    redde nullum;
}

b32
saltator_fenestra_tenet (
    constans SaltatorFenestra* f,
                SaltatorActio  actio)
{
    i32 k;

    per (k = ZEPHYRUM; k < LIGAMINUM; k++)
    {
        si (f->tentae[k] && LIGAMINA[k].actio == actio)
        {
            redde VERUM;
        }
    }
    /* baculus deorsum: plus quam oblique, ne currens descendat */
    redde actio == SALTATOR_ACTIO_DEORSUM
        && _baculus(f).sursum < -0.75f;
}

b32
saltator_fenestra_ictum (
    SaltatorFenestra* f,
       SaltatorActio  actio)
{
    b32 fuit = f->ictus[actio];

    f->ictus[actio] = FALSUM;
    redde fuit;
}

f32
saltator_fenestra_directio (
    constans SaltatorFenestra* f)
{
    b32 dextra   = saltator_fenestra_tenet(f,
        SALTATOR_ACTIO_DEXTRORSUM);
    b32 sinistra = saltator_fenestra_tenet(f,
        SALTATOR_ACTIO_SINISTRORSUM);

    si (dextra != sinistra)
    {
        redde dextra ? 1.0f : -1.0f;
    }
    redde dextra ? 0.0f : _baculus(f).dextrorsum;
}
