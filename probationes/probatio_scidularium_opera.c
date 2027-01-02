/* probatio_scidularium_opera.c - picturae librorum in operariis: idem
 * exitus quot fila sint, et pictura ante aptata scidulam non mutat */

#include "latina.h"
#include "credo.h"
#include "imago_png.h"
#include "opifices.h"
#include "piscina.h"
#include "scidularium_imago.h"
#include "scidularium_opera.h"
#include <string.h>

#define LATUS     DC
#define ALTITUDO  700u
#define CASUS     VIII

/* charta alba cum area atra et coloribus variis */
interior Imago
_pictura (
    Piscina* piscina)
{
    Imago i;
      i32 x;
      i32 y;

    i.latitudo = LATUS;
    i.altitudo = ALTITUDO;
    i.pixela    = (i8*)piscina_allocare(piscina,
        (memoriae_index)LATUS * ALTITUDO * IV);
    memset(i.pixela, CCXL, (memoriae_index)LATUS * ALTITUDO * IV);
    per (y = ZEPHYRUM; y < ALTITUDO; y++)
    {
        per (x = ZEPHYRUM; x < LATUS; x++)
        {
            i8* p = i.pixela + (y * LATUS + x) * IV;

            si (x > CL && x < CD && y > CC && y < D)
            {
                p[ZEPHYRUM]  = (i8)(x % XXX);
                p[I]         = (i8)(y % XX);
                p[II]        = X;
            }
            p[III] = CCLV;
        }
    }
    redde i;
}

interior vacuum
_petitionem_ponere (
    ScidulariumPetitio* p,
                   i32  k)
{
    hic_manens constans ScidulariumOpusGenus GENERA[CASUS] = {
        SCIDULARII_OPUS_FRONTIS, SCIDULARII_OPUS_UMBRAE,
        SCIDULARII_OPUS_TYPARII, SCIDULARII_OPUS_CHARTAE,
        SCIDULARII_OPUS_MENSAE, SCIDULARII_OPUS_ORNAMENTORUM,
        SCIDULARII_OPUS_CORII, SCIDULARII_OPUS_TOFI };

    memset(p, ZEPHYRUM, magnitudo(*p));
    p->genus              = GENERA[k];
    p->latitudo           = CCC;
    p->typarium.altitudo  = CD;
    p->typarium.grana     = 1.0f;
}

interior b32
_pares (
    constans Imago* a,
    constans Imago* b)
{
    redde a->latitudo == b->latitudo && a->altitudo == b->altitudo
        && (a->pixela != NIHIL) == (b->pixela != NIHIL)
        && (!a->pixela || memcmp(a->pixela, b->pixela,
            (memoriae_index)a->latitudo * a->altitudo * IV)
            == ZEPHYRUM);
}

interior vacuum
_sectio_idem_in_filis (
    CredoContextus* c)
{
                 Imago  pictura  = _pictura(c->piscina);
            PngFructus  png;
                chorda  fontes[SCIDULARII_OPERIS_FONTES];
              Opifices* ordines[II];
       OpificisTessera  tesserae[II][CASUS];
    ScidulariumPetitio  p;
                   i32  k;
                   i32  j;

    scidularium_opera_initiare();
    png               = imago_png_codificare(&pictura, c->piscina);
    fontes[ZEPHYRUM]  = chorda_ex_buffer(png.datum, png.mensura);
    CREDO_NECESSE(fontes[ZEPHYRUM].mensura > ZEPHYRUM);
    fontes[I]          = fontes[ZEPHYRUM];
    fontes[II]         = fontes[ZEPHYRUM];
    ordines[ZEPHYRUM]  = opifices_creare(ZEPHYRUM, c->piscina);
    ordines[I]         = opifices_creare(III, c->piscina);
    CREDO_NECESSE(ordines[ZEPHYRUM] && ordines[I]);
    /* in filis omnia simul; sine filis singula, ne memoria crescat */
    per (k = ZEPHYRUM; k < CASUS; k++)
    {
        _petitionem_ponere(&p, k);
        tesserae[I][k] = scidularium_opus_mittere(ordines[I], &p,
            fontes, c->piscina);
        CREDO_NECESSE(tesserae[I][k] != ZEPHYRUM);
    }
    per (k = ZEPHYRUM; k < CASUS; k++)
    {
             vacuum* exitus[II];
            Piscina* piscinae[II];
 ScidulariumFructus* a;
 ScidulariumFructus* b;

        _petitionem_ponere(&p, k);
        tesserae[ZEPHYRUM][k] = scidularium_opus_mittere(
            ordines[ZEPHYRUM], &p, fontes, c->piscina);
        per (j = ZEPHYRUM; j < II; j++)
        {
            (vacuum)opifices_exspectare(ordines[j], tesserae[j][k],
                ZEPHYRUM);
            CREDO_NECESSE(opifices_metere(ordines[j], tesserae[j][k],
                &exitus[j], &piscinae[j]));
            CREDO_NECESSE(exitus[j] != NIHIL);
        }
        a = (ScidulariumFructus*)exitus[ZEPHYRUM];
        b = (ScidulariumFructus*)exitus[I];
        CREDO_VERUM(a->imago.pixela != NIHIL);
        CREDO_VERUM(_pares(&a->imago, &b->imago));
        CREDO_VERUM(_pares(&a->normales, &b->normales));
        piscina_destruere(piscinae[ZEPHYRUM]);
        piscina_destruere(piscinae[I]);
    }
    opifices_destruere(ordines[ZEPHYRUM]);
    opifices_destruere(ordines[I]);
}

