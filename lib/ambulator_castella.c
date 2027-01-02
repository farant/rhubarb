/* ambulator_castella.c - castella in ludo ambulatoris; caput
 * include/ambulator_castella.h
 */

#include "ambulator_castella.h"
#include "ambulator_silva.h"
#include "castella_herbae.h"
#include "muri_statua.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

/* initium ante portam: tot extra murum extremum */
#define CASTELLI_ANTE_PORTAM 16.0f
/* tesserae fenestrae non ultra hoc a puncto (radius V: 192) */
#define SITUS_PROPE  200.0f

/* formae betulae luteae cum radicibus grallatoriis (k % III == II in
 * arboretum.c): iuvenis et adulta; scala ut arbor mensurae I
 * circa 1.5 unitates alta sit (forma k alta 6 + 11.5 k / IX) */
hic_manens constans i32 SITUS_BETULAE_FORMA[II] = { II, V };
hic_manens constans f32 SITUS_BETULAE_SCALA[II] = { 0.175f, 0.121f };

/* formam q temporis parare (positura, sphaerae); FALSUM si forma
 * nondum genita aut memoria deficit */
interior b32
_betulam_parare (
    AmbulatorCastella* c,
                  i32  tempus_anni,
                  s32  q)
{
                i32  forma   = SITUS_BETULAE_FORMA[q];
    constans Statua* statua;

    si (   tempus_anni >= IV
        || c->arboretum->numeri[tempus_anni][AMBULATOR_ARBOR_LUTEA]
            <= forma)
    {
        redde FALSUM;
    }
    statua = c->arboretum->formae[tempus_anni][AMBULATOR_ARBOR_LUTEA]
        [forma].statua;
    si (!statua)
    {
        redde FALSUM;
    }
    si (c->betulae[tempus_anni][q] != statua)
    {
        StereometriaMatrix* matrices = (StereometriaMatrix*)
            piscina_conari_allocare(c->piscina,
                ((memoriae_index)statua->nodorum + I)
                    * magnitudo(StereometriaMatrix));
             StatuaSphaera* sphaerae = statua_sphaerae_partium(statua,
                 c->piscina);

        si (!matrices || !sphaerae)
        {
            redde FALSUM;
        }
        statua_positura(statua, -I, 0.0f, matrices);
        c->betulae[tempus_anni][q]             = statua;
        c->betularum_matrices[tempus_anni][q]  = matrices;
        c->betularum_sphaerae[tempus_anni][q]  = sphaerae;
    }
    redde VERUM;
}

/* formas positas situum longinquorum terrae longinquae dare */
interior vacuum
_longe_formas (
    AmbulatorCastella* c)
{
    TerrenumForma formae[TERRENUM_LONGINQUA_FORMAE];
              s32 n = castella_situs_index_formas_omnes(
                  c->longe, formae,
                  TERRENUM_LONGINQUA_FORMAE);

    terrenum_longinqua_formas_ponere(c->longinqua, formae,
        (i32)n);
}

vacuum
ambulator_castella_initiare (
        AmbulatorCastella* c,
                  Piscina* piscina,
       constans Arboretum* arboretum,
                      s32  operarii,
    CastellaSitusDimissio  dimissio,
                   vacuum* contextus)
{
    memset(c, ZEPHYRUM, magnitudo(*c));
    c->piscina    = piscina;
    c->arboretum  = arboretum;
    c->operarii   = operarii;
    c->dimissio   = dimissio;
    c->contextus  = contextus;
}

b32
ambulator_castella_tegulas_generare (
    AmbulatorCastella* c,
       constans Imago* petra,
                  f32  tegula,
                  i32  semen)
{
    si (!muri_materia_generare(c->piscina, petra, tegula, semen,
        &c->materia))
    {
        redde FALSUM;
    }
    c->texturae = &c->materia;
    redde VERUM;
}

