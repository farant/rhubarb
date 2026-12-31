/* probatio_harena.c - harena sine fenestra: conclave, acta cursus,
 * mores visus, tabella numerorum */

#include "latina.h"
#include "constitutio.h"
#include "constitutio_tabella.h"
#include "delineare_mandata.h"
#include "harena_acta.h"
#include "telum.h"
#include "harena_sonus.h"
#include "harena_conclave.h"
#include "harena_mores.h"
#include "personae_ludi.h"
#include "piscina.h"
#include "pugna.h"
#include "pugna_automaton.h"
#include "pugna_constitutio.h"
#include "credo.h"
#include <stdio.h>
#include <string.h>

#define GRADUS  MD

interior vacuum
_sectio_conclave (
    CredoContextus* c)
{
                       Pugna  p;
                  PugnaMores  m = pugna_mores_ordinarii();
                         i32  numerus;
      constans HarenaColumna* columnae;
                         i32  k;

    (vacuum)c;
    CREDO_GRADUS("columnae intra muros, longe ab athleta incipiente");
    columnae = harena_conclavis_columnae(&numerus);
    harena_conclave_incipere(&p, &m, I, I);
    CREDO_AEQUALIS_I32(p.capsarum, V + numerus);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        f32 x = columnae[k].x < 0.0f ? -columnae[k].x : columnae[k].x;
        f32 z = columnae[k].z < 0.0f ? -columnae[k].z : columnae[k].z;

        CREDO_VERUM(x + columnae[k].latus < HARENAE_LATITUDO * 0.5f);
        CREDO_VERUM(z + columnae[k].latus < HARENAE_PROFUNDITAS * 0.5f);
        CREDO_VERUM(x + z > 3.0f);
    }
}

