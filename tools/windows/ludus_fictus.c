/* ludus_fictus.c - fenestra ficta portae natalis ordinis
 * (tools/ordo_fumus.sh, grex F)
 *
 *   ludus_fictus CLASSIS SECUNDAE [occulta]
 *
 * Extra omnem scrinium stat et focum numquam capit: hominem ad machinam
 * sedentem non turbat, sed systemati VISIBILIS est (nisi 'occulta'). */
#include <windows.h>
#include <stdlib.h>
#include "latina.h"

#pragma comment(lib, "user32")

s32
principale (
      integer   argc,
    character** argv)
{
    WNDCLASSA classis = {0};
         HWND fenestra;
        DWORD finis;
          MSG nuntius;

    si (argc < III)
    {
        redde II;
    }
    classis.lpfnWndProc    = DefWindowProcA;
    classis.hInstance      = GetModuleHandleA(NIHIL);
    classis.lpszClassName  = argv[I];
    si (!RegisterClassA(&classis))
    {
        redde II;
    }
    fenestra = CreateWindowExA(WS_EX_NOACTIVATE | WS_EX_TOOLWINDOW,
        argv[I], "ludus fictus", WS_POPUP, -20000, -20000, C, C, NIHIL,
        NIHIL, classis.hInstance, NIHIL);
    si (fenestra == NIHIL)
    {
        redde II;
    }
    si (argc == III)
    {
        (vacuum)ShowWindow(fenestra, SW_SHOWNOACTIVATE);
    }
    finis = GetTickCount() + (DWORD)atoi(argv[II]) * M;
    dum (GetTickCount() < finis)
    {
        dum (PeekMessageA(&nuntius, NIHIL, 0, 0, PM_REMOVE))
        {
            (vacuum)DispatchMessageA(&nuntius);
        }
        Sleep(L);
    }
    redde ZEPHYRUM;
}
