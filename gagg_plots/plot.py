import pandas as pd
import matplotlib.pyplot as plt

# Load data
radial = pd.read_csv("radial_byProcess_511kev.txt", delim_whitespace=True, comment='#')
depth = pd.read_csv("depth_byProcess_511kev.txt", delim_whitespace=True, comment='#')

def get_99_percent_length(df, axis_col):
    total_energy = df["Cumul"].iloc[-1]
    target = 0.99 * total_energy
    idx = (df["Cumul"] >= target).idxmax()  # first index where 99% reached
    length_99 = df.loc[idx, axis_col]
    return length_99, total_energy, target

radial_99, radial_total, radial_target = get_99_percent_length(radial, "r(mm)")
depth_99, depth_total, depth_target = get_99_percent_length(depth, "z(mm)")

# Plot
fig, axes = plt.subplots(1, 2, figsize=(12, 5))

# Radial
axes[0].plot(radial["r(mm)"], radial["Cumul"], label="Cumulative Energy")
axes[0].axhline(radial_target, color="red", linestyle="--", label="99% Level")
axes[0].axvline(radial_99, color="green", linestyle="--", label=f"r = {radial_99:.2f} mm")
axes[0].set_xlabel("r (mm)")
axes[0].set_ylabel("Cumulative Energy")
axes[0].set_title("Radial Energy Deposition")
axes[0].legend()

# Depth
axes[1].plot(depth["z(mm)"], depth["Cumul"], label="Cumulative Energy")
axes[1].axhline(depth_target, color="red", linestyle="--", label="99% Level")
axes[1].axvline(depth_99, color="green", linestyle="--", label=f"z = {depth_99:.2f} mm")
axes[1].set_xlabel("z (mm)")
axes[1].set_ylabel("Cumulative Energy")
axes[1].set_title("Depth Energy Deposition")
axes[1].legend()

plt.tight_layout()
plt.savefig("energy_deposition_99.png", dpi=300)
plt.show()

print(f"Radial: 99% at r = {radial_99:.2f} mm (Total = {radial_total:.2f})")
print(f"Depth:  99% at z = {depth_99:.2f} mm (Total = {depth_total:.2f})")

