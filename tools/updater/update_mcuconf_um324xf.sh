#!/bin/bash
# Run from tools/updater as required by conf.fmpp.
set -euo pipefail
if [ "$#" -eq 2 ] && [ "$1" = rootpath ]; then
  find "$2" -name mcuconf.h -print0 | while IFS= read -r -d '' file; do
    bash "$0" "$file"
  done
elif [ "$#" -eq 1 ]; then
  [ -r "$1" ] || exit 1
  grep -q 'UM324xF_MCUCONF' "$1" || exit 0
  echo "Processing: $1"
  awk '{
    line = $0
    while (sub(/\\[[:space:]]*$/, "", line) && (getline nextline > 0)) {
      sep = (nextline ~ /^[[:space:]]/) && (line !~ /[[:space:]]$/) ? " " : ""
      sub(/^[[:space:]]+/, "", nextline)
      line = line sep nextline
    }
    $0 = line
  }
  $1 == "#define" && NF >= 3 {
    name = $2
    sub(/^[[:space:]]*#define[[:space:]]+[^[:space:]]+[[:space:]]+/, "")
    print name "=" $0
  }' "$1" > values.txt
  fmpp -q -C conf.fmpp -S ../ftl/processors/conf/mcuconf_um324xf
  cp mcuconf.h "$1"
  rm mcuconf.h values.txt
else
  echo "Usage: $0 <configuration file> | rootpath <root path>" >&2
  exit 2
fi
