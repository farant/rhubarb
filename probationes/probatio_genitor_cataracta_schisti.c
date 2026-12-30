/* probatio_genitor_cataracta_schisti.c - rivus per gradus cadens: petra
 * sicca eadem, aqua de summo ad humum */

#include "latina.h"
#include "credo.h"
#include "piscina.h"
#include "genitor_cataracta_schisti.h"
#include "genitores.h"
#include "genitores_ordinarii.h"
#include "schistus.h"
#include <string.h>

interior Piscina*
_piscina (vacuum)
{
    redde piscina_generare_dynamicum("probatio_cataracta_schisti",
        (memoriae_index)XVI * MXXIV * MXXIV);
}

interior vacuum
_ponere (
        GenitorPetitio* p,
    constans character* titulus,
                   f32  valor)
{
    s32 k = genitor_parametrum_invenire(genitor_cataracta_schisti(),
        titulus);

    CREDO_NECESSE (k >= ZEPHYRUM);
    CREDO_VERUM (genitor_valorem_ponere(genitor_cataracta_schisti(), p,
        k,
        valor));
}

/* gradus duo, craticula crassa; directio 270: cursus versus +z */
interior vacuum
_parvum_petere (
    GenitorPetitio* p)
{
    genitor_petitio_ordinaria(genitor_cataracta_schisti(), p);
    _ponere(p, "gradus", 2.0f);
    _ponere(p, "altitudo", 16.0f);
    _ponere(p, "latitudo", 12.0f);
    _ponere(p, "cella", 1.0f);
    _ponere(p, "inclinatio", 10.0f);
    _ponere(p, "directio", 270.0f);
}

interior Statua*
_gignere (
    constans GenitorPetitio* p,
                    Piscina* piscina)
{
    Statua* s = genitor_gignere(genitor_cataracta_schisti(), p,
        piscina);

    CREDO_NECESSE (s != NIHIL);
    redde s;
}

interior vacuum
_sectio_index (
    CredoContextus* c)
{
    Genitores index;

    (vacuum)c;
    genitores_initiare(&index);
    CREDO_VERUM (genitores_ordinarios_addere(&index));
    CREDO_VERUM (genitores_invenire(&index, "cataracta_schisti")
        == genitor_cataracta_schisti());
}

interior vacuum
_sectio_aqua (
    CredoContextus* c)
{
    GenitorPetitio  p;
            Statua* sicca;
            Statua* madida;
               f32  summa   = 0.0f;
               f32  infima  = 1000.0f;
               f32  retro   = 0.0f;
               f32  ante    = 0.0f;
               i32  k;
           Piscina* piscina  = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _parvum_petere(&p);
    madida = _gignere(&p, piscina);
    _ponere(&p, "aqua", 0.0f);
    sicca = _gignere(&p, piscina);
    /* aqua petram non mutat: post eam additur */
    CREDO_NECESSE (madida->verticum > sicca->verticum);
    CREDO_VERUM (memcmp(sicca->positiones, madida->positiones,
        (memoriae_index)sicca->verticum * III * magnitudo(f32))
        == ZEPHYRUM);
    per (k = sicca->verticum; k < madida->verticum; k++)
    {
        constans f32* v = madida->positiones + k * III;

        summa   = v[I] > summa ? v[I] : summa;
        infima  = v[I] < infima ? v[I] : infima;
        si (v[II] < -4.0f && v[I] > retro)
        {
            retro = v[I];
        }
        si (v[II] > 6.0f && v[I] > ante)
        {
            ante = v[I];
        }
    }
    /* a labro summo (VIII unitates) ad stagnum pedis */
    CREDO_VERUM (summa > 5.0f && summa < 12.0f);
    CREDO_VERUM (infima > 0.0f && infima < 0.5f);
    CREDO_VERUM (retro > ante + 2.0f);
    piscina_destruere(piscina);
}

interior vacuum
_sectio_constans (
    CredoContextus* c)
{
    GenitorPetitio  p;
            Statua* s;
            Statua* t;
           Piscina* piscina = _piscina();

    (vacuum)c;
    CREDO_NECESSE (piscina != NIHIL);
    _parvum_petere(&p);
    s = _gignere(&p, piscina);
    t = _gignere(&p, piscina);
    CREDO_VERUM (s->verticum == t->verticum
        && memcmp(s->positiones, t->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    /* inclinatio extra fines ad proximum redit */
    _ponere(&p, "inclinatio", 60.0f);
    s = _gignere(&p, piscina);
    _ponere(&p, "inclinatio", 25.0f);
    t = _gignere(&p, piscina);
    CREDO_VERUM (s->verticum == t->verticum
        && memcmp(s->positiones, t->positiones,
            (memoriae_index)s->verticum * III * magnitudo(f32))
            == ZEPHYRUM);
    piscina_destruere(piscina);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "index", _sectio_index, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aqua", _sectio_aqua, NIHIL, NIHIL, NIHIL, NIHIL },
    { "constans", _sectio_constans, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("genitor_cataracta_schisti", SECTIONES);
}
