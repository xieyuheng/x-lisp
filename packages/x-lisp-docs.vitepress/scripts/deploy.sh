#!/usr/bin/env bash

set -euo pipefail

cd "$(dirname "$0")/.."

scripts/build.sh && pnpm exec wrangler deploy
