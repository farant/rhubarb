/* harena_descensus_pictura.c - vide harena_descensus_pictura.h */

#include "harena_descensus_pictura.h"
#include "harena_ludicrum.h"
#include "harena_musica.h"
#include "partes_forma.h"
#include <math.h>
#include <string.h>

/* oculus in scaena: deorsum in schirmo est -x +z */
#define SCAENAE_FOCUS 3.4f
/* duo: ultra distantiam hanc oculus recedit */
#define RECESSUS_AB   7.0f
#define RECESSUS_PER  0.05f
#define NATANTIS_ANULI XXIV        /* gradus inter anulos natantis */

b32
harena_descensus_picturam_creare (
    HarenaDescensusPictura* p,
                   Piscina* piscina,
             HarenaPictura* pictura,
             StatuaPictrix* pictrix,
        HarenaGigasPictura* gigantis)
{
    memset(p, ZEPHYRUM, magnitudo(*p));
    p->pictura      = pictura;
    p->pictrix      = pictrix;
    p->gigantis     = gigantis;
    p->hypogei      = harena_hypogeum_pictura_creare(piscina);
    p->mercium      = harena_merces_pictura_creare(piscina);
    p->iactuum      = harena_iactus_pictura_creare(piscina);
    p->elementorum  = harena_elementa_pictura_creare(piscina);
    p->ictuum       = harena_ictus_pictura_creare(piscina);
    p->faucium      = harena_fauces_pictura_creare(piscina);
    p->machinarum   = harena_machinae_pictura_creare(piscina);
    p->saltus       = harena_saltus_pictura_creare(piscina);
    p->carrus       = harena_carrus_pictura_creare(piscina);
    p->vorago       = harena_vorago_pictura_creare(piscina);
    p->circus       = harena_circus_pictura_creare(piscina);
    p->bellum       = harena_bellum_pictura_creare(piscina);
    p->turba        = harena_turba_pictura_creare(piscina);
    p->furtum       = harena_furti_pictura_creare(piscina, NIHIL);
    redde pictura && gigantis && p->hypogei && p->mercium && p->saltus
        && p->carrus && p->vorago && p->bellum && p->iactuum
        && p->elementorum && p->ictuum && p->faucium && p->circus
        && p->machinarum && p->furtum && p->turba;
}

/* quota pars gradus proximi tempore @mundi transierit */
interior f32
_pars_gradus (
    constans Pugna* pugna,
               f32  mundi)
{
    f32 pars = mundi / PUGNA_DT - (f32)pugna->passus + 1.0f;

    redde pars < 0.0f ? 0.0f : pars > 1.0f ? 1.0f : pars;
}

interior vacuum
_ictus_locare (
    HarenaDescensusPictura* p,
             StatuaLocatae* index,
                       f32  mundi)
{
    si (p->pugna)
    {
        harena_ictus_locare(p->ictuum, &p->descensus->ictus, p->pugna,
            index, _pars_gradus(p->pugna, mundi));
    }
}

/* iactus et arcus; hos manus personarum postea sequuntur */
interior vacuum
_iactus_locare (
    HarenaDescensusPictura* p,
             StatuaLocatae* index,
                       f32  mundi)
{
    constans HarenaIactus* iactus = &p->descensus->iactus;
                      i32  k;

    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
                 HerosArcus  arcus;
                        f32  scala  = 1.0f;
            constans Statua* statua = harena_picturae_statua(p->pictura,
                k, &scala);

        harena_iactus_picturam_figurae(p->iactuum, k, statua, scala);
        arcus = harena_iactus_arcum_invenire(p->iactuum, iactus, k,
            mundi);
        harena_picturam_arcum_ponere(p->pictura, k, &arcus);
    }
    harena_iactus_locare(p->iactuum, iactus, index, mundi);
}

