/* ambulator_viatores.c - vide ambulator_viatores.h */
#include "ambulator_viatores.h"
#include "incola_motus.h"
#include "statua_pictura.h"
#include <math.h>
#include <string.h>

#define PI_F             3.14159265f
#define DIES_ORDINARIUS  1200.0f     /* secundae, si horologium stat */
#define HORA_DIEI_NOVI   5.0f
#define PROSPECTUS       1.5f        /* directio inter puncta tam longe
                                      * ante et post: flexus lenis */
#define PROPE            28.0f       /* ultra: positura rarius */
#define AD_OCULUM        1.1f
#define MIXTIO           0.25f       /* secundae */
#define OBSTAT           1.7f        /* persona tam prope ante eum */
#define ASPICIT          7.0f
#define CAPUT_MAXIMUM    1.1f        /* radiani */
#define ALACRITAS        1.7f        /* via longa est: citius quam
                                      * specimen ambulat */
#define FESTINATIO 0.3f        /* pars celeritatis */
#define MORA_SERMONIS    45.0f       /* tardior loquens non consistit */
#define MORA_MAXIMA      60.0f       /* longius: tabula vincit */
#define ORA_QUIETIS      0.9f        /* a margine viae, stantibus */
#define VERTENDI         5.0f        /* radiani in secunda */
#define LATERIS          1.2f        /* unitates in secunda */


#define MANSIONIS        0.95f       /* duo stantes non propius */
#define ORDINIS          1.1f        /* unitates viae inter ordines */
#define MANSIONES        256         /* locorum numerus temptatus */
#define VISITATIONIS_HORAE 13.0f     /* dies ambulandi: ire, quiescere,
                                      * redire */
#define QUIES_MINIMA     2.0f        /* horae in oppido, sine via */


/* ==================================================
 * Formae
 * ================================================== */

interior vacuum
_formam_describere (
                    i32  k,
    IncolaePraescriptum* p)
{
    commutatio (k)
    {
        casus ZEPHYRUM: incola_agricola(p);       frange;
        casus I:        incola_olitrix(p);        frange;
        casus II:       incola_ordinarius(p);     frange;
        casus III:      incola_corvus(p, VERUM);  frange;
        casus IV:       incola_vidua(p);          frange;
        casus V:        incola_scriba(p);         frange;
        ordinarius:
            (vacuum)incola_oppidanus(p, (k - VI) * II);
            frange;
    }
}

/* plerique aliquid portant */
interior vacuum
_onus_eligere (
    AmbulatorViatorVisus* q,
         constans Viator* a)
{
    hic_manens constans s32 RES[IV] = {
        INCOLAE_INSTRUMENTUM_SACCUS, INCOLAE_INSTRUMENTUM_CORBIS_PLENA,
        INCOLAE_INSTRUMENTUM_FASCIS, INCOLAE_INSTRUMENTUM_CORBIS
    };
    i32 s = a->semen >> IV;

    q->opus  = -I;
    q->res   = INCOLAE_INSTRUMENTUM_NULLUM;
    /* quibus res propria iam in manu est, onus non portant */
    si (q->forma == I || q->forma == IV || (s & III) == ZEPHYRUM)
    {
        redde;
    }
    q->res   = RES[(s >> II) & III];
    q->opus  = q->res == (s32)INCOLAE_INSTRUMENTUM_FASCIS
        || q->res == (s32)INCOLAE_INSTRUMENTUM_SACCUS
        ? (s32)INCOLAE_OPUS_GERIT : (s32)INCOLAE_OPUS_PORTAT;
}

/* punctum in media via; ultra finem eius, si viator locum in oppido
 * habet, in via oppidi. Si @in_oppido, @situs valet */
