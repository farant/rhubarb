/* probatio_conclave_lumen.c - lux conclavis (conclave_lumen.h): status
 * operum, viae duae, claritas, ianua mota. Numeri lucis ipsius in
 * probatio_lux_resultans; hic quid quando valeat */
#include "latina.h"
#include "conclave.h"
#include "conclave_lumen.h"
#include "conclave_visus.h"
#include "credo.h"
#include "fenestra.h"
#include "pictrix.h"
#include "statua_structor.h"
#include <string.h>

nomen structura {
      Fenestra* fenestra;
       Pictrix* pictrix;
      Conclave  conclave;
  StatuaLocata  locatae[II];     /* solum et parietes; valva */
ConclaveStatus  status;
} Scaena;

interior StatuaLocata
_capsa (
               Piscina* piscina,
    StereometriaVector  locus,
    StereometriaVector  mensura)
{
        StatuaStructor* s = statua_structor_creare(piscina);
                   s32  m = statua_structor_materia(s, 160.0f, 120.0f,
                       80.0f, FALSUM);
    StereometriaMatrix* matrices;
                Statua* statua;
          StatuaLocata  l;

    statua_structor_capsa(s, m, locus, mensura);
    statua    = statua_structor_finire(s);
    matrices  = (StereometriaMatrix*)piscina_allocare_ordinatum(piscina,
        statua->nodorum * magnitudo(StereometriaMatrix), VIII);
    statua_positura(statua, -I, 0.0f, matrices);
    memset(&l, ZEPHYRUM, magnitudo(l));
    l.statua    = statua;
    l.matrices  = matrices;
    l.locatio   = stereometria_identitas();
    redde l;
}

interior b32
_aperire (
    CredoContextus* c,
            Scaena* s,
               i32  amissio)
{
    FenestraConfiguratio configuratio;
         PictrixOptiones optiones;
         ConclavePetitio petitio;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "probatio_conclave_lumen";
    configuratio.latitudo  = 320u;
    configuratio.altitudo  = 200u;
    configuratio.vexilla   = FENESTRA_RETRO;
    optiones.mollis        = VERUM;
    optiones.vigil         = VERUM;
    optiones.sine_mora     = VERUM;
    optiones.amissio_ficta = amissio;
    s->fenestra            = fenestra_creare(c->piscina, &configuratio);
    s->pictrix = s->fenestra ? pictrix_creare(c->piscina, s->fenestra,
        &optiones) : NIHIL;
    si (!s->pictrix)
    {
        redde FALSUM;
    }
    conclave_petitio_ordinaria(&petitio);
    petitio.semen = III;
    CREDO_VERUM(conclave_disponere(&petitio, &s->conclave));
    s->locatae[ZEPHYRUM] = _capsa(c->piscina, stereometria_vector(3.0f,
        -0.5f, -3.0f), stereometria_vector(12.0f, 0.5f, 12.0f));
    s->locatae[I] = _capsa(c->piscina, stereometria_vector(3.0f, 0.0f,
        -3.0f), stereometria_vector(1.0f, 2.0f, 1.0f));
    s->status.obscuritas              = 1.0f;
    s->status.viget                   = VERUM;
    s->status.foris.caelum[ZEPHYRUM]  = 0.4f;
    redde VERUM;
}

interior vacuum
_claudere (
    Scaena* s)
{
    si (s->pictrix)
    {
        character textus[CCLVI];

        CREDO_AEQUALIS_I32(pictrix_monitum_legere(s->pictrix, ZEPHYRUM,
            textus, (i32)magnitudo(textus)), ZEPHYRUM);
        pictrix_destruere(s->pictrix);
    }
    si (s->fenestra)
    {
        fenestra_destruere(s->fenestra);
    }
}

