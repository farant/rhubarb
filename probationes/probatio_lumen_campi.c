/* probatio_lumen_campi.c - ignes sub caelo (lumen_campi.h): interdiu
 * nihil, ordo focorum fixus, arca cum persona migrat sine saltu, statua
 * quae moritur exspectatur. Numeri lucis ipsius in
 * probatio_lux_resultans */
#include "latina.h"
#include "credo.h"
#include "fenestra.h"
#include "focus_electio.h"
#include "lumen_campi.h"
#include "opifices.h"
#include "pictrix.h"
#include "statua_structor.h"
#include <stdio.h>
#include <string.h>

#define PASSUS  (1.0 / 60.0)

nomen structura {
        Fenestra* fenestra;
         Pictrix* pictrix;
        Opifices* opifices;
      LumenCampi* campi;
    StatuaLocata  solum;
     LumenSeries  series;
             f64  tempus;
} Scaena;

interior StatuaLocata
_solum (
    Piscina* piscina)
{
        StatuaStructor* s = statua_structor_creare(piscina);
                   s32  m = statua_structor_materia(s, 160.0f, 120.0f,
                       80.0f, FALSUM);
    StereometriaMatrix* matrices;
                Statua* statua;
          StatuaLocata  l;

    statua_structor_capsa(s, m, stereometria_vector(0.0f, -1.0f, 0.0f),
        stereometria_vector(200.0f, 1.0f, 200.0f));
    statua_structor_capsa(s, m, stereometria_vector(3.0f, 0.0f, 0.0f),
        stereometria_vector(1.0f, 3.0f, 6.0f));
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
               LumenFons fontes[III];
                     i32 k;

    memset(s, ZEPHYRUM, magnitudo(*s));
    memset(&configuratio, ZEPHYRUM, magnitudo(configuratio));
    memset(&optiones, ZEPHYRUM, magnitudo(optiones));
    configuratio.titulus   = "probatio_lumen_campi";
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
    s->opifices        = opifices_creare(I, c->piscina);
    s->campi           = lumen_campi_creare(c->piscina, s->pictrix,
        s->opifices);
    s->solum           = _solum(c->piscina);
    s->series.locatae  = &s->solum;
    s->series.numerus  = I;
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    per (k = ZEPHYRUM; k < III; k++)
    {
        fontes[k].locus[ZEPHYRUM]  = 12.0f * (f32)k;
        fontes[k].locus[I]         = 2.0f;
        fontes[k].lux[ZEPHYRUM]    = 3.0f;
        fontes[k].lux[I]           = 2.0f;
        fontes[k].radius           = 10.0f;
        fontes[k].semidiametrum    = 0.1f;
        fontes[k].genus            = FOCUS_CANDELA;
    }
    /* longissima: 400 a prima */
    fontes[II].locus[ZEPHYRUM] = 400.0f;
    CREDO_NON_NIHIL(s->campi);
    CREDO_AEQUALIS_I32(lumen_campi_fontes_ponere(s->campi, fontes, III),
        III);
    redde s->campi != NIHIL;
}

