import csv
import os
import shutil
import subprocess
import tempfile
from datetime import datetime

import plotly.graph_objects as go


# ============================================================
# 1. Read the simulation data produced by main.cpp
# ============================================================

def read_simulation_data(filename="results.csv"):
    required = [
        "Time", "Gut", "Blood", "Concentration", "Dose",
        "Medication", "MinTherapeutic", "MaxTherapeutic"
    ]

    data = {
        "time": [],
        "gut": [],
        "blood": [],
        "concentration": [],
        "dose_times": [],
        "dose_amounts": []
    }

    try:
        with open(filename, "r", newline="", encoding="utf-8-sig") as file:
            reader = csv.DictReader(file)

            if not reader.fieldnames or not all(
                column in reader.fieldnames for column in required
            ):
                raise ValueError(
                    "results.csv is missing one or more required columns."
                )

            for row in reader:
                time = float(row["Time"])
                dose = float(row["Dose"])

                data["time"].append(time)
                data["gut"].append(float(row["Gut"]))
                data["blood"].append(float(row["Blood"]))
                data["concentration"].append(float(row["Concentration"]))

                if dose > 0:
                    data["dose_times"].append(time)
                    data["dose_amounts"].append(dose)

                data["medication"] = row["Medication"]
                data["minimum"] = float(row["MinTherapeutic"])
                data["maximum"] = float(row["MaxTherapeutic"])

    except FileNotFoundError:
        raise FileNotFoundError(
            "results.csv was not found. Run the C++ simulation first."
        )

    if len(data["time"]) < 2:
        raise ValueError("At least two simulation data points are required.")

    if data["minimum"] >= data["maximum"]:
        raise ValueError("The minimum limit must be lower than the maximum.")

    if any(
        data["time"][i] >= data["time"][i + 1]
        for i in range(len(data["time"]) - 1)
    ):
        raise ValueError("Simulation times must be strictly increasing.")

    return data


# ============================================================
# 2. Find exact threshold-crossing times by linear interpolation
# ============================================================

def interpolate_crossing(t1, c1, t2, c2, limit):
    if c2 == c1:
        return t1

    fraction = (limit - c1) / (c2 - c1)
    return t1 + fraction * (t2 - t1)


def concentration_at(data, target_time):
    times = data["time"]
    values = data["concentration"]

    if target_time <= times[0]:
        return values[0]
    if target_time >= times[-1]:
        return values[-1]

    for i in range(len(times) - 1):
        if times[i] <= target_time <= times[i + 1]:
            fraction = (
                (target_time - times[i]) / (times[i + 1] - times[i])
            )
            return values[i] + fraction * (values[i + 1] - values[i])

    return values[-1]


# ============================================================
# 3. Classify every period as below, inside, or above the range
# ============================================================

def detect_intervals(data):
    times = data["time"]
    values = data["concentration"]
    minimum = data["minimum"]
    maximum = data["maximum"]

    intervals = []

    for i in range(len(times) - 1):
        t1, t2 = times[i], times[i + 1]
        c1, c2 = values[i], values[i + 1]

        boundaries = [t1, t2]

        for limit in (minimum, maximum):
            if (c1 - limit) * (c2 - limit) < 0:
                boundaries.append(
                    interpolate_crossing(t1, c1, t2, c2, limit)
                )

        boundaries.sort()

        for j in range(len(boundaries) - 1):
            start = boundaries[j]
            end = boundaries[j + 1]
            midpoint = (start + end) / 2

            fraction = (midpoint - t1) / (t2 - t1)
            middle_value = c1 + fraction * (c2 - c1)

            if middle_value < minimum:
                status = "Below minimum"
            elif middle_value > maximum:
                status = "Above maximum"
            else:
                status = "Within range"

            if (
                intervals
                and intervals[-1]["status"] == status
                and abs(intervals[-1]["end"] - start) < 1e-9
            ):
                intervals[-1]["end"] = end
            else:
                intervals.append({
                    "start": start,
                    "end": end,
                    "status": status
                })

    return intervals


# ============================================================
# 4. Calculate statistics
# ============================================================

