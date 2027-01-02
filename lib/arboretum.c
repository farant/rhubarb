/* arboretum.c - formae arborum et saxorum per tempora anni; caput
 * include/arboretum.h
 */

#include "arboretum.h"
#include "genitor.h"
#include "genitor_saxum.h"
#include "opifices.h"
#include "statua_copia.h"

#include <math.h>
#include <string.h>

/* apertura formarum: silvae (gradus primus), campi (ultimus) */
#define APERTURA_SILVAE  0.15f
#define APERTURA_CAMPI   0.9f
/* gradus unus: forma media */
#define APERTURA_MEDIA   0.5f

/* ARBORES LONGINQUAE (longinqua-spec gradus II): summum in tessera
 * longinqua una */
#define ARBORES_LONGINQUAE_MAXIMAE  DC
/* coma: triangula supra hanc partem altitudinis */
#define COMAE_LIMEN  0.35f
/* radius comae ad altitudinem: infra hoc arbor longinqua conus */
#define ARBORIS_CONICAE_RATIO  0.14f

/* sine 'aptare': aetas et apertura, si genitor ea habet */
interior f32
_formam_aptare (
    constans ArboretumSpecies* s,
               ArboretumForma* f)
{
    (vacuum)genitor_valorem_ponere(f->genitor, &f->petitio,
        genitor_parametrum_invenire(f->genitor, "aetas"), f->aetas);
    (vacuum)genitor_valorem_ponere(f->genitor, &f->petitio,
        genitor_parametrum_invenire(f->genitor, "apertura"),
        f->apertura);
    redde s->truncus[ZEPHYRUM]
        + (s->truncus[I] - s->truncus[ZEPHYRUM]) * f->aetas;
}

/* genitor multum allocat quod forma finita non eget (formae per ludum
 * totum vivunt): in piscina laboris gignitur, compacta copiatur */
#define PISCINA_LABORIS  ((memoriae_index)MXXIV * MXXIV)

interior Statua*
_gignere (
           constans Genitor* genitor,
    constans GenitorPetitio* petitio,
                    Piscina* piscina)
{
    Piscina* labor = piscina_generare_dynamicum("arboretum",
        PISCINA_LABORIS);
     Statua* statua;

    si (!labor)
    {
        redde genitor_gignere(genitor, petitio, piscina);
    }
    statua = statua_copiare(genitor_gignere(genitor, petitio, labor),
        NIHIL, ZEPHYRUM, piscina);
    piscina_destruere(labor);
    redde statua;
}

interior f32
_apertura_gradus (
    i32 gradus,
    i32 numerus)
{
    si (numerus == I)
    {
        redde APERTURA_MEDIA;
    }
    si (gradus == numerus - I)
    {
        redde APERTURA_CAMPI;
    }
    redde APERTURA_SILVAE + (APERTURA_CAMPI - APERTURA_SILVAE)
        * (f32)gradus / (f32)(numerus - I);
}

/* color medius linearis texturae (per alpha); FALSUM si vacua */
interior b32
_texturae_color_medius (
    constans Imago* imago,
               f32  color[III])
{
    f64 summa[III];
    f64 pondus = 0.0;
    i32 n;
    i32 k;

    si (!imago || !imago->pixela)
    {
        redde FALSUM;
    }
    summa[ZEPHYRUM]  = summa[I] = summa[II] = 0.0;
    n                = imago->latitudo * imago->altitudo;
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans i8* p = &imago->pixela[(memoriae_index)k * IV];
                f64  a = (f64)p[III] / 255.0;

        summa[ZEPHYRUM]  += a * pow((f64)p[ZEPHYRUM] / 255.0, 2.2);
        summa[I]         += a * pow((f64)p[I] / 255.0, 2.2);
        summa[II]        += a * pow((f64)p[II] / 255.0, 2.2);
        pondus           += a;
    }
    si (!(pondus > 0.0))
    {
        redde FALSUM;
    }
    color[ZEPHYRUM]  = (f32)(summa[ZEPHYRUM] / pondus);
    color[I]         = (f32)(summa[I] / pondus);
    color[II]        = (f32)(summa[II] / pondus);
    redde VERUM;
}

/* formam arboris veram metiri: altitudo, radius comae (radix media
 * quadrata distantiae ab axe per aream, aucta ad marginem) et color
 * comae medius linearis (materia per texturam). FALSUM si vacua */
