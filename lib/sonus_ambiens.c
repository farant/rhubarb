/* sonus_ambiens.c - Sonus ambiens (sonus_ambiens.h) */

#include "sonus_ambiens.h"
#include "auditus.h"
#include "sonitus.h"
#include "sonus_plagula.h"
#include "sonus_wav.h"
#include <math.h>
#include <stdio.h>
#include <string.h>

#define SONUS_CIRCULI_SECUNDAE  IX     /* longitudo tabulae iterantis */
#define SONUS_IUNCTURA          SONUS_FREQUENTIA  /* I s mixta */
#define SONUS_CIRCULI_VIS       0.09f  /* vis tabulae iterantis, ut
                                        * auris pensat
                                        * (sonus_loci_vis) */
#define SONUS_CLAMORIS_PROPE       6.0f   /* intra: balatus plenus */
#define SONUS_CLAMORIS_PROCUL      70.0f  /* ultra: tacitus */
#define SONUS_CLAMORIS_LUCRUM      0.8f
#define SONUS_VOCIS_APEX        0.7f   /* apex plagulae vocum */
#define SONUS_CIRCULI_MAXIMA    XLV    /* s plagulae iterantis */
#define SONUS_VOCUM_MAXIMA      CXX    /* s plagulae vocum inspecta */
#define SONUS_AULAE_INTERVALLUM 0.5f   /* s inter iussa aulae */
#define SONUS_LOCI_INTERVALLUM  0.25f  /* s inter lectiones loci */
#define SONUS_IUSSI_INTERVALLUM 0.05f  /* s inter iussa lucri */

/* plagula "<via>/<fons>.wav" aut .qoa (sonus_plagula.h) ut exempla
 * mono SONUS_FREQUENTIAE in piscina 'destinatio': ad 'secundae' prima tonsa, stereo in medium
 * plicata, frequentia aliena conversa. NIHIL: plagula abest aut forma
 * non accepta */
interior f32*
_ex_plagula (
                SonusAmbiens* s,
    constans character* fons,
                   i32  secundae,
               Piscina* destinatio,
                   i32* longitudo)
{
    character  via[DXII];
      Piscina* p;
     SonusWav  wav;
     SonusWav  simplex;
          f32* x = NIHIL;
          i32  k;

    si (!s->forma.via(s->forma.contextus, fons, via,
            (i32)magnitudo(via)))
    {
        redde NIHIL;
    }
    p = piscina_generare_dynamicum("sonus_ambiens_sonus",
        (memoriae_index)(IV * M * M));
    si (!p)
    {
        redde NIHIL;
    }
    si (!sonus_plagulam_legere(via, secundae, p, &wav, NIHIL))
    {
        imprimere("%s: sonus: %s: forma non accepta\n",
            s->forma.titulus, via);
        piscina_destruere(p);
        redde NIHIL;
    }
    simplex.quadra      = wav.quadra;
    simplex.canales     = I;
    simplex.frequentia  = wav.frequentia;
    si (simplex.quadra / wav.frequentia >= secundae)
    {
        simplex.quadra = secundae * wav.frequentia;
    }
    simplex.exempla = (f32*)piscina_allocare(p,
        (memoriae_index)(simplex.quadra + I) * magnitudo(f32));
    si (simplex.exempla)
    {
        per (k = ZEPHYRUM; k < simplex.quadra; k++)
        {
            simplex.exempla[k] = wav.canales == II
                ? 0.5f * (wav.exempla[II * k]
                    + wav.exempla[II * k + I])
                : wav.exempla[k];
        }
        si (   simplex.frequentia != SONUS_FREQUENTIA
            && !sonus_wav_frequentiam_convertere(&simplex,
                   SONUS_FREQUENTIA, p, &simplex))
        {
            imprimere("%s: sonus: %s: frequentia %u non"
                " conversa (omissa)\n", s->forma.titulus, via,
                (insignatus integer)wav.frequentia);
        }
        alioquin
        {
            x = (f32*)piscina_allocare(destinatio,
                (memoriae_index)(simplex.quadra + I) * magnitudo(f32));
        }
    }
    si (x)
    {
        memcpy(x, simplex.exempla,
            (memoriae_index)simplex.quadra * magnitudo(f32));
        *longitudo = simplex.quadra;
        s->plagulae++;
    }
    piscina_destruere(p);
    redde x;
}