/* solum et, si adest, gigas eius */
interior vacuum
_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaDescensusPictura* p = (HarenaDescensusPictura*)datum;
   constans HarenaHypogeum* h = &p->descensus->hypogeum;

    harena_hypogeum_locare(p->hypogei, index, mundi);
    harena_machinae_locare(p->machinarum, p->descensus->machinae, h,
        index, p->pugna ? _pars_gradus(p->pugna, mundi) : 1.0f);
    harena_fauces_locare(p->faucium, index);
    harena_merces_locare(p->mercium, &p->descensus->merces, h, index,
        mundi);
    _iactus_locare(p, index, mundi);
    harena_elementa_locare(p->elementorum, &p->descensus->elementa, h,
        p->descensus->iactus.agitur ? &p->descensus->iactus.missilia
            : NIHIL, p->pugna, index, mundi,
        harena_iactus_pars(&p->descensus->iactus, mundi));
    _ictus_locare(p, index, mundi);
    si (p->additum)
    {
        p->additum(p->additi_contextus, index, mundi);
    }
    si (p->gigas_pingitur && harena_hypogeum_patet(h, h->solum.arena))
    {
        harena_gigas_locare(p->gigantis, index, mundi);
    }
}

interior vacuum
_illuminare (
                    vacuum* datum,
    constans StatuaLocatae* index,
                       f32  mundi,
          StatuaPictrixLux* lux)
{
    HarenaDescensusPictura* p = (HarenaDescensusPictura*)datum;
                       f32  locus[III];

    si (!p->lumen || !p->pugna)
    {
        redde;
    }
    locus[ZEPHYRUM]  = p->pugna->athletae[ZEPHYRUM].x;
    locus[I]         = p->pugna->athletae[ZEPHYRUM].y + 1.0f;
    locus[II]        = p->pugna->athletae[ZEPHYRUM].z;
    (vacuum)harena_lumen_accendere(p->lumen, p->hypogei,
        &p->descensus->hypogeum, index, locus, mundi, lux);
}

vacuum
harena_descensus_picturam_illuminare (
    HarenaDescensusPictura* p,
               HarenaLumen* lumen)
{
    p->lumen = lumen;
}

/* campus belli cum potentiis lusoris */
interior vacuum
_bellum_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaDescensusPictura* p = (HarenaDescensusPictura*)datum;
  constans HarenaDescensus* d = p->descensus;
   constans HarenaHypogeum* h = &d->bellum->facies;
                       f32  pars = p->pugna
                           ? _pars_gradus(p->pugna, mundi) : 1.0f;

    harena_bellum_locare(p->bellum, index, mundi, pars);
    harena_merces_locare(p->mercium, &d->merces, h, index, mundi);
    _iactus_locare(p, index, mundi);
    harena_elementa_locare(p->elementorum, &d->elementa, h,
        d->iactus.agitur ? &d->iactus.missilia : NIHIL, p->pugna, index,
        mundi, harena_iactus_pars(&d->iactus, mundi));
    _ictus_locare(p, index, mundi);
    si (d->bellum->altum)
    {
        harena_gigas_locare(p->gigantis, index, mundi);
    }
}

/* campus turbae cum potentiis lusoris et gigante */
interior vacuum
_turbam_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaDescensusPictura* p = (HarenaDescensusPictura*)datum;
  constans HarenaDescensus* d = p->descensus;
   constans HarenaHypogeum* h = &d->turba->facies;
                       f32  pars = p->pugna
                           ? _pars_gradus(p->pugna, mundi) : 1.0f;

    harena_turba_locare(p->turba, index, p->pugna, mundi, pars);
    harena_merces_locare(p->mercium, &d->merces, h, index, mundi);
    _iactus_locare(p, index, mundi);
    harena_elementa_locare(p->elementorum, &d->elementa, h,
        d->iactus.agitur ? &d->iactus.missilia : NIHIL, p->pugna, index,
        mundi, harena_iactus_pars(&d->iactus, mundi));
    _ictus_locare(p, index, mundi);
    si (p->gigas_pingitur)
    {
        harena_gigas_locare(p->gigantis, index, mundi);
    }
}

