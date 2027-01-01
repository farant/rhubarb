/* oppidum_locus.c - vide oppidum_locus.h */
#include "oppidum_locus.h"
#include "fixus.h"
#include <math.h>
#include <string.h>

#define MEDIUM_Z    48.0f      /* centrum formae infra turrim */
#define RADIUS      178.0f
#define MARGO       30.0f

/* loca (indices ponderum) */
#define LOCUS_AGRI  ZEPHYRUM
#define LOCUS_VIAE  I

interior s32
_partes (
    f32 v)
{
    redde (s32)floor((f64)v * (f64)OPPIDUM_UNITAS + 0.5);
}

/* punctum mundi in partibus oppidi */
interior vacuum
_punctum (
    constans OppidumLocus* l,
                      f32  x,
                      f32  z,
                      s32* p_x,
                      s32* p_z)
{
    StereometriaVector v = oppidum_locatio_punctum_in_oppidum(
        &l->locatio, stereometria_vector(x, 0.0f, z));

    *p_x = _partes(v.x);
    *p_z = _partes(v.z);
}

interior f32
_fundamentum (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;
                      s32  p_x;
                      s32  p_z;

    _punctum(l, x, z, &p_x, &p_z);
    redde l->libra + (f32)oppidum_clivi_altitudo(&l->clivus, p_x, p_z)
        / (f32)OPPIDUM_UNITAS;
}

interior f32
_libra_altissima (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    (vacuum)datum;
    (vacuum)x;
    (vacuum)z;
    redde 1.0e6f;
}

/* agri circa oppidum et trans vallem; silva in dorso et longe */
interior vacuum
_loca (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;
                      s32  p_x;
                      s32  p_z;
                      s32  d;
                      s32  latus;
                      s32  agri;
                      f32  tritum;

    _punctum(l, x, z, &p_x, &p_z);
    d      = oppidum_clivi_descensus(&l->clivus, p_x, p_z);
    latus  = p_x < ZEPHYRUM ? -p_x : p_x;
    agri   = fixus_duc(fixus_gradatio(-XL * OPPIDUM_UNITAS, -XXV
        * OPPIDUM_UNITAS, d), FIXUS_UNUM - fixus_gradatio(170
            * OPPIDUM_UNITAS, 200 * OPPIDUM_UNITAS, latus));
    tritum = (f32)oppidum_tritum(l->oppidum, p_x, p_z)
        / (f32)FIXUS_UNUM;

    pondera[LOCUS_AGRI] = (f32)agri / (f32)FIXUS_UNUM * (1.0f
        - tritum);
    pondera[LOCUS_VIAE] = tritum;
}

/* forma posita: punctum a centro eius (axes mundi) in oppido. Vector
 * vertitur, turris loco vacat */
interior vacuum
_punctum_formae (
    constans OppidumLocus* l,
                      f32  x,
                      f32  z,
                      s32* p_x,
                      s32* p_z)
{
    StereometriaVector v = oppidum_locatio_solem_in_oppidum(
        &l->locatio, stereometria_vector(x, 0.0f, z));

    *p_x = _partes(v.x);
    *p_z = _partes(v.z + MEDIUM_Z);
}

interior f32
_formae_altitudo (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;

    s32 p_x;
    s32 p_z;

    _punctum_formae(l, x, z, &p_x, &p_z);
    redde (f32)oppidum_solum(l->oppidum, p_x, p_z)
        / (f32)OPPIDUM_UNITAS;
}

interior f32
_formae_spatium (
    constans vacuum* datum,
                f32  x,
                f32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;

    s32 p_x;
    s32 p_z;

    _punctum_formae(l, x, z, &p_x, &p_z);
    redde (f32)oppidum_spatium(l->oppidum, p_x, p_z)
        / (f32)OPPIDUM_UNITAS;
}

interior TerrenumForma*
_formam_vacuam (
    TerrenumRegio* regio)
{
    i32 k;

    per (k = ZEPHYRUM; k < TERRENUM_FORMAE_MAXIMAE; k++)
    {
        si (!regio->formae[k].altitudo)
        {
            redde &regio->formae[k];
        }
    }
    redde NIHIL;
}

