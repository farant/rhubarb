/* ambulator_pedes.c - vide ambulator_pedes.h */

#include "ambulator_pedes.h"
#include "heros.h"
#include "heros_sagittarius.h"
#include "pedes.h"
#include "sceletus.h"
#include <string.h>

#define MORA_MAXIMA  250     /* ms */
#define TEGMEN_SUPRA 0.65f   /* tegmen humilius solum est */
#define GRADUS_CADENS 0.35f  /* secundae: gradu scalarum aut margine
                              * humili descendens adhuc ambulat */

structura AmbulatorPedes {
               Piscina* piscina;     /* figurae; cum ea vacatur */
       constans Statua* figura;      /* NIHIL: nulla adhuc iudicata */
                   b32  valet;       /* sceletus lectus est */
              Sceletus  sceletus;
                 Pedes  pedes;
    StereometriaMatrix* matrices;
                   s64  prius;
                   b32  saltavit;    /* in aere hoc surrexit */
};

AmbulatorPedes*
ambulator_pedes_creare (
    Piscina* piscina)
{
    AmbulatorPedes* p =
        (AmbulatorPedes*)piscina_conari_allocare_ordinatum(piscina,
        magnitudo(AmbulatorPedes), VIII);

    si (p)
    {
        memset(p, ZEPHYRUM, magnitudo(*p));
        p->piscina = piscina_generare_dynamicum("ambulator_pedes",
            I << XVI);
    }
    redde p && p->piscina ? p : NIHIL;
}

vacuum
ambulator_pedes_exuere (
    AmbulatorPedes* p)
{
    si (p && p->piscina)
    {
        piscina_vacare(p->piscina);
        p->figura    = NIHIL;
        p->valet     = FALSUM;
        p->matrices  = NIHIL;
    }
}

vacuum
ambulator_pedes_destruere (
    AmbulatorPedes* p)
{
    si (p && p->piscina)
    {
        ambulator_pedes_exuere(p);
        piscina_destruere(p->piscina);
        p->piscina = NIHIL;
    }
}

interior vacuum
_induere (
     AmbulatorPedes* p,
    constans Statua* figura,
             chorda* tituli)
{
    i32 k;

    ambulator_pedes_exuere(p);
    p->figura = figura;
    pedes_initiare(&p->pedes);
    si (!heros_figura_est(figura))
    {
        redde;
    }
    si (!tituli)
    {
        tituli = (chorda*)piscina_conari_allocare_ordinatum(p->piscina,
            (memoriae_index)figura->nodorum * magnitudo(chorda), VIII);
        per (k = ZEPHYRUM; tituli && k < figura->nodorum; k++)
        {
            tituli[k] = chorda_ex_literis(heros_articuli_titulus(k),
                p->piscina);
        }
    }
    p->matrices =
        (StereometriaMatrix*)piscina_conari_allocare_ordinatum(
        p->piscina, (memoriae_index)figura->nodorum
            * magnitudo(StereometriaMatrix), VIII);
    p->valet = tituli && p->matrices
        && sceletus_ossa_legere(&p->sceletus, figura, tituli,
            p->piscina)
        && p->sceletus.nodi[SCELETUS_TIBIA] >= ZEPHYRUM
        && p->sceletus.nodi[SCELETUS_TIBIA_DEXTRA] >= ZEPHYRUM;
}

/* PedesSolum */
interior b32
_solum_legere (
    vacuum* ctx,
       f32  x,
       f32  z,
       b32  gradatim,
       f32* y)
{
    constans MundusSolum* s = (constans MundusSolum*)ctx;

    si (!gradatim)
    {
        redde mundus_solum_altitudo(s, x, z, y);
    }
    redde mundus_solum_genus(s, x, z) == MUNDUS_SOLUM_GRESSIBILE
        && mundus_solum_summum(s, x, z, y);
}

b32
ambulator_pedes_aptare (
           AmbulatorPedes* p,
    constans MundusCorpus* corpus,
     constans MundusSolum* solum,
                   chorda* tituli,
                      s64  ms,
             StatuaLocata* l)
{
    MundusSolum sensum;
            s64 mora;
            b32 in_solo;

    si (!p || !p->piscina || !solum || !l->statua || !l->matrices)
    {
        redde FALSUM;
    }
    si (p->figura != l->statua)
    {
        _induere(p, l->statua, tituli);
        p->prius = ms;
    }
    si (!p->valet)
    {
        redde FALSUM;
    }
    mora      = ms - p->prius;
    mora      = mora < 0 ? 0 : mora > MORA_MAXIMA ? MORA_MAXIMA : mora;
    p->prius  = ms;
    p->saltavit = corpus->in_aere && (p->saltavit
        || corpus->celeritas_y > 0.0f);
    in_solo = !corpus->scandit && !corpus->fertur
        && (   corpus->status == MUNDUS_STATUS_QUIES
            || corpus->status == MUNDUS_STATUS_AMBULAT
            || corpus->status == MUNDUS_STATUS_CURRIT
            || corpus->status == MUNDUS_STATUS_DESCENDIT
            || corpus->status == MUNDUS_STATUS_CADIT)
        && (!corpus->in_aere || (!p->saltavit
            && corpus->tempus_aeris < GRADUS_CADENS));
    sensum = mundus_solum_corporis(solum, corpus->y, TEGMEN_SUPRA);
    memcpy(p->matrices, l->matrices, (memoriae_index)l->statua->nodorum
        * magnitudo(StereometriaMatrix));
    si (!pedes_aptare(&p->pedes, &p->sceletus, p->matrices, &l->locatio,
        _solum_legere, &sensum, in_solo, (f32)mora / 1000.0f))
    {
        redde FALSUM;
    }
    l->matrices = p->matrices;
    redde VERUM;
}
