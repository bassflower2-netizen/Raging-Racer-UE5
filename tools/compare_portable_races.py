#!/usr/bin/env python3
"""Compare matched portable armed races from --mixed or complete default runs."""
from __future__ import annotations

import argparse
import re
import sys
from dataclasses import dataclass
from decimal import Decimal, InvalidOperation
from pathlib import Path


RESULT = re.compile(r"Mixed (P\d{2}) car=(\d+) rank=(\d+) laps=(\d+) time=(\S+) blocks=(\d+) pass ticks=(\d+) pos=\S+")
LOADOUT = re.compile(r"Loadout (V\d{2}) (D\d{2}) .*? world=(P\d{2}) seed=(-?\d+) rank=(\d+) time=(\S+) .*?")
COMPLETE = re.compile(r"PASS: (\d+) selected mixed races, seed (-?\d+), (\d+) assertions \(diagnostic only\)")
FULL_COMPLETE = re.compile(r"PASS: (\d+) portable C\+\+ assertions; not an Unreal build")
VALID_PLANETS = {f"P{i:02}" for i in range(1, 13)}
VALID_VEHICLES = {f"V{i:02}" for i in range(1, 13)}
VALID_DRIVERS = {f"D{i:02}" for i in range(1, 13)}


@dataclass(frozen=True)
class Car:
    rank: int
    time: Decimal
    blocks: int
    pass_ticks: int
    vehicle: str
    driver: str


@dataclass(frozen=True)
class Run:
    seed: int
    worlds: dict[str, dict[int, Car]]


@dataclass(frozen=True)
class Delta:
    world: str
    old_seconds: Decimal
    new_seconds: Decimal
    old_blocks: int
    new_blocks: int
    old_pass_ticks: int
    new_pass_ticks: int

    @property
    def seconds(self) -> Decimal:
        return self.new_seconds - self.old_seconds

    @property
    def blocks(self) -> int:
        return self.new_blocks - self.old_blocks


def number(value: str) -> Decimal:
    try:
        result = Decimal(value)
    except InvalidOperation as exc:
        raise ValueError(f"Invalid decimal: {value}") from exc
    if not result.is_finite() or result < 0:
        raise ValueError(f"Invalid nonnegative decimal: {value}")
    return result


def parse_run(text: str) -> Run:
    lines = [line.strip() for line in text.splitlines() if line.strip()]
    complete = COMPLETE.fullmatch(lines[-1]) if lines else None
    if complete is None:
        raise ValueError("Missing final PASS marker from a completed --mixed run")
    count, seed, assertions = map(int, complete.groups())
    if not 1 <= count <= 12 or not -(2**31) <= seed < 2**31 or assertions <= 0:
        raise ValueError("Invalid run metadata")
    worlds: dict[str, dict[int, Car]] = {}
    pending = None
    for line in lines[:-1]:
        if line.startswith("Mixed P"):
            if pending is not None:
                raise ValueError("Missing loadout for preceding car")
            match = RESULT.fullmatch(line)
            if match is None:
                raise ValueError(f"Malformed result: {line}")
            world, car, rank, laps, elapsed, blocks, ticks = match.groups()
            car, rank, laps, blocks, ticks = map(int, (car, rank, laps, blocks, ticks))
            elapsed = number(elapsed)
            if world not in VALID_PLANETS or not 1 <= car <= 4 or not 1 <= rank <= 4 or laps != 3 or elapsed <= 0:
                raise ValueError(f"Invalid finished car: {line}")
            pending = (world, car, rank, elapsed, blocks, ticks)
        elif line.startswith("Loadout "):
            match = LOADOUT.fullmatch(line)
            if match is None or pending is None:
                raise ValueError(f"Unexpected or malformed loadout: {line}")
            vehicle, driver, world, load_seed, rank, elapsed = match.groups()
            p_world, car, p_rank, p_elapsed, blocks, ticks = pending
            if (world, int(load_seed), int(rank), number(elapsed)) != (p_world, seed, p_rank, p_elapsed):
                raise ValueError("Result and loadout metadata do not agree")
            if vehicle not in VALID_VEHICLES or driver not in VALID_DRIVERS:
                raise ValueError("Unknown participant identity")
            grid = worlds.setdefault(world, {})
            if car in grid:
                raise ValueError(f"Duplicate car {world}/{car}")
            grid[car] = Car(p_rank, p_elapsed, blocks, ticks, vehicle, driver)
            pending = None
        elif line.startswith("PASS:"):
            raise ValueError("Multiple run summaries; compare one --mixed invocation per file")
    if pending is not None or len(worlds) != count:
        raise ValueError("Incomplete result set or mismatched race count")
    for world, grid in worlds.items():
        if set(grid) != {1, 2, 3, 4} or {car.rank for car in grid.values()} != {1, 2, 3, 4}:
            raise ValueError(f"{world}: expected four unique finishers and ranks")
    return Run(seed, worlds)