def calculate_statistics(data, intervals):
    times = data["time"]
    values = data["concentration"]

    peak_index = values.index(max(values))
    lowest_index = values.index(min(values))

    duration = times[-1] - times[0]

    time_below = sum(
        item["end"] - item["start"]
        for item in intervals
        if item["status"] == "Below minimum"
    )
    time_above = sum(
        item["end"] - item["start"]
        for item in intervals
        if item["status"] == "Above maximum"
    )
    time_inside = sum(
        item["end"] - item["start"]
        for item in intervals
        if item["status"] == "Within range"
    )

    # Trapezoidal estimate of average concentration over the simulation.
    area = sum(
        (values[i] + values[i + 1]) / 2 * (times[i + 1] - times[i])
        for i in range(len(times) - 1)
    )
    average = area / duration if duration > 0 else values[0]

    def percentage(value):
        return 100 * value / duration if duration > 0 else 0

    return {
        "peak": values[peak_index],
        "peak_time": times[peak_index],
        "lowest": values[lowest_index],
        "lowest_time": times[lowest_index],
        "average": average,
        "duration": duration,
        "time_below": time_below,
        "time_above": time_above,
        "time_inside": time_inside,
        "percent_below": percentage(time_below),
        "percent_above": percentage(time_above),
        "percent_inside": percentage(time_inside)
    }


# ============================================================
# 5. Build ONE interactive concentration graph
# ============================================================

