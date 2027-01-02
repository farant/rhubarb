/* ambulator_nexus_petrae.c - vide ambulator_nexus_petrae.h */
#include "ambulator_nexus_petrae.h"
#include "ambulator_cursus.h"
#include "ambulator_optiones.h"
#include "fenestra_tempus.h"
#include "genitor.h"
#include "genitor_cautes.h"
#include "genitor_conus_tofi.h"
#include "genitor_schistus.h"
#include "granitum_superficies.h"
#include "stereometria.h"
#include "tofus.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

/* materia rupium terreni: tegula graniti ordinarii (genitor cautes),
 * SEMEL generata, in facies praeruptas omnium tesserarum proiecta.
 * Si deficit, rupes colore petrae uno manent. */
#define RUPIS_TEGULAE_LATUS  CXXVIII
#define RUPIS_MIXTIO         5.3f

vacuum
ambulator_nexus_petrae_statua_dimissa (
             vacuum* ctx,
    constans Statua* statua)
{
    Cursus* cursus = (Cursus*)ctx;

    si (cursus->pro.sp)
    {
        statua_pictrix_dimittere(cursus->pro.sp, statua);
    }
}

b32
ambulator_nexus_petrae_tegulam_generare (
    Cursus* cursus)
{
              constans Genitor* g = genitor_cautes();
                GenitorPetitio  petitio;
    GranitumSuperficiesPetitio  superficies;

    si (cursus->rupis_tegula > 0.0f)
    {
        redde VERUM;
    }
    si (!g)
    {
        redde FALSUM;
    }
    genitor_petitio_ordinaria(g, &petitio);
    granitum_superficies_ordinaria(petitio.valores, &superficies);
    superficies.latus = RUPIS_TEGULAE_LATUS;
    si (!granitum_superficies_generare(&superficies, cursus->piscina,
        &cursus->rupis_tabulae))
    {
        redde FALSUM;
    }
    cursus->rupis_tegula = superficies.tegula / 24.0f;
    redde VERUM;
}

vacuum
ambulator_nexus_petrae_rupem_parare (
    Cursus* cursus)
{
    TerrenumRupesMateria rupes;

    si (!ambulator_nexus_petrae_tegulam_generare(cursus))
    {
        redde;
    }
    rupes.color     = &cursus->rupis_tabulae.color;
    rupes.normales  = &cursus->rupis_tabulae.normales;
    rupes.physica   = &cursus->rupis_tabulae.physica;
    rupes.tegula    = cursus->rupis_tegula;
    rupes.mixtio    = RUPIS_MIXTIO;
    terrenum_tesserae_rupem_ponere(cursus->terra.tesserae, &rupes);
}

vacuum
ambulator_nexus_petrae_schistum_parare (
                Cursus* cursus,
     constans Optiones* optiones)
{
                GenitorPetitio ordinaria;
    SchistusSuperficiesPetitio petitio;
          TerrenumRupesMateria facies[SCHISTUS_FACIERUM];
                           i32 k;

    si (optiones->terrenum.schistus <= ZEPHYRUM)
    {
        redde;
    }
    genitor_petitio_ordinaria(genitor_schistus(), &ordinaria);
    petitio.valores  = ordinaria.valores;
    petitio.semen    = (i32)optiones->terrenum.semen;
    petitio.latus    = SCHISTUS_SUPERFICIES_LATUS;
    memset(facies, ZEPHYRUM, magnitudo(facies));
    per (k = ZEPHYRUM; k < SCHISTUS_FACIERUM; k++)
    {
        petitio.facies = k;
        si (!schistus_superficies_generare(&petitio, cursus->piscina,
            &cursus->schisti_tabulae[k]))
        {
            redde;
        }
        facies[k].color     = &cursus->schisti_tabulae[k].color;
        facies[k].normales  = &cursus->schisti_tabulae[k].normales;
        facies[k].physica   = &cursus->schisti_tabulae[k].physica;
        facies[k].tegula    = SCHISTUS_SUPERFICIES_TEGULA / 24.0f;
    }
    terrenum_tesserae_petras_ponere(cursus->terra.tesserae,
        &cursus->petrae,
        &facies[SCHISTUS_FACIES_LAMINA],
        &facies[SCHISTUS_FACIES_FRACTURA]);
}