interior vacuum
_sectio_acta (
    CredoContextus* c)
{
         ActaLudi acta;
         ActaLudi lecta;
            Pugna prima;
            Pugna altera;
       PugnaMores m = pugna_mores_ordinarii();
    PugnaVoluntas v[PUGNA_ATHLETAE];
    PugnaVoluntas w[PUGNA_ATHLETAE];
    PugnaVoluntas ultima;
   IactusVoluntas iactus[PUGNA_ATHLETAE];
   IactusVoluntas lecti[PUGNA_ATHLETAE];
              b32 petunt[PUGNA_ATHLETAE];
              i32 k;
              i32 iteratae = ZEPHYRUM;

    CREDO_GRADUS("cursus scriptus et lectus eundem finem habet");
    memset(v, ZEPHYRUM, magnitudo(v));
    memset(&ultima, ZEPHYRUM, magnitudo(ultima));
    CREDO_VERUM(harena_acta_creare(&acta, c->piscina));
    harena_conclave_incipere(&prima, &m, I, XVII);
    per (k = ZEPHYRUM; k < GRADUS; k++)
    {
        v[ZEPHYRUM] = harena_acta_voluntas(pugna_automaton_voluntas(
            &prima, ZEPHYRUM));
        si (!harena_acta_addere(&acta, v, NIHIL, NIHIL))
        {
            CREDO_VERUM(FALSUM);
            redde;
        }
        pugna_gradi(&prima, &m, v, PUGNA_DT);
    }
    CREDO_VERUM(harena_acta_legere(&lecta, harena_acta_scribere(&acta,
        c->piscina), c->piscina));
    harena_conclave_incipere(&altera, &m, I, XVII);
    dum (harena_acta_proxima(&lecta, v, NIHIL, NIHIL))
    {
        pugna_gradi(&altera, &m, v, PUGNA_DT);
        iteratae++;
    }
    CREDO_AEQUALIS_I32(iteratae, GRADUS);
    CREDO_AEQUALIS_I32(pugna_signatura(&altera),
        pugna_signatura(&prima));

    CREDO_GRADUS("acta unius axes duos, duorum quattuor habent");
    CREDO_AEQUALIS_I32(lecta.forma.axium, II);
    v[I].x       = -1.0f;
    v[I].saltus  = VERUM;
    CREDO_VERUM(harena_acta_addere(&acta, v, NIHIL, NIHIL));
    CREDO_VERUM(harena_acta_legere(&lecta, harena_acta_scribere(&acta,
        c->piscina), c->piscina));
    CREDO_AEQUALIS_I32(lecta.forma.axium, IV);
    dum (harena_acta_proxima(&lecta, w, NIHIL, NIHIL))
    {
        ultima = w[I];
    }
    CREDO_VERUM(ultima.x < -0.99f && ultima.saltus && !ultima.ictus);

    CREDO_GRADUS("iactus utriusque servatur; motus secundi manet");
    memset(iactus, ZEPHYRUM, magnitudo(iactus));
    iactus[ZEPHYRUM].x  = 0.5f;
    iactus[I].z         = -1.0f;
    iactus[I].iacit     = VERUM;
    CREDO_VERUM(harena_acta_addere(&acta, v, iactus, NIHIL));
    CREDO_VERUM(harena_acta_legere(&lecta, harena_acta_scribere(&acta,
        c->piscina), c->piscina));
    CREDO_AEQUALIS_I32(lecta.forma.axium, VIII);
    memset(iactus, ZEPHYRUM, magnitudo(iactus));
    dum (harena_acta_proxima(&lecta, w, lecti, NIHIL))
    {
        ultima = w[I];
        memcpy(iactus, lecti, magnitudo(iactus));
    }
    CREDO_VERUM(ultima.x < -0.99f && ultima.saltus);
    CREDO_VERUM(iactus[ZEPHYRUM].x > 0.49f && !iactus[ZEPHYRUM].iacit);
    CREDO_VERUM(iactus[I].z < -0.99f && iactus[I].iacit);

    CREDO_GRADUS("petitio foraminis servatur, cum iactu et ante eum");
    petunt[ZEPHYRUM]  = FALSUM;
    petunt[I]         = VERUM;
    CREDO_VERUM(harena_acta_addere(&acta, v, iactus, petunt));
    CREDO_VERUM(harena_acta_legere(&lecta, harena_acta_scribere(&acta,
        c->piscina), c->piscina));
    CREDO_AEQUALIS_I32(lecta.forma.axium, VIII);
    iteratae = ZEPHYRUM;
    dum (harena_acta_proxima(&lecta, w, lecti, petunt))
    {
        iteratae += petunt[I] && lecti[I].iacit ? I : ZEPHYRUM;
        CREDO_FALSUM(petunt[ZEPHYRUM]);
    }
    CREDO_AEQUALIS_I32(iteratae, I);

    CREDO_GRADUS("arcus in manu servatur; glans sine eo ut antea");
    iactus[ZEPHYRUM].telum = (i32)TELUM_ARCUS;
    CREDO_VERUM(harena_acta_addere(&acta, v, iactus, petunt));
    CREDO_VERUM(harena_acta_legere(&lecta, harena_acta_scribere(&acta,
        c->piscina), c->piscina));
    iteratae = ZEPHYRUM;
    dum (harena_acta_proxima(&lecta, w, lecti, petunt))
    {
        iteratae += lecti[ZEPHYRUM].telum == (i32)TELUM_ARCUS ? I
            : ZEPHYRUM;
        CREDO_AEQUALIS_I32(lecti[I].telum, (i32)TELUM_GLANS);
    }
    CREDO_AEQUALIS_I32(iteratae, I);
}

/* tabella ad nomen movetur */
interior b32
_eligere (
     ConstitutioTabella* t,
     constans character* titulus)
{
    ConstitutioDescriptio d;

    constitutio_tabella_movere(t, -M);
    per (;;)
    {
        i32 prior = t->electa;

        si (constitutio_describere(t->tabula, t->ansae[t->electa], &d)
            && chorda_aequalis_literis(d.titulus, titulus))
        {
            redde VERUM;
        }
        constitutio_tabella_movere(t, I);
        si (t->electa == prior)
        {
            redde FALSUM;
        }
    }
}