b32
ambulator_castella_unum_ponere (
                       AmbulatorCastella* c,
    constans AmbulatorCastellumPraecepta* praecepta,
                           TerrenumRegio* regio)
{
    CastellaTerraPraecepta p = castella_terra_praecepta_ordinaria();
                       i32 triangula = ZEPHYRUM;
                       s32 k;
                       f32 c_x;
                       f32 c_z;

    p.praecepta.semen  = praecepta->semen;
    p.praecepta.genus  = praecepta->genus;
    p.aetas            = praecepta->aetas;
    (vacuum)muri_statua_colores(praecepta->lapis, &p.colores);
    si (praecepta->lapis == MURI_LAPIS_ARENARIUS)
    {
        p.praecepta.muri.lapis = muri_lapis_arenarius();
    }
    alioquin si (praecepta->lapis == MURI_LAPIS_CALCARIUS)
    {
        p.praecepta.muri.lapis = muri_lapis_calcarius();
    }
    c_x = praecepta->initium_x;
    c_z = praecepta->initium_z - (f32)praecepta->distantia;
    si (praecepta->distantia < ZEPHYRUM)
    {
        /* initium ANTE PORTAM: castellum semel in piscina temporaria
         * struitur ut porta eius discatur */
          Piscina* labor = piscina_generare_dynamicum(
              "ambulator_castellum", 1048576);
        Castellum* forma = labor
            ? castella_struere(labor, &p.praecepta) : NIHIL;
              f64 o_x    = 0.0;
              f64 o_z    = 1.0;
              f64 longe  = 0.0;
              s32 i;

        si (forma && forma->porta)
        {
            longe = sqrt(forma->porta_x * forma->porta_x
                + forma->porta_z * forma->porta_z);
            si (longe > 1.0e-6)
            {
                o_x = forma->porta_x / longe;
                o_z = forma->porta_z / longe;
            }
        }
        alioquin si (forma)
        {
            per (i = ZEPHYRUM; i
                < forma->opera[ZEPHYRUM].murus->loci; i++)
            {
                constans MuriLocus* l
                    = &forma->opera[ZEPHYRUM].murus->locus[ZEPHYRUM][i];
                               f64 d = sqrt(l->x * l->x + l->z * l->z);

                longe = d > longe ? d : longe;
            }
        }
        longe  += (f64)CASTELLI_ANTE_PORTAM;
        c_x    = (f32)((f64)praecepta->initium_x - o_x * longe);
        c_z    = (f32)((f64)praecepta->initium_z - o_z * longe);
        si (labor)
        {
            piscina_destruere(labor);
        }
    }
    p.texturae = c->texturae;
    c->castellum = castella_terra_ponere(c->piscina, &p,
        regio, c_x, c_z);
    si (!c->castellum)
    {
        fprintf(stderr, "ambulator: castellum poni non potest\n");
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < c->castellum->numerus; k++)
    {
        si (c->castellum->picturae[k])
        {
            triangula += c->castellum->picturae[k]->indicum / III;
        }
    }
    imprimere("ambulator: castellum: genus %s, semen %d, aetas %d,"
        " opera %d, triangula %u, centrum %.0f,%.0f, basis %.1f,"
        " radius %.0f\n",
        castella_genus_titulus(c->castellum->castellum->genus),
        (integer)praecepta->semen, (integer)p.aetas,
        (integer)c->castellum->numerus,
        (insignatus integer)triangula,
        (duplex)c->castellum->x, (duplex)c->castellum->z,
        (duplex)c->castellum->basis,
        (duplex)c->castellum->radius);
    redde VERUM;
}