vacuum
ambulator_nexus_petrae_tofum_parare (
                Cursus* cursus,
     constans Optiones* optiones)
{
    TofusSuperficiesPetitio  petitio;
       TerrenumRupesMateria  facies[TOFUS_FACIERUM + I];
              TerrenumTofus  tofus;
                        b32  pallidus;
                        f32  valores[TOFUS_PARAMETRA];
                        f32  color[III];
                         i8* pixela;
                        i32  n;
                        i32  k;

    si (optiones->terrenum.tofus <= ZEPHYRUM)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < TOFUS_PARAMETRA; k++)
    {
        valores[k] = TOFUS_FAMILIA.parametra[k].initialis;
    }
    pallidus = cursus->locus_tofi_valet
        && cursus->locus_tofi.genus == TERRENUM_TOFI_CONI;
    si (pallidus)
    {
        valores[TOFUS_COLOR] = (f32)TOFUS_COLOR_LACTEUS;
    }
    petitio.valores  = valores;
    petitio.semen    = (i32)optiones->terrenum.semen;
    petitio.latus    = TOFUS_SUPERFICIES_LATUS;
    memset(facies, ZEPHYRUM, magnitudo(facies));
    per (k = ZEPHYRUM; k < TOFUS_FACIERUM; k++)
    {
        petitio.facies = k;
        si (!tofus_superficies_generare(&petitio, cursus->piscina,
            &cursus->tofi_tabulae[k]))
        {
            redde;
        }
        facies[k].color     = &cursus->tofi_tabulae[k].color;
        facies[k].normales  = &cursus->tofi_tabulae[k].normales;
        facies[k].physica   = &cursus->tofi_tabulae[k].physica;
        facies[k].tegula    = TOFUS_SUPERFICIES_TEGULA;
    }
    /* solum nudum colorem in textura ipsa ferre debet */
    cursus->tofi_nudum = cursus->tofi_tabulae[ZEPHYRUM].color;
    n = cursus->tofi_nudum.latitudo * cursus->tofi_nudum.altitudo;
    pixela = (i8*)piscina_allocare(cursus->piscina, (memoriae_index)n
        * IV);
    si (!pixela)
    {
        redde;
    }
    tofus_colorem_strati(valores, ZEPHYRUM, VERUM, color);
    per (k = ZEPHYRUM; k < n * IV; k++)
    {
        pixela[k] = (k & III) == III ? cursus->tofi_nudum.pixela[k]
            : (i8)((f32)cursus->tofi_nudum.pixela[k] * color[k & III]
                * 0.7f / 255.0f);
    }
    cursus->tofi_nudum.pixela     = pixela;
    facies[TOFUS_FACIERUM]        = facies[ZEPHYRUM];
    facies[TOFUS_FACIERUM].color  = &cursus->tofi_nudum;
    /* idem quod plantas regit (_terrenum_parare) */
    tofus = cursus->tofus;
    si (pallidus)
    {
        tofus.color = TOFUS_COLOR_LACTEUS;
    }
    /* via cava trita est: ruinae amotae */
    si (   cursus->locus_tofi_valet
        && cursus->locus_tofi.genus == TERRENUM_TOFI_CAVA)
    {
        tofus.ruina = 0.12f;
    }
    terrenum_tesserae_tofum_ponere(cursus->terra.tesserae, &tofus,
        &facies[TOFUS_FACIES_DURA], &facies[TOFUS_FACIES_MOLLIS],
        &facies[TOFUS_FACIERUM]);
}