/* gigantes soli praesentis, @numerus; NIHIL: nullus pingendus */
interior constans Gigas*
_gigas_praesens (
        constans HarenaDescensus*  d,
             constans GigasMores** mores,
                             i32*  numerus)
{
    constans HarenaHypogeum* h = &d->hypogeum;

    *numerus = I;
    si (d->in_turba)
    {
        *mores = &d->turba->gigantis;
        redde d->turba->gigas.adest ? &d->turba->gigas : NIHIL;
    }
    si (d->in_voragine)
    {
        constans HarenaVorago* v = d->vorago;

        *mores    = &v->aula.mores;
        *numerus  = v->aula.gigantes.numerus;
        redde v->phasis >= HARENA_VORAGO_RECESSUS
            && v->phasis < HARENA_VORAGO_SCALAE
            && !v->aula.gigas_devoratus ? v->aula.gigantes.singuli
            : NIHIL;
    }
    si (   harena_descensus_extra_hypogeum(d)
        || h->gigantes.numerus == ZEPHYRUM)
    {
        redde NIHIL;
    }
    *mores    = harena_hypogeum_custodis_mores(h);
    *numerus  = h->gigantes.numerus;
    redde h->gigantes.singuli;
}

/* in castello ligneo heroes sunt personae quas nemo elegit; stant ut
 * pictae, tempus nullum */
interior vacuum
_heroes_locare (
    HarenaDescensusPictura* p,
             StatuaLocatae* index)
{
    i32 prima   = harena_picturae_persona(p->pictura, ZEPHYRUM);
    i32 altera  = p->pugna && p->pugna->athletarum > I
        ? harena_picturae_persona(p->pictura, I) : prima;
    i32 k;

    per (k = ZEPHYRUM; k < HARENA_HEROES; k++)
    {
        StereometriaMatrix locus;
                       i32 varietas;
                       i32 persona;

        si (!harena_vorago_heros_visus(p->vorago, k, &locus, &varietas))
        {
            perge;
        }
        per (persona = ZEPHYRUM; persona < PERSONAE_LUDI; persona++)
        {
            si (   persona    != prima && persona != altera
                && varietas-- == ZEPHYRUM)
            {
                harena_picturam_personam_locare(p->pictura, index, k,
                    persona, &locus, 0.0f);
                frange;
            }
        }
    }
}

/* solum voraginis et gigas qui in id cadit */
interior vacuum
_voraginem_locare (
           vacuum* datum,
    StatuaLocatae* index,
              f32  mundi)
{
    HarenaDescensusPictura* p = (HarenaDescensusPictura*)datum;

    harena_vorago_locare(p->vorago, index, mundi);
    _heroes_locare(p, index);
    si (p->gigas_pingitur)
    {
        harena_gigas_locare(p->gigantis, index, mundi);
    }
}