def build_graph(data, intervals, stats):
    times = data["time"]
    values = data["concentration"]
    minimum = data["minimum"]
    maximum = data["maximum"]

    colors = {
        "Within range": "#22C55E",
        "Below minimum": "#F59E0B",
        "Above maximum": "#EF4444"
    }

    figure = go.Figure()

    # Shade the therapeutic window across the entire graph.
    figure.add_hrect(
        y0=minimum,
        y1=maximum,
        fillcolor="rgba(34,197,94,0.13)",
        line_width=0,
        layer="below"
    )

    # Shade the exact periods above or below the configured limits.
    for interval in intervals:
        if interval["status"] == "Within range":
            continue

        color = (
            "rgba(239,68,68,0.13)"
            if interval["status"] == "Above maximum"
            else "rgba(245,158,11,0.13)"
        )

        figure.add_vrect(
            x0=interval["start"],
            x1=interval["end"],
            fillcolor=color,
            line_width=0,
            layer="below",
            annotation_text=interval["status"],
            annotation_position="top left",
            annotation_font=dict(size=10, color=colors[interval["status"]])
        )

    # Draw separate colored curve sections so violations are easy to see.
    legend_added = set()

    for interval in intervals:
        start = interval["start"]
        end = interval["end"]

        x_values = [start]
        y_values = [concentration_at(data, start)]

        for i, time in enumerate(times):
            if start < time < end:
                x_values.append(time)
                y_values.append(values[i])

        x_values.append(end)
        y_values.append(concentration_at(data, end))

        status = interval["status"]

        figure.add_trace(go.Scatter(
            x=x_values,
            y=y_values,
            mode="lines",
            name=status,
            legendgroup=status,
            showlegend=status not in legend_added,
            line=dict(color=colors[status], width=3),
            hovertemplate=(
                "Time: %{x:.3f} h"
                "<br>Concentration: %{y:.4f} mg/L"
                "<extra>%{fullData.name}</extra>"
            )
        ))
        legend_added.add(status)

    # Therapeutic threshold lines.
    figure.add_hline(
        y=minimum,
        line_dash="dash",
        line_color="#4ADE80",
        line_width=2,
        annotation_text=f"Minimum: {minimum:.3f} mg/L",
        annotation_position="bottom right"
    )
    figure.add_hline(
        y=maximum,
        line_dash="dash",
        line_color="#FBBF24",
        line_width=2,
        annotation_text=f"Maximum: {maximum:.3f} mg/L",
        annotation_position="top right"
    )

    # Dose administration markers, on the same concentration graph.
    for index, (dose_time, amount) in enumerate(
        zip(data["dose_times"], data["dose_amounts"]), start=1
    ):
        figure.add_vline(
            x=dose_time,
            line_dash="dot",
            line_color="#38BDF8",
            opacity=0.75,
            line_width=1.5
        )

        figure.add_trace(go.Scatter(
            x=[dose_time],
            y=[concentration_at(data, dose_time)],
            mode="markers",
            name="Dose administration",
            showlegend=(index == 1),
            marker=dict(
                color="#38BDF8",
                size=10,
                symbol="diamond",
                line=dict(color="#FFFFFF", width=1)
            ),
            hovertemplate=(
                f"Dose {index}"
                f"<br>Amount: {amount:.3f} mg"
                f"<br>Time: {dose_time:.3f} h"
                "<br>Concentration: %{y:.4f} mg/L"
                "<extra></extra>"
            )
        ))

    # Peak and lowest concentration points.
    figure.add_trace(go.Scatter(
        x=[stats["peak_time"]],
        y=[stats["peak"]],
        mode="markers",
        name="Peak concentration",
        marker=dict(color="#F472B6", size=13, symbol="star"),
        hovertemplate=(
            "Peak: %{y:.4f} mg/L"
            "<br>Time: %{x:.3f} h<extra></extra>"
        )
    ))

    figure.add_trace(go.Scatter(
        x=[stats["lowest_time"]],
        y=[stats["lowest"]],
        mode="markers",
        name="Lowest concentration",
        marker=dict(color="#E2E8F0", size=10, symbol="circle"),
        hovertemplate=(
            "Lowest: %{y:.4f} mg/L"
            "<br>Time: %{x:.3f} h<extra></extra>"
        )
    ))

    # Compact analysis panel below the graph, still inside the same figure.
    interval_lines = []
    for item in intervals:
        if item["status"] != "Within range":
            interval_lines.append(
                f"{item['status']}: {item['start']:.2f}–{item['end']:.2f} h"
            )

    if not interval_lines:
        interval_text = "No time outside the configured therapeutic window."
    else:
        interval_text = "<br>".join(interval_lines)

    summary = (
        f"<b>SIMULATION SUMMARY</b>"
        f"<br>Peak: {stats['peak']:.4f} mg/L at {stats['peak_time']:.2f} h"
        f"&nbsp;&nbsp; | &nbsp;&nbsp; Lowest: {stats['lowest']:.4f} mg/L "
        f"at {stats['lowest_time']:.2f} h"
        f"&nbsp;&nbsp; | &nbsp;&nbsp; Average: {stats['average']:.4f} mg/L"
        f"<br><b>Time in range:</b> {stats['time_inside']:.2f} h "
        f"({stats['percent_inside']:.1f}%)"
        f"&nbsp;&nbsp; <b>Below:</b> {stats['time_below']:.2f} h "
        f"({stats['percent_below']:.1f}%)"
        f"&nbsp;&nbsp; <b>Above:</b> {stats['time_above']:.2f} h "
        f"({stats['percent_above']:.1f}%)"
        f"<br><b>Out-of-range intervals</b><br>{interval_text}"
    )

    figure.add_annotation(
        x=0,
        y=-0.28,
        xref="paper",
        yref="paper",
        xanchor="left",
        yanchor="top",
        align="left",
        text=summary,
        showarrow=False,
        font=dict(size=12, color="#E5E7EB"),
        bgcolor="#172337",
        bordercolor="#334155",
        borderwidth=1,
        borderpad=10
    )

    figure.update_layout(
        title=dict(
            text=(
                f"<b>PHARMA CORE</b>"
                f"<br><sup>{data['medication']} | "
                f"Pharmacokinetic simulation</sup>"
            ),
            x=0.5
        ),
        template="plotly_dark",
        paper_bgcolor="#0B1220",
        plot_bgcolor="#111C2E",
        font=dict(family="Arial", color="#E5E7EB"),
        height=max(720, 650 + 24 * len(interval_lines)),
        hovermode="closest",
        legend=dict(orientation="h", y=1.02, x=0),
        margin=dict(l=75, r=55, t=125, b=220 + 24 * len(interval_lines))
    )

    figure.update_xaxes(
        title_text="Time (hours)",
        gridcolor="rgba(255,255,255,0.08)",
        zeroline=False
    )
    figure.update_yaxes(
        title_text="Blood concentration (mg/L)",
        gridcolor="rgba(255,255,255,0.08)",
        zeroline=False
    )

    return figure