vacuum
ambulator_castella_situs_parare (
    AmbulatorCastella* c,
        TerrenumRegio* regio,
                  f32  x,
                  f32  z)
{
    CastellaSitusStatuaePraecepta sp;

    c->situs = castella_situs_index_creare(c->piscina, regio, NIHIL);
    /* muri: granitum loci; opus unum per situm */
    memset(&sp, ZEPHYRUM, magnitudo(sp));
    (vacuum)muri_statua_colores(MURI_LAPIS_GRANITUM, &sp.colores);
    sp.rudera    = LV;
    sp.texturae  = c->texturae;
    (vacuum)castella_situs_index_statuas_parare(c->situs, &sp,
        c->operarii, c->piscina);
    castella_situs_index_dimissionem_ponere(c->situs, c->dimissio,
        c->contextus);
    (vacuum)castella_situs_index_curare(c->situs, x, z, x, z);
    (vacuum)castella_situs_index_exspectare(c->situs, x, z,
        SITUS_PROPE);
    (vacuum)castella_situs_index_formas(c->situs, regio);
    ambulator_castella_nuntiare(c);
}

vacuum
ambulator_castella_tesseris_dare (
    AmbulatorCastella* c,
     TerrenumTesserae* tesserae)
{
    TerrenumTesseraeOpus opera[CASTELLA_OPERA_MAXIMA];
                     s32 k;

    c->tesserae = tesserae;
    si (!tesserae || !c->castellum)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < c->castellum->numerus; k++)
    {
        opera[k].pictura = c->castellum->picturae[k];
        opera[k].gressus = c->castellum->gressus[k];
        opera[k].locatio = c->castellum->locatio;
    }
    (vacuum)terrenum_tesserae_opera_ponere(tesserae, opera,
        (i32)c->castellum->numerus);
}

vacuum
ambulator_castella_longe_parare (
         AmbulatorCastella* c,
         TerrenumLonginqua* longinqua,
    constans TerrenumRegio* regio,
                       i32  anuli,
                       f32  x,
                       f32  z)
{
           CastellaSitusPraecepta lp;
    CastellaSitusStatuaePraecepta sl;

    c->longinqua = longinqua;
    si (!c->situs || !longinqua)
    {
        redde;
    }
    lp = castella_situs_praecepta_ordinaria();
    lp.fenestra = ((f32)anuli + 1.5f)
        * TERRENUM_LONGINQUA_LATUS;
    si (lp.fenestra > CASTELLA_SITUS_FENESTRA_MAXIMA)
    {
        lp.fenestra = CASTELLA_SITUS_FENESTRA_MAXIMA;
    }
    lp.novae_maximae = I;
    c->longe = castella_situs_index_creare(c->piscina,
        regio, &lp);
    si (!c->longe)
    {
        redde;
    }
    memset(&sl, ZEPHYRUM, magnitudo(sl));
    (vacuum)muri_statua_colores(MURI_LAPIS_GRANITUM, &sl.colores);
    sl.rudera     = LV;
    sl.texturae   = c->texturae;
    sl.longinqua  = VERUM;
    (vacuum)castella_situs_index_statuas_parare(c->longe,
        &sl, c->operarii, c->piscina);
    castella_situs_index_dimissionem_ponere(c->longe,
        c->dimissio, c->contextus);
    /* initio cellae omnes statim */
    fac
    {
        (vacuum)castella_situs_index_curare(c->longe, x, z,
            x, z);
    }
    dum (castella_situs_index_absentes(c->longe)
        > ZEPHYRUM);
    _longe_formas(c);
    imprimere("ambulator: castella longinqua: situs %d\n",
        castella_situs_index_numerus(c->longe));
}

vacuum
ambulator_castella_aliena_ponere (
             AmbulatorCastella* c,
         constans StatuaLocata* picturae,
    constans Statua* constans* gressus,
                           i32  numerus)
{
    c->aliena             = picturae;
    c->alienorum_gressus  = gressus;
    c->alienorum          = numerus;
}