b32
harena_descensus_picturam_locare (
      HarenaDescensusPictura* p,
    constans HarenaDescensus* d,
              constans Pugna* pugna)
{
    i32 k;

    p->descensus       = d;
    p->gigas_pingitur  = FALSUM;
    per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
    {
        harena_picturam_demittere(p->pictura, k, FALSUM);
    }
    harena_gigas_picturam_dimittere(p->gigantis, p->pictura);
    harena_picturam_athletas_celare(p->pictura, d->in_voragine
        || d->in_circo);
    harena_picturam_libere(p->pictura, NIHIL, ZEPHYRUM);
    harena_picturam_fauces_ponere(p->pictura, 0.0f, 0.0f, 0.0f);
    harena_fauces_picturam_vacare(p->faucium, p->pictura);
    harena_picturam_lucem_ponere(p->pictura, NIHIL, NIHIL);
    p->pugna = NIHIL;             /* loci prioris */
    harena_furti_picturam_dimittere(p->furtum, p->pictura);
    si (!d->in_circo)
    {
        harena_circus_picturam_dimittere(p->circus, p->pictrix);
    }
    si (!d->in_turba)
    {
        harena_turba_picturam_dimittere(p->turba, p->pictrix);
    }
    alioquin
    {
        harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
        harena_carrus_picturam_dimittere(p->carrus, p->pictrix);
        harena_vorago_picturam_dimittere(p->vorago, p->pictrix);
        harena_bellum_picturam_dimittere(p->bellum, p->pictrix);
        si (!harena_turba_picturam_incipere(p->turba, p->pictrix,
            d->turba))
        {
            redde FALSUM;
        }
        harena_picturam_locum_ponere(p->pictura, _turbam_locare, p);
        harena_picturam_a_latere(p->pictura, NIHIL);
        redde VERUM;
    }
    si (d->in_bello)
    {
        harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
        harena_carrus_picturam_dimittere(p->carrus, p->pictrix);
        harena_vorago_picturam_dimittere(p->vorago, p->pictrix);
        si (!harena_bellum_picturam_incipere(p->bellum, p->pictrix,
            d->bellum))
        {
            redde FALSUM;
        }
        harena_picturam_locum_ponere(p->pictura, _bellum_locare, p);
        harena_picturam_a_latere(p->pictura, NIHIL);
        redde VERUM;
    }
    harena_bellum_picturam_dimittere(p->bellum, p->pictrix);
    si (d->in_voragine)
    {
        harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
        harena_carrus_picturam_dimittere(p->carrus, p->pictrix);
        si (!harena_vorago_picturam_incipere(p->vorago, p->pictrix,
            d->vorago))
        {
            redde FALSUM;
        }
        harena_picturam_locum_ponere(p->pictura, _voraginem_locare, p);
        redde VERUM;
    }
    harena_vorago_picturam_dimittere(p->vorago, p->pictrix);
    si (d->in_furto)
    {
        harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
        harena_carrus_picturam_dimittere(p->carrus, p->pictrix);
        harena_picturam_a_latere(p->pictura, NIHIL);
        harena_furti_picturam_incipere(p->furtum, p->pictura, d->furtum,
            pugna, (i32)(d->semen % (i64)M));
        redde VERUM;
    }
    si (d->in_circo)
    {
        harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
        harena_carrus_picturam_dimittere(p->carrus, p->pictrix);
        si (!harena_circus_picturam_incipere(p->circus, p->pictrix,
            p->pictura, d->circus))
        {
            redde FALSUM;
        }
        harena_picturam_a_latere(p->pictura, NIHIL);
        harena_picturam_locum_ponere(p->pictura, harena_circus_locare,
            p->circus);
        redde VERUM;
    }
    si (d->in_carro)
    {
        harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
        si (!harena_carrus_picturam_incipere(p->carrus, p->pictrix,
            d->carrus))
        {
            redde FALSUM;
        }
        harena_picturam_locum_ponere(p->pictura, harena_carrus_locare,
            p->carrus);
        redde VERUM;
    }
    harena_carrus_picturam_dimittere(p->carrus, p->pictrix);
    si (d->in_saltu)
    {
        si (!harena_saltus_picturam_incipere(p->saltus, p->pictrix,
            d->saltus))
        {
            redde FALSUM;
        }
        harena_picturam_locum_ponere(p->pictura, harena_saltus_locare,
            p->saltus);
        redde VERUM;
    }
    harena_saltus_picturam_dimittere(p->saltus, p->pictrix);
    harena_picturam_locum_ponere(p->pictura, _locare, p);
    harena_picturam_lucem_ponere(p->pictura, _illuminare, p);
    harena_picturam_a_latere(p->pictura, NIHIL);
    harena_hypogeum_picturam_incipere(p->hypogei, &d->hypogeum);
    redde VERUM;
}

/* pulvis sub pede currentis; densior dum contra motum vertitur */
interior vacuum
_pulverem_cursus (
    HarenaDescensusPictura* p,
            constans Pugna* pugna)
{
    i32 k;

    per (k = ZEPHYRUM; k < pugna->athletarum; k++)
    {
        constans SaltatorLusor* l = &p->descensus->saltus->ludi[k]
            .lusor;
                           f32 v = l->vx < 0.0f ? -l->vx : l->vx;
                           b32 vertitur = l->vx * l->facies < 0.0f;

        si (   !l->in_solo || v < (vertitur ? 1.5f : 6.0f)
            || pugna->passus % (vertitur ? II : IX) != ZEPHYRUM)
        {
            perge;
        }
        harena_picturam_spargere(p->pictura, HARENA_FRUSTUM_PULVERIS,
            pugna->athletae[k].x, pugna->athletae[k].y + 0.1f, 0.0f,
            vertitur ? II : I, 1.0f, vertitur ? 0.24f : 0.16f, 0.35f);
    }
}