interior b32
_medium_legere (
    constans AmbulatorViatores* v,
                           s32  k,
                           f32  progressus,
                           f32* x,
                           f32* z,
                           f32* dimidium,
               DeversoriiSitus* situs,
                           b32* in_oppido)
{
    constans AmbulatorViatorVisus* q = &v->visus[k];
                              f32  ultra = q->porta ? progressus
                                  - v->viatores->viatores[k].longitudo
                                  : -progressus;
                      ViatorLocus l;
                              f32 u;
                              f32 w;

    *in_oppido = q->deversorium >= ZEPHYRUM && ultra > 0.0f;
    si (*in_oppido)
    {
        ambulator_deversorii_locus(&v->deversoria.loca[q->deversorium],
            ultra, situs);
        *x         = situs->x;
        *z         = situs->z;
        *dimidium  = situs->latus * 2.0f;
        redde VERUM;
    }
    redde viatores_locus(v->viatores, k, progressus, &l)
        && terrenum_vias_iter(v->solum, l.via, l.iter, x, z, &u, &w,
            dimidium);
}

/* locus in media via, directio itineris lenita */
interior b32

_locum_computare (
    constans AmbulatorViatores* v,
                           s32  k,
                           f32  progressus,
                           s32  directio,
                           f32* x,
                           f32* z,
                           f32* d_x,
                           f32* d_z,
                           f32* dimidium)
{
    DeversoriiSitus situs;
                b32 in_oppido;
                f32 p[II][II];
                f32 u;
                f32 w;
                f32 m;
                s32 j;

    per (j = ZEPHYRUM; j < II; j++)
    {
        si (!_medium_legere(v, k, progressus + (j ? PROSPECTUS
            : -PROSPECTUS), &p[j][0], &p[j][I], &m, &situs,
            &in_oppido))
        {
            redde FALSUM;
        }
    }
    si (!_medium_legere(v, k, progressus, x, z, dimidium, &situs,
        &in_oppido))
    {
        redde FALSUM;
    }
    u     = p[I][0] - p[0][0];
    w     = p[I][I] - p[0][I];
    m     = (f32)sqrt((f64)(u * u + w * w));
    m     = m > 0.001f ? (f32)directio / m : 0.0f;
    *d_x  = u * m;
    *d_z  = w * m;
    redde VERUM;
}

/* iter tabulae inter mansiones duas paulum contrahitur: sic ad locum
 * suum pervenit et inde abit sine saltu et sine mora */
interior f32
_contrahere (
    constans AmbulatorViatores* v,
                           s32  k,
                           f32  progressus)
{
    constans AmbulatorViatorVisus* q = &v->visus[k];
                              f32  l = v->viatores->viatores[k]
                                  .longitudo;

    redde l <= 0.0f ? progressus : q->recessus[ZEPHYRUM] + progressus
        * (l - q->recessus[ZEPHYRUM] - q->recessus[I]) / l;
}

/* cuique in utroque fine locus proprius, quam proximus fini: terni
 * iuxta viam, ordines retro. Loci comparantur, non numeri, quia viae
 * plures in eodem bivio desinunt */
interior vacuum
_mansiones_dare (
    AmbulatorViatores* v)
{
    f32 x[VIATORES_MAXIMI * II];
    f32 z[VIATORES_MAXIMI * II];
    s32 n = ZEPHYRUM;
    s32 k;
    s32 f;
    s32 j;
    s32 i;

    per (k = ZEPHYRUM; k < v->viatores->viatorum * II; k++)
    {
        AmbulatorViatorVisus* q  = &v->visus[k / II];
                         f32  l  = v->viatores->viatores[k / II]
                             .longitudo;

        f = k % II;
        per (j = ZEPHYRUM; j < MANSIONES; j++)
        {
            f32 recessus = (f32)(j / III) * ORDINIS + (f32)(j % III)
                * 0.4f;
            f32 ora      = ORA_QUIETIS + (f32)(j % III);
            f32 d_x;
            f32 d_z;
            f32 dimidium;

            si (   recessus > l * 0.25f
                || !_locum_computare(v, k / II, f ? l - recessus
                    : recessus, f ? I : -I, &x[n], &z[n], &d_x, &d_z,
                    &dimidium))
            {
                frange;
            }
            x[n] -= d_z * (dimidium + ora);
            z[n] += d_x * (dimidium + ora);
            per (i = ZEPHYRUM; i < n; i++)
            {
                si ((x[i] - x[n]) * (x[i] - x[n]) + (z[i] - z[n])
                    * (z[i] - z[n]) < MANSIONIS * MANSIONIS)
                {
                    frange;
                }
            }
            q->recessus[f]  = recessus;
            q->ora[f]       = ora;
            si (i == n)
            {
                n++;
                frange;
            }
        }
    }
}

