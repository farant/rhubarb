/* cantus_virgae.c - vide cantus_virgae.h */

#include "cantus_virgae.h"
#include "auditus.h"
#include <math.h>
#include <string.h>

#define PI             3.14159265358979
#define INCLINATIO     0.8f          /* pars viae ad notam scalae */
#define LAPSUS         0.13f         /* per gradum */
#define LENITAS        0.12f
#define TREMOR_CYCLI   5.5
#define GRADUS_SECUNDAE  60.0
#define LUCRUM         0.34f
#define PRIORITAS      X             /* super effectus breves */
#define CLIVUS         (SONUS_FREQUENTIA / L)
#define EXITUS_CLIVUS  (SONUS_FREQUENTIA / V)

f32
cantus_virgae_nota_proxima (
    f32 nota)
{
    hic_manens constans f32 SCALA[VI] = {
        0.0f, 2.0f, 4.0f, 7.0f, 9.0f, 12.0f
    };
    f32 octava   = 12.0f * (f32)floor((f64)nota / 12.0);
    f32 proxima  = octava;
    f32 minima   = 100.0f;
    i32 k;

    per (k = ZEPHYRUM; k < VI; k++)
    {
        f32 l = (f32)fabs((f64)(octava + SCALA[k] - nota));

        si (l < minima)
        {
            minima   = l;
            proxima  = octava + SCALA[k];
        }
    }
    redde proxima;
}

interior f32
_coercere (
    f32 valor)
{
    redde valor < -1.0f ? -1.0f : valor > 1.0f ? 1.0f : valor;
}

vacuum
cantus_virgae_manum_movere (
          VirgaeManus* m,
                  b32  sonat,
                  f32  dextrorsum,
                  f32  sursum)
{
    f32 petita;
    f32 vis;
    f32 tremor;

    si (!sonat)
    {
        m->sonat  = FALSUM;
        m->vis    = 0.0f;
        redde;
    }
    dextrorsum  = _coercere(dextrorsum);
    petita      = CANTUS_VIRGAE_MEDIUM + CANTUS_VIRGAE_AMBITUS
        * _coercere(sursum);
    petita  += (cantus_virgae_nota_proxima(petita) - petita)
        * INCLINATIO;
    vis     = 0.65f + 0.35f * dextrorsum;
    tremor  = dextrorsum > 0.0f ? 0.14f + 0.5f * dextrorsum : 0.14f;
    si (!m->sonat)
    {
        m->sonat   = VERUM;
        m->nota    = petita;
        m->vis     = vis;
        m->tremor  = 0.0f;
        m->phasis  = ZEPHYRUM;
        redde;
    }
    m->nota    += (petita - m->nota) * LAPSUS;
    m->vis     += (vis - m->vis) * LENITAS;
    m->tremor  += (tremor - m->tremor) * LENITAS * 0.5f;
    m->phasis++;
}

f32
cantus_virgae_nota_audita (
    constans VirgaeManus* m)
{
    redde m->nota + m->tremor * (f32)sin(2.0 * PI * TREMOR_CYCLI
        * (f64)m->phasis / GRADUS_SECUNDAE);
}

TibiaParametra
cantus_virgae_tibia (
    vacuum)
{
    TibiaParametra p;

    memset(&p, ZEPHYRUM, magnitudo(p));
    p.genus                   = (f32)TIBIA_PARTIALES;
    p.officium                = 0.5f;
    p.involucrum.impetus      = 0.07f;
    p.involucrum.tenor        = 1.0f;
    p.involucrum.remissio     = 0.25f;
    p.amplitudo               = 0.8f;
    p.partiales[0].ratio      = 1.0f;
    p.partiales[0].amplitudo  = 1.0f;
    p.partiales[1].ratio      = 2.0f;
    p.partiales[1].amplitudo  = 0.26f;
    p.partiales[2].ratio      = 3.0f;
    p.partiales[2].amplitudo  = 0.10f;
    p.partiales[3].ratio      = 4.0f;
    p.partiales[3].amplitudo  = 0.04f;
    redde p;
}

vacuum
cantus_virgae_parare (
     CantusVirgae* a,
     SonusAmbiens* ambiens)
{
    memset(a, ZEPHYRUM, magnitudo(*a));
    a->ambiens = ambiens;
}

vacuum
cantus_virgae_moderari (
     CantusVirgae* a,
              b32  sonat,
              f32  dextrorsum,
              f32  sursum)
{
    cantus_virgae_manum_movere(&a->manus, sonat, dextrorsum, sursum);
    a->alimentum = CANTUS_VIRGAE_ALIMENTUM;
}

interior s64
_momentum (
    vacuum)
{
    redde auditus_momentum() + (s64)auditus_mora();
}

interior vacuum
_incipere (
     CantusVirgae* a,
              f32  nota,
              f32  vis)
{
    MixturaIussum iussum;

    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_TIBIAM, _momentum());
    iussum.ansa = mixtura_rector_capere(a->ambiens->rector, PRIORITAS);
    si (mixtura_ansa_nulla(iussum.ansa))
    {
        redde;
    }
    iussum.tibia   = cantus_virgae_tibia();
    iussum.nota    = nota;
    iussum.lucrum  = vis;
    si (!auditus_iubere(&iussum))
    {
        mixtura_rector_dimittere(a->ambiens->rector, iussum.ansa);
        redde;
    }
    a->ansa        = iussum.ansa;
    a->aperta      = VERUM;
    a->missa_nota  = nota;
    a->missa_vis   = vis;
}

vacuum
cantus_virgae_curare (
    CantusVirgae* a,
              s64  ms)
{
    MixturaIussum iussum;
              f32 nota;
              f32 vis;

    a->alimentum -= ms;
    si (a->alimentum <= ZEPHYRUM)
    {
        a->alimentum    = ZEPHYRUM;
        a->manus.sonat  = FALSUM;
    }
    si (!a->ambiens || !a->ambiens->apertus)
    {
        redde;
    }
    si (   a->aperta
        && !mixtura_rector_vivit(a->ambiens->rector, a->ansa))
    {
        a->aperta = FALSUM;            /* surrepta */
    }
    si (!a->manus.sonat)
    {
        si (a->aperta)
        {
            mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_SISTERE,
                _momentum());
            iussum.ansa    = a->ansa;
            iussum.clivus  = EXITUS_CLIVUS;
            a->aperta      = !auditus_iubere(&iussum);
        }
        redde;
    }
    nota  = cantus_virgae_nota_audita(&a->manus);
    vis   = a->manus.vis * LUCRUM * a->ambiens->forma.volumen;
    si (!a->aperta)
    {
        _incipere(a, nota, vis);
        redde;
    }
    si (nota != a->missa_nota)
    {
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_NOTAM_PONERE,
            _momentum());
        iussum.ansa    = a->ansa;
        iussum.nota    = nota;
        iussum.clivus  = CLIVUS;
        a->missa_nota  = auditus_iubere(&iussum) ? nota : a->missa_nota;
    }
    si (fabs((f64)(vis - a->missa_vis)) > 0.004)
    {
        mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_VOCEM_PONERE,
            _momentum());
        iussum.ansa    = a->ansa;
        iussum.lucrum  = vis;
        iussum.clivus  = CLIVUS;
        a->missa_vis   = auditus_iubere(&iussum) ? vis : a->missa_vis;
    }
}
