/* probatio_harena_vorago_voces.c - quid creaturae de foramine dicant:
 * quisque suo tempore, non omnes simul, limaces cogitant */

#include "latina.h"
#include "credo.h"
#include "delineare_mandata.h"
#include "harena_scriptura.h"
#include "harena_vorago.h"
#include "harena_vorago_sermones.h"
#include "harena_vorago_voces.h"
#include "piscina.h"
#include "pugna.h"
#include "tabula_pixelorum.h"
#include <string.h>

#define GRADUS_MAXIMI  9000u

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
                CREDO_VERUM(longitudo <= HARENA_SERMONIS_LITTERAE);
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

/* tabula ipsa: bullae capiunt, causae verae, nulla bis scripta */
interior vacuum
_sectio_tabula (
    CredoContextus* c)
{
                i32  numerus;
     constans Sermo* tabula = harena_vorago_sermones(&numerus);
                i32  k;

    (vacuum)c;
    CREDO_VERUM(numerus > CD && numerus <= SERMONES_MAXIMI);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        i32 pars;
        i32 j;

        CREDO_VERUM(tabula[k].quis && tabula[k].causa
            < HARENA_VOX_CAUSAE);
        CREDO_VERUM(tabula[k].res == SERMONES_RES_NULLA
            || tabula[k].res < HARENA_RES_GENERA);
        CREDO_NON_NIHIL(tabula[k].partes[ZEPHYRUM]);
        CREDO_AEQUALIS_I32(tabula[k].partes[I] != NIHIL,
            tabula[k].respondet != ZEPHYRUM);
        per (pars = ZEPHYRUM; pars < SERMONES_PARTES
            && tabula[k].partes[pars]; pars++)
        {
            constans character* t;
                           i32  longitudo = ZEPHYRUM;
                           i32  linearum  = I;

            per (t = tabula[k].partes[pars]; *t; t++)
            {
                linearum   += *t == '|' ? I : ZEPHYRUM;
                longitudo   = *t == '|' ? ZEPHYRUM : longitudo + I;
                CREDO_VERUM(longitudo <= HARENA_SERMONIS_LITTERAE);
            }
            CREDO_VERUM(longitudo > ZEPHYRUM && linearum <= III);
        }
        per (j = ZEPHYRUM; j < k; j++)
        {
            CREDO_VERUM(tabula[j].quis != tabula[k].quis
                || tabula[j].respondet || tabula[k].respondet
                || strcmp(tabula[j].partes[ZEPHYRUM],
                tabula[k].partes[ZEPHYRUM]) != ZEPHYRUM);
        }
    }
}

/* duo sola deinceps: nihil iterum auditur, colloquia finiuntur */
interior vacuum
_sectio_recentes (
    CredoContextus* c)
{
                 Res* r = _parare(c, V);
                 i32  numerus;
      constans Sermo* tabula = harena_vorago_sermones(&numerus);
                 b32* audita = (b32*)piscina_allocare(c->piscina,
                     numerus * magnitudo(b32));
                 i32  responsa = ZEPHYRUM;
                 i32  s;

    memset(audita, ZEPHYRUM, numerus * magnitudo(b32));
    per (s = ZEPHYRUM; s < II; s++)
    {
        i32 n;

        CREDO_VERUM(harena_vorago_incipere(&r->vorago, &r->pugna,
            &r->mores, V, s ? X : IV));
        per (n = ZEPHYRUM; n < GRADUS_MAXIMI
            && !harena_vorago_peractum(&r->vorago); n++)
        {
            i32 k;

            r->v[ZEPHYRUM] = harena_vorago_automaton(&r->vorago,
                &r->pugna, ZEPHYRUM);
            harena_vorago_gradi(&r->vorago, &r->pugna, &r->mores,
                NIHIL, r->v);
            per (k = ZEPHYRUM; k < HARENA_VOCES; k++)
            {
                constans HarenaVox* vox = &r->vorago.voces.singulae[k];
                               i32  j;

                per (j = ZEPHYRUM; vox->adest && !vox->gradus
                    && j < numerus; j++)
                {
                    si (vox->textus == tabula[j].partes[I])
                    {
                        responsa++;
                        frange;
                    }
                    si (vox->textus == tabula[j].partes[ZEPHYRUM])
                    {
                        CREDO_FALSUM(audita[j]);
                        audita[j] = VERUM;
                        frange;
                    }
                }
            }
        }
    }
    CREDO_VERUM(responsa > ZEPHYRUM);
    harena_vorago_dimittere(&r->vorago);
}

/* foramen iuxta creaturam quiescens: haec miratur, non fugit */
interior vacuum
_sectio_curiosa (
    CredoContextus* c)
{
                  Res* r = _parare(c, III);
    HarenaVoragoVoces  voces;
      SermonesMemoria  memoria;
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
    memset(&memoria, ZEPHYRUM, magnitudo(memoria));
    memset(&visa, ZEPHYRUM, magnitudo(visa));
    visa.scaena   = &r->vorago.camera;
    visa.pugna    = &r->pugna;
    visa.in_solo  = VERUM;
    visa.radius   = 0.5f;
    visa.x        = creatura->x + 3.0f;
    visa.z        = creatura->z;
    harena_voces_incipere(&voces, &memoria, I);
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
    harena_voces_incipere(&voces, &memoria, I);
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
    { "tabula", _sectio_tabula, NIHIL, NIHIL, NIHIL, NIHIL },
    { "recentes", _sectio_recentes, NIHIL, NIHIL, NIHIL, NIHIL },
    { "curiosa", _sectio_curiosa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "bulla", _sectio_bulla, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena_vorago_voces", SECTIONES);
}
