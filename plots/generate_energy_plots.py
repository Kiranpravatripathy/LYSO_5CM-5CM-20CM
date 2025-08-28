import matplotlib.pyplot as plt
import numpy as np
import os

# Input file paths (in current folder)
files = {
    "radial_individual": "radial_individual.txt",
    "radial_cumulative": "radial_cumulative.txt",
    "depth_individual": "depth_individual.txt",
    "depth_cumulative": "depth_cumulative.txt",
}

# Output folder (same as script location)
output_path = "."
os.makedirs(output_path, exist_ok=True)

# Plotting function
def plot_energy(x, y, xlabel, ylabel, title, filename, xlim):
    plt.figure(figsize=(6, 4))
    plt.plot(x, y, lw=2)
    plt.xlabel(xlabel)
    plt.ylabel(ylabel)
    plt.title(title)
    plt.grid(True)
    plt.xlim(xlim)
    plt.tight_layout()
    plt.savefig(os.path.join(output_path, filename), dpi=300)
    plt.close()

# 1. Radial Individual
r_ind = np.loadtxt(files["radial_individual"])
plot_energy(
    r_ind[:, 0], r_ind[:, 1],
    "Radial Distance (mm)", "Energy Deposited (MeV)",
    "Radial Energy Deposition (Individual)",
    "radial_individual_plot.png", xlim=(0, 5)
)

# 2. Radial Cumulative
r_cum = np.loadtxt(files["radial_cumulative"])
plot_energy(
    r_cum[:, 0], r_cum[:, 1],
    "Radial Distance (mm)", "Cumulative Energy (MeV)",
    "Radial Energy Deposition (Cumulative)",
    "radial_cumulative_plot.png", xlim=(0, 5)
)

# 3. Depth Individual
z_ind = np.loadtxt(files["depth_individual"])
plot_energy(
    z_ind[:, 0], z_ind[:, 1],
    "Depth (mm)", "Energy Deposited (MeV)",
    "Depth Energy Deposition (Individual)",
    "depth_individual_plot.png", xlim=(0, 50)
)

# 4. Depth Cumulative
z_cum = np.loadtxt(files["depth_cumulative"])
plot_energy(
    z_cum[:, 0], z_cum[:, 1],
    "Depth (mm)", "Cumulative Energy (MeV)",
    "Depth Energy Deposition (Cumulative)",
    "depth_cumulative_plot.png", xlim=(0, 50)
)

print("✅ All plots generated and saved in current folder.")


