"""Deterministic mutation fuzzer for the C++ Beijing-time parser."""
import random
import subprocess
import sys


def main() -> int:
    if len(sys.argv) != 2:
        print("usage: fuzz_time.py PATH_TO_FUZZ_TARGET")
        return 2
    rng = random.Random(20261218)
    alphabet = "0123456789-T:abcXYZ/+=@ "
    seeds = ["2024-02-29T23:59", "2023-02-29T10:00", "", "x" * 10000]
    cases = seeds + [
        "".join(rng.choice(alphabet) for _ in range(rng.randrange(0, 40)))
        for _ in range(996)
    ]
    payload = ("\n".join(cases) + "\n").encode("utf-8")
    try:
        result = subprocess.run([sys.argv[1]], input=payload, capture_output=True,
                                timeout=20, check=False)
    except subprocess.TimeoutExpired:
        print("FAIL: target timed out")
        return 1
    print(f"cases={len(cases)} exit={result.returncode} "
          f"stderr_bytes={len(result.stderr)} seed=20261218")
    if result.returncode != 0:
        print(result.stderr.decode("utf-8", "replace")[:1000])
        return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
