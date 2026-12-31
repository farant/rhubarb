/* ambulator_scansio.c - vide ambulator_scansio.h */

#include "ambulator_scansio.h"
#include "fenestra_tempus.h"
#include <math.h>
#include <string.h>

#define SAXA_CAPACITAS     16384
#define LOCATAE_CAPACITAS  (II * TERRENUM_TESSERAE_MAXIMAE \
    + TERRENUM_TESSERAE_OPERA_MAXIMA + SAXA_CAPACITAS)
#define REGIO_LATUS        7.5f     /* a centro utrimque */
#define REGIO_INFRA        7.0f
#define REGIO_SUPRA        9.0f
#define REGIO_PROCUL       3.0f     /* a centro: regio nova petitur */
#define REGIO_FIDES        5.0f     /* a centro: nondum prehenditur */
#define GRADUS             0.0167f
#define GRADUUM_SUMMA      VIII
#define TENTA_MINIMA       0.25f    /* s: brevior tactus est, non
                                     * voluntas prehendendi */
#define SURGIT             0.8f     /* celeritas sursum: nondum */
#define CASUS_MORA         0.75f    /* s: cadens non iam scansoris */
#define MIXTIO_INTRAT      0.13f    /* s */
#define MIXTIO_EXIT        0.20f
#define RETRO              (-0.5f)
#define SCIPIO_IDEM        0.94f    /* cosinus: XX gradus */
#define IN_RADIO           57.29578f

#define ADDERE(a, b)       stereometria_addere((a), (b))
#define DEMERE(a, b)       stereometria_subtrahere((a), (b))
#define PER(a, k)          stereometria_scalare((a), (k))


/* ==================================================
 * Regio
 * ================================================== */

interior vacuum*
_regionem_perficere (
               constans vacuum* ingressus,
                       Piscina* piscina,
    constans OpificisContextus* contextus)
{
    ScansioFacies* facies = *(ScansioFacies* constans*)ingressus;

    (vacuum)contextus;
    redde scansio_facies_perficere(facies, piscina) ? facies : NIHIL;
}

interior vacuum
_regionem_solvere (
    AmbulatorScansioRegio* r)
{
    si (r->piscina)
    {
        piscina_destruere(r->piscina);
    }
    si (r->laboris)
    {
        piscina_destruere(r->laboris);
    }
    memset(r, ZEPHYRUM, magnitudo(*r));
}

interior StereometriaVector
_medium_corporis (
    constans MundusCorpus* c)
{
    redde stereometria_vector(c->x, c->y + 1.0f, c->z);
}

/* opus finitum in regionem praesentem. Redde: VERUM si mutata */
interior b32
_regionem_metere (
    AmbulatorScansio* s)
{
    vacuum* exitus = NIHIL;

    si (   !s->opus || !opifices_metere(s->opifices, s->opus, &exitus,
        &s->futura.laboris))
    {
        redde FALSUM;
    }
    s->opus = ZEPHYRUM;
    si (fenestra_tempus_ms() - s->petita_ms > s->numeri.opus_summum)
    {
        s->numeri.opus_summum = fenestra_tempus_ms() - s->petita_ms;
    }
    si (!exitus)
    {
        _regionem_solvere(&s->futura);
        redde FALSUM;
    }
    scansor_faciem_mutare(&s->scansor, s->futura.facies);
    _regionem_solvere(&s->regio);
    s->regio = s->futura;
    memset(&s->futura, ZEPHYRUM, magnitudo(s->futura));
    s->numeri.regiones++;
    redde VERUM;
}