/* sonitus praeparatus sine involucro, IX secundae */
interior f32*
_generare (
                SonusAmbiens* s,
          constans character* fons,
                         i64  semen,
                         i32* longitudo)
{
    constans SonitusParametra* p = sonitus_praeparatum(fons);
             SonitusParametra  q;
                          f32* x;
                          i32  n;

    si (!p)
    {
        redde NIHIL;
    }
    q           = *p;
    q.impetus   = 0.0f;
    q.remissio  = 0.0f;
    q.ictus     = 0.0f;
    q.varietas  = 0.0f;
    q.mora      = (f32)SONUS_CIRCULI_SECUNDAE;
    n           = sonitus_longitudo(&q, semen);
    x           = (f32*)piscina_allocare(s->piscina,
        (memoriae_index)n * magnitudo(f32));
    si (!x)
    {
        redde NIHIL;
    }
    (vacuum)sonitus_reddere(&q, semen, x, n);
    *longitudo = n;
    redde x;
}

i32
sonus_ambiens_circulum_iungere (
    f32* x,
    i32  n,
    f32* factor)
{
    i32 k;

    *factor = 0.0f;
    si (!x || n <= IV * SONUS_IUNCTURA)
    {
        redde ZEPHYRUM;
    }
    n -= SONUS_IUNCTURA;
    per (k = ZEPHYRUM; k < SONUS_IUNCTURA; k++)
    {
        f64 pars = ((f64)k + 0.5) / (f64)SONUS_IUNCTURA
            * 1.5707963267948966;

        x[k] = (f32)((f64)x[k] * sin(pars)
            + (f64)x[n + k] * cos(pars));
    }
    *factor = sonus_loci_aequare(x, n, SONUS_FREQUENTIA,
        SONUS_CIRCULI_VIS);
    redde n;
}

/* tabula iterans strati continui: plagula si adest, aliter sonitus
 * generatus; cauda (I s) in caput mixta (potentia aequa) ne iunctura
 * audiatur; vis aequata. Redde: exempla (longitudo in *longitudo)
 * aut NIHIL */
constans f32*
sonus_ambiens_circulum_legere (
                SonusAmbiens* s,
    constans character* fons,
                   i64  semen,
                   i32* longitudo)
{
    f32* x;
    f32  factor;
    i32  n = ZEPHYRUM;

    x = _ex_plagula(s, fons, SONUS_CIRCULI_MAXIMA,
        s->piscina, &n);
    si (!x)
    {
        x = _generare(s, fons, semen, &n);
    }
    si (!x && strncmp(fons, "ventus", VI) == ZEPHYRUM)
    {
        /* ventus sine plagula sua: sonitus generatus domus */
        x = _generare(s, "ventus", semen, &n);
    }
    si (!x || n <= IV * SONUS_IUNCTURA)
    {
        redde NIHIL;
    }
    n = sonus_ambiens_circulum_iungere(x, n, &factor);
    imprimere("%s: sonus: %s: circulus %.1f s, factor %.2f, vis"
        " aurium %.4f\n",
        s->forma.titulus, fons, (duplex)n / (duplex)SONUS_FREQUENTIA,
        (duplex)factor,
        (duplex)sonus_loci_vis(x, n, SONUS_FREQUENTIA));
    *longitudo = n;
    redde x;
}

/* plagulam 'fons' in voces secat et voces solas (apice aequatas, oris
 * lenitis) in piscina sua servat. Redde: tabula vocum, NIHIL si
 * plagula deest aut tacet; segmenta in tabulam novam spectant */
