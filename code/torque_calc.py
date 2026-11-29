import os
import numpy as np
import matplotlib.pyplot as plt

# ---- change these ----
body_mass = 100.0   # kg
height = 1.85      # m
kit_mass = 0.3     # kg (lever + cuff)
kit_dist = 0.20    # m
safety = 1.5
# ----------------------
g = 9.81
segments = {
    "Elbow (forearm+hand)": (0.022, 0.146, 0.682),
    "Knee (shank+foot)":    (0.061, 0.246, 0.606),
}
angles = np.linspace(0, 90, 91)  # 0 = hanging down, 90 = horizontal
for name, (mf, lf, cf) in segments.items():
    m = mf * body_mass
    d = cf * lf * height
    tau = (m * g * d + kit_mass * g * kit_dist) * np.sin(np.radians(angles))
    print(f"{name}: mass {m:.2f} kg, COM {d:.3f} m, "
          f"max gravity torque {tau.max():.1f} Nm, with safety x{safety}: {tau.max()*safety:.1f} Nm")
    plt.plot(angles, tau * safety, label=name)
plt.axhline(22, linestyle="--", label="Actuator peak 22 Nm")
plt.axhline(7.5, linestyle=":", label="Actuator rated 7.5 Nm")
plt.xlabel("Segment angle from vertical (deg)")
plt.ylabel("Required torque incl. safety (Nm)")
plt.title(f"Buyn torque requirement: {body_mass:.0f} kg, {height} m")
plt.legend(); plt.grid(True)
out = os.path.join(os.path.dirname(os.path.abspath(__file__)), "..", "data", f"torque_{body_mass:.0f}kg.png")
plt.savefig(out, dpi=150)
print("Saved plot to", os.path.normpath(out))
plt.show()