/* quae circa personam pinguntur colligere, opus mittere */
interior vacuum
_regionem_petere (
      AmbulatorScansio* s,
    StereometriaVector  centrum)
{
    s64 ante = fenestra_tempus_ms();
    i32 n;
    i32 libera_ultima;
    i32 k;

    s->petita_ms = ante;
    n = terrenum_tesserae_locatas(s->tesserae, s->locatae,
        TERRENUM_TESSERAE_MAXIMAE);
    n += terrenum_tesserae_moles_locatas(s->tesserae, s->locatae + n,
        TERRENUM_TESSERAE_MAXIMAE);
    n += terrenum_tesserae_saxa_locatas(s->tesserae, s->locatae + n,
        SAXA_CAPACITAS);
    libera_ultima = n;
    n += terrenum_tesserae_opera_solida_locatas(s->tesserae,
        s->locatae + n, TERRENUM_TESSERAE_OPERA_MAXIMA);
    per (k = ZEPHYRUM; k < n; k++)
    {
        s->liberae[k] = k < libera_ultima;
    }
    s->futura.piscina = piscina_generare_dynamicum("scansio_regio",
        I << XX);
    si (!s->futura.piscina)
    {
        redde;
    }
    s->futura.centrum  = centrum;
    s->futura.facies   = scansio_facies_colligere(s->locatae,
        s->liberae, n, DEMERE(centrum, stereometria_vector(REGIO_LATUS,
            REGIO_INFRA, REGIO_LATUS)), ADDERE(centrum,
            stereometria_vector(REGIO_LATUS, REGIO_SUPRA, REGIO_LATUS)),
        s->futura.piscina);
    si (s->futura.facies)
    {
        s->opus = opifices_mittere(s->opifices, _regionem_perficere,
            &s->futura.facies, magnitudo(s->futura.facies), I << XX);
    }
    si (!s->opus)
    {
        _regionem_solvere(&s->futura);
    }
    ante = fenestra_tempus_ms() - ante;
    si (ante > s->numeri.collectio_summa)
    {
        s->numeri.collectio_summa = ante;
    }
}

interior b32
_procul (
    StereometriaVector a,
    StereometriaVector b,
                   f32 limes)
{
    redde stereometria_longitudo(DEMERE(a, b)) > limes;
}

interior vacuum
_regionem_curare (
      AmbulatorScansio* s,
    StereometriaVector  medium)
{
    (vacuum)_regionem_metere(s);
    si (   !s->opus && (!s->regio.facies || _procul(medium,
        s->regio.centrum, REGIO_PROCUL)))
    {
        _regionem_petere(s, medium);
        /* sine filis iam paratum est */
        (vacuum)_regionem_metere(s);
    }
}


/* ==================================================
 * Figura
 * ================================================== */

b32
ambulator_scansionem_initiare (
    AmbulatorScansio* s,
             Piscina* piscina,
    TerrenumTesserae* tesserae,
                 s32  operarii)
{
    memset(s, ZEPHYRUM, magnitudo(*s));
    s->locatae  = (StatuaLocata*)piscina_conari_allocare_ordinatum(
        piscina, LOCATAE_CAPACITAS * magnitudo(StatuaLocata), VIII);
    s->liberae  = (b32*)piscina_conari_allocare_ordinatum(piscina,
        LOCATAE_CAPACITAS * magnitudo(b32), VIII);
    s->opifices         = opifices_creare(operarii, piscina);
    s->piscina_figurae  = piscina_generare_dynamicum("scansio_figura",
        I << XVI);
    si (   !s->locatae || !s->liberae || !s->opifices
        || !s->piscina_figurae)
    {
        redde FALSUM;
    }
    s->tesserae  = tesserae;
    s->soluta    = VERUM;
    scansor_initiare(&s->scansor, NIHIL);
    redde s->tesserae != NIHIL;
}

vacuum
ambulator_scansionem_destruere (
    AmbulatorScansio* s)
{
    /* opus currens triangula tangit: fila primum iunguntur */
    si (s->opifices)
    {
        opifices_destruere(s->opifices);
    }
    _regionem_solvere(&s->regio);
    _regionem_solvere(&s->futura);
    si (s->piscina_figurae)
    {
        piscina_destruere(s->piscina_figurae);
    }
    memset(s, ZEPHYRUM, magnitudo(*s));
}