interior vacuum
_sectio_tabella (
    CredoContextus* c)
{
           Constitutio* tabula  = constitutio_creare(c->piscina);
            PugnaMores  m       = pugna_mores_ordinarii();
           HarenaMores  visus   = harena_mores_ordinarii();
    ConstitutioTabella  t;
      ConstitutioCausa  causa;
                   s32  vita    = m.limax_vita;
                   f32  prius   = m.celeritas;
                   b32  candor  = visus.candor;
                   i32  hic;
                   i32  k;

    causa.textus[ZEPHYRUM] = '\0';
    CREDO_VERUM(pugna_constitutio_instituere(tabula, &m, &causa));
    CREDO_VERUM(harena_mores_instituere(tabula, &visus, &causa));
    CREDO_FALSUM(constitutio_tabella_initiare(&t, tabula, "nemo"));
    CREDO_VERUM(constitutio_tabella_initiare(&t, tabula,
        "pugna harena"));
    CREDO_VERUM(t.inscriptiones == NIHIL);

    CREDO_GRADUS("numerus integer: gradus, fines, ordinarius");
    CREDO_VERUM(_eligere(&t, "pugna.limax.vita"));
    CREDO_VERUM(constitutio_tabella_mutare(&t, II, I, c->piscina));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_AEQUALIS_S32(m.limax_vita, vita + II);
    CREDO_VERUM(strcmp(t.mutata, "pugna.limax.vita 6") == ZEPHYRUM);
    CREDO_VERUM(constitutio_tabella_mutare(&t, -M, I, c->piscina));
    CREDO_FALSUM(constitutio_tabella_mutare(&t, -I, I, c->piscina));
    CREDO_VERUM(constitutio_tabella_ordinare(&t, I, c->piscina));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_AEQUALIS_S32(m.limax_vita, vita);

    CREDO_GRADUS("fractus: decem gradus sursum, decem deorsum");
    CREDO_VERUM(_eligere(&t, "pugna.celeritas"));
    per (k = ZEPHYRUM; k < X; k++)
    {
        CREDO_VERUM(constitutio_tabella_mutare(&t, I, I, c->piscina));
    }
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM(m.celeritas > prius);
    per (k = ZEPHYRUM; k < X; k++)
    {
        CREDO_VERUM(constitutio_tabella_mutare(&t, -I, I, c->piscina));
    }
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM(m.celeritas > prius - 0.0001f
        && m.celeritas < prius + 0.0001f);

    CREDO_GRADUS("veritas vertitur");
    CREDO_VERUM(_eligere(&t, "harena.candor"));
    CREDO_VERUM(constitutio_tabella_mutare(&t, I, I, c->piscina));
    (vacuum)constitutio_ligata_scribere(tabula, FALSUM);
    CREDO_VERUM(visus.candor != candor);

    CREDO_GRADUS("verba lusoris pinguntur; acta nomen commune servant");
    {
        hic_manens constans TabellaInscriptio VERBA[] = {
            { "harena.candor", "Flash", "no", "yes" }
        };
        TabulaPixelorum* ante  = tabula_pixelorum_creare_nuda(
            c->piscina, CCCXX, CLXXX);
        TabulaPixelorum* post  = tabula_pixelorum_creare_nuda(
            c->piscina, CCCXX, CLXXX);
        memoriae_index octeti  = (memoriae_index)CCCXX * CLXXX
            * magnitudo(i32);

        CREDO_NECESSE(ante && post);
        tabula_pixelorum_vacare(ante, ZEPHYRUM);
        tabula_pixelorum_vacare(post, ZEPHYRUM);
        constitutio_tabella_pingere(&t, ante, XVIII, XIII, c->piscina);
        constitutio_tabella_inscribere(&t, VERBA, I);
        constitutio_tabella_pingere(&t, post, XVIII, XIII, c->piscina);
        CREDO_VERUM(memcmp(ante->pixela, post->pixela, octeti)
            != ZEPHYRUM);
        constitutio_tabella_inscribere(&t, NIHIL, ZEPHYRUM);
        tabula_pixelorum_vacare(post, ZEPHYRUM);
        constitutio_tabella_pingere(&t, post, XVIII, XIII, c->piscina);
        CREDO_VERUM(memcmp(ante->pixela, post->pixela, octeti)
            == ZEPHYRUM);
        CREDO_VERUM(strncmp(t.mutata, "harena.candor ", XIV)
            == ZEPHYRUM);
    }

    CREDO_GRADUS("saltus inter partes");
    CREDO_VERUM(_eligere(&t, "pugna.limax.vita"));
    hic = t.electa;
    constitutio_tabella_saltare(&t, I);
    CREDO_VERUM(t.electa > hic + I);
    constitutio_tabella_saltare(&t, -I);
    CREDO_VERUM(t.electa <= hic);
    constitutio_destruere(tabula);
}

