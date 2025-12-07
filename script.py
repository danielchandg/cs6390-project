import os
import re
import json
import argparse

# ---------- Regex patterns ----------

AUTHOR_BLOCK_RE = re.compile(
    r"/\*\*\s*\n\*\s*(?P<author>[A-Za-z0-9_]+)\s*\n\*\s*Time spent:\s*(?P<time>[0-9:]+)\s*\n\*/",
    re.MULTILINE,
)

def parse_problem_header(text):
    """
    Extract problem_name and difficulty from the header comments.

    Expected lines somewhere near the top:

      // problem: A. Round Trip
      // contest: ...
      // Problem difficulty: 800

    Raises ValueError if problem name or difficulty is missing or invalid.
    """
    problem_name = None
    difficulty = None

    for line in text.splitlines():
        line = line.strip()
        if line.startswith("// problem:") or line.startswith("// Problem:"):
            problem_name = line.split(":", 1)[1].strip()
        elif line.startswith("// Problem difficulty:"):
            difficulty = int(line.split(":", 1)[1].strip())

        if problem_name is not None and difficulty is not None:
            break

    if problem_name is None:
        raise ValueError("Could not find problem name in header")
    if difficulty is None:
        raise ValueError("Could not find problem difficulty in header")

    return problem_name, difficulty


def split_submissions(text):
    """
    Split the file into submissions by author.

    Expects blocks of the form:

    /**
    * AuthorName
    * Time spent: 2:44
    */

    Returns a list of dicts: { "author": ..., "time_spent": ..., "code": ... }

    Raises ValueError if no author blocks are found or if not exactly 3.
    """
    matches = list(AUTHOR_BLOCK_RE.finditer(text))
    if not matches:
        raise ValueError("No author blocks found in file")
    if len(matches) != 3:
        raise ValueError(f"Expected 3 submissions, found {len(matches)}")

    submissions = []

    for i, m in enumerate(matches):
        author = m.group("author")
        time_spent = m.group("time")
        start = m.end()
        end = matches[i + 1].start() if i + 1 < len(matches) else len(text)
        code_segment = text[start:end]
        submissions.append(
            {
                "author": author,
                "time_spent": time_spent,
                "code": code_segment,
            }
        )

    return submissions


def crop_to_entry_point(code):
    """
    For a given submission's code, drop all lines before the first occurrence of:

      - a line containing 'solve('  OR
      - a line containing 'main('   (int main, auto main, signed main, etc.)

    This is a heuristic to ignore giant templates and only analyze the solution.

    Raises ValueError if no such line is found.
    """
    lines = code.splitlines()
    start_idx = None

    solve_pat = re.compile(r"\bsolve\s*\(")
    main_pat = re.compile(r"\bmain\s*\(")

    for i, line in enumerate(lines):
        if solve_pat.search(line) or main_pat.search(line):
            start_idx = i
            break

    if start_idx is None:
        raise ValueError("Could not find solve() or main() in submission")

    return "\n".join(lines[start_idx:])


def strip_definition_lines(code, macro_names):
    """
    Remove lines that *define* the macros (so we don't count those uses):

    - #define MACRO ...
    - using MACRO = ...
    - template <...> using MACRO = ...
    - typedef ... MACRO;

    This is a heuristic but good enough for your usage stats.
    """
    if not macro_names:
        return code

    lines = code.splitlines()
    out_lines = []

    define_patterns = []
    using_patterns = []
    typedef_patterns = []

    for name in macro_names:
        define_patterns.append(re.compile(r"\b#define\s+" + re.escape(name) + r"\b"))
        using_patterns.append(re.compile(r"\busing\s+" + re.escape(name) + r"\b"))
        typedef_patterns.append(re.compile(r"\btypedef\b.*\b" + re.escape(name) + r"\b"))

    for line in lines:
        stripped = line.lstrip()
        skip = False

        for pat in define_patterns:
            if pat.search(stripped):
                skip = True
                break
        if skip:
            continue

        for pat in using_patterns:
            if pat.search(stripped):
                skip = True
                break
        if skip:
            continue

        for pat in typedef_patterns:
            if pat.search(stripped):
                skip = True
                break
        if skip:
            continue

        out_lines.append(line)

    return "\n".join(out_lines)


