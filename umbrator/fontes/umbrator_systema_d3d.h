/* umbrator_systema_d3d.h - capita systematis compilatoris HLSL
 *
 * Probationi emissoris soli (probatio_umbrator_hlsl): in Windows
 * D3DCompile textum emissum vertit. ANTE latina.h includendum (capita
 * Windows verba nostra ut identificatores adhibent). Extra Windows
 * vacuum.
 */

#ifndef UMBRATOR_SYSTEMA_D3D_H
#define UMBRATOR_SYSTEMA_D3D_H

#ifdef _WIN32
#define COBJMACROS             /* vocationes C: ID3D10Blob_X(...) */
#include <windows.h>
#include <d3dcompiler.h>
#pragma comment(lib, "d3dcompiler")
#endif

#endif /* UMBRATOR_SYSTEMA_D3D_H */