b32
ambulator_viatores_parare (
          AmbulatorViatores* v,
                    Piscina* piscina,
     constans AmbulatorViae* viae,
                        i32  semen,
                        s32  numerus)
{
    Viatores* w;
         s32  pondera[ORBIS_VIARUM_FINES];
         s32  k;

    si (!v)
    {
        redde FALSUM;
    }
    memset(v, ZEPHYRUM, magnitudo(*v));
    si (!piscina || !viae || !viae->viae || !viae->solum)
    {
        redde FALSUM;
    }
    v->solum         = viae->solum;
    v->longitudines  = (f32*)piscina_allocare_ordinatum(piscina,
        (memoriae_index)(viae->viae->viarum + I) * magnitudo(f32), IV);
    v->matrices      = (StereometriaMatrix*)piscina_allocare_ordinatum(
        piscina, (memoriae_index)VIATORES_MAXIMI * INCOLAE_ARTICULI
            * magnitudo(StereometriaMatrix), XVI);
    v->instrumenta   = incola_instrumenta_creare(piscina);
    si (!v->longitudines || !v->matrices || !v->instrumenta)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < viae->viae->viarum; k++)
    {
        v->longitudines[k] = terrenum_vias_longitudo(viae->solum, k);
    }
    per (k = ZEPHYRUM; k < viae->finium; k++)
    {
        pondera[k] = viae->fines[k].pondus;
    }
    per (k = ZEPHYRUM; k < (s32)AMBULATOR_VIATORUM_FORMAE; k++)
    {
        IncolaePraescriptum p;
            IncolaeMensurae m;

        _formam_describere((i32)k, &p);
        v->formae[k].statua     = incola_struere(&p, piscina);
        v->formae[k].celeritas  = incola_motus_celeritas(&p);
        incola_mensurae(&p, &m);
        v->formae[k].scala   = m.scala;
        v->formae[k].corvus  = p.genus == INCOLAE_GENUS_CORVUS;
        si (   !v->formae[k].statua
            || !incola_motus_addere(v->formae[k].statua, &p, piscina)
            || !incola_opera_addere(v->formae[k].statua, &p, piscina))
        {
            redde FALSUM;
        }
    }
    w = viatores_creare(piscina, viae->viae, v->longitudines, pondera,
        viae->finium, semen, numerus);
    si (!w)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < w->viatorum; k++)
    {
                      Viator* a = &w->viatores[k];
        AmbulatorViatorVisus* q = &v->visus[k];

        q->forma      = a->semen % AMBULATOR_VIATORUM_FORMAE;
        a->celeritas  = v->formae[q->forma].celeritas * ALACRITAS;
        _onus_eligere(q, a);
    }
    per (k = ZEPHYRUM; k < (s32)VIATORES_MAXIMI; k++)
    {
        v->visus[k].deversorium = -I;
    }
    v->viatores = w;
    _mansiones_dare(v);
    redde VERUM;
}

/* centrum finis viae: @finis 0 originis, I metae */
interior b32
_finem_legere (
    constans AmbulatorViatores* v,
                           s32  k,
                           s32  finis,
                           f32* x,
                           f32* z)
{
    f32 d_x;
    f32 d_z;
    f32 dimidium;

    redde _locum_computare(v, k, finis ? v->viatores->viatores[k]
        .longitudo : 0.0f, I, x, z, &d_x, &d_z, &dimidium);
}

