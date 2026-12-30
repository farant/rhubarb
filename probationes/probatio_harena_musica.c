/* probatio_harena_musica.c - quod carmen locus velit; carmina omnia in
 * libro adsunt et iterari possunt */
#include "latina.h"
#include "carmen.h"
#include "credo.h"
#include "gigas_mores.h"
#include "harena_descensus.h"
#include "harena_circus.h"
#include "harena_hypogeum.h"
#include "harena_vorago.h"
#include "harena_musica.h"
#include "pugna_mores.h"
#include <string.h>

nomen structura {
         HarenaDescensus d;
                   Pugna p;
              PugnaMores pugnae;
           HypogeumMores incolarum;
              GigasMores gigantis;
              GigasMores truces;
    HarenaDescensusMores mores;
} Ludus;

hic_manens Ludus _ludus;               /* magnus: non in acervo */

interior vacuum
_ludum_vacare (
    CredoContextus* c)
{
    (vacuum)c;
    memset(&_ludus, ZEPHYRUM, magnitudo(_ludus));
}

interior Ludus*
_ludum_parare (
    CredoContextus* c,
               s32  profunditas)
{
             Ludus* l = &_ludus;
    HarenaViaticum  viaticum;

    memset(l, ZEPHYRUM, magnitudo(*l));
    memset(&viaticum, ZEPHYRUM, magnitudo(viaticum));
    l->pugnae                = pugna_mores_ordinarii();
    l->incolarum             = hypogeum_mores_ordinarii();
    l->gigantis              = gigas_mores_ordinarii();
    l->truces                = trux_mores_ordinarii();
    l->mores.pugnae          = &l->pugnae;
    l->mores.incolarum       = &l->incolarum;
    l->mores.gigantis        = &l->gigantis;
    l->mores.truces          = &l->truces;
    viaticum.profunditas     = profunditas;
    viaticum.athletarum      = I;
    viaticum.vita[ZEPHYRUM]  = IV;
    CREDO_NECESSE(harena_descensus_creare(&l->d, c->piscina));
    CREDO_NECESSE(harena_descensus_ex_viatico(&l->d, &l->p, &l->mores,
        I, &viaticum));
    redde l;
}

interior vacuum
_gradus (
    Ludus* l)
{
    PugnaVoluntas voluntates[PUGNA_ATHLETAE];

    memset(voluntates, ZEPHYRUM, magnitudo(voluntates));
    (vacuum)harena_descensus_gradi(&l->d, &l->p, &l->mores, voluntates,
        10.0f);
}

/* carmen in libro est, longum satis, et ad initium mensurae finitur:
 * iterans non claudicat */
interior vacuum
_in_libro (
       CredoContextus* c,
     constans Carmina* liber,
  constans character* titulus)
{
    constans Carmen* carmen;
                i32  k;

    CREDO_NECESSE(titulus != NIHIL);
    carmen = carmina_invenire(liber, chorda_ex_literis(titulus,
        c->piscina));
    CREDO_NECESSE(carmen != NIHIL);
    CREDO_VERUM(carmen->pulsus >= C * CANTUS_PULSUS_QUARTAE);
    per (k = II; carmen_pulsus_mensurae(carmen, k) < carmen->pulsus;
        k++)
    {
    }
    CREDO_VERUM(carmen_pulsus_mensurae(carmen, k) == carmen->pulsus);
}

/* solum primum cuiusque thematis */
hic_manens constans structura {
                    s32  profunditas;
     constans character* titulus;
} THEMATA[HARENA_HYPOGEUM_THEMATA] = {
    { I, "cella" }, { II, "cisterna" }, { IV, "caverna" }
};

interior vacuum
_sectio_sola (
    CredoContextus* c)
{
           Carmina  liber;
    CarminisVitium  vitium;
             Ludus* l;
               i32  k;

    CREDO_NECESSE(carmina_ordinaria(c->piscina, &liber, &vitium));
    CREDO_GRADUS("solum quodque hypogei carmen suum habet");
    per (k = ZEPHYRUM; k < HARENA_HYPOGEUM_THEMATA; k++)
    {
        l = _ludum_parare(c, THEMATA[k].profunditas);
        CREDO_AEQUALIS_I32(harena_hypogeum_pallium(&l->d.hypogeum)
            % HARENA_HYPOGEUM_THEMATA, k);
        _in_libro(c, &liber, harena_musica_carmen(&l->d));
        CREDO_VERUM(strcmp(harena_musica_carmen(&l->d),
            THEMATA[k].titulus) == ZEPHYRUM);
        CREDO_VERUM(harena_musica_transitus(&l->d)
            == HARENA_MUSICAE_TRANSITUS);
    }

    CREDO_GRADUS("bellum suum, carrus fodinam");
    l->d.in_bello = VERUM;
    _in_libro(c, &liber, harena_musica_carmen(&l->d));
    l->d.in_bello = FALSUM;
    l->d.in_carro = VERUM;
    CREDO_VERUM(strcmp(harena_musica_carmen(&l->d), "fodina")
        == ZEPHYRUM);
}

