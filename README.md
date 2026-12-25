# 🚀 Rocket Simulation

A C++ physics-based rocket flight dynamics simulation engine covering **launch, atmospheric flight, and autonomous propulsive landing**.

---

## 📌 Overview
This project models the complete lifecycle of orbital-class reusable rockets (inspired by SpaceX Falcon 9 and Starship). Starting from fundamental propulsion and aerodynamic equations, the simulation is actively expanding toward full 3D trajectory modeling, multi-stage separation, and Guidance, Navigation, and Control (GNC) algorithms.

---

## ✨ Key Features
* **Propulsion System (`ThrustEngine`):**
  * Calculates total thrust using mass flow rate ($\dot{m}$), effective exhaust velocity ($v_e$), and nozzle pressure differential $(p_e - p_0)A_e$.
  * Real-time propellant depletion and variable mass tracking (`totalMass` $\rightarrow$ `dryMass`).
  * Engine throttling control (e.g., Merlin 1D 40%–100% throttle range).
* **Aerodynamics & Environment:**
  * Velocity-squared aerodynamic drag calculation ($F_d = \frac{1}{2} C_d \rho A v^2$).
  * Altitude-dependent exponential atmospheric density and pressure model.
* **Autonomous Propulsive Landing (GNC):**
  * Real-time stopping distance prediction via numerical integration (`dt = 0.01s`) for Suicide Burn (Hover Slam) ignition.
  * 2D vector guidance with Thrust Vector Control (TVC) tilt angle adjustment for pinpoint landing.

---

## 🛠️ Tech Stack
* **Language:** C++ (C++17 or later)
* **Build / Environment:** g++ / MSVC / VS Code / Visual Studio

---

## 🚀 Getting Started

### Prerequisites
* A C++ compiler (`g++`, `clang++`, or MSVC)

### Compilation & Execution
```bash
# Clone the repository
git clone https://github.com
cd rocket-simulation

# Compile and run
g++ -std=c++17 "1D ReverseThrust.cpp" -o 1d_reverse_thrust
./1d_reverse_thrust
```

---

## 🗺️ Roadmap
- [x] **1D Propulsive Landing:** Vertical free-fall, aerodynamic drag, fuel depletion, and Suicide Burn ignition.
- [ ] **2D Trajectory & Guidance:** Horizontal/vertical vector dynamics, TVC tilt control, and pad targeting.
- [ ] **Rocket Launch & Ascent:** Gravity turn trajectory, Max-Q aerodynamic stress, and multi-stage separation.
- [ ] **3D 6-DOF Simulation:** Full 3D spatial dynamics (Roll, Pitch, Yaw) with PID / LQR flight controllers.
- [ ] **Telemetry Visualization:** CSV data logging and 3D trajectory plotting.

---

## 📄 License
This project is open-source and available under the [MIT License](LICENSE).
