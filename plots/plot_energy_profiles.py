import pandas as pd
import matplotlib.pyplot as plt

def plot_energy_profile(filename, title, x_label, x_max, reverse=False):
    # Load data: column 0 = position (mm), column 1 = energy (keV)
    data = pd.read_csv(filename, sep='\s+', header=None, names=["Position_mm", "Energy_keV"])
    
    # Reverse x-axis if needed (for individual profiles)
    if reverse:
        data = data.sort_values("Position_mm", ascending=False)

    # Plot
    plt.figure(figsize=(10, 6))
    plt.plot(data["Position_mm"], data["Energy_keV"], marker='o', linestyle='-', color='blue')
    plt.title(title, fontsize=14)
    plt.xlabel(f"{x_label} (mm)", fontsize=12)
    plt.ylabel("Energy Deposited (keV)", fontsize=12)
    plt.xlim(0, x_max)
    plt.grid(True)
    plt.tight_layout()
    
    # Save plot
    output_name = title.replace(" ", "_") + ".png"
    plt.savefig(output_name)
    plt.close()

# Depth plots (0–200 mm)
plot_energy_profile("depth_cumulative.txt", "Cumulative Energy vs Depth", "Depth", 200)
plot_energy_profile("depth_individual.txt", "Individual Energy vs Depth", "Depth", 200, reverse=True)

# Radial plots (0–35 mm)
plot_energy_profile("radial_cumulative.txt", "Cumulative Energy vs Radius", "Radius", 35)
plot_energy_profile("radial_individual.txt", "Individual Energy vs Radius", "Radius", 35, reverse=True)

