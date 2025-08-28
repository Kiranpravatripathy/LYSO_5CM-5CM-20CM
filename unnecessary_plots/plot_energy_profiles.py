#!/usr/bin/env python3
"""
plot_energy_profiles.py

Reads 'depth_byProcess.txt' and 'radial_byProcess.txt', each with a header line
then rows of 8 whitespace‐separated columns:
    1. position    (mm)
    2. Photoelectric (keV)
    3. Compton      (keV)
    4. Ionisation   (keV)
    5. MSC          (keV)
    6. Other        (keV)
    7. Total        (keV)
    8. Cumulative   (keV)

Produces three PNG files:

  1) energy_individual.png
     • Left : Total energy per depth bin vs. Depth
     • Right: Total energy per radial bin vs. Radius

  2) energy_fraction_total.png
     • Left : Bar chart of % total energy by process (Depth)
     • Right: Bar chart of % total energy by process (Radius)

  3) energy_by_process_bins.png
     • Left : Line plots of energy per bin for each process vs. Depth
     • Right: Line plots of energy per bin for each process vs. Radius
"""

import os
import pandas as pd
import matplotlib.pyplot as plt

# 1) data loading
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

depth_df  = load_profile('depth_byProcess.txt')
radial_df = load_profile('radial_byProcess.txt')

processes = ['Photoelectric','Compton','Ionisation','MSC','Other']
colors    = ['#1f77b4','#ff7f0e','#2ca02c','#d62728','#9467bd']

# ensure output directory
outdir = '.'
os.makedirs(outdir, exist_ok=True)

#------------------------------------------------------------------------------
# 1) energy_individual.png: total energy per bin
#------------------------------------------------------------------------------
fig, (ax_d, ax_r) = plt.subplots(1, 2, figsize=(12, 5), tight_layout=True)

# Depth
ax_d.plot(
    depth_df['position'],
    depth_df['Total'],
    color='C0', linewidth=1.5
)
ax_d.set_title('Total Energy Deposition vs Depth')
ax_d.set_xlabel('Depth (mm)')
ax_d.set_ylabel('Energy (keV)')
ax_d.grid(True)

# Radius
ax_r.plot(
    radial_df['position'],
    radial_df['Total'],
    color='C1', linewidth=1.5
)
ax_r.set_title('Total Energy Deposition vs Radius')
ax_r.set_xlabel('Radius (mm)')
ax_r.set_ylabel('Energy (keV)')
ax_r.grid(True)

fig.savefig(os.path.join(outdir, 'energy_individual.png'), dpi=300)
plt.close(fig)

#------------------------------------------------------------------------------
# 2) energy_fraction_total.png: percentage of total energy by process
#------------------------------------------------------------------------------
depth_sums  = depth_df[processes].sum()
radial_sums = radial_df[processes].sum()

depth_pct  = 100 * depth_sums  / depth_sums.sum()
radial_pct = 100 * radial_sums / radial_sums.sum()

fig, (ax_d, ax_r) = plt.subplots(1, 2, figsize=(12, 5), tight_layout=True)

# Depth bar chart
ax_d.bar(processes, depth_pct, color=colors, alpha=0.8)
ax_d.set_title('Depth: % Total Energy by Process')
ax_d.set_ylabel('Percentage (%)')
ax_d.set_ylim(0, 100)
for i, v in enumerate(depth_pct):
    ax_d.text(i, v+1, f'{v:.1f}%', ha='center', fontsize=9)
ax_d.tick_params(axis='x', rotation=45)

# Radius bar chart
ax_r.bar(processes, radial_pct, color=colors, alpha=0.8)
ax_r.set_title('Radius: % Total Energy by Process')
ax_r.set_ylabel('Percentage (%)')
ax_r.set_ylim(0, 100)
for i, v in enumerate(radial_pct):
    ax_r.text(i, v+1, f'{v:.1f}%', ha='center', fontsize=9)
ax_r.tick_params(axis='x', rotation=45)

fig.savefig(os.path.join(outdir, 'energy_fraction_total.png'), dpi=300)
plt.close(fig)

#------------------------------------------------------------------------------
# 3) energy_by_process_bins.png: per‐process energy vs bin position
#------------------------------------------------------------------------------
fig, (ax_d, ax_r) = plt.subplots(1, 2, figsize=(12, 5), tight_layout=True)

# Depth: one line per process
for proc, col in zip(processes, colors):
    ax_d.plot(
        depth_df['position'],
        depth_df[proc],
        label=proc,
        color=col,
        linewidth=1.2
    )
ax_d.set_title('Energy Deposition by Process vs Depth')
ax_d.set_xlabel('Depth (mm)')
ax_d.set_ylabel('Energy (keV)')
ax_d.legend(loc='upper right', fontsize='small')
ax_d.grid(True)

# Radius: one line per process
for proc, col in zip(processes, colors):
    ax_r.plot(
        radial_df['position'],
        radial_df[proc],
        label=proc,
        color=col,
        linewidth=1.2
    )
ax_r.set_title('Energy Deposition by Process vs Radius')
ax_r.set_xlabel('Radius (mm)')
ax_r.set_ylabel('Energy (keV)')
ax_r.legend(loc='upper right', fontsize='small')
ax_r.grid(True)

fig.savefig(os.path.join(outdir, 'energy_by_process_bins.png'), dpi=300)
plt.close(fig)

print("Generated PNGs:\n"
      " • energy_individual.png\n"
      " • energy_fraction_total.png\n"
      " • energy_by_process_bins.png")

