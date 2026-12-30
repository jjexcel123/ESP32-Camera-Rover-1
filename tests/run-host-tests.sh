#!/bin/sh
set -eu

ROOT=$(CDPATH= cd -- "$(dirname -- "$0")/.." && pwd)
BUILD_DIR=$(mktemp -d "${TMPDIR:-/tmp}/rover-tests.XXXXXX")
trap 'rm -f "$BUILD_DIR/control-math" "$BUILD_DIR/pin-validation" "$BUILD_DIR/settings-validation" "$BUILD_DIR/settings-persistence"; rmdir "$BUILD_DIR"' EXIT

g++ -std=c++17 -Wall -Wextra -Werror -I"$ROOT/include" \
  "$ROOT/tests/control_math_test.cpp" -o "$BUILD_DIR/control-math"
"$BUILD_DIR/control-math"

g++ -std=c++17 -Wall -Wextra -Werror -I"$ROOT/include" \
  "$ROOT/tests/pin_validation_test.cpp" -o "$BUILD_DIR/pin-validation"
"$BUILD_DIR/pin-validation"

g++ -std=c++17 -Wall -Wextra -Werror -I"$ROOT/tests/stubs" \
  -I"$ROOT/include" -I"$ROOT/src" \
  "$ROOT/tests/settings_validation_test.cpp" -o "$BUILD_DIR/settings-validation"
"$BUILD_DIR/settings-validation"

g++ -std=c++17 -Wall -Wextra -Werror -I"$ROOT/tests/stubs" \
  -I"$ROOT/include" -I"$ROOT/src" \
  "$ROOT/tests/settings_persistence_test.cpp" "$ROOT/src/SettingsStore.cpp" \
  -o "$BUILD_DIR/settings-persistence"
"$BUILD_DIR/settings-persistence"

python3 - "$ROOT/partitions.csv" <<'PY'
import csv
import sys

with open(sys.argv[1], newline="", encoding="utf-8") as table:
    rows = [row for row in csv.reader(table)
            if row and not row[0].lstrip().startswith("#")]

assert [row[0] for row in rows] == ["nvs", "otadata", "app0", "app1", "littlefs"]
assert int(rows[2][4], 0) == int(rows[3][4], 0) == 0x600000
assert int(rows[-1][3], 0) + int(rows[-1][4], 0) == 0x1000000
PY

echo "Drive math, pin validation, settings validation/persistence/JSON, and OTA partition checks passed."