/* capsa imum tegit: loquentes in partem superiorem moventur */
interior vacuum
_scaenam_spectare (
    HarenaDescensusPictura* p,
            constans Pugna* pugna)
{
    si (!harena_descensus_scaena_agitur(p->descensus))
    {
        si (p->scaena_spectatur)
        {
            harena_picturae_focum_ponere(p->pictura, 0.0f, 0.0f, 0.0f);
        }
        p->scaena_spectatur = FALSUM;
        redde;
    }
    p->scaena_spectatur = VERUM;
    harena_picturae_focum_ponere(p->pictura, pugna->athletae[ZEPHYRUM].x
        - SCAENAE_FOCUS, pugna->athletae[ZEPHYRUM].z + SCAENAE_FOCUS,
        1.0f);
}

vacuum
harena_descensus_picturam_gradui (
    HarenaDescensusPictura* p,
            constans Pugna* pugna)
{
    i32 k;

    p->pugna = pugna;
    harena_picturam_primum_sequi(p->pictura,
        harena_descensus_commilito_adest(p->descensus));
    si (p->descensus->in_furto)
    {
        harena_furti_picturam_gradui(p->furtum, p->pictura, pugna);
        redde;
    }
    si (p->descensus->in_saltu)
    {
        harena_saltus_picturam_gradui(p->saltus);
        _pulverem_cursus(p, pugna);
        redde;
    }
    si (p->descensus->in_carro)
    {
        harena_carrus_picturam_gradui(p->carrus);
        harena_carrus_picturam_scintillare(p->carrus, p->pictura);
        per (k = ZEPHYRUM; k < PUGNA_ATHLETAE; k++)
        {
            harena_picturam_demittere(p->pictura, k,
                p->descensus->carrus->latera[k].demissus > ZEPHYRUM);
        }
        redde;
    }
    si (p->descensus->in_circo)
    {
        harena_circus_picturam_gradui(p->circus);
        redde;
    }
    si (p->descensus->in_voragine)
    {
        harena_picturam_athletas_celare(p->pictura,
            !harena_vorago_persona(p->descensus->vorago));
        harena_vorago_picturam_gradui(p->vorago);
        redde;
    }
    si (p->descensus->in_bello)
    {
        harena_bellum_picturam_gradui(p->bellum, p->pictura);
        _scaenam_spectare(p, pugna);
    }
    alioquin si (p->descensus->in_turba)
    {
        harena_turba_picturam_gradui(p->turba, p->pictura, pugna);
    }
    alioquin
    {
        harena_hypogeum_picturam_gradui(p->hypogei,
            &p->descensus->hypogeum);
        harena_fauces_picturam_gradui(p->faucium,
            p->descensus->fauces, p->pictura);
        harena_machinae_picturam_gradui(p->descensus->machinae,
            p->pictura);
    }
    harena_ictus_picturam_gradui(&p->descensus->ictus, p->pictura);
    harena_iactus_picturam_gradui(&p->descensus->iactus, p->pictura);
    harena_elementa_picturam_gradui(p->elementorum,
        &p->descensus->elementa, p->descensus->iactus.agitur
            ? &p->descensus->iactus.missilia : NIHIL, pugna,
        p->pictura);
}

