#!/bin/sh
set -eu
if [ "$#" -ne 3 ]; then
    echo "Usage: $0 BUILD_DIR GAME_DIR SAVE_DIR" >&2
    exit 2
fi
umask 077
exec "$1/poolrad" --game "$2" --save "$3"
