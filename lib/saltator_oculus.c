/* saltator_oculus.c - vide saltator_oculus.h */

#include "saltator_oculus.h"

#define CASUS_CELER      8.0f       /* hinc oculus cadentem praecedit */
#define CASUS_PRAEVISIO  0.15f      /* per unitatem celeritatis */
#define DESPECTUS_MORA   0.35f      /* secundae */

interior f32
_inter (
    f32 valor,
    f32 minimum,
    f32 maximum)
{
    redde valor < minimum ? minimum : valor > maximum ? maximum : valor;
}

/* pars viae ad metam hoc gradu; numquam ultra */
interior f32
_appropinquare (
    f32 valor,
    f32 meta,
    f32 celeritas,
    f32 dt)
{
    redde valor + (meta - valor) * _inter(celeritas * dt, 0.0f, 1.0f);
}

vacuum
saltator_oculus_ponere (
            SaltatorOculus* oculus,
    constans SaltatorMores* mores,
    constans SaltatorLusor* lusor)
{
    oculus->ancora     = saltator_lusor_x(lusor);
    oculus->praevisio  = 0.0f;
    oculus->altitudo_petita  = saltator_lusor_pes(lusor)
        + mores->oculi_altitudo;
    oculus->x = oculus->ancora;
    oculus->y = oculus->altitudo_petita;
}

vacuum
saltator_oculus_gradi (
            SaltatorOculus* oculus,
    constans SaltatorMores* mores,
    constans SaltatorLusor* lusor,
                       f32  sinister,
                       f32  dexter,
                       f32  dimidium,
                       f32  dt)
{
    f32 x       = saltator_lusor_x(lusor);
    f32 petita  = saltator_lusor_pes(lusor) + mores->oculi_altitudo;
    f32 limes   = mores->oculi_limes_verticalis;
    f32 sequi   = mores->oculi_celeritas_verticalis;
    f32 meta;

    si (!lusor->in_solo && lusor->vy < -CASUS_CELER)
    {
        petita  += (lusor->vy + CASUS_CELER) * CASUS_PRAEVISIO;
        sequi   *= -lusor->vy / CASUS_CELER;
    }
    si (lusor->despicit > DESPECTUS_MORA)
    {
        petita -= mores->oculi_despectus;
    }

    oculus->ancora = _inter(oculus->ancora, x - mores->oculi_zona,
        x + mores->oculi_zona);
    si (lusor->vx > 1.0f || lusor->vx < -1.0f)
    {
        oculus->praevisio = _appropinquare(oculus->praevisio,
            lusor->vx > 0.0f ? mores->oculi_praevisio
            : -mores->oculi_praevisio, mores->oculi_celeritas * 0.5f,
            dt);
    }
    si (lusor->in_solo)
    {
        oculus->altitudo_petita = petita;
    }
    alioquin
    {
        oculus->altitudo_petita = _inter(oculus->altitudo_petita,
            petita - limes, petita + limes);
    }
    meta = oculus->ancora + oculus->praevisio;
    meta = dexter - sinister <= dimidium * 2.0f
        ? (dexter + sinister) * 0.5f
        : _inter(meta, sinister + dimidium, dexter - dimidium);
    oculus->x = _appropinquare(oculus->x, meta, mores->oculi_celeritas,
        dt);
    oculus->y = _appropinquare(oculus->y, oculus->altitudo_petita,
        sequi, dt);
}