vacuum
harena_descensus_gigantem_gradui (
    HarenaDescensusPictura* p,
            constans Pugna* pugna,
      constans HarenaMores* visus)
{
    constans GigasMores* mores = NIHIL;
                    i32  numerus;
         constans Gigas* g = _gigas_praesens(p->descensus, &mores,
             &numerus);

    si (p->descensus->in_bello)
    {
        constans HarenaBellum* b = p->descensus->bellum;
          constans GigasMores* ducum[HARENA_BELLI_DUCES];
                          i32  k;

        per (k = ZEPHYRUM; k < HARENA_BELLI_DUCES; k++)
        {
            ducum[k] = harena_bellum_ducis_mores(b, k);
        }
        si (b->altum)
        {
            harena_gigas_picturam_vagorum_gradui(p->gigantis,
                p->pictura, b->duces, HARENA_BELLI_DUCES, pugna, ducum,
                visus);
        }
        redde;
    }
    si (!g)
    {
        si (   p->gigas_pingitur && (p->descensus->in_voragine
            || p->descensus->in_turba))
        {
            harena_gigas_picturam_dimittere(p->gigantis, p->pictura);
            p->gigas_pingitur = FALSUM;
        }
        redde;
    }
    si (!p->gigas_pingitur)
    {
        harena_gigas_picturam_incipere(p->gigantis, p->pictura, g,
            numerus, pugna);
        p->gigas_pingitur = VERUM;
    }
    harena_gigas_picturam_gradui(p->gigantis, p->pictura, g, numerus,
        pugna, mores, visus);
    si (   p->descensus->in_voragine || p->descensus->in_turba
        || gigantes_dormiunt(&p->descensus->hypogeum.gigantes)
        || p->descensus->hypogeum.gigas_victus)
    {
        /* dormientem aut mortuum oculus non sequitur */
        harena_picturae_focum_ponere(p->pictura, 0.0f, 0.0f, 0.0f);
    }
}

vacuum
harena_descensus_effigiem_pingere (
             HarenaDescensusPictura* p,
                            Pictrix* pictrix,
           constans TabulaPixelorum* tabula,
    constans ScaenaSermonisFenestella* f)
{
    constans ScaenaSermonis* s = &p->descensus->bellum->scaena;
    i32 x;
    i32 y;
    i32 latitudo;
    i32 altitudo;

    si (   f->latitudo > ZEPHYRUM && scaena_sermonis_pars(s) && p->pugna
        && pictrix_tabulae_locus(pictrix, tabula, f->x, f->y,
            f->latitudo, f->altitudo, &x, &y, &latitudo, &altitudo))
    {
        (vacuum)harena_picturam_effigiem_pingere(p->pictura, p->pictrix,
            pictrix, scaena_sermonis_pars(s)->quis,
            (f32)p->pugna->passus * PUGNA_DT,
            scaena_sermonis_loquitur(s), x, y, latitudo, altitudo);
    }
}