vacuum
ambulator_scansionem_personae (
    AmbulatorScansio* s,
     constans Statua* persona,
     constans chorda* tituli,
                 i32  generatio)
{
    memoriae_index octeti;

    si (   !s->tesserae || (persona == s->persona
               && generatio == s->generatio))
    {
        redde;
    }
    piscina_vacare(s->piscina_figurae);
    s->persona    = persona;
    s->generatio  = generatio;
    s->ultimarum  = FALSUM;
    s->mixtio     = 0.0f;
    s->matrices   = NIHIL;
    s->ultimae    = NIHIL;
    si (persona)
    {
        octeti = (memoriae_index)persona->nodorum
            * magnitudo(StereometriaMatrix);
        s->matrices =
            (StereometriaMatrix*)piscina_conari_allocare_ordinatum(
            s->piscina_figurae, octeti, VIII);
        s->ultimae =
            (StereometriaMatrix*)piscina_conari_allocare_ordinatum(
            s->piscina_figurae, octeti, VIII);
    }
    s->figura_valet = s->matrices && s->ultimae
        && scansor_figuram_legere(&s->figura, persona, tituli,
               s->piscina_figurae);
}

/* mensurae figurae in unitatibus mundi */
interior ScansorCorpus
_corpus_mundi (
    constans ScansorCorpus* c,
                       f32  scala)
{
    ScansorCorpus m = *c;
              i32 k;

    m.statura           *= scala;
    m.distantia         *= scala;
    m.bracchium         *= scala;
    m.antebracchium     *= scala;
    m.femur             *= scala;
    m.tibia             *= scala;
    m.pes               *= scala;
    m.talus             *= scala;
    m.pedes_infra       *= scala;
    m.pendens           *= scala;
    m.passus[ZEPHYRUM]  *= scala;
    m.passus[I]         *= scala;
    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        m.radices[k][ZEPHYRUM]  *= scala;
        m.radices[k][I]         *= scala;
        m.quies[k][ZEPHYRUM]    *= scala;
        m.quies[k][I]           *= scala;
    }
    redde m;
}


/* ==================================================
 * Gradus
 * ================================================== */

b32
ambulator_scansio_tenet (
    constans AmbulatorScansio* s)
{
    redde s->tenet;
}

interior vacuum
_dimittere (
    AmbulatorScansio* s,
        MundusCorpus* c)
{
    s->tenet     = FALSUM;
    s->soluta    = FALSUM;
    s->reliquum  = 0.0f;
    mundus_corpus_dimittere(c);
    c->scandit         = FALSUM;
    c->prosilire_vult  = FALSUM;
    c->tempus_aeris    = 0.0f;
    c->saltus_aeris    = ZEPHYRUM;
    c->celeritas_y     = s->scansor.status == SCANSOR_CADIT
        ? s->scansor.velocitas.y : 0.0f;
}

vacuum
ambulator_scansionem_purgare (
    AmbulatorScansio* s,
         MundusLusor* lusor)
{
    si (s->tenet)
    {
        _dimittere(s, &lusor->corpus);
        lusor->corpus.celeritas_y = 0.0f;
    }
    s->mixtio = 0.0f;
}

interior vacuum
_corpus_scribere (
    AmbulatorScansio* s,
        MundusCorpus* c,
                 f32  secundae)
{
    constans Scansor* r = &s->scansor;

    mundus_corpus_ferre(c, r->pectus.x, r->pectus.y
        - r->corpus.statura, r->pectus.z, (f32)atan2((f64)-r->foras.x,
            (f64)-r->foras.z) * IN_RADIO, MUNDUS_STATUS_CADIT,
        secundae);
    c->scandit = VERUM;
}

/* directio scipionis ipsius (oculo detracto), longitudinis unius;
 * FALSUM: nihil tenetur */
