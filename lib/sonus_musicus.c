/* sonus_musicus.c - vide sonus_musicus.h */

#include "sonus_musicus.h"
#include "auditus.h"
#include <math.h>
#include <string.h>

#define CLIVUS_LUCRI  (SONUS_FREQUENTIA / X)


/* ==================================================
 * Exitus mutuatus: sedes concentus supra sedes ambientis
 * ================================================== */

interior b32
_aperire (
     vacuum* ctx,
    Mixtura* mixtura)
{
    SonusMusicus* m = (SonusMusicus*)ctx;

    /* mixtura concentus otiosa est: communis sonat */
    redde m->fundus.aperire(m->fundus.ctx, mixtura);
}

interior vacuum
_claudere (
    vacuum* ctx)
{
    SonusMusicus* m = (SonusMusicus*)ctx;

    m->fundus.claudere(m->fundus.ctx);
}

interior s64
_momentum (
    vacuum* ctx)
{
    SonusMusicus* m = (SonusMusicus*)ctx;

    redde m->fundus.momentum(m->fundus.ctx);
}

interior i32
_mora (
    vacuum* ctx)
{
    SonusMusicus* m = (SonusMusicus*)ctx;

    redde m->fundus.mora(m->fundus.ctx);
}

interior b32
_iubere (
                    vacuum* ctx,
    constans MixturaIussum* iussum)
{
     SonusMusicus* m  = (SonusMusicus*)ctx;
    MixturaIussum  alius;

    alius = *iussum;
    si (!mixtura_ansa_nulla(alius.ansa))
    {
        alius.ansa.sedes += SONUS_AMBIENS_VOCES;
    }
    redde m->fundus.iubere(m->fundus.ctx, &alius);
}

interior b32
_nuntium_legere (
            vacuum* ctx,
    MixturaNuntius* nuntius)
{
    SonusMusicus* m = (SonusMusicus*)ctx;

    dum (m->fundus.nuntium_legere(m->fundus.ctx, nuntius))
    {
        si (   nuntius->genus      == MIXTURA_NUNTIUS_VOX_FINITA
            && nuntius->ansa.sedes >= SONUS_AMBIENS_VOCES)
        {
            nuntius->ansa.sedes -= SONUS_AMBIENS_VOCES;
            redde VERUM;
        }
    }
    redde FALSUM;
}


/* ==================================================
 * Fundus ordinarius: auditus, quem sonus ambiens tenet
 * ================================================== */

interior b32
_auditus_aperire (
     vacuum* ctx,
    Mixtura* mixtura)
{
    (vacuum)mixtura;
    redde ((SonusAmbiens*)ctx)->apertus;
}

interior vacuum
_auditus_claudere (
    vacuum* ctx)
{
    (vacuum)ctx;                      /* ambientis est */
}

interior s64
_auditus_momentum (
    vacuum* ctx)
{
    (vacuum)ctx;
    redde auditus_momentum();
}

interior i32
_auditus_mora (
    vacuum* ctx)
{
    (vacuum)ctx;
    redde auditus_mora();
}

interior b32
_auditus_iubere (
                    vacuum* ctx,
    constans MixturaIussum* iussum)
{
    redde ((SonusAmbiens*)ctx)->apertus && auditus_iubere(iussum);
}

interior b32
_auditus_nuntium_legere (
            vacuum* ctx,
    MixturaNuntius* nuntius)
{
    redde sonus_ambiens_nuntium_alienum((SonusAmbiens*)ctx, nuntius);
}


/* ==================================================
 * Publica
 * ================================================== */

b32
sonus_musicus_parare (
                SonusMusicus* m,
                SonusAmbiens* s,
                     Piscina* piscina,
    constans ConcentusExitus* fundus)
{
    ConcentusExitus exitus;
       MixturaForma forma;

    memset(m, ZEPHYRUM, magnitudo(*m));
    m->ambiens       = s;
    m->piscina       = piscina;
    m->lucrum        = 1.0f;
    m->missum        = -1.0f;
    m->evanescentia  = SONUS_MUSICUS_EVANESCENTIA;
    si (!s || !piscina)
    {
        redde FALSUM;
    }
    si (fundus)
    {
        m->fundus = *fundus;
    }
    alioquin
    {
        m->fundus.aperire         = _auditus_aperire;
        m->fundus.claudere        = _auditus_claudere;
        m->fundus.momentum        = _auditus_momentum;
        m->fundus.mora            = _auditus_mora;
        m->fundus.iubere          = _auditus_iubere;
        m->fundus.nuntium_legere  = _auditus_nuntium_legere;
        m->fundus.ctx             = s;
    }
    exitus.aperire         = _aperire;
    exitus.claudere        = _claudere;
    exitus.momentum        = _momentum;
    exitus.mora            = _mora;
    exitus.iubere          = _iubere;
    exitus.nuntium_legere  = _nuntium_legere;
    exitus.ctx             = m;
    forma.voces            = SONUS_AMBIENS_ALIENAE;
    forma.iussa            = I;       /* mixtura haec numquam reddit */
    forma.nuntii           = II * SONUS_AMBIENS_ALIENAE;
    m->concentus           = concentus_creare(piscina, &forma, &exitus);
    m->cantor    = m->concentus
        ? cantor_creare(piscina, m->concentus, NIHIL) : NIHIL;
    si (!m->cantor)
    {
        redde FALSUM;
    }
    cantor_regio(m->cantor, VERUM, ZEPHYRUM, ZEPHYRUM);
    redde VERUM;
}