constans f32*
sonus_ambiens_voces_legere (
                SonusAmbiens* s,
    constans character* fons,
    SonusLociSegmentum* segmenta,
                   i32  maxima,
                   i32* numerus_exitus)
{
    Piscina* p;
        f32* x;
        f32* servata;
        f32  apex   = 0.0f;
        i32  ora    = SONUS_FREQUENTIA / XX;
        i32  n      = ZEPHYRUM;
        i32  summa  = ZEPHYRUM;
        i32  numerus;
        i32  j;
        i32  m;

    *numerus_exitus = ZEPHYRUM;
    p = piscina_generare_dynamicum("sonus_ambiens_voces",
        (memoriae_index)(IV * M * M));
    si (!p)
    {
        redde NIHIL;
    }
    x = _ex_plagula(s, fons, SONUS_VOCUM_MAXIMA, p, &n);
    per (j = ZEPHYRUM; x && j < n; j++)
    {
        f32 a = x[j] < 0.0f ? -x[j] : x[j];

        si (a > apex)
        {
            apex = a;
        }
    }
    si (!x || apex < 0.0001f)
    {
        piscina_destruere(p);
        redde NIHIL;
    }
    numerus = sonus_loci_voces_secare(x, n, SONUS_FREQUENTIA, segmenta,
        maxima);
    si (numerus == ZEPHYRUM && n < V * SONUS_FREQUENTIA)
    {
        segmenta[ZEPHYRUM].initium    = ZEPHYRUM;
        segmenta[ZEPHYRUM].longitudo  = n;
        numerus                       = I;
    }
    per (m = ZEPHYRUM; m < numerus; m++)
    {
        summa += segmenta[m].longitudo;
    }
    servata = numerus ? (f32*)piscina_allocare(s->piscina,
        (memoriae_index)summa * magnitudo(f32)) : NIHIL;
    si (!servata)
    {
        piscina_destruere(p);
        redde NIHIL;
    }
    summa = ZEPHYRUM;
    per (m = ZEPHYRUM; m < numerus; m++)
    {
        f32* v = servata + summa;

        per (j = ZEPHYRUM; j < segmenta[m].longitudo; j++)
        {
            v[j] = x[segmenta[m].initium + j] * (SONUS_VOCIS_APEX
                / apex);
        }
        per (j = ZEPHYRUM; j < ora
            && j < segmenta[m].longitudo / II; j++)
        {
            f32 pars = (f32)j / (f32)ora;

            v[j]                              *= pars;
            v[segmenta[m].longitudo - I - j]  *= pars;
        }
        segmenta[m].initium  = summa;
        summa                += segmenta[m].longitudo;
    }
    piscina_destruere(p);
    *numerus_exitus = numerus;
    imprimere("%s: sonus: %s: voces %u ex plagula (%.1f s)\n",
        s->forma.titulus, fons, (insignatus integer)numerus,
        (duplex)summa / (duplex)SONUS_FREQUENTIA);
    redde servata;
}

/* voces singulae strati k ex plagula: apex ad SONUS_VOCIS_APICEM,
 * in voces secta (plagula brevis sine solo: tota vox una), quaeque
 * ora leniter (L ms) intrat et exit. Solae voces in piscina sua
 * manent, non plagula tota. Stratum prius eiusdem fontis voces suas
 * communicat */
interior vacuum
_voces_parare (
                       SonusAmbiens* s,
                                i32  k,
          constans SonusLociStratum* strata)
{
    constans character* fons      = strata[k].fons;
    SonusLociSegmentum* segmenta  = s->segmenta[k];
                   i32  m;

    per (m = ZEPHYRUM; m < k; m++)
    {
        si (   strcmp(strata[m].fons, fons) == ZEPHYRUM
            && s->segmentorum[m] > ZEPHYRUM)
        {
            memcpy(segmenta, s->segmenta[m],
                magnitudo(s->segmenta[m]));
            s->segmentorum[k]    =
                s->segmentorum[m];
            s->vocum_tabulae[k]  =
                s->vocum_tabulae[m];
            redde;
        }
    }
    s->vocum_tabulae[k] = sonus_ambiens_voces_legere(s, fons, segmenta,
        SONUS_AMBIENS_SEGMENTA_MAXIMA, &s->segmentorum[k]);
}

