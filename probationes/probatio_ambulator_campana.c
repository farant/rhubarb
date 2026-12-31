/* probatio_ambulator_campana.c - campana oppidi: horas numerat, in
 * horam proximam non incurrit, procul surdescit, in ecclesia pendet */
#include "latina.h"
#include "ambulator_campana.h"
#include "campana_horae.h"
#include "credo.h"
#include "oppidum.h"
#include "oppidum_campana.h"
#include "oppidum_clivus.h"
#include <math.h>
#include <string.h>

#define GRADUS_TEMPORIS  0.016f

nomen structura {
    i32 ictus;
    i32 preces;
    f32 primus;           /* secundae post horam */
    f32 ultimus;
    f32 precum_ultimus;
} Relatio;

/* a paulo ante @hora per horam integram */
interior Relatio
_horam_currere (
    constans CampanaHoraeMores* mores,
                           s32  hora,
                           f32  secundae_diei)
{
         CampanaHorae h;
    CampanaHoraeIctus ictus[CAMPANA_HORAE_ICTUS];
              Relatio r;
                  f32 ante  = secundae_diei / 24.0f * 0.05f;
                  f32 t     = -ante;

    memset(&r, ZEPHYRUM, magnitudo(r));
    r.primus = -1.0f;
    campana_horae_parare(&h);
    dum (t < secundae_diei / 24.0f - ante * 2.0f)
    {
        f32 nunc = (f32)hora + t * 24.0f / secundae_diei;
        i32 n;
        i32 k;

        nunc = nunc < 0.0f ? nunc + 24.0f : nunc;
        n = campana_horae_gradui(&h, mores, nunc, secundae_diei,
            GRADUS_TEMPORIS, ictus);
        per (k = ZEPHYRUM; k < n; k++)
        {
            si (ictus[k].campana == CAMPANA_PRECUM)
            {
                r.preces++;
                r.precum_ultimus = t;
            }
            alioquin
            {
                r.ictus++;
                r.primus   = r.primus < 0.0f ? t : r.primus;
                r.ultimus  = t;
            }
        }
        t += GRADUS_TEMPORIS;
    }
    redde r;
}

interior vacuum
_sectio_horae (
    CredoContextus* c)
{
    CampanaHoraeMores m = campana_horae_mores_ordinarii();
              Relatio r;
                  s32 h;

    (vacuum)c;
    CREDO_GRADUS("ordinarie: VI, IX, XII, III, VI, IX; nocte silentium");
    per (h = ZEPHYRUM; h < XXIV; h++)
    {
        r = _horam_currere(&m, h, 1200.0f);
        CREDO_AEQUALIS_I32(r.ictus, h >= VI && h <= XXI && h % III
            == ZEPHYRUM ? campana_horae_numerus(h) : ZEPHYRUM);
        CREDO_AEQUALIS_I32(r.preces, ZEPHYRUM);
    }
    CREDO_AEQUALIS_I32(campana_horae_numerus(ZEPHYRUM), XII);
    CREDO_AEQUALIS_I32(campana_horae_numerus(XII), XII);
    CREDO_AEQUALIS_I32(campana_horae_numerus(XIII), I);

    CREDO_GRADUS("XII ictus in hora L secundarum: XX supersunt");
    r = _horam_currere(&m, XII, 1200.0f);
    CREDO_VERUM(r.primus < 0.1f);
    CREDO_VERUM(r.ultimus > 25.0f && r.ultimus < 30.0f);

    CREDO_GRADUS("dies brevis: citius, intra partem horae");
    r = _horam_currere(&m, XII, 480.0f);
    CREDO_AEQUALIS_I32(r.ictus, XII);
    CREDO_VERUM(r.ultimus < 12.5f);

    CREDO_GRADUS("dies brevissima: ictus unus");
    r = _horam_currere(&m, XII, 120.0f);
    CREDO_AEQUALIS_I32(r.ictus, I);

    CREDO_GRADUS("quaeque hora, etiam per noctem");
    m.intervallum  = I;
    m.prima        = XXII;
    m.ultima       = II;
    CREDO_AEQUALIS_I32(_horam_currere(&m, ZEPHYRUM, 1200.0f).ictus,
        XII);
    CREDO_AEQUALIS_I32(_horam_currere(&m, I, 1200.0f).ictus, I);
    CREDO_AEQUALIS_I32(_horam_currere(&m, XII, 1200.0f).ictus,
        ZEPHYRUM);
    m.pulsat = FALSUM;
    CREDO_AEQUALIS_I32(_horam_currere(&m, I, 1200.0f).ictus, ZEPHYRUM);
}