vacuum
sonus_musicus_petere (
          SonusMusicus* m,
    constans character* titulus)
{
    si (titulus == m->titulus)
    {
        redde;
    }
    m->titulus      = titulus;
    m->petitum      = NIHIL;
    m->incipiendus  = ZEPHYRUM;
    si (!titulus || !m->cantor)
    {
        redde;
    }
    si (!m->lectus)
    {
        CarminisVitium vitium;

        m->lectus   = VERUM;
        m->legitur  = carmina_ordinaria(m->piscina, &m->liber, &vitium);
    }
    si (m->legitur)
    {
        m->petitum = carmina_invenire(&m->liber,
            chorda_ex_literis(titulus, m->piscina));
    }
}

vacuum
sonus_musicus_lucrum_ponere (
    SonusMusicus* m,
             f32  lucrum)
{
    m->lucrum = !(lucrum > 0.0f) ? 0.0f : lucrum > 1.0f ? 1.0f : lucrum;
}

interior vacuum
_gregem_ponere (
    SonusMusicus* m,
             f32  lucrum,
             i32  clivus)
{
    MixturaIussum iussum;

    mixtura_iussum_parare(&iussum, MIXTURA_IUSSUM_GREGEM_PONERE,
        concentus_initium(m->concentus));
    iussum.grex    = MIXTURA_GREX_MUSICA;
    iussum.lucrum  = lucrum;
    iussum.clivus  = clivus;
    si (concentus_iubere(m->concentus, &iussum))
    {
        m->missum = lucrum;
    }
}

vacuum
sonus_musicus_transitum_ponere (
    SonusMusicus* m,
             s64  ms)
{
    m->evanescentia = ms > ZEPHYRUM ? ms : SONUS_MUSICUS_EVANESCENTIA;
}

/* initium mensurae in qua carmen nunc est */
interior s64
_mensurae_initium (
    SonusMusicus* m)
{
    s64 pulsus   = cantor_pulsus(m->cantor);
    s64 initium  = ZEPHYRUM;
    s64 proxima;
    i32 k;

    per (k = II; (proxima = carmen_pulsus_mensurae(m->nunc, k))
        <= pulsus && proxima > initium; k++)
    {
        initium = proxima;
    }
    redde initium;
}

vacuum
sonus_musicus_sistere (
    SonusMusicus* m)
{
    m->titulus      = NIHIL;
    m->petitum      = NIHIL;
    m->intermissum  = NIHIL;
    si (!m->nunc)
    {
        redde;
    }
    cantor_sistere(m->cantor);
    m->nunc                 = NIHIL;
    m->cadit                = ZEPHYRUM;
    m->ambiens->aula_missa  = -1.0f;    /* aulam suam iterum ponit */
}

vacuum
sonus_musicus_curare (
    SonusMusicus* m,
             s64  ms)
{
    f32 lucrum = m->lucrum * (m->ambiens ? m->ambiens->forma.volumen
        : 0.0f);

    si (!m->cantor)
    {
        redde;
    }
    m->tempus += ms;
    (vacuum)concentus_agere(m->concentus, m->tempus);
    si (m->nunc && m->nunc != m->petitum)
    {
        si (m->cadit <= ZEPHYRUM)
        {
            m->cadit   = m->evanescentia;
            m->cadens  = _mensurae_initium(m);
            _gregem_ponere(m, 0.0f, SONUS_FREQUENTIA / M
                * (i32)m->evanescentia);
        }
        alioquin
        {
            m->cadit -= ms;
            si (m->cadit <= ZEPHYRUM)
            {
                constans Carmen* petitum = m->petitum;
                constans Carmen* finitum = m->nunc;
                            b32  redit       = petitum
                                && petitum == m->intermissum;
                            s64  pulsus   = m->intermissi_pulsus;
             constans character* titulus  = m->titulus;

                sonus_musicus_sistere(m);
                m->petitum = petitum;
                m->titulus = titulus;
                /* quod inter carmen et reditum eius sonuit, iterum
                 * petitum ab initio incipit */
                m->intermissum        = redit ? NIHIL : finitum;
                m->intermissi_pulsus  = m->cadens;
                m->incipiendus        = redit ? pulsus : ZEPHYRUM;
            }
        }
    }
    alioquin si (m->nunc && m->cadit > ZEPHYRUM)
    {
        m->cadit = ZEPHYRUM;            /* iterum petitum: redit */
        _gregem_ponere(m, lucrum, CLIVUS_LUCRI);
    }
    si (!m->nunc && m->petitum && concentus_aperire(m->concentus))
    {
        s64 initium = m->incipiendus;

        si (m->petitum == m->intermissum)
        {
            initium         = m->intermissi_pulsus;  /* ex silentio */
            m->intermissum  = NIHIL;
        }
        si (initium > ZEPHYRUM)
        {
            _gregem_ponere(m, 0.0f, ZEPHYRUM);
            _gregem_ponere(m, lucrum, SONUS_FREQUENTIA / M
                * SONUS_MUSICUS_REDITUS);
        }
        alioquin
        {
            _gregem_ponere(m, lucrum, ZEPHYRUM);
        }
        si (cantor_incipere(m->cantor, m->petitum, initium))
        {
            m->nunc         = m->petitum;
            m->incipiendus  = ZEPHYRUM;
        }
    }
    si (   m->nunc && m->nunc == m->petitum
        && fabs((f64)(lucrum - m->missum)) > 0.005)
    {
        _gregem_ponere(m, lucrum, CLIVUS_LUCRI);
    }
    (vacuum)cantor_agere(m->cantor);
}