def analyze_submission(code, author, macro_map):
    """
    Given the code for one submission and the author name,
    count macro uses and keystrokes saved using the macro_map
    loaded from JSON.

    macro_map structure (from JSON):

    {
        "DanielChang": { "ll": "long long", ... },
        "jiangly":     { "i64": "long long", ... },
        "maspy":       { ... }
    }

    If no macros are defined for this author in macro_map,
    we just treat it as zero macros (not a parse error).

    Raises ValueError if solve()/main() cannot be found.
    """
    # First, restrict to code from solve()/main() onwards
    cropped_code = crop_to_entry_point(code)

    # Try exact key, then lowercase key
    author_key = None
    if author in macro_map:
        author_key = author
    elif author.lower() in macro_map:
        author_key = author.lower()

    if author_key is None:
        # No macro info for this author → 0 uses, 0 saved
        return {
            "macros_used": 0,
            "keystrokes_saved": 0,
            "per_macro_counts": {},
        }

    macro_dict = macro_map[author_key]
    macro_names = list(macro_dict.keys())

    # Strip macro definition lines (in case there are any after entry point)
    code_no_defs = strip_definition_lines(cropped_code, macro_names)

    total_uses = 0
    total_saved = 0
    per_macro_counts = {}

    for name, expansion in macro_dict.items():
        # Count word-boundary uses of the macro name
        pattern = r"\b" + re.escape(name) + r"\b"
        uses = len(re.findall(pattern, code_no_defs))
        if uses > 0:
            per_macro_counts[name] = uses
        total_uses += uses

        # Simple keystrokes saved heuristic
        per_use_saved = max(len(expansion) - len(name), 0)
        total_saved += per_use_saved * uses

    return {
        "macros_used": total_uses,
        "keystrokes_saved": total_saved,
        "per_macro_counts": per_macro_counts,
    }


def analyze_file(path, macro_map):
    """
    Analyze a single submissions file:
      - parse problem header
      - split into submissions
      - analyze each submission for macros

    Raises ValueError if something about the file format cannot be parsed.
    """
    with open(path, "r", encoding="utf-8") as f:
        text = f.read()

    try:
        problem_name, problem_diff = parse_problem_header(text)
        submissions = split_submissions(text)
    except ValueError as e:
        # Attach filename context and re-raise
        raise ValueError(f"In file {os.path.basename(path)}: {e}")

    per_file_result = {
        "problem_name": problem_name,
        "problem_difficulty": problem_diff,
    }

    for sub in submissions:
        author = sub["author"]
        time_spent = sub["time_spent"]
        code = sub["code"]

        try:
            macro_stats = analyze_submission(code, author, macro_map)
        except ValueError as e:
            # Include filename + author context
            raise ValueError(f"In file {os.path.basename(path)}, author {author}: {e}")

        per_file_result[author] = {
            "time_spent": time_spent,
            "macros_used": macro_stats["macros_used"],
            "keystrokes_saved": macro_stats["keystrokes_saved"],
            # keep per-macro counts for debugging / deeper analysis
            "per_macro_counts": macro_stats["per_macro_counts"],
        }

    return per_file_result


def analyze_directory(submissions_dir, macro_map):
    """
    Walk the directory and analyze each file (e.g., 2161A, 2161B, ...).

    Returns:
      dict keyed by filename (e.g., "2161A") → per-file result.

    Raises ValueError if any file fails to parse.
    """
    results = {}
    for fname in sorted(os.listdir(submissions_dir)):
        if "template" in fname:
            continue
        full_path = os.path.join(submissions_dir, fname)
        if not os.path.isfile(full_path):
            continue

        file_id = fname  # e.g., "2161A"
        results[file_id] = analyze_file(full_path, macro_map)

    return results


def main():
    parser = argparse.ArgumentParser(
        description="Analyze C++ macro usage and keystroke savings in CF submissions."
    )
    parser.add_argument(
        "submissions_dir",
        help="Directory containing submissions files (each with 3 submissions).",
    )
    parser.add_argument(
        "macro_map_json",
        help="Path to macro map JSON file (author → {macro: expansion}).",
    )
    parser.add_argument(
        "-o",
        "--output",
        default="macro_stats.json",
        help="Output JSON file path (default: macro_stats.json)",
    )
    args = parser.parse_args()

    # Load macro map from JSON
    with open(args.macro_map_json, "r", encoding="utf-8") as f:
        macro_map = json.load(f)

    # Analyze directory (will raise ValueError if any file or submission fails to parse)
    results = analyze_directory(args.submissions_dir, macro_map)

    # Write output JSON
    with open(args.output, "w", encoding="utf-8") as f:
        json.dump(results, f, indent=2, ensure_ascii=False)

    print(f"Wrote results to {args.output}")


if __name__ == "__main__":
    main()