/* plagula laesa aut absens: nulla imago, nihil ruit */
interior vacuum
_sectio_laesa (
    CredoContextus* c)
{
                chorda  fontes[SCIDULARII_OPERIS_FONTES];
              Opifices* o = opifices_creare(ZEPHYRUM, c->piscina);
    ScidulariumPetitio  p;
                   i32  k;

    CREDO_NECESSE(o != NIHIL);
    memset(fontes, ZEPHYRUM, magnitudo(fontes));
    per (k = ZEPHYRUM; k < V * II; k++)
    {
                vacuum* exitus;
               Piscina* piscina;
       OpificisTessera  t;

        _petitionem_ponere(&p, k % V);
        si (k >= V)
        {
            fontes[ZEPHYRUM] = chorda_ex_literis("non est pictura",
                c->piscina);
        }
        t = scidularium_opus_mittere(o, &p, fontes, c->piscina);
        CREDO_NECESSE(opifices_metere(o, t, &exitus, &piscina));
        CREDO_NECESSE(exitus != NIHIL);
        CREDO_VERUM(((ScidulariumFructus*)exitus)->imago.pixela
            == NIHIL);
        piscina_destruere(piscina);
    }
    opifices_destruere(o);
}

interior vacuum
_sectio_ante_aptata (
    CredoContextus* c)
{
    Imago pictura  = _pictura(c->piscina);
    Imago semel    = scidulae_umbram_aptare(&pictura, CCC, c->piscina);
      i8* a        = (i8*)piscina_allocare(c->piscina, CCC * CDL * IV);
      i8* b        = (i8*)piscina_allocare(c->piscina, CCC * CDL * IV);
    ScidulariumIndex* index = (ScidulariumIndex*)piscina_allocare(
        c->piscina, magnitudo(ScidulariumIndex));

    memset(index, ZEPHYRUM, magnitudo(*index));
    CREDO_NECESSE(semel.pixela != NIHIL);
    CREDO_VERUM(scidulae_vacuam_componere(index, &pictura, CCC, a,
        c->piscina));
    CREDO_VERUM(scidulae_vacuam_componere(index, &semel, CCC, b,
        c->piscina));
    CREDO_VERUM(memcmp(a, b, CCC * CDL * IV) == ZEPHYRUM);
    semel = scidulae_picturam_aptare(&pictura, CCC, c->piscina);
    CREDO_NECESSE(semel.pixela != NIHIL);
    pictura = scidulae_picturam_aptare(&semel, CCC, c->piscina);
    CREDO_VERUM(_pares(&pictura, &semel));
}

hic_manens constans CredoSectio SECTIONES[] = {
    { "fila", _sectio_idem_in_filis, NIHIL, NIHIL, "gravis", NIHIL },
    { "laesa", _sectio_laesa, NIHIL, NIHIL, NIHIL, NIHIL },
    { "aptata", _sectio_ante_aptata, NIHIL, NIHIL, NIHIL, NIHIL },
    { NIHIL, NIHIL, NIHIL, NIHIL, NIHIL, NIHIL }
};

s32
principale (vacuum)
{
    redde credo_suitam_currere("scidularium_opera", SECTIONES);
}