interior b32
_formam_metiri (
    constans Statua* s,
                f32* altitudo,
                f32* radius,
                f32  color[III])
{
    f64 summa[III];
    f64 foliorum[III];
    f64 area_tota      = 0.0;
    f64 area_foliorum  = 0.0;
    f64 quadrata       = 0.0;
    f32 summum         = 0.0f;
    i32 p;
    i32 k;

    si (!s || s->verticum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < s->verticum; k++)
    {
        f32 y = s->positiones[(memoriae_index)k * III + I];

        si (y > summum)
        {
            summum = y;
        }
    }
    si (!(summum > 0.0f))
    {
        redde FALSUM;
    }
    summa[ZEPHYRUM]     = summa[I] = summa[II] = 0.0;
    foliorum[ZEPHYRUM]  = foliorum[I] = foliorum[II] = 0.0;
    per (p = ZEPHYRUM; p < s->partium; p++)
    {
        constans StatuaPars* pars = &s->partes[p];
                        f32  tinctura[III];
                        /* folia tremunt (StatuaMateria.tremula),
                         * lignum non */
                        b32 folium = pars->materia >= ZEPHYRUM
                            && s->materiae[pars->materia].tremula
                                > 0.0f;

        tinctura[ZEPHYRUM] = tinctura[I] = tinctura[II] = 1.0f;
        si (pars->materia >= ZEPHYRUM)
        {
            constans StatuaMateria* m = &s->materiae[pars->materia];
                               f32  t[III];

            tinctura[ZEPHYRUM]  = m->color[ZEPHYRUM];
            tinctura[I]         = m->color[I];
            tinctura[II]        = m->color[II];
            si (   m->textura >= ZEPHYRUM
                && _texturae_color_medius(&s->texturae[m->textura],
                       t))
            {
                tinctura[ZEPHYRUM]  *= t[ZEPHYRUM];
                tinctura[I]         *= t[I];
                tinctura[II]        *= t[II];
            }
        }
        per (k = ZEPHYRUM; k + II < pars->indicum; k += III)
        {
            constans i32* ix = &s->indices[pars->index_primus + k];
            constans f32* a  = &s->positiones[
                (memoriae_index)ix[ZEPHYRUM] * III];
            constans f32* b  = &s->positiones[
                (memoriae_index)ix[I] * III];
            constans f32* c  = &s->positiones[
                (memoriae_index)ix[II] * III];
                     f64 u_x  = (f64)(b[ZEPHYRUM] - a[ZEPHYRUM]);
                     f64 u_y  = (f64)(b[I] - a[I]);
                     f64 u_z  = (f64)(b[II] - a[II]);
                     f64 v_x  = (f64)(c[ZEPHYRUM] - a[ZEPHYRUM]);
                     f64 v_y  = (f64)(c[I] - a[I]);
                     f64 v_z  = (f64)(c[II] - a[II]);
                     f64 nx   = u_y * v_z - u_z * v_y;
                     f64 ny   = u_z * v_x - u_x * v_z;
                     f64 n_z  = u_x * v_y - u_y * v_x;
                     f64 area = 0.5 * sqrt(nx * nx + ny * ny
                         + n_z * n_z);
                     f64 mx = (f64)(a[ZEPHYRUM] + b[ZEPHYRUM]
                         + c[ZEPHYRUM]) / 3.0;
                     f64 my   = (f64)(a[I] + b[I] + c[I]) / 3.0;
                     f64 m_z  = (f64)(a[II] + b[II] + c[II]) / 3.0;

            si (my < (f64)(COMAE_LIMEN * summum))
            {
                perge;
            }
            area_tota        += area;
            quadrata         += area * (mx * mx + m_z * m_z);
            summa[ZEPHYRUM]  += area * (f64)tinctura[ZEPHYRUM];
            summa[I]         += area * (f64)tinctura[I];
            summa[II]        += area * (f64)tinctura[II];
            si (folium)
            {
                area_foliorum       += area;
                foliorum[ZEPHYRUM]  += area * (f64)tinctura[ZEPHYRUM];
                foliorum[I]         += area * (f64)tinctura[I];
                foliorum[II]        += area * (f64)tinctura[II];
            }
        }
    }
    si (!(area_tota > 0.0))
    {
        redde FALSUM;
    }
    *altitudo        = summum;
    *radius          = (f32)(1.3 * sqrt(quadrata / area_tota));
    color[ZEPHYRUM]  = (f32)(summa[ZEPHYRUM] / area_tota);
    color[I]         = (f32)(summa[I] / area_tota);
    color[II]        = (f32)(summa[II] / area_tota);
    /* coma foliata: color foliorum solorum (lignum intus latet) */
    si (area_foliorum > 0.0)
    {
        color[ZEPHYRUM]  = (f32)(foliorum[ZEPHYRUM] / area_foliorum);
        color[I]         = (f32)(foliorum[I] / area_foliorum);
        color[II]        = (f32)(foliorum[II] / area_foliorum);
    }
    redde VERUM;
}

