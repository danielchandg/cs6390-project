import json
import math
from collections import Counter, defaultdict

import matplotlib.pyplot as plt


RESULTS_PATH = "results.json"


def parse_time_to_minutes(t: str) -> float:
    """
    Parse time strings like:
      'MM:SS'       e.g. '2:44'
      'H:MM:SS'     e.g. '1:03:28'
      '00:55'       etc.
    Return total time in minutes (float).
    """
    parts = t.split(":")
    if len(parts) == 2:
        m, s = parts
        h = 0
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
    Build data structures for plotting and macro frequency counting.
    Returns:
      group1_data, group2_data, macro_counter
    where each group_data is:
      {
        'time': {user: {'x': [], 'y': []}},
        'macros': {user: {'x': [], 'y': []}},
        'keystrokes': {user: {'x': [], 'y': []}},
      }
    """
    # Users for each group (canonical names)
    group1_users = ["DanielChang", "jiangly", "maspy"]
    group2_users = ["DanielChang_experimental", "jiangly", "maspy"]

    # Initialize containers
    def empty_group(users):
        return {
            "time": {u: {"x": [], "y": []} for u in users},
            "macros": {u: {"x": [], "y": []} for u in users},
            "keystrokes": {u: {"x": [], "y": []} for u in users},
        }

    group1_data = empty_group(group1_users)
    group2_data = empty_group(group2_users)

    # Macro frequency across everything
    macro_counter = Counter()

    for fname, pdata in results.items():
        diff = pdata.get("problem_difficulty")
        if diff is None:
            continue

        # ---- group 1: DanielChang, jiangly, maspy ----
        if "DanielChang" in pdata:
            for raw_user in ["DanielChang", "jiangly", "Jiangly", "maspy"]:
                if raw_user not in pdata:
                    continue
                # Canonicalize 'Jiangly' -> 'jiangly'
                user = "jiangly" if raw_user.lower() == "jiangly" else raw_user
                if user not in group1_users:
                    continue

                entry = pdata[raw_user]
                t_min = parse_time_to_minutes(entry["time_spent"])
                macros_used = entry["macros_used"]
                keystrokes_saved = entry["keystrokes_saved"]

                group1_data["time"][user]["x"].append(diff)
                group1_data["time"][user]["y"].append(t_min)

                group1_data["macros"][user]["x"].append(diff)
                group1_data["macros"][user]["y"].append(macros_used)

                group1_data["keystrokes"][user]["x"].append(diff)
                group1_data["keystrokes"][user]["y"].append(keystrokes_saved)

                # Count macros
                for macro_name, count in entry.get("per_macro_counts", {}).items():
                    macro_counter[macro_name] += count

        # ---- group 2: DanielChang_experimental, jiangly, maspy ----
        if "DanielChang_experimental" in pdata:
            for raw_user in [
                "DanielChang_experimental",
                "jiangly",
                "Jiangly",
                "maspy",
            ]:
                if raw_user not in pdata:
                    continue
                user = (
                    "jiangly"
                    if raw_user.lower() == "jiangly"
                    else raw_user
                )
                if user not in group2_users:
                    continue

                entry = pdata[raw_user]
                t_min = parse_time_to_minutes(entry["time_spent"])
                macros_used = entry["macros_used"]
                keystrokes_saved = entry["keystrokes_saved"]

                group2_data["time"][user]["x"].append(diff)
                group2_data["time"][user]["y"].append(t_min)

                group2_data["macros"][user]["x"].append(diff)
                group2_data["macros"][user]["y"].append(macros_used)

                group2_data["keystrokes"][user]["x"].append(diff)
                group2_data["keystrokes"][user]["y"].append(keystrokes_saved)

                # Count macros
                for macro_name, count in entry.get("per_macro_counts", {}).items():
                    macro_counter[macro_name] += count

    return group1_data, group2_data, macro_counter


def make_scatter(group_data, group_name, metric_key, ylabel, filename):
    """
    group_data: one of group1_data / group2_data
    metric_key: 'time', 'macros', or 'keystrokes'
    ylabel: Y-axis label string
    filename: file to save plot as
    """
    metric_data = group_data[metric_key]

    plt.figure(figsize=(8, 5))
    colors = {
        # these will only be used for users that exist in this group
        "DanielChang": "tab:blue",
        "DanielChang_experimental": "tab:blue",
        "jiangly": "tab:orange",
        "maspy": "tab:green",
    }

    for user, series in metric_data.items():
        if not series["x"]:
            continue
        plt.scatter(
            series["x"],
            series["y"],
            label=user,
            color=colors.get(user, None),
        )

    plt.xlabel("Problem Difficulty")
    plt.ylabel(ylabel)
    plt.title(f"{group_name}: Difficulty vs {ylabel}")
    plt.legend()
    plt.tight_layout(rect=[0, 0, 1, 0.9])
    plt.savefig(filename, dpi=200)


def main():
    # Load results.json
    with open(RESULTS_PATH, "r", encoding="utf-8") as f:
        results = json.load(f)

    group1_data, group2_data, macro_counter = collect_data(results)

    # ---- Group 1 plots: DanielChang / jiangly / maspy ----
    make_scatter(
        group1_data,
        "Group 1 (DanielChang / jiangly / maspy)",
        "time",
        "Time Spent (minutes)",
        "group1_difficulty_vs_time.png",
    )
    make_scatter(
        group1_data,
        "Group 1 (DanielChang / jiangly / maspy)",
        "macros",
        "Macros Used",
        "group1_difficulty_vs_macros.png",
    )
    make_scatter(
        group1_data,
        "Group 1 (DanielChang / jiangly / maspy)",
        "keystrokes",
        "Keystrokes Saved",
        "group1_difficulty_vs_keystrokes.png",
    )

    # ---- Group 2 plots: DanielChang_experimental / jiangly / maspy ----
    make_scatter(
        group2_data,
        "Group 2 (DanielChang_experimental / jiangly / maspy)",
        "time",
        "Time Spent (minutes)",
        "group2_difficulty_vs_time.png",
    )
    make_scatter(
        group2_data,
        "Group 2 (DanielChang_experimental / jiangly / maspy)",
        "macros",
        "Macros Used",
        "group2_difficulty_vs_macros.png",
    )
    make_scatter(
        group2_data,
        "Group 2 (DanielChang_experimental / jiangly / maspy)",
        "keystrokes",
        "Keystrokes Saved",
        "group2_difficulty_vs_keystrokes.png",
    )

    # Show plots (optional; comment out if you only want files)
    # plt.show()

    # ---- Print most frequently used macros ----
    print("Most frequently used macros (sorted by total uses):")
    for macro, count in macro_counter.most_common():
        print(f"{macro}: {count}")


if __name__ == "__main__":
    main()
