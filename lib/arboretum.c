/* arboretum.c - formae arborum et saxorum per tempora anni; caput
 * include/arboretum.h
 */

#include "arboretum.h"
#include "genitor.h"
#include "genitor_acer.h"
#include "genitor_conifera.h"
#include "genitores.h"

#include <math.h>
#include <string.h>

#define BETULARUM_FORMAE  X
#define AETATES           VIII   /* per gradum aperturae */
#define GRADUS            II     /* silvae, campi */
#define FORMA_IN_SAXO    VII      /* inter BETULARUM_FORMAE */
#define SAXI_OBSTACULUM  0.95f    /* radius saxi cum radicibus */

/* ARBORES LONGINQUAE (longinqua-spec gradus II): summum in tessera
 * longinqua una */
#define ARBORES_LONGINQUAE_MAXIMAE  DC
/* coma: triangula supra hanc partem altitudinis */
#define COMAE_LIMEN  0.35f
/* radius comae ad altitudinem: infra hoc arbor longinqua conus */
#define ARBORIS_CONICAE_RATIO  0.14f

/* formas generis in tempore anni servare. Redde: quot servatae */
interior i32
_formas_servare (
                        Arboretum* a,
                              i32  tempus,
                              i32  genus,
    constans TerrenumArborisForma* formae,
                              i32  numerus,
                              i32  gradus)
{
    i32 k;

    si (numerus > TERRENUM_TESSERAE_ARBORES_MAXIMAE)
    {
        numerus = TERRENUM_TESSERAE_ARBORES_MAXIMAE;
    }
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        a->formae[tempus][genus][k] = formae[k];
    }
    a->numeri[tempus][genus]  = numerus;
    a->gradus[genus]          = gradus;
    redde numerus;
}

/* betulae: alba ("betula", TERRENUM_ARBOR_LATA) et lutea
 * ("betula_lutea", TERRENUM_ARBOR_LUTEA: altior, crassior, furcata) */
interior i32
_betulas_gignere (
             Arboretum* a,
               Piscina* piscina,
                   i32  tempus,
    constans character* titulus,
                   i32  genus,
                   b32  lutea)
{
        constans Genitor* solitus = genitores_invenire(titulus);
        constans Genitor* in_saxo  = lutea
            ? genitores_invenire("betula_in_saxo") : NIHIL;
    TerrenumArborisForma formae[BETULARUM_FORMAE];
                     i32 numerus  = ZEPHYRUM;
                     i32 k;

    si (!solitus)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < BETULARUM_FORMAE; k++)
    {
        /* forma una luteae (aetate provecta) SUPER SAXUM nata est:
         * genitor alter, claves eaedem */
        constans Genitor* g = (in_saxo && k == FORMA_IN_SAXO)
            ? in_saxo : solitus;
        GenitorPetitio  petitio;
                Statua* statua;
                   f32  aetas = (f32)k / (f32)(BETULARUM_FORMAE - I);
                   f32  crassitudo = lutea
                       ? 0.14f + 0.34f * aetas * aetas + 0.05f * aetas
                       : 0.10f + 0.28f * aetas * aetas
                           + 0.04f * aetas;

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen        = k * XLI + VII;
        petitio.tempus_anni  = (f32)tempus;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "altitudo"),
            lutea ? 6.0f + 11.5f * aetas : 5.0f + 10.5f * aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "crassitudo"), crassitudo);
        /* veteres interdum pluribus truncis */
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "trunci"),
            lutea ? (k % V == IV ? 2.0f : 1.0f)
                : (k % IV == III ? 2.0f + (f32)(k / VII) : 1.0f));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "inclinatio"),
            2.0f + (f32)((k * VII) % XI));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "curvatura"),
            0.15f + 0.07f * (f32)((k * III) % VII));
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "rami"),
            6.0f + 13.0f * aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "coma_initium"),
            0.26f + 0.22f * aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "folia_densitas"),
            2.0f + (lutea ? 1.0f : 2.0f) * aetas);
        si (lutea)
        {
            /* iuvenes minus furcantur */
            (vacuum)genitor_valorem_ponere(g, &petitio,
                genitor_parametrum_invenire(g, "furcae"),
                0.35f + 0.5f * aetas);
            /* tertia quaeque in radicibus grallatoriis stat */
            si (k % III == II)
            {
                f32 radicum_altitudo = 0.5f + 0.9f * aetas;

                (vacuum)genitor_valorem_ponere(g, &petitio,
                    genitor_parametrum_invenire(g, "grallae"),
                    radicum_altitudo);
                crassitudo += 0.35f * radicum_altitudo;
            }
        }
        si (g == in_saxo)
        {
            /* obstaculum: saxum totum, cylindrus unus */
            crassitudo = SAXI_OBSTACULUM;
        }
        statua = genitor_gignere(g, &petitio, piscina);
        si (statua)
        {
            formae[numerus].statua   = statua;
            formae[numerus].truncus  = crassitudo;
            numerus++;
        }
    }
    redde _formas_servare(a, tempus, genus, formae, numerus, I);
}

/* coniferae (picea rubens, pinus strobus): ut acera, duo gradus
 * aperturae, in quoque formae ordine aetatis */