interior b32
_scipionem_legere (
    constans MundusLusor* lusor,
                     f32* dextrorsum,
                     f32* sursum)
{
    f32 angulus = (lusor->oculus_liber ? lusor->oculi_gyrus
        : MUNDUS_GYRUS) * STEREOMETRIA_PI / 180.0f;
    f32 x;
    f32 z;
    f32 l;

    si (!mundus_lusor_intentum(lusor, &x, &z))
    {
        redde FALSUM;
    }
    l = (f32)sqrt((f64)(x * x + z * z));
    si (l < 0.0001f)
    {
        redde FALSUM;
    }
    *dextrorsum = (x * (f32)cos((f64)angulus) + z
        * (f32)sin((f64)angulus)) / l;
    *sursum = (x * (f32)sin((f64)angulus) - z
        * (f32)cos((f64)angulus)) / l;
    redde VERUM;
}

interior vacuum
_prehendere (
    AmbulatorScansio* s,
         MundusLusor* lusor)
{
          MundusCorpus* c = &lusor->corpus;
    StereometriaVector  pectus;
                   f32  x;
                   f32  z;

    si (   !s->regio.facies || c->celeritas_y > SURGIT
        || s->tenta < TENTA_MINIMA
        || !mundus_lusor_intentum(lusor, &x, &z)
        || _procul(_medium_corporis(c), s->regio.centrum,
            REGIO_FIDES))
    {
        redde;
    }
    s->scala           = lusor->forma.scala;
    s->scansor.corpus  = _corpus_mundi(&s->figura.corpus, s->scala);
    pectus             = stereometria_vector(c->x, c->y
        + s->scansor.corpus.statura, c->z);
    si (!scansor_prehendere(&s->scansor, pectus, stereometria_vector(
        0.0f, c->celeritas_y, 0.0f), stereometria_vector(x, 0.0f, z)))
    {
        s->numeri.frustra++;
        redde;
    }
    s->tenet     = VERUM;
    /* ad murum tendens prehendit: idem scipio nunc SURSUM est */
    s->iussum_valet       = _scipionem_legere(lusor,
        &s->scipio_dextrorsum, &s->scipio_sursum);
    s->iussum_sursum      = 1.0f;
    s->iussum_dextrorsum  = 0.0f;
    s->reliquum           = 0.0f;
    s->numeri.prehensiones++;
}

/* baculus secundum murum: versus = sursum */
interior ScansorIussa
_iussa_legere (
        AmbulatorScansio* s,
    constans MundusLusor* lusor)
{
          ScansorIussa iussa;
    StereometriaVector foras = stereometria_vector(
        s->scansor.foras.x, 0.0f, s->scansor.foras.z);
                   f32 x;
                   f32 z;
                   f32 dextrorsum;
                   f32 sursum;
                   b32 tenetur = _scipionem_legere(lusor,
                       &dextrorsum, &sursum);

    memset(&iussa, ZEPHYRUM, magnitudo(iussa));
    si (   s->iussum_valet && (!tenetur || dextrorsum
        * s->scipio_dextrorsum + sursum * s->scipio_sursum
        < SCIPIO_IDEM))
    {
        s->iussum_valet = FALSUM;
    }
    si (   tenetur && !s->iussum_valet
        && mundus_lusor_intentum(lusor, &x, &z)
        && stereometria_longitudo(foras) > 0.01f)
    {
        StereometriaVector via = stereometria_normalizare(
            stereometria_vector(x, 0.0f, z));
        StereometriaVector dextra;

        foras   = stereometria_normalizare(foras);
        dextra  = stereometria_crux(stereometria_vector(0.0f, 1.0f,
            0.0f), foras);
        s->iussum_sursum      = -stereometria_productum(via, foras);
        s->iussum_dextrorsum  = stereometria_productum(via, dextra);
        s->scipio_dextrorsum  = dextrorsum;
        s->scipio_sursum      = sursum;
        s->iussum_valet       = VERUM;
    }
    si (s->iussum_valet)
    {
        iussa.sursum      = s->iussum_sursum;
        iussa.dextrorsum  = s->iussum_dextrorsum;
    }
    iussa.dimittit = lusor->corpus.prosilire_vult
        || lusor->corpus.icere_vult;
    si (lusor->corpus.salire_vult)
    {
        iussa.resilit  = iussa.sursum < RETRO;
        iussa.salit    = VERUM;
    }
    redde iussa;
}

