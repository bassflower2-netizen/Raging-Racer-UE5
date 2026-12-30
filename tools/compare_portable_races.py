#!/usr/bin/env python3
"""Compare two completed --mixed runs. This is diagnostic, not native UE validation."""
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
    parser.add_argument("--max-block-increase", type=int, help="optional per-world regression gate")
    parser.add_argument("--max-seconds-increase", type=number, help="optional per-world summed time gate")
    args = parser.parse_args(argv)
    if args.max_block_increase is not None and args.max_block_increase < 0:
        parser.error("--max-block-increase must be nonnegative")
    try:
        old, new = (parse_run(p.read_text(encoding="utf-8-sig")) for p in (args.baseline, args.candidate))
        rows = compare(old, new)
    except (OSError, ValueError) as exc:
        print(f"Invalid comparison: {exc}", file=sys.stderr)
        return 1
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