interior i32
_coniferas_gignere (
             Arboretum* a,
               Piscina* piscina,
                   i32  tempus,
    constans character* titulus,
                   i32  genus,
                vacuum (*mensor) (
                    constans GenitorPetitio*,
                    GenitorConiferaMensurae*))
{
        constans Genitor* g = genitores_invenire(titulus);
    TerrenumArborisForma  formae[AETATES * GRADUS];
                     i32  numerus  = ZEPHYRUM;
                     i32  k;

    si (!g)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < AETATES * GRADUS; k++)
    {
        GenitorConiferaMensurae  mensurae;
                 GenitorPetitio  petitio;
                         Statua* statua;
                            f32  aetas = (f32)(k % AETATES)
                                / (f32)(AETATES - I);

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen        = k * XLIII + genus * CI + XIII;
        petitio.tempus_anni  = (f32)tempus;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "aetas"), aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "apertura"),
            k < AETATES ? 0.15f : 0.9f);
        statua = genitor_gignere(g, &petitio, piscina);
        mensor(&petitio, &mensurae);
        si (!statua)
        {
            /* forma deest: gradus non iam dividerentur */
            numerus = ZEPHYRUM;
            frange;
        }
        formae[numerus].statua   = statua;
        formae[numerus].truncus  = mensurae.radius_trunci;
        numerus++;
    }
    redde _formas_servare(a, tempus, genus, formae, numerus,
        GRADUS);
}

/* acera sacchara: duo gradus aperturae (arbor silvae alta et angusta;
 * arbor campi lata, rami humiles), in quoque formae ordine aetatis.
 * Radius trunci ex mensuris genitoris. */
interior i32
_acera_gignere (
    Arboretum* a,
      Piscina* piscina,
          i32  tempus)
{
        constans Genitor* g = genitores_invenire("acer");
    TerrenumArborisForma  formae[AETATES * GRADUS];
                     i32  numerus  = ZEPHYRUM;
                     i32  k;

    si (!g)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < AETATES * GRADUS; k++)
    {
        GenitorAcerMensurae  mensurae;
             GenitorPetitio  petitio;
                     Statua* statua;
                        f32  aetas = (f32)(k % AETATES)
                            / (f32)(AETATES - I);
                        f32 apertura = k < AETATES
                            ? 0.15f : 0.9f;

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen        = k * XXXVII + XI;
        petitio.tempus_anni  = (f32)tempus;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "aetas"), aetas);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "apertura"), apertura);
        statua = genitor_gignere(g, &petitio, piscina);
        genitor_acer_mensurae(&petitio, &mensurae);
        si (!statua)
        {
            /* forma deest: gradus non iam dividerentur */
            numerus = ZEPHYRUM;
            frange;
        }
        formae[numerus].statua   = statua;
        formae[numerus].truncus  = mensurae.radius_trunci;
        numerus++;
    }
    redde _formas_servare(a, tempus, TERRENUM_ARBOR_ACER, formae,
        numerus, GRADUS);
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
    Arboretum* a)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
}

i32
arboretum_genus_gignere (
    Arboretum* a,
      Piscina* piscina,
          i32  genus,
          i32  tempus)
{
    si (tempus >= ARBORETUM_TEMPORA)
    {
        redde ZEPHYRUM;
    }
    commutatio (genus)
    {
        casus TERRENUM_ARBOR_LATA:
            redde _betulas_gignere(a, piscina, tempus, "betula", genus,
                FALSUM);
        casus TERRENUM_ARBOR_LUTEA:
            redde _betulas_gignere(a, piscina, tempus, "betula_lutea",
                genus, VERUM);
        casus TERRENUM_ARBOR_ACER:
            redde _acera_gignere(a, piscina, tempus);
        casus TERRENUM_ARBOR_PICEA:
            redde _coniferas_gignere(a, piscina, tempus, "picea",
                genus, genitor_picea_mensurae);
        casus TERRENUM_ARBOR_PINUS:
            redde _coniferas_gignere(a, piscina, tempus, "pinus",
                genus, genitor_pinus_mensurae);
        ordinarius:
            redde ZEPHYRUM;
    }
}

i32
arboretum_saxa_gignere (
    Arboretum* a,
      Piscina* piscina)
{
    constans Genitor* g        = genitores_invenire("saxum");
                 i32  numerus  = ZEPHYRUM;
                 i32  k;

    si (!g)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < ARBORETUM_SAXA; k++)
    {
        GenitorPetitio  petitio;
                Statua* statua;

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
        statua = genitor_gignere(g, &petitio, piscina);
        si (statua)
        {
            a->saxa[numerus++] = statua;
        }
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
    per (genus = ZEPHYRUM; genus < TERRENUM_ARBORES_NUMERUS; genus++)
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
        si (a->gradus[genus] > I)
        {
            (vacuum)terrenum_tesserae_arborum_gradus_ponere(
                tesserae, genus,
                a->gradus[genus]);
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
    per (genus = ZEPHYRUM; genus < TERRENUM_ARBORES_NUMERUS; genus++)
    {
        TerrenumArborLonginqua* q = &tabula->genera[genus];
                           i32  gradus
                               = a->gradus[genus] > I
                               ? a->gradus[genus] : I;
                           i32 aestate
                               = a->numeri[I][genus]
                                   / gradus;
                           i32 nunc
                               =
                               a->numeri[tempus][genus]
                               / gradus;
                           f32 color[III];
                           f32 ignotum;

        si (   aestate == ZEPHYRUM || nunc == ZEPHYRUM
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
        q->nivalis  = !TERRENUM_ARBOR_EST_LATA(genus);
        /* arbor angusta (picea) conus; ceterae glebae */
        q->conica   = q->latitudo[I]
            < ARBORIS_CONICAE_RATIO * q->altitudo[I];
        si (   tempus == III
            && TERRENUM_ARBOR_EST_LATA(genus))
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
