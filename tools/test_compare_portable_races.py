"""Synthetic and failure-path tests for the portable race log comparator."""
import contextlib
import io
import tempfile
import unittest
from decimal import Decimal
from pathlib import Path

from compare_portable_races import compare, main, parse_full_armed_run, parse_run, regressions, total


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


def full_fixture(seed=173, extra_blocks=0, extra_seconds=Decimal(0)):
    worlds = tuple(f"P{i:02}" for i in range(1, 13))
    unarmed = [line for line in fixture(seed=seed, worlds=worlds).splitlines()
               if not line.startswith(("Loadout ", "PASS:"))]
    armed = fixture(seed=seed, worlds=worlds, extra_blocks=extra_blocks,
                    extra_seconds=extra_seconds).splitlines()[:-1]
    return "\n".join(["Closed loop P01 laps=3", *unarmed, *armed,
                      "PASS: 10000 portable C++ assertions; not an Unreal build"]) + "\n"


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

    def test_full_suite_armed_extraction(self):
        old = parse_full_armed_run(full_fixture())
        new = parse_full_armed_run(full_fixture(extra_blocks=200, extra_seconds=Decimal("0.125")))
        rows = compare(old, new)
        self.assertEqual(len(rows), 12)
        self.assertEqual(total(rows).blocks, 200)
        self.assertEqual(total(rows).seconds, Decimal("1.500"))
        self.assertEqual(len(regressions(rows, 100, None)), 1)
        self.assertIn("P09", regressions(rows, 100, None)[0])

    def test_lift_diagnostic_between_result_and_loadout(self):
        diagnostic = "Lift diagnostic P01 car=1 readyTicks=10 approachRejected=10 maneuverRejected=0 routeRejected=0 activationRejected=0 uses=0\n"
        for make, parse in ((fixture, parse_run), (full_fixture, parse_full_armed_run)):
            original = make()
            extended = original.replace("Loadout V01 D01", diagnostic + "Loadout V01 D01", 1)
            self.assertEqual(parse(original), parse(extended))

    def test_full_suite_invalid_inputs(self):
        valid = full_fixture()
        cases = [fixture(), "\n".join(valid.splitlines()[:-1]), valid + valid,
                 valid.replace("seed=173 rank=1", "seed=42 rank=1", 1),
                 valid.replace("Mixed P01 car=1", "Mixed P01 car=2", 1),
                 "\n".join(line for line in valid.splitlines() if not line.startswith("Loadout V01 D01")),
                 "\n".join(line for line in valid.splitlines() if not line.startswith("Mixed P12 car="))]
        for case in cases:
            with self.subTest(case=case[:70]), self.assertRaises(ValueError):
                parse_full_armed_run(case)
        with self.assertRaises(ValueError):
            parse_run(valid)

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
                old.write_text(full_fixture(), encoding="utf-8")
                new.write_text(full_fixture(extra_blocks=7), encoding="utf-8")
                self.assertEqual(main([str(old), str(new), "--from-full-suite"]), 0)
                self.assertEqual(main([str(old), str(new), "--from-full-suite", "--max-block-increase", "6"]), 2)
            self.assertIn("8 finishers", stdout.getvalue())
            self.assertIn("48 finishers", stdout.getvalue())
            self.assertIn("P09: blocks +7", stderr.getvalue())
            self.assertIn("Invalid comparison", stderr.getvalue())


if __name__ == "__main__":
    unittest.main()
