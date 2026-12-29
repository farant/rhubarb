/* probatio_harena_scriptura.c - quae supra picturam scribuntur: corda,
 * charta, monita, vita gigantis, tenebrae, sine fenestra */

#include "latina.h"
#include "credo.h"
#include "delineare_mandata.h"
#include "gigas_mores.h"
#include "harena_hypogeum.h"
#include "harena_saltus.h"
#include "harena_scriptura.h"
#include "piscina.h"
#include "pugna_mores.h"
#include "tabula_pixelorum.h"
#include <string.h>

hic_manens Piscina* _piscina;

nomen structura {
     HarenaHypogeum h;
              Pugna p;
         PugnaMores m;
      HypogeumMores incolarum;
         GigasMores gigantis;
    HarenaScriptura s;
} Ludus;

interior vacuum
_incipere (
      Ludus* l,
    Piscina* piscina)
{
    memset(l, ZEPHYRUM, magnitudo(*l));
    l->m          = pugna_mores_ordinarii();
    l->incolarum  = hypogeum_mores_ordinarii();
    l->gigantis   = gigas_mores_ordinarii();
    CREDO_VERUM(harena_hypogeum_incipere(&l->h, &l->p, &l->m,
        &l->incolarum, I, I));
    l->s.piscina  = piscina;
    l->s.tabula   = tabula_pixelorum_creare_nuda(piscina,
        HARENA_SCRIPTURAE_LATITUDO, HARENA_SCRIPTURAE_ALTITUDO);
    CREDO_NON_NIHIL(l->s.tabula);
    tabula_pixelorum_vacare(l->s.tabula, ZEPHYRUM);
}

/* pixela tincta in lineis  .. @ad exclusive */
interior i32
_tincta (
    constans Ludus* l,
               i32  ab,
               i32  ad)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ab * HARENA_SCRIPTURAE_LATITUDO;
        k < ad * HARENA_SCRIPTURAE_LATITUDO; k++)
    {
        numerus += l->s.tabula->pixela[k] != ZEPHYRUM;
    }
    redde numerus;
}

interior vacuum
_sectio_corda (
    CredoContextus* c)
{
    Ludus l;
      i32 plena;

    (vacuum)c;
    _incipere(&l, _piscina);
    harena_scriptura_vita(&l.s, ZEPHYRUM, III, V, VI);
    plena = _tincta(&l, ZEPHYRUM, XX);
    CREDO_MAIOR_I32(plena, ZEPHYRUM);
    CREDO_AEQUALIS_I32(_tincta(&l, XX, HARENA_SCRIPTURAE_ALTITUDO),
        ZEPHYRUM);
    /* cor vivum et cor amissum colore differunt, forma non */
    CREDO_INAEQUALITAS_I32(l.s.tabula->pixela[VI
        * HARENA_SCRIPTURAE_LATITUDO + VII],
        l.s.tabula->pixela[VI * HARENA_SCRIPTURAE_LATITUDO + VII
        + XXXVI]);
    /* vita supra plenam: cor additur */
    tabula_pixelorum_vacare(l.s.tabula, ZEPHYRUM);
    harena_scriptura_vita(&l.s, ZEPHYRUM, VI, V, VI);
    CREDO_MAIOR_I32(_tincta(&l, ZEPHYRUM, XX), plena);
}

interior vacuum
_sectio_hypogeum (
    CredoContextus* c)
{
    Ludus l;
      i32 parva;

    (vacuum)c;
    _incipere(&l, _piscina);
    harena_scriptura_hypogeum(&l.s, &l.h, &l.p, &l.gigantis,
        NIHIL, NIHIL);
    parva = _tincta(&l, 140u, HARENA_SCRIPTURAE_ALTITUDO);
    CREDO_MAIOR_I32(_tincta(&l, ZEPHYRUM, XX), ZEPHYRUM);
    CREDO_MAIOR_I32(parva, ZEPHYRUM);
    /* cubiculum visum chartam auget */
    memset(l.h.visa, VERUM, magnitudo(l.h.visa));
    tabula_pixelorum_vacare(l.s.tabula, ZEPHYRUM);
    harena_scriptura_hypogeum(&l.s, &l.h, &l.p, &l.gigantis,
        NIHIL, NIHIL);
    CREDO_MAIOR_I32(_tincta(&l, 140u, HARENA_SCRIPTURAE_ALTITUDO),
        parva);
    /* monitum; sub tabella nec monitum nec charta */
    l.h.obstat = VERUM;
    tabula_pixelorum_vacare(l.s.tabula, ZEPHYRUM);
    harena_scriptura_hypogeum(&l.s, &l.h, &l.p, &l.gigantis,
        NIHIL, NIHIL);
    CREDO_MAIOR_I32(_tincta(&l, L, LX), ZEPHYRUM);
    l.s.tacet = VERUM;
    tabula_pixelorum_vacare(l.s.tabula, ZEPHYRUM);
    harena_scriptura_hypogeum(&l.s, &l.h, &l.p, &l.gigantis,
        NIHIL, NIHIL);
    CREDO_AEQUALIS_I32(_tincta(&l, L, HARENA_SCRIPTURAE_ALTITUDO),
        ZEPHYRUM);
}

