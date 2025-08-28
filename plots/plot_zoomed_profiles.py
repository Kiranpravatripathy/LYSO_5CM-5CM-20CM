import pandas as pd
import matplotlib.pyplot as plt

def plot_zoomed(filename, title, x_label, x_max, output_suffix, reverse=False):
    data = pd.read_csv(filename, sep='\s+', header=None, names=["Position_mm", "Energy_keV"])
    if reverse:
        data = data.sort_values("Position_mm", ascending=False)

    plt.figure(figsize=(10, 6))
    plt.plot(data["Position_mm"], data["Energy_keV"], marker='o', linestyle='-', color='darkgreen')
    plt.title(title, fontsize=14)
    plt.xlabel(f"{x_label} (mm)", fontsize=12)
    plt.ylabel("Energy Deposited (keV)", fontsize=12)
    plt.xlim(0, x_max)
    plt.grid(True)
    plt.tight_layout()
    plt.savefig(f"{title.replace(' ', '_')}_{output_suffix}.png")
    plt.close()

# Zoomed depth plot (0–100 mm)
plot_zoomed("depth_individual.txt", "Individual Energy vs Depth", "Depth", 100, "zoomed", reverse=True)

# Zoomed radial plot (0–15 mm)
plot_zoomed("radial_individual.txt", "Individual Energy vs Radius", "Radius", 15, "zoomed", reverse=True)

