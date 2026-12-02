#!/usr/bin/env python3
"""Download Advent of Code puzzle input.

Usage:
    python get_input.py YEAR DAY

Saves to <repo>/<YEAR>/input/<DD>.txt
"""

import argparse
import datetime
import os
import sys
import urllib.error
import urllib.request
from pathlib import Path

ROOT = Path(__file__).resolve().parent

# AoC asks automated tools to identify themselves in the User-Agent.
USER_EMAIL = "stalefishies@gmail.com"
USER_AGENT = f"Personal AoC input downloader; contact: {USER_EMAIL}"

# Puzzles unlock at midnight US Eastern Standard Time (UTC-5, no DST in December).
UNLOCK_TZ = datetime.timezone(datetime.timedelta(hours=-5))


def token_path() -> Path:
    # Gitignored; see .gitignore in the repo root.
    return ROOT / ".session"


def load_session() -> str:
    path = token_path()
    try:
        token = path.read_text().strip()
    except FileNotFoundError:
        sys.exit(
            f"No session token found. Save the cookie to {path}\n"
            "(see README.md for how to get a session cookie)."
        )
    if not token:
        sys.exit(f"Session token file {path} is empty.")
    return token


def max_day(year: int) -> int:
    # From 2025 onwards Advent of Code has 12 puzzles instead of 25.
    return 12 if year >= 2025 else 25


def check_unlocked(year: int, day: int) -> None:
    unlock = datetime.datetime(year, 12, day, tzinfo=UNLOCK_TZ)
    now = datetime.datetime.now(datetime.timezone.utc)
    if now < unlock:
        wait = unlock - now
        sys.exit(f"{year} day {day} is not unlocked yet (unlocks in {wait}).")


def download(year: int, day: int, session: str) -> bytes:
    url = f"https://adventofcode.com/{year}/day/{day}/input"
    request = urllib.request.Request(
        url,
        headers={"Cookie": f"session={session}", "User-Agent": USER_AGENT},
    )
    try:
        with urllib.request.urlopen(request, timeout=30) as response:
            return response.read()
    except urllib.error.HTTPError as e:
        if e.code in (400, 500):
            # AoC answers an invalid/expired cookie with 400 or 500.
            sys.exit(f"HTTP {e.code}: session cookie is probably invalid or expired.")
        if e.code == 404:
            sys.exit(f"HTTP 404: {year} day {day} does not exist or is not unlocked.")
        sys.exit(f"HTTP {e.code} fetching {url}: {e.reason}")
    except urllib.error.URLError as e:
        sys.exit(f"Could not reach adventofcode.com: {e.reason}")


def main() -> None:
    parser = argparse.ArgumentParser(description="Download Advent of Code input.")
    parser.add_argument("year", type=int, help="puzzle year, e.g. 2026")
    parser.add_argument("day", type=int, help="puzzle day, e.g. 1")
    parser.add_argument("-f", "--force", action="store_true",
                        help="download again even if the file already exists")
    parser.add_argument("-q", "--quiet", action="store_true",
                        help="don't print anything except errors")
    args = parser.parse_args()

    if args.year < 2015:
        parser.error("Advent of Code started in 2015")
    if not 1 <= args.day <= max_day(args.year):
        parser.error(f"day must be between 1 and {max_day(args.year)} for {args.year}")

    out = ROOT / str(args.year) / "input" / f"{args.day:02}.txt"
    if out.exists() and not args.force:
        if not args.quiet:
            print(f"{out} already exists (use --force to download again).")
        return

    check_unlocked(args.year, args.day)
    data = download(args.year, args.day, load_session())

    # A logged-out request gets an HTML page instead of the input.
    if b"Puzzle inputs differ by user" in data or data.lstrip().startswith(b"<"):
        sys.exit("Got a login page instead of input: session cookie is invalid or expired.")

    out.parent.mkdir(parents=True, exist_ok=True)
    out.write_bytes(data)
    if not args.quiet:
        print(f"Saved {out} ({len(data)} bytes).")


if __name__ == "__main__":
    main()