# ============================================================
# 6. Open the graph without saving output files in the project
# ============================================================

def open_graph_window(figure):
    # Plotly needs an HTML page to display its interactive graph.
    # Store that temporary page in the operating system's temp folder,
    # not in the project directory. results.csv remains the only
    # persistent simulation output created by this Python script.
    with tempfile.NamedTemporaryFile(
        mode="w",
        suffix=".html",
        prefix="pharma_core_",
        encoding="utf-8",
        delete=False
    ) as temporary_file:
        graph_path = temporary_file.name

    figure.write_html(
        graph_path,
        include_plotlyjs=True,
        full_html=True,
        auto_open=False
    )

    # Clear environment variables that can make a system browser load
    # incompatible Snap/GTK libraries when launched from another app.
    clean_env = os.environ.copy()
    for variable in (
        "LD_LIBRARY_PATH",
        "LD_PRELOAD",
        "GIO_EXTRA_MODULES",
        "GIO_EXTRA_MODULES_DIR",
        "GTK_PATH",
        "GTK_EXE_PREFIX",
        "GDK_PIXBUF_MODULE_FILE"
    ):
        clean_env.pop(variable, None)

    browser = shutil.which("firefox") or shutil.which("firefox-esr")

    try:
        if browser:
            subprocess.Popen(
                [browser, graph_path],
                env=clean_env,
                start_new_session=True
            )
        else:
            opener = shutil.which("xdg-open")
            if opener:
                subprocess.Popen(
                    [opener, graph_path],
                    env=clean_env,
                    start_new_session=True
                )
            else:
                print(
                    "\n[WARNING] No browser launcher was found."
                    f"\nOpen this temporary graph manually: {graph_path}"
                )
    except OSError as error:
        print(f"\n[WARNING] Could not launch the browser: {error}")
        print(f"Open this temporary graph manually: {graph_path}")


# ============================================================
# 7. Main program
# ============================================================

def main():
    data = read_simulation_data()
    intervals = detect_intervals(data)
    stats = calculate_statistics(data, intervals)

    print("\n" + "=" * 65)
    print("              PHARMA CORE | ANALYSIS COMPLETE")
    print("=" * 65)
    print(f" Medication              : {data['medication']}")
    print(f" Simulation duration     : {stats['duration']:.2f} hours")
    print(
        f" Therapeutic range       : "
        f"{data['minimum']:.4f} - {data['maximum']:.4f} mg/L"
    )

    print("\n[ CONCENTRATION STATISTICS ]")
    print("-" * 65)
    print(
        f" Peak concentration      : {stats['peak']:.4f} mg/L "
        f"at {stats['peak_time']:.3f} hours"
    )
    print(
        f" Lowest concentration    : {stats['lowest']:.4f} mg/L "
        f"at {stats['lowest_time']:.3f} hours"
    )
    print(f" Average concentration   : {stats['average']:.4f} mg/L")

    print("\n[ TIME DISTRIBUTION ]")
    print("-" * 65)
    print(
        f" Within range            : {stats['time_inside']:.3f} h "
        f"({stats['percent_inside']:.1f}%)"
    )
    print(
        f" Below minimum           : {stats['time_below']:.3f} h "
        f"({stats['percent_below']:.1f}%)"
    )
    print(
        f" Above maximum           : {stats['time_above']:.3f} h "
        f"({stats['percent_above']:.1f}%)"
    )

    print("\n[ OUT-OF-RANGE INTERVALS ]")
    print("-" * 65)
    outside = [item for item in intervals if item["status"] != "Within range"]
    if outside:
        for item in outside:
            print(
                f" {item['start']:.3f} - {item['end']:.3f} hours"
                f" | {item['status']}"
            )
    else:
        print(" Concentration stayed within the configured range.")

    figure = build_graph(data, intervals, stats)
    print("\n[ VISUALIZATION ] Opening the interactive simulation window...")
    open_graph_window(figure)

    print("\nNOTE: This is a mathematical simulation, not clinical advice.")
    print(
        "Being above a configured concentration limit does not by itself "
        "establish toxicity."
    )


if __name__ == "__main__":
    try:
        main()
    except Exception as error:
        print(f"\n[ERROR] {error}")
        raise
