/* probatio_curriculum.c - via cursuum: exempla, quaestiones, pons,
 * murus et praeceps, laminae, dux qui gyros perficit */

#include "latina.h"
#include "credo.h"
#include "curriculum.h"
#include "piscina.h"
#include "vehiculum.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define GRADUS_DT (1.0f / 60.0f)

#define P(x, y, z, o, h) \
    { x, y, z, 6.5f, 1.5f, 0.0f, o, o, h }
#define MU CURRICULI_MURUS
#define PR CURRICULI_PRAECEPS

/* octo cum ponte; radii circa XXX */
hic_manens constans CurriculiPunctum OCTO[] = {
    P(0.0f,    0.0f,   0.0f, MU, FALSUM),
    P(35.0f,   0.0f,  35.0f, MU, FALSUM),
    P(75.0f,   2.0f,  38.0f, MU, FALSUM),
    P(95.0f,   4.0f,   0.0f, MU, FALSUM),
    P(75.0f,   6.0f, -38.0f, PR, FALSUM),
    P(35.0f,   7.0f, -35.0f, PR, FALSUM),
    P(0.0f,    7.0f,   0.0f, PR, FALSUM),
    P(-35.0f,  6.0f,  35.0f, MU, FALSUM),
    P(-75.0f,  4.0f,  38.0f, MU, FALSUM),
    P(-95.0f,  2.0f,   0.0f, MU, FALSUM),
    P(-75.0f,  0.0f, -38.0f, MU, FALSUM),
    P(-35.0f,  0.0f, -35.0f, MU, FALSUM)
};

#define OCTO_NUMERUS ((i32)(magnitudo(OCTO) / magnitudo(OCTO[0])))

interior vacuum
_sectio_exempla (
    CredoContextus* c)
{
            Curriculum via;
        CurriculiLocus l;
    StereometriaVector p;
                   f32 s;
                   s32 vestigium;

    memset(&via, ZEPHYRUM, magnitudo(via));
    CREDO_FALSUM(curriculum_struere(&via, OCTO, III, c->piscina));
    CREDO_NECESSE(curriculum_struere(&via, OCTO, OCTO_NUMERUS,
        c->piscina));
    CREDO_VERUM(via.longitudo > 400.0f && via.longitudo < 700.0f);
    CREDO_F32_PROXIMUS(via.gradus, 1.0f, 0.01f);
    CREDO_F32_PROXIMUS(curriculi_circulus(&via, -1.0f),
        via.longitudo - 1.0f, 0.001f);
    /* ad et quaerere inversa sunt */
    per (s = 0.5f; s < via.longitudo; s += 7.3f)
    {
        curriculum_ad(&via, s, 3.0f, NIHIL, &p);
        vestigium = -I;
        curriculum_quaerere(&via, p.x, p.y, p.z, &vestigium, &l);
        CREDO_F32_PROXIMUS(l.latus, 3.0f, 0.1f);
        CREDO_F32_PROXIMUS(l.s, s, 0.7f);
        CREDO_F32_PROXIMUS(l.altitudo, p.y, 0.1f);
    }
}

interior vacuum
_sectio_pons (
    CredoContextus* c)
{
        Curriculum via;
    CurriculiLocus l;
    VehiculiCampus campus;
    VehiculiTactus t;
               s32 vestigium = -I;

    memset(&via, ZEPHYRUM, magnitudo(via));
    CREDO_NECESSE(curriculum_struere(&via, OCTO, OCTO_NUMERUS,
        c->piscina));
    curriculum_quaerere(&via, 0.0f, 0.0f, 0.0f, &vestigium, &l);
    CREDO_F32_PROXIMUS(l.altitudo, 0.0f, 0.1f);
    vestigium = -I;
    curriculum_quaerere(&via, 0.0f, 7.0f, 0.0f, &vestigium, &l);
    CREDO_F32_PROXIMUS(l.altitudo, 7.0f, 0.1f);
    campus     = curriculum_campus(&via);
    vestigium  = -I;
    CREDO_VERUM(campus.terra(campus.datum, 0.0f, 7.2f, 0.0f, &vestigium,
        &t));
    CREDO_F32_PROXIMUS(t.altitudo, 7.0f, 0.1f);
}