b32
ambulator_scansionem_curare (
    AmbulatorScansio* s,
         MundusLusor* lusor,
                 f32  secundae)
{
    MundusCorpus* c = &lusor->corpus;
    ScansorIussa  iussa;
             b32  dimittit;
             b32  bulla = lusor->saltus_manus || lusor->saltus_clavis;
             i32  k;

    si (!s->tesserae)
    {
        redde FALSUM;
    }
    /* scansio altera (mundus.c, per cellas soli, bulla tenta, cyclis
     * figurae) tacet dum haec valet: aliter quod haec recusat aut
     * dimittit illa statim prehenderet */
    si (s->figura_valet)
    {
        lusor->forma.cyclus_pendendi = -I;
    }
    si (!bulla)
    {
        s->soluta = VERUM;
    }
    s->tenta = bulla ? s->tenta + secundae : 0.0f;
    si (!s->tenet)
    {
        si (   !s->figura_valet || !lusor->positum || !c->in_aere
            || c->fertur || !bulla || !s->soluta || lusor->statur
            || c->ictus_restat > 0.0f)
        {
            redde FALSUM;
        }
        _regionem_curare(s, _medium_corporis(c));
        _prehendere(s, lusor);
        si (!s->tenet)
        {
            redde FALSUM;
        }
        /* saltus ipse qui huc tulit non est iussum scandentis */
        c->salire_vult     = FALSUM;
        c->prosilire_vult  = FALSUM;
        c->icere_vult      = FALSUM;
    }
    _regionem_curare(s, _medium_corporis(c));
    iussa        = _iussa_legere(s, lusor);
    dimittit     = iussa.dimittit;
    s->reliquum  += secundae;
    per (k = ZEPHYRUM; k < GRADUUM_SUMMA && s->reliquum >= GRADUS; k++)
    {
        ScansorStatus prior = s->scansor.status;

        s->reliquum -= GRADUS;
        scansor_gradi(&s->scansor, &iussa, GRADUS);
        iussa.salit     = FALSUM;
        iussa.resilit   = FALSUM;
        iussa.dimittit  = FALSUM;
        si (s->scansor.status == SCANSOR_STAT)
        {
            si (prior == SCANSOR_EMERGIT)
            {
                s->numeri.emersiones++;
            }
            frange;
        }
        si (   s->scansor.status == SCANSOR_CADIT
            && (dimittit || s->scansor.tempus > CASUS_MORA))
        {
            frange;
        }
    }
    si (k == GRADUUM_SUMMA)
    {
        s->reliquum = 0.0f;
    }
    si (   s->scansor.status == SCANSOR_STAT
        || (s->scansor.status == SCANSOR_CADIT && (dimittit
                || s->scansor.tempus > CASUS_MORA)))
    {
        si (s->scansor.status == SCANSOR_CADIT)
        {
            s->numeri.lapsus++;
        }
        _corpus_scribere(s, c, secundae);
        _dimittere(s, c);
        redde VERUM;
    }
    /* petitio dimittendi usque ad gradum proximum servatur si tempus
     * gradui non suffecit */
    si (k == ZEPHYRUM)
    {
        b32 salit = c->salire_vult;

        _corpus_scribere(s, c, secundae);
        c->prosilire_vult  = dimittit;
        c->salire_vult     = salit;
        redde VERUM;
    }
    _corpus_scribere(s, c, secundae);
    redde VERUM;
}


/* ==================================================
 * Pictura
 * ================================================== */