def parse_full_armed_run(text: str) -> Run:
    """Extract the armed 12-world matrix, never mix it with the unarmed grid."""
    lines = [line.strip() for line in text.splitlines() if line.strip()]
    complete = FULL_COMPLETE.fullmatch(lines[-1]) if lines else None
    if complete is None or int(complete.group(1)) <= 0:
        raise ValueError("Missing final PASS marker from a complete default portable suite")
    pairs: list[str] = []
    seeds: set[int] = set()
    unarmed: dict[str, dict[int, int]] = {}
    pending: str | None = None

    def finish_unarmed() -> None:
        nonlocal pending
        if pending is None:
            return
        match = RESULT.fullmatch(pending)
        if match is None:
            raise ValueError(f"Malformed result: {pending}")
        world, car, rank, laps, elapsed, _, _ = match.groups()
        car, rank, laps = map(int, (car, rank, laps))
        if world not in VALID_PLANETS or not 1 <= car <= 4 or not 1 <= rank <= 4 or laps != 3 or number(elapsed) <= 0:
            raise ValueError(f"Invalid unarmed finisher: {pending}")
        grid = unarmed.setdefault(world, {})
        if car in grid:
            raise ValueError(f"Duplicate unpaired/unarmed car {world}/{car}")
        grid[car] = rank
        pending = None

    for line in lines[:-1]:
        if line.startswith("Mixed P"):
            finish_unarmed()
            if RESULT.fullmatch(line) is None:
                raise ValueError(f"Malformed result: {line}")
            pending = line
        elif line.startswith("Loadout "):
            match = LOADOUT.fullmatch(line)
            if match is None or pending is None:
                raise ValueError(f"Unexpected or malformed loadout: {line}")
            seeds.add(int(match.group(4)))
            pairs.extend((pending, line))
            pending = None
        elif line.startswith(("Mixed environment ", "Passing diagnostic ", "Lift diagnostic ")):
            # Optional diagnostic lines occur between a mixed result and
            # its armed loadout. They do not establish which grid it belongs to.
            continue
        else:
            finish_unarmed()
            if line.startswith("PASS:"):
                raise ValueError("Multiple run summaries; compare one default invocation per file")
    finish_unarmed()
    if set(unarmed) != VALID_PLANETS or any(set(grid) != {1, 2, 3, 4} or set(grid.values()) != {1, 2, 3, 4} for grid in unarmed.values()):
        raise ValueError("Expected one complete unarmed 12-world matrix in the default suite")
    if len(seeds) != 1:
        raise ValueError("Expected one seed across the armed matrix")
    if len(pairs) != 2 * 4 * len(VALID_PLANETS):
        raise ValueError("Expected 48 paired armed results in the default suite")
    seed = next(iter(seeds))
    # Reuse the strict paired-result validator after checking the actual full
    # run completion marker and the separate unarmed matrix.
    pairs.append(f"PASS: 12 selected mixed races, seed {seed}, {complete.group(1)} assertions (diagnostic only)")
    run = parse_run("\n".join(pairs))
    if set(run.worlds) != VALID_PLANETS:
        raise ValueError("Expected exactly the canonical armed 12-world matrix")
    return run