vacuum
ambulator_castella_opera_dare (
    AmbulatorCastella* c,
                  i32  tempus_anni)
{
       StatuaLocata  picturae[TERRENUM_TESSERAE_OPERA_MAXIMA];
    constans Statua* gressus[TERRENUM_TESSERAE_OPERA_MAXIMA];
                s32  n        = c->situs
                        ? castella_situs_index_numerus(c->situs)
                        : ZEPHYRUM;
                s32 numerus  = ZEPHYRUM;
                s32 k;

    c->operum_petita = ZEPHYRUM;
    /* castellum unum iussum: opus eius iam positum manet */
    si (!c->tesserae || c->castellum || (!c->situs && !c->aliena))
    {
        redde;
    }
    c->operum_petita = c->alienorum;
    per (k = ZEPHYRUM; k < (s32)c->alienorum
        && numerus < TERRENUM_TESSERAE_OPERA_MAXIMA; k++)
    {
        picturae[numerus]  = c->aliena[k];
        gressus[numerus]   = c->alienorum_gressus[k];
        numerus++;
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
        constans CastellaSitusStatuae* s = castella_situs_index_locus(
            c->situs, k)->statuae;
                                  s32 i;

        per (i = ZEPHYRUM; s && i < s->numerus; i++)
        {
            si (!s->picturae[i] && !s->gressus[i])
            {
                perge;
            }
            c->operum_petita++;
            si (numerus >= TERRENUM_TESSERAE_OPERA_MAXIMA)
            {
                perge;
            }
            /* plantae castelli tempus anni sequuntur; scandentes
             * hieme nudae non pinguntur */
            si (s->genera[i] == CASTELLA_SITUS_GENUS_HERBAE)
            {
                (vacuum)castella_herbae_tempus(s->picturae[i],
                    (s32)tempus_anni);
            }
            alioquin si (s->genera[i] == CASTELLA_SITUS_GENUS_DUMI)
            {
                (vacuum)castella_herbae_dumorum_tempus(s->picturae[i],
                    (s32)tempus_anni);
            }
            alioquin si (   s->genera[i]
                         == CASTELLA_SITUS_GENUS_SCANDENTES
                         && !castella_herbae_scandentium_tempus(
                         s->picturae[i], (s32)tempus_anni))
            {
                perge;
            }
            picturae[numerus].statua    = s->picturae[i];
            picturae[numerus].matrices  = s->matrices[i];
            picturae[numerus].locatio   = s->locatio;
            picturae[numerus].sphaerae  = s->sphaerae[i];
            gressus[numerus]            = s->gressus[i];
            numerus++;
        }
        /* betulae luteae in muris et acervis: formae grallatoriae
         * terrae (tempus anni iam ferunt), minutae */
        per (i = ZEPHYRUM; s && i < s->arborum_numerus; i++)
        {
            constans CastellaHerbaeArbor* a = &s->arbores[i];
                                     s32  q = (s32)(a->sors & I);
                                     f32  angulus = (f32)(
                                         (a->sors >> VIII) & 0xff)
                                         * 0.0246f;
                   StereometriaQuaternio conversio;

            c->operum_petita++;
            si (   numerus >= TERRENUM_TESSERAE_OPERA_MAXIMA
                || !_betulam_parare(c, tempus_anni, q))
            {
                perge;
            }
            conversio.x = 0.0f;
            conversio.y = (f32)sin((f64)angulus * 0.5);
            conversio.z = 0.0f;
            conversio.w = (f32)cos((f64)angulus * 0.5);
            picturae[numerus].statua
                = c->betulae[tempus_anni][q];
            picturae[numerus].matrices
                =
                c->betularum_matrices[tempus_anni][q];
            picturae[numerus].sphaerae
                =
                c->betularum_sphaerae[tempus_anni][q];
            picturae[numerus].locatio = stereometria_multiplicare(
                s->locatio, stereometria_ex_trs(
                    stereometria_vector(a->x, a->y, a->z), conversio,
                    stereometria_vector(
                        a->mensura * SITUS_BETULAE_SCALA[q],
                        a->mensura * SITUS_BETULAE_SCALA[q],
                        a->mensura * SITUS_BETULAE_SCALA[q])));
            gressus[numerus] = NIHIL;
            numerus++;
        }
    }
    (vacuum)terrenum_tesserae_opera_mutare(c->tesserae, picturae,
        gressus, (i32)numerus);
}