/* matrix rigida cum scala una: inversa */
interior StereometriaMatrix
_invertere (
    StereometriaMatrix m,
                   f32 scala)
{
    StereometriaMatrix r = stereometria_identitas();
    StereometriaVector o;
                   f32 k = 1.0f / (scala * scala);
                   i32 c;
                   i32 l;

    per (c = ZEPHYRUM; c < III; c++)
    {
        per (l = ZEPHYRUM; l < III; l++)
        {
            r.e[c * IV + l] = m.e[l * IV + c] * k;
        }
    }
    o = stereometria_directionem_transformare(r, stereometria_vector(
        m.e[XII], m.e[XIII], m.e[XIV]));
    r.e[XII]   = -o.x;
    r.e[XIII]  = -o.y;
    r.e[XIV]   = -o.z;
    redde r;
}

/* positura mundi in spatium figurae */
interior vacuum
_posituram_ferre (
              ScansorPositura* p,
    constans StereometriaMatrix* m,
                            f32  scala)
{
#define LOCUS(v) ((v) = stereometria_punctum_transformare(*m, (v), \
    NIHIL))
#define VIA(v)   ((v) = PER(stereometria_directionem_transformare(*m, \
    (v)), scala))
    i32 k;

    LOCUS(p->pectus);
    LOCUS(p->coxae);
    VIA(p->dextra);
    VIA(p->sursum);
    VIA(p->frons);
    VIA(p->spectat);
    per (k = ZEPHYRUM; k < SCANSOR_MEMBRA; k++)
    {
        LOCUS(p->membra[k].radix);
        LOCUS(p->membra[k].medium);
        LOCUS(p->membra[k].finis);
        VIA(p->foras[k]);
    }
    per (k = ZEPHYRUM; k < II; k++)
    {
        VIA(p->pedes[k].via);
        VIA(p->pedes[k].sursum);
        LOCUS(p->pedes[k].tactus);
    }
#undef LOCUS
#undef VIA
}

/* mixtio per TRS: ossa non contrahuntur */
interior StereometriaMatrix
_miscere (
    constans StereometriaMatrix* a,
    constans StereometriaMatrix* b,
                            f32  u)
{
       StereometriaVector ta;
       StereometriaVector tb;
       StereometriaVector sa;
       StereometriaVector sb;
    StereometriaQuaternio ra;
    StereometriaQuaternio rb;

    stereometria_in_trs(*a, &ta, &ra, &sa);
    stereometria_in_trs(*b, &tb, &rb, &sb);
    redde stereometria_ex_trs(stereometria_miscere(ta, tb, u),
        stereometria_quaternio_slerp(ra, rb, u),
        stereometria_miscere(sa, sb, u));
}

vacuum
ambulator_scansionis_personam (
        AmbulatorScansio* s,
    constans MundusLusor* lusor,
                     s64  ms,
            StatuaLocata* l)
{
    f32 dt = (f32)(ms - s->picta_ms) / 1000.0f;
    i32 k;

    s->picta_ms = ms;
    si (   !s->figura_valet || l->statua != s->persona || !l->matrices
        || (!s->tenet && !(s->mixtio > 0.0f)))
    {
        redde;
    }
    dt         = dt < 0.0f ? 0.0f : dt > 0.1f ? 0.1f : dt;
    s->mixtio  += s->tenet ? dt / MIXTIO_INTRAT : -dt / MIXTIO_EXIT;
    s->mixtio  = s->mixtio > 1.0f ? 1.0f : s->mixtio;
    si (s->tenet)
    {
        StereometriaMatrix inversa = _invertere(l->locatio,
            lusor->forma.scala);
        ScansorPositura p;

        scansor_positura(&s->scansor, &p);
        _posituram_ferre(&p, &inversa, lusor->forma.scala);
        scansor_figuram_ponere(&s->figura, &p, s->ultimae);
        s->ultimarum = VERUM;
    }
    si (!s->ultimarum || !(s->mixtio > 0.0f))
    {
        redde;
    }
    per (k = ZEPHYRUM; k < l->statua->nodorum; k++)
    {
        s->matrices[k] = s->mixtio < 1.0f ? _miscere(&l->matrices[k],
            &s->ultimae[k], s->mixtio) : s->ultimae[k];
    }
    l->matrices = s->matrices;
}
