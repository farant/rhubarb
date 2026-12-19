#!/bin/bash
# tools/windows/moderamen_struere.sh - instrumentum moderaminum sub
# MSVC aedificat (soror tools/moderamen_struere.sh; fructus
# bin/moderamen.exe). Gradus omnes: instrumentum_struere.sh.
#
# Usus: ./tools/windows/moderamen_struere.sh
# Exit: 0 aedificatum | 2 apparatus, compilatio aut nexus fractus
exec "$(dirname "${BASH_SOURCE[0]}")/instrumentum_struere.sh" moderamen
