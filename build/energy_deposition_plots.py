#!/usr/bin/env python3
"""
energy_deposition_plots.py

Reads two text files:
  • depth_byProcess.txt
  • radial_byProcess.txt

Each file has one header line, then whitespace‐delimited columns:
  position (mm),
  Photoelectric (keV),
  Compton      (keV),
  Ionisation   (keV),
  MSC          (keV),
  Other        (keV),
  Total        (keV),
  Cumulative   (keV)

Produces three PNGs:

1) energy_cumulative.png
   • Left : Cumulative Energy vs. Depth
   • Right: Cumulative Energy vs. Radius

2) energy_fraction_total.png
   • Left : % Total Energy by Process (Depth)
   • Right: % Total Energy by Process (Radius)

3) energy_distribution_histograms.png
   • Left : Histogram of per‐bin energy deposition for each process (Depth)
   • Right: Histogram of per‐bin energy deposition for each process (Radius)
     – Energy on the x-axis, number of bins on the y-axis
     – Improved, color-blind–friendly palette
"""

import os
import pandas as pd
import numpy as np
import matplotlib.pyplot as plt

def load_profile(fname):
    df = pd.read_csv(
        fname,
        sep=r'\s+',
        skiprows=1,
        header=None,
        names=[
            'position',
            'Photoelectric',
            'Compton',
            'Ionisation',
            'MSC',
            'Other',
            'Total',
            'Cumulative'
        ]
    )
    return df

# Load data
depth_df  = load_profile('depth_byProcess.txt')
radial_df = load_profile('radial_byProcess.txt')

# Processes and colors for first two plots (unchanged)
processes = ['Photoelectric', 'Compton', 'Ionisation', 'MSC', 'Other']
colors    = ['#1f77b4', '#ff7f0e', '#2ca02c', '#d62728', '#9467bd']

# New, color-blind-friendly colors for the histograms in plot 3
hist_colors = ['#e41a1c', '#377eb8', '#4daf4a', '#984ea3', '#ff7f00']

# Ensure output directory exists
outdir = '.'
os.makedirs(outdir, exist_ok=True)

# -------------------------------------------------------------------------
# 1) energy_cumulative.png: cumulative energy line plots (unchanged)
# -------------------------------------------------------------------------
fig, (ax_d, ax_r) = plt.subplots(1, 2, figsize=(12, 5), tight_layout=True)

ax_d.plot(depth_df['position'], depth_df['Cumulative'], color='C0', linewidth=1.5)
ax_d.set_title('Cumulative Energy vs. Depth')
ax_d.set_xlabel('Depth (mm)')
ax_d.set_ylabel('Cumulative Energy (keV)')
ax_d.grid(True)

ax_r.plot(radial_df['position'], radial_df['Cumulative'], color='C1', linewidth=1.5)
ax_r.set_title('Cumulative Energy vs. Radius')
ax_r.set_xlabel('Radius (mm)')
ax_r.set_ylabel('Cumulative Energy (keV)')
ax_r.grid(True)

fig.savefig(os.path.join(outdir, 'energy_cumulative.png'), dpi=300)
plt.close(fig)

# -------------------------------------------------------------------------
# 2) energy_fraction_total.png: bar charts of % total energy by process (unchanged)
# -------------------------------------------------------------------------
depth_totals  = depth_df[processes].sum()
radial_totals = radial_df[processes].sum()

depth_pct  = 100 * depth_totals  / depth_totals.sum()
radial_pct = 100 * radial_totals / radial_totals.sum()

fig, (ax_d, ax_r) = plt.subplots(1, 2, figsize=(12, 5), tight_layout=True)

ax_d.bar(processes, depth_pct, color=colors, alpha=0.8)
ax_d.set_title('Depth: % Total Energy by Process')
ax_d.set_ylabel('Percentage (%)')
ax_d.set_ylim(0, 100)
for i, v in enumerate(depth_pct):
    ax_d.text(i, v + 1, f'{v:.1f}%', ha='center', fontsize=9)
ax_d.tick_params(axis='x', rotation=45)

ax_r.bar(processes, radial_pct, color=colors, alpha=0.8)
ax_r.set_title('Radius: % Total Energy by Process')
ax_r.set_ylabel('Percentage (%)')
ax_r.set_ylim(0, 100)
for i, v in enumerate(radial_pct):
    ax_r.text(i, v + 1, f'{v:.1f}%', ha='center', fontsize=9)
ax_r.tick_params(axis='x', rotation=45)

fig.savefig(os.path.join(outdir, 'energy_fraction_total.png'), dpi=300)
plt.close(fig)

# -------------------------------------------------------------------------
# 3) energy_distribution_histograms.png: improved histograms with new colors
# -------------------------------------------------------------------------
fig, (ax_d, ax_r) = plt.subplots(1, 2, figsize=(12, 5), tight_layout=True)

# Determine shared log‐spaced bins covering all per‐process values
all_vals = np.concatenate([
    depth_df[processes].values.flatten(),
    radial_df[processes].values.flatten()
])
nonzero = all_vals[all_vals > 0]
bins = np.logspace(np.log10(nonzero.min()/2),
                   np.log10(all_vals.max()*2), 50)

# Depth histogram
for proc, col in zip(processes, hist_colors):
    ax_d.hist(
        depth_df[proc],
        bins=bins,
        alpha=0.7,
        color=col,
        label=proc
    )
ax_d.set_xscale('log')
ax_d.set_yscale('log')
ax_d.set_title('Per‐Bin Energy Deposition by Process (Depth)')
ax_d.set_xlabel('Energy per Bin (keV)')
ax_d.set_ylabel('Number of Bins')
ax_d.legend(fontsize='small')
ax_d.grid(True, which='both', ls=':')

# Radius histogram
for proc, col in zip(processes, hist_colors):
    ax_r.hist(
        radial_df[proc],
        bins=bins,
        alpha=0.7,
        color=col,
        label=proc
    )
ax_r.set_xscale('log')
ax_r.set_yscale('log')
ax_r.set_title('Per‐Bin Energy Deposition by Process (Radius)')
ax_r.set_xlabel('Energy per Bin (keV)')
ax_r.set_ylabel('Number of Bins')
ax_r.legend(fontsize='small')
ax_r.grid(True, which='both', ls=':')

fig.savefig(os.path.join(outdir, 'energy_distribution_histograms.png'), dpi=300)
plt.close(fig)

print("Generated files:")
print(" • energy_cumulative.png")
print(" • energy_fraction_total.png")
print(" • energy_distribution_histograms.png")

