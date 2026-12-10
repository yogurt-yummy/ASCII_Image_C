#!/usr/bin/env bash
# Installer for ASCII Image: installs only what is missing, then builds the program.
# Usage: ./installer.sh [-y] [--check] [--help]

set -u

cd "$(dirname "$0")" || exit 1

ASSUME_YES=0
CHECK_ONLY=0
for arg in "$@"; do
    case "$arg" in
        -y|--yes) ASSUME_YES=1 ;;
        --check)  CHECK_ONLY=1 ;;
        -h|--help)
            echo "Usage: ./installer.sh [options]"
            echo "  -y, --yes   install without asking"
            echo "  --check     only show what is missing"
            echo "  -h, --help  show this help"
            exit 0 ;;
        *) echo "Unknown option: $arg (try --help)"; exit 2 ;;
    esac
done

# ---------- UI ----------
if [ -t 1 ] && [ -z "${NO_COLOR:-}" ] && [ "${TERM:-dumb}" != "dumb" ]; then
    B=$'\033[1m'; D=$'\033[2m'; R=$'\033[31m'; G=$'\033[32m'
    Y=$'\033[33m'; C=$'\033[36m'; N=$'\033[0m'
else
    B=""; D=""; R=""; G=""; Y=""; C=""; N=""
fi

case "${LC_ALL:-${LC_CTYPE:-${LANG:-}}}" in
    *UTF-8*|*utf8*|*UTF8*|*utf-8*) OK="✔"; NO="✘"; DOT="•" ;;
    *) OK="+"; NO="x"; DOT="-" ;;
esac

banner() {
    printf '%s%s' "$C" "$B"
    cat <<'ART'

     _    ____   ____ ___ ___
    / \  / ___| / ___|_ _|_ _|
   / _ \ \___ \| |    | | | |
  / ___ \ ___) | |___ | | | |
 /_/   \_\____/ \____|___|___|   image installer
ART
    printf '%s %s .:-=+*#%%& .:-=+*#%%& .:-=+*#%%&%s\n' "$N" "$D" "$N"
}

step() { printf '\n%s[%s/3]%s %s%s%s\n' "$C" "$1" "$N" "$B" "$2" "$N"; }
good() { printf '  %s%s%s %s\n' "$G" "$OK" "$N" "$1"; }
bad()  { printf '  %s%s%s %s\n' "$R" "$NO" "$N" "$1"; }
note() { printf '  %s%s%s %s\n' "$Y" "$DOT" "$N" "$1"; }

TMP="$(mktemp -d)" || exit 1
LOG="$TMP/log.txt"
: > "$LOG"
SPIN_PID=""
cleanup() {
    [ -n "$SPIN_PID" ] && kill "$SPIN_PID" 2>/dev/null
    [ -t 1 ] && printf '\033[?25h'
    rm -rf "$TMP"
}
trap cleanup EXIT
trap 'echo; echo "Cancelled."; exit 130' INT TERM

# run "message" command...  : shows a spinner, keeps output in the log
run() {
    local msg="$1" status i=0 frames='|/-\'
    shift
    if [ -t 1 ]; then
        printf '\033[?25l'
        "$@" >>"$LOG" 2>&1 </dev/null &
        SPIN_PID=$!
        while kill -0 "$SPIN_PID" 2>/dev/null; do
            printf '\r  %s%s%s %s ' "$C" "${frames:$((i % 4)):1}" "$N" "$msg"
            i=$((i + 1))
            sleep 0.1
        done
        wait "$SPIN_PID"; status=$?
        SPIN_PID=""
        printf '\r\033[K\033[?25h'
    else
        note "$msg"
        "$@" >>"$LOG" 2>&1 </dev/null
        status=$?
    fi
    if [ "$status" -eq 0 ]; then good "$msg"; else bad "$msg"; fi
    return "$status"
}

die() {
    printf '\n%s%sError:%s %s\n' "$R" "$B" "$N" "$1"
    if [ -s "$LOG" ]; then
        printf '%sLast lines of output:%s\n' "$D" "$N"
        tail -n 15 "$LOG" | sed 's/^/    /'
    fi
    exit 1
}

# ---------- Checks (we test by compiling, so it works on any distro) ----------
find_compiler() {
    local c
    for c in gcc cc clang; do
        if command -v "$c" >/dev/null 2>&1 && "$c" --version >/dev/null 2>&1; then
            CC_BIN="$c"
            return 0
        fi
    done
    CC_BIN=""
    return 1
}

has_headers() {
    [ -n "$CC_BIN" ] || return 1
    printf '#include <stdio.h>\n#include <math.h>\n#include <dirent.h>\nint main(void){return 0;}\n' > "$TMP/h.c"
    "$CC_BIN" "$TMP/h.c" -o "$TMP/h" -lm >/dev/null 2>&1
}

# Finds the linker flags that work for ncurses on this machine
has_ncurses() {
    [ -n "$CC_BIN" ] || return 1
    printf '#include <ncurses.h>\nint main(void){initscr();keypad(stdscr,TRUE);endwin();return 0;}\n' > "$TMP/n.c"
    local flags cflags=""
    if command -v pkg-config >/dev/null 2>&1; then
        cflags="$(pkg-config --cflags ncurses 2>/dev/null)"
    fi
    for flags in "-lncurses" "-lncurses -ltinfo" "-lncursesw"; do
        # shellcheck disable=SC2086
        if "$CC_BIN" $cflags "$TMP/n.c" -o "$TMP/n" $flags >/dev/null 2>&1; then
            NC_CFLAGS="$cflags"
            NC_LIBS="$flags"
            return 0
        fi
    done
    return 1
}

