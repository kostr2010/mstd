#!/bin/bash

set -euo pipefail

readonly MODULE="${1?}"
readonly OUT_DIR="${2?}"

readonly IMPL_MACRO="${MODULE^^}_IMPL"
readonly INCLUDE_PATH="include/${MODULE}.h"

gen_canary_test() {
    declare -r -l OUT_FILE="${OUT_DIR}/canaries/${MODULE}.canary.c"
    mkdir -p "$(dirname "${OUT_FILE}")"

cat > "${OUT_FILE}" << EOF
#include <stdlib.h>

#ifdef CANARY_0
#include "${INCLUDE_PATH}"
#endif // CANARY_0

#ifdef CANARY_1
#include "${INCLUDE_PATH}"
#include "${INCLUDE_PATH}"
#endif // CANARY_1

#ifdef CANARY_2
#define ${IMPL_MACRO}
#include "${INCLUDE_PATH}"
#undef ${IMPL_MACRO}
#endif // CANARY_2

#ifdef CANARY_3
#include "${INCLUDE_PATH}"
#define ${IMPL_MACRO}
#include "${INCLUDE_PATH}"
#undef ${IMPL_MACRO}
#endif // CANARY_3

int
main (void)
{
    return EXIT_SUCCESS;
}

EOF
}

gen_canary_test