b32
sonus_ambiens_clamare (
    SonusAmbiens* s,
             i32  genus,
             f32  dx,
             f32  d_z,
             f32  ante_x,
             f32  ante_z)
{
    SonusAmbiensClamor* c;
         MixturaIussum  iussum;
                   f32  lucrum   = 0.0f;
                   f32  positio  = 0.0f;
                   i32  q;

    si (!s->apertus || genus >= s->forma.clamorum)
    {
        redde FALSUM;
    }
    c = &s->clamores[genus];
    sonus_loci_fontem_locare(dx, d_z, ante_x, ante_z,
        SONUS_CLAMORIS_PROPE, SONUS_CLAMORIS_PROCUL, &lucrum,
        &positio);
    si (lucrum < 0.02f || c->numerus == ZEPHYRUM)
    {
        c->procul++;
        redde FALSUM;
    }
    s->sors  = s->sors * 1664525u + 1013904223u;
    q        = (s->sors >> XVI) % c->numerus;
    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
        auditus_momentum() + (s64)auditus_mora());
    iussum.ansa = mixtura_rector_capere(s->rector, IV);
    si (mixtura_ansa_nulla(iussum.ansa))
    {
        redde FALSUM;
    }
    s->sors           = s->sors * 1664525u + 1013904223u;
    iussum.exempla    = c->tabula + c->segmenta[q].initium;
    iussum.longitudo  = c->segmenta[q].longitudo;
    iussum.lucrum     = lucrum * SONUS_CLAMORIS_LUCRUM
        * s->forma.volumen
        * (0.7f + 0.3f * (f32)((s->sors >> XVI) & 255u) / 255.0f);
    iussum.positio  = positio;
    iussum.missio   = s->loci.aula.missio;
    si (!auditus_iubere(&iussum))
    {
        mixtura_rector_dimittere(s->rector, iussum.ansa);
        redde FALSUM;
    }
    c->sonati++;
    redde VERUM;
}

/* vocem singulam strati sonare (segmentum fortuitum); FALSUM si
 * stratum voces non habet aut sedes deest */
interior b32
_vocem_sonare (
                   SonusAmbiens* s,
          constans SonusLociVox* vox)
{
    MixturaIussum iussum;
              i32 k = vox->stratum;
              i32 m;

    si (   k                 >= SONUS_LOCI_STRATA_MAXIMA
        || s->segmentorum[k] == ZEPHYRUM)
    {
        redde FALSUM;
    }
    s->sors  = s->sors * 1664525u + 1013904223u;
    m        = (s->sors >> XVI) % s->segmentorum[k];
    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
        auditus_momentum() + (s64)auditus_mora());
    iussum.ansa = mixtura_rector_capere(s->rector, V);
    si (mixtura_ansa_nulla(iussum.ansa))
    {
        redde FALSUM;
    }
    iussum.exempla    = s->vocum_tabulae[k]
        + s->segmenta[k][m].initium;
    iussum.longitudo  = s->segmenta[k][m].longitudo;
    iussum.lucrum     = vox->lucrum * s->forma.volumen;
    iussum.positio    = vox->positio;
    iussum.missio     = s->loci.aula.missio;
    si (!auditus_iubere(&iussum))
    {
        mixtura_rector_dimittere(s->rector, iussum.ansa);
        redde FALSUM;
    }
    s->sonatae++;
    redde VERUM;
}

b32
sonus_ambiens_initiare (
                  SonusAmbiens* s,
    constans SonusAmbiensForma* forma,
                       Piscina* piscina)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    si (   !forma || !piscina || !forma->via || !forma->titulus
        || forma->clamorum > SONUS_AMBIENS_CLAMORES_MAXIMI
        || (forma->clamorum && !forma->clamores))
    {
        redde FALSUM;
    }
    s->forma    = *forma;
    s->piscina  = piscina;
    si (!s->forma.strata)
    {
        s->forma.strata = sonus_loci_strata_ordinaria(
            &s->forma.numerus);
    }
    s->sors         = (i32)forma->semen + XVII;
    s->tempus_anni  = forma->tempus_anni;
    redde sonus_loci_parare(&s->loci, s->forma.strata,
        s->forma.numerus, forma->semen);
}