interior vacuum
_claudere (
    Scaena* s)
{
    lumen_campi_destruere(s->campi);
    opifices_destruere(s->opifices);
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

interior b32
_quadrum (
              Scaena* s,
                 f32  x,
                 f32  nox,
    StatuaPictrixLux* lux)
{
    f32 locus[III];
    b32 lucet;

    locus[ZEPHYRUM]  = x;
    locus[I]         = 1.6f;
    locus[II]        = 0.0f;
    *lux             = statua_pictrix_lux_ordinaria();
    s->tempus        += PASSUS;
    CREDO_VERUM(pictrix_quadrum_incipere(s->pictrix, ZEPHYRUM));
    lucet = lumen_campi_accendere(s->campi, &s->series, I, locus, nox,
        s->tempus, lux);
    (vacuum)pictrix_praesentare(s->pictrix);
    lumen_campi_exspectare(s->campi);
    redde lucet;
}

interior vacuum
_sectio_nox (
    CredoContextus* c)
{
    f32 prior = 2.0f;
    f32 e;

    (vacuum)c;
    CREDO_VERUM(lumen_campi_nox(1.0f) == 0.0f);
    CREDO_VERUM(lumen_campi_nox(-1.0f) == 1.0f);
    CREDO_GRADUS("sole occidente leniter crescit, numquam retro");
    per (e = -0.2f; e < 0.3f; e += 0.01f)
    {
        f32 v = lumen_campi_nox(e);

        CREDO_VERUM(v <= prior);
        CREDO_VERUM(prior > 1.5f || prior - v < 0.1f);
        prior = v;
    }
}

interior vacuum
_sectio_status (
    CredoContextus* c)
{
              Scaena s;
    StatuaPictrixLux lux;
    StatuaPictrixLux ordinaria = statua_pictrix_lux_ordinaria();
                 i32 k;
                 f32 x;

    si (!_aperire(c, &s, ZEPHYRUM))
    {
        _claudere(&s);
        CREDO_GRADUS("pictrix deest: sectio omissa");
        redde;
    }
    CREDO_GRADUS("gradus nullus et dies: lux intacta, nihil struitur");
    CREDO_FALSUM(_quadrum(&s, 0.0f, 1.0f, &lux));
    CREDO_AEQUALIS_I32(memcmp(&lux, &ordinaria, magnitudo(lux)) == 0,
        VERUM);
    lumen_campi_gradum_ponere(s.campi, LUMEN_CAMPI_RESULTANS);
    CREDO_FALSUM(_quadrum(&s, 0.0f, 0.0f, &lux));
    CREDO_AEQUALIS_I32(memcmp(&lux, &ordinaria, magnitudo(lux)) == 0,
        VERUM);
    CREDO_AEQUALIS_I32(lumen_campi_numeri(s.campi)->structurae,
        ZEPHYRUM);

    CREDO_GRADUS("directa sola: foci duo, resultus nullus");
    lumen_campi_gradum_ponere(s.campi, LUMEN_CAMPI_DIRECTUM);
    CREDO_VERUM(_quadrum(&s, 0.0f, 1.0f, &lux));
    CREDO_AEQUALIS_I32(lux.foci_numerus, II);
    CREDO_VERUM(lux.foci_densi);
    CREDO_VERUM(lux.resultus.ansa == ZEPHYRUM);

    CREDO_GRADUS("resultans: arca struitur, calescit, apparet");
    lumen_campi_gradum_ponere(s.campi, LUMEN_CAMPI_RESULTANS);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CREDO_VERUM(_quadrum(&s, 0.0f, 1.0f, &lux));
    }
    CREDO_VERUM(lux.resultus.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(lumen_campi_numeri(s.campi)->structurae, I);
    CREDO_AEQUALIS_I32(lumen_campi_numeri(s.campi)->deficientes,
        ZEPHYRUM);
    CREDO_VERUM(lumen_campi_numeri(s.campi)->plenarum > ZEPHYRUM);

    CREDO_GRADUS("res ubique eaedem: nuntius mutationis nihil struit");
    lumen_campi_mutatum(s.campi);
    CREDO_VERUM(_quadrum(&s, 0.0f, 1.0f, &lux));
    CREDO_VERUM(_quadrum(&s, 0.0f, 1.0f, &lux));
    CREDO_AEQUALIS_I32(lumen_campi_numeri(s.campi)->structurae, I);

    CREDO_GRADUS("persona ambulat: focus primus manet, lux reddita"
        " numquam abest, arcae migrant");
    per (x = 0.0f; x < 12.0f; x += 0.1f)
    {
        CREDO_VERUM(_quadrum(&s, x, 1.0f, &lux));
        CREDO_VERUM(lux.foci[ZEPHYRUM].locus[ZEPHYRUM] == 0.0f);
        CREDO_VERUM(lux.foci[I].locus[ZEPHYRUM] == 12.0f);
        CREDO_VERUM(lux.resultus.ansa != ZEPHYRUM);
        CREDO_VERUM(lux.resultus_origo[ZEPHYRUM] > x - 25.0f);
        CREDO_VERUM(lux.resultus_origo[ZEPHYRUM] < x - 14.0f);
    }
    CREDO_VERUM(lumen_campi_numeri(s.campi)->structurae >= III);

    CREDO_GRADUS("in limine ultro citroque: nihil iteratur");
    k = lumen_campi_numeri(s.campi)->structurae;
    per (x = 0.0f; x < 40.0f; x += 1.0f)
    {
        CREDO_VERUM(_quadrum(&s, ((i32)x & I) ? 12.4f : 11.6f, 1.0f,
            &lux));
    }
    CREDO_VERUM(lumen_campi_numeri(s.campi)->structurae <= k + I);

    CREDO_GRADUS("statua dimissa dum opus currit: exspectatur");
    lumen_campi_statuam_dimittere(s.campi, s.solum.statua);
    CREDO_VERUM(_quadrum(&s, 40.0f, 1.0f, &lux));
    lumen_campi_statuam_dimittere(s.campi, s.solum.statua);
    _claudere(&s);
}

/* oppidum totum: plures lucernae quam simul ardent. Persona per medias
 * ambulat; nulla saltat, nulla supra XXXII */
interior vacuum
_sectio_multae (
    CredoContextus* c)
{
              Scaena s;
    StatuaPictrixLux lux;
           LumenFons fontes[LUMEN_CAMPI_FONTES];
                 f32 priores[LUMEN_CAMPI_FONTES];
                 f32 saltus    = 0.0f;
                 i32 plurimi   = ZEPHYRUM;
                 i32 passus;
                 i32 k;

    si (!_aperire(c, &s, ZEPHYRUM))
    {
        _claudere(&s);
        CREDO_GRADUS("pictrix deest: sectio omissa");
        redde;
    }
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    memset(priores, ZEPHYRUM, magnitudo(priores));
    per (k = ZEPHYRUM; k < LUMEN_CAMPI_FONTES; k++)
    {
        /* x cuique suum: eo agnoscitur */
        fontes[k].locus[ZEPHYRUM]  = (f32)k;
        fontes[k].locus[I]         = 2.0f;
        fontes[k].locus[II]        = (f32)(k * 29u % 61u) - 30.0f;
        fontes[k].lux[ZEPHYRUM]    = 1.0f;
        fontes[k].radius           = 8.0f;
        fontes[k].genus            = FOCUS_QUIETUS;
    }
    CREDO_AEQUALIS_I32(lumen_campi_fontes_ponere(s.campi, fontes,
        LUMEN_CAMPI_FONTES), LUMEN_CAMPI_FONTES);
    lumen_campi_gradum_ponere(s.campi, LUMEN_CAMPI_DIRECTUM);
    per (passus = ZEPHYRUM; passus < 600u; passus++)
    {
        f32 nunc[LUMEN_CAMPI_FONTES];

        CREDO_VERUM(_quadrum(&s, 20.0f + 0.1f * (f32)passus, 1.0f,
            &lux));
        plurimi = lux.foci_numerus > plurimi ? lux.foci_numerus
            : plurimi;
        memset(nunc, ZEPHYRUM, magnitudo(nunc));
        per (k = ZEPHYRUM; k < lux.foci_numerus; k++)
        {
            nunc[(i32)(lux.foci[k].locus[ZEPHYRUM] + 0.5f)]
                = lux.foci[k].lux[ZEPHYRUM];
        }
        per (k = ZEPHYRUM; k < LUMEN_CAMPI_FONTES
            && passus > ZEPHYRUM; k++)
        {
            f32 d = nunc[k] > priores[k] ? nunc[k] - priores[k]
                : priores[k] - nunc[k];

            saltus = d > saltus ? d : saltus;
        }
        memcpy(priores, nunc, magnitudo(priores));
    }
    printf("  multae: simul %u, saltus maximus %.4f\n",
        (insignatus integer)plurimi, (duplex)saltus);
    CREDO_VERUM(plurimi > XX && plurimi <= STATUA_PICTRIX_FOCI_MAXIMI);
    CREDO_VERUM(saltus < 0.06f);

    CREDO_GRADUS("vis fontis: exstinctus abest, ceteri intacti");
    k = lux.foci_numerus;
    lumen_campi_vim_ponere(s.campi, (i32)(lux.foci[ZEPHYRUM]
        .locus[ZEPHYRUM] + 0.5f), 0.0f);
    CREDO_VERUM(_quadrum(&s, 79.9f, 1.0f, &lux));
    CREDO_AEQUALIS_I32(lux.foci_numerus, k - I);

    CREDO_GRADUS("mora: ultima post primam, nocte omnes plenae");
    CREDO_VERUM(lumen_campi_fontis_nox(0.3f, 0.0f) > 0.5f);
    CREDO_VERUM(lumen_campi_fontis_nox(0.3f, 1.0f) == 0.0f);
    CREDO_VERUM(lumen_campi_fontis_nox(1.0f, 1.0f) > 0.999f);
    CREDO_VERUM(lumen_campi_fontis_nox(0.0f, 0.0f) == 0.0f);
    _claudere(&s);
}

/* machina graphica amissa et refecta: foci manent, arca denuo struitur */
interior vacuum
_sectio_amissa (
    CredoContextus* c)
{
              Scaena s;
    StatuaPictrixLux lux;
                 i32 errores;
                 i32 k;

    si (!_aperire(c, &s, XII))
    {
        _claudere(&s);
        CREDO_GRADUS("pictrix deest: sectio omissa");
        redde;
    }
    lumen_campi_gradum_ponere(s.campi, LUMEN_CAMPI_RESULTANS);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CREDO_VERUM(_quadrum(&s, 0.0f, 1.0f, &lux));
    }
    CREDO_VERUM(lux.resultus.ansa != ZEPHYRUM);
    CREDO_VERUM(pictrix_amissa(s.pictrix) != PICTRIX_AMISSIO_NULLA);
    CREDO_VERUM(pictrix_restituere(s.pictrix));
    errores = pictrix_errores(s.pictrix);
    lumen_campi_restituere(s.campi);

    CREDO_GRADUS("foci statim ardent, lux reddita post pauca quadra");
    CREDO_VERUM(_quadrum(&s, 0.0f, 1.0f, &lux));
    CREDO_AEQUALIS_I32(lux.foci_numerus, II);
    CREDO_VERUM(lux.resultus.ansa == ZEPHYRUM);
    per (k = ZEPHYRUM; k < XII; k++)
    {
        CREDO_VERUM(_quadrum(&s, 0.0f, 1.0f, &lux));
    }
    CREDO_VERUM(lux.resultus.ansa != ZEPHYRUM);
    CREDO_AEQUALIS_I32(lumen_campi_numeri(s.campi)->deficientes,
        ZEPHYRUM);
    CREDO_AEQUALIS_I32(pictrix_errores(s.pictrix), errores);
    _claudere(&s);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "nox", _sectio_nox, NIHIL, NIHIL, NIHIL, NIHIL },
    { "status", _sectio_status, NIHIL, NIHIL, NIHIL, NIHIL },
    { "multae", _sectio_multae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "amissa", _sectio_amissa, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("lumen_campi", SECTIONES);
}