/* sol mundi in axes oppidi, antequam res ponuntur */
interior vacuum
_soles_vertere (
    OppidumLocus* locus)
{
    i32 k;

    per (k = ZEPHYRUM; k < OPPIDUM_SOLES; k++)
    {
        s32* sol = locus->oppidum->soles[k];

        oppidum_locatio_vectorem_in_oppidum(&locus->locatio,
            sol[ZEPHYRUM], sol[II], &sol[ZEPHYRUM], &sol[II]);
    }
}

interior vacuum
_formam_ponere (
    constans OppidumLocus* locus,
            TerrenumForma* f,
                      f32  basis)
{
    StereometriaVector centrum = oppidum_locatio_punctum_in_mundum(
        &locus->locatio, stereometria_vector(0.0f, 0.0f, MEDIUM_Z));

    memset(f, ZEPHYRUM, magnitudo(*f));
    f->altitudo          = _formae_altitudo;
    f->spatium           = _formae_spatium;
    f->datum             = locus;
    f->x                 = centrum.x;
    f->z                 = centrum.z;
    f->radius            = RADIUS;
    f->margo             = MARGO;
    f->basis             = basis;
    f->perpetua          = VERUM;
    f->tofus_vetatur     = VERUM;
    f->spatium_rerum     = 6.0f;
    f->spatium_graminis  = 0.4f;
    /* intra oppidum spatium multo infra hoc est (oppidum.c) */
    f->spatium_rupis     = -20.0f;
    /* clivus nudus: formae solae iudicantur */
    f->area_rerum        = RADIUS;
}

/* via trita: terra calcata (ut in terrenum_tofi_loca.c); formula
 * ultima regionis eam pingit */
interior vacuum
_viam_tingere (
    TerrenumRegio* regio)
{
    hic_manens constans f32  VIA[III] = { 206.0f, 176.0f, 134.0f };
            TerrenumColores* c = &regio->minores[
                regio->minorum_numerus - I].formula.colores;

    memcpy(c->saxum, VIA, magnitudo(VIA));
    memcpy(c->harena, VIA, magnitudo(VIA));
    memcpy(c->gramen, VIA, magnitudo(VIA));
    memcpy(c->pratum, VIA, magnitudo(VIA));
    memcpy(c->siccum, VIA, magnitudo(VIA));
}

b32
oppidum_locum_ponere (
                      Piscina* piscina,
    constans OppidumPraecepta* praecepta,
                          i32  semen_collis,
                          s32  directio,
                TerrenumRegio* regio,
                 OppidumLocus* locus)
{
    hic_manens constans f32  SAXUM[III]  = { 184.0f, 140.0f, 92.0f };
              TerrenumForma* f;

    si (!piscina || !praecepta || !regio || !locus)
    {
        redde FALSUM;
    }
    f                    = _formam_vacuam(regio);
    memset(locus, ZEPHYRUM, magnitudo(*locus));
    locus->clivus.semen  = semen_collis;
    locus->libra         = regio->aqua;
    locus->locatio       = oppidum_locatio((s32)OPPIDUM_LOCUS_X,
        (s32)OPPIDUM_LOCUS_Z, ZEPHYRUM, directio);
    locus->oppidum       = oppidum_struere(piscina, praecepta,
        oppidum_clivi_altitudo, &locus->clivus);
    si (!f || !locus->oppidum)
    {
        redde FALSUM;
    }
    _soles_vertere(locus);

    /* ut loca tofi (terrenum_tofi_loca.c) */
    regio->minorum_numerus          = ZEPHYRUM;
    regio->fundamentum.altitudo     = _fundamentum;
    regio->fundamentum.datum        = locus;
    regio->fundamentum.libra        = regio->aqua;
    regio->fundamentum.libra_lenis  = _libra_altissima;
    regio->fundamentum.aqua         = NIHIL;
    regio->loca.pondera             = _loca;
    regio->loca.datum               = locus;
    regio->loca.flexus              = 0.5f;
    regio->locus_nudus              = LOCUS_VIAE + I;
    si (   !terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_PRATUM,
               LOCUS_AGRI)
        || !terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_RUPES,
               LOCUS_VIAE))
    {
        redde FALSUM;
    }
    regio->rupes_procul = VERUM;
    memcpy(regio->formula.colores.saxum, SAXUM, magnitudo(SAXUM));
    memcpy(regio->minores[ZEPHYRUM].formula.colores.saxum, SAXUM,
        magnitudo(SAXUM));
    _viam_tingere(regio);

    _formam_ponere(locus, f, regio->aqua);
    redde VERUM;
}