s32
ambulator_viatores_oppido_dare (
        AmbulatorViatores* v,
                  Piscina* piscina,
    constans OppidumLocus* locus,
    constans OppidumMunia* munia,
               IncolaVita* vita)
{
    f32 porta_x  = 0.0f;
    f32 porta_z  = 0.0f;
    s32 n        = ZEPHYRUM;
    s32 k;

    si (!v || !v->viatores || !piscina || !locus)
    {
        redde ZEPHYRUM;
    }
    per (k = ZEPHYRUM; k < v->viatores->viatorum * II; k++)
    {
        AmbulatorViatorVisus* q = &v->visus[k / II];
                         f32  x;
                         f32  z;

        si (!_finem_legere(v, k / II, k % II, &x, &z))
        {
            perge;
        }
        si (!v->deversoria.numerus)
        {
            si (!ambulator_deversoria_parare(&v->deversoria, piscina,
                locus, munia, x, z, DEVERSORIA_MAXIMA))
            {
                perge;
            }
            porta_x = x;
            porta_z = z;
        }
        si (   n < v->deversoria.numerus && q->deversorium < ZEPHYRUM
            && (x - porta_x) * (x - porta_x) + (z - porta_z)
                * (z - porta_z) < 4.0f)
        {
            q->deversorium  = n++;
            q->porta        = k % II;
        }
    }
    /* per annum disponuntur: sic fere semper aliquis adest */
    per (k = ZEPHYRUM; k < v->viatores->viatorum; k++)
    {
        constans AmbulatorViatorVisus* q = &v->visus[k];

        si (q->deversorium >= ZEPHYRUM)
        {
            (vacuum)viatores_hospitium_dare(v->viatores, k, q->porta,
                VISITATIONIS_HORAE, ((f32)q->deversorium + 0.5f)
                    / (f32)n);
        }
    }
    incola_vitae_hospites_dare(vita, v->corpora,
        v->viatores->viatorum);
    redde n;
}

f32
ambulator_viatorum_tempus (

    i32 tempus_anni,
    i32 dies_acti,
    i32 dies_temporis,
    f32 hora)
{
    i32 dies = dies_temporis > ZEPHYRUM ? tempus_anni * dies_temporis
        + dies_acti % dies_temporis : dies_acti % VIATORES_DIES_ANNI;

    redde (f32)dies * 24.0f + (hora < HORA_DIEI_NOVI ? hora + 24.0f
        : hora);
}


/* ==================================================
 * Gradus
 * ================================================== */

interior f32
_angulum_ducere (
    f32 a,
    f32 meta,
    f32 maximum)
{
    f32 d = (f32)fmod((f64)(meta - a), 2.0 * PI_F);

    d = d > PI_F ? d - 2.0f * PI_F : d < -PI_F ? d + 2.0f * PI_F : d;
    redde a + (d > maximum ? maximum : d < -maximum ? -maximum : d);
}

interior vacuum
_cyclum_ponere (
    AmbulatorViatorVisus* q,
                     b32  ambulat)
{
    s32 c = ambulat ? (s32)INCOLAE_CYCLUS_GRESSUS
        : (s32)INCOLAE_CYCLUS_QUIES;

    si (q->opus >= ZEPHYRUM)
    {
        c = incola_opus_cyclus(ambulat ? q->opus
            : q->opus == (s32)INCOLAE_OPUS_GERIT
                ? (s32)INCOLAE_OPUS_SUSTINET : (s32)INCOLAE_OPUS_TENET);
    }
    si (c == q->cyclus)
    {
        redde;
    }
    q->cyclus_prior  = q->cyclus;
    q->tempus_prior  = q->tempus;
    q->cyclus        = c;
    q->tempus        = 0.0f;
    q->mixtio        = 0.0f;
}

/* persona ante eum in itinere stat */
interior b32
_impeditur (
    constans AmbulatorViatorVisus* q,
                              f32  x,
                              f32  y,
                              f32  z)
{
    f32 d_x  = x - q->x;
    f32 d_z  = z - q->z;
    f32 d    = d_x * d_x + d_z * d_z;
    f32 ante   = d_x * (f32)sin((f64)q->angulus)
        + d_z * (f32)cos((f64)q->angulus);

    redde d < OBSTAT * OBSTAT && fabs((f64)(y - q->y)) < 2.0
        && ante > 0.0f && ante * ante > d * 0.35f;
}