b32
sonus_ambiens_aperire (
    SonusAmbiens* s)
{
                 MixturaForma  forma_mixturae;
                 AuditusForma  forma;
    constans SonusLociStratum* strata;
                          s64  momentum;
                          i32  n;
                          i32  k;

    si (s->apertus)
    {
        redde VERUM;
    }
    /* musica notas CCL ms ante iubet: anuli capaces */
    forma_mixturae.voces   = SONUS_AMBIENS_VOCES
        + SONUS_AMBIENS_ALIENAE;
    forma_mixturae.iussa   = DXII;
    forma_mixturae.nuntii  = CCLVI;
    forma.iussa            = DXII;
    forma.nuntii           = CCLVI;
    strata                 = s->forma.strata;
    n                      = s->loci.numerus;
    s->mixtura  = mixtura_creare(s->piscina,
        &forma_mixturae);
    s->rector   = mixtura_rectorem_creare(s->piscina,
        SONUS_AMBIENS_VOCES);
    si (   !s->mixtura || !s->rector
        || n == ZEPHYRUM
        || !auditus_aperire(s->mixtura, &forma,
               s->piscina))
    {
        imprimere("%s: sonus: exitus non apertus (tacet)\n",
            s->forma.titulus);
        redde FALSUM;
    }
    s->apertus     = VERUM;
    s->aula_missa  = -1.0f;
    per (k = ZEPHYRUM; k < s->forma.clamorum; k++)
    {
        s->clamores[k].tabula = sonus_ambiens_voces_legere(s,
            s->forma.clamores[k], s->clamores[k].segmenta,
            SONUS_AMBIENS_CLAMORIS_VOCES, &s->clamores[k].numerus);
    }
    per (k = ZEPHYRUM; k < n; k++)
    {
         MixturaIussum  iussum;
          constans f32* exempla;
                   i32  longitudo = ZEPHYRUM;

        s->missa[k] = -1.0f;
        si (strata[k].genus != SONUS_LOCI_CONTINUUM)
        {
            _voces_parare(s, k, strata);
            perge;
        }
        exempla = sonus_ambiens_circulum_legere(s, strata[k].fons,
            (i64)(k + I), &longitudo);
        si (!exempla)
        {
            perge;      /* fons sine sono: stratum tacet */
        }
        /* momentum POST lectionem plagulae: lectio longa est et
         * iussum aliter tardum veniret */
        momentum = auditus_momentum() + (s64)auditus_mora()
            + SONUS_FREQUENTIA / X;
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TABULAM,
            momentum);
        iussum.ansa = mixtura_rector_capere(s->rector, X);
        si (mixtura_ansa_nulla(iussum.ansa))
        {
            perge;
        }
        iussum.exempla    = exempla;
        iussum.longitudo  = longitudo;
        iussum.iterans    = VERUM;
        iussum.lucrum     = 0.0f;
        /* strata alternis paulum sinistra et dextra */
        iussum.positio    = (k % II) ? 0.3f : -0.3f;
        si (!auditus_iubere(&iussum))
        {
            mixtura_rector_dimittere(s->rector,
                iussum.ansa);
            perge;
        }
        s->ansae[k] = iussum.ansa;
        s->voces++;
    }
    imprimere("%s: sonus: apertus, mora %u quadra, strata"
        " sonantia %u ex %u, plagulae %u\n",
        s->forma.titulus,
        (insignatus integer)auditus_mora(),
        (insignatus integer)s->voces,
        (insignatus integer)n,
        (insignatus integer)s->plagulae);
    redde VERUM;
}

/* plenus (nemo legit): vetustissimus perit */
interior vacuum
_alienum_servare (
               SonusAmbiens* s,
    constans MixturaNuntius* nuntius)
{
    si (s->alienorum == SONUS_AMBIENS_NUNTII)
    {
        s->alienus_primus = (s->alienus_primus + I)
            % SONUS_AMBIENS_NUNTII;
        s->alienorum--;
    }
    s->alieni[(s->alienus_primus + s->alienorum)
        % SONUS_AMBIENS_NUNTII] = *nuntius;
    s->alienorum++;
}

b32
sonus_ambiens_nuntium_alienum (
      SonusAmbiens* s,
    MixturaNuntius* nuntius)
{
    si (s->alienorum == ZEPHYRUM)
    {
        redde FALSUM;
    }
    *nuntius           = s->alieni[s->alienus_primus];
    s->alienus_primus  = (s->alienus_primus + I)
        % SONUS_AMBIENS_NUNTII;
    s->alienorum--;
    redde VERUM;
}