interior vacuum
_sectio_gigantem (
    CredoContextus* c)
{
    Ludus l;
    Gigas g;

    (vacuum)c;
    _incipere(&l, _piscina);
    memset(&g, ZEPHYRUM, magnitudo(g));
    g.adest       = VERUM;
    g.vita_summa  = C;
    g.vita        = XL;
    g.actus       = GIGAS_DORMIT;
    harena_scriptura_gigas(&l.s, &g, &l.p, &l.gigantis);
    CREDO_AEQUALIS_I32(_tincta(&l, ZEPHYRUM,
        HARENA_SCRIPTURAE_ALTITUDO), ZEPHYRUM);
    /* cum evigilat, inde sequitur */
    CREDO_AEQUALIS_S32(l.s.vitae_visae[ZEPHYRUM], (s32)XL);
    l.s.vitae_visae[ZEPHYRUM]  = C;
    g.actus        = GIGAS_AMBULAT;
    l.p.passus     = I;
    harena_scriptura_gigas(&l.s, &g, &l.p, &l.gigantis);
    CREDO_MAIOR_I32(_tincta(&l, CLX, HARENA_SCRIPTURAE_ALTITUDO),
        ZEPHYRUM);
    /* quod amisit lente sequitur, numquam infra veram vitam */
    CREDO_MINOR_S32(l.s.vitae_visae[ZEPHYRUM], (s32)C);
    CREDO_MAIOR_S32(l.s.vitae_visae[ZEPHYRUM], (s32)XL);
    l.s.vitae_visae[ZEPHYRUM] = V;
    harena_scriptura_gigas(&l.s, &g, &l.p, &l.gigantis);
    CREDO_AEQUALIS_S32(l.s.vitae_visae[ZEPHYRUM], (s32)XL);
}

interior vacuum
_sectio_tenebras (
    CredoContextus* c)
{
           Ludus l;
    HarenaSaltus saltus;

    (vacuum)c;
    _incipere(&l, _piscina);
    harena_scriptura_tenebrae(&l.s, ZEPHYRUM);
    CREDO_AEQUALIS_I32(_tincta(&l, ZEPHYRUM,
        HARENA_SCRIPTURAE_ALTITUDO), ZEPHYRUM);
    harena_scriptura_tenebrae(&l.s, CCLV);
    CREDO_AEQUALIS_I32(_tincta(&l, ZEPHYRUM,
        HARENA_SCRIPTURAE_ALTITUDO), HARENA_SCRIPTURAE_LATITUDO
        * HARENA_SCRIPTURAE_ALTITUDO);
    /* adventus: ex tenebris in lucem */
    CREDO_AEQUALIS_I32(harena_scripturae_vis(&l.h, NIHIL, ZEPHYRUM),
        CCLV);
    CREDO_AEQUALIS_I32(harena_scripturae_vis(&l.h, NIHIL, C),
        ZEPHYRUM);
    l.h.transitus = I;
    CREDO_MAIOR_I32(harena_scripturae_vis(&l.h, NIHIL, C), CC);
    /* solum a latere: transitus hypogei exspectantis non spectatur */
    memset(&saltus, ZEPHYRUM, magnitudo(saltus));
    CREDO_AEQUALIS_I32(harena_scripturae_vis(&l.h, &saltus, C),
        ZEPHYRUM);
    saltus.finis = HARENA_SALTUS_FINIS;
    CREDO_MAIOR_I32(harena_scripturae_vis(&l.h, &saltus, C), CC);
}

interior vacuum
_parare (
    CredoContextus* c)
{
    (vacuum)c;
    _piscina = piscina_generare_dynamicum("scriptura", CDXCIX * M);
}

interior vacuum
_purgare (
    CredoContextus* c)
{
    (vacuum)c;
    piscina_destruere(_piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "corda", _sectio_corda, _parare, _purgare, NIHIL, NIHIL },
    { "hypogeum", _sectio_hypogeum, _parare, _purgare, NIHIL, NIHIL },
    { "gigas", _sectio_gigantem, _parare, _purgare, NIHIL, NIHIL },
    { "tenebrae", _sectio_tenebras, _parare, _purgare, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    redde credo_suitam_currere("harena_scriptura", SECTIONES);
}
