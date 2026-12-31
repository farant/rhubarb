/* pampinus_ora.c - vide pampinus_ora.h */

#include "pampinus_ora.h"

PampinusOraMores
pampinus_orae_mores (
    i64 semen,
    f64 latus,
    f64 extra,
    f64 intra)
{
    PampinusOraMores m;

    m.semen   = semen;
    m.latus   = latus;
    m.extra   = extra;
    m.intra   = intra;
    m.areola  = (intra - extra) * 0.304;
    m.graves  = 0.07;
    redde m;
}

/* quadrum a margine @m distans */
interior b32
_quadrum (
      AreolaeForma* forma,
               f64  latus,
               f64  m,
    AreolaeAmbitus  genus)
{
    f64 q[VIII];

    q[0]  = m;
    q[1]  = m;
    q[2]  = latus - m;
    q[3]  = m;
    q[4]  = latus - m;
    q[5]  = latus - m;
    q[6]  = m;
    q[7]  = latus - m;
    redde areolae_ambitum_addere(forma, q, IV, genus);
}

Pampinus*
pampinus_oram_facere (
                      Piscina*  piscina,
    constans PampinusOraMores*  mores,
                      Areolae** rete)
{
     AreolaeForma* forma;
     AreolaeMores  areolarum;
    PampinusMores  vitis;
          Areolae* r;
              f64  extra = mores->latus - 2.0 * mores->extra;
              f64  intra = mores->latus - 2.0 * mores->intra;

    si (mores->extra >= mores->intra || intra <= 0.0
        || mores->areola <= 0.0)
    {
        redde NIHIL;
    }
    forma = areolae_formam_creare(piscina);
    si (   !forma
        || !_quadrum(forma, mores->latus, mores->extra, AREOLAE_ADDIT)
        || !_quadrum(forma, mores->latus, mores->intra, AREOLAE_TOLLIT))
    {
        redde NIHIL;
    }
    areolarum         = areolae_mores_ordinarii(mores->semen,
        (i32)((extra * extra - intra * intra)
            / (mores->areola * mores->areola)));
    areolarum.graves  = mores->graves;
    r                 = areolae_facere(piscina, forma, &areolarum);
    si (!r)
    {
        redde NIHIL;
    }
    si (rete)
    {
        *rete = r;
    }
    vitis = pampinus_mores_ordinarii(mores->semen + I);
    redde pampinus_facere(piscina, r, &vitis);
}