b32
ambulator_castella_cellas_curare (
    AmbulatorCastella* c,
    i32  tempus_anni,
    f32  x,
    f32  z,
    f32  alter_x,
    f32  alter_z,
    TerrenumRegio* constans* regiones,
    i32  numerus)
{
    i32 k;

    si (   !c->situs || !castella_situs_index_curare(c->situs, x, z,
        alter_x, alter_z))
    {
        redde FALSUM;
    }
    ambulator_castella_opera_dare(c, tempus_anni);
    per (k = ZEPHYRUM; k < numerus; k++)
    {
        (vacuum)castella_situs_index_formas(c->situs, regiones[k]);
    }
    si (numerus > ZEPHYRUM && c->tesserae)
    {
        terrenum_tesserae_formas_ponere(c->tesserae,
            regiones[ZEPHYRUM]);
    }
    redde VERUM;
}

b32
ambulator_castella_muros_curare (
    AmbulatorCastella* c,
                  i32  tempus_anni,
                  f32  x,
                  f32  z,
                  f32  alter_x,
                  f32  alter_z)
{
    TerrenumTesseraeNumeri numeri;
                       b32 nova;

    si (!c->situs || !c->tesserae)
    {
        redde FALSUM;
    }
    /* MURI ANTE TESSERAS: situs cuius tesserae mox struentur statuas
     * suas habeat (opus eius exspectatur si nondum finitum) */
    nova = castella_situs_index_metere(c->situs);
    nova  = castella_situs_index_exspectare(c->situs, x, z,
        SITUS_PROPE) || nova;
    nova  = castella_situs_index_exspectare(c->situs, alter_x,
        alter_z, SITUS_PROPE) || nova;
    si (nova)
    {
        ambulator_castella_opera_dare(c, tempus_anni);
    }
    terrenum_tesserae_numeri(c->tesserae, &numeri);
    si (   numeri.pendentes          == ZEPHYRUM
        && numeri.soli_pendentes     == ZEPHYRUM
        && numeri.graminis_pendentes == ZEPHYRUM
        && numeri.relicta            == ZEPHYRUM && !c->tenentur)
    {
        (vacuum)castella_situs_index_purgare(c->situs);
    }
    redde nova;
}

vacuum
ambulator_castella_longe_curare (
    AmbulatorCastella* c,
             Opifices* opifices,
                  f32  x,
                  f32  z)
{
    TerrenumLonginquaNumeri numeri;
                        b32 quietum = VERUM;

    si (!c->longe)
    {
        redde;
    }
    si (castella_situs_index_curare(c->longe, x, z, x, z))
    {
        _longe_formas(c);
        c->longe_onusti++;
    }
    (vacuum)castella_situs_index_metere(c->longe);
    terrenum_longinqua_numeri(c->longinqua, &numeri);
    si (opifices)
    {
        OpificesNumeri operum;

        /* opus abiectum currens formam adhuc legere potest */
        opifices_numeri(opifices, &operum);
        quietum = operum.exspectantia == ZEPHYRUM
            && operum.laborantia == ZEPHYRUM;
    }
    si (numeri.pendentes == ZEPHYRUM && quietum)
    {
        c->longe_deleti += (i32)
            castella_situs_index_purgare(c->longe);
    }
}

i32
ambulator_castella_longe_locare (
    constans AmbulatorCastella* c,
                  StatuaLocata* locatae,
                           i32  capacitas)
{
    s32 n        = castella_situs_index_numerus(c->longe);
    i32 numerus  = ZEPHYRUM;
    s32 k;

    per (k = ZEPHYRUM; k < n && numerus < capacitas; k++)
    {
        constans CastellaSitusStatuae* s = castella_situs_index_locus(
            c->longe, k)->statuae;

        si (!s || s->numerus < I || !s->picturae[ZEPHYRUM])
        {
            perge;
        }
        locatae[numerus].statua    = s->picturae[ZEPHYRUM];
        locatae[numerus].matrices  = s->matrices[ZEPHYRUM];
        locatae[numerus].locatio   = s->locatio;
        locatae[numerus].sphaerae  = s->sphaerae[ZEPHYRUM];
        numerus++;
    }
    redde numerus;
}