interior vacuum
_sectio_orae (
    CredoContextus* c)
{
            Curriculum via;
        VehiculiCampus campus;
        VehiculiTactus t;
    StereometriaVector p;
    StereometriaVector n;
                   f32 profunditas;
                   s32 vestigium = -I;

    memset(&via, ZEPHYRUM, magnitudo(via));
    CREDO_NECESSE(curriculum_struere(&via, OCTO, OCTO_NUMERUS,
        c->piscina));
    CREDO_VERUM(curriculum_laminam_addere(&via, 10.0f, 2.0f, 4.0f, 1.5f,
        VEHICULI_SOLUM_IMPULSUS));
    campus = curriculum_campus(&via);
    curriculum_ad(&via, 12.0f, 2.0f, NIHIL, &p);
    CREDO_VERUM(campus.terra(campus.datum, p.x, p.y, p.z, &vestigium,
        &t));
    CREDO_VERUM(t.solum == VEHICULI_SOLUM_IMPULSUS);
    curriculum_ad(&via, 12.0f, 7.5f, NIHIL, &p);
    CREDO_VERUM(campus.terra(campus.datum, p.x, p.y, p.z, &vestigium,
        &t));
    CREDO_VERUM(t.solum == VEHICULI_SOLUM_MOLLE);
    CREDO_VERUM(campus.murus(campus.datum, p.x, p.y, p.z, 0.95f,
        &vestigium, &n, &profunditas));
    CREDO_F32_PROXIMUS(profunditas, 0.45f, 0.1f);
    /* ad pontem praeceps: nec murus nec terra */
    vestigium = -I;
    curriculum_quaerere(&via, 35.0f, 7.0f, -35.0f, &vestigium,
        &(*(CurriculiLocus*)piscina_allocare(c->piscina,
        magnitudo(CurriculiLocus))));
    curriculum_ad(&via, (f32)vestigium * via.gradus + 5.0f, 9.0f, NIHIL,
        &p);
    vestigium = -I;
    CREDO_FALSUM(campus.terra(campus.datum, p.x, p.y, p.z, &vestigium,
        &t));
    CREDO_FALSUM(campus.murus(campus.datum, p.x, p.y, p.z, 0.95f,
        &vestigium, &n, &profunditas));
}

