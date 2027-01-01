/* heros_otia.c - vide heros_otia.h */

#include "heros_otia.h"
#include <string.h>

#define FINIS  { -1.0f, PARTES, { 0.0f, 0.0f, 0.0f, 0.0f } }

/* manu supra oculos longe prospicit, in digitos surgens */
hic_manens constans HerosNota VULPES_PROSPICIT[] = {
    { 1.0f, PARS_VOLUTIO, { 0.0f, 12.0f, 0.0f, 0.0f } },
    { 2.0f, PARS_VOLUTIO, { 0.0f, 14.0f, 0.0f, 0.0f } },
    { 3.0f, PARS_VOLUTIO, { 0.0f, -16.0f, 0.0f, 0.0f } },
    { 4.4f, PARS_VOLUTIO, { 0.0f, -18.0f, 0.0f, 0.0f } },
    { 0.9f, PARS_TRUNCUS, { 9.0f, 10.0f, 0.0f, 0.0f } },
    { 2.1f, PARS_TRUNCUS, { 11.0f, 12.0f, 0.0f, 0.0f } },
    { 3.0f, PARS_TRUNCUS, { 11.0f, -10.0f, 0.0f, 0.0f } },
    { 4.4f, PARS_TRUNCUS, { 9.0f, -12.0f, 0.0f, 0.0f } },
    { 0.9f, PARS_CAPUT, { -8.0f, 14.0f, 0.0f, 0.0f } },
    { 2.1f, PARS_CAPUT, { -10.0f, 18.0f, 3.0f, 0.0f } },
    { 3.0f, PARS_CAPUT, { -10.0f, -16.0f, -3.0f, 0.0f } },
    { 4.4f, PARS_CAPUT, { -8.0f, -20.0f, -3.0f, 0.0f } },
    { 0.9f, PARS_MANUS_S, { 0.50f, 3.00f, 0.52f, -40.0f } },
    { 4.5f, PARS_MANUS_S, { 0.50f, 3.00f, 0.52f, -40.0f } },
    { 1.0f, PARS_PELVIS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 2.3f, PARS_PELVIS, { 0.0f, 0.05f, 0.03f, 0.0f } },
    { 4.0f, PARS_PELVIS, { 0.0f, 0.05f, 0.03f, 0.0f } },
    { 4.6f, PARS_PELVIS, { 0.0f, -0.01f, 0.0f, 0.0f } },
    { 1.9f, PARS_PES_S, { 0.27f, 0.18f, -0.03f, 0.0f } },
    { 2.4f, PARS_PES_S, { 0.27f, 0.24f, -0.03f, 18.0f } },
    { 4.0f, PARS_PES_S, { 0.27f, 0.24f, -0.03f, 18.0f } },
    { 4.5f, PARS_PES_S, { 0.27f, 0.18f, -0.03f, 0.0f } },
    { 1.9f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 2.4f, PARS_PES_D, { -0.27f, 0.24f, 0.08f, 18.0f } },
    { 4.0f, PARS_PES_D, { -0.27f, 0.24f, 0.08f, 18.0f } },
    { 4.5f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    FINIS
};

/* bracchium et dorsum extendit, deinde se excutit */
hic_manens constans HerosNota VULPES_EXTENDIT[] = {
    { 0.5f, PARS_MANUS_S, { 0.55f, 1.60f, 0.35f, -10.0f } },
    { 1.4f, PARS_MANUS_S, { 0.86f, 3.00f, 0.08f, -10.0f } },
    { 2.4f, PARS_MANUS_S, { 0.80f, 3.10f, 0.00f, -20.0f } },
    { 3.1f, PARS_MANUS_S, { 0.62f, 1.75f, 0.25f, -10.0f } },
    { 0.5f, PARS_TRUNCUS, { 8.0f, 0.0f, 0.0f, 0.0f } },
    { 1.4f, PARS_TRUNCUS, { -8.0f, -4.0f, -7.0f, 0.0f } },
    { 2.4f, PARS_TRUNCUS, { -12.0f, -6.0f, -10.0f, 0.0f } },
    { 3.1f, PARS_TRUNCUS, { 5.0f, 0.0f, 0.0f, 0.0f } },
    { 3.35f, PARS_TRUNCUS, { 5.0f, 10.0f, 0.0f, 0.0f } },
    { 3.6f, PARS_TRUNCUS, { 5.0f, -10.0f, 0.0f, 0.0f } },
    { 3.85f, PARS_TRUNCUS, { 4.0f, 7.0f, 0.0f, 0.0f } },
    { 4.1f, PARS_TRUNCUS, { 3.0f, -4.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_CAPUT, { 10.0f, 0.0f, 0.0f, 0.0f } },
    { 1.4f, PARS_CAPUT, { -14.0f, 0.0f, -8.0f, 0.0f } },
    { 2.4f, PARS_CAPUT, { -18.0f, 0.0f, -12.0f, 0.0f } },
    { 3.1f, PARS_CAPUT, { 6.0f, 0.0f, 0.0f, 0.0f } },
    { 3.35f, PARS_CAPUT, { 6.0f, -14.0f, 8.0f, 0.0f } },
    { 3.6f, PARS_CAPUT, { 6.0f, 14.0f, -8.0f, 0.0f } },
    { 3.85f, PARS_CAPUT, { 4.0f, -9.0f, 5.0f, 0.0f } },
    { 4.1f, PARS_CAPUT, { 2.0f, 4.0f, -2.0f, 0.0f } },
    { 0.5f, PARS_PELVIS, { 0.0f, -0.06f, 0.0f, 0.0f } },
    { 1.4f, PARS_PELVIS, { 0.0f, 0.03f, 0.03f, 0.0f } },
    { 2.4f, PARS_PELVIS, { 0.0f, 0.04f, 0.04f, 0.0f } },
    { 3.1f, PARS_PELVIS, { 0.0f, -0.05f, 0.0f, 0.0f } },
    FINIS
};

/* perspicilla digitis aptat, deinde contentus annuit */
hic_manens constans HerosNota PROCYON_VITRA_APTAT[] = {
    { 0.8f, PARS_MANUS_S, { 0.30f, 2.74f, 0.56f, -50.0f } },
    { 1.3f, PARS_MANUS_S, { 0.33f, 2.77f, 0.55f, -50.0f } },
    { 1.6f, PARS_MANUS_S, { 0.29f, 2.72f, 0.56f, -50.0f } },
    { 1.9f, PARS_MANUS_S, { 0.33f, 2.77f, 0.55f, -50.0f } },
    { 2.5f, PARS_MANUS_S, { 0.30f, 2.74f, 0.56f, -50.0f } },
    { 3.2f, PARS_MANUS_S, { 0.55f, 1.85f, 0.35f, -15.0f } },
    { 0.8f, PARS_TRUNCUS, { 7.0f, 4.0f, 0.0f, 0.0f } },
    { 2.5f, PARS_TRUNCUS, { 7.0f, 4.0f, 0.0f, 0.0f } },
    { 3.1f, PARS_TRUNCUS, { -2.0f, 0.0f, 0.0f, 0.0f } },
    { 0.8f, PARS_CAPUT, { 13.0f, 8.0f, 5.0f, 0.0f } },
    { 1.3f, PARS_CAPUT, { 9.0f, 8.0f, 7.0f, 0.0f } },
    { 1.6f, PARS_CAPUT, { 15.0f, 8.0f, 4.0f, 0.0f } },
    { 1.9f, PARS_CAPUT, { 9.0f, 8.0f, 7.0f, 0.0f } },
    { 2.5f, PARS_CAPUT, { 11.0f, 6.0f, 4.0f, 0.0f } },
    { 3.1f, PARS_CAPUT, { -10.0f, 0.0f, 0.0f, 0.0f } },
    { 3.5f, PARS_CAPUT, { 8.0f, 0.0f, 0.0f, 0.0f } },
    { 3.8f, PARS_CAPUT, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 4.1f, PARS_CAPUT, { 6.0f, 0.0f, 0.0f, 0.0f } },
    FINIS
};

/* manu in coxa pede pulsat: quando imus? */
hic_manens constans HerosNota PROCYON_PEDE_PULSAT[] = {
    { 0.7f, PARS_MANUS_S, { 0.60f, 1.58f, 0.02f, -20.0f } },
    { 4.3f, PARS_MANUS_S, { 0.60f, 1.58f, 0.02f, -20.0f } },
    { 0.7f, PARS_PELVIS, { 0.05f, -0.02f, 0.0f, 0.0f } },
    { 4.4f, PARS_PELVIS, { 0.05f, -0.02f, 0.0f, 0.0f } },
    { 0.7f, PARS_TRUNCUS, { -2.0f, 6.0f, 4.0f, 0.0f } },
    { 4.4f, PARS_TRUNCUS, { -2.0f, 6.0f, 4.0f, 0.0f } },
    { 0.7f, PARS_CAPUT, { 2.0f, -8.0f, 8.0f, 0.0f } },
    { 1.8f, PARS_CAPUT, { 2.0f, -8.0f, 8.0f, 0.0f } },
    { 2.3f, PARS_CAPUT, { -4.0f, 26.0f, 6.0f, 0.0f } },
    { 3.2f, PARS_CAPUT, { -4.0f, 26.0f, 6.0f, 0.0f } },
    { 3.7f, PARS_CAPUT, { 3.0f, -4.0f, 9.0f, 0.0f } },
    { 4.4f, PARS_CAPUT, { 3.0f, -4.0f, 9.0f, 0.0f } },
    { 0.8f, PARS_PES_D, { -0.27f, 0.18f, 0.12f, 0.0f } },
    { 1.0f, PARS_PES_D, { -0.27f, 0.19f, 0.12f, -24.0f } },
    { 1.15f, PARS_PES_D, { -0.27f, 0.18f, 0.12f, 0.0f } },
    { 1.5f, PARS_PES_D, { -0.27f, 0.19f, 0.12f, -24.0f } },
    { 1.65f, PARS_PES_D, { -0.27f, 0.18f, 0.12f, 0.0f } },
    { 2.0f, PARS_PES_D, { -0.27f, 0.19f, 0.12f, -24.0f } },
    { 2.15f, PARS_PES_D, { -0.27f, 0.18f, 0.12f, 0.0f } },
    { 2.9f, PARS_PES_D, { -0.27f, 0.18f, 0.12f, 0.0f } },
    { 3.1f, PARS_PES_D, { -0.27f, 0.19f, 0.12f, -24.0f } },
    { 3.25f, PARS_PES_D, { -0.27f, 0.18f, 0.12f, 0.0f } },
    { 3.6f, PARS_PES_D, { -0.27f, 0.19f, 0.12f, -24.0f } },
    { 3.75f, PARS_PES_D, { -0.27f, 0.18f, 0.12f, 0.0f } },
    FINIS
};

/* stans obdormit, caput cadit, subito expergiscitur */
hic_manens constans HerosNota FUNGUS_DORMITAT[] = {
    { 1.0f, PARS_CAPUT, { 8.0f, 4.0f, 2.0f, 0.0f } },
    { 1.7f, PARS_CAPUT, { 4.0f, 4.0f, 2.0f, 0.0f } },
    { 3.0f, PARS_CAPUT, { 20.0f, 6.0f, 8.0f, 0.0f } },
    { 3.6f, PARS_CAPUT, { 17.0f, 6.0f, 8.0f, 0.0f } },
    { 4.8f, PARS_CAPUT, { 32.0f, 6.0f, 12.0f, 0.0f } },
    { 5.0f, PARS_CAPUT, { -14.0f, 0.0f, 0.0f, 0.0f } },
    { 5.35f, PARS_CAPUT, { -10.0f, 0.0f, 0.0f, 0.0f } },
    { 5.55f, PARS_CAPUT, { -4.0f, 16.0f, 0.0f, 0.0f } },
    { 5.75f, PARS_CAPUT, { -4.0f, -16.0f, 0.0f, 0.0f } },
    { 5.95f, PARS_CAPUT, { -2.0f, 10.0f, 0.0f, 0.0f } },
    { 6.2f, PARS_CAPUT, { 0.0f, -4.0f, 0.0f, 0.0f } },
    { 1.0f, PARS_TRUNCUS, { 3.0f, 0.0f, 1.0f, 0.0f } },
    { 3.0f, PARS_TRUNCUS, { 9.0f, 0.0f, 4.0f, 0.0f } },
    { 4.8f, PARS_TRUNCUS, { 15.0f, 0.0f, 7.0f, 0.0f } },
    { 5.0f, PARS_TRUNCUS, { -8.0f, 0.0f, 0.0f, 0.0f } },
    { 5.4f, PARS_TRUNCUS, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 6.2f, PARS_TRUNCUS, { 1.0f, 0.0f, 1.0f, 0.0f } },
    { 1.0f, PARS_PELVIS, { 0.0f, -0.02f, 0.0f, 0.0f } },
    { 3.0f, PARS_PELVIS, { 0.02f, -0.07f, 0.0f, 0.0f } },
    { 4.8f, PARS_PELVIS, { 0.04f, -0.12f, 0.02f, 0.0f } },
    { 5.0f, PARS_PELVIS, { 0.0f, 0.02f, -0.02f, 0.0f } },
    { 5.4f, PARS_PELVIS, { 0.0f, -0.02f, 0.0f, 0.0f } },
    { 1.0f, PARS_MANUS_S, { 0.52f, 1.68f, 0.20f, -10.0f } },
    { 4.8f, PARS_MANUS_S, { 0.50f, 1.60f, 0.26f, 0.0f } },
    { 5.05f, PARS_MANUS_S, { 0.88f, 2.00f, 0.25f, -30.0f } },
    { 5.4f, PARS_MANUS_S, { 0.80f, 1.90f, 0.25f, -25.0f } },
    { 6.2f, PARS_MANUS_S, { 0.54f, 1.72f, 0.20f, -10.0f } },
    FINIS
};

/* a pede in pedem laete librat */
hic_manens constans HerosNota FUNGUS_LIBRAT[] = {
    { 0.5f, PARS_PELVIS, { 0.09f, -0.05f, 0.0f, 0.0f } },
    { 0.9f, PARS_PELVIS, { 0.10f, 0.0f, 0.0f, 0.0f } },
    { 1.3f, PARS_PELVIS, { -0.09f, -0.05f, 0.0f, 0.0f } },
    { 1.7f, PARS_PELVIS, { -0.10f, 0.0f, 0.0f, 0.0f } },
    { 2.1f, PARS_PELVIS, { 0.09f, -0.05f, 0.0f, 0.0f } },
    { 2.5f, PARS_PELVIS, { 0.10f, 0.0f, 0.0f, 0.0f } },
    { 2.9f, PARS_PELVIS, { -0.09f, -0.05f, 0.0f, 0.0f } },
    { 3.3f, PARS_PELVIS, { -0.10f, 0.0f, 0.0f, 0.0f } },
    { 3.8f, PARS_PELVIS, { 0.0f, -0.03f, 0.0f, 0.0f } },
    { 0.8f, PARS_TRUNCUS, { 0.0f, 6.0f, -7.0f, 0.0f } },
    { 1.6f, PARS_TRUNCUS, { 0.0f, -6.0f, 7.0f, 0.0f } },
    { 2.4f, PARS_TRUNCUS, { 0.0f, 6.0f, -7.0f, 0.0f } },
    { 3.2f, PARS_TRUNCUS, { 0.0f, -6.0f, 7.0f, 0.0f } },
    { 0.8f, PARS_CAPUT, { -4.0f, 0.0f, 9.0f, 0.0f } },
    { 1.6f, PARS_CAPUT, { -4.0f, 0.0f, -9.0f, 0.0f } },
    { 2.4f, PARS_CAPUT, { -4.0f, 0.0f, 9.0f, 0.0f } },
    { 3.2f, PARS_CAPUT, { -4.0f, 0.0f, -9.0f, 0.0f } },
    { 0.8f, PARS_MANUS_S, { 0.86f, 1.86f, 0.15f, -25.0f } },
    { 1.6f, PARS_MANUS_S, { 0.66f, 1.66f, 0.20f, -10.0f } },
    { 2.4f, PARS_MANUS_S, { 0.86f, 1.86f, 0.15f, -25.0f } },
    { 3.2f, PARS_MANUS_S, { 0.66f, 1.66f, 0.20f, -10.0f } },
    { 1.0f, PARS_PES_S, { 0.27f, 0.18f, -0.03f, 0.0f } },
    { 1.6f, PARS_PES_S, { 0.28f, 0.26f, -0.03f, 0.0f } },
    { 2.0f, PARS_PES_S, { 0.27f, 0.18f, -0.03f, 0.0f } },
    { 2.8f, PARS_PES_S, { 0.27f, 0.18f, -0.03f, 0.0f } },
    { 3.3f, PARS_PES_S, { 0.28f, 0.26f, -0.03f, 0.0f } },
    { 3.7f, PARS_PES_S, { 0.27f, 0.18f, -0.03f, 0.0f } },
    { 0.5f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 0.85f, PARS_PES_D, { -0.28f, 0.26f, 0.08f, 0.0f } },
    { 1.2f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 2.0f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 2.45f, PARS_PES_D, { -0.28f, 0.26f, 0.08f, 0.0f } },
    { 2.9f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    FINIS
};

/* auribus erectis auscultat, pede ter tundit */
hic_manens constans HerosNota CUNICULA_AUSCULTAT[] = {
    { 0.5f, PARS_CAPUT, { -10.0f, 0.0f, 0.0f, 0.0f } },
    { 1.3f, PARS_CAPUT, { -10.0f, 0.0f, 0.0f, 0.0f } },
    { 1.7f, PARS_CAPUT, { -8.0f, 24.0f, 10.0f, 0.0f } },
    { 2.5f, PARS_CAPUT, { -8.0f, 24.0f, 10.0f, 0.0f } },
    { 2.9f, PARS_CAPUT, { -6.0f, -4.0f, 0.0f, 0.0f } },
    { 4.1f, PARS_CAPUT, { -4.0f, -4.0f, 0.0f, 0.0f } },
    { 0.5f, PARS_TRUNCUS, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 1.3f, PARS_TRUNCUS, { -4.0f, 0.0f, 0.0f, 0.0f } },
    { 1.7f, PARS_TRUNCUS, { 2.0f, 10.0f, 0.0f, 0.0f } },
    { 2.5f, PARS_TRUNCUS, { 2.0f, 10.0f, 0.0f, 0.0f } },
    { 2.9f, PARS_TRUNCUS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 1.0f, PARS_MANUS_S, { 0.52f, 1.70f, 0.20f, -10.0f } },
    { 1.7f, PARS_MANUS_S, { 0.44f, 2.70f, 0.28f, -30.0f } },
    { 2.5f, PARS_MANUS_S, { 0.44f, 2.70f, 0.28f, -30.0f } },
    { 3.1f, PARS_MANUS_S, { 0.52f, 1.72f, 0.20f, -10.0f } },
    { 2.8f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 2.95f, PARS_PES_D, { -0.27f, 0.30f, 0.08f, -14.0f } },
    { 3.05f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 3.25f, PARS_PES_D, { -0.27f, 0.30f, 0.08f, -14.0f } },
    { 3.35f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    { 3.55f, PARS_PES_D, { -0.27f, 0.30f, 0.08f, -14.0f } },
    { 3.65f, PARS_PES_D, { -0.27f, 0.18f, 0.08f, 0.0f } },
    FINIS
};

/* stolam hinc illinc agitat, deinde genua flectit */
hic_manens constans HerosNota CUNICULA_STOLAM_AGITAT[] = {
    { 0.6f, PARS_MANUS_S, { 0.72f, 1.52f, 0.16f, -20.0f } },
    { 4.3f, PARS_MANUS_S, { 0.72f, 1.52f, 0.16f, -20.0f } },
    { 0.7f, PARS_VOLUTIO, { 0.0f, 18.0f, 0.0f, 0.0f } },
    { 1.2f, PARS_VOLUTIO, { 0.0f, -18.0f, 0.0f, 0.0f } },
    { 1.7f, PARS_VOLUTIO, { 0.0f, 18.0f, 0.0f, 0.0f } },
    { 2.2f, PARS_VOLUTIO, { 0.0f, -18.0f, 0.0f, 0.0f } },
    { 2.7f, PARS_VOLUTIO, { 0.0f, 6.0f, 0.0f, 0.0f } },
    { 4.3f, PARS_VOLUTIO, { 0.0f, 4.0f, 0.0f, 0.0f } },
    { 0.7f, PARS_PELVIS, { 0.05f, 0.0f, 0.0f, 0.0f } },
    { 1.2f, PARS_PELVIS, { -0.05f, 0.0f, 0.0f, 0.0f } },
    { 1.7f, PARS_PELVIS, { 0.05f, 0.0f, 0.0f, 0.0f } },
    { 2.2f, PARS_PELVIS, { -0.05f, 0.0f, 0.0f, 0.0f } },
    { 2.7f, PARS_PELVIS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 3.3f, PARS_PELVIS, { 0.0f, -0.20f, -0.03f, 0.0f } },
    { 3.7f, PARS_PELVIS, { 0.0f, -0.20f, -0.03f, 0.0f } },
    { 4.3f, PARS_PELVIS, { 0.0f, -0.01f, 0.0f, 0.0f } },
    { 0.7f, PARS_TRUNCUS, { 0.0f, -10.0f, 0.0f, 0.0f } },
    { 1.2f, PARS_TRUNCUS, { 0.0f, 10.0f, 0.0f, 0.0f } },
    { 1.7f, PARS_TRUNCUS, { 0.0f, -10.0f, 0.0f, 0.0f } },
    { 2.2f, PARS_TRUNCUS, { 0.0f, 10.0f, 0.0f, 0.0f } },
    { 2.7f, PARS_TRUNCUS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 3.3f, PARS_TRUNCUS, { 13.0f, 0.0f, 0.0f, 0.0f } },
    { 3.7f, PARS_TRUNCUS, { 13.0f, 0.0f, 0.0f, 0.0f } },
    { 4.3f, PARS_TRUNCUS, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 0.7f, PARS_CAPUT, { 2.0f, -8.0f, 5.0f, 0.0f } },
    { 1.2f, PARS_CAPUT, { 2.0f, 8.0f, -5.0f, 0.0f } },
    { 1.7f, PARS_CAPUT, { 2.0f, -8.0f, 5.0f, 0.0f } },
    { 2.2f, PARS_CAPUT, { 2.0f, 8.0f, -5.0f, 0.0f } },
    { 2.7f, PARS_CAPUT, { 0.0f, 0.0f, 0.0f, 0.0f } },
    { 3.3f, PARS_CAPUT, { 12.0f, 0.0f, 4.0f, 0.0f } },
    { 3.7f, PARS_CAPUT, { 12.0f, 0.0f, 4.0f, 0.0f } },
    { 4.3f, PARS_CAPUT, { -2.0f, 0.0f, 0.0f, 0.0f } },
    FINIS
};

hic_manens constans HerosOtium VULPES[] = {
    { "prospicit", 5.6f, VULPES_PROSPICIT },
    { "extendit", 4.6f, VULPES_EXTENDIT }
};

hic_manens constans HerosOtium PROCYON[] = {
    { "vitra_aptat", 4.8f, PROCYON_VITRA_APTAT },
    { "pede_pulsat", 5.2f, PROCYON_PEDE_PULSAT }
};

hic_manens constans HerosOtium FUNGUS[] = {
    { "dormitat", 7.0f, FUNGUS_DORMITAT },
    { "librat", 4.4f, FUNGUS_LIBRAT }
};

hic_manens constans HerosOtium CUNICULA[] = {
    { "auscultat", 4.8f, CUNICULA_AUSCULTAT },
    { "stolam_agitat", 5.0f, CUNICULA_STOLAM_AGITAT }
};

hic_manens constans structura {
     constans character* genus;
    constans HerosOtium* otia;
                    i32  numerus;
} GENERA[] = {
    { "vulpes", VULPES, (i32)(magnitudo(VULPES)
        / magnitudo(VULPES[0])) },
    { "procyon", PROCYON, (i32)(magnitudo(PROCYON)
        / magnitudo(PROCYON[0])) },
    { "fungus", FUNGUS, (i32)(magnitudo(FUNGUS)
        / magnitudo(FUNGUS[0])) },
    { "cunicula", CUNICULA, (i32)(magnitudo(CUNICULA)
        / magnitudo(CUNICULA[0])) }
};

#define GENERUM  ((i32)(magnitudo(GENERA) / magnitudo(GENERA[0])))

interior b32
_idem (
    constans character* titulus,
    constans character* quid,
                   i32  longitudo)
{
    redde (i32)strlen(titulus) == longitudo && memcmp(titulus, quid,
        (memoriae_index)longitudo) == ZEPHYRUM;
}

constans HerosOtium*
heros_otium_invenire (
    constans character* titulus,
                   i32  longitudo)
{
    i32 punctum = ZEPHYRUM;
    i32 g;
    i32 k;

    dum (punctum < longitudo && titulus[punctum] != '.')
    {
        punctum++;
    }
    per (g = ZEPHYRUM; punctum < longitudo && g < GENERUM; g++)
    {
        per (k = ZEPHYRUM; k < GENERA[g].numerus; k++)
        {
            si (   _idem(GENERA[g].genus, titulus, punctum)
                && _idem(GENERA[g].otia[k].titulus, titulus + punctum
                    + I, longitudo - punctum - I))
            {
                redde &GENERA[g].otia[k];
            }
        }
    }
    redde NIHIL;
}

constans HerosOtium*
heros_otia_generis (
    constans character* genus,
                   i32* numerus)
{
    i32 g;

    per (g = ZEPHYRUM; g < GENERUM; g++)
    {
        si (strcmp(GENERA[g].genus, genus) == ZEPHYRUM)
        {
            *numerus = GENERA[g].numerus;
            redde GENERA[g].otia;
        }
    }
    *numerus = ZEPHYRUM;
    redde NIHIL;
}
