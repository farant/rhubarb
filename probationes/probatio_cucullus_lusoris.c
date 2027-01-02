/* probatio_cucullus_lusoris.c - vulpes alba ex binario: cucullus medio
 * motu mutatur, ambulanti statim; sponte numquam */

#include "credo.h"
#include "cucullus_lusoris.h"
#include "heros.h"
#include "heros_plagula.h"
#include "otium_lusoris.h"
#include "personae_ludi.h"
#include "statua.h"
#include "statua_glb.h"
#include "statua_mensura.h"
#include <math.h>
#include <string.h>

#define PASSUS  XVI      /* ms */

nomen structura {
              Statua* figura;
  StereometriaMatrix* quies;
        OtiumLusoris* otium;
      CucullusLusoris  cucullus;
                 b32  sursum;      /* quod lusor elegit */
                 b32  modo;        /* elegit, motus nondum coeptus */
                 s64  ms;
} Ludus;

hic_manens Piscina* piscina_suitae;
hic_manens Ludus ludus;

interior Statua*
_figuram (
    constans character* titulus)
{
    constans PersonaLudi* p = persona_ludi(personam_ludi_invenire(
        titulus));

    redde p ? statua_glb_legere(heros_plagula(p->via, piscina_suitae),
        piscina_suitae).statua : NIHIL;
}

/* quanta pars nodi pingatur: longitudo columnae primae */
interior f32
_mensura (
    constans StereometriaMatrix* m)
{
    redde (f32)sqrt((f64)(m->e[ZEPHYRUM] * m->e[ZEPHYRUM]
        + m->e[I] * m->e[I] + m->e[II] * m->e[II]));
}

/* quadrum unum. Redde: I sursum, ZEPHYRUM deiectus, II: confusus */
interior i32
_quadrum (
    b32 vacat)
{
    StatuaLocata l;
             f32 deiectus;
             f32 sursum;
             f32 auris;

    ludus.ms += PASSUS;
    statua_positura(ludus.figura, statua_cyclum_invenire(ludus.figura,
        "idle", NIHIL), (f32)ludus.ms / 1000.0f, ludus.quies);
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = ludus.figura;
    l.matrices  = ludus.quies;
    (vacuum)otium_lusoris_aptare(ludus.otium, ludus.ms, vacat, &l);
    (vacuum)cucullus_lusoris_aptare(&ludus.cucullus, ludus.otium,
        ludus.sursum, ludus.modo && vacat, &l);
    ludus.modo = FALSUM;
    deiectus  = _mensura(&l.matrices[HEROIS_CUCULLUS]);
    sursum    = _mensura(&l.matrices[HEROIS_PILLEUS]);
    auris     = _mensura(&l.matrices[HEROIS_AURIS_SINISTRA]);
    si (deiectus > 0.9f && auris > 0.9f && sursum < 0.01f)
    {
        redde ZEPHYRUM;
    }
    redde deiectus < 0.01f && auris < 0.01f && sursum > 0.9f
        && sursum < 1.1f ? I : II;
}

/* ut servatum lectum: statim */
interior vacuum
_ponere (
    b32 sursum)
{
    ludus.sursum  = sursum;
    ludus.modo    = FALSUM;
    (vacuum)_quadrum(FALSUM);
}

interior vacuum
_eligere (
    b32 sursum)
{
    ludus.sursum  = sursum;
    ludus.modo    = VERUM;
}

interior vacuum
_sectio_habet (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    CREDO_NON_NIHIL(ludus.figura);
    CREDO_VERUM(heros_cucullum_habet(ludus.figura));
    CREDO_GRADUS("suricata cucullum alterum non habet");
    CREDO_FALSUM(heros_cucullum_habet(_figuram("meerkat")));
    CREDO_FALSUM(heros_cucullum_habet(NIHIL));
}

