/* probatio_harena_vorago_voces.c - quid creaturae de foramine dicant:
 * quisque suo tempore, non omnes simul, limaces cogitant */

#include "latina.h"
#include "credo.h"
#include "delineare_mandata.h"
#include "harena_scriptura.h"
#include "harena_vorago.h"
#include "harena_vorago_voces.h"
#include "piscina.h"
#include "pugna.h"
#include "tabula_pixelorum.h"
#include <string.h>

#define GRADUS_MAXIMI  9000u
#define LINEA_MAXIMA   XVI      /* litterae: bulla in schirmo capitur */

nomen structura {
     HarenaVorago vorago;
            Pugna pugna;
       PugnaMores mores;
    PugnaVoluntas v[PUGNA_ATHLETAE];
} Res;

interior Res*
_parare (
    CredoContextus* c,
               i64  semen)
{
    Res* r = (Res*)piscina_allocare_ordinatum(c->piscina, magnitudo(*r),
        VIII);

    memset(r, ZEPHYRUM, magnitudo(*r));
    r->mores = pugna_mores_ordinarii();
    pugna_incipere(&r->pugna, &r->mores, 16.0f, 12.0f, I, XI);
    CREDO_VERUM(harena_vorago_incipere(&r->vorago, &r->pugna,
        &r->mores, semen, IV));
    redde r;
}

/* per solum totum: omnes causae audiuntur, bullae numquam inter se
 * operiuntur cum nascuntur, textus breves sunt */
interior vacuum
_sectio_solum_totum (
    CredoContextus* c)
{
    Res* r = _parare(c, II);
    i32  auditae[HARENA_VOX_CAUSAE];
    i32  novae      = ZEPHYRUM;
    i32  gigantis   = ZEPHYRUM;
    i32  cogitatae  = ZEPHYRUM;
    i32  n;
    i32  k;

    memset(auditae, ZEPHYRUM, magnitudo(auditae));
    per (n = ZEPHYRUM; n < GRADUS_MAXIMI
        && !harena_vorago_peractum(&r->vorago); n++)
    {
        r->v[ZEPHYRUM] = harena_vorago_automaton(&r->vorago, &r->pugna,
            ZEPHYRUM);
        harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores, NIHIL,
            r->v);
        per (k = ZEPHYRUM; k < HARENA_VOCES; k++)
        {
            constans HarenaVox* vox = &r->vorago.voces.singulae[k];
            constans character* t;
                           i32  longitudo = ZEPHYRUM;

            si (!vox->adest || vox->gradus > ZEPHYRUM)
            {
                perge;
            }
            novae++;
            auditae[vox->causa]++;
            gigantis += vox->loquens
                >= HARENA_VOX_GIGANTIS ? I : ZEPHYRUM;
            cogitatae += vox->cogitat ? I : ZEPHYRUM;
            CREDO_NON_NIHIL(vox->textus);
            CREDO_VERUM(vox->y > 0.5f);
            per (t = vox->textus; *t; t++)
            {
                longitudo = *t == '|' ? ZEPHYRUM : longitudo + I;
                CREDO_VERUM(longitudo <= LINEA_MAXIMA);
            }
        }
    }
    CREDO_VERUM(harena_vorago_peractum(&r->vorago));
    CREDO_VERUM(auditae[HARENA_VOX_NOTAT] > ZEPHYRUM);
    CREDO_VERUM(auditae[HARENA_VOX_CRESCIT] > ZEPHYRUM);
    CREDO_VERUM(auditae[HARENA_VOX_RES] > ZEPHYRUM);
    CREDO_VERUM(auditae[HARENA_VOX_TIMET] > ZEPHYRUM);
    CREDO_VERUM(auditae[HARENA_VOX_AMICUS] > ZEPHYRUM);
    CREDO_VERUM(auditae[HARENA_VOX_CADIT] > ZEPHYRUM);
    CREDO_VERUM(gigantis > I);
    CREDO_VERUM(cogitatae > ZEPHYRUM && cogitatae < novae);
    /* sermo, non clamor perpetuus */
    CREDO_VERUM(novae < n / XL);
    harena_vorago_dimittere(&r->vorago);
}