check_all() {
    MISSING=0
    if find_compiler; then good "C compiler ($CC_BIN)"; else bad "C compiler"; MISSING=1; fi
    if has_headers; then good "C standard headers"; else bad "C standard headers"; MISSING=1; fi
    if has_ncurses; then good "ncurses library"; else bad "ncurses library"; MISSING=1; fi
}

# ---------- Package manager ----------
detect_manager() {
    local m
    if [ "$(uname -s)" = "Darwin" ]; then PM="mac"; return; fi
    for m in apt-get dnf yum pacman zypper apk; do
        if command -v "$m" >/dev/null 2>&1; then PM="$m"; return; fi
    done
    PM=""
}

install_missing() {
    local need_cc=0 need_nc=0 pkgs=""
    { [ -n "$CC_BIN" ] && has_headers; } || need_cc=1
    # without a compiler we cannot test ncurses, so ask for it too
    has_ncurses || need_nc=1

    detect_manager
    case "$PM" in
        apt-get) [ $need_cc = 1 ] && pkgs="gcc libc6-dev"; [ $need_nc = 1 ] && pkgs="$pkgs libncurses-dev" ;;
        dnf|yum) [ $need_cc = 1 ] && pkgs="gcc glibc-devel"; [ $need_nc = 1 ] && pkgs="$pkgs ncurses-devel" ;;
        pacman)  [ $need_cc = 1 ] && pkgs="gcc glibc"; [ $need_nc = 1 ] && pkgs="$pkgs ncurses" ;;
        zypper)  [ $need_cc = 1 ] && pkgs="gcc glibc-devel"; [ $need_nc = 1 ] && pkgs="$pkgs ncurses-devel" ;;
        apk)     [ $need_cc = 1 ] && pkgs="gcc musl-dev"; [ $need_nc = 1 ] && pkgs="$pkgs ncurses-dev" ;;
        mac)
            # Apple's Command Line Tools include the compiler, headers and ncurses
            note "Opening Apple's Command Line Tools installer"
            xcode-select --install 2>/dev/null
            echo "  Finish the install in the popup window, then run ./installer.sh again."
            echo "  No popup? Your tools may be broken. Reinstall them from developer.apple.com."
            exit 1 ;;
        *) die "No supported package manager found. Please install a C compiler and ncurses development files yourself." ;;
    esac
    pkgs="${pkgs# }"

    local SUDO=""
    if [ "$(id -u)" -ne 0 ]; then
        command -v sudo >/dev/null 2>&1 || die "Root access is needed. Run this as root: ./installer.sh"
        SUDO="sudo"
    fi

    note "Will install with $PM: $B$pkgs$N"
    if [ $ASSUME_YES -eq 0 ]; then
        [ -t 0 ] || die "Cannot ask for confirmation here. Run: ./installer.sh -y"
        local answer
        printf '  Continue? [Y/n] '
        read -r answer || answer="n"
        case "$answer" in ""|y|Y|yes|YES) ;; *) echo "  Nothing was installed."; exit 0 ;; esac
    fi

    # ask for the password now, so the spinner does not hide the prompt
    if [ -n "$SUDO" ]; then sudo -v || die "Could not get sudo access."; fi

    # shellcheck disable=SC2086
    case "$PM" in
        apt-get)
            run "Updating package list" $SUDO apt-get update || note "Update had problems, trying the install anyway"
            run "Installing packages" $SUDO env DEBIAN_FRONTEND=noninteractive apt-get install -y $pkgs ;;
        dnf|yum) run "Installing packages" $SUDO "$PM" install -y $pkgs ;;
        pacman)  run "Installing packages" $SUDO pacman -S --needed --noconfirm $pkgs ;;
        zypper)  run "Installing packages" $SUDO zypper --non-interactive install $pkgs ;;
        apk)     run "Installing packages" $SUDO apk add $pkgs ;;
    esac || {
        [ "$PM" = "pacman" ] && note "Try updating your system first: sudo pacman -Syu"
        die "Package installation failed."
    }
}

# ---------- Main ----------
CC_BIN=""; NC_CFLAGS=""; NC_LIBS=""
banner

step 1 "Checking your computer"
check_all

if [ $CHECK_ONLY -eq 1 ]; then
    echo
    if [ $MISSING -eq 0 ]; then echo "Everything needed is installed."; else echo "Some things are missing."; fi
    exit $MISSING
fi

step 2 "Installing what is missing"
if [ $MISSING -eq 0 ]; then
    good "Nothing to install, you already have everything"
else
    install_missing
    echo
    check_all
    [ $MISSING -eq 0 ] || die "Something is still missing after installing."
fi

step 3 "Building ASCII Image"
[ -f ASCII_Image.c ] && [ -f stb_image.h ] || die "Keep installer.sh in the same folder as ASCII_Image.c and stb_image.h."
# build to a temp file first, so a failed build never breaks an existing program
# shellcheck disable=SC2086
run "Compiling ASCII_Image.c" "$CC_BIN" $NC_CFLAGS ASCII_Image.c -o "$TMP/app" $NC_LIBS -lm || die "Build failed."
mv -f "$TMP/app" ASCII_Image || die "Could not save the program. Is this folder writable?"
chmod +x ASCII_Image
[ -d Images ] || { mkdir Images && note "Created an Images folder, put your pictures in it"; }

printf '\n%s%s%s All set!%s Start the program with:\n\n' "$G" "$B" "$OK" "$N"
printf '      %scd "%s" && ./ASCII_Image%s\n\n' "$B" "$PWD" "$N"
