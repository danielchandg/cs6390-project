import json
from collections import Counter

import matplotlib.pyplot as plt

RESULTS_PATH = "results.json"


def parse_time_to_minutes(t: str) -> float:
    """
    Parse time strings like:
      'MM:SS'       e.g. '2:44'
      'H:MM:SS'     e.g. '1:03:28'
    Return total time in minutes (float).
    """
    parts = t.split(":")
    if len(parts) == 2:
        h = 0
        m, s = parts
    elif len(parts) == 3:
        h, m, s = parts
    else:
        raise ValueError(f"Unrecognized time format: {t}")

    h = int(h)
    m = int(m)
    s = int(s)
    return h * 60 + m + s / 60.0


def collect_data(results):
    """
    Build data structures for the 4 users across all problems.

    Returns:
      metrics: dict[user][metric] = {'x': [], 'y': []}
               metric in {'time', 'macros', 'keystrokes'}
      macro_counter: Counter of macro-name -> total uses
    """
    users = ["jiangly", "maspy", "DanielChang", "DanielChang_experimental"]

    # Initialize
    metrics = {
        u: {
            "time": {"x": [], "y": []},
            "macros": {"x": [], "y": []},
            "keystrokes": {"x": [], "y": []},
        }
        for u in users
    }

    macro_counter = Counter()

    for fname, pdata in results.items():
        diff = pdata.get("problem_difficulty")
        if diff is None:
            raise ValueError(f"Missing problem_difficulty for {fname}")

        # We'll look for any of the four users in this problem
        # Canonicalize 'Jiangly' -> 'jiangly'
        for raw_user in [
            "jiangly",
            "Jiangly",
            "maspy",
            "DanielChang",
            "DanielChang_experimental",
        ]:
            if raw_user not in pdata:
                continue

            user = "jiangly" if raw_user.lower() == "jiangly" else raw_user
            if user not in metrics:
                raise ValueError(f"Unexpected user {user} in {fname}")

            entry = pdata[raw_user]
            try:
                t_min = parse_time_to_minutes(entry["time_spent"])
            except Exception as e:
                raise ValueError(f"Error parsing time for {fname}, {user}: {e}")

            macros_used = entry["macros_used"]
            keystrokes_saved = entry["keystrokes_saved"]

            metrics[user]["time"]["x"].append(diff)
            metrics[user]["time"]["y"].append(t_min)

            metrics[user]["macros"]["x"].append(diff)
            metrics[user]["macros"]["y"].append(macros_used)

            metrics[user]["keystrokes"]["x"].append(diff)
            metrics[user]["keystrokes"]["y"].append(keystrokes_saved)

            # Accumulate macro frequencies
            for macro_name, count in entry.get("per_macro_counts", {}).items():
                macro_counter[macro_name] += count

    return metrics, macro_counter


def make_scatter_all(metrics, metric_key, ylabel, filename):
    """
    metrics: dict[user][metric] = {'x': [], 'y': []}
    metric_key: 'time', 'macros', or 'keystrokes'
    """
    plt.figure()

    colors = {
        "DanielChang": "tab:blue",
        "DanielChang_experimental": "tab:purple",
        "jiangly": "tab:orange",
        "maspy": "tab:green",
    }

    for user, m in metrics.items():
        xs = m[metric_key]["x"]
        ys = m[metric_key]["y"]
        if not xs:
            raise ValueError(f"No data for user {user} and metric {metric_key}")
        plt.scatter(xs, ys, label=user, color=colors.get(user))

    plt.xlabel("Problem Difficulty")
    plt.ylabel(ylabel)
    plt.title(f"Problem Difficulty vs {ylabel}", wrap=True)

    plt.legend()
    # leave a bit more space for the title
    plt.tight_layout()
    plt.savefig(filename, dpi=200)


def main():
    # Load results.json
    with open(RESULTS_PATH, "r", encoding="utf-8") as f:
        results = json.load(f)

    metrics, macro_counter = collect_data(results)

    # 1) Difficulty vs time spent
    make_scatter_all(
        metrics,
        metric_key="time",
        ylabel="Time Spent (minutes)",
        filename="difficulty_vs_time_all_users.png",
    )

    # 2) Difficulty vs macros used
    make_scatter_all(
        metrics,
        metric_key="macros",
        ylabel="Macros Used",
        filename="difficulty_vs_macros_all_users.png",
    )

    # 3) Difficulty vs keystrokes saved
    make_scatter_all(
        metrics,
        metric_key="keystrokes",
        ylabel="Keystrokes Saved",
        filename="difficulty_vs_keystrokes_all_users.png",
    )

    # Print most frequently used macros
    print("Most frequently used macros (sorted by total uses):")
    for macro, count in macro_counter.most_common():
        print(f"{macro}: {count}")


if __name__ == "__main__":
    main()