vacuum
harena_descensus_sonare (
    constans HarenaDescensus* d,
                 HarenaSonus* sonus)
{
    constans GigasMores* mores;
                    i32  numerus;
                    i32  k;

    harena_sonum_musicae(sonus, harena_musica_carmen(d),
        harena_musica_transitus(d));
    si (d->in_saltu)
    {
        redde;
    }
    si (d->in_furto)
    {
        harena_furtum_sonare(d->furtum, sonus);
        si (d->merces.capti > ZEPHYRUM)
        {
            harena_sonum_rei(sonus, HARENA_SONUS_NUMMUS);
        }
        redde;
    }
    si (d->in_carro || d->in_circo)
    {
        per (k = ZEPHYRUM; d->in_carro && k < PUGNA_ATHLETAE; k++)
        {
            harena_sonum_rotarum(sonus, k, d->carrus->corpora[k].x,
                harena_carrus_rotae(d->carrus, k));
        }
        si (d->merces.capti > ZEPHYRUM)
        {
            harena_sonum_rei(sonus, HARENA_SONUS_NUMMUS);
        }
        redde;
    }
    si (d->in_voragine)
    {
        si (d->merces.capti > ZEPHYRUM)
        {
            harena_sonum_rei(sonus, HARENA_SONUS_NUMMUS);
        }
        si (d->vorago->devorati > d->vorago->nummi)
        {
            harena_sonum_rei(sonus, d->vorago->maxima > 0.4f
                ? HARENA_SONUS_VORAT_MAGNUM : HARENA_SONUS_VORAT);
        }
        si (_gigas_praesens(d, &mores, &numerus))
        {
            per (k = ZEPHYRUM; k < numerus; k++)
            {
                harena_sonum_gigantis(sonus,
                    &d->vorago->aula.gigantes.singuli[k]);
            }
        }
        redde;
    }
    per (k = ZEPHYRUM; !d->in_bello && !d->in_turba
        && k < d->hypogeum.gigantes.numerus; k++)
    {
        harena_sonum_gigantis(sonus, &d->hypogeum.gigantes.singuli[k]);
    }
    per (k = ZEPHYRUM; d->in_bello && k < HARENA_BELLI_DUCES; k++)
    {
        si (harena_bellum_dux_auditur(d->bellum, k))
        {
            harena_sonum_gigantis(sonus, &d->bellum->duces[k]);
        }
    }
    si (d->merces.capti > ZEPHYRUM)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_NUMMUS);
    }
    si (d->merces.emit)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_EMPTIO);
    }
    si (d->merces.asseclae.sanati > ZEPHYRUM)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_SANAT);
    }
    si (d->merces.negat)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_NEGAT);
    }
    si (d->fauces->modo > ZEPHYRUM)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_VORAT_MAGNUM);
    }
    si (d->fauces->negatum)
    {
        harena_sonum_rei(sonus, HARENA_SONUS_NEGAT);
    }
    si (d->in_bello)
    {
        harena_bellum_sonare(d->bellum, sonus);
    }
    alioquin si (d->in_turba)
    {
        harena_turba_sonare(d->turba, sonus);
    }
    alioquin
    {
        harena_machinae_sonare(d->machinae, sonus);
    }
    harena_ictus_sonare(&d->ictus, sonus);
    harena_iactus_sonare(&d->iactus, sonus);
    harena_elementa_sonare(&d->elementa, sonus);
}

interior vacuum
_aspergere (
    HarenaDescensusPictura* p,
               HarenaSonus* sonus,
                       f32  x,
                       f32  z)
{
    harena_picturam_spargere(p->pictura, HARENA_FRUSTUM_LIMACIS, x,
        PARTES_AQUAE_LIBRA, z, XII, 7.0f, 0.26f, 0.7f);
    harena_picturam_spargere(p->pictura, HARENA_FRUSTUM_STELLAE, x,
        PARTES_AQUAE_LIBRA + 0.1f, z, XXVI, 9.0f, 0.2f, 0.6f);
    harena_hypogeum_anulos_ponere(p->hypogei, x, z);
    harena_sonum_rei(sonus, HARENA_SONUS_ASPERGO);
}

vacuum
harena_descensus_aquam_gradui (
    HarenaDescensusPictura* p,
            constans Pugna* prior,
            constans Pugna* pugna,
               HarenaSonus* sonus)
{
    b32 aqua = !harena_descensus_extra_hypogeum(p->descensus)
        && harena_hypogeum_aquosum(&p->descensus->hypogeum);
    i32 k;

    harena_sonum_aquae(sonus, aqua ? 1.0f : 0.0f);
    per (k = ZEPHYRUM; aqua && k < pugna->athletarum; k++)
    {
        constans PugnaAthleta* a = &pugna->athletae[k];

        si (   prior->athletae[k].y >= PARTES_AQUAE_LIBRA
            && a->y < PARTES_AQUAE_LIBRA)
        {
            _aspergere(p, sonus, a->x, a->z);
        }
        alioquin si (   a->natat && a->in_solo
                     && a->vx * a->vx + a->vz * a->vz > 1.0f
                     && (pugna->passus + k * NATANTIS_ANULI / II)
                     % NATANTIS_ANULI == ZEPHYRUM)
        {
            harena_hypogeum_anulos_ponere(p->hypogei, a->x, a->z);
        }
    }
    per (k = ZEPHYRUM; aqua && k < PUGNA_CREATURAE; k++)
    {
        constans PugnaCreatura* c = &pugna->creaturae[k];

        si (   c->id != ZEPHYRUM && c->id == prior->creaturae[k].id
            && prior->creaturae[k].y >= PARTES_AQUAE_LIBRA
            && c->y < PARTES_AQUAE_LIBRA)
        {
            _aspergere(p, sonus, c->x, c->z);
        }
    }
}

