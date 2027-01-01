/* probatio_ornatus_lusoris.c - vulpes alba ex binario: cucullus medio
 * motu mutatur, ambulanti statim; sponte numquam */

#include "credo.h"
#include "heros.h"
#include "heros_plagula.h"
#include "ornatus_lusoris.h"
#include "otium_lusoris.h"
#include "personae_ludi.h"
#include "statua.h"
#include "statua_glb.h"
#include <math.h>
#include <string.h>

#define PASSUS  XVI      /* ms */

nomen structura {
              Statua* figura;
  StereometriaMatrix* quies;
        OtiumLusoris* otium;
      OrnatusLusoris  ornatus;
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
    (vacuum)ornatus_lusoris_aptare(&ludus.ornatus, ludus.otium, &l);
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

interior vacuum
_sectio_habet (
    CredoContextus* ctx)
{
    (vacuum)ctx;
    CREDO_NON_NIHIL(ludus.figura);
    CREDO_VERUM(ornatus_lusoris_habet(ludus.figura));
    CREDO_GRADUS("suricata cucullum alterum non habet: nihil mutatur");
    CREDO_FALSUM(ornatus_lusoris_habet(_figuram("meerkat")));
    CREDO_FALSUM(ornatus_lusoris_habet(NIHIL));
    CREDO_FALSUM(ornatus_lusoris_mutare(&ludus.ornatus, ludus.otium,
        _figuram("meerkat"), VERUM));
}

interior vacuum
_sectio_motus (
    CredoContextus* ctx)
{
    i32 sursum;
    i32 k;

    (vacuum)ctx;
    ornatus_lusoris_ponere(&ludus.ornatus, FALSUM);
    CREDO_AEQUALIS_I32(_quadrum(VERUM), ZEPHYRUM);
    per (sursum = I; sursum < II; sursum--)
    {
        i32 mutatum = ZEPHYRUM;
        i32 confusa = ZEPHYRUM;

        CREDO_VERUM(ornatus_lusoris_mutare(&ludus.ornatus, ludus.otium,
            ludus.figura, VERUM));
        CREDO_AEQUALIS_I32((i32)ludus.ornatus.sursum, sursum);
        CREDO_GRADUS("dum mutatur, iussum alterum tacet");
        CREDO_FALSUM(ornatus_lusoris_mutare(&ludus.ornatus, ludus.otium,
            ludus.figura, VERUM));
        per (k = I; k <= CXX; k++)
        {
            i32 r = _quadrum(VERUM);

            confusa += r == II ? I : ZEPHYRUM;
            mutatum = !mutatum && r == sursum ? k : mutatum;
        }
        CREDO_GRADUS("medio motu, post tres quartas secundae");
        CREDO_VERUM(mutatum * PASSUS >= 740 && mutatum * PASSUS <= 780);
        CREDO_AEQUALIS_I32(confusa, ZEPHYRUM);
        CREDO_MINOR_S32(otium_lusoris_cyclus(ludus.otium), ZEPHYRUM);
        si (!sursum)
        {
            frange;
        }
    }
}

interior vacuum
_sectio_statim (
    CredoContextus* ctx)
{
    i32 k;

    (vacuum)ctx;
    ornatus_lusoris_ponere(&ludus.ornatus, FALSUM);
    (vacuum)_quadrum(FALSUM);
    CREDO_GRADUS("ambulans: statim, sine motu");
    CREDO_VERUM(ornatus_lusoris_mutare(&ludus.ornatus, ludus.otium,
        ludus.figura, FALSUM));
    CREDO_AEQUALIS_I32(_quadrum(FALSUM), I);
    CREDO_GRADUS("motu incepto ambulat: mutatio tamen perficitur");
    CREDO_VERUM(ornatus_lusoris_mutare(&ludus.ornatus, ludus.otium,
        ludus.figura, VERUM));
    CREDO_AEQUALIS_I32(_quadrum(VERUM), I);
    per (k = ZEPHYRUM; k < XX; k++)
    {
        (vacuum)_quadrum(FALSUM);
    }
    CREDO_AEQUALIS_I32(_quadrum(FALSUM), ZEPHYRUM);
    CREDO_GRADUS("servatum: sine motu");
    ornatus_lusoris_ponere(&ludus.ornatus, VERUM);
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
    ornatus_lusoris_ponere(&ludus.ornatus, FALSUM);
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
        "probatio_ornatus_lusoris", I << XXII);
    ludus.figura  = _figuram("arctic_fox");
    ludus.quies   = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina_suitae, (memoriae_index)HEROIS_ARTICULI
            * magnitudo(StereometriaMatrix), VIII);
    ludus.otium  = otium_lusoris_creare(piscina_suitae);
    exitus       = credo_suitam_currere("ornatus_lusoris", SECTIONES);
    otium_lusoris_destruere(ludus.otium);
    piscina_destruere(piscina_suitae);
    redde exitus;
}