interior vacuum
_sectio_motus (
    CredoContextus* ctx)
{
    i32 vices;
    i32 k;

    (vacuum)ctx;
    _ponere(FALSUM);
    CREDO_AEQUALIS_I32(_quadrum(VERUM), ZEPHYRUM);
    per (vices = ZEPHYRUM; vices < II; vices++)
    {
        i32 sursum   = vices ? ZEPHYRUM : I;
        i32 mutatum  = ZEPHYRUM;
        i32 confusa  = ZEPHYRUM;

        _eligere((b32)sursum);
        per (k = I; k <= CXX; k++)
        {
            i32 r = _quadrum(VERUM);

            confusa  += r == II ? I : ZEPHYRUM;
            mutatum  = !mutatum && r == sursum ? k : mutatum;
        }
        CREDO_GRADUS("medio motu, post tres quartas secundae");
        CREDO_VERUM(mutatum * PASSUS >= 740 && mutatum * PASSUS <= 780);
        CREDO_AEQUALIS_I32(confusa, ZEPHYRUM);
        CREDO_MINOR_S32(otium_lusoris_cyclus(ludus.otium), ZEPHYRUM);
    }
    CREDO_GRADUS("bis celeriter: cucullus ubi erat manet");
    _eligere(VERUM);
    (vacuum)_quadrum(VERUM);
    _eligere(FALSUM);
    per (k = ZEPHYRUM; k < CXX; k++)
    {
        CREDO_AEQUALIS_I32(_quadrum(VERUM), ZEPHYRUM);
    }
}

interior vacuum
_sectio_statim (
    CredoContextus* ctx)
{
    i32 k;

    (vacuum)ctx;
    _ponere(FALSUM);
    CREDO_GRADUS("ambulans: statim, sine motu");
    _eligere(VERUM);
    CREDO_AEQUALIS_I32(_quadrum(FALSUM), I);
    CREDO_GRADUS("motu incepto ambulat: mutatio tamen perficitur");
    _eligere(FALSUM);
    CREDO_AEQUALIS_I32(_quadrum(VERUM), I);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)_quadrum(FALSUM);
    }
    CREDO_AEQUALIS_I32(_quadrum(FALSUM), ZEPHYRUM);
    CREDO_GRADUS("servatum lectum dum stat: sine motu");
    ludus.sursum = VERUM;
    CREDO_AEQUALIS_I32(_quadrum(VERUM), I);
}

/* decem minutae: otia veniunt, motus cuculli numquam */
interior vacuum
_sectio_sponte (
    CredoContextus* ctx)
{
    i32 otia     = ZEPHYRUM;
    i32 cuculli  = ZEPHYRUM;
    i32 k;

    (vacuum)ctx;
    _ponere(FALSUM);
    per (k = ZEPHYRUM; k < 37500; k++)
    {
        s32 c;

        (vacuum)_quadrum(VERUM);
        c = otium_lusoris_cyclus(ludus.otium);
        si (c >= ZEPHYRUM)
        {
            otia++;
            cuculli += chorda_continet(ludus.figura->cycli[c].titulus,
                chorda_ex_literis("iussu", piscina_suitae))
                    ? I : ZEPHYRUM;
        }
    }
    CREDO_VERUM(otia > ZEPHYRUM);
    CREDO_AEQUALIS_I32(cuculli, ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "habet", _sectio_habet, NIHIL, NIHIL, NIHIL, NIHIL },
    { "motus", _sectio_motus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "statim", _sectio_statim, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sponte", _sectio_sponte, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

integer
principale (vacuum)
{
    s32 exitus;

    piscina_suitae = piscina_generare_dynamicum(
        "probatio_cucullus_lusoris", I << XXII);
    ludus.figura  = _figuram("arctic-fox");
    ludus.quies   = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina_suitae, (memoriae_index)HEROIS_ARTICULI
            * magnitudo(StereometriaMatrix), VIII);
    ludus.otium  = otium_lusoris_creare(piscina_suitae);
    exitus       = credo_suitam_currere("cucullus_lusoris", SECTIONES);
    otium_lusoris_destruere(ludus.otium);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