/* quadrum unum; Redde: quod accendere reddidit */
interior b32
_quadrum (
              Scaena* s,
       ConclaveLumen* l,
                 f32  claritas,
    StatuaPictrixLux* lux)
{
    b32 lucet;

    *lux = conclave_lux(&s->conclave, &s->status);
    CREDO_VERUM(pictrix_quadrum_incipere(s->pictrix, ZEPHYRUM));
    lucet = conclave_lumen_accendere(l, &s->conclave, &s->status,
        stereometria_vector(0.0f, 1.0f, 0.0f), claritas, lux);
    (vacuum)pictrix_praesentare(s->pictrix);
    redde lucet;
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
                Scaena  s;
         ConclaveLumen* l;
      StatuaPictrixLux  lux;
      StatuaPictrixLux  clara;
    StereometriaVector  ad = stereometria_vector(0.0f, 1.0f, 0.0f);
                   s32  via;

    si (!_aperire(c, &s, ZEPHYRUM))
    {
        CREDO_NIHIL(conclave_lumen_creare(c->piscina, NIHIL, NIHIL));
        _claudere(&s);
        redde;
    }
    l = conclave_lumen_creare(c->piscina, s.pictrix, NIHIL);
    CREDO_NON_NIHIL(l);

    CREDO_GRADUS("sine petitione: nulla lux reflexa, umbrae tamen");
    CREDO_VERUM(conclave_lumen_curare(l));
    CREDO_AEQUALIS_S32(conclave_lumen_via(l), CONCLAVE_LUMEN_NULLUM);
    CREDO_FALSUM(_quadrum(&s, l, 0.25f, &lux));
    CREDO_VERUM(lux.foci_numerus > ZEPHYRUM);
    CREDO_VERUM(lux.foci[ZEPHYRUM].semidiametrum > 0.0f);

    per (via = CONCLAVE_LUMEN_CASCADAE; via <= CONCLAVE_LUMEN_MEMORIA;
         via++)
    {
        CREDO_GRADUS("via utraque lucet et claritas lucem addit");
        CREDO_VERUM(conclave_lumen_petere(l, &s.conclave, s.locatae, I,
            ad, via));
        CREDO_VERUM(conclave_lumen_curare(l));
        CREDO_AEQUALIS_S32(conclave_lumen_via(l), via);
        CREDO_VERUM(_quadrum(&s, l, 0.0f, &lux));
        CREDO_VERUM(_quadrum(&s, l, 1.0f, &clara));
        CREDO_VERUM(lux.resultus.ansa != ZEPHYRUM);
        CREDO_VERUM(lux.resultus_vis < clara.resultus_vis);
        CREDO_VERUM(lux.caelum[ZEPHYRUM] < clara.caelum[ZEPHYRUM]);

        CREDO_GRADUS("ianua mota: lux adest, via manet");
        CREDO_VERUM(conclave_lumen_petere(l, &s.conclave, s.locatae, II,
            ad, via));
        CREDO_VERUM(conclave_lumen_curare(l));
        CREDO_AEQUALIS_S32(conclave_lumen_via(l), via);
        CREDO_VERUM(_quadrum(&s, l, 0.25f, &lux));
    }

    CREDO_GRADUS("solutum: tenebrae priores, iterum peti potest");
    CREDO_VERUM(conclave_lumen_solvere(l));
    CREDO_AEQUALIS_S32(conclave_lumen_via(l), CONCLAVE_LUMEN_NULLUM);
    CREDO_FALSUM(_quadrum(&s, l, 0.25f, &lux));
    CREDO_VERUM(conclave_lumen_petere(l, &s.conclave, s.locatae, I, ad,
        CONCLAVE_LUMEN_CASCADAE));
    CREDO_VERUM(conclave_lumen_curare(l));
    CREDO_VERUM(_quadrum(&s, l, 0.25f, &lux));

    conclave_lumen_destruere(l);
    _claudere(&s);
}

/* machina graphica amissa et refecta: lux iterum petita adest */
interior vacuum
_sectio_amissa (
    CredoContextus* c)
{
              Scaena  s;
       ConclaveLumen* l;
    StatuaPictrixLux  lux;
  StereometriaVector  ad = stereometria_vector(0.0f, 1.0f, 0.0f);
                 i32  errores;

    si (!_aperire(c, &s, I))
    {
        _claudere(&s);
        CREDO_GRADUS("pictrix deest: sectio omissa");
        redde;
    }
    l = conclave_lumen_creare(c->piscina, s.pictrix, NIHIL);
    CREDO_NECESSE(l != NIHIL);
    CREDO_VERUM(conclave_lumen_petere(l, &s.conclave, s.locatae, I, ad,
        CONCLAVE_LUMEN_CASCADAE));
    CREDO_VERUM(conclave_lumen_curare(l));
    (vacuum)_quadrum(&s, l, 0.25f, &lux);
    CREDO_VERUM(pictrix_amissa(s.pictrix) != PICTRIX_AMISSIO_NULLA);
    CREDO_VERUM(pictrix_restituere(s.pictrix));
    errores = pictrix_errores(s.pictrix);
    conclave_lumen_oblivisci(l);
    CREDO_AEQUALIS_S32(conclave_lumen_via(l), CONCLAVE_LUMEN_NULLUM);
    CREDO_FALSUM(_quadrum(&s, l, 0.25f, &lux));
    CREDO_VERUM(conclave_lumen_petere(l, &s.conclave, s.locatae, I, ad,
        CONCLAVE_LUMEN_CASCADAE));
    CREDO_VERUM(conclave_lumen_curare(l));
    CREDO_VERUM(_quadrum(&s, l, 0.25f, &lux));
    CREDO_VERUM(lux.resultus.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), errores);
    conclave_lumen_destruere(l);
    _claudere(&s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "amissa", _sectio_amissa, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("conclave_lumen", SECTIONES);
}
