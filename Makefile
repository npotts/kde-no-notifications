# Build kde-notifications.
#
#   make deps              install build dependencies for this distro (as root)
#   make                   configure + build into build/
#   make dist OUT=<name>   strip and copy the binary to dist/<name>
#   make ci OUT=<name>     deps + dist (what the GitHub workflow runs)

SHELL       := bash
.SHELLFLAGS := -euxo pipefail -c
.ONESHELL:

BUILD_DIR ?= build
OUT       ?= kde-notifications

.PHONY: all deps build dist ci clean

all: build

deps:
	. /etc/os-release
	case "$${ID}" in
	  ubuntu|debian)
	    export DEBIAN_FRONTEND=noninteractive
	    apt-get update
	    apt-get install -y --no-install-recommends \
	      build-essential cmake extra-cmake-modules pkg-config \
	      qt6-base-dev libkf6config-dev plasma-workspace-dev
	    ;;
	  rhel|almalinux|rocky|centos)
	    dnf install -y dnf-plugins-core epel-release
	    dnf config-manager --set-enabled crb
	    dnf install -y gcc-c++ cmake extra-cmake-modules \
	      qt6-qtbase-devel kf6-kconfig-devel kf6-kitemmodels-devel \
	      plasma-workspace-devel
	    ;;
	  fedora)
	    dnf install -y gcc-c++ cmake extra-cmake-modules \
	      qt6-qtbase-devel kf6-kconfig-devel kf6-kitemmodels-devel \
	      plasma-workspace-devel
	    ;;
	  *)
	    echo "unsupported distro: $${ID}" >&2
	    exit 1
	    ;;
	esac

build:
	cmake -S . -B $(BUILD_DIR) -DCMAKE_BUILD_TYPE=Release
	cmake --build $(BUILD_DIR) --parallel

dist: build
	mkdir -p dist
	cp $(BUILD_DIR)/kde-notifications dist/$(OUT)
	strip dist/$(OUT)

ci: deps
	$(MAKE) dist OUT=$(OUT)

clean:
	rm -rf $(BUILD_DIR) dist