interior vacuum
_caput_ducere (
    AmbulatorViatorVisus* q,
                     f32  x,
                     f32  z,
                     f32  secundae)
{
    f32 d_x   = x - q->x;
    f32 d_z   = z - q->z;
    f32 meta  = 0.0f;

    si (d_x * d_x + d_z * d_z < ASPICIT * ASPICIT)
    {
        meta = _angulum_ducere(0.0f, (f32)atan2((f64)d_x, (f64)d_z)
            - q->angulus, PI_F);
        /* qui a tergo est, non aspicitur */
        meta = fabs((f64)meta) > 1.9 ? 0.0f : meta > CAPUT_MAXIMUM
            ? CAPUT_MAXIMUM : meta < -CAPUT_MAXIMUM ? -CAPUT_MAXIMUM
            : meta;
    }
    q->caput = _angulum_ducere(q->caput, meta, 3.0f * secundae);
}

/* quantum ultra finem viae, in oppidum, hora data eat; 0: non intrat.
 * @quiescit: in deversorio; @redit: inde ad portam */
interior f32
_visitatio (
    constans AmbulatorViatores* v,
                           s32  k,
           constans ViatorIter* iter,
                           b32* quiescit,
                           b32* redit)
{
    constans AmbulatorViatorVisus* q = &v->visus[k];
                              f32  longitudo;
                              f32  ad;
                              f32  ab;

    *quiescit  = FALSUM;
    *redit     = FALSUM;
    /* iter nimis longum ad portam ipsam non pervenit */
    si (   q->deversorium < ZEPHYRUM
        || iter->status != (i32)VIATOR_MORATUR
        || (q->porta ? v->viatores->viatores[k].longitudo
            - iter->progressus : iter->progressus) > 0.5f
        || (iter->directio > ZEPHYRUM ? I : ZEPHYRUM) != q->porta)
    {
        redde 0.0f;
    }
    longitudo = q->recessus[q->porta]
        + v->deversoria.loca[q->deversorium].longitudo;
    si (iter->mora_tota * iter->unitates < II * longitudo
        + QUIES_MINIMA * iter->unitates)
    {
        redde 0.0f;
    }
    ad         = iter->mora * iter->unitates;
    ab         = (iter->mora_tota - iter->mora) * iter->unitates;
    *redit     = ab < longitudo;
    *quiescit  = ad >= longitudo && ab >= longitudo;
    redde *quiescit ? longitudo : ad < ab ? ad : ab;
}

/* @directio: gressus; @quiescit: in deversorio */
interior s32
_actionem_legere (
    constans AmbulatorViatores* v,
                           s32  k,
                           i32  status,
                           s32  directio,
                           b32  in_oppido,
                           b32  quiescit)
{
    constans AmbulatorViatorVisus* q = &v->visus[k];

    si (quiescit)
    {
        redde VIATORIS_AREA + v->deversoria.loca[q->deversorium].genus;
    }
    si (in_oppido)
    {
        redde VIATORIS_INTUS;
    }
    si (status == (i32)VIATOR_PERNOCTAT)
    {
        redde VIATORIS_NOX;
    }
    si (status == (i32)VIATOR_MORATUR)
    {
        redde VIATORIS_FINIS;
    }
    redde q->deversorium < ZEPHYRUM ? VIATORIS_VIA
        : (directio > ZEPHYRUM) == (q->porta != ZEPHYRUM)
        ? VIATORIS_AD_OPPIDUM : VIATORIS_AB_OPPIDO;
}