vacuum
ambulator_castella_nuntiare (
    constans AmbulatorCastella* c)
{
    s32 n = castella_situs_index_numerus(c->situs);
    s32 k;

    per (k = ZEPHYRUM; k < n; k++)
    {
        constans CastellaSitusLocus* l = castella_situs_index_locus(
            c->situs, k);

        imprimere("ambulator: castella: situs %s, centrum %.0f,%.0f,"
            " basis %.1f, radius %.0f, aetas %d, discrepantia %.2f%s\n",
            castella_genus_titulus(l->situs.genus), (f64)l->situs.x,
            (f64)l->situs.z, (f64)l->situs.basis,
            (f64)l->forma.radius, l->situs.aetas,
            (f64)l->situs.discrepantia,
            l->statuae ? ", muri adsunt" : "");
    }
}

vacuum
ambulator_castella_describere (
    constans AmbulatorCastella* c,
                           f32  x,
                           f32  z,
                     character* r,
                           i32  capacitas)
{
    s32 n;
    s32 k;
    s32 usus;

    n       = c->situs
        ? castella_situs_index_numerus(c->situs) : ZEPHYRUM;
    usus = sprintf(r, "situs %d\n", (integer)n);
    per (k = ZEPHYRUM; k < n
        && usus < (s32)capacitas - CCLVI; k++)
    {
        constans CastellaSitusLocus* l =
            castella_situs_index_locus(c->situs, k);
        duplex d_x        = (duplex)x - (duplex)l->situs.x;
        duplex d_z        = (duplex)z - (duplex)l->situs.z;
        duplex distantia  = sqrt(d_x * d_x + d_z * d_z);

        usus += sprintf(r + usus, "situs %s centrum %.0f %.0f"
            " radius %.0f aetas %d distantia %.0f%s%s\n",
            castella_genus_titulus(l->situs.genus),
            (duplex)l->situs.x, (duplex)l->situs.z,
            (duplex)l->forma.radius, (integer)l->situs.aetas,
            distantia, l->statuae ? " muri" : "",
            distantia <= (duplex)l->forma.radius ? " HIC" : "");
    }
}

/* cellae in anulis circa initium; prima cum situ vincit */
b32
ambulator_castella_proximum (
    constans TerrenumRegio* regio,
                       f32  x,
                       f32  z,
                       s64* locus_x,
                       s64* locus_z)
{
              s32 media_x;
              s32 media_z;
              s32 anulus;

    castella_situs_cellam(x,
        z, &media_x, &media_z);
    per (anulus = ZEPHYRUM; anulus <= VI; anulus++)
    {
        s32 a;
        s32 b;

        per (b = -anulus; b <= anulus; b++)
        {
            per (a = -anulus; a <= anulus; a++)
            {
                           Piscina* labor;
                CastellaSitusLocus  l;

                si (   (a != -anulus && a != anulus)
                    && (b != -anulus && b != anulus))
                {
                    perge;
                }
                labor = piscina_generare_dynamicum(
                    "ambulator_situs", 1048576);
                si (!labor)
                {
                    redde FALSUM;
                }
                si (castella_situs_struere(labor, regio, NIHIL,
                    media_x + a, media_z + b, &l))
                {
                    *locus_x = (s64)l.situs.x;
                    *locus_z = (s64)(l.situs.z
                        + l.forma.radius + 8.0f);
                    piscina_destruere(labor);
                    redde VERUM;
                }
                piscina_destruere(labor);
            }
        }
    }
    redde FALSUM;
}

vacuum
ambulator_castella_commentarium_ponere (
    AmbulatorCastella* c,
         Commentarius* commentarius)
{
    castella_situs_index_commentarium_ponere(c->situs, commentarius,
        "castella");
    castella_situs_index_commentarium_ponere(c->longe, commentarius,
        "castella longe");
}
