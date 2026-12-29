/* probatio_acies_visus.c - acies visus: vis plena imaginem priorem
 * bito pro bito dat, vis minor plus acutum relinquit, sursum acies
 * ad caelum it, scala clavium, tabula communis */
#include "latina.h"
#include "piscina.h"
#include "statua_pictrix.h"
#include "acies_visus.h"
#include "acies_visus_constitutio.h"
#include "constitutio.h"
#include "credo.h"

#include <math.h>
#include <string.h>

interior AciesVisusStatus
_status (
    i32 modus,
    f32 vis)
{
    AciesVisusStatus s;

    s.modus        = modus;
    s.vis          = vis;
    s.ad_personam  = 7.3f;
    s.longe        = 0.0f;
    s.sursum       = 0.0f;
    redde s;
}

interior StatuaPictrixLux
_lux (
    constans AciesVisusStatus* s)
{
    StatuaPictrixLux lux = statua_pictrix_lux_ordinaria();

    acies_visus_in_lucem(s, &lux);
    redde lux;
}

/* hebetudo (pars altitudinis) ad distantiam z, ut acies.umbrator */
interior f32
_hebetudo (
    constans StatuaPictrixLux* lux,
                          f32  z)
{
    f32 a = ((f32)fabs((f64)(z - lux->acies_distantia))
        - lux->acies_zona) / lux->acies_transitus;

    redde (a < 0.0f ? 0.0f : a > 1.0f ? 1.0f : a) * lux->acies_radius;
}

interior vacuum
_sectio_plena (
    CredoContextus* c)
{
    AciesVisusStatus s = _status(ACIES_EXEMPLAR, ACIES_VIS_PLENA);
    StatuaPictrixLux lux;
                 f32 d = s.ad_personam;

    (vacuum)c;
    CREDO_GRADUS("vis plena: numeri ambulatoris priores, exacte");
    lux = _lux(&s);
    CREDO_VERUM(lux.acies_distantia
        == 0.5f * (0.82f * d + 1.18f * d));
    CREDO_VERUM(lux.acies_zona == 0.5f * (1.18f * d - 0.82f * d));
    CREDO_VERUM(lux.acies_transitus == 1.1f * d);
    CREDO_VERUM(lux.acies_radius == 0.012f);
    CREDO_VERUM(lux.acies_fascia == 0.0f);
    s.modus  = ACIES_PROFUNDA;
    lux      = _lux(&s);
    CREDO_VERUM(lux.acies_distantia == d && lux.acies_zona == d);
    CREDO_VERUM(lux.acies_transitus == 40.0f + 3.0f * d);
    CREDO_VERUM(lux.acies_radius == 0.007f);
    s.modus  = ACIES_FASCIA;
    lux      = _lux(&s);
    CREDO_VERUM(lux.acies_fascia == 1.0f);
    CREDO_VERUM(lux.acies_fasciae_latitudo == 0.14f);
    CREDO_VERUM(lux.acies_fasciae_transitus == 0.30f);
    CREDO_VERUM(lux.acies_radius == 0.012f);
}

interior vacuum
_sectio_vis (
    CredoContextus* c)
{
    AciesVisusStatus s;
    StatuaPictrixLux ordinaria = statua_pictrix_lux_ordinaria();
    StatuaPictrixLux lux;
                 f32 prior[IV];
                 i32 k;
                 i32 i;

    (vacuum)c;
    CREDO_GRADUS("vis nulla aut modus nullus: lux non mutatur");
    s    = _status(ACIES_EXEMPLAR, 0.0f);
    lux  = _lux(&s);
    CREDO_VERUM(memcmp(&lux, &ordinaria, magnitudo(lux)) == ZEPHYRUM);
    s    = _status(ACIES_NULLA, 1.0f);
    lux  = _lux(&s);
    CREDO_VERUM(memcmp(&lux, &ordinaria, magnitudo(lux)) == ZEPHYRUM);

    CREDO_GRADUS("persona semper acuta; vis maior ubique plus hebetat");
    prior[0] = prior[I] = prior[II] = prior[III] = 0.0f;
    per (k = I; k <= VI; k++)
    {
        hic_manens constans f32 LOCI[IV] = { 1.5f, 12.0f, 30.0f,
            400.0f };

        s    = _status(ACIES_EXEMPLAR, (f32)k * 0.25f);
        lux  = _lux(&s);
        CREDO_F32_PROXIMUS(_hebetudo(&lux, s.ad_personam), 0.0f, 0.0f);
        per (i = ZEPHYRUM; i < IV; i++)
        {
            f32 h = _hebetudo(&lux, LOCI[i]);

            CREDO_VERUM(h >= prior[i]);
            prior[i] = h;
        }
        CREDO_VERUM(prior[III] > 0.0f);
    }
    /* supra maximam non crescit */
    s.vis = 9.0f;
    CREDO_VERUM(_lux(&s).acies_radius == lux.acies_radius);
}