/* foramen iuxta creaturam quiescens: haec miratur, non fugit */
interior vacuum
_sectio_curiosa (
    CredoContextus* c)
{
                  Res* r = _parare(c, III);
    HarenaVoragoVoces  voces;
      HarenaVocesVisa  visa;
        PugnaCreatura* creatura;
                  i32  sedes;
                  i32  k;
                  b32  mirata = FALSUM;

    per (sedes = ZEPHYRUM; r->vorago.camera.res[sedes].genus
        != HARENA_RES_SPORA; sedes++)
    {
        CREDO_VERUM(sedes + I < r->vorago.camera.numerus);
    }
    creatura = &r->pugna.creaturae[r->vorago.camera.creaturae[sedes]];
    memset(&visa, ZEPHYRUM, magnitudo(visa));
    visa.scaena   = &r->vorago.camera;
    visa.pugna    = &r->pugna;
    visa.in_solo  = VERUM;
    visa.radius   = 0.5f;
    visa.x        = creatura->x + 3.0f;
    visa.z        = creatura->z;
    harena_voces_incipere(&voces, I);
    per (k = ZEPHYRUM; k < M; k++)
    {
        i32 j;

        harena_voces_gradi(&voces, &visa);
        per (j = ZEPHYRUM; j < HARENA_VOCES; j++)
        {
            mirata |= voces.singulae[j].adest
                && voces.singulae[j].loquens == sedes
                && voces.singulae[j].causa == HARENA_VOX_MANET;
        }
    }
    CREDO_VERUM(mirata);
    /* foramen semper movens numquam mirantur */
    harena_voces_incipere(&voces, I);
    per (k = ZEPHYRUM; k < M; k++)
    {
        i32 j;

        visa.x += k & I ? 0.05f : -0.05f;
        harena_voces_gradi(&voces, &visa);
        per (j = ZEPHYRUM; j < HARENA_VOCES; j++)
        {
            CREDO_FALSUM(voces.singulae[j].adest
                && voces.singulae[j].causa == HARENA_VOX_MANET);
        }
    }
    harena_vorago_dimittere(&r->vorago);
}

interior i32
_tincta (
    constans TabulaPixelorum* t)
{
    i32 numerus = ZEPHYRUM;
    i32 k;

    per (k = ZEPHYRUM; k < t->latitudo * t->altitudo; k++)
    {
        numerus += t->pixela[k] != ZEPHYRUM;
    }
    redde numerus;
}

/* bulla ubique in tabula manet, longe extra eam non pingitur */
interior vacuum
_sectio_bulla (
    CredoContextus* c)
{
    HarenaScriptura s;
          HarenaVox vox;
                i32 plena;
                s32 x;
                s32 y;

    memset(&s, ZEPHYRUM, magnitudo(s));
    memset(&vox, ZEPHYRUM, magnitudo(vox));
    s.piscina    = c->piscina;
    s.tabula     = tabula_pixelorum_creare_nuda(c->piscina,
        HARENA_SCRIPTURAE_LATITUDO, HARENA_SCRIPTURAE_ALTITUDO);
    vox.adest   = VERUM;
    vox.textus  = "Grandma's|vase!";
    vox.gradus  = XX;
    tabula_pixelorum_vacare(s.tabula, ZEPHYRUM);
    harena_scriptura_vocem(&s, &vox, 160, 90);
    plena = _tincta(s.tabula);
    CREDO_VERUM(plena > M);
    per (y = -60; y <= 240; y += 60)
    {
        per (x = -60; x <= 380; x += 40)
        {
            tabula_pixelorum_vacare(s.tabula, ZEPHYRUM);
            harena_scriptura_vocem(&s, &vox, x, y);
            CREDO_AEQUALIS_I32(_tincta(s.tabula), plena);
        }
    }
    tabula_pixelorum_vacare(s.tabula, ZEPHYRUM);
    harena_scriptura_vocem(&s, &vox, 500, 90);
    CREDO_AEQUALIS_I32(_tincta(s.tabula), ZEPHYRUM);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "solum_totum", _sectio_solum_totum, NIHIL, NIHIL, NIHIL, NIHIL },
    { "curiosa", _sectio_curiosa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bulla", _sectio_bulla, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_vorago_voces", SECTIONES);
}
