# syntax=docker/dockerfile:1.7
#
# Commit image for Celestia: the org C/C++ base + Celestia's apt build dependencies, then
# mayhem/build.sh (sanitized libcelestia + libFuzzer harnesses, and the normal-flag unit tests)
# and mayhem/test.sh (the upstream doctest suites).
FROM ghcr.io/savantenvs/base:20261023

ARG COMMIT
ARG REPO_URL
ARG SOURCE_DATE_EPOCH
ARG SANITIZER_FLAGS
ARG COVERAGE_FLAGS=
ARG MAYHEM_JOBS=

# Celestia's CMake requires these (CMakeLists.txt find_package calls); OpenGL/epoxy headers are
# needed to compile libcelestia even though no harness creates a GL context.
USER root
RUN [ -n "$SOURCE_DATE_EPOCH" ] && repro-sources-list.sh || true ; \
    apt-get update && apt-get install -yq --no-install-recommends \
        cmake ninja-build pkg-config gperf \
        libboost-dev libeigen3-dev libfmt-dev libfreetype-dev libepoxy-dev \
        libgl-dev libglu1-mesa-dev libjpeg-dev libpng-dev libicu-dev \
 && rm -rf /var/lib/apt/lists/*

USER mayhem
WORKDIR /mayhem
COPY --chown=2000:2000 . /mayhem

RUN if [ -x /opt/mayhem/ccache/prefill ]; then /opt/mayhem/ccache/prefill bash mayhem/build.sh; \
    else bash mayhem/build.sh; fi

RUN if [ -f mayhem/test.sh ]; then bash mayhem/test.sh; else echo "no mayhem/test.sh — repo ships no functional tests"; fi

LABEL org.opencontainers.image.source="${REPO_URL}" \
      org.opencontainers.image.revision="${COMMIT}" \
      rlenv.tier="commit" \
      rlenv.source_date_epoch="${SOURCE_DATE_EPOCH}" \
      rlenv.user="mayhem"

USER mayhem
WORKDIR /mayhem
