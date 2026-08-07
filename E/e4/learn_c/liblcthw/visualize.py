#!/usr/bin/env python3
"""Visualize sorting algorithm performance from perf.csv."""

import csv
import matplotlib.pyplot as plt


def read_perf_data(filepath: str) -> dict[str, list]:
    """Read performance data from CSV file.

    Args:
        filepath: Path to the CSV file.

    Returns:
        Dictionary with 'data_size', 'bubble', 'merge' keys and list values.
    """
    data = {'data_size': [], 'bubble': [], 'merge': []}

    with open(filepath, 'r', newline='') as f:
        reader = csv.DictReader(f)
        for row in reader:
            data['data_size'].append(int(row['data_size']))
            data['bubble'].append(int(row['bubble']))
            data['merge'].append(int(row['merge']))

    return data


def plot_performance(data: dict[str, list], output_path: str = None) -> None:
    """Plot bubble sort vs merge sort performance.

    Args:
        data: Dictionary containing 'data_size', 'bubble', 'merge' lists.
        output_path: Optional path to save the figure. If None, displays it.
    """
    fig, ax = plt.subplots(figsize=(10, 6))

    # Plot bubble sort
    ax.plot(data['data_size'], data['bubble'], 'b-o', label='Bubble Sort', linewidth=2, markersize=8)

    # Plot merge sort
    ax.plot(data['data_size'], data['merge'], 'r-s', label='Merge Sort', linewidth=2, markersize=8)

    # Set labels and title
    ax.set_xlabel('Data Size (Number of Test Strings)', fontsize=12)
    ax.set_ylabel('Execution Time (us)', fontsize=12)
    ax.set_title('Bubble Sort vs Merge Sort Performance', fontsize=14)

    # Add legend and grid
    ax.legend(fontsize=10)
    ax.grid(True, alpha=0.3)

    # Use log scale for y-axis since times vary significantly
    ax.set_yscale('log')

    plt.tight_layout()

    if output_path:
        plt.savefig(output_path, dpi=150, bbox_inches='tight')
        print(f"Chart saved to {output_path}")
    else:
        plt.show()


def main():
    """Main entry point."""
    import os

    # Find perf.csv in the same directory as this script
    script_dir = os.path.dirname(os.path.abspath(__file__))
    csv_path = os.path.join(script_dir, 'perf.csv')

    if not os.path.exists(csv_path):
        print(f"Error: {csv_path} not found")
        return

    data = read_perf_data(csv_path)

    # Save the chart as perf.png
    output_path = os.path.join(script_dir, 'perf.png')
    plot_performance(data, output_path)


if __name__ == '__main__':
    main()