vacuum
harena_descensus_oculus (
    HarenaDescensusPictura* p,
                       f32  pars)
{
    HarenaOculusLateralis oculus;
        HarenaOculusLiber liberi[HARENA_PICTURAE_OCULI];

    si (p->descensus->in_saltu)
    {
        harena_saltus_oculus(p->saltus, pars, &oculus);
        harena_picturam_a_latere(p->pictura, &oculus);
    }
    si (p->descensus->in_carro)
    {
        harena_carrus_oculus(p->carrus, pars, &oculus);
        harena_picturam_a_latere(p->pictura, &oculus);
    }
    si (p->descensus->in_circo)
    {
        harena_picturam_libere(p->pictura, liberi, harena_circus_oculos(
            p->circus, pars, liberi));
    }
    si (p->descensus->in_voragine)
    {
        f32 x;
        f32 z;
        f32 radius;

        harena_vorago_oculus(p->vorago, pars, &oculus);
        harena_picturam_a_latere(p->pictura, &oculus);
        harena_vorago_foramen_visum(p->vorago, &x, &z, &radius);
        harena_picturam_fauces_ponere(p->pictura, x, z, radius);
    }
    si (!harena_descensus_extra_hypogeum(p->descensus))
    {
        harena_fauces_picturam_ponere(p->faucium, p->pictura, pars);
    }
}

vacuum
harena_recessum_curare (
               f32* recessus,
    constans Pugna* pugna,
               b32  duo)
{
    constans PugnaAthleta* a     = pugna->athletae;
                      f32  meta  = 0.0f;

    si (duo && pugna->athletarum > I)
    {
        f32 x = a[I].x - a[ZEPHYRUM].x;
        f32 z = a[I].z - a[ZEPHYRUM].z;
        f32 d = (f32)sqrt((f64)(x * x + z * z));

        meta = d > RECESSUS_AB ? (d - RECESSUS_AB) * RECESSUS_PER
            : 0.0f;
    }
    *recessus += (meta - *recessus) * 0.08f;
}

vacuum
harena_descensus_voces_scribere (
    constans HarenaDescensusPictura* p,
                   constans Pictrix* pictrix,
                    HarenaScriptura* s)
{
    constans HarenaVoragoVoces* voces;
                           i32  latitudo;
                           i32  altitudo;
                           i32  locus_x;
                           i32  locus_y;
                           i32  lata;
                           i32  alta;
                           i32  k;

    si (!p->descensus || !p->descensus->in_voragine || s->tacet)
    {
        redde;
    }
    pictrix_magnitudo(pictrix, &latitudo, &altitudo);
    si (   !altitudo || !pictrix_tabulae_locus(pictrix, s->tabula,
        ZEPHYRUM, ZEPHYRUM, s->tabula->latitudo, s->tabula->altitudo,
        &locus_x, &locus_y, &lata, &alta) || !lata || !alta)
    {
        redde;
    }
    voces = &p->descensus->vorago->voces;
    per (k = ZEPHYRUM; k < HARENA_VOCES; k++)
    {
        constans HarenaVox* vox = &voces->singulae[k];
                       f32  x;
                       f32  y;

        si (   vox->adest && harena_vorago_punctum_visum(p->vorago,
            (f32)latitudo / (f32)altitudo, vox->x, vox->y, vox->z, &x,
            &y))
        {
            x = (x * (f32)latitudo - (f32)(s32)locus_x) / (f32)lata;
            y = (y * (f32)altitudo - (f32)(s32)locus_y) / (f32)alta;
            harena_scriptura_vocem(s, vox, (s32)(x
                * (f32)s->tabula->latitudo), (s32)(y
                * (f32)s->tabula->altitudo));
        }
    }
}