vacuum
arboretum_initiare (
                    Arboretum* a,
    constans ArboretumSpecies* species,
                          i32  numerus)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->species    = species;
    a->specierum  = !species ? ZEPHYRUM
        : (numerus > TERRENUM_ARBORES_MAXIMAE
            ? TERRENUM_ARBORES_MAXIMAE : numerus);
}

b32
arboretum_regioni_dare (
    constans ArboretumSpecies* species,
                          i32  numerus,
                TerrenumRegio* regio)
{
    b32 omnes = VERUM;
    i32 k;

    per (k = ZEPHYRUM; species && k < numerus; k++)
    {
        omnes = terrenum_speciem_addere(regio, &species[k].terra)
            && omnes;
    }
    redde omnes;
}

i32
arboretum_genus_gignere (
    Arboretum* a,
      Piscina* piscina,
          i32  genus,
          i32  tempus)
{
    constans ArboretumSpecies* s;
             constans Genitor* g;
                          i32  numerus  = ZEPHYRUM;
                          i32  k;

    si (tempus >= ARBORETUM_TEMPORA || genus >= a->specierum)
    {
        redde ZEPHYRUM;
    }
    s = &a->species[genus];
    g = s->genitor ? s->genitor() : NIHIL;
    si (   !g || s->aetates < I || s->gradus < I
        || s->aetates > TERRENUM_TESSERAE_ARBORES_MAXIMAE / s->gradus)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < s->aetates * s->gradus; k++)
    {
        TerrenumArborisForma* exitus  = &a->formae[tempus][genus][
            numerus];
              ArboretumForma  f;
                      Statua* statua;

        f.genitor  = g;
        f.index    = k;
        f.ventosa  = FALSUM;
        f.aetas     = s->aetates > I
            ? (f32)(k % s->aetates) / (f32)(s->aetates - I) : 1.0f;
        f.apertura  = _apertura_gradus(k / s->aetates, s->gradus);
        genitor_petitio_ordinaria(g, &f.petitio);
        f.petitio.semen        = k * s->semen_passus + s->semen;
        f.petitio.tempus_anni  = (f32)tempus;
        exitus->truncus        = s->aptare
            ? s->aptare(&f) : _formam_aptare(s, &f);
        exitus->ventosa  = f.ventosa;
        statua           = _gignere(f.genitor, &f.petitio, piscina);
        si (statua)
        {
            exitus->statua = statua;
            numerus++;
        }
        alioquin si (s->gradus > I)
        {
            /* forma deest: gradus non iam dividerentur */
            numerus = ZEPHYRUM;
            frange;
        }
    }
    a->numeri[tempus][genus] = numerus;
    redde numerus;
}

interior vacuum*
_opus_saxi (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    (vacuum)contextus;
    redde _gignere(genitor_saxum(),
        (constans GenitorPetitio*)ingressus, piscina);
}