interior vacuum
_sectio_personae (
    CredoContextus* c)
{
         Constitutio* tabula  = constitutio_creare(c->piscina);
         HarenaMores  visus   = harena_mores_ordinarii();
    ConstitutioCausa  causa;
                 i32  k;

    causa.textus[ZEPHYRUM] = '\0';
    CREDO_VERUM(harena_mores_instituere(tabula, &visus, &causa));
    CREDO_NIHIL(persona_ludi(PERSONAE_LUDI));
    CREDO_AEQUALIS_I32(personam_ludi_invenire("nemo"),
        PERSONAE_LUDI);
    per (k = ZEPHYRUM; k < PERSONAE_LUDI; k++)
    {
        constans PersonaLudi* persona = persona_ludi(k);

        CREDO_NON_NIHIL(persona);
        CREDO_AEQUALIS_I32(personam_ludi_invenire(persona->titulus),
            k);
        CREDO_VERUM(visus.portata[k] > persona->portata - 0.0001f
            && visus.portata[k] < persona->portata + 0.0001f);
    }
    constitutio_destruere(tabula);
}

hic_manens HarenaSonus _sonus;
hic_manens Pugna _pugna;

interior vacuum
_tacitam_parare (
    CredoContextus* c)
{
    (vacuum)c;
    memset(&_sonus, ZEPHYRUM, magnitudo(_sonus));
    memset(&_pugna, ZEPHYRUM, magnitudo(_pugna));
}

/* ludus sine sono: exitus numquam apertus omnia tacens accipit */
interior vacuum
_sectio_tacita (
    CredoContextus* c)
{
    (vacuum)c;
    CREDO_GRADUS("sonus non apertus tacet nec ruit");
    _pugna.eventuum = I;
    harena_sonum_rei(&_sonus, HARENA_SONUS_ASPERGO);
    harena_sonum_gradui(&_sonus, &_pugna);
    harena_sonum_claudere(&_sonus);
    CREDO_FALSUM(harena_sonum_in_alieno(&_sonus, NIHIL));
    harena_sonum_rei(&_sonus, HARENA_SONUS_NUMMUS);
    CREDO_FALSUM(_sonus.proprius.apertus);
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "conclave", _sectio_conclave, NIHIL, NIHIL, NIHIL, NIHIL },
    { "acta", _sectio_acta, NIHIL, NIHIL, NIHIL, NIHIL },
    { "tabella", _sectio_tabella, NIHIL, NIHIL, NIHIL, NIHIL },
    { "personae", _sectio_personae, NIHIL, NIHIL, NIHIL, NIHIL },
    { "sonum tacitum", _sectio_tacita, _tacitam_parare, NIHIL, NIHIL,
        NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("harena", SECTIONES);
}