vacuum
ambulator_nexus_petrae_conos_parare (
    Cursus* cursus)
{
        constans Genitor* g = genitor_conus_tofi();
       TerrenumTofiConus* coni;
    TerrenumTesseraeOpus* opera;
                  Statua* formae[TERRENUM_TOFI_CONI_FORMAE];
          GenitorPetitio  petitio;
                     s64  ante = fenestra_tempus_ms();
                     i32  numerus;
                     i32  posita = ZEPHYRUM;
                     i32  k;
                     i32  i;
                     i32  j;

    si (   !cursus->locus_tofi_valet
        || cursus->locus_tofi.genus != TERRENUM_TOFI_CONI)
    {
        redde;
    }
    coni   = (TerrenumTofiConus*)piscina_allocare(cursus->piscina,
        TERRENUM_TOFI_CONI_MAXIMI * magnitudo(TerrenumTofiConus));
    opera  = (TerrenumTesseraeOpus*)piscina_allocare(cursus->piscina,
        TERRENUM_TOFI_CONI_MAXIMI * magnitudo(TerrenumTesseraeOpus));
    si (!coni || !opera)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < TERRENUM_TOFI_CONI_FORMAE; k++)
    {
        TerrenumTofiConiForma f = terrenum_tofi_coni_forma(k);

        genitor_petitio_ordinaria(g, &petitio);
        petitio.semen                 = k * XXIX + VII;
        petitio.valores[TOFUS_COLOR]  = (f32)TOFUS_COLOR_LACTEUS;
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "altitudo"), f.altitudo);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "latitudo"), f.latitudo);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "pileus"), f.pileus);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "collum"), f.collum);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "sulci"), f.sulci);
        (vacuum)genitor_valorem_ponere(g, &petitio,
            genitor_parametrum_invenire(g, "cacumina"), f.cacumina);
        formae[k] = genitor_gignere(g, &petitio, cursus->piscina);
        /* texturae omnibus eaedem: pictor eas semel oneret */
        per (i = ZEPHYRUM; k > ZEPHYRUM && formae[k] && formae[ZEPHYRUM]
            && i < formae[k]->texturarum
            && i < formae[ZEPHYRUM]->texturarum; i++)
        {
            constans Imago* a = &formae[ZEPHYRUM]->texturae[i];
                     Imago* b = &formae[k]->texturae[i];

            si (   a->latitudo == b->latitudo
                && a->altitudo == b->altitudo
                && memcmp(a->pixela, b->pixela,
                    (memoriae_index)a->latitudo * a->altitudo * IV)
                        == ZEPHYRUM)
            {
                b->pixela = a->pixela;
            }
        }
    }
    numerus = terrenum_tofi_loci_coni(&cursus->locus_tofi, coni,
        TERRENUM_TOFI_CONI_MAXIMI);
    per (j = ZEPHYRUM; j < numerus; j++)
    {
         constans TerrenumTofiConus* c = &coni[j];
              StereometriaQuaternio  rotatio;

        si (!formae[c->forma])
        {
            perge;
        }
        rotatio.x              = 0.0f;
        rotatio.y              = (f32)sin((f64)(c->gyrus * 0.5f));
        rotatio.z              = 0.0f;
        rotatio.w              = (f32)cos((f64)(c->gyrus * 0.5f));
        opera[posita].pictura  = formae[c->forma];
        opera[posita].gressus  = formae[c->forma];
        opera[posita].locatio  = stereometria_ex_trs(
            stereometria_vector(c->x, c->libra - tofus_unitates(
                terrenum_tofi_coni_forma(c->forma).altitudo), c->z),
            rotatio, stereometria_vector(1.0f, 1.0f, 1.0f));
        posita++;
    }
    (vacuum)terrenum_tesserae_opera_ponere(cursus->terra.tesserae,
        opera, posita);
    imprimere("ambulator: coni tofi: %u, %ld ms\n",
        (insignatus integer)posita,
        (longus)(fenestra_tempus_ms() - ante));
}

interior vacuum
_vallis_spirat (
    vacuum* datum)
{
    ambulator_limen_spirare((Cursus*)datum);
}

vacuum
ambulator_nexus_petrae_moles_parare (
               Cursus* cursus,
    constans Optiones* optiones)
{
    s64 ante = fenestra_tempus_ms();

    si (!cursus->locus_graniti_valet)
    {
        redde;
    }
    cursus->vallis = ambulator_vallem_gignere(&cursus->locus_graniti,
        (s32)optiones->terrenum.operarii, cursus->piscina,
        _vallis_spirat,
        cursus);
    si (!cursus->vallis)
    {
        redde;
    }
    (vacuum)terrenum_tesserae_opera_ponere(cursus->terra.tesserae,
        cursus->vallis->opera, cursus->vallis->posita);
    imprimere("ambulator: moles graniti: %u, %ld ms\n",
        (insignatus integer)cursus->vallis->posita,
        (longus)(fenestra_tempus_ms() - ante));
}

vacuum
ambulator_nexus_petrae_saxa_parare (
    Cursus* cursus)
{
    s64 ante     = fenestra_tempus_ms();
    i32 numerus  = arboretum_saxa_gignere(&cursus->arboretum,
        cursus->piscina);

    numerus = terrenum_tesserae_saxa_ponere(cursus->terra.tesserae,
        cursus->arboretum.saxa, numerus);
    imprimere("ambulator: saxa graniti: formae %u, %ld ms\n",
        (insignatus integer)numerus,
        (longus)(fenestra_tempus_ms() - ante));
}