def compare(old: Run, new: Run) -> list[Delta]:
    if old.seed != new.seed or old.worlds.keys() != new.worlds.keys():
        raise ValueError("Seed or world selection differs; comparison is invalid")
    rows = []
    for world in sorted(old.worlds):
        a, b = old.worlds[world], new.worlds[world]
        if any((a[i].vehicle, a[i].driver) != (b[i].vehicle, b[i].driver) for i in a):
            raise ValueError(f"{world}: grid loadouts differ")
        rows.append(Delta(world, sum(c.time for c in a.values()), sum(c.time for c in b.values()),
                          sum(c.blocks for c in a.values()), sum(c.blocks for c in b.values()),
                          sum(c.pass_ticks for c in a.values()), sum(c.pass_ticks for c in b.values())))
    return rows


def total(rows: list[Delta]) -> Delta:
    return Delta("TOTAL", sum(r.old_seconds for r in rows), sum(r.new_seconds for r in rows),
                 sum(r.old_blocks for r in rows), sum(r.new_blocks for r in rows),
                 sum(r.old_pass_ticks for r in rows), sum(r.new_pass_ticks for r in rows))


def regressions(rows: list[Delta], max_blocks: int | None, max_seconds: Decimal | None) -> list[str]:
    result = []
    for row in rows:
        if max_blocks is not None and row.blocks > max_blocks:
            result.append(f"{row.world}: blocks +{row.blocks} exceed +{max_blocks}")
        if max_seconds is not None and row.seconds > max_seconds:
            result.append(f"{row.world}: summed seconds +{row.seconds} exceed +{max_seconds}")
    return result


def main(argv: list[str] | None = None) -> int:
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("baseline", type=Path)
    parser.add_argument("candidate", type=Path)
    parser.add_argument("--from-full-suite", action="store_true", help="compare only the armed 12-world matrix in complete default logs")
    parser.add_argument("--max-block-increase", type=int, help="optional per-world regression gate")
    parser.add_argument("--max-seconds-increase", type=number, help="optional per-world summed time gate")
    args = parser.parse_args(argv)
    if args.max_block_increase is not None and args.max_block_increase < 0:
        parser.error("--max-block-increase must be nonnegative")
    try:
        read = parse_full_armed_run if args.from_full_suite else parse_run
        old, new = (read(p.read_text(encoding="utf-8-sig")) for p in (args.baseline, args.candidate))
        rows = compare(old, new)
    except (OSError, ValueError) as exc:
        print(f"Invalid comparison: {exc}", file=sys.stderr)
        return 1
    if args.from_full_suite:
        print("Complete default logs: armed mixed-world matrix only; unarmed and other test cases excluded from metrics.")
    print(f"Comparable portable runs: seed {old.seed}; {len(rows)} worlds; {4 * len(rows)} finishers per run")
    print(f"{'World':<7} {'Seconds old':>12} {'new':>12} {'delta':>12} {'Blocks old':>11} {'new':>8} {'delta':>8} {'Pass ticks old':>15} {'new':>8}")
    for r in [*rows, total(rows)]:
        print(f"{r.world:<7} {r.old_seconds:>12.3f} {r.new_seconds:>12.3f} {r.seconds:>+12.3f} {r.old_blocks:>11} {r.new_blocks:>8} {r.blocks:>+8} {r.old_pass_ticks:>15} {r.new_pass_ticks:>8}")
    print("Times are summed printed race-clock values; pass ticks are not completed overtakes. Not an Unreal build or native balance test.")
    failures = regressions(rows, args.max_block_increase, args.max_seconds_increase)
    if failures:
        print("Diagnostic regression limits exceeded: " + "; ".join(failures), file=sys.stderr)
        return 2
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
