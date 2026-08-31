#!/usr/bin/env bash
#
# Download a day's puzzle input and scaffold its solution file.
#
#   ./fetch.sh --login    store your session cookie in the macOS Keychain (once)
#   ./fetch.sh 3          -> inputs/03.txt, days/03.cpp
#   ./fetch.sh 3 2016     -> same, for a different year
#   ./fetch.sh all        -> fetch and scaffold all 25 days
#
# The session cookie is read from the Keychain, so it never sits in plaintext in
# a dotfile or a shell profile. An AOC_SESSION environment variable, if set,
# takes precedence -- handy for a one-off with a different account.
#
# Existing files are never overwritten.

set -euo pipefail

cd "$(dirname "$0")"

KEYCHAIN_SERVICE="aoc-session"
USER_AGENT="aoc-fetch by nthomas@figma.com"

read_session() {
    if [[ -n ${AOC_SESSION:-} ]]; then
        printf '%s' "$AOC_SESSION"
        return 0
    fi
    security find-generic-password -s "$KEYCHAIN_SERVICE" -a "$USER" -w 2>/dev/null
}

# Returns the HTTP status for a known-good input URL, as a cheap credential check.
check_session() {
    curl --silent --output /dev/null --write-out '%{http_code}' \
        --cookie "session=$1" --user-agent "$USER_AGENT" \
        "https://adventofcode.com/2015/day/1/input"
}

do_login() {
    echo "Open https://adventofcode.com while logged in, then:"
    echo "  dev tools -> Application -> Cookies -> copy the value of 'session'"
    echo
    # Echoed rather than hidden, so a truncated or mangled paste is obvious.
    read -r -p "paste session cookie: " cookie

    # Tolerate a paste of the whole "session=..." pair, or stray whitespace.
    cookie=${cookie#session=}
    cookie=$(printf '%s' "$cookie" | tr -d '[:space:]')

    if [[ -z $cookie ]]; then
        echo "login: nothing pasted" >&2
        exit 1
    fi
    echo "read ${#cookie} characters"

    echo -n "verifying... "
    status=$(check_session "$cookie")
    if [[ $status != "200" ]]; then
        echo "rejected (HTTP $status)"
        echo "That cookie didn't work. It may have expired -- log in again and recopy." >&2
        exit 1
    fi
    echo "ok"

    security add-generic-password -U -s "$KEYCHAIN_SERVICE" -a "$USER" -w "$cookie"
    echo "stored in Keychain as '$KEYCHAIN_SERVICE'. You won't need to do this again."
    echo "(Cookies last about a month; rerun --login when downloads start failing.)"
}

if [[ ${1:-} == "--login" ]]; then
    do_login
    exit 0
fi

target=${1:-}
year=${2:-2015}

if [[ -z $target ]]; then
    echo "usage: ./fetch.sh <day 1-25> [year]" >&2
    echo "       ./fetch.sh all [year]" >&2
    echo "       ./fetch.sh --login" >&2
    exit 1
fi

if [[ $target != "all" && ! $target =~ ^[0-9]+$ ]]; then
    echo "fetch: expected a day between 1 and 25, or 'all'" >&2
    exit 1
fi

session=$(read_session || true)
if [[ -z $session ]]; then
    echo "fetch: no session cookie found -- run ./fetch.sh --login first" >&2
    exit 1
fi

mkdir -p inputs days

fetch_day() {
    local day=$1
    local padded
    local input
    local solution

    padded=$(printf '%02d' "$day")
    input="inputs/${padded}.txt"

    if [[ -s $input ]]; then
        echo "have    $input"
    else
        if ! curl --silent --show-error --fail --compressed \
            --cookie "session=${session}" \
            --user-agent "$USER_AGENT" \
            --output "$input" \
            "https://adventofcode.com/${year}/day/${day}/input"; then
            rm -f "$input"
            echo "fetch: download failed for day $day" >&2
            echo "       the puzzle may not be unlocked, or the cookie may have expired" >&2
            exit 1
        fi
        echo "fetched $input ($(wc -l <"$input" | tr -d ' ') lines)"
    fi

    solution="days/${padded}.cpp"
    if [[ -e $solution ]]; then
        echo "have    $solution"
    else
        cp template.cpp "$solution"
        echo "created $solution"
    fi
}

if [[ $target == "all" ]]; then
    for day in {1..25}; do
        fetch_day "$day"
    done
    echo
    echo "run with: make all"
else
    # 10# forces base 10 so a leading zero isn't read as octal.
    day=$((10#$target))
    if ((day < 1 || day > 25)); then
        echo "fetch: day must be between 1 and 25, got $day" >&2
        exit 1
    fi
    fetch_day "$day"
    echo
    printf 'run with: make %02d\n' "$day"
fi