/* carmen locum totum tenet, aut partem eius */
interior vacuum
_sectio_alia (
    CredoContextus* c)
{
           Carmina  liber;
    CarminisVitium  vitium;
             Ludus* l;

    CREDO_NECESSE(carmina_ordinaria(c->piscina, &liber, &vitium));
    l = _ludum_parare(c, I);

    CREDO_GRADUS("solum a latere");
    l->d.in_saltu = VERUM;
    _in_libro(c, &liber, harena_musica_carmen(&l->d));
    CREDO_VERUM(strcmp(harena_musica_carmen(&l->d), "saltus")
        == ZEPHYRUM);
    l->d.in_saltu = FALSUM;

    CREDO_GRADUS("vorago: donec foramen clauditur");
    l->d.in_voragine     = VERUM;
    l->d.vorago->phasis  = HARENA_VORAGO_MENSA;
    _in_libro(c, &liber, harena_musica_carmen(&l->d));
    l->d.vorago->phasis = HARENA_VORAGO_AULA;
    CREDO_VERUM(strcmp(harena_musica_carmen(&l->d), "vorago")
        == ZEPHYRUM);
    CREDO_VERUM(harena_musica_transitus(&l->d)
        == HARENA_MUSICAE_TRANSITUS);
    l->d.vorago->phasis = HARENA_VORAGO_FINIS;
    CREDO_NIHIL(harena_musica_carmen(&l->d));
    CREDO_VERUM(harena_musica_transitus(&l->d)
        == HARENA_MUSICAE_TRANSITUS_VICTIS);
    l->d.in_voragine = FALSUM;

    CREDO_GRADUS("circus: a signo ad metam");
    l->d.in_circo        = VERUM;
    l->d.circus->finis   = ZEPHYRUM;
    l->d.circus->passus  = HARENA_CIRCI_PRAELUDIUM - I;
    CREDO_NIHIL(harena_musica_carmen(&l->d));
    l->d.circus->passus = HARENA_CIRCI_PRAELUDIUM;
    _in_libro(c, &liber, harena_musica_carmen(&l->d));
    CREDO_VERUM(strcmp(harena_musica_carmen(&l->d), "circus")
        == ZEPHYRUM);
    l->d.circus->finis = I;
    CREDO_NIHIL(harena_musica_carmen(&l->d));
    CREDO_VERUM(harena_musica_transitus(&l->d)
        == HARENA_MUSICAE_TRANSITUS_VICTIS);
}

/* solum @profunditas aulam habet: custos eius carmen reddit */
interior constans character*
_custos_agit (
      CredoContextus* c,
    constans Carmina* liber,
                 s32  profunditas)
{
                  Ludus* l;
     constans character* soli;
     constans character* custodis;
                    f32  x;
                    f32  z;
                    i32  k;

    l     = _ludum_parare(c, profunditas);
    soli  = harena_musica_carmen(&l->d);

    CREDO_GRADUS("custos dormit: carmen soli manet");
    per (k = ZEPHYRUM; k < X; k++)
    {
        _gradus(l);
    }
    CREDO_VERUM(l->d.hypogeum.gigantes.numerus > ZEPHYRUM);
    CREDO_VERUM(harena_musica_carmen(&l->d) == soli);

    CREDO_GRADUS("lusor aulam intrat, custos surgit: carmen custodis");
    harena_hypogeum_in_cubiculo(&l->d.hypogeum, &l->p,
        l->d.hypogeum.solum.arena);
    harena_hypogeum_medium(&l->d.hypogeum, l->d.hypogeum.solum.arena,
        &x, &z);
    l->p.athletae[ZEPHYRUM].x = x + 3.0f;
    l->p.athletae[ZEPHYRUM].z = z;
    per (k = ZEPHYRUM; k < DC
        && harena_musica_carmen(&l->d) == soli; k++)
    {
        _gradus(l);
    }
    custodis = harena_musica_carmen(&l->d);
    CREDO_VERUM(custodis != soli);
    _in_libro(c, liber, custodis);

    CREDO_GRADUS("aula sola: idem carmen");
    CREDO_VERUM(harena_musica_aulae(&l->d.hypogeum.gigantes,
        harena_hypogeum_trucum(profunditas) > ZEPHYRUM) == custodis);

    CREDO_GRADUS("custos cadit: carmen soli lente redit");
    l->d.hypogeum.gigas_victus = VERUM;
    CREDO_VERUM(harena_musica_carmen(&l->d) == soli);
    CREDO_VERUM(harena_musica_transitus(&l->d)
        == HARENA_MUSICAE_TRANSITUS_VICTIS);
    redde custodis;
}

interior vacuum
_sectio_custos (
    CredoContextus* c)
{
                Carmina  liber;
         CarminisVitium  vitium;
     constans character* gigas;

    CREDO_NECESSE(carmina_ordinaria(c->piscina, &liber, &vitium));
    gigas = _custos_agit(c, &liber, III);
    CREDO_VERUM(_custos_agit(c, &liber, VI) != gigas);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "sola", _sectio_sola, _ludum_vacare, NIHIL, NIHIL, NIHIL },
    { "alia", _sectio_alia, _ludum_vacare, NIHIL, NIHIL, NIHIL },
    { "custos", _sectio_custos, _ludum_vacare, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_musica", SECTIONES);
}