/* unus viator. FALSUM: procul est aut solum deest */
interior b32
_viatorem_gradui (
        AmbulatorViatores* v,
     constans MundusSolum* solum,
                      s32  k,
      constans ViatorIter* iter,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  secundae)
{
    AmbulatorViatorVisus* q          = &v->visus[k];
                     b32  quiescit;
                     b32  redit;
                     f32  ultra     = _visitatio(v, k, iter, &quiescit,
                         &redit);
                     s32 directio  = redit ? -iter->directio
                         : iter->directio;
                     b32 in_oppido;
         DeversoriiSitus situs;
                     f32 statio;
                     b32 ambulat    = (ultra > 0.0f && !quiescit)
                         || iter->status == (i32)VIATOR_AMBULAT;
                     f32 celeritas  = v->viatores->viatores[k]
                         .celeritas;
                     f32 latus;
                     f32 progressus;
                     f32 d_x;
                     f32 d_z;
                     f32 c_x;
                     f32 c_z;
                     f32 loci_y;
                     f32 motus;
                     b32 impeditus  = FALSUM;
                     b32 loquitur   = FALSUM;

    si (q->videtur && ambulat)
    {
        loquitur   = q->loquitur && q->mora < MORA_SERMONIS;
        impeditus  = loquitur || _impeditur(q, x, y, z);
        q->mora   += impeditus ? celeritas * secundae
            : -celeritas * FESTINATIO * secundae;
    }
    alioquin si (q->mora > 0.0f)
    {
        /* tabula iam stat: residuum plena celeritate ambulat */
        q->mora -= celeritas * secundae;
        ambulat = VERUM;
    }
    q->mora = q->mora < 0.0f || q->mora > MORA_MAXIMA ? 0.0f : q->mora;
    progressus = _contrahere(v, k, iter->progressus)
        + (f32)iter->directio * ultra - (f32)directio * q->mora;
    si (   !_locum_computare(v, k, progressus, directio, &c_x, &c_z,
            &d_x, &d_z, &q->dimidium)
        || !_medium_legere(v, k, progressus, &c_x, &c_z, &q->dimidium,
            &situs, &in_oppido))
    {
        redde FALSUM;
    }
    si ((c_x - x) * (c_x - x) + (c_z - z) * (c_z - z)
        > AMBULATOR_VIATORES_VISUS * AMBULATOR_VIATORES_VISUS)
    {
        redde FALSUM;
    }
    latus = in_oppido ? situs.latus : ambulat || ultra > 0.0f
        ? q->dimidium * 0.5f : q->dimidium
        + (iter->status == (i32)VIATOR_MORATUR
            ? q->ora[iter->directio > ZEPHYRUM ? I : ZEPHYRUM]
            : ORA_QUIETIS + (f32)(k % III) * 0.8f);
    si (!q->videtur)
    {
        q->latus    = latus;
        q->mora     = 0.0f;
        q->mixtio   = 1.0f;
        q->parata   = FALSUM;
        q->angulus  = (f32)atan2((f64)d_x, (f64)d_z);
        q->x        = c_x - d_z * latus;
        q->z        = c_z + d_x * latus;
    }
    alioquin si (q->directio != directio)
    {
        /* redit: dextra nunc altera pars est; viam ambulans transit */
        q->latus = -q->latus;
    }
    q->directio  = directio;
    motus        = latus - q->latus;
    q->latus += motus > LATERIS * secundae ? LATERIS * secundae
        : motus < -LATERIS * secundae ? -LATERIS * secundae : motus;
    c_x += -d_z * q->latus;
    c_z += d_x * q->latus;
    motus = (f32)sqrt((f64)((c_x - q->x) * (c_x - q->x)
        + (c_z - q->z) * (c_z - q->z)));
    q->x = c_x;
    q->z = c_z;
    si (!mundus_solum_altitudo(solum, c_x, c_z, &loci_y))
    {
        redde FALSUM;
    }
    /* gradus lapidum et pontium leniter; in oppido sub arcu aut ubi
     * solum aliud supra est, rete valet */
    si (in_oppido && fabs((f64)(loci_y - situs.y)) > 1.0)
    {
        loci_y = situs.y;
    }
    q->y = !q->videtur || fabs((f64)(loci_y - q->y)) > 1.5 ? loci_y
        : q->y + (loci_y - q->y) * (secundae * 12.0f > 1.0f ? 1.0f
            : secundae * 12.0f);
    ambulat = (ambulat && !impeditus) || motus > 0.2f * celeritas
        * secundae;
    /* stans ad viam se vertit */
    statio = quiescit && in_oppido ? (f32)atan2(
        (f64)v->deversoria.loca[q->deversorium].d_x,
        (f64)v->deversoria.loca[q->deversorium].d_z)
        : (f32)atan2((f64)d_z, (f64)-d_x);
    q->angulus = _angulum_ducere(q->angulus, loquitur
        ? (f32)atan2((f64)(x - q->x), (f64)(z - q->z))
        : ambulat || impeditus
        ? (f32)atan2((f64)d_x, (f64)d_z) : statio, VERTENDI * secundae);
    _cyclum_ponere(q, ambulat);    /* pes stans terram tenet */
    q->tempus += ambulat && motus < 3.0f * celeritas * secundae
        ? motus / v->formae[q->forma].celeritas : secundae;
    q->tempus_prior  += secundae;
    q->mixtio        += secundae / MIXTIO;
    q->mixtio        = q->mixtio > 1.0f ? 1.0f : q->mixtio;
    _caput_ducere(q, x, z, secundae);
    q->actio = _actionem_legere(v, k, iter->status, directio, in_oppido,
        quiescit);
    redde VERUM;
}

