"""Measure six distinct input phases with the native sign and first-render checks."""
import argparse
import json
from pathlib import Path
import subprocess
import sys

HERE = Path(__file__).resolve().parent


def prepare(root):
    template = HERE / "fixtures/player-contact/sign-120.json"
    cases = []
    for q in range(6, 12):
        spec = json.loads(template.read_bytes())
        spec.update(id=f"sign-phase-{q % 6}", presentation_fps=120, expected_attack_edge_q=q,
                    measure_sign_latency=True, verify_next_frame_response=True)
        spec["input"][1].update(time_num=q, check_response=True)
        spec["input"][2]["time_num"] = q + 18
        path = root / (spec["id"] + ".json")
        path.write_text(json.dumps(spec, indent=2), encoding="utf8")
        cases.append(path)
    return cases


def summarize(root):
    rows = []
    for phase in range(6):
        folder = root / f"sign-phase-{phase}" / "run-001/output"
        response, = json.loads((folder / "next-frame-responses.json").read_bytes())
        bridge = json.loads((folder / "contact-bridge.json").read_bytes())
        q = phase + 6
        end, cut = bridge["contact_end_q"], bridge["cut_q"]
        if not (response["input_q"] == response["submission"] == q and
                all(response[k] for k in ("consumed_this_step", "rendered", "pose_changed", "response")) and
                end - q == 15 and cut % 6 == 0 and 0 <= cut - end == bridge["wait_q"] < 6 and
                bridge["status"] == "pass" and bridge["cuts"] == bridge["committed"] == 1):
            raise ValueError(f"invalid response at phase {phase}")
        rows.append(dict(input_q=q, submission_q=response["submission"], contact_end_q=end,
                         cut_q=cut, wait_q=cut-end))
    print(json.dumps(rows, indent=2))
    (root / "sign-latency.json").write_text(json.dumps(rows, indent=2), encoding="utf8")


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("--output", type=Path, required=True)
    parser.add_argument("--exe", type=Path, default=Path("x64/Release/soh.exe"))
    parser.add_argument("--assets", type=Path, default=Path("build/playthrough"))
    args = parser.parse_args()
    args.output.mkdir(parents=True)
    corpus = args.output / "corpus"
    command = [sys.executable, "-B", HERE / "run_corpus.py", "run", "--exe", args.exe,
               "--assets", args.assets, "--output", corpus]
    for case in prepare(args.output):
        command.extend(["--fixture", case])
    result = subprocess.run(command)
    if result.returncode:
        return result.returncode
    summarize(corpus)
    return 0


if __name__ == "__main__":
    sys.exit(main())
