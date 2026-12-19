/* umbrator_hlsl.h - emissor HLSL linguae umbratorum
 *
 * Unitatem IUDICATAM ET SANAM (umbrator_iudicare) in textum HLSL
 * vertit. Textus ordine: trunci, res, structurae, functiones omnes
 * (introitus quoque qui non adhibentur: D3DCompile nominatum eligit).
 *
 * FORMA:
 *   truncus T : sedes  ->  struct T { ... };
 *                          cbuffer T : register(bN) { T sedes; };
 *                          ('quadrum.lux' ergo ut scriptum manet)
 *   textura2 t : N     ->  Texture2D t : register(tN);
 *   captor c : N       ->  SamplerState c : register(sN);
 *   structura          ->  membrum 'positio' SV_Position, cetera
 *                          TEXCOORDn ordine
 *   vertex             ->  parametrum n-tum ATTRn (ordine, sine
 *                          indice verticis); index_verticis: 'uint
 *                          umbrator_K : SV_VertexID' et in corpore
 *                          'int K = (int)umbrator_K;' (HLSL uint
 *                          postulat, lingua nostra i32 habet)
 *   pixelum f4         ->  : SV_Target
 *   m4 * f4            ->  mul(a, b)
 *
 * LINEAE: ante quamque functionem '#line N "via"' scribitur et
 * sententiae lineas fontis servant (lineae vacuae aut '#line N'
 * interponuntur), ut error compilatoris machinae in fontem nostrum
 * monstret. Sententia per plures lineas scripta in UNAM contrahitur.
 */

#ifndef UMBRATOR_HLSL_H
#define UMBRATOR_HLSL_H

#include "latina.h"
#include "chorda.h"
#include "piscina.h"
#include "umbrator_iudex.h"

/* mensura 0 = recusatum: iudicium NIHIL aut non sanum, aut memoria
 * deficit. Textus octeto nullo NON terminatur. */
chorda
umbrator_hlsl_scribere (
                      Piscina* piscina,
    constans UmbratorIudicium* iudicium);

#endif /* UMBRATOR_HLSL_H */