interior vacuum
_sectio_sursum (
    CredoContextus* c)
{
    AciesVisusStatus s = _status(ACIES_EXEMPLAR, 1.0f);
    StatuaPictrixLux lux;

    (vacuum)c;
    CREDO_GRADUS("ad libram et deorsum nihil; ad finem totum");
    CREDO_F32_PROXIMUS(acies_visus_sursum(18.0f), 0.0f, 0.0f);
    CREDO_F32_PROXIMUS(acies_visus_sursum(-5.0f), 0.0f, 0.0f);
    CREDO_F32_PROXIMUS(acies_visus_sursum(-17.5f), 0.5f, 0.0001f);
    CREDO_F32_PROXIMUS(acies_visus_sursum(-30.0f), 1.0f, 0.0f);
    CREDO_F32_PROXIMUS(acies_visus_sursum(-80.0f), 1.0f, 0.0f);

    CREDO_GRADUS("caelum acutum; margines non obscurantur");
    s.sursum  = 1.0f;
    lux       = _lux(&s);
    CREDO_F32_PROXIMUS(_hebetudo(&lux, 50.0f), 0.0f, 0.0f);
    CREDO_F32_PROXIMUS(_hebetudo(&lux, 1000000.0f), 0.0f, 0.0f);
    CREDO_F32_PROXIMUS(lux.marginum_umbra, 0.0f, 0.0f);
    s.longe = 1.0f;
    CREDO_F32_PROXIMUS(_lux(&s).marginum_umbra, 0.55f, 0.0f);
}

interior vacuum
_sectio_claves (
    CredoContextus* c)
{
    f32 v = 0.0f;
    i32 k;

    (vacuum)c;
    CREDO_GRADUS("scala sursum et deorsum, in finibus manet");
    per (k = I; k <= VI; k++)
    {
        v = acies_visus_vis_proxima(v, VERUM);
        CREDO_F32_PROXIMUS(v, (f32)k * 0.25f, 0.0f);
    }
    CREDO_F32_PROXIMUS(acies_visus_vis_proxima(v, VERUM), 1.5f, 0.0f);
    per (k = V; k > ZEPHYRUM; k--)
    {
        v = acies_visus_vis_proxima(v, FALSUM);
        CREDO_F32_PROXIMUS(v, (f32)k * 0.25f, 0.0f);
    }
    CREDO_F32_PROXIMUS(acies_visus_vis_proxima(v, FALSUM), 0.0f, 0.0f);
    CREDO_F32_PROXIMUS(acies_visus_vis_proxima(0.0f, FALSUM), 0.0f,
        0.0f);
    CREDO_GRADUS("valor extra scalam ad proximum gradum it");
    CREDO_F32_PROXIMUS(acies_visus_vis_proxima(0.4f, VERUM), 0.5f,
        0.0f);
    CREDO_F32_PROXIMUS(acies_visus_vis_proxima(0.4f, FALSUM), 0.25f,
        0.0f);
}

interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
     AciesVisusMores  mores   = acies_visus_mores_ordinarii();
                 f32  prior   = mores.vis;
         Constitutio* tabula  = constitutio_creare(c->piscina);
    ConstitutioCausa  causa;
   ConstitutioAuctor  a;

    CREDO_NECESSE(acies_visus_constitutio_instituere(tabula, &mores,
        &causa));
    CREDO_AEQUALIS_I32(constitutio_ligata_scribere(tabula, VERUM), I);
    CREDO_VERUM(mores.vis == prior);
    a.auctor        = chorda_ex_literis("probatio", c->piscina);
    a.additamentum  = chorda_ex_literis("", c->piscina);
    a.tempus        = I;
    CREDO_VERUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        "acies.vis", constitutio_valor_fractus(ACIES_VIS_MAXIMA),
        &causa));
    CREDO_FALSUM(constitutio_ponere(tabula, CONSTITUTIO_MANUS, &a,
        "acies.vis", constitutio_valor_fractus(-0.1f), &causa));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_F32_PROXIMUS(mores.vis, ACIES_VIS_MAXIMA, 0.0f);
    constitutio_destruere(tabula);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "plena", _sectio_plena, NIHIL, NIHIL, NIHIL, NIHIL },
    { "vis", _sectio_vis, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sursum", _sectio_sursum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "claves", _sectio_claves, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("acies_visus", SECTIONES);
}