/* ==================================================
 * In terra vera
 * ================================================== */

/* locus viarum tritarum inter loca regionis: ultimus, quem orbis non
 * tenet (ORBIS_PLAGAE_NUMERUS minor est) */
#define LOCUS_TERRAE_VIAE  (TERRENUM_LOCI_MAXIMI - I)

/* solum nudum mundi in axibus et partibus oppidi, supra libram */
interior s32
_natura_altitudo (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;
                      s32  m_x;
                      s32  m_z;

    oppidum_locatio_in_mundum(&l->locatio, x, z, &m_x, &m_z);
    redde _partes(terrenum_altitudo_nuda(l->natura, (f32)m_x
        / (f32)OPPIDUM_UNITAS, (f32)m_z / (f32)OPPIDUM_UNITAS)
        - l->libra);
}

interior s32
_natura_aqua (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;
                      s32  m_x;
                      s32  m_z;
                      f32  y;

    oppidum_locatio_in_mundum(&l->locatio, x, z, &m_x, &m_z);
    y = terrenum_aqua_loci(l->natura, (f32)m_x / (f32)OPPIDUM_UNITAS,
        (f32)m_z / (f32)OPPIDUM_UNITAS);
    /* longe sub terra: nulla (TerrenumFundamentum.aqua) */
    redde y < -900.0f ? OPPIDUM_RIPA_SICCA : _partes(y - l->libra);
}

/* loca regionis ut erant, et viae tritae oppidi in loco vacuo: gramen
 * in eis non crescit (terrenum_nuditas) */
interior vacuum
_loca_terrae (
    constans vacuum* datum,
                f32  x,
                f32  z,
                f32* pondera)
{
    constans OppidumLocus* l = (constans OppidumLocus*)datum;
                      s32  p_x;
                      s32  p_z;

    si (l->natura->loca.pondera)
    {
        l->natura->loca.pondera(l->natura->loca.datum, x, z, pondera);
    }
    _punctum(l, x, z, &p_x, &p_z);
    pondera[LOCUS_TERRAE_VIAE] = (f32)oppidum_tritum(l->oppidum, p_x,
        p_z) / (f32)FIXUS_UNUM;
}

/* ostia cellarum in rupe: ubi murus sustinens rupem tegit, nulla */
interior vacuum
_cellas_tectas_tollere (
                        Oppidum* o,
    constans OppidumSubstructio* m)
{
    s32 manent = ZEPHYRUM;
    s32 k;
    s32 c;

    per (k = ZEPHYRUM; k < o->cellarum; k++)
    {
        b32 tecta = FALSUM;

        per (c = ZEPHYRUM; c < m->camporum && !tecta; c++)
        {
            constans OppidumPila* a  = &m->pilae[m->campi[c].a];
            constans OppidumPila* b  = &m->pilae[m->campi[c].b];
            f32 d_x                  = (f32)(b->x - a->x);
            f32 d_z                  = (f32)(b->z - a->z);
            f32 q                    = d_x * d_x + d_z * d_z + 1.0f;
            f32 p_x                  = (f32)(o->cellae[k].x - a->x);
            f32 p_z                  = (f32)(o->cellae[k].z - a->z);
            f32 t                    = (p_x * d_x + p_z * d_z) / q;
            f32 foras  = (f32)fabs((f64)(p_x * d_z - p_z * d_x))
                / (f32)sqrt((f64)q);

            /* murus deorsum foras inclinat */
            tecta = t > -0.2f && t < 1.2f
                && foras < 12.0f * (f32)OPPIDUM_UNITAS;
        }
        si (!tecta)
        {
            o->cellae[manent++] = o->cellae[k];
        }
    }
    o->cellarum = manent;
}

/* petra vestita ad pedem muri non emergit, ne crepidines lapides
 * secent: cellae sub muro et paulo ante eum ut intra oppidum
 * notantur (tofus: forma->tofus_vetatur). Inter domum et summum muri
 * solum deprimitur, ne gramen per lapides emergat */