vacuum
ambulator_nexus_petrae_schisti_parare (
           Cursus* cursus,
    TerrenumRegio* regio)
{
                 s64 ante = fenestra_tempus_ms();

    si (ambulator_schisti_incipere(&cursus->schisti, cursus->piscina,
            cursus->orbis->loca, cursus->orbis->locorum,
            cursus->orbis->cataractae, regio,
            cursus->petrae.directio,
            cursus->petrae.inclinatio,
            (f32)ambulator_radium_tuberis(cursus,
                cursus->picturae_radius, PICTURA_TUBERIS_RADIUS)
                * TERRENUM_TESSERAE_LATUS
                + TERRENUM_TESSERAE_LATUS,
            II, ambulator_nexus_petrae_statua_dimissa, cursus))
    {
        ambulator_schisti_regioni_dare(&cursus->schisti, regio);
    }
    imprimere("insula: formae schisti: %u ex %d locis, %ld ms\n",
        (insignatus integer)cursus->schisti.locorum,
        cursus->orbis->locorum,
        (longus)(fenestra_tempus_ms() - ante));
}

vacuum
ambulator_nexus_petrae_graniti_parare (
           Cursus* cursus,
    TerrenumRegio* regio)
{
    s64 ante = fenestra_tempus_ms();

    si (ambulator_graniti_incipere(&cursus->graniti, cursus->piscina,
            cursus->orbis->loca, cursus->orbis->locorum, regio,
            (f32)ambulator_radium_tuberis(cursus,
                cursus->picturae_radius, PICTURA_TUBERIS_RADIUS)
                * TERRENUM_TESSERAE_LATUS
                + TERRENUM_TESSERAE_LATUS,
            I, ambulator_nexus_petrae_statua_dimissa, cursus))
    {
        ambulator_graniti_regioni_dare(&cursus->graniti,
            cursus->schisti.valet ? &cursus->schisti : NIHIL, regio);
    }
    imprimere("insula: formae graniti: %u ex %d locis, %ld ms\n",
        (insignatus integer)cursus->graniti.formae.locorum,
        cursus->orbis->locorum,
        (longus)(fenestra_tempus_ms() - ante));
}

vacuum
ambulator_nexus_petrae_formas_notare (
                       Cursus* cursus,
           constans character* saxum,
    constans AmbulatorSchisti* s)
{
    character linea[CCLVI];

    si (!s->valet)
    {
        redde;
    }
    sprintf(linea, "formae %s: prope %u (omissae %u), procul"
        " %u ex %u, pendentes %u, triangula procul %u", saxum,
        (insignatus integer)s->numerus, (insignatus integer)s->omissae,
        (insignatus integer)s->procul_numerus,
        (insignatus integer)s->locorum,
        (insignatus integer)s->procul_pendentes,
        (insignatus integer)s->procul_triangula);
    ambulator_notare(cursus, linea);
    imprimere("ambulator: %s\n", linea);
}

vacuum
ambulator_nexus_petrae_formas_procul_addere (
                       Cursus* cursus,
    constans AmbulatorSchisti* s)
{
             i32  liberae;
    StatuaLocata* locus = statua_locatae_spatium(cursus->pro.index,
        s->locorum, &liberae);

    (vacuum)statua_locatae_capere(cursus->pro.index,
        ambulator_schisti_procul_locare(s, locus, liberae));
}

b32
ambulator_nexus_petrae_curare (
    Cursus* cursus,
       f32  x,
       f32  z)
{
    TerrenumTesseraeNumeri n;
                       b32 quieta;
                       b32 mutata;

    si (   !cursus->schisti.valet && !cursus->graniti.formae.valet
        && !cursus->graniti.strues.valet)
    {
        redde FALSUM;
    }
    terrenum_tesserae_numeri(cursus->terra.tesserae, &n);
    quieta = n.pendentes == ZEPHYRUM && n.soli_pendentes == ZEPHYRUM
        && n.graminis_pendentes == ZEPHYRUM && n.relicta == ZEPHYRUM;
    mutata = ambulator_schisti_curare(&cursus->schisti, x, z, quieta);
    mutata = ambulator_schisti_curare(&cursus->graniti.formae, x, z,
        quieta) || mutata;
    redde ambulator_schisti_curare(&cursus->graniti.strues, x, z,
        quieta) || mutata;
}
