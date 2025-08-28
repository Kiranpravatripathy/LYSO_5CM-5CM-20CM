#!/usr/bin/env python3

import glob
import re
import sys

import numpy as np
import pandas as pd
import matplotlib.pyplot as plt

def compute_99_depth(fname, bin_size_mm=1.0):
    """
    Reads a file where:
      - first non-comment line is a header, e.g. "z(mm) …"
      - column 0 is depth in mm (so bin_size_mm=1.0)
      - last column is cumulative energy deposited up to that depth

    Returns the depth (in mm) where cumulative energy first ≥ 99% of total.
    """
    df = pd.read_csv(
        fname,
        sep=r'\s+',
        comment='#',
        header=0,
        engine='python'
    )

    # column 0 is already depth in mm
    depths_mm = df.iloc[:, 0].astype(float).values * bin_size_mm

    # cumulative energy in last column
    cumE = df.iloc[:, -1].astype(float).values
    totalE = cumE.max()
    target = 0.99 * totalE

    # index where cumE crosses 99%
    i99 = np.searchsorted(cumE, target, side='left')
    i99 = min(i99, len(depths_mm) - 1)
    return depths_mm[i99]


def extract_energy_from_name(fname):
    """
    Parses numeric energy (in keV) from filenames like:
      'depth_byProcess_511kev.txt' → 511.0
    """
    m = re.search(r'(\d+(\.\d+)?)\s*[kK][eE]v', fname)
    if not m:
        raise ValueError(f"Cannot parse energy from '{fname}'")
    return float(m.group(1))


def main():
    files = glob.glob("depth_byProcess_*kev.txt")
    if not files:
        print("No files matching 'depth_byProcess_*kev.txt' found.")
        sys.exit(1)

    energies = []
    depths_99 = []

    for f in files:
        try:
            E   = extract_energy_from_name(f)
            d99 = compute_99_depth(f, bin_size_mm=1.0)
        except Exception as e:
            print(f"  Skipping '{f}': {e}")
            continue
        energies.append(E)
        depths_99.append(d99)

    if not energies:
        print("No valid data processed; exiting.")
        sys.exit(1)

    # sort by energy
    energies, depths_99 = zip(*sorted(zip(energies, depths_99)))

    # plot
    plt.figure(figsize=(8,6))
    plt.plot(energies, depths_99, '-o', color='C1', label='99% depth')

    for E, d in zip(energies, depths_99):
        plt.text(E, d + 1.0, f"{int(E)} keV",
                 ha='center', va='bottom', fontsize=9)

    plt.xlabel('Photon Energy (keV)')
    plt.ylabel('Depth for 99% Energy Deposition (mm)')
    plt.title('Photon Energy vs. 99% Deposition Depth')
    plt.grid(True, linestyle='--', alpha=0.5)
    plt.legend()
    plt.tight_layout()

    # save figure
    outname = "99depth_vs_energy.png"
    plt.savefig(outname, dpi=300)
    print(f"Figure saved as '{outname}'")


if __name__ == "__main__":
    main()