b32
sonus_ambiens_curare (
         SonusAmbiens* s,
                  i32  tempus_anni,
                  f32  hora,
                  s64  ms,
    SonusAmbiensLocus  legere,
               vacuum* contextus)
{
    MixturaNuntius nuntius;
      SonusLociVox vox;
               f32 secundae = (f32)ms / 1000.0f;
               f32 flatus;
               s64 momentum;
               i32 k;

    si (!s->apertus || !(secundae > 0.0f))
    {
        redde FALSUM;
    }
    dum (auditus_nuntium_legere(&nuntius))
    {
        si (   nuntius.genus == MIXTURA_NUNTIUS_VOX_FINITA
            && nuntius.ansa.sedes >= SONUS_AMBIENS_VOCES)
        {
            _alienum_servare(s, &nuntius);
            perge;
        }
        si (nuntius.genus == MIXTURA_NUNTIUS_CENSUS)
        {
            si (nuntius.census.apex > s->apex)
            {
                s->apex = nuntius.census.apex;
            }
            s->tarda = nuntius.census.iussa_tarda;
        }
        mixtura_rector_tractare(s->rector, &nuntius);
    }
    /* census semel in secunda: apex summae in relatione exitus (an
     * sonus vere fluat, sine auribus) */
    s->census_mora -= secundae;
    si (s->census_mora <= 0.0f)
    {
        MixturaIussum iussum;

        s->census_mora = 1.0f;
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_CENSUM_PETERE,
            auditus_momentum() + (s64)auditus_mora());
        (vacuum)auditus_iubere(&iussum);
    }
    si (secundae > 0.5f)
    {
        secundae = 0.5f;
    }
    s->tempus     += secundae;
    s->loci_mora  -= secundae;
    si (s->loci_mora <= 0.0f)
    {
        s->loci_mora = SONUS_LOCI_INTERVALLUM;
        legere(contextus, &s->locus);
    }
    s->locus.tempus_anni  = tempus_anni;
    s->locus.hora         = hora;
    si (tempus_anni != s->tempus_anni)
    {
        /* tempus anni sub velo mutatum: sine lenitione */
        s->tempus_anni = tempus_anni;
        sonus_loci_statim(&s->loci, &s->locus);
    }
    alioquin
    {
        sonus_loci_promovere(&s->loci, &s->locus,
            secundae);
    }
    /* voces singulae: stratum sine plagula omittitur */
    dum (sonus_loci_vocem_haurire(&s->loci, &vox))
    {
        si (!_vocem_sonare(s, &vox))
        {
            s->vocatae++;
        }
    }
    /* aula loci in reverberationem mixturae, si mutata */
    s->aula_mora -= secundae;
    si (s->aula_mora <= 0.0f)
    {
        constans SonusLociAula* aula = &s->loci.aula;

        s->aula_mora = SONUS_AULAE_INTERVALLUM;
        si (fabs((f64)(aula->aula - s->aula_missa)) > 0.02)
        {
            MixturaIussum iussum;

            mixtura_iussum_parare(&iussum,
                MIXTURA_IUSSUM_REVERBERATIONEM_PONERE,
                auditus_momentum() + (s64)auditus_mora());
            iussum.lucrum                  = 0.8f;
            iussum.reverberatio.aula       = aula->aula;
            iussum.reverberatio.mollities  = aula->mollities;
            iussum.reverberatio.latitudo   = 1.0f;
            si (auditus_iubere(&iussum))
            {
                s->aula_missa = aula->aula;
            }
        }
    }
    s->iussi_mora -= secundae;
    si (s->iussi_mora > 0.0f)
    {
        redde VERUM;
    }
    s->iussi_mora = SONUS_IUSSI_INTERVALLUM;
    /* flatus: ventus lente tumet et residit (duae undae) */
    flatus = 0.78f + 0.22f * (f32)(
        0.6 * sin((f64)s->tempus * 0.31)
        + 0.4 * sin((f64)s->tempus * 0.83 + 1.3));
    momentum = auditus_momentum() + (s64)auditus_mora();
    per (k = ZEPHYRUM; k < s->loci.numerus; k++)
    {
        MixturaIussum iussum;
                  f32 lucrum;

        si (mixtura_ansa_nulla(s->ansae[k]))
        {
            perge;
        }
        lucrum = sonus_loci_lucrum(&s->loci, k)
            * s->forma.volumen;
        si (strcmp(s->loci.strata[k].fons, "ventus")
            == ZEPHYRUM)
        {
            lucrum *= flatus;
        }
        si (fabs((f64)(lucrum - s->missa[k])) < 0.001)
        {
            perge;
        }
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_VOCEM_PONERE,
            momentum);
        iussum.ansa     = s->ansae[k];
        iussum.lucrum   = lucrum;
        iussum.positio  = (k % II) ? 0.3f : -0.3f;
        iussum.clivus   = SONUS_FREQUENTIA / X;
        si (auditus_iubere(&iussum))
        {
            s->missa[k] = lucrum;
        }
    }
    redde VERUM;
}

vacuum
sonus_ambiens_claudere (
    SonusAmbiens* s)
{
    si (s->apertus)
    {
        auditus_claudere();
        s->apertus = FALSUM;
    }
}
