#!/bin/bash

set -xeu -o pipefail

mpack_file="modderspack_$MPACK_VERSION.7z"
mpack_url="https://sourceforge.net/projects/sfall/files/Modders%20pack/$mpack_file/download"
sfall_headers_dir="scripts_src/sfall"

# Download once, through a temporary name, so an interrupted download is never taken for a complete one.
function fetch() {
    local url="$1"
    local path="$2"
    if [[ ! -f "$path" ]]; then
        mkdir -p "$(dirname "$path")"
        wget -nv -O "$path.part" "$url"
        mv "$path.part" "$path"
    fi
}

fetch "$SSLC_URL" "$COMPILE"
# shellcheck disable=2154  # from env.sh
fetch "$DAT3_URL" "$DAT3"
chmod +x "$COMPILE" "$DAT3"
fetch "$mpack_url" "$MPACK_7Z"

# sfall headers
rm -rf "$sfall_headers_dir" "scripting_docs/headers"
7zr x "$MPACK_7Z" "scripting_docs/headers"
mv "scripting_docs/headers" "$sfall_headers_dir"
