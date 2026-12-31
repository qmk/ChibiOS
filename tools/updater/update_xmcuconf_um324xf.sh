#!/bin/bash
# Run from tools/updater as required by conf.fmpp.
set -e
if [ "$#" -eq 2 ] && [ "$1" = rootpath ]; then
  find "$2" -name xmcuconf.h -print0 | while IFS= read -r -d '' file; do
    bash "$0" "$file"
  done
elif [ "$#" -eq 1 ]; then
  [ -r "$1" ] || exit 1
  grep -q '__UM324XF_XMCUCONF__' "$1" || exit 0
  echo "Processing: $1"
  awk '$1 == "#define" && NF >= 3 {
    name = $2
    sub(/^[[:space:]]*#define[[:space:]]+[^[:space:]]+[[:space:]]+/, "")
    print name "=" $0
  }' "$1" > values.txt
  fmpp -q -C conf.fmpp -S ../ftl/processors/conf/xmcuconf_um324xf
  cp xmcuconf.h "$1"
  rm xmcuconf.h values.txt
else
  echo "Usage: $0 <configuration file> | rootpath <root path>" >&2
  exit 2
fi