#define PETRAE_ABSUNT  (-XL * OPPIDUM_UNITAS)
#define PEDIS_AMBITUS  (III * OPPIDUM_UNITAS)
#define PEDIS_LATUS    (II * OPPIDUM_UNITAS)

interior vacuum
_petram_ad_murum_tollere (
                       Oppidum* o,
    constans OppidumSubstructio* m)
{
    s32 c;
    s32 k;

    per (k = ZEPHYRUM; k < OPPIDUM_SOLI_LATITUDO
        * OPPIDUM_SOLI_LONGITUDO; k++)
    {
        s32 x = (k % OPPIDUM_SOLI_LATITUDO + OPPIDUM_SOLI_SINISTRA)
            * OPPIDUM_UNITAS;
        s32 z = (k / OPPIDUM_SOLI_LATITUDO + OPPIDUM_SOLI_SUMMUM)
            * OPPIDUM_UNITAS;

        per (c = ZEPHYRUM; c < m->camporum; c++)
        {
            constans OppidumPila* a = &m->pilae[m->campi[c].a];
            constans OppidumPila* b = &m->pilae[m->campi[c].b];
            f32 d_x = (f32)(b->x - a->x);
            f32 d_z = (f32)(b->z - a->z);
            f32 longa = (f32)sqrt((f64)(d_x * d_x + d_z * d_z + 1.0f));
            f32 p_x = (f32)(x - a->x);
            f32 p_z = (f32)(z - a->z);
            f32 iuxta = (p_x * d_x + p_z * d_z) / longa;
            f32 foras = (p_x * d_z - p_z * d_x) / longa;
            f32 pes;

            si (   iuxta < -(f32)PEDIS_LATUS
                || iuxta > longa + (f32)PEDIS_LATUS)
            {
                perge;
            }
            /* normalis pilarum foras spectat */
            foras  = d_z * (f32)a->n_x - d_x * (f32)a->n_z < 0.0f
                ? -foras : foras;
            pes    = (f32)oppidum_substructionis_foras(
                m->campi[c].summum, oppidum_solum(o, x, z),
                OPPIDUM_SUBSTRUCTIO_PILA);
            si (   iuxta >= 0.0f && iuxta <= longa
                && foras > -(f32)PEDIS_AMBITUS
                && foras < (f32)oppidum_substructionis_foras(
                    m->campi[c].summum, m->campi[c].summum,
                    OPPIDUM_SUBSTRUCTIO_FRONS)
                && o->altitudines[k] > m->campi[c].summum
                    - OPPIDUM_UNITAS)
            {
                o->altitudines[k] = m->campi[c].summum - OPPIDUM_UNITAS;
            }
            si (   foras > -(f32)PEDIS_AMBITUS && foras < pes
                + (f32)PEDIS_AMBITUS)
            {
                o->spatia[k] = PETRAE_ABSUNT;
            }
        }
    }
}

b32
oppidum_in_terra_ponere (
                      Piscina* piscina,
    constans OppidumPraecepta* praecepta,
                          s32  x,
                          s32  z,
                          s32  directio,
                TerrenumRegio* regio,
                 OppidumLocus* locus)
{
    OppidumPraecepta  cum_aqua;
       TerrenumRegio* natura;
       TerrenumForma* f;

    si (!piscina || !praecepta || !regio || !locus)
    {
        redde FALSUM;
    }
    cum_aqua       = *praecepta;
    cum_aqua.aqua  = _natura_aqua;
    memset(locus, ZEPHYRUM, magnitudo(*locus));
    f       = _formam_vacuam(regio);
    natura  = (TerrenumRegio*)piscina_allocare(piscina,
        magnitudo(TerrenumRegio));
    si (!f || !natura)
    {
        redde FALSUM;
    }
    *natura        = *regio;
    locus->natura  = natura;
    /* ut in probatione: finis viae (via_ima) supra aquam numeratur */
    locus->libra    = regio->aqua;
    locus->locatio  = oppidum_locatio(x, z, ZEPHYRUM, directio);
    locus->oppidum  = oppidum_struere(piscina, &cum_aqua,
        _natura_altitudo, locus);
    si (!locus->oppidum)
    {
        redde FALSUM;
    }
    _soles_vertere(locus);
    locus->substructio = oppidum_substruere(piscina, locus->oppidum);
    si (!locus->substructio)
    {
        redde FALSUM;
    }
    locus->ripa = oppidum_viam_ripae_ducere(piscina, locus->oppidum,
        locus->substructio, _natura_aqua, locus);
    si (!locus->ripa)
    {
        redde FALSUM;
    }
    _cellas_tectas_tollere(locus->oppidum, locus->substructio);
    _petram_ad_murum_tollere(locus->oppidum, locus->substructio);
    _formam_ponere(locus, f, locus->libra);
    /* silva insulae usque ad muros: spatium solum iudicat */
    f->area_rerum        = 0.0f;
    regio->loca.pondera  = _loca_terrae;
    regio->loca.datum    = locus;
    regio->locus_nudus   = LOCUS_TERRAE_VIAE + I;
    /* formulae plenae: via sine colore suo manet */
    si (terrenum_minorem_loci_addere(regio, TERRENUM_LOCUS_RUPES,
        LOCUS_TERRAE_VIAE))
    {
        _viam_tingere(regio);
    }
    redde VERUM;
}