/* secundae diei verae aut, si horologium stat, ordinariae */
interior f32
_dies (
    f32 secundae_diei)
{
    redde secundae_diei > 0.0f ? secundae_diei : DIES_ORDINARIUS;
}

b32
ambulator_viatores_gradui (
        AmbulatorViatores* v,
     constans MundusSolum* solum,
                      f32  tempus,
                      f32  secundae_diei,
                      s32  dies_anni,
                      f32  x,
                      f32  y,
                      f32  z,
                      f32  secundae)
{
    s32 k;

    si (!v || !v->viatores || !solum)
    {
        redde FALSUM;
    }
    si (secundae_diei <= 0.0f)
    {
        v->additum += secundae * 24.0f / DIES_ORDINARIUS;
    }
    v->propinqui = ZEPHYRUM;
    per (k = ZEPHYRUM; k < v->viatores->viatorum; k++)
    {
        AmbulatorViatorVisus* q = &v->visus[k];
                  ViatorIter  iter;

        /* longinqui rarius quaeruntur */
        si (!q->videtur && (v->quadrum + (i32)k) % XVI != ZEPHYRUM)
        {
            perge;
        }
        q->videtur = viatores_iter(v->viatores, k, tempus + v->additum,
            _dies(secundae_diei), dies_anni, &iter)
            && _viatorem_gradui(v, solum, k, &iter, x, y, z, secundae);
        v->corpora[k].adest  = q->videtur;
        v->corpora[k].x      = q->x;
        v->corpora[k].y      = q->y;
        v->corpora[k].z      = q->z;
        v->propinqui         += q->videtur ? I : ZEPHYRUM;
    }
    v->quadrum++;
    redde v->propinqui > ZEPHYRUM;
}

b32
ambulator_viatoribus_cedere (
    constans AmbulatorViatores* v,
          constans MundusSolum* solum,
                  MundusCorpus* corpus)
{
    b32 motum = FALSUM;
    s32 k;

    si (   !v || !v->viatores || !solum || !corpus || corpus->fertur
        || corpus->scandit)
    {
        redde FALSUM;
    }
    per (k = ZEPHYRUM; k < v->viatores->viatorum; k++)
    {
        constans AmbulatorViatorVisus* q   = &v->visus[k];
                                  f32  d_x  =
                                      corpus->x - q->x;
                                  f32 d_z  =
                                      corpus->z - q->z;
                                  f32 d    =
                                      d_x * d_x + d_z * d_z;
                                  f32 y;

        si (   !q->videtur || d < 0.0001f
            || d >= AMBULATOR_VIATORES_SPATIUM
                * AMBULATOR_VIATORES_SPATIUM
            || fabs((f64)(corpus->y - q->y)) > 1.5)
        {
            perge;
        }
        d    = AMBULATOR_VIATORES_SPATIUM / (f32)sqrt((f64)d);
        d_x  = q->x + d_x * d;
        d_z  = q->z + d_z * d;
        si (!mundus_solum_licet(solum, corpus->x, corpus->z, d_x, d_z,
            corpus->radius))
        {
            perge;
        }
        corpus->x = d_x;
        corpus->z = d_z;
        si (!corpus->in_aere && mundus_solum_altitudo(solum, d_x, d_z,
            &y))
        {
            corpus->y = y;
        }
        motum = VERUM;
    }
    redde motum;
}