i32
arboretum_saxa_gignere (
    Arboretum* a,
      Piscina* piscina)
{
    constans Genitor* g        = genitor_saxum();
             Piscina* laboris  = piscina_generare_dynamicum(
                 "arboretum_saxa", PISCINA_LABORIS);
            Opifices* ordo     = laboris ? opifices_creare(-I, laboris)
                : NIHIL;
     OpificisTessera tesserae[ARBORETUM_SAXA];
                 i32 numerus  = ZEPHYRUM;
                 i32 k;

    per (k = ZEPHYRUM; g && ordo && k < ARBORETUM_SAXA; k++)
    {
        GenitorPetitio petitio;

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen = k * XXXVII + XI;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "rotunditas"),
            0.25f + 0.05f * (f32)(k % VIII));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "facies"),
            6.0f + (f32)((k * V) % VII));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "fracturae"),
            (f32)(k % III));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "cella_prima"),
            (f32)(k % V) - 2.0f);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "tabula"), 2.0f);
        tesserae[k] = opifices_mittere(ordo, _opus_saxi, &petitio,
            magnitudo(petitio), PISCINA_LABORIS);
    }
    /* ordine missionis: quod saxum prius finitum sit nihil refert */
    per (k = ZEPHYRUM; g && ordo && k < ARBORETUM_SAXA; k++)
    {
         vacuum* exitus  = NIHIL;
        Piscina* eius    = NIHIL;
         Statua* statua;

        (vacuum)opifices_exspectare(ordo, tesserae[k], ZEPHYRUM);
        (vacuum)opifices_metere(ordo, tesserae[k], &exitus, &eius);
        statua = exitus ? statua_copiare((constans Statua*)exitus,
            NIHIL, ZEPHYRUM, piscina) : NIHIL;
        si (statua)
        {
            a->saxa[numerus++] = statua;
        }
        si (eius)
        {
            piscina_destruere(eius);
        }
    }
    si (ordo)
    {
        opifices_destruere(ordo);
    }
    si (laboris)
    {
        piscina_destruere(laboris);
    }
    a->saxorum = numerus;
    redde numerus;
}

vacuum
arboretum_tesseris_dare (
    constans Arboretum* a,
                   i32  tempus,
      TerrenumTesserae* tesserae)
{
    i32 genus;

    si (!tesserae || tempus >= ARBORETUM_TEMPORA)
    {
        redde;
    }
    per (genus = ZEPHYRUM; genus < a->specierum; genus++)
    {
        i32 numerus
            = a->numeri[tempus][genus];

        si (numerus == ZEPHYRUM)
        {
            perge;
        }
        (vacuum)terrenum_tesserae_arbores_ponere(tesserae,
            genus, a->formae[tempus][genus],
            numerus);
        si (a->species[genus].gradus > I)
        {
            (vacuum)terrenum_tesserae_arborum_gradus_ponere(
                tesserae, genus,
                a->species[genus].gradus);
        }
    }
}

vacuum
arboretum_longinquas_legere (
           constans Arboretum* a,
                          i32  tempus,
    TerrenumArboresLonginquae* tabula)
{
    i32 genus;

    memset(tabula, ZEPHYRUM, magnitudo(*tabula));
    tabula->maximae = ARBORES_LONGINQUAE_MAXIMAE;
    si (tempus >= ARBORETUM_TEMPORA)
    {
        redde;
    }
    per (genus = ZEPHYRUM; genus < a->specierum; genus++)
    {
         constans TerrenumSpecies* s = &a->species[genus].terra;
           TerrenumArborLonginqua* q = &tabula->genera[genus];
                              i32  gradus
                                  = a->species[genus].gradus > I
                                  ? a->species[genus].gradus : I;
                           i32 aestate
                               = a->numeri[I][genus]
                                   / gradus;
                           i32 nunc
                               =
                               a->numeri[tempus][genus]
                               / gradus;
                           f32 color[III];
                           f32 ignotum;

        si (   !s->procul || aestate == ZEPHYRUM
            || nunc == ZEPHYRUM
            || !_formam_metiri(
                   a->formae[I][genus][ZEPHYRUM].statua,
                   &q->altitudo[ZEPHYRUM], &q->latitudo[ZEPHYRUM],
                   color)
            || !_formam_metiri(
                   a->formae[I][genus][aestate - I]
                       .statua,
                   &q->altitudo[I], &q->latitudo[I], color)
            || !_formam_metiri(
                   a->formae[tempus][genus]
                       [nunc - I].statua,
                   &ignotum, &ignotum, q->color))
        {
            perge;
        }
        q->adest    = VERUM;
        q->nivalis  = !s->nuda_hieme;
        /* arbor angusta (picea) conus; ceterae glebae */
        q->conica   = q->latitudo[I]
            < ARBORIS_CONICAE_RATIO * q->altitudo[I];
        si (tempus == III && s->nuda_hieme)
        {
            q->nuda = VERUM;
        }
        alioquin si (tempus == III)
        {
            /* conifera hieme nive onusta (formae verae nivem in
             * ramis ferunt; conus latera ardua habet) */
            q->color[ZEPHYRUM]  = 0.25f * q->color[ZEPHYRUM] + 0.60f;
            q->color[I]         = 0.25f * q->color[I] + 0.63f;
            q->color[II]        = 0.25f * q->color[II] + 0.66f;
        }
    }
}
