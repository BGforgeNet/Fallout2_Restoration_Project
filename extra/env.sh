#!/bin/bash

set -xeu -o pipefail

EXTRA_DIR="$(realpath extra)"
export EXTRA_DIR
export BIN_DIR="$EXTRA_DIR/bin"
RELEASE_DIR="$(realpath release)"
export RELEASE_DIR
export MODS_DIR="$RELEASE_DIR/mods"
export MPACK_VERSION=${MPACK_VERSION:-4.5.2}
export SFALL_VERSION=${SFALL_VERSION:-4.5.2}
# Release archives, fetched only when missing; CI caches this directory.
export DOWNLOADS_DIR="$EXTRA_DIR/downloads"
export MPACK_7Z="$DOWNLOADS_DIR/modderspack_$MPACK_VERSION.7z"
export SFALL_7Z="$DOWNLOADS_DIR/sfall_$SFALL_VERSION.7z"
export MOD_NAME=rpu
TRANS_DIR="$(realpath translations)"
export TRANS_DIR

export APPEARANCE_REPO="BGforgeNet/Fallout2_Hero_Appearance"
export CASSIDY_HEAD_REPO="BGforgeNet/Fallout2_Cassidy_Head"
export PARTY_ORDERS_REPO="BGforgeNet/Fallout2_Party_Orders"
export HQ_MUSIC_REPO="BGforgeNet/Fallout2-HQ-music"
export NPC_ARMOR_REPO="BGforgeNet/Fallout2_NPC_Armor"

SSLC_VERSION="2026-09-17-13-26-18"
export SSLC_URL="https://github.com/sfall-team/sslc/releases/download/${SSLC_VERSION}/sslc-linux"
# Versioned names, so a version bump never runs a stale download.
export COMPILE="$BIN_DIR/sslc-$SSLC_VERSION"

DAT3_VERSION="v0.11.5"
export DAT3_URL="https://github.com/BGforgeNet/dat3/releases/download/${DAT3_VERSION}/dat3"
export DAT3="$BIN_DIR/dat3-$DAT3_VERSION"
# zlib level for every .dat: 6 packs in under half the time of 9, for archives about 1% larger.
export DAT3_LEVEL=6

# Inno Setup 7.1.1, pinned by digest: the tag moves.
export INNO_IMAGE="docker.io/amake/innosetup@sha256:a95717f466f35d59fe5e0d0c0a0f15ad9eaa9d2500981a3bf5eda708a60bc71c"