interior vacuum
_sectio_angelus (
    CredoContextus* c)
{
    CampanaHoraeMores m = campana_horae_mores_ordinarii();
              Relatio r;

    (vacuum)c;
    m.angelus = VERUM;
    CREDO_GRADUS("ter tres et novem post ictus horae, ante proximam");
    r = _horam_currere(&m, XII, 1200.0f);
    CREDO_AEQUALIS_I32(r.ictus, XII);
    CREDO_AEQUALIS_I32(r.preces, XVIII);
    CREDO_VERUM(r.precum_ultimus > r.ultimus);
    CREDO_VERUM(r.precum_ultimus < 50.0f);
    CREDO_AEQUALIS_I32(_horam_currere(&m, VI, 1200.0f).preces, XVIII);
    CREDO_AEQUALIS_I32(_horam_currere(&m, XVIII, 1200.0f).preces,
        XVIII);
    CREDO_AEQUALIS_I32(_horam_currere(&m, IX, 1200.0f).preces,
        ZEPHYRUM);

    CREDO_GRADUS("hora tacente preces solae");
    m.intervallum = V;
    r = _horam_currere(&m, XII, 1200.0f);
    CREDO_AEQUALIS_I32(r.ictus, ZEPHYRUM);
    CREDO_AEQUALIS_I32(r.preces, XVIII);
}

interior vacuum
_sectio_saltus (
    CredoContextus* c)
{
    CampanaHoraeMores m = campana_horae_mores_ordinarii();
         CampanaHorae h;
    CampanaHoraeIctus ictus[CAMPANA_HORAE_ICTUS];

    (vacuum)c;
    campana_horae_parare(&h);
    CREDO_GRADUS("lectio prima in ipsa hora nihil pulsat");
    CREDO_AEQUALIS_I32(campana_horae_gradui(&h, &m, 12.0f, 1200.0f,
        GRADUS_TEMPORIS, ictus), ZEPHYRUM);
    CREDO_GRADUS("saltus horae nihil pulsat");
    CREDO_AEQUALIS_I32(campana_horae_gradui(&h, &m, 15.5f, 1200.0f,
        GRADUS_TEMPORIS, ictus), ZEPHYRUM);
    CREDO_AEQUALIS_I32(campana_horae_gradui(&h, &m, 9.0f, 1200.0f,
        GRADUS_TEMPORIS, ictus), ZEPHYRUM);
    CREDO_GRADUS("saltus seriem inceptam tollit");
    CREDO_AEQUALIS_I32(campana_horae_gradui(&h, &m, 11.99f, 1200.0f,
        GRADUS_TEMPORIS, ictus), ZEPHYRUM);
    CREDO_AEQUALIS_I32(campana_horae_gradui(&h, &m, 12.001f, 1200.0f,
        GRADUS_TEMPORIS, ictus), I);
    CREDO_AEQUALIS_I32(campana_horae_gradui(&h, &m, 14.0f, 1200.0f,
        10.0f, ictus), ZEPHYRUM);
    CREDO_AEQUALIS_I32(campana_horae_gradui(&h, &m, 14.001f, 1200.0f,
        10.0f, ictus), ZEPHYRUM);
}

