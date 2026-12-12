#!/bin/bash
# tools/bearssl_amalgamare.sh - vendor/bearssl_amalgama.{c,h} GENERATA ex
# vendor/bearssl (actio fabricae 'bearssl_amalgama'; python declaratus ut
# instrumentum, ut entitates_html_generare.sh)
set -euo pipefail
cd "$(dirname "$0")/.."
# python: locus Homebrew in macOS (ut in aedificatio.stml declaratus);
# alibi python3 ex PATH (in Linux /usr/bin/python3, ibidem declaratus)
PYTHON=/opt/homebrew/bin/python3
[ -x "$PYTHON" ] || PYTHON=python3
exec "$PYTHON" -I tools/bearssl_amalgamare.py "$PWD"
