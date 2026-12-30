"""Synthetic and failure-path tests for the portable race log comparator."""
import contextlib
import io
import tempfile
import unittest
from decimal import Decimal
from pathlib import Path

from compare_portable_races import compare, main, parse_run, regressions, total


def fixture(seed=42, worlds=("P01", "P09"), extra_blocks=0, extra_seconds=Decimal(0)):
    lines = []
    for world in worlds:
        for car in range(1, 5):
            elapsed = Decimal(10 + car) + (extra_seconds if car == 1 else 0)
            blocks = car + (extra_blocks if car == 1 and world == "P09" else 0)
            lines += [
                f"Mixed {world} car={car} rank={car} laps=3 time={elapsed} blocks={blocks} pass ticks={2*car} pos=0,0",
                f"Passing diagnostic {world} car={car} starts=0 cleared=0",
                f"Mixed environment {world} car={car} zone ticks=0 wind ticks=0 spore ticks=0",
                f"Loadout V{car:02} D{car:02} special=0 defense=0 world={world} seed={seed} rank={car} time={elapsed} specialsByLap=0,0,0 trapHitsTaken=0 detourTicks=0",
            ]
        lines.append(f"Full seed={seed} pickups repair=0 recharge=0")
    lines.append(f"PASS: {len(worlds)} selected mixed races, seed {seed}, 100 assertions (diagnostic only)")
    return "\n".join(lines) + "\n"


class CompareRacesTests(unittest.TestCase):
    def test_matched_totals_sorted_and_exact_decimal(self):
        old = parse_run(fixture())
        new = parse_run(fixture(worlds=("P09", "P01"), extra_blocks=7, extra_seconds=Decimal("0.125")))
        rows = compare(old, new)
        self.assertEqual([r.world for r in rows], ["P01", "P09"])
        self.assertEqual(total(rows).blocks, 7)
        self.assertEqual(total(rows).seconds, Decimal("0.250"))
        self.assertEqual(total(rows).old_pass_ticks, 40)
        self.assertEqual(len(regressions(rows, 5, Decimal("0.100"))), 3)
        self.assertEqual(regressions(rows, 7, Decimal("0.125")), [])

    def test_mismatched_metadata(self):
        old = parse_run(fixture())
        for other in (fixture(seed=43), fixture(worlds=("P01",)), fixture().replace("Loadout V01 D01", "Loadout V02 D01")):
            with self.subTest(other=other[:90]), self.assertRaises(ValueError):
                compare(old, parse_run(other))

    def test_invalid_or_incomplete_runs(self):
        valid = fixture()
        cases = [
            "\n".join(valid.splitlines()[:-1]),
            valid.replace("laps=3", "laps=2", 1),
            valid.replace("rank=2", "rank=1", 1),
            valid.replace("car=2", "car=1", 1),
            valid.replace("Loadout V01 D01", "Loadout X01 D01", 1),
            valid.replace(" seed=42 rank=1", " seed=43 rank=1", 1),
            valid.replace("time=11", "time=NaN", 1),
            valid.replace("time=11", "time=Infinity", 1),
            valid.replace("time=11", "time=-1", 1),
            valid.replace("PASS: 2 selected", "PASS: 1 selected", 1),
            valid + valid,
            "\n".join(line for line in valid.splitlines() if not line.startswith("Loadout V01")),
        ]
        for case in cases:
            with self.subTest(case=case[:70]), self.assertRaises(ValueError):
                parse_run(case)

    def test_cli_exit_codes(self):
        with tempfile.TemporaryDirectory() as folder:
            old = Path(folder) / "old.log"
            new = Path(folder) / "new.log"
            old.write_text(fixture(), encoding="utf-8")
            new.write_text(fixture(extra_blocks=7), encoding="utf-8")
            stdout, stderr = io.StringIO(), io.StringIO()
            with contextlib.redirect_stdout(stdout), contextlib.redirect_stderr(stderr):
                self.assertEqual(main([str(old), str(new)]), 0)
                self.assertEqual(main([str(old), str(new), "--max-block-increase", "6"]), 2)
                new.write_text(fixture(seed=43), encoding="utf-8")
                self.assertEqual(main([str(old), str(new)]), 1)
            self.assertIn("8 finishers", stdout.getvalue())
            self.assertIn("P09: blocks +7", stderr.getvalue())
            self.assertIn("Invalid comparison", stderr.getvalue())


if __name__ == "__main__":
    unittest.main()