/* dux tres gyros: tempus et eventus narrantur */
interior vacuum
_sectio_dux (
    CredoContextus* c)
{
            Curriculum via;
        VehiculiCampus campus;
         VehiculiMores mores;
      VehiculiVoluntas w;
             Vehiculum v;
          CurriculiDux dux;
        CurriculiLocus l;
    StereometriaVector p;
                   f32 peritia;
                   f32 priora = 0.0f;
                   f32 progressus;
                   f32 ds;
                   f32 tempora[II];
                   i32 k;
                   i32 m;
                   i32 eventus;
                   i32 muri;
                   i32 praemia;
                   i32 lapsus;

    memset(&via, ZEPHYRUM, magnitudo(via));
    CREDO_NECESSE(curriculum_struere(&via, OCTO, OCTO_NUMERUS,
        c->piscina));
    campus = curriculum_campus(&via);
    vehiculi_mores_ordinarii(&mores);
    per (m = ZEPHYRUM; m < II; m++)
    {
        peritia = m == ZEPHYRUM ? 0.2f : 1.0f;
        memset(&dux, ZEPHYRUM, magnitudo(dux));
        dux.peritia = peritia;
        curriculum_ad(&via, 2.0f, 0.0f, &l, &p);
        vehiculum_ponere(&v, p.x, p.y, p.z, (f32)atan2((f64)l.ante_x,
            (f64)l.ante_z));
        progressus  = 0.0f;
        priora      = 2.0f;
        muri        = praemia = lapsus = ZEPHYRUM;
        per (k = ZEPHYRUM; k < 9000u
            && progressus < 3.0f * via.longitudo; k++)
        {
            w = curriculum_ducere(&via, &v, &mores, &dux, FALSUM, 0.0f,
                GRADUS_DT);
            eventus = vehiculum_gradi(&v, &mores, &campus, &w,
                GRADUS_DT);
            curriculum_quaerere(&via, v.locus.x, v.locus.y, v.locus.z,
                &v.vestigium, &l);
            CREDO_NECESSE(v.locus.y > l.altitudo - 1.0f);
            ds  = l.s - priora;
            ds += ds < -via.longitudo * 0.5f ? via.longitudo
                : ds > via.longitudo * 0.5f ? -via.longitudo : 0.0f;
            progressus += ds;
            priora = l.s;
            muri += (eventus & VEHICULUM_MURUS) ? I : ZEPHYRUM;
            praemia += (eventus & VEHICULUM_PRAEMIUM) ? I : ZEPHYRUM;
            lapsus += (eventus & VEHICULUM_LABITUR) ? I : ZEPHYRUM;
        }
        CREDO_VERUM(progressus >= 3.0f * via.longitudo);
        tempora[m] = (f32)k * GRADUS_DT;
        printf("  peritia %.1f: gyrus %.1f s, media %.1f, muri %u, "
            "lapsus %u, praemia %u\n", (f64)peritia,
            (f64)(tempora[m] / 3.0f),
            (f64)(3.0f * via.longitudo / tempora[m]), muri, lapsus,
            praemia);
    }
    /* peritus lapsibus utitur et citior est */
    CREDO_VERUM(praemia > III);
    CREDO_VERUM(tempora[I] < tempora[ZEPHYRUM]);
}

/* clivus ascendit, post labrum nulla terra, deinde via pristina; atque
 * iterum struere memoriam suam servat */
interior vacuum
_sectio_salientes (
    CredoContextus* c)
{
            Curriculum  via;
        VehiculiCampus  campus;
        VehiculiTactus  t;
    StereometriaVector  p;
     CurriculiExemplum* exempla;
                   f32  pristina;
                   s32  vestigium = -I;

    memset(&via, ZEPHYRUM, magnitudo(via));
    CREDO_NECESSE(curriculum_struere(&via, OCTO, OCTO_NUMERUS,
        c->piscina));
    exempla = via.exempla;
    curriculum_ad(&via, 20.0f, 0.0f, NIHIL, &p);
    pristina = p.y;
    curriculum_salientem_ponere(&via, 20.0f, 9.0f, 1.5f, 5.0f);
    curriculum_ad(&via, 19.0f, 0.0f, NIHIL, &p);
    CREDO_VERUM(p.y > pristina + 1.0f);
    campus = curriculum_campus(&via);
    curriculum_ad(&via, 23.0f, 0.0f, NIHIL, &p);
    CREDO_FALSUM(campus.terra(campus.datum, p.x, p.y, p.z, &vestigium,
        &t));
    curriculum_ad(&via, 29.0f, 0.0f, NIHIL, &p);
    CREDO_VERUM(campus.terra(campus.datum, p.x, p.y, p.z, &vestigium,
        &t));
    CREDO_NECESSE(curriculum_struere(&via, OCTO, OCTO_NUMERUS,
        c->piscina));
    CREDO_VERUM(via.exempla == exempla);
    curriculum_ad(&via, 19.0f, 0.0f, NIHIL, &p);
    CREDO_F32_PROXIMUS(p.y, pristina, 0.2f);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "exempla", _sectio_exempla, NIHIL, NIHIL, NIHIL, NIHIL },
    { "pons", _sectio_pons, NIHIL, NIHIL, NIHIL, NIHIL },
    { "orae", _sectio_orae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "salientes", _sectio_salientes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "dux", _sectio_dux, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("curriculum", SECTIONES);
}
