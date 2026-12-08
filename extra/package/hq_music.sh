#!/bin/bash

set -xeu -o pipefail

sound_dir="$RELEASE_DIR/data/sound/music"

rm -rf "$sound_dir"
mkdir -p "$sound_dir"
cd "$sound_dir"
url="$("$EXTRA_DIR"/package/release_url.sh "$HQ_MUSIC_REPO" 'fallout_music_hq(_v[0-9.]+)?\.zip')"
wget -nv "$url"
# -j: up to v8.1 the tracks sit at the zip's root, since v9 under data/sound/music/.
unzip -j fallout_music_hq*.zip
rm -f fallout_music_hq*.zip