interior vacuum
_sectio_campanile (
    CredoContextus* c)
{
     OppidumPraecepta  q  = oppidum_praecepta_ordinaria();
        OppidumClivus  clivus;
       OppidumCampana  a;
       OppidumCampana  b;
              Oppidum* o;
                  i32  semen;

    per (semen = I; semen <= VI; semen++)
    {
        q.semen       = semen;
        clivus.semen  = semen;
        o = oppidum_struere(c->piscina, &q, oppidum_clivi_altitudo,
            &clivus);
        CREDO_NECESSE(o != NIHIL);
        CREDO_NECESSE(oppidum_campanam_locare(o, ZEPHYRUM, &a));
        CREDO_NECESSE(oppidum_campanam_locare(o, I, &b));
        CREDO_GRADUS("fornices duo iuxta, eadem altitudine");
        CREDO_VERUM(a.y == b.y);
        CREDO_VERUM(fabs((duplex)((b.x - a.x) * a.d_x + (b.z - a.z)
            * a.d_z) - 2.05) < 0.01);
        CREDO_VERUM(fabs((duplex)(a.d_x * a.d_x + a.d_z * a.d_z)
            - 1.0) < 0.001);
        CREDO_FALSUM(oppidum_campanam_locare(o, II, &a));
    }
}

interior vacuum
_sectio_ambulator (
    CredoContextus* c)
{
           AmbulatorCampana* a;
      AmbulatorCampanaMores  m = ambulator_campanae_mores_ordinarii();
    AmbulatorCampanaAuditor  auditor;
               StatuaLocatae* index;
                        f32  gravis;
                        f32  acuta;
                        f32  positio;
                        f32  prior  = 1.0f;
                        f32  ratio  = 2.0f;
                        f32  maxima = 0.0f;
                        i32  ictus  = ZEPHYRUM;
                        i32  k;

    a = (AmbulatorCampana*)piscina_allocare(c->piscina, magnitudo(*a));
    CREDO_NECESSE(a != NIHIL);
    CREDO_NECESSE(ambulator_campanam_incipere(a, c->piscina));
    CREDO_NECESSE(ambulator_campanam_suspendere(a, ZEPHYRUM, 10.0f,
        40.0f, 0.0f, 0.0f, 1.0f, 1.35f));
    memset(&auditor, ZEPHYRUM, magnitudo(auditor));
    auditor.ante_x = 1.0f;

    CREDO_GRADUS("procul lenior et surdior, ultra fines nihil");
    per (k = I; k <= VIII; k++)
    {
        ambulator_campanae_lucra(&m, 100.0f * (f32)k, 0.0f, &auditor,
            &gravis, &acuta, &positio);
        CREDO_VERUM(gravis < prior && acuta / gravis < ratio);
        prior  = gravis;
        ratio  = acuta / gravis;
    }
    ambulator_campanae_lucra(&m, 950.0f, 0.0f, &auditor, &gravis,
        &acuta, &positio);
    CREDO_VERUM(gravis == 0.0f && acuta == 0.0f);

    CREDO_GRADUS("sine exitu soni pulsat et oscillat, nihil frangitur");
    per (k = ZEPHYRUM; k < 2000; k++)
    {
        ictus += ambulator_campanam_gradui(a, &m, &auditor,
            14.99f + (f32)k * 0.016f / 50.0f, 1200.0f, 0.016f);
        maxima = a->sedes[ZEPHYRUM].oscillatio > maxima
            ? a->sedes[ZEPHYRUM].oscillatio : maxima;
    }
    CREDO_AEQUALIS_I32(ictus, III);
    CREDO_AEQUALIS_I32(a->ictus, III);
    CREDO_AEQUALIS_I32(a->auditi, ZEPHYRUM);
    CREDO_VERUM(maxima > 0.03f && maxima < 0.5f);

    CREDO_GRADUS("campana una suspensa: aes et malleus pinguntur");
    index = statua_locatae_creare(c->piscina, XVI);
    CREDO_NECESSE(index != NIHIL);
    ambulator_campanam_locare(a, index);
    {
        i32 concessae;

        (vacuum)statua_locatae_spatium(index, XVI, &concessae);
        CREDO_AEQUALIS_I32(concessae, XIV);
    }
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "horae", _sectio_horae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "angelus", _sectio_angelus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "saltus", _sectio_saltus, NIHIL, NIHIL, NIHIL, NIHIL },
    { "campanile", _sectio_campanile, NIHIL, NIHIL, NIHIL, NIHIL },
    { "ambulator", _sectio_ambulator, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("ambulator_campana", SECTIONES);
}