vacuum
ambulator_viatores_locare (
     AmbulatorViatores* v,
    StereometriaVector  oculus,
         StatuaLocatae* index)
{
    s32 k;

    si (!v || !v->viatores || !index)
    {
        redde;
    }
    per (k = ZEPHYRUM; k < v->viatores->viatorum; k++)
    {
        AmbulatorViatorVisus* q = &v->visus[k];
          StereometriaMatrix* m = v->matrices + k
              * (s32)INCOLAE_ARTICULI;
             constans Statua* s = v->formae[q->forma].statua;
                StatuaLocata  l;
                         f32  d_x  = q->x - oculus.x;
                         f32  d_z  = q->z - oculus.z;
                         f32  d    = d_x * d_x + d_z * d_z;

        si (!q->videtur || d < AD_OCULUM * AD_OCULUM)
        {
            perge;
        }
        si (   d < PROPE * PROPE || !q->parata || (v->quadrum + (i32)k)
            % IV == ZEPHYRUM)
        {
            si (q->mixtio < 1.0f)
            {
                statua_positura_mixta(s, q->cyclus_prior,
                    q->tempus_prior, q->cyclus, q->tempus, q->mixtio,
                    m);
            }
            alioquin
            {
                statua_positura(s, q->cyclus, q->tempus, m);
            }
            incola_caput_vertere(m, q->caput);
            q->parata = VERUM;
        }
        memset(&l, ZEPHYRUM, magnitudo(l));
        l.statua    = s;
        l.matrices  = m;
        l.locatio   = stereometria_multiplicare(stereometria_translatio(
            stereometria_vector(q->x, q->y, q->z)),
            stereometria_rotatio_y(q->angulus));
        (vacuum)statua_locatae_addere(index, &l);
        (vacuum)incola_instrumenta_locare(v->instrumenta, index, m,
            &l.locatio, q->cyclus - (s32)INCOLAE_CYCLUS_OPUS_PRIMUM,
            q->res, q->tempus);
    }
}

s32
ambulator_viator_proximus (
    constans AmbulatorViatores* v,
                           f32  tempus,
                           f32  secundae_diei,
                           s32  dies_anni,
                           f32  x,
                           f32  z,
                           f32* loci_x,
                           f32* loci_z,
                           f32* distantia)
{
    f32 optima   = 1.0e18f;
    s32 electus  = -I;
    s32 k;

    si (!v || !v->viatores || !loci_x || !loci_z)
    {
        redde -I;
    }
    per (k = ZEPHYRUM; k < v->viatores->viatorum; k++)
    {
        ViatorIter iter;
               f32 a_x;
               f32 a_z;
               f32 u;
               f32 w;
               f32 d;

        si (   !viatores_iter(v->viatores, k, tempus + v->additum,
                _dies(secundae_diei), dies_anni, &iter)
            || !_locum_computare(v, k, _contrahere(v, k,
                iter.progressus), iter.directio, &a_x, &a_z, &u, &w,
                &d))
        {
            perge;
        }
        d = (a_x - x) * (a_x - x) + (a_z - z) * (a_z - z);
        si (d < optima)
        {
            optima   = d;
            electus  = k;
            *loci_x  = a_x;
            *loci_z  = a_z;
        }
    }
    si (distantia)
    {
        *distantia = (f32)sqrt((f64)optima);
    }
    redde electus;
}
