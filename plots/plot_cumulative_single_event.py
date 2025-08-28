import numpy as np
import matplotlib.pyplot as plt
import os

# ✅ File paths (adjust if needed)
depth_file = "depth_individual.txt"
radial_file = "radial_individual.txt"

# ✅ Load individual energy deposition
depth_data = np.loadtxt(depth_file)
radial_data = np.loadtxt(radial_file)

depth_mm = depth_data[:, 0]
depth_energy = depth_data[:, 1]
depth_cumulative = np.cumsum(depth_energy)

radial_mm = radial_data[:, 0]
radial_energy = radial_data[:, 1]
radial_cumulative = np.cumsum(radial_energy)

# ✅ Plot cumulative energy vs depth
plt.figure(figsize=(8, 5))
plt.plot(depth_mm, depth_cumulative, color='darkblue', lw=2)
plt.xlabel("Depth (mm)")
plt.ylabel("Cumulative Energy (MeV)")
plt.title("Depth Energy Deposition (Cumulative)")
plt.xlim(0, 50)
plt.grid(True)
plt.tight_layout()
plt.savefig("depth_cumulative_plot.png", dpi=300)
plt.close()

# ✅ Plot cumulative energy vs radius
plt.figure(figsize=(8, 5))
plt.plot(radial_mm, radial_cumulative, color='darkgreen', lw=2)
plt.xlabel("Radius (mm)")
plt.ylabel("Cumulative Energy (MeV)")
plt.title("Radial Energy Deposition (Cumulative)")
plt.xlim(0, 5)
plt.grid(True)
plt.tight_layout()
plt.savefig("radial_cumulative_plot.png", dpi=300)
plt.close()

print("✅ Plots saved: depth_cumulative_plot.png and radial_cumulative_plot.png")