f32
oppidum_loci_solum (
    constans OppidumLocus* locus,
                      f32  x,
                      f32  z)
{
    s32 p_x;
    s32 p_z;

    _punctum(locus, x, z, &p_x, &p_z);
    redde locus->libra + (f32)oppidum_solum(locus->oppidum, p_x, p_z)
        / (f32)OPPIDUM_UNITAS;
}

StereometriaVector
oppidum_loci_in_mundum (
    constans OppidumLocus* locus,
       StereometriaVector  punctum)
{
    StereometriaVector v = oppidum_locatio_punctum_in_mundum(
        &locus->locatio, punctum);

    v.y = punctum.y + locus->libra;
    redde v;
}

StereometriaVector
oppidum_loci_in_oppidum (
    constans OppidumLocus* locus,
       StereometriaVector  punctum)
{
    StereometriaVector v = oppidum_locatio_punctum_in_oppidum(
        &locus->locatio, punctum);

    v.y = punctum.y - locus->libra;
    redde v;
}

vacuum
oppidum_loci_directionem (
    constans OppidumLocus* locus,
                      s32* d_x,
                      s32* d_z)
{
    oppidum_locatio_vectorem_in_mundum(&locus->locatio, *d_x, *d_z, d_x,
        d_z);
}

StereometriaMatrix
oppidum_loci_matrix (
    constans OppidumLocus* locus)
{
    StereometriaMatrix m = oppidum_locatio_matrix(&locus->locatio);

    m.e[XIII] = locus->libra;
    redde m;
}

vacuum
oppidum_retis_locus (
    constans OppidumLocus* locus,
                      s32  x,
                      s32  y,
                      s32  z,
                      f32* mundi)
{
    si (locus && mundi)
    {
        StereometriaVector v = oppidum_loci_in_mundum(locus,
            stereometria_vector((f32)x / (f32)OPPIDUM_UNITAS, (f32)y
                / (f32)OPPIDUM_UNITAS, (f32)z / (f32)OPPIDUM_UNITAS));

        mundi[ZEPHYRUM]  = v.x;
        mundi[I]         = v.y;
        mundi[II]        = v.z;
    }
}

/* OppidumAltitudo: spatium ab alienis */
interior s32
_ab_alienis (
    constans vacuum* datum,
                s32  x,
                s32  z)
{
    constans OppidumLocus* locus = (constans OppidumLocus*)datum;
        TerrenumViaeLocus  via;
                      f32  p[III];

    oppidum_retis_locus(locus, x, ZEPHYRUM, z, p);
    si (!locus->alienae.quaerere(locus->alienae.datum, p[ZEPHYRUM],
        p[II], &via))
    {
        redde OPPIDUM_ALIENAE_PROCUL;
    }
    redde (s32)(via.spatium * (f32)OPPIDUM_UNITAS);
}

vacuum
oppidum_vias_alienas_dare (
             OppidumLocus* locus,
     constans TerrenumVia* viae)
{
    si (locus && locus->oppidum && viae && viae->quaerere)
    {
        locus->alienae                   = *viae;
        locus->oppidum->alienae          = _ab_alienis;
        locus->oppidum->alienarum_datum  = locus;
    }
}